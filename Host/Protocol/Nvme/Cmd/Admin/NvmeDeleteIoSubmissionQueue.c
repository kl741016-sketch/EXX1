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
* @file NvmeDeleteSubmissionQueue.c
*
* NVMe Delete submission Queue Source file
*
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "HalNvmeCsrm.h"
#include "NvmeCmds.h"
#include "NvmeAdminCommands.h"
#include "NvmeStatusCodes.h"
#include "HalNvmeController.h"

#include "HalNvmeBsrm.h"
#include "HalNvmeCreg.h"
#include "HostProtocol.h"
#include "ArmIntrinsics.h"
#include "Host.h"

#include "NvmeMrq.h"
#include "MemAlloc.h"
#include "AdminProcessorIpc.h"

#include "BuildPkg.h"

/***********************************************************************************
* *                                                                                *
* Constant Definitions *                                                           *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Macros Definitions *                                                             *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Private Data Type Definitions *                                                  *
* *                                                                                *
***********************************************************************************/
/// @brief NVMe Admin Command structure - Delete I/O Submission Queue
typedef struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    uint32_t QID:16;          ///< Queue Identifier (DW10[[bits(15:0)])
    uint32_t reserved10:16;   ///< Reserved (DW10 bits[31:16])

    uint32_t reserved11[5];   ///< DW15..11

} NvmeAdminDeleteIoSqCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminDeleteIoSqCommand_t)==64, "NVMe command size shall be 64");

/***********************************************************************************
* *                                                                                *
* Private Function Proto-type Definitions *                                        *
* *                                                                                *
***********************************************************************************/
static Error_t DeleteIoSubmissionQueue(uint16_t fid, uint32_t sqId);
static void SyncUpSqInfoToProtocolCore(uint32_t fid, uint32_t qid);

/***********************************************************************************
* *                                                                                *
* Data declaration: Private or Public *                                            *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Imported Data Proto-type Without Header Include *                                *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Imported Function Proto-type Without Header Include *                            *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Public Function Definitions *                                                    *
* *                                                                                *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Nvme admin command Delete I/O Submission Queue - Admin 00h

    @param[in]  pHostCmd   Host command queue pointer

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_DeleteIoSubmissionQueue(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminDeleteIoSqCommand_t* pNvmeAdminCmd;
    uint16_t funId;

    /// Get function Id, each function have its own controller attribute
    funId = NVME_GET_FUNCTION_INDEX(pHostCmd->ctx.cmdId);
    pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminDeleteIoSqCommand_t*, &pHostCmd->adminCmd);

    //Debug_Log(cLogHostNonRw, cLogInfo,("%s FID=%2X CmdId=%x SQID=%d\n", __FUNCTION__, funId, pHostCmd->ctx.cmdId, pNvmeAdminCmd->QID));
    Debug_Log(cLogHostNonRw, cLogInfo,("[CMD ] %s FID=%2X SQID=%4X\n", "DeleteIoSQ", funId, pNvmeAdminCmd->QID));

    if (pNvmeAdminCmd->DW9_0.NSID != 0)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    pHostCmd->ctx.error = DeleteIoSubmissionQueue(funId, pNvmeAdminCmd->QID);
    if (pHostCmd->ctx.error == cEcNoError)
    {
        /// Push this command to pending list
        NvmeCmd_PushCompletePendingList(&pHostCmd->ctx.entry);
        //Debug_DumpMemU32((uint32_t)pHostCmd, sizeof(HostAdminCmdCtx_t));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Check Delete SQ Completion

    @param[in]  pHostCmd   Host command queue pointer

    @return     bool
**/
//------------------------------------------------------------------------------
DRAM_CODE bool NvmeCmd_CheckDeleteSqComplete(HostAdminCmdCtx_t* pHostCmd)
{
    uint16_t funId = pHostCmd->sdb.FID;
    NvmeAdminDeleteIoSqCommand_t* pAdminCmd = REINTERPRET_CAST(NvmeAdminDeleteIoSqCommand_t*, &pHostCmd->adminCmd);

//    /// Calculate the command index bitmap that commands have not been completed.
//    uint32_t cmdBmp[NVME_BITMAP_ENTRY_COUNT] = {0};
//    for (uint32_t i = 0; i < NUMBER_OF_HW_IO_CMD; i++)
//    {
//        if(BA_TESTB_U32_L2M(rNvmeBitmap.CIABM, i))
//        {
//            if(rNvmeHwIoCmd[i].FID == funId && rNvmeHwIoCmd[i].FQID == pAdminCmd->QID)
//            {
//                BA_SET_U32_L2M(cmdBmp, i);
//            }
//        }
//    }
//    Debug_DumpMemU32((uint32_t)cmdBmp, sizeof(rNvmeBitmap.CIABM));

    /// Check if all commands have completed.
    for (uint32_t i = 0; i < NUMBER_OF_HW_IO_CMD; i++)
    {
        if(HalNvme_BsrmIsCiabmSet(i))
        {
            if(funId == HalNvme_CsrmGetCurrentCommandFid(i) && pAdminCmd->QID == HalNvme_CsrmGetCurrentCommandFqid(i))
            {
                return ADMIN_CMD_HALT;
            }
        }
    }

    return ADMIN_CMD_COMPLETE;
}

//-----------------------------------------------------------------------------
/**
    @brief Delete I/O Submission Queue

    @param[in]  pHostCmd   Host command queue pointer

    @return                cEcNoError: command execute successfully
                           Nvme_MakeCommandSpecificErrorCode(cInvalidQueueIdentifier...): Invalid Queue Identifier
**/
//-----------------------------------------------------------------------------
static Error_t DeleteIoSubmissionQueue(uint16_t fid, uint32_t sqId)
{
    uint32_t sqIndex, cqIndex;
    bool waitDone = TRUE;
    TimerTick_t tick;

    sqIndex = HalNvme_CtrlRegCamSearchExist(cQueueCam, fid, sqId);
    cqIndex = HalNvme_CtrlRegCamSearchExist(cQueueCam, fid, HalNvme_ControllerGetSqAssociativeCqId(sqIndex));

    // 1. If the parameters satify any condition listed below, then the controller should return an error of Invalid Queue Identifier
    // 1) The creation of the I/O Submission Queue failed due an invalid queue identifier specified as part of the command
    // 2) SqId is 0 (admin cqId)
    // 3) Sqid exceeds the Number of Queues reported(Set feature 07h NCQA)
    // 4) Submission Queue Identifier that is not created
    if ((sqIndex == INVALID_CAM_INDEX) || (sqId == 0) || !IS_SQ_CREATED_FW(sqIndex))
    {
        return Nvme_MakeCommandSpecificErrorCode(cInvalidQueueIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

   // 4. Sync up delete Sq info to protocol core through IPC
    SyncUpSqInfoToProtocolCore(fid, sqId);

    tick = HalTimer_ReadGlobalTimerTick();
    while (waitDone)
    {
        IpcAdminStatusEntry_t* pEntry = (IpcAdminStatusEntry_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cHp2Ad_CqCrDeQueue], sizeof(IpcAdminStatusEntry_t));
        if(pEntry != NULL)
        {
            if (pEntry->opcode == cQsDeleteOneSq)
            {
                waitDone = FALSE;
            }
            else
            {
                Debug_Log(cLogCommon, cLogAllLevels,("[ADMI] Unexpect Opcode|%d\n", pEntry->opcode));
            }
            HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cHp2Ad_CqCrDeQueue], sizeof(IpcAdminStatusEntry_t)); // Buffer should be operate before pointer is updated
        }
        if(HalTimer_GetElapsedTimeUsec(tick) > 1000*1000*5)
        {
            Debug_Log(cLogCommon, cLogError,("[ADMI] DeleteIoQ TO FID.QID|%x.%x\n", fid, sqId));
            break;
        }
    }

    // 2. Delete SQ and clear its register info
    HalNvme_ControllerDeleteSq(sqIndex);
    Debug_Log(cLogCommon, cLogAllLevels,("[ADMI] DeleteSq sqId:%2x Index:%x, QC:%1x\n", sqId, sqIndex, rNvmeController.queueReg[sqIndex].sq.b.QC));

    // 3. If a QCAM both the SQ and CQ is deleted, set the QCAM to invalid
    if (HalNvme_ControllerIsCqCreated(sqIndex) == FALSE)
    {
        HalNvme_ControllerSetQueueCamEntry(sqIndex, 0, 0, FALSE);
    }

    // 5. Clear SQ created bit
    DELETE_SQ_FW(sqIndex);

    // 6. Clear the bitmap of the SQ corresponding to CQ
    #if SUPPORT_SQ_DELETE_BITMAP
    DELETE_SQ_OF_CQ(cqId, sqId);
    #endif
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Sync up Sq info to protocol core through IPC

    @param[in]  fid     FID
    @param[in]  qid     SQ ID

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void SyncUpSqInfoToProtocolCore(uint32_t fid, uint32_t qid)
{
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    Debug_Log(cLogHost, cLogDebug, ("Sync up Subimission Queue infomation to protocol core through IPC!\n"));

    ipcAdminCmdEntry.internalOnly = 1;
    ipcAdminCmdEntry.internal.opc = cIpcOpcQueueSync;
    ipcAdminCmdEntry.internal.msg[0] = cQsDeleteOneSq;  ///< Delete SQ
    ipcAdminCmdEntry.internal.msg[1] = fid;             ///< FID
    ipcAdminCmdEntry.internal.msg[2] = qid;             ///< SQ ID

    HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
}
