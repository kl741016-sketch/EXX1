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
* @file HalMpu.h
*
* The MPU module APIs header file.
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
#include "HalCp15.h"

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

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief Defines the MPU region size
typedef enum
{
    cMrsInvalid = 0,
    cMrs32B     = 4,
    cMrs64B,
    cMrs128B,
    cMrs256B,
    cMrs512B,
    cMrs1KB,
    cMrs2KB,
    cMrs4KB,
    cMrs8KB,
    cMrs16KB,
    cMrs32KB,
    cMrs64KB,
    cMrs128KB,
    cMrs256KB,
    cMrs512KB,
    cMrs1MB,
    cMrs2MB,
    cMrs4MB,
    cMrs8MB,
    cMrs16MB,
    cMrs32MB,
    cMrs64MB,
    cMrs128MB,
    cMrs256MB,
    cMrs512MB,
    cMrs1GB,
    cMrs2GB,
    cMrs4GB
} MpuRs_t;

/// @brief Defines the data access permissions
typedef enum
{
    cMpuNoAccessAllowed     = 0,    ///< All accesses generate a permission fault
    cMpuNoAccessInUserMode  = 1,    ///< Privileged access only
    cMpuNoWriteInUserMode   = 2,    ///< Write in user mode generate permission faults
    cMpuFullAccess          = 3,    ///< Full access
    cMpuPriviligedReadOnly  = 5,    ///< Privileged read-only
    cMpuReadOnly            = 6     ///< Privileged/user read-only
} MpuAccessPermission_t;

/// @brief MPU Region Attribute and Size Register
typedef union
{
    union
    {
        uint32_t all;                       ///< All bits.
        struct
        {
            uint32_t EN             : 1;    ///< Region enable bit
            uint32_t SIZE           : 5;    ///< Size of the MPU protection region
            uint32_t RSVD_6_7       : 2;    ///< Reserved
            uint32_t SRD            : 8;    ///< Subregion disable bits
            uint32_t B              : 1;    ///< Memory access attributes
            uint32_t C              : 1;    ///< Memory access attributes
            uint32_t S              : 1;    ///< Shareable bit
            uint32_t TEX            : 3;    ///< Memory access attributes
            uint32_t RSVD_22_23     : 2;    ///< Reserved
            uint32_t AP             : 3;    ///< Access permission field
            uint32_t RSVD_27        : 1;    ///< Reserved
            uint32_t XN             : 1;    ///< Instruction access disable bit
            uint32_t RSVD_29_31     : 3;    ///< Reserved
        } b;
    } M7;

    struct
    {
        MpuRegionAccessCtrl_t accessCtrl;   ///< Access contorl
        MpuRegionSizeEnable_t sizeEnable;   ///< Region size and enable
    } R8;
} MpuRegionAttr_t;

/// @brief MPU region setup information
typedef struct MpuRegionTable_t
{
    uint32_t  baseAddr;             ///< Region base address
    MpuRegionAttr_t attribute;      ///< Region attribute
} MpuRegionTable_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief MPU set up all the regions.

    @param[in]  pRegion     MPU region table.
    @param[in]  entryCnt    MPU region entry counter.

    @return     Error_t     returns a error code
                            cEcInvalidParameter: MPU region table is NULL
                            cEcOutOfResources  : MPU region is out of the range
**/
//-----------------------------------------------------------------------------
Error_t HalMpu_OneTimeInit(const MpuRegionTable_t* pRegion, uint32_t entryCnt);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable the MPU module of R8 core

    @param[in]  enable   Mpu enable or disable

    @return     void
**/
//-----------------------------------------------------------------------------
void HalMpu_EnableMpu(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief  Get the number of supported MPU data regions.

    @param[in]  void

    @return     uint32_t   returns the number of supported MPU data regions
**/
//-----------------------------------------------------------------------------
uint32_t HalMpu_GetRegionNum(void);

//-----------------------------------------------------------------------------
/**
    @brief Configure the MPU region

    @param[in]  region      Region number to be setup
    @param[in]  baseAddr    Region base address
    @param[in]  attribute   Region access attribute

    @return     Error_t     returns a error code
                            cEcOutOfResources: MPU region is out of the range
                            cEcNotAligned    : Base address isn't aligned to the region size
**/
//-----------------------------------------------------------------------------
Error_t HalMpu_SetupRegion(uint32_t region, uint32_t baseAddr, MpuRegionAttr_t attribute);

//-----------------------------------------------------------------------------
/**
    @brief Gets the MPU region setting.

    @param[in]  region      Region number to be setup
    @param[in]  baseAddr    Region base address
    @param[in]  attribute   Region access attribute

    @return     Error_t     returns a error code
                            cEcNoError       : No Error
                            cEcOutOfResources: MPU region is out of the range
**/
//-----------------------------------------------------------------------------
Error_t HalMpu_GetRegion(uint32_t region, uint32_t* baseAddr, MpuRegionAttr_t* attribute);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
