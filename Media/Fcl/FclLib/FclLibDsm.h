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
#pragma once

/***********************************************************************************
*
* @file FclLibDsm.h
*
* <Middle Layer to interact with DSM between the upper layer firmware and HAL>
*
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalDsm.h"
#include "Media.h"
#include "Fio.h"

/**********************************************************************************
* *                                                                               *
* Constant Definitions *                                                          *
* *                                                                               *
***********************************************************************************/

/**********************************************************************************
* *                                                                               *
* Macros Definitions *                                                            *
* *                                                                               *
***********************************************************************************/
#define DSM_DESC_QUEUE_SIZE                             (MAX_NUM_OF_FCL_CMD * 17 * sizeof(uint32_t) + sizeof(HalFwQueueMgr_t))

#define DSM_HLBA_QUEUE_ENTRY_CNT                        (64)
#define DSM_HLBA_QUEUE_SIZE                             (DSM_HLBA_QUEUE_ENTRY_CNT * sizeof(DsmHlbaDataEntryBase_t) + sizeof(HalFwQueueMgr_t))

#if (LOADER  == DISABLE)
    #if(_NAND_TYPE_ == NAND_3DTLC_2PL)
    #define DSM_SQ_AUX_QUEUE_ENTRY_CNT                  ((MAX_NUM_OF_FCL_CMD / 2) * NAND_AUS_PER_PAGE * NAND_BITS_PER_CELL * NAND_PLANES * MEDIA_METADATA_SIZE)
    #else
    #define DSM_SQ_AUX_QUEUE_ENTRY_CNT                  ((MAX_NUM_OF_FCL_CMD / 3) * NAND_AUS_PER_PAGE * NAND_BITS_PER_CELL * NAND_PLANES * MEDIA_METADATA_SIZE)
    #endif
#else
    #define DSM_SQ_AUX_QUEUE_ENTRY_CNT                  (MAX_NUM_OF_FCL_CMD * MEDIA_METADATA_SIZE)
#endif
#define DSM_SQ_AUX_QUEUE_SIZE                           (DSM_SQ_AUX_QUEUE_ENTRY_CNT + sizeof(HalFwQueueMgr_t))

#define DSM_EC_CONFIG_QUEUE_ENTRY_CNT                   (64)
#define DSM_EC_CONFIG_QUEUE_SIZE                        (DSM_EC_CONFIG_QUEUE_ENTRY_CNT * sizeof(DsmEcConfigureEntry_t) + sizeof(HalFwQueueMgr_t))

#define DSM_TRK_COMPL_QUEUE_ENTRY_CNT                   (MAX_NUM_OF_FCL_CMD)
#define DSM_TRK_COMPL_QUEUE_SIZE                        (DSM_TRK_COMPL_QUEUE_ENTRY_CNT * sizeof(DsmTrackCompletionEntry_t) + sizeof(HalFwQueueMgr_t))

#define DSM_CQ_AUX_QUEUE_ENTRY_CNT                      (MAX_NUM_OF_FCL_CMD)
#define DSM_CQ_AUX_QUEUE_SIZE                           (DSM_CQ_AUX_QUEUE_ENTRY_CNT * sizeof(DsmCqAuxDataEntryBase_t) + sizeof(HalFwQueueMgr_t))

#define DSM_ADMIN_DATA_QUEUE_ENTRY_CNT                  64
#define DSM_ADMIN_DATA_QUEUE_SIZE                       (DSM_ADMIN_DATA_QUEUE_ENTRY_CNT * sizeof(DsmCqAdminDataEntry_t) + sizeof(HalFwQueueMgr_t))

#define DSM_NOTI_QUEUE_ENTRY_CNT                        64
#define DSM_NOTI_QUEUE_SIZE                             (DSM_NOTI_QUEUE_ENTRY_CNT * sizeof(DsmNotiEntry_t) + sizeof(HalFwQueueMgr_t))

#define DSM_ERROR_QUEUE_ENTRY_CNT                       64
#define DSM_ERROR_QUEUE_SIZE                            (DSM_ERROR_QUEUE_ENTRY_CNT * sizeof(DsmErrorEntry_t) + sizeof(HalFwQueueMgr_t))

#define DSM_MAX_SQ_CQ_PACKS_CNT                         12
#define USER_SQ_PACKS_CNT                               1
#define USER_CQ_PACKS_CNT                               1

#define DSM_MAX_ABORT_REQ_CMPL_CNT                      4
#define USER_ABORT_REQ_QUEUE_CNT                        1
#define DSM_ABORT_REQ_QUEUE_ENTRY_CNT                   16
#define DSM_ABORT_REQ_QUEUE_SIZE                        (DSM_ABORT_REQ_QUEUE_ENTRY_CNT * sizeof(DsmArqEntry_t) + sizeof(HalFwQueueMgr_t))

#define USER_ABORT_CMPL_QUEUE_CNT                       1
#define DSM_ABORT_CMPL_QUEUE_ENTRY_CNT                  16
#define DSM_ABORT_CMPL_QUEUE_SIZE                       (DSM_ABORT_CMPL_QUEUE_ENTRY_CNT * sizeof(DsmAcqEntry_t) + sizeof(HalFwQueueMgr_t))

#define DSM_TOTAL_HW_QUEUE_SIZE                         (DSM_DESC_QUEUE_SIZE + DSM_HLBA_QUEUE_SIZE + DSM_SQ_AUX_QUEUE_SIZE + DSM_EC_CONFIG_QUEUE_SIZE + \
                                                         DSM_TRK_COMPL_QUEUE_SIZE + DSM_CQ_AUX_QUEUE_SIZE + \
                                                         DSM_ADMIN_DATA_QUEUE_SIZE + DSM_NOTI_QUEUE_SIZE + DSM_ERROR_QUEUE_SIZE + \
                                                         DSM_ABORT_REQ_QUEUE_SIZE + DSM_ABORT_CMPL_QUEUE_SIZE)

#define DSM_MAX_HW_QUEUE_SIZE_PER_CPU                   (65536 / (BE_CPU_NUM))
COMPILE_ASSERT(((DSM_TOTAL_HW_QUEUE_SIZE / 4) <= DSM_MAX_HW_QUEUE_SIZE_PER_CPU), "DSM queue size limited to (65536 / BE_CORES) bytes only!");

/*******************************************************************************
* *                                                                            *
* Data type definitions: typedef, struct or class *                            *
* *                                                                            *
*******************************************************************************/
typedef struct
{
    HalFwQueueMgr_t* pDescQueue;
    HalFwQueueMgr_t* pHlbaQueue;
    HalFwQueueMgr_t* pSqAuxDataQueue;
    HalFwQueueMgr_t* pEcConfigQueue;
} FclLibDsmSq_t;

typedef struct
{
    HalFwQueueMgr_t* pTrkCmplQueue;
    HalFwQueueMgr_t* pCqAuxDataQueue;
    HalFwQueueMgr_t* pAdminDataQueue;
    HalFwQueueMgr_t* pNotiQueue;
    HalFwQueueMgr_t* pErrorQueue;
} FclLibDsmCq_t;

typedef struct
{
    FclLibDsmSq_t sqPacks[USER_SQ_PACKS_CNT];
    FclLibDsmCq_t cqPacks[USER_CQ_PACKS_CNT];
    HalFwQueueMgr_t* abortReqQueue;
    HalFwQueueMgr_t* abortCmplQueue;
} FclLibDsmQueueMgr_t;

/*******************************************************************************
* *                                                                            *
* Exported variable reference *                                                *
* *                                                                            *
*******************************************************************************/
extern FclLibDsmQueueMgr_t gFclDsmQueueMgr;

/*******************************************************************************
* *                                                                            *
* Exported function reference *                                                *
* *                                                                            *
*******************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief this fucntion is used to initialize the DSM SQ and CQ packs for current _CORE_

    @param[in]                            void

    @return                               none
**/
//-----------------------------------------------------------------------------
void FclLib_DsmInitQueue(void);
