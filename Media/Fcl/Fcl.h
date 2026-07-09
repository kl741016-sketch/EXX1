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
* @file Fcl.h
*
* <Header files of FCL>
*
***********************************************************************************/
#pragma once
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "NandPkg.h"
#include "BuildPkg.h"
#include "HalDsm.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define MAX_FCT_ERROR_NUM           ((NAND_AUS_PER_PAGE * NAND_SUBPAGES_PER_WL * NAND_PLANES) + 1) // 2 Plane: 24 + 1, 4 Plane: 48 + 1 (total AUs + 1 CMD)
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
///  @brief AU Retry Information type
typedef struct
{
    uint32_t recipeIdx;                                     ///< Recipe Index to be used for read recovery
    uint32_t curItr;                                        ///< Current itteration step
}AuRetryInfo_t;

///  @brief AU Retry Inforamtion Context type
typedef struct
{
    AuRetryInfo_t auRetryInfo[NAND_AUS_PER_WL*NAND_PLANES];    ///< AU rerty information
} AuRetryInfoCtx_t;

///  @brief IO Attributes type
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t trackId                                  : 11; ///< Track ID
        uint32_t nandCmdMode                              : 2;  ///< NAND command mode (0:Normal, 1:Long(Raw), 1:Page Register to/from Host)
        uint32_t dataRateMode                             : 1;  ///< 0: SDR mode, 1: DDR mode
        uint32_t suspendEnable                            : 1;  ///< 0: Disable susupend, 1: Enable suspend
        uint32_t descPriority                             : 1;  ///< Enable or disable selective abort
        uint32_t enSelAbort                               : 1;  ///< Descriptor Priority
        uint32_t RSVD0                                    : 15; ///< Resvered for the future
    } bits;
} IoAttributes_t;
