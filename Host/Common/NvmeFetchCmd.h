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

#pragma once

//=============================================================================
//
//! @file
//! @brief NVME module middle layer APIs
//!
//=============================================================================
#include "SysTypes.h"
#include "ErrorCodes.h"
//#include "HalIrq.h"
#include "NvmeSramData.h"
#include "HalNvmeCmdf.h"
#include "HalNvmeFwia.h"
#include "NvmeIoCmds.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
static const uint32_t cCommandIndexMask  = 0x01FF;       ///<BIT 0 - BIT 16 accommodate 512 IO commands
static const uint32_t cFunctionIndexMask = 0x0FF0000;    ///<BIT 16 - BIT 23 accommodate 256 VF
static const uint32_t cFuncQueueIndexMask = 0xFF000000;    ///<BIT 24 - BIT 31 accommodate 128 Queue
static const uint32_t cFunctionIndexShiftBit = 16;
static const uint32_t cFunctionQueueIndexShiftBit = 24;       ///<BIT 24 - BIT 31 function Queue ID

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define INVALID_NVME_CID                        0xFFFF
#define NVME_GET_HOST_COMMAND_INDEX(ID)         ( (ID) & cCommandIndexMask)
#define NVME_GET_FUNCTION_INDEX(ID)             (((ID) & cFunctionIndexMask) >> cFunctionIndexShiftBit)
#define NVME_GET_FUNCQUEUE_INDEX(ID)            (((ID) & cFuncQueueIndexMask) >> cFunctionQueueIndexShiftBit)

#define NVME_GET_COMMAND_INDEX(FID, ID)         ((FID << cFunctionIndexShiftBit) | ID)
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef uint32_t NvmeCmdId_t;        ///< command Identifier (by Mdl)

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    @brief Get a Mdl command id and base address of an FW admin command from Command FIFO or Command CQ

    @param[in] pFwAdmin    pointer of FW admin command base address

     @return    Mdl   Mdl command Id
**/
//-----------------------------------------------------------------------------
NvmeCmdId_t Nvme_PopAdminCommand(NvmeFwAdmCmd_t** pFwAdmin);

//-----------------------------------------------------------------------------
/**
    @brief NVMe Fetch module initialization

    @param[in]  mode         the command format mode
    @param[in]  entrySize    the structure size of the FW IO Command entry
    @param[in]  fdbm         CMDF fetch DW bitmap in Mixed Format Mode

    @return     N/A
**/
//-----------------------------------------------------------------------------
void Nvme_InitFetchMode(NvmeCmdfCmdFmtMode_t mode, uint8_t entrySize, uint32_t fdbm);

//-----------------------------------------------------------------------------
/**
    @brief Increase Admin CQ read pointer

    @param[in]  none

    @return None
**/
//-----------------------------------------------------------------------------
void Nvme_IncreaseAdminCqReadPointer(void);

//-----------------------------------------------------------------------------
/**
    @brief Increase IO CQ read pointer

    @param[in]  none

    @return None
**/
//-----------------------------------------------------------------------------
void Nvme_IncreaseIoCqReadPointer(void);

//-----------------------------------------------------------------------------
/**
    @brief Brief Get Admin Command queue base address

    @param[in]  none

    @return command queue base address
**/
//-----------------------------------------------------------------------------
uint32_t Nvme_GetAdminCqBaseAddress(void);

//-----------------------------------------------------------------------------
/**
    @brief Brief Get IO Command queue base address

    @param[in]  none

    @return Command queue base address
**/
//-----------------------------------------------------------------------------
uint32_t Nvme_GetIoCqBaseAddress(void);

//-----------------------------------------------------------------------------
/**
    @brief Brief Check whether the Admin Cq mode is enabled

    @param[in]  none

    @return true:enable; false:not enable
**/
//-----------------------------------------------------------------------------
bool Nvme_IsAdminCqModeEnable(void);

//-----------------------------------------------------------------------------
/**
    @brief Brief Check whether the Admin Cq mode is enabled

    @param[in]  none

    @return true:enable; false:not enable
**/
//-----------------------------------------------------------------------------
bool Nvme_IsIoCqModeEnable(void);
