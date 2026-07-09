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
* @file MrvlVuCmd.h
*
* The Marvell Standard VU command header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "DeviceTypes.h"
#include "ErrorCodes.h"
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
/// NVMe VS command definition
typedef enum
{
    cVscFclTestCmd  = 0x620,        ///< FCL Test Command Group
    cVscFtlTestCmd,                 ///< FTL Test Command Group
    cVscNandCharCmd,                ///< Nand Characterization Command Group
    cVscHostTestCmd,                ///< Host Test Command group
    // IPC Admin command
    cVscLast        = 0x6FF,        ///< Last valid VU command group in Exerciser
    cVscInvalid
} VscSubOpCode_t;

///@Brief Marvell NVMe VU command CDB
typedef struct MrvlVuCdb_t
{
    uint16_t subOpc;            ///< Sub OpCode, 0x620~0x6FF are dedicated for Exerciser
    uint8_t  rsvd[510];         ///< Reserved for specific usage
}MrvlVuCdb_t;
COMPILE_ASSERT(sizeof(MrvlVuCdb_t)==512,"MrvlVuCdb_t == 512 bytes");

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

