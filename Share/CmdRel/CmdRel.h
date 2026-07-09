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
* @file Cpu.h
*
* The Cpu module APIs header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "ErrorCodes.h"
#include "MessageTypes.h"
#include "CacheInc.h"
#include "Multichunk.h"
#include "HalNvmeCsrm.h"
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

#define FWIA_CHK_XFER_DONE(QINFO) \
({ \
    uint16_t index = INVALID_NVME_CID; \
    if (QINFO != NULL) \
    { \
        NvmeFwiaCqCcDtdEntry_t* pEntry = (NvmeFwiaCqCcDtdEntry_t*)FWIA_POP_CQ_ENTRY(QINFO, 1); \
        if (pEntry != NULL) \
        { \
            index = (uint16_t)(pEntry->cmdIdx); \
            HALNVME_FWIA_UPDT_CQ_RPTR(QINFO, 1); \
        } \
    } \
    else \
    { \
        if (!HalNvme_CsrmIsDtdFifoEmpty()) \
        { \
            index = (uint16_t)HalNvme_CsrmPopCmdIndexFromDtdFifo(); \
        } \
    } \
    index; \
})
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
ATTR_ALWAYS_INLINE Error_t TransferOne(MsgRW_t* pCtx, HalFwQueueMgr_t *pQueueInfo, MultiChunkRequest_t* pMultiChunkRequest);
HalFwQueueMgr_t* Fwia_InitSq(uint32_t qIndex, uint32_t entrySize, uint32_t entryCnt);
HalFwQueueMgr_t *Fwia_InitCq(uint32_t qIndex, uint32_t cqEntryNum);
Error_t Fwia_PresetIoCmdQueue(HalFwQueueMgr_t *pQueueInfo);
/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
