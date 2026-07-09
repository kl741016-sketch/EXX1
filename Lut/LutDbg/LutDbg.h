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
//! @file EngineDbg.h
*
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "BuildPkg.h"
#include "MemAlloc.h"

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

/***********************************************************************************
*                                                                                  *
* Data type definitions: typedef, struct or class                                  *
*                                                                                  *
***********************************************************************************/
/// Debug Mode
enum
{
    DATA_DBG_MODE_SINGLE_PLANE = B_0,
    DATA_DBG_MODE_MULTI_PLANE  = (DATA_DBG_MODE_SINGLE_PLANE << 1),
    DATA_DBG_MODE_SLC          = (DATA_DBG_MODE_MULTI_PLANE  << 1),
    DATA_DBG_MODE_ECC_SCAN     = (DATA_DBG_MODE_SLC          << 1),
    DATA_DBG_MODE_CNT          = (DATA_DBG_MODE_ECC_SCAN     << 1)
};

//// TODO: Add Debug Command ENUM
enum
{
    DATADBG_CMD_ERASE = 0,          //0
    DATADBG_CMD_WRITE,              //1
    DATADBG_CMD_READ,               //2
    DATADBG_CMD_ERASEALL,           //3
    DATADBG_CMD_WRITEBLK,           //4
    DATADBG_CMD_READBLK,            //5
    DATADBG_CMD_ECCSCAN,            //6
    DATADBG_CMD_COUNT,
};

typedef struct
{
    uint32_t  EIBB[256][4];
    uint32_t  SIBB[256][4];
} RecordWbkCnt_t;

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// Record Bad Block Cnt in initial
extern RecordWbkCnt_t gRecordWbkCnt;

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void     LutDbg_OneTimeInit(void);
void     Dbg_ScanDefect(void);
uint16_t Dbg_Erase(uint32_t mode, uint16_t die, uint16_t pmaCnt, uint8_t waitJob);
void     Dbg_EraseAll(uint32_t mode);
void     Dbg_Read(uint32_t mode, uint32_t die, uint8_t plane, uint32_t block, uint32_t page);
void     Dbg_Write(uint32_t mode, uint32_t die, uint8_t plane, uint32_t block, uint32_t page);
void     Dbg_ReadBlock(uint32_t mode, uint32_t die, uint8_t plane, uint32_t block);
void     Dbg_WriteBlock(uint32_t mode, uint32_t die, uint8_t plane, uint32_t block);
void     Dbg_RWPage(uint16_t opCode, uint32_t mode, uint32_t die, uint8_t Plane, uint32_t block, uint32_t page);
void     Dbg_GenPattern(uint16_t opCode, uint32_t mode);
void     Dbg_DumpPattern(uint16_t opCode, uint32_t mode);
void     Dbg_EccScanDump(uint32_t mode, uint32_t die, uint8_t targetplane, uint32_t block);
void     LutDbg_Center(uint16_t opCode, uint32_t mode, uint32_t die, uint8_t plane, uint32_t block, uint32_t page);