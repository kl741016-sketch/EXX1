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

//=============================================================================
//
//! @file NandPkg.h
//! @brief Header file for NAND package.
//!
//=============================================================================

#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

#pragma pack(push, enterNandPkgh)
#pragma pack(1)

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "ErrorCodes.h"
#include "SysTypes.h"
#include "FclLibEcu.h"
#include "HalDsm.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
#if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
#define GET_NAND_WL_ADDR(wl)                        (wl + ((wl / NAND_WLS_PER_LAYER) * NAND_WLS_PER_ADDR_GAP))
#define SET_NAND_ROW_ADDR(lun, block, plane, wl)    (((lun) << NAND_LUN_LSB) | ((block) << NAND_BLOCK_LSB) | ((plane) << NAND_PLANE_LSB) | GET_NAND_WL_ADDR(wl))
#else
#define SET_NAND_ROW_ADDR(lun, block, plane, wl)    (((lun) << NAND_LUN_LSB) | ((block) << NAND_BLOCK_LSB) | ((plane) << NAND_PLANE_LSB) | (wl))
#endif

#define READ_DQ_ADDR(lun)                           ((lun) | (READ_DQ_INVERSE_SETTING << 8) | (READ_DQ_1ST_PATTERN << 16) | (READ_DQ_2ST_PATTERN << 24))

/*
Calculate the total Dword count of the descriptor.

ram     Row Address Mode
            0:Incremental Row Address Mode
            1:Random Row Address Mode
numPl   Number of Planes
            1h = 1 plane
            2h = 2 planes
            3h = 3 planes
            4h = 4 planes
            5h = 5 planes
            6h = 6 planes
            7h = 7 planes
            8h = 8 planes
            others = Reserved
nagd    Number of Additional Generic Data
            0h = 0 Dword (No Additional Generic Data)
            1h = 1 Dword (4 Additional Generic Data)
            2h = 2 Dwords (8 Additional Generic Data)
            3h = 3 Dwords (12 Additional Generic Data)
*/
#define GET_DESC_LEN_DW(ram, numPl, nagd)   (10 + ((ram) ? (numPl) : 1) + (nagd))

/// NAND HW whether having I/F Chip
#if (_NAND_TYPE_ == NAND_3DTLC_2PL)
#define NAND_IF_CHIP_ENABLE (gIfChipEnable)
#endif

/***********************************************************************************
*                                                                                  *
* Exported variable reference                                                      *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief Page Type definition.
typedef enum
{
    cEdgeSlcPage = 1,                                   ///< Edge SLC page
    cEdgeMlcPage,                                       ///< Edge MLC page
    cTlcPage,                                           ///< TLC page
    cQlcPage                                            ///< QLC page
} NandPageDef_t;

/// @brief Page Type definition in Tlc Block
typedef enum
{
    cLowerPage = 0,                                   ///< Lower page
    cUpperPage,                                       ///< Upper page
    cExtraPage,                                       ///< Extra page
} NandTlcPageDef_t;

/// @brief NAND package interface mode
typedef enum
{
    cNandPkgIfAsync = 0,                                  ///< Asynchronous
    cNandPkgIfOnfiSdr,                                    ///< ONFI Asynchronous
    cNandPkgIfOnfiNvddr,                                  ///< ONFI NVDDR
    cNandPkgIfJedecTgl1,                                  ///< JEDEC Toggle1
    cNandPkgIfOnfiNvddr2,                                 ///< ONFI NVDDR2
    cNandPkgIfJedecTgl2                                   ///< JEDEC Toggle2
} NandPkgIfMode_t;

/// @brief NAND package interface speed
typedef enum
{
    cNandPkgIfSpeed0 = 0,                                 ///< Speed00-50MT
    cNandPkgIfSpeed1,                                     ///< Speed01-100MT
    cNandPkgIfSpeed2,                                     ///< Speed02-133MT
    cNandPkgIfSpeed3,                                     ///< Speed03-166MT
    cNandPkgIfSpeed4,                                     ///< Speed04-200MT
    cNandPkgIfSpeed5,                                     ///< Speed05-266MT
    cNandPkgIfSpeed6,                                     ///< Speed06-333MT
    cNandPkgIfSpeed7,                                     ///< Speed07-400MT
    cNandPkgIfSpeed8,                                     ///< Speed08-533MT
    cNandPkgIfSpeed9,                                     ///< Speed09-667MT
    cNandPkgIfSpeed10,                                    ///< Speed10-800MT
    cNandPkgIfSpeed11,                                    ///< Speed11-1066MT
    cNandPkgIfSpeed12,                                    ///< Speed12-1200MT
    cNandPkgIfSpeed13,                                    ///< Speed13-1600MT
    cNandPkgIfSpeed14,                                    ///< Speed13-400MT I/F chip E
    cNandPkgIfSpeed15,                                    ///< Speed13-1200MT I/F chip F
    cNandPkgIfSpeed16                                     ///< Speed13-1200MT I/F chip F, for 16TB
} NandPkgIfSpeed_t;

///@bried Nand Interface Type
typedef enum
{
    cNandPkgIfJedec = 0,                                 ///< Specify the nand type is JEDEC
    cNandPkgIfOnfi,                                      ///< Specify the nand type is ONFI
    cNandPkgIfEnd
}NandPkgIfType_t;

///@brief Support Nand Vendor
typedef enum
{
    cNandPkgVendorTsb = 1,                               ///< Specify the nand vendor is toshiba
    cNandPkgVendorSkh,                                   ///< Specify the nand vendor is skynix
    cNandPkgVendorWd,                                    ///< Specify the nand vendor is samsung
    cNandPkgVendorSam,                                   ///< Specify the nand vendor is wd
    cNandPkgVendorMu,                                    ///< Specify the nand vendor is micron
    cNandPkgVendorEnd
}NandPkgVendor_t;

///@brief Nand Mode Select
typedef enum
{
    cNandModPowerOn = 0,                                  ///< NAND Power On Mode
    cNandModRunTime,                                      ///< NAND Run Time Mode
    cNandModPowerOff,                                     ///< NAND Power Off Mode
    cNandModEnd
} NandMode_t;

///@brief Nand Package Topo Information
typedef struct
{
    uint8_t  nandId[6];                                   ///< Nand ID
    NandPkgVendor_t PkgVendorIdx;                         ///< Nand package Vendor Index
    uint16_t nandIfType                              : 4; ///< [0 : 3] Nand interface type
    uint16_t nandIfMode                              : 4; ///< [4 : 7] Nand run time interface mode
    uint16_t nandIfSpeed                             : 4; ///< [8 :11] Nand run time speed
    uint16_t reserved0                               : 4; ///< [12:15] Reserved
    uint16_t totalChCnt                              : 5; ///< [0 : 4] Total channel count
    uint16_t chCntBits                               : 5; ///< [5 : 9] Bits for # of Total channel
    uint16_t chCntMask                               : 5; ///< [10 : 14] Bitmask for # of Total channel
    uint16_t reserved1                               : 1; ///< [15] Reserved
    uint16_t totalCeCnt                              : 5; ///< [0 : 4] Total ce count
    uint16_t ceCntBits                               : 5; ///< [5 : 9] Bits for # of Total ce
    uint16_t ceCntMask                               : 5; ///< [10 : 14] Bitmask for # of Total ce
    uint16_t reserved2                               : 1; ///< [15] Reserved
    uint16_t totalLunCnt                             : 5; ///< [0 : 4] Total lun count
    uint16_t lunCntBits                              : 5; ///< [5 : 9] Bits for # of Total lun
    uint16_t lunCntMask                              : 5; ///< [10 : 14] Bitmask for # of Total lun
    uint16_t reserved3                               : 1; ///< [15] Reserved
    uint8_t  chId[16];                                    ///< record the available channel ID
}NandPkgTopInfo_t;

/// @brief ONFI 3.0 Parameter Page structure
typedef struct ATTR_PACKED
{
    uint32_t signature;                                  ///< 000 Parameter page signature ("ONFI") 0x49464E4F
    uint16_t revision;                                   ///< 004 Revision number
    uint16_t featuresSupport;                            ///< 006 Features supported
    uint16_t optionalCmdSupport;                         ///< 008 Optional commands supported
    uint8_t  advancedCmdSupport;                         ///< 010 ONFI-JEDEC JTG primary advanced command support
    uint8_t  reserved011[12-11];                         ///< 011 reserved
    uint8_t  parameterPageLength;                        ///< 012 Extended parameter page length
    uint8_t  parameterPages;                             ///< 014 Number of parameter pages
    uint8_t  reserved015[32-15];                         ///< 015 reserved
    uint8_t  manufacturer[12];                           ///< 032 Device manufacturer (12 ASCII characters)
    uint8_t  model[20];                                  ///< 044 Device model (20 ASCII characters)
    uint8_t  jedecId;                                    ///< 064 JEDEC manufacturer ID
    uint16_t dateCode;                                   ///< 065 Date code
    uint8_t  reserved067[80-67];                         ///< 067 reserved
    uint32_t dataBytesPerPage;                           ///< 080 Number of data bytes per page
    uint16_t spareBytesPerPage;                          ///< 084 Number of spare bytes per page
    uint32_t dataBytesPerPpage;                          ///< 086 Number of data bytes per partial page
    uint16_t spareBytesPerPpage;                         ///< 090 Number of spare bytes per partial page
    uint32_t pagesPerBlock;                              ///< 092 Number of pages per block
    uint32_t blocksPerLun;                               ///< 096 Number of blocks per logical unit (LUN)
    uint8_t  lunCount;                                   ///< 100 Number of logical units (LUNs)
    uint8_t  addrCycles;                                 ///< 101 Number of address cycles
    uint8_t  bitsPerCell;                                ///< 102 Number of bits per cell
    uint16_t badBlockPperLun;                            ///< 103 Bad blocks maximum per LUN
    uint16_t blockEndurance;                             ///< 105 Block endurance
    uint8_t  guaranteedGoodBlocks;                       ///< 107 Guaranteed valid blocks at beginning of target
    uint16_t guaranteedBlockEndurance;                   ///< 108 Block endurance for guaranteed valid blocks
    uint8_t  programsPerPage;                            ///< 110 Number of programs per page
    uint8_t  partialProgAttr;                            ///< 111 Partial programming attributes
    uint8_t  eccCorrectabilityBits;                      ///< 112 Number of bits ECC correctability
    uint8_t  planeAddressBits;                           ///< 113 Number of plane address bits
    uint8_t  multiPlaneOpAttr;                           ///< 114 Multi-plane operation attributes
    uint8_t  ezNandSupport;                              ///< 115 EZ NAND support
    uint8_t  reserved116[128-116];                       ///< 116 reserved
    uint8_t  ioPinCapacitanceMax;                        ///< 128 I/O pin capacitance, maximum
    uint16_t sdrTimingModeSupport;                       ///< 129 SDR timing mode support
    uint16_t sdrProgCacheTimingModeSupport;              ///< 131 SDR program cache timing mode support
    uint16_t tPROG;                                      ///< 133 tPROG Maximum page program time (us)
    uint16_t tBERS;                                      ///< 135 tBERS Maximum block erase time (us)
    uint16_t tR;                                         ///< 137 tR Maximum page read time (us)
    uint16_t tCCS;                                       ///< 139 tCCS Minimum change column setup time (ns)
    uint8_t  ddrTimingModeSupport;                       ///< 141 NV-DDR timing mode support
    uint8_t  ddr2TimingModeSupport;                      ///< 142 NV-DDR2 timing mode support
    uint8_t  ddrFeatures;                                ///< 143 NV-DDR / NV-DDR2 features
    uint16_t clkPinCapacitance;                          ///< 144 CLK input pin capacitance, typical
    uint16_t ioPinCapacitance;                           ///< 146 I/O pin capacitance, typical
    uint16_t inputPinCapacitance;                        ///< 148 Input pin capacitance, typical
    uint8_t  inputPinCapacitanceMax;                     ///< 150 Input pin capacitance, maximum
    uint8_t  driverStrenghtSupport;                      ///< 151 Driver strength support
    uint16_t tRMP;                                       ///< 152 tR Maximum multi-plane page read time
    uint16_t tADL;                                       ///< 154 tADL Program page register clear enhancement tADL value (ns)
    uint16_t tR_EZ_NAND;                                 ///< 156 tR Typical page read time for EZ NAND
    uint8_t  ddr2Features;                               ///< 158 NV-DDR2 features
    uint8_t  ddr2WarmUpCycles;                           ///< 159 NV-DDR2 warmup cycles
    uint8_t  reserved160[164-160];                       ///< 160 reserved
    uint16_t vendorRevision;                             ///< 164 Vendor specific Revision number
    uint8_t  reserved166[254-166];                       ///< 166 reserved
    uint16_t crc;                                        ///< 254 Integrity CRC
} NandPkgOnfiParamPage_t;
//COMPILE_ASSERT(offsetof(NandPkgOnfiParamPage_t, ioPinCapacitance)==146,"check structure offset");
//COMPILE_ASSERT(sizeof(NandPkgOnfiParamPage_t)==256, "size must be 256 bytes");

/// @brief JEDEC ECC and Endurance information structure
typedef struct ATTR_PACKED
{
    uint8_t eccCorrectabilityBits;                       ///< 0 Number of bits ECC correctability
    uint8_t codeWordSize;                                ///< 1 Codeword size
    uint16_t badBlockPperLun;                            ///< 3 Bad blocks maximum per LUN
    uint16_t blockEndurance;                             ///< 5 Block endurance
    uint8_t reserved[2];                                 ///< 7 reserved
} NandPkgJedecEccInfo_t;
COMPILE_ASSERT(sizeof(NandPkgJedecEccInfo_t)==8, "size must be 8 bytes");

/// @brief JEDEC Parameter Page structure
typedef struct ATTR_PACKED
{
    uint32_t signature;                                  ///< 000 Parameter page signature ("JESD") 0x4453454A
    uint16_t revision;                                   ///< 004 Revision number
    uint16_t featuresSupport;                            ///< 006 Features supported
    uint16_t optionalCmdSupport;                         ///< 008 Optional commands supported
    uint8_t  advancedCmdSupport;                         ///< 010 ONFI-JEDEC JTG primary advanced command support
    uint16_t secondaryCmdSupport;                        ///< 011 Secondary command supported
    uint8_t  numberOfParamPages;                         ///< 013 Number of Parameter Pages
    uint8_t  reserved014[32-14];                         ///< 014 reserved
    uint8_t  manufacturer[12];                           ///< 032 Device manufacturer (12 ASCII characters)
    uint8_t  model[20];                                  ///< 044 Device model (20 ASCII characters)
    uint8_t  jedecId[6];                                 ///< 064 JEDEC manufacturer ID
    uint8_t  reserved070[80-70];                         ///< 070 reserved
    uint32_t dataBytesPerPage;                           ///< 080 Number of data bytes per page
    uint16_t spareBytesPerPage;                          ///< 084 Number of spare bytes per page
    uint32_t dataBytesPerPpage;                          ///< 086 Number of data bytes per partial page
    uint16_t spareBytesPerPpage;                         ///< 090 Number of spare bytes per partial page
    uint32_t pagesPerBlock;                              ///< 092 Number of pages per block
    uint32_t blocksPerLun;                               ///< 096 Number of blocks per logical unit (LUN)
    uint8_t  lunCount;                                   ///< 100 Number of logical units (LUNs)
    uint8_t  addrCycles;                                 ///< 101 Number of address cycles
    uint8_t  bitsPerCell;                                ///< 102 Number of bits per cell
    uint8_t  programsPerPage;                            ///< 103 Number of programs per page
    uint8_t  planeAddressBits;                           ///< 104 Number of plane address bits
    uint8_t  multiPlaneOpAttr;                           ///< 105 Multi-plane operation attributes
    uint8_t  reserved106[144-106];                       ///< 106 reserved
    uint16_t asyncSdrSpeedGrade;                         ///< 144 Asynchronous SDR speed grade
    uint16_t toggleDdrSpeedGrade;                        ///< 146 Toggle DDR speed grade
    uint16_t syncDdrSpeedGrade;                          ///< 148 Synchronous DDR speed grade
    uint8_t  asyncSdrFeatures;                           ///< 150 Asynchronous SDR features
    uint8_t  toggleDdrFeatures;                          ///< 151 Toggle DDR features
    uint8_t  syncDdrFeatures;                            ///< 152 Synchronous DDR features
    uint16_t tPROG;                                      ///< 153 tPROG Maximum page program time (us)
    uint16_t tBERS;                                      ///< 155 tBERS Maximum block erase time (us)
    uint16_t tR;                                         ///< 157 tR Maximum page read time (us)
    uint16_t tRMP;                                       ///< 159 tR Maximum multi-plane page read time (us)
    uint16_t tCCS;                                       ///< 161 tCCS Minimum change column setup time (ns)
    uint16_t ioPinCapacitance;                           ///< 163 I/O pin capacitance, typical
    uint16_t inputPinCapacitance;                        ///< 165 Input pin capacitance, typical
    uint16_t clkPinCapacitance;                          ///< 167 CLK input pin capacitance, typical
    uint8_t  driverStrenghtSupport;                      ///< 169 Driver strength support
    uint16_t tADL;                                       ///< 170 tADL Program page register clear enhancemet tADL value (ns)
    uint8_t  reserved172[208-172];                       ///< 172 reserved
    uint8_t  guaranteedGoodBlocks;                       ///< 208 Guaranteed valid blocks at beginning of target
    uint16_t guaranteedBlockEndurance;                   ///< 209 Block endurance for guaranteed valid blocks
    NandPkgJedecEccInfo_t eccInfo[4];                    ///< 211 ECC and endurance information block 0 .. 3
    uint8_t  reserved243[420-243];                       ///< 243 reserved
    uint16_t venderSpesificRevisionNumber;               ///< 420 Vender Specific Revision Number
    uint8_t  venderSpesific[510-422];                    ///< 422 Vender Specific
    uint16_t crc;                                        ///< 510 Integrity CRC
} NandPkgJedecParamPage_t;
COMPILE_ASSERT(offsetof(NandPkgJedecParamPage_t,guaranteedBlockEndurance)==209,"check structure offset");
COMPILE_ASSERT(sizeof(NandPkgJedecParamPage_t)==512, "size must be 512 bytes");

/// @brief NAND Operation type
typedef enum
{   ///need sync gNandPkgOpTbl[]///
    cReset = 0,                                           ///< NAND Reset
    cReadId,       //1                                    ///< Read ID
    cGetFeature,   //2                                    ///< NAND Get Feature
    cSetFeature,   //3                                    ///< NAND Set Feature
    cSpSlcErase,   //4
    cSpTlcErase,   //5
    cMpSlcErase,   //6
    cMpTlcErase,   //7
    cSpHWLLTLCRead,//8
    cSpFWLLTLCRead,//9
    cSpSLCRead,    //10
    cMpRead,       //11                                   ///< Multi plane read
    cSpSlcWrite,   //12
    cSpTlcWrite,   //13
    cMpSlcWrite,   //14
    cMpTlcWrite,   //15
    cSpPageRegRead,//16                                   ///< Single plane page register read
    cSpPageRegWrite,//17                                  ///< Single plane page register write
#if (MEDIA_READRETRY == TRUE)
  #if (RR_VTH_TRACK == TRUE)
    cReadRetrySSR,                                        ///< Read Retry SSR
    cReadRetryVthShift,                                   ///< Read Retry Vth
  #endif
  #if (RR_SOFT_DECODE == TRUE)
    cHSBRead,
    cFSBRead,
    cFSBDumpRawData,
    cWriteXorAu,
  #endif
    cReadRetryAu,                                         ///< Read Retry Au
#endif
    cGetFeaturePerLun,                                    ///< NAND Get Feature per lun
    cSetFeaturePerLun,                                    ///< NAND Set Feature per lun
    cZqCalibration,                                       ///< ZQ Calibration
    cDccTraining,                                         ///< DCC Training
    cReadDqTraining,                                      ///< Read DQ Training
    cWriteDqTrainingWrite,                                ///< Write DQ Training, write to Lun
    cWriteDqTrainingRead,                                 ///< Read DQ Training, read from Lun
    cIFDccTrainingWrite,                                  ///< I/F Chip Dcc Train for write
    cIFDccTrainingRead,                                   ///< I/F Chip Dcc Train for read
    cSetNoBusyTimeFeature,
    cSpSlcTouchRead,
    cBadBlock_Check_Pre,
    cBadBlock_Check,
    cNandDiagModeEntry,
    cDisReadPreDis,
    cDisReadDisToggleA,
    cDisReadDisToggleB,
    #if (NAND_TEMPERATURE_DETECT == TRUE)
    cTemperatureRead,
    #endif
} NandPkgOpType_t;

/// @brief Data Rate Mode.
typedef enum
{
    cDataRateSdr,                                         ///< SDR data rate
    cDataRateDdr,                                         ///< DDR data rate
} DataRateMode_t;

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Descriptor OneTimeInit

    @param[in] void

    @return void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NandPkg_DescOneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    NandPkg - Reset the NAND to the default status.\n

    @param[in]  devPerCh        Total device numbers per channel
    @param[in]  numOfCh         Total number of the channel
    @param[in]  command         reset command
                                0xFF: Rest
                                0xFC: Synchronout reset

    @return Error code
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_RstNandTarget(uint32_t devPerCh, uint32_t numOfCh, uint32_t command, NandMode_t mode);

//-----------------------------------------------------------------------------
/**
    NandPkg - ZQ calibration long.\n

    @param[in]  channel        Target channel
    @param[in]  ce             Target ce
    @param[in]  lun            Target LUN

    @return Error code
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_ZqCalibration(uint8_t channel, uint8_t ce, uint8_t lun);

//-----------------------------------------------------------------------------
/**
    NandPkg - Discover nand package and get the nand package informatin.\n

    @param[in]  None

    @return Error code
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_DiscoverNandPkg(void);

//-----------------------------------------------------------------------------
/**
    NandPkg - Nand parameters page contain many useful information, FW can read\
out the nand parameters page through special nand command.\n

    @param[in]  nandIfType                Nand Interface Type.
                                          0: JEDEC
                                          1: ONFI
    @param[in|out] pDataBuffer            The read data buffer.

    @return Error code
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_ReadNandParaPage(NandPkgIfType_t nandIfType, uint32_t const *pDataBuffer);

//-----------------------------------------------------------------------------
/**
    NandPkg - This API is using to get feature for the specified channel and specified device.

    @param[in]  channel               The channel number
    @param[in]  device                The device number
    @param[in]  featureAddr           The address of feature to be read
    @param[in|out] pFeature           The feature value pointer

    @return None.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_GetFeaturePerTarget(uint32_t channel, uint32_t device, uint32_t featureAddr, uint32_t *pFeature);

//-----------------------------------------------------------------------------
/**
    NandPkg - This API is using to get feature for the specified channel and specified device.

    @param[in]  channel               The channel number
    @param[in]  device                The device number
    @param[in]  lun                   The lun number
    @param[in]  featureAddr           The address of feature to be read
    @param[in|out] pFeature           The feature value pointer

    @return None.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_GetFeaturePerLun(uint32_t channel, uint32_t device, uint8_t lun, uint32_t featureAddr, uint32_t *pFeature);

//-----------------------------------------------------------------------------
/**
    NandPkg - This API is using to set feature for the specified channel and device.

    @param[in]  channel               The channel number
    @param[in]  device                The device number
    @param[in]  featureAddr           The address of feature to be read
    @param[in]  featureVal            The feature value

    @return None.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_SetFeaturePerTarget(uint32_t channel, uint32_t device, uint32_t featureAddr, uint32_t featureVal);

//-----------------------------------------------------------------------------
/**
    NandPkg - This API is using to get feature for the specified channel and specified device.

    @param[in]  channel               The channel number
    @param[in]  device                The device number
    @param[in]  lun                   The lun number
    @param[in]  featureAddr           The address of feature to be read
    @param[in|out] pFeature           The feature value pointer

    @return None.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_SetFeaturePerLun(uint32_t channel, uint32_t device, uint8_t lun, uint32_t featureAddr,  uint32_t featureVal);

//-----------------------------------------------------------------------------
/**
    NandPkg - This API is using to set feature with no busy time for the specified channel, device and lun.

    @param[in]  channel               The channel number
    @param[in]  device                The device number
    @param[in]  featureAddr           The address of feature to be read
    @param[in]  featureVal            The feature value

    @return None.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_FeatureSetWoNoBusyTime(uint32_t channel, uint32_t device, uint8_t lun);

//-----------------------------------------------------------------------------
/**
    NandPkg - Nand need to set feature to configure the nand driver strength, toggle\
setting, timing mode etcs when the nand power on.

    @param[in]  featureAddr           The address of feature to be set
    @param[in]  pFeatureData          The pointer of feature data
    @param[in]  bReadBack             Whether the feature data is read back to compare

    @return Error Code.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_SetFeatureForAllChannel(uint32_t featureAddr, void const *pFeatureData, bool bReadBack);

/**
    NandPkg - Nand need to set feature to configure the nand driver strength, toggle\
setting, timing mode etcs when the nand power on.

    @param[in]  featureAddr           The address of feature to be set
    @param[in]  pFeatureData          The pointer of feature data
    @param[in]  bReadBack             Whether the feature data is read back to compare

    @return Error Code.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_SetFeatureByLunForAllChannel(uint32_t featureAddr,void const * pFeatureData,bool bReadBack);

//-----------------------------------------------------------------------------
/**
    NandPkg - Nand need to set feature by LUN to configure the with no busy time after set feature(tFEAT).

    @param[in]  featureAddr           The address of feature to be set
    @param[in]  pFeatureData          The pointer of feature data
    @param[in]  bReadBack             Whether the feature data is read back to compare

    @return Error Code.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_SetWoNoBusyTimeByLunForAllChannel(void);

//-----------------------------------------------------------------------------
/**
    NandPkg - When nand is power on, FW shoudle first reset all nand target, then\
get the nand flash topo according to the read id operation, then get the information\
that fw want to get, fininally, should config the nand feature.\n

    @param[in]  None

    @return Error Code
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_SetupNandFlash(uint16_t nandIfType, uint16_t nandIfMode, uint16_t nandIfSpeed);

//-----------------------------------------------------------------------------
/**
    NandPkg_SetVolumeIdForAllChannel - Configure NAND Volume ID for Micron.

    @param[in]  bReadBack             Whether the feature data is read back to compare

    @return Error Code.
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_SetVolumeIdForAllChannel(bool bReadBack);

//-----------------------------------------------------------------------------
/**
    @brief Get page type.\n

    @param[in] page                 page

    @return page type
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_GetPageType(uint32_t page);

//-----------------------------------------------------------------------------
/**
    @brief Get subpage index in wordline\n

    @param[in] page                 page

    @return subpage index
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_GetSubpageIndex(uint32_t page);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Set timing mode.

    @param[in] nandIfSpeed      nand interface speed

    @return error type
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SetTimingMode(uint16_t nandIfSpeed);
//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Handle Nand Pkg Operation.\n

    @param[in] type                   NAND Pkg Operation type
    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t HandleNandPkgOperation(NandPkgOpType_t type,void * const pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Nand Reset Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitResetCmd(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Nand Read ID Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitReadIdCmd(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Nand Get Feature Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitGetFeatureCmd(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Nand Set Feature Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSetFeatureCmd(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Nand Set Feature Command with no busy time.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSetNoBusyCmd(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Nand Get Feature per Lun Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitGetFeatureLunCmd(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Nand Set Feature per Lun Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSetFeatureLunCmd(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit ZQ calibration Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitZqCalibrationCmd(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Read Retry.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
#if (MEDIA_READRETRY == TRUE)
//uint32_t NandPkg_ReadRetry(void* pData);
uint32_t NandPkg_ReadRetryAu(void* pData);
#if (RR_VTH_TRACK == TRUE)
uint32_t NandPkg_ReadRetrySSR(void* pData);
uint32_t NandPkg_ReadRetryVthShift(void* pData);
#endif
#endif

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit SLC Single-Plane Erase.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSlcSpErase(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit TLC Single-Plane Erase.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitTlcSpErase(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit SLC Multi-Plane Erase.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSlcMpErase(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit TLC Multi-Plane Erase.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitTlcMpErase(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit HWLL TLC Read.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitHWLLTlcRead(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit FWLL TLC Read.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitFWLLTlcRead(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit FWLL SLC Read.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSlcRead(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Single Plane Touch Read.\n

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSlcTouchRead(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Multi Plane Read.\n

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitMpRead(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit SLC Single-Plane Write.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSlcSpWrite(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit TLC Single-Plane Write.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitTlcSpWrite(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit SLC Multi-Plane Write.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSlcMpWrite(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit TLC Multi-Plane Write.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitTlcMpWrite(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Single Plane Page Register Read.\n

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSpPageRegRead(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit SIngle Plane Page Register Write.\n

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitSpPageRegWrite(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - DCC Training Toggle out.

    @return None
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_DccTrainingDataOut(uint32_t channel, uint32_t device);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Get the micro sequence pointer of Volume-LUN Select assertion event
    , micro sequence pointer of device reset assertion event and micro sequence pointer of
    LUN Reset assertion event.\n

    @param[in|out] pVolLunSel         Micro sequence pointer of Volume-LUN Select assertion event
    @param[in|out] pVolLunSel         Micro sequence pointer of device reset assertion event
    @param[in|out] pVolLunSel         Micro sequence pointer of LUN reset assertion event

    @return None
**/
//-----------------------------------------------------------------------------
void NandPkg_GetAseVolLunSelPointer(uint32_t *pVolLunSel, uint32_t *pDeviceRst, uint32_t *pLunRst);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Configure the nand interface speed.

    @param[in|out] ifSpeed         NAND interface speed

    @return None
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_ConfigureNandIfSpeed(uint32_t ifSpeed);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Dcc Training.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_DccTraining(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit read DQ training

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_ReadDqTraining(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit write DQ training read operation

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_WriteDqTrainingRead(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit write DQ training

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_WriteDqTrainingWrite(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit I/F Chip Dcc write training

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_IFDccTrainingWrite(void* pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit I/F Chip Dcc Read training

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_IFDccTrainingRead(void *pData);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Configure the nand PHY frequency nand interface speed.

    @param[in|out] ifSpeed         NAND interface speed

    @return None
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_ConfigureNandSpeedValue(uint32_t ifSpeed);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Data Training

    @return None
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_DataTraining(void);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - I/F Chip Dcc Training.

    @return Error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_BuildIfChipDccTraining(void);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - I/F Chip Dcc Training for Write.

    @return Error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_BuildIfChipDccTrainingWrite(uint16_t channel);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - I/F Chip Write Training.

    @return error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_IFDccDataIn(uint32_t channel, uint32_t device);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - I/F Chip DCC Training Toggle out.

    @return error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_IFDccTrainingDataOut(uint32_t channel, uint32_t device);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - I/F Chip Dcc Training for Read.

    @return Error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_BuildIfChipDccTrainingRead(uint16_t channel);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Build Dcc Training

    @return None
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_BuildDccTraining(void);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Read Training Toggle out.

    @return None
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_ReadTraining(uint32_t channel, uint32_t device, uint32_t lun);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - LUN Read DQ TRaining.

    @return None
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_LunReadDqTraining(void);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Write Training Toggle In.

    @return None
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_WriteTrainingDataIn(uint32_t channel, uint32_t device, uint32_t lun);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Write Training Toggle out.

    @return None
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_WriteTrainingDataOut(uint32_t channel, uint32_t device, uint32_t lun);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - LUN Write DQ Training.

    @return None
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_LunWriteDqTraining(void);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Manual Nand Block Diagnosis.

    @return error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_ManualDistributionRead(uint32_t channel, uint32_t ce, uint32_t lun, uint32_t plane, uint32_t block, uint32_t wl, uint32_t attribute);

//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Manual Nand Column Diagnosis.

    @return error
**/
//-----------------------------------------------------------------------------
Error_t NandPkg_ManualColumnDiagnosis(uint32_t channel, uint32_t ce, uint32_t lun, uint32_t plane, uint32_t block, uint32_t wl, uint32_t attribute, uint32_t dacVal);

//-----------------------------------------------------------------------------
/**
    RDEC descriptor
    Issue descriptor
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitHD_Retry(void* pData, U8 cwIdx, U8 readorder, U8 SoftShift, uint32_t pess);
uint32_t NandPkg_SubmitSb_RawRead(void* pData, U8 cwIdx, U8 readorder, U8 SoftShift, uint32_t pess);

//-----------------------------------------------------------------------------
/**
    2-Bit Type2
    RRT=1h, 2B Re-read
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitTwoBitDecode_TypeTwo(void* pData);

//-----------------------------------------------------------------------------
/**
    Deep Retry
    RRT=4h, NPD: TLC 9 read/ SLC 7 read
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitDeepRetry(void* pData);
uint32_t NandPkg_SubmitFSBDumpRawData(void* pData);
//-----------------------------------------------------------------------------
/**
    Deep Retry, Reference Tag value
**/
//-----------------------------------------------------------------------------
uint64_t DEEP_RETRY_VREF_TAG(uint32_t SubPage, U8 cwIdx);

uint32_t NandPkg_SubmitWriteXorAu(void *pData);

DsmTrackCompletionEntry_t* ReadTrkComplQueue(uint32_t delayTimeUsec);
DsmCqAdminDataEntry_t* ReadAdminComplQueue(uint32_t delayTimeUsec);
uint32_t NandPkg_SubmitBBC_Mode_EntryA(void* pData);
uint32_t NandPkg_SubmitBBC_Mode_EntryB(void* pData);
uint32_t NandPkg_SubmitBBC_Mode(void* pData);
uint32_t NandPkg_SubmitBBC_Cmd2A(void* pData);
uint32_t NandPkg_SubmitBadBlock_Check_Pre(void* pData);
uint32_t NandPkg_BBCheck(void* pData);
uint32_t NandPkg_SubmitDiagRead_Mode_Entry(void* pData);
uint32_t NandPkg_SubmitDisRead_PreDis(void* pData);
uint32_t NandPkg_SubmitDisRead_DisToggleA(void* pData);
uint32_t NandPkg_SubmitDisRead_DisToggleB(void* pData);
#if (NAND_TEMPERATURE_DETECT == TRUE)
//-----------------------------------------------------------------------------
/**
    @brief NandPkg - Submit Temperature sensor read Command.

    @param[in] pData                Data pointer

    @return # of descriptors
**/
//-----------------------------------------------------------------------------
uint32_t NandPkg_SubmitTemperatureReadCmd(void *pData);
#endif

#pragma pack(pop, enterNandPkgh)

#ifdef __cplusplus
}
#endif
