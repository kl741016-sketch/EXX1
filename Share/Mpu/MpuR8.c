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
* @file Mpu.c
*
* The MPU module APIs source file.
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
/// @brief MPU settings for all regions
/// +-------------------------------------------------------------------------------+
/// |  TEX[2:0]    C  B  Description                Memory type          Shareable  |
/// +-------------------------------------------------------------------------------+
/// |                                                                               |
/// |   000        0  0  Strongly Ordered           Strongly Ordered     Yes        |
/// |   000        0  1  Shareable                  Device               Yes        |
/// |   000        1  X  Reserved                   -                    -          |
/// |   001        0  0  Outer/Inner, Noncache      Normal               S bit(a)   |
/// |   001        0  1  Reserved                   -                    -          |
/// |   001        1  0                                                             |
/// |   001        1  1  Outer/Inner, Write-Back,   Normal               S bit(a)   |
/// |                      Write-Allocate                                           |
/// |   010        0  0  Non-Shareable              Device               No         |
/// |   010        0  1  Reserved                   -                    -          |
/// |   010        1  X  Reserved                                                   |
/// |   011        X  X  Reserved                                                   |
/// |                                                                               |
/// |   1BB        A  A  Cacheable memory:                                          |
/// |                                                                               |
/// |   AA (b)     Inner policy, see below                                          |
/// |   BB (b)     Outer policy, see below                                          |
/// |                                                                               |
/// |     00 Non-Cacheable;                                                         |
/// |     01 Write-Back, Write-Allocate;                                            |
/// |     1X Reserved                                                               |
/// |                                                                               |
/// +-------------------------------------------------------------------------------+
/// |  NOTES: (a) Region is shareable if S=1, Non-Shareable if S=0                  |
/// |         (b) Encoding for these bits:                                          |
/// |             00=Non-Cacheable; 01=Write Back, Write Allocate; 1X=Reserved      |
/// +-------------------------------------------------------------------------------+
static const MpuRegionTable_t mpuRegionTable[] =
{
    /// Region 0  -- D,  S,  NC,  XN,  4GB      [ Default         ]
    {0x00000000, {.R8 = {{.B = 1, .C = 0, .S = 1, .TEX = 0, .AP = cMpuFullAccess, .XN = 1},
                         {.enable = 1, .size = cMrs4GB}}}},

    /// Region 1  -- N,  NS,  NC,  X,  128KB    (0xFFFE0000 - 0xFFFFFFFF)
    {0xFFFE0000, {.R8 = {{.B = 0, .C = 0, .S = 0, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs128KB}}}},
    /// Region 2  -- N,  NS,  NC,  X,  16MB     (0xFB000000 - 0xFB3FFFFF)
    {0xFB000000, {.R8 = {{.B = 0, .C = 0, .S = 0, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs16MB}}}},

    /// Region 3  -- SO,  S,      XN,  64MB     (0xF4000000 - 0xF7FFFFFF)
    {0xF4000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 0, .AP = cMpuFullAccess, .XN = 1},
                         {.enable = 1, .size = cMrs64MB}}}},
    /// Region 4  -- SO,  S,      XN,  16MB     (0xF3000000 - 0xF3FFFFFF)
    {0xF3000000, {.R8 = {{.B = 0,  .C = 0, .S = 1, .TEX = 0, .AP = cMpuFullAccess, .XN = 1},
                         {.enable = 1, .size = cMrs16MB}}}},

    /// Region 5  -- SO,  S,      XN,  256MB    (0xE0000000 - 0xEFFFFFFF)
    {0xE0000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 0, .AP = cMpuFullAccess, .XN = 1},
                         {.enable = 1, .size = cMrs256MB}}}},

    /// Region 6  -- N,  S,   C,  X,   256MB    (0xD0000000 - 0xDFFFFFFF)
    {0xD0000000, {.R8 = {{.B = 1, .C = 0, .S = 1, .TEX = 5, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs256MB}}}},
    /// Region 7  -- N,  S,  NC,  X,   256MB    (0xC0000000 - 0xCFFFFFFF)
    {0xC0000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs256MB}}}},
    /// Region 8  -- N,  S,  NC,  X,    1GB     (0x80000000 - 0xBFFFFFFF)
    {0x80000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs1GB}}}},
    /// Region 9  -- N,  S,  NC,  X,     1GB     (0x40000000 - 0x7FFFFFFF)
    {0x40000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs1GB}}}},
    /// Region 10 -- N,  S,  NC,  X,   512MB    (0x20000000 - 0x3FFFFFFF)
    {0x20000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs512MB}}}},

    /// Region 11  -- SO, S,      X,   64MB    (0x1C000000 - 0x1FFFFFFF)
    {0x1C000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 0, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs64MB}}}},
    /// Region 12  -- N,  S,  NC,  X,   16MB    (0x1B000000 - 0x1BFFFFFF)
    {0x1B000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs16MB}}}},
    /// Region 13  -- N,  S,  NC,  X,   16MB    (0x19000000 - 0x19FFFFFF)
    {0x19000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs16MB}}}},
    /// Region 14  -- N,  S,  NC,  X,   16MB    (0x1A000000 - 0x1AFFFFFF)
    {0x1A000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs16MB}}}},
    /// Region 15  -- N,  S,  NC,  X,    1MB    (0x18400000 - 0x184FFFFF)
    {0x18400000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs1MB}}}},

    /// Region 16  -- SO, S,      XN,    4MB    (0x18000000 - 0x183FFFFF)
    {0x18000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 0, .AP = cMpuFullAccess, .XN = 1},
                         {.enable = 1, .size = cMrs4MB}}}},
    /// Region 17  -- SO, S,      XN,  128MB    (0x10000000 - 0x17FFFFFF)
    {0x10000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 0, .AP = cMpuFullAccess, .XN = 1},
                         {.enable = 1, .size = cMrs128MB}}}},

    /// Region 18  -- N,  S,  NC,  X,  128MB    (0x08000000 - 0x0FFFFFFF)
    {0x08000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs128MB}}}},

    /// Region 19  -- N,  S,  NC,  X,  256KB    (0x02000000 - 0x0203FFFF)
    {0x02000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs256KB}}}},
    /// Region 20  -- N,  S,  NC,  X,  256KB    (0x01000000 - 0x0103FFFF)
    {0x01000000, {.R8 = {{.B = 0, .C = 0, .S = 1, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs256KB}}}},

    /// Region 21  -- N,  NS,  NC,  X,  16MB    (0x00000000 - 0x00FFFFFF)
    {0x00000000, {.R8 = {{.B = 0, .C = 0, .S = 0, .TEX = 1, .AP = cMpuFullAccess, .XN = 0},
                         {.enable = 1, .size = cMrs16MB}}}},

    /// Region 22  --   [ DISABLED        ]
    {0x00000000, {.R8 = {{.B = 0, .C = 0, .S = 0, .TEX = 0, .AP = cMpuNoAccessAllowed, .XN = 0},
                         {.enable = 0, .size = cMrsInvalid}}}},
    /// Region 23  --   [ DISABLED        ]
    {0x00000000, {.R8 = {{.B = 0, .C = 0, .S = 0, .TEX = 0, .AP = cMpuNoAccessAllowed, .XN = 0},
                         {.enable = 0, .size = cMrsInvalid}}}}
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
    if(error != cEcNoError)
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
