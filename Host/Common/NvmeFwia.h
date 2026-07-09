// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This file contains information that is confidential and proprietary to Marvell
//  International Ltd. Commercial use of this code is subject to licensing terms
//  and is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates. Distribution subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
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
#include "HalNvme.h"
#include "HalFwQueueMgr.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#define FWIA_EN                                 true
#define FWIA_IN_IDS                             false
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
 *  @brief Enable FWIA engine
 *
 *  @param[in]  enable      enable/disable FWIA
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeFwia_Enable(bool enable);

//-----------------------------------------------------------------------------
/**
 *  @brief Init the specified CQ of SQ/CQ pairs
 *
 *  @param[in]  cqType              cAdminCmdCq or cIoCmdCq
 *  @param[in]  entrySize           Admin command struct size(16 DW) or IO command struct size in DW unit
 *  @param[in]  cqEntryNum          CQ cmd count.
 *
 *  @return     queue mgr address if success; Null if failed
**/
//-----------------------------------------------------------------------------
HalFwQueueMgr_t *NvmeFwia_InitStandaloneCq(StandaloneCqType_t cqType, uint32_t entrySize, uint32_t cqEntryNum);

//-----------------------------------------------------------------------------
/**
 *  @brief Init the specified SQ of SQ/CQ pairs
 *
 *  @param[in]  qIndex          SQ/CQ pair Index. (0 to 11)
 *  @param[in]  entrySize       SQ entry Size.in unit of DWs. It's the sizeof the specified cmd/4
 *  @param[in]  entryCnt        SQ entry count.
 *
 *  @return     queue mgr address if success; Null if failed
**/
//-----------------------------------------------------------------------------
HalFwQueueMgr_t * NvmeFwia_InitSq(uint32_t qIndex, uint32_t entrySize, uint32_t entryCnt);

//-----------------------------------------------------------------------------
/**
 *  @brief Init the specified CQ of SQ/CQ pairs
 *
 *  @param[in]  qIndex          SQ/CQ pair Index. (0 to 11)
 *  @param[in]  cqEntryNum      CQ cmd count.
 *  @param[in]  enBroadcast     Enable Broadcast CQ.
 *
 *  @return     queue mgr address if success; Null if failed
**/
//-----------------------------------------------------------------------------
HalFwQueueMgr_t *NvmeFwia_InitCq(uint32_t qIndex, uint32_t cqEntryNum, bool enBroadcast);

//-----------------------------------------------------------------------------
/**
 *  @brief Preset Common HW IO CMD data in HW IO CMD SQ
 *      Common IO cmd sq. Preset NvmeHwIoCmdDw0, NvmeHwIoCmdDw1 and rca/wca
 *
 *  @param[in]  pQueueInfo      SQ information
 *
 *  @return     Error code      cEcNoError: No Error
 *                              cEcIllegalRequest: Queueinfo error
**/
//-----------------------------------------------------------------------------
Error_t NvmeFwia_PresetIoCmdQueue(HalFwQueueMgr_t *pQueueInfo);

//-----------------------------------------------------------------------------
/**
 *  @brief Preset Read HW IO CMD data in HW IO CMD SQ
 *      In Ids mode read cmd sq. Preset NvmeHwIoCmdDw0_t and rca
 *
 *  @param[in]  pQueueInfo      SQ information
 *
 *  @return     Error code      cEcNoError: No Error
 *                              cEcIllegalRequest: Queueinfo error
**/
//-----------------------------------------------------------------------------
Error_t NvmeFwia_PresetHwllReadCmdQueue(HalFwQueueMgr_t *pQueueInfo);

//-----------------------------------------------------------------------------
/**
 *  @brief Preset IO MR SQ data
 *        When use HW IO CQE mode.Preset dw3, dw4 of the mr fifo
 *
 *  @param[in]  pQueueInfo      SQ information
 *
 *  @return     Error code      cEcNoError: No Error
 *                              cEcIllegalRequest: Queueinfo error
**/
//-----------------------------------------------------------------------------
Error_t NvmeFwia_PresetMrCmdQueue(HalFwQueueMgr_t *pQueueInfo);
