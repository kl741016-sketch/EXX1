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
* @file TestMpu.c
*
* The memory protect module test routines.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include <string.h>
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "Debug.h"
#include "MemoryMapM7.h"
#include "ErrorCodes.h"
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
    @brief  Mpu module enable/disable test.

    @param[in]  void

    @return     Error_t     returns a error code
                            cEcNoError: Unit test passed
**/
//-----------------------------------------------------------------------------
Error_t Test_MpuEnable(void)
{
    Debug_Log(cLogCommon, cLogNone, ("Cluster-%d Core-%d - MPU disable/enable test:\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));

    /// Disable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu disable"));
    HalMpu_EnableMpu(false);

    /// TODO

    /// Enable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu Enble"));
    HalMpu_EnableMpu(true);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Mpu module region configration test.

    @param[in]  void

    @return     Error_t     returns a error code
                            cEcNoError: Unit test passed
                            cEcError  : Unit test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_MpuSetupRegion(void)
{
    Error_t error;
    MpuRegionTable_t regionOld;
    MpuRegionTable_t regionTemp;
    MpuRegionTable_t region = {HW_IDS_ADDR, {.M7 = {.b = {.EN = 1, .SIZE = cMrs8MB, .SRD = 0, .B = 0 , .C = 0, .S = 1, .TEX = 1, .AP = cMpuNoAccessAllowed, .XN = 0}}}};

    Debug_Log(cLogCommon, cLogNone, ("Cluster-%d Core-%d MPU Test case:\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));

    /// Disable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu disable.\n"));
    HalMpu_EnableMpu(false);
    /// Backup setting
    HalMpu_GetRegion(12, &regionOld.baseAddr, &regionOld.attribute);
    /// Reconfigure the MPU region
    error = HalMpu_SetupRegion(12, region.baseAddr, region.attribute);
    if(error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogNone, ("Mpu region setup error 0x%x.\n", error));
        return cEcError;
    }

    /// Read back and compare
    HalMpu_GetRegion(12, &regionTemp.baseAddr, &regionTemp.attribute);
    if(memcmp(&region, &regionTemp, sizeof(region)))
    {
        return cEcError;
    }

    /// Restore setting
    HalMpu_SetupRegion(12, regionOld.baseAddr, regionOld.attribute);

    /// Enable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu Enable.\n"));
    HalMpu_EnableMpu(true);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Mpu module region access permission setting test.

    @param[in]  void

    @return     Error_t     returns a error code
                            cEcNoError: Unit test passed
                            cEcError  : Unit test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_MpuAccessPermission(void)
{
    Error_t error;
    MpuRegionTable_t regionOld;
    MpuRegionTable_t region = {HW_IDS_ADDR, {.M7 = {.b = {.EN = 1, .SIZE = cMrs8MB, .SRD = 0, .B = 0 , .C = 0, .S = 1, .TEX = 1, .AP = cMpuReadOnly, .XN = 0}}}};

    Debug_Log(cLogCommon, cLogNone, ("Cluster-%d Core-%d MPU Test case:\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));

    /// Disable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu disable.\n"));
    HalMpu_EnableMpu(false);
    /// Backup setting
    HalMpu_GetRegion(12, &regionOld.baseAddr, &regionOld.attribute);
    /// Reconfigure the MPU region
    error = HalMpu_SetupRegion(12, region.baseAddr, region.attribute);
    if(error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogNone, ("Mpu region setup error 0x%x.\n", error));
        return cEcError;
    }
    /// Enable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu Enable.\n"));
    HalMpu_EnableMpu(true);

    /// Access testing
    uint32_t temp = MEM_U32(HW_IDS_ADDR);
    REG_U32(HW_IDS_ADDR) = temp;

    /// Disable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu disable.\n"));
    HalMpu_EnableMpu(false);
    /// Restore setting
    HalMpu_SetupRegion(12, regionOld.baseAddr, regionOld.attribute);
    /// Enable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu Enable.\n"));
    HalMpu_EnableMpu(true);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Mpu module region attribute - Outer and inner Write-Through. No Write-Allocate.

    @param[in]  void

    @return     Error_t     returns a error code
                            cEcNoError: Unit test passed
                            cEcError  : Unit test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_MpuCacheWriteThrough(void)
{
    Error_t error;
    MpuRegionTable_t regionOld;
    MpuRegionTable_t region = {HW_IDS_ADDR, {.M7 = {.b = {.EN = 1, .SIZE = cMrs8MB, .SRD = 0, .B = 1 , .C = 1, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0}}}};

    Debug_Log(cLogCommon, cLogNone, ("Cluster-%d Core-%d MPU test case write cache:\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));

    /// Disable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu disable.\n"));
    HalMpu_EnableMpu(false);
    /// Backup setting
    HalMpu_GetRegion(12, &regionOld.baseAddr, &regionOld.attribute);
    /// Reconfigure the MPU region
    error = HalMpu_SetupRegion(12, region.baseAddr, region.attribute);
    if(error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogNone, ("Mpu region setup error 0x%x.\n", error));
        return cEcError;
    }
    /// Enable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu Enable.\n"));
    HalMpu_EnableMpu(true);

    /// Write read test
    /// TODO

    /// Disable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu disable.\n"));
    HalMpu_EnableMpu(false);
    /// Restore setting
    HalMpu_SetupRegion(12, regionOld.baseAddr, regionOld.attribute);
    /// Enable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu Enable.\n"));
    HalMpu_EnableMpu(true);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Mpu module region attribute - Outer and inner Write-Back. No Write-Allocate.

    @param[in]  void

    @return     Error_t     returns a error code
                            cEcNoError: Unit test passed
                            cEcError  : Unit test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_MpuCacheWriteBack(void)
{
    Error_t error;
    MpuRegionTable_t regionOld;
    MpuRegionTable_t region = {HW_IDS_ADDR, {.M7 = {.b = {.EN = 1, .SIZE = cMrs8MB, .SRD = 0, .B = 1 , .C = 1, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0}}}};

    Debug_Log(cLogCommon, cLogNone, ("Cluster-%d Core-%d MPU test case write cache:\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));

    /// Disable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu disable.\n"));
    HalMpu_EnableMpu(false);
    /// Backup setting
    HalMpu_GetRegion(12, &regionOld.baseAddr, &regionOld.attribute);
    /// Reconfigure the MPU region
    error = HalMpu_SetupRegion(12, region.baseAddr, region.attribute);
    if(error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogNone, ("Mpu region setup error 0x%x.\n", error));
        return cEcError;
    }
    /// Enable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu Enable.\n"));
    HalMpu_EnableMpu(true);

    /// Write read test
    /// TODO

    /// Disable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu disable.\n"));
    HalMpu_EnableMpu(false);
    /// Restore setting
    HalMpu_SetupRegion(12, regionOld.baseAddr, regionOld.attribute);
    /// Enable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu Enable.\n"));
    HalMpu_EnableMpu(true);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Mpu module region attribute - Outer and inner Write-Back. Write and read allocate.

    @param[in]  void

    @return     Error_t     returns a error code
                            cEcNoError: Unit test passed
                            cEcError  : Unit test failed
**/
//-----------------------------------------------------------------------------
Error_t Test_MpuCacheWriteReadAllocate(void)
{
    Error_t error;
    MpuRegionTable_t regionOld;
    MpuRegionTable_t region = {HW_IDS_ADDR, {.M7 = {.b = {.EN = 1, .SIZE = cMrs8MB, .SRD = 0, .B = 1 , .C = 1, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0}}}};

    Debug_Log(cLogCommon, cLogNone, ("Cluster-%d Core-%d MPU test case write cache:\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));

    /// Disable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu disable.\n"));
    HalMpu_EnableMpu(false);
    /// Backup setting
    HalMpu_GetRegion(12, &regionOld.baseAddr, &regionOld.attribute);
    /// Reconfigure the MPU region
    error = HalMpu_SetupRegion(12, region.baseAddr, region.attribute);
    if(error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogNone, ("Mpu region setup error 0x%x.\n", error));
        return cEcError;
    }
    /// Enable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu Enable.\n"));
    HalMpu_EnableMpu(true);

    /// Write read test
    /// TODO

    /// Disable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu disable.\n"));
    HalMpu_EnableMpu(false);
    /// Restore setting
    HalMpu_SetupRegion(12, regionOld.baseAddr, regionOld.attribute);
    /// Enable MPU
    Debug_Log(cLogCommon, cLogNone, ("Mpu Enable.\n"));
    HalMpu_EnableMpu(true);

    return cEcNoError;
}
