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
#include "HalNvme.h"
#include "ErrorCodes.h"
#include "Host.h"
#include "Ipc.h"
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
#define MRQ_ENTRY_CNT                       32
#define BE_WRITE_DONE_QUEUE_ENTRY_CNT       (NUMBER_OF_HW_IO_CMD)
#define BE_WRITE_DONE_BIT                   (BIT(2))

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
typedef struct NvmeCmplEntry_t
{
    NvmeSdb_t sdb;
    XferEoc_t eoc;
} NvmeCmplEntry_t;

extern HalFwQueueMgr_t* gNvmeFwiaBeWrDoneSqMgr;
extern HalFwQueueMgr_t* gNvmeFwiaBeWrDoneCqMgr;
//-----------------------------------------------------------------------------
/**
    @brief Init Manual request queue pair

    @param[in]  qIndex      Queue Index

    @return None
**/
//-----------------------------------------------------------------------------
void Nvme_InitManualRequestQueuePair(uint32_t qIndex);

//-----------------------------------------------------------------------------
/**
    Complete command.\n
     - Send EoC to host if auto EoC is disabled or in case of any error.\n
     - Release host command queue.\n

    @param[in]  cmdId               hardware command identifier
    @param[in]  pSdb                Status data buffer pointer
    @param[in]  cmdError            Command Error Status
    @param[in]  isIoCmd             admin cmd or io cmd
    @param[in]  isAutoEoc           Auto-EOC or Mannual EOC

    @return                         cEcNoError: No error
                                    cEcOutOfResources: No valid mcq index or mcq entry
**/
//-----------------------------------------------------------------------------
// Error_t NvmeCmd_Complete(uint32_t cmdId, NvmeSdb_t *pSdb, Error_t cmdError, bool isIoCmd, bool isAutoEoc);
Error_t NvmeCmd_Complete(uint32_t cmdId, NvmeSdb_t *pSdb, Error_t cmdError, bool isIoCmd, bool needReleaseCiabm);
//-----------------------------------------------------------------------------
/**
    @brief Release command's manual CQ request ID.

    @param[in] cmdId      host command index

    @return None
**/
//-----------------------------------------------------------------------------
void NvmeMrq_ReleaseCmdMcqId(uint32_t cmdId);

//-----------------------------------------------------------------------------
/**
    @brief Release specified command's manual CQ request ID

    @param[in] cmdId      manual CQ request index

    @return None
**/
//-----------------------------------------------------------------------------
void NvmeMrq_ReleaseMcq(uint8_t mcqId);

//-----------------------------------------------------------------------------
/**
    @brief Repost command's manual CQ request.

    @param[in] cmdId      manual CQ request index

    @return None
**/
//-----------------------------------------------------------------------------
void NvmeMrq_RepostMcq(uint8_t mcqId);

//-----------------------------------------------------------------------------
/**
    @brief Reset Repost bimap

    @param[in] None

    @return None
**/
//-----------------------------------------------------------------------------
void NvmeMrq_ResetRepostBitmap(void);

//-----------------------------------------------------------------------------
/**
    @brief Update MCQ in use bitmap for FWIA mode and release the CQ done's command resource.

    @param[in] None

    @return None
**/
//-----------------------------------------------------------------------------
void NvmeMrq_UpdateMcqIdexByFwia(void);

//-----------------------------------------------------------------------------
/**
    @brief Set status according to the error code

    @param[in]  pSdb      pointer to command status block
    @param[in]  error     error code

    @return host command handler function pointer
**/
//-----------------------------------------------------------------------------
void SetStatusFromErrorCode(NvmeSdb_t* pSdb, Error_t error);

void InitBeWriteDoneQueuePair(void);
