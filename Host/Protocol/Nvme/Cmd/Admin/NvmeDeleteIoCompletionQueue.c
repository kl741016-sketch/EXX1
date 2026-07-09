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
/*******************************************************************************//**
*
* @file NvmeDeleteCompletionQueue.c
*
* NVMe Delete completion Queue Source file
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "HalNvmeController.h"
#include "HalNvmeCreg.h"
#include "NvmeCmds.h"
#include "NvmeAdminCommands.h"
#include "NvmeStatusCodes.h"
#include "Debug.h"
#include "AdminProcessorIpc.h"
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
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/// @brief NVMe Admin Command structure - Delete I/O Completion Queue
typedef struct
{
    AdminCommandCommon_t DW9_0;     ///< DW9..0

    uint32_t QID        :16;        ///< Queue Identifier (DW10 bits[15:0])
    uint32_t reserved10 :16;        ///< Reserved (DW10 bits[31:16])

    uint32_t reserved11[5];         ///< DW15..11
} NvmeAdminDeleteIoCqCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminDeleteIoCqCommand_t) == 64, "NVMe command size shall be 64");

/***********************************************************************************
* *                                                                                *
* Private Function Proto-type Definitions *                                        *
* *                                                                                *
***********************************************************************************/
static Error_t DeleteIoCompletionQueue(uint16_t fid, uint32_t cqId);
static void SyncUpDelCqInfoToProtocolCore(uint16_t fid, uint32_t cqId);
/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Function Proto-type Without Header Include                              *
*                                                                                  *
***********************************************************************************/
#if CO_SUPPORT_VIRTUALIZATION
extern uint32_t Nvme_GetNumberOfQueuePerFunc(uint32_t funId, bool IsVIResource);
#else
extern uint32_t Nvme_GetNumberOfQueuePerFunc(void);
#endif

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief Nvme admin command Delete I/O completion queue - Admin 04h

    @param[in]  pHostCmd   Host command queue pointer

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_DeleteIoCompletionQueue(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminDeleteIoCqCommand_t* pNvmeAdminCmd;
    uint16_t funId;

    /// Get function Id, each function have its own controller attribute
    funId = NVME_GET_FUNCTION_INDEX(pHostCmd->ctx.cmdId);
    pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminDeleteIoCqCommand_t*, NvmeCmd_GetAdminCmdPointer());

    //Debug_Log(cLogHostNonRw, cLogInfo,("%s FID=%2X CmdId=%x CQID=%4X\n", __FUNCTION__, funId, pHostCmd->ctx.cmdId, pNvmeAdminCmd->QID));
    Debug_Log(cLogHostNonRw, cLogInfo,("[CMD ] %s FID=%2X CQID=%4X\n", "DeleteIoCQ", funId, pNvmeAdminCmd->QID));

    if (pNvmeAdminCmd->DW9_0.NSID != 0)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    pHostCmd->ctx.error = DeleteIoCompletionQueue(funId, pNvmeAdminCmd->QID);
}

//-----------------------------------------------------------------------------
/**
    @brief Delete I/O completion queue

    @param[in]  pHostCmd   Host command queue pointer

    @return                cEcNoError: command execute successfully
                           Nvme_MakeCommandSpecificErrorCode(cInvalidQueueIdentifier...): Invalid Queue Identifier
                           Nvme_MakeCommandSpecificErrorCode(cInvalidQueueDeletion...): Invalid Queue Deletion
**/
//-----------------------------------------------------------------------------
static Error_t DeleteIoCompletionQueue(uint16_t fid, uint32_t cqId)
{
    uint32_t cqIndex;
    uint32_t idx;

    // 1. Search CQ CAM and IV CAM index.
    cqIndex = HalNvme_CtrlRegCamSearchExist(cQueueCam, fid, cqId);

    // 2. If the parameters satify any condition listed below, then the controller should return an error of Invalid Queue Identifier
    // 1) The creation of the I/O Completion Queue failed due to an invalid queue identifier specified as part of the command.
    // 2) cqId is 0 (admin cqId)
    // 3) exceeds the Number of Queues reported(Set feature 07h NCQR)
    // 4) corresponds to an identifier is not created
    if ((cqIndex == INVALID_CAM_INDEX) || (cqId == 0) || !IS_CQ_CREATED_FW(cqIndex))
    {
        return Nvme_MakeCommandSpecificErrorCode(cInvalidQueueIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    #if SUPPORT_SQ_DELETE_BITMAP
    // 3. Traverse all SQ bitmap to check whether all associated queues of a given cqId are deleted.
    for (idx = 0; idx < MAX_SQ_BITMAP_SIZE; idx++)
    {
        if (gSqDeleteBitmap[cqIndex][idx] != 0)
        {
            return Nvme_MakeCommandSpecificErrorCode(cInvalidQueueDeletion, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
    }
    #else
    // 3. Traverse all SQ of a given fid to check whether all associated queues of a given cqId are deleted.
    #if CO_SUPPORT_VIRTUALIZATION
    uint32_t numberOfQueue = Nvme_GetNumberOfQueuePerFunc(fid, false);
    #else
    uint32_t numberOfQueue = Nvme_GetNumberOfQueuePerFunc();
    #endif
    uint32_t sqIndex;
    
    for(idx = 0; idx < numberOfQueue; idx++)
    {
        sqIndex = HalNvme_CtrlRegCamSearchExist(cQueueCam, fid, idx);
        if (sqIndex != INVALID_CAM_INDEX)
        {
            if ((rNvmeController.queueReg[sqIndex].sq.b.QC) && (rNvmeController.queueStatus[sqIndex].sq.b.cqId == cqId))
            {
                return Nvme_MakeCommandSpecificErrorCode(cInvalidQueueDeletion, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
        }
    }
    #endif

    // 4. Delete CQ and clear its register information
    HalNvme_ControllerDeleteCq(cqIndex);

    // 5. If a QCAM both the SQ and CQ is deleted, set the QCAM to invalid
    if (HalNvme_ControllerIsSqCreated(cqIndex) == FALSE)
    {
        HalNvme_ControllerSetQueueCamEntry(cqIndex, 0, 0, FALSE);
    }

    // 6. Clear the CQ created bit
    DELETE_CQ_FW(cqIndex);

    #if(SUPPORT_NVMEQRWT_WORKAROUND)
    // 7. Delete cq to clear IEN Bitmap
    SyncUpDelCqInfoToProtocolCore(fid, cqId);
    #endif
     
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Sync up Cq info to protocol core through IPC

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void SyncUpDelCqInfoToProtocolCore(uint16_t fid, uint32_t cqId)
{
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry.internalOnly    = 1;
    ipcAdminCmdEntry.internal.opc    = cIpcOpcQueueSync;
    ipcAdminCmdEntry.internal.msg[0] = cQsDeleteOneCq;
    ipcAdminCmdEntry.internal.msg[1] = fid;
    ipcAdminCmdEntry.internal.msg[2] = cqId;

    HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
}