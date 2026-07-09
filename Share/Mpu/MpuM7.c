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
* @file MpuM7.c
*
* The MPU module of M7.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "AutoInit.h"
#include "HalCpu.h"
#include "Debug.h"
#include "Mpu.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief MPU setting table for M7
/// +-------------------------------------------------------------------------------+
/// |  TEX = Type Extensions, shown below, along with C, B bits; S = Share          |
/// +-------------------------------------------------------------------------------+
/// |  TEX[2:0]     C  B  Description                Memory type          Shareable |
/// +-------------------------------------------------------------------------------+
/// |                                                                               |
/// |    000        0  0  Strongly Ordered           Strongly Ordered     Yes       |
/// |    000        0  1  Shareable                  Device               Yes       |
/// |    000        1  X  Reserved                   -                    -         |
/// |    001        0  0  Outer/Inner, Noncache      Normal               S bit(a)  |
/// |    001        0  1  Reserved                   -                    -         |
/// |    001        1  0                                                            |
/// |    001        1  1  Outer/Inner, Write-Back,   Normal               S bit(a)  |
/// |                       Write-Allocate                                          |
/// |    010        0  0  Non-Shareable              Device               No        |
/// |    010        0  1  Reserved                   -                    -         |
/// |    010        1  X  Reserved                                                  |
/// |    011        X  X  Reserved                                                  |
/// |                                                                               |
/// |    1BB        A  A  Cacheable memory:                                         |
/// |                                                                               |
/// |    AA (b)     Inner policy, see below                                         |
/// |    BB (b)     Outer policy, see below                                         |
/// |                                                                               |
/// |      00 Non-Cacheable;                                                        |
/// |      01 Write-Back, Write-Allocate;                                           |
/// |      1X Reserved                                                              |
/// |                                                                               |
/// +-------------------------------------------------------------------------------+
/// |   NOTES: (a) Region is shareable if S=1, Non-Shareable if S=0                 |
/// |          (b) Encoding for these bits:                                         |
/// |               00=Non-Cacheable; 01=Write Back, Write Allocate; 1X=Reserved    |
/// +-------------------------------------------------------------------------------+
static const MpuRegionTable_t mpuRegionTable[] =
{
    /// Region 0  -- D ,   S,  NC,  XN,  4GB   (0x00000000 - 0xFFFFFFFF)
    {0x00000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs4GB,   .SRD = 0, .B = 1 , .C = 0, .S = 1, .TEX = 0, .AP = cMpuFullAccess, .XN = 1}}}},

    /// Region 1  -- N ,  NS,  NC,  X ,  32KB  (0x00000000 - 0x00007FFF)
    {0x00000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs32KB , .SRD = 0, .B = 0 , .C = 0, .S = 0, .TEX = 1, .AP = cMpuFullAccess, .XN = 0}}}},
    /// Region 2  -- N ,  NS,  NC,  X ,  32KB  (0x20000000 - 0x20007FFF)
    {0x20000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs32KB , .SRD = 0, .B = 0 , .C = 0, .S = 0, .TEX = 1, .AP = cMpuFullAccess, .XN = 0}}}},

    /// Region 3  -- SO,   S,       XN,  512MB (0x40000000 - 0x5FFFFFFF)
    {0x40000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs512MB, .SRD = 0, .B = 0 , .C = 0, .S = 1, .TEX = 0, .AP = cMpuFullAccess, .XN = 1}}}},

    /// Region 4  -- N ,   S,   C,  X ,  256MB (0x60000000 - 0x6FFFFFFF)
    {0x60000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs256MB, .SRD = 0, .B = 1 , .C = 0, .S = 1, .TEX = 5, .AP = cMpuFullAccess, .XN = 0}}}},
    /// Region 5  -- N ,   S,   C,  X ,  256MB (0x70000000 - 0x7FFFFFFF)
    {0x70000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs256MB, .SRD = 0, .B = 1 , .C = 0, .S = 1, .TEX = 5, .AP = cMpuFullAccess, .XN = 0}}}},
    /// Region 6  -- N ,   S,   C,  X ,  512MB (0x80000000 - 0x9FFFFFFF)
    {0x80000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs512MB, .SRD = 0, .B = 1 , .C = 0, .S = 1, .TEX = 5, .AP = cMpuFullAccess, .XN = 0}}}},

    /// Region 7  -- N ,   S,  NC,  X ,  256MB (0xA0000000 - 0xAFFFFFFF)
    {0xA0000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs256MB, .SRD = 0, .B = 0 , .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0}}}},

    /// Region 8  -- SO,   S,       XN,  128MB (0xD0000000 - 0xD7FFFFFF)
    {0xD0000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs128MB, .SRD = 0, .B = 0 , .C = 0, .S = 1, .TEX = 0, .AP = cMpuFullAccess, .XN = 1}}}},
    /// Region 9  -- SO,   S,       XN,  4MB   (0xD8000000 - 0xD83FFFFF)
    {0xD8000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs4MB,   .SRD = 0, .B = 0 , .C = 0, .S = 1, .TEX = 0, .AP = cMpuFullAccess, .XN = 1}}}},

    /// Region 10 -- N ,   S,  NC,  X ,  1MB   (0xD8400000 - 0xD84FFFFF)
    {0xD8400000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs1MB,   .SRD = 0, .B = 0 , .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0}}}},
    /// Region 11 -- N ,   S,  NC,  X ,  16MB  (0xD9000000 - 0xD9FFFFFF)
    {0xD9000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs16MB,  .SRD = 0, .B = 0 , .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0}}}},
    /// Region 12 -- N ,   S,  NC,  X ,  8MB   (0xDB000000 - 0xDB7FFFFF)
    {0xDB000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs8MB,   .SRD = 0, .B = 0 , .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0}}}},
    /// Region 13 -- N ,   S,  NC,  X ,  4KB   (0xDBC20000 - 0xDBC20FFF)
    {0xDBC20000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs4KB,   .SRD = 0, .B = 0 , .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0}}}},
    /// Region 14 -- SO,   S,       X ,  64MB  (0xDC000000 - 0xDFFFFFFF)
    {0xDC000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs64MB,  .SRD = 0, .B = 0 , .C = 0, .S = 1, .TEX = 0, .AP = cMpuFullAccess, .XN = 0}}}},

    /// Region 15 -- SO,   S,       XN,  512MB (0xE0000000 - 0xFFFFFFFF)
    {0xE0000000, {.M7 = {.b = {.EN = 1, .SIZE = cMrs512MB, .SRD = 0, .B = 0 , .C = 0, .S = 1, .TEX = 0, .AP = cMpuFullAccess, .XN = 1}}}}
};

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
///< Defines the num of regions
#define NUMBER_Of_MPU_REGIONS   (sizeof(mpuRegionTable) / sizeof(MpuRegionTable_t))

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
    @brief MPU initialization.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Mpu_OneTimeInit(void)
{
    Error_t error;

    error = HalMpu_OneTimeInit(mpuRegionTable, NUMBER_Of_MPU_REGIONS);
    if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogNone, ("Cluster-%d Core-%d\n MPU initialization error 0x%x",
                                            HalCpu_GetClusterId(), HalCpu_GetCoreId(), error));
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
