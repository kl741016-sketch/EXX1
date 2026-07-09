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
* @file HalMpuR8.c
*
* The MPU module of R8.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalMpu.h"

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
//-----------------------------------------------------------------------------
/**
    @brief MPU set up all the regions.

    @param[in]  pRegion     MPU region table.
    @param[in]  entryCnt    MPU region entry counter.

    @return     Error_t  returns a error code
                            cEcInvalidParameter: MPU region table is NULL
                            cEcOutOfResources  : MPU region is out of the range
**/
//-----------------------------------------------------------------------------
Error_t HalMpu_OneTimeInit(const MpuRegionTable_t* pRegion, uint32_t entryCnt)
{
    Error_t error;
    uint32_t region;

    /// Inputs error check.
    if (pRegion == NULL)
    {
        return cEcInvalidParameter;
    }
    if (entryCnt > HalMpu_GetRegionNum())
    {
        return cEcOutOfResources;
    }

    /// Disable the MPU module.
    HalMpu_EnableMpu(false);

    /// Setup each MPU region.
    for (region = 0; region < entryCnt; region++)
    {
        error = HalMpu_SetupRegion(region, pRegion[region].baseAddr, pRegion[region].attribute);
        if (error != cEcNoError)
        {
            return error;
        }
    }

    /// Enable the MPU module.
    HalMpu_EnableMpu(true);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable the MPU module of R8 core

    @param[in]  enable   Mpu enable or disable

    @return     void
**/
//-----------------------------------------------------------------------------
void HalMpu_EnableMpu(bool enable)
{
    __asm volatile(
        "DMB                                \n"
        "MRC    p15, 0, r1, c1, c0, 0       \n"
        "BFI    r1, %[enable], #0, #1       \n"
        "DSB                                \n"
        "MCR    p15, 0, r1, c1, c0, 0       \n"
        "ISB                                \n"

        :
        : [enable] "r" (enable)
        : "r1"
    );
}

//-----------------------------------------------------------------------------
/**
    @brief  Get the number of supported MPU data regions.

    @param[in]  void

    @return     uint32_t   returns the number of supported MPU data regions
**/
//-----------------------------------------------------------------------------
uint32_t HalMpu_GetRegionNum(void)
{
    MpuTypeRegister_t mpuType;

    __asm volatile(
        "MRC    p15, 0, %[mpuType], c0, c0, 4   \n"

        : [mpuType] "=&r" (mpuType)
    );

    return mpuType.numOfRegion;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the MPU region

    @param[in]  region      Region number to be setup
    @param[in]  baseAddr    Region base address
    @param[in]  attribute   Region access attribute

    @return     Error_t  returns a error code
                            cEcOutOfResources: MPU region is out of the range
                            cEcNotAligned    : Base address isn't aligned to the region size
**/
//-----------------------------------------------------------------------------
Error_t HalMpu_SetupRegion(uint32_t region, uint32_t baseAddr, MpuRegionAttr_t attribute)
{
    uint32_t maxRegionNum;

    /// Check MPU region
    maxRegionNum = HalMpu_GetRegionNum();
    if (region >= maxRegionNum)
    {
        return cEcOutOfResources;
    }

    /// Set the region base address, the address should be aligned to the size of the region
    if (baseAddr & (BIT(attribute.R8.sizeEnable.size + 1) - 1))
    {
        return cEcNotAligned;
    }

    __asm volatile(
        "MCR    p15, 0, %[region], c6, c2, 0        \n"
        "MCR    p15, 0, %[baseAddr], c6, c1, 0      \n"
        "MCR    p15, 0, %[sizeEnable], c6, c1, 2    \n"
        "MCR    p15, 0, %[accessCtrl], c6, c1, 4    \n"

        :
        : [region] "r" (region) , [baseAddr] "r" (baseAddr) , [sizeEnable] "r" (attribute.R8.sizeEnable) , [accessCtrl] "r" (attribute.R8.accessCtrl)
    );

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Gets the MPU region

    @param[in]  region      Region number to be setup
    @param[in]  baseAddr    Region base address
    @param[in]  attribute   Region access attribute

    @return     Error_t  returns a error code
                            cEcNoError       : No Error
                            cEcOutOfResources: MPU region is out of the range
**/
//-----------------------------------------------------------------------------
Error_t HalMpu_GetRegion(uint32_t region, uint32_t *baseAddr, MpuRegionAttr_t* attribute)
{
    uint32_t maxRegionNum = 0;
    uint32_t base = 0;
    MpuRegionAttr_t attr;

    /// Check MPU region
    maxRegionNum = HalMpu_GetRegionNum();
    if (region >= maxRegionNum)
    {
        return cEcOutOfResources;
    }

    __asm volatile(
        "MCR    p15, 0, %[region], c6, c2, 0        \n"
        "MRC    p15, 0, %[baseAddr], c6, c1, 0      \n"
        "MRC    p15, 0, %[sizeEnable], c6, c1, 2    \n"
        "MRC    p15, 0, %[accessCtrl], c6, c1, 4    \n"

        :
        : [region] "r" (region), [baseAddr] "r" (base), [sizeEnable] "r" (attr.R8.sizeEnable), [accessCtrl] "r" (attr.R8.accessCtrl)
    );

    *baseAddr = base;
    *attribute = attr;

    return cEcNoError;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
