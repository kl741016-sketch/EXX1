//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file HalMpuM7.c
*
* The MPU module of M7.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "HalCpu.h"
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
    if(pRegion == NULL)
    {
        return cEcInvalidParameter;
    }
    if(entryCnt > HalMpu_GetRegionNum())
    {
        return cEcOutOfResources;
    }

    /// Disable the MPU module.
    HalMpu_EnableMpu(false);

    /// Setup each MPU region.
    for (region = 0; region < entryCnt; region++)
    {
        error = HalMpu_SetupRegion(region, pRegion[region].baseAddr, pRegion[region].attribute);
        if(error != cEcNoError)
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
    @brief Enable or disable the MPU module of M7 core

    @param[in]  enable   Mpu enable or disable

    @return     void
**/
//-----------------------------------------------------------------------------
void HalMpu_EnableMpu(bool enable)
{
    if(enable)
    {
        rCortexM7PPB.mpu.mpuCtrl.b.PRIVDEFENA = 0;
        rCortexM7PPB.mpu.mpuCtrl.b.HFNMIENA = 1;
        rCortexM7PPB.mpu.mpuCtrl.b.EN = 1;
    }
    else
    {
        rCortexM7PPB.mpu.mpuCtrl.b.PRIVDEFENA = 0;
        rCortexM7PPB.mpu.mpuCtrl.b.HFNMIENA = 0;
        rCortexM7PPB.mpu.mpuCtrl.b.EN = 0;
    }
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
    return rCortexM7PPB.mpu.mpuType.b.DREGION;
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
    if(baseAddr & (BIT(attribute.M7.b.SIZE + 1) -1))
    {
        return cEcNotAligned;
    }

    /// Set the region number
    rCortexM7PPB.mpu.mpuRnr.all = region;

    /// Set the region base address
    rCortexM7PPB.mpu.mpuRbar.b.ADDR = baseAddr >> 5;
    /// Set the region attribute
    rCortexM7PPB.mpu.mpuRasr.all = attribute.M7.all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Gets the MPU region setting.

    @param[in]  region      Region number to be setup
    @param[in]  baseAddr    Region base address
    @param[in]  attribute   Region access attribute

    @return     Error_t  returns a error code
                            cEcNoError       : No Error
                            cEcOutOfResources: MPU region is out of the range
**/
//-----------------------------------------------------------------------------
Error_t HalMpu_GetRegion(uint32_t region, uint32_t* baseAddr, MpuRegionAttr_t* attribute)
{
    uint32_t maxRegionNum;

    /// Check MPU region
    maxRegionNum = HalMpu_GetRegionNum();
    if (region >= maxRegionNum)
    {
        return cEcOutOfResources;
    }

    /// Set the region number
    rCortexM7PPB.mpu.mpuRnr.all = region;

    /// Get the region base address
    *baseAddr = rCortexM7PPB.mpu.mpuRbar.b.ADDR << 5;
    /// Get the region attribute
    attribute->M7.all = rCortexM7PPB.mpu.mpuRasr.all;

    return cEcNoError;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/

