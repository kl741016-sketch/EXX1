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
* @file NvmeCreateSubmissionQueue.c
*
* NVMe Create Submission Queue Source file
*
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "HalNvmeController.h"
#include "HalNvmeCreg.h"
#include "Debug.h"
#include "NvmeCmds.h"
#include "NvmeAdminCommands.h"
#include "NvmeStatusCodes.h"
#include "AdminProcessorIpc.h"
#include "NvmeFeatures.h"
#include "SharedVarsSoc.h"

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
/// @brief NVMe Admin Command structure - Create I/O Submission Queue
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    uint32_t QID:16;         ///< Queue Identifier (DW10 bits[15:0])
    uint32_t QSIZE:16;       ///< Queue Size (DW10 bits[31:16])

    uint32_t PC:1;           ///< Physically Contiguous (DW11 bits[00])
    uint32_t QPRIO:2;        ///< Queue Priority (DW11 bits[02:01])
    uint32_t reserved11:13;  ///< Reserved (DW11 bits[15:03])
    uint32_t CQID:16;        ///< Completion Queue Identifier (DW11 bits[31:16])

    uint32_t reserved12[4]; ///< DW15..12

} NvmeAdminCreateIoSqCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminCreateIoSqCommand_t)==64, "NVMe command size shall be 64");

/***********************************************************************************
* *                                                                                *
* Private Function Proto-type Definitions *                                        *
* *                                                                                *
***********************************************************************************/
static Error_t CreateIoSubmissionQueue(uint16_t fid, uint64_t prp, uint32_t sqId, uint32_t qSize, uint32_t contiguous, uint32_t priority, uint32_t cqId);
static void SyncUpSqInfoToProtocolCore(uint32_t fid, uint32_t qid, uint32_t cqId);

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
    @brief Create I/O Submission queue - Admin 01h

    @param[in]  pHostCmd   Host command queue pointer

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_CreateIoSubmissionQueue(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminCreateIoSqCommand_t* pNvmeAdminCmd;

    //1.Get function Id, each function have its own controller attribute
    uint16_t funId = NVME_GET_FUNCTION_INDEX(pHostCmd->ctx.cmdId);


    if (!CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone))
    {
        bool bTimeout = FALSE;
        Debug_Log(cLogNvme, cLogInfo,("[CMD ][Bert] Create IO SQ wait 3s before Lut done\n"));
        Mrvl_WaitUntil((CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone)), 3*1000000, &bTimeout);
    }

    //2. Convert Nvme SQ entry to NvmeAdminCreateIoCqCommand_t
    pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminCreateIoSqCommand_t *, NvmeCmd_GetAdminCmdPointer());

    if ((pNvmeAdminCmd->DW9_0.NSID != 0) || (pNvmeAdminCmd->PC == 0))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    //3. Parameter check
    if(   (pNvmeAdminCmd->QID == 0)
       || (pNvmeAdminCmd->CQID == 0)
       || (pNvmeAdminCmd->QID > (currentFeatureValue.numberOfQueues[funId].NSQA + 1))
       || (pNvmeAdminCmd->CQID > (currentFeatureValue.numberOfQueues[funId].NCQA + 1)))
    {
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidQueueIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    //4. Create IO Comopletion queue and return create result
    pHostCmd->ctx.error = CreateIoSubmissionQueue(funId, pNvmeAdminCmd->DW9_0.PRP1, pNvmeAdminCmd->QID, pNvmeAdminCmd->QSIZE, pNvmeAdminCmd->PC, pNvmeAdminCmd->QPRIO, pNvmeAdminCmd->CQID);

    Debug_Log(cLogNvme, cLogInfo, ("[CMD ] %s FID=%2X SQID=%4X CQID=%4X SIZE=%4X Error=%X\n",
        "CreateIoSQ", funId, pNvmeAdminCmd->QID, pNvmeAdminCmd->CQID, pNvmeAdminCmd->QSIZE, pHostCmd->ctx.error));
    //Debug_Log(cLogHostNonRw, cLogDebug,("%s FID=%2X PRP=%2X:%X CQID=%4X SQID=%4X SIZE=%4X\n", __FUNCTION__, funId, GET_B63_32(pCdb->DW9_0.PRP1), GET_B31_00(pCdb->DW9_0.PRP1), pCdb->CQID, pCdb->QID, pCdb->QSIZE));
    // Debug_DumpMemU32PerLine(0xD5501320, 0x3600, 16);
}

//-----------------------------------------------------------------------------
/**
    @brief Create I/O Submission queue

    @param[in]  fid                function id
    @param[in]  prp                PRP Entry 1, If CDW11.PC is set to ‘1’, then this field specifies
                                   a 64-bit base memory address pointer of the Submission Queue that is physically contiguous.
                                   The address pointer is memory page aligned (based on the value in CC.MPS) unless otherwise specified.
                                   If CDW11.PC is cleared to ‘0’, then this field specifies a PRP List pointer that describes the
                                   list of pages that constitute the Submission Queue.
    @param[in]  sqId               submission queue id of this function
    @param[in]  qSize              queue size, the number of slots in the queue
    @param[in]  contiguous         Physically Contiguous (PC): If set to ‘1’, then the Submission Queue is physically contiguous
                                   and PRP Entry 1 (PRP1) is the address of a contiguous physical buffer.
                                   If cleared to ‘0’, then the Submission Queue is not physically contiguous
                                   and PRP Entry 1 (PRP1) is a PRP List pointer.
    @param[in]  priority           This field indicates the priority class to use for commands within this Submission Queue.
                                   This field is only used when the weighted round robin with urgent priority class is the
                                   arbitration mechanism selected, the field is ignored if weighted round robin with urgent
                                   priority class is not used.
    @param[in]  cqId               This field indicates the identifier of the I/O Completion Queue to utilize for any command
                                   completions entries associated with this Submission Queue.

    @return                        cEcNoError: command execute successfully
                                   Nvme_MakeCommandSpecificErrorCode(cCompletionQueueInvalid...): Completion Queue Invalid
                                   Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand...): Invalid Field in command
                                   Nvme_MakeCommandSpecificErrorCode(cInvalidQueueIdentifier...): Invalid Queue Identifier
                                   Nvme_MakeCommandSpecificErrorCode(cInvalidQueueSize...): Invalid Queue Size
                                   Nvme_MakeGenericCommandErrorCode(cPrpOffsetInvalid...): PRP Offset Invalid
**/
//-----------------------------------------------------------------------------
static Error_t CreateIoSubmissionQueue(uint16_t fid, uint64_t prp, uint32_t sqId, uint32_t qSize, uint32_t contiguous, uint32_t priority, uint32_t cqId)
{
    // 1. Get Memory page size
    uint32_t mpsSize = (1 << (12 + HalNvme_ControllerGetMemoryPageSize(fid)));
    uint32_t cqIndex, sqIndex;
    bool waitDone = TRUE;
    TimerTick_t tick;

    // 2. Search SQ CAM index
    cqIndex = HalNvme_CtrlRegCamSearchExist(cQueueCam, fid, cqId);
    sqIndex = HalNvme_CtrlRegCamSearchExist(cQueueCam, fid, sqId);
    if (sqIndex == INVALID_CAM_INDEX)
    {
        sqIndex = HalNvme_CtrlRegCamSearchAlloc(cQueueCam);
        HalNvme_ControllerSetQueueCamEntry(sqIndex, fid, sqId, TRUE);
    }

    // 3. If the parameters satify any condition listed below, then the controller should return an error of Invalid Queue Identifier
    // 1) The creation of the I/O Submission Queue failed due an invalid queue identifier specified as part of the command
    // 2) SqId and CqId is 0 (admin cqId)
    // 3) Sqid and Cqid exceeds the Number of Queues reported(Set feature 07h NCQA)
    // 4) is a Submission Queue Identifier that is already in use
    // if ((sqIndex == INVALID_CAM_INDEX) || (sqId == 0) || (sqId > SetFeatureVal.NCQA + 1) || IS_SQ_CREATED_FW(sqIndex)
    //    || (cqId == 0) || (cqId > SetFeatureVal.NCQA + 1))
    // {
    //     return Nvme_MakeCommandSpecificErrorCode(cInvalidQueueIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    // }

    // 4. If the parameters satify any condition listed below, then the controller should return an error of Invalid Queue Size
    // 1) If the size is 0h
    // 2) larger than the controller supports in (MQES)
    // 3) before initializing the CC.IOCQES field.
    if ((qSize == 0) || (qSize > HalNvme_ControllerGetMaxSupportedQueueEntries(fid))) // qSize0 is zero based value
    {
        return Nvme_MakeCommandSpecificErrorCode(cInvalidQueueSize, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    // 5. If the parameters satify any condition listed below, then the controller should return an error of Completion Queue Invalid
    // 1) The Completion Queue identifier specified in the command has not been created
    // 2) The creation of the I/O Completion Queue failed due to an invalid queue identifier specified as part of the command.

    if ( (sqIndex == INVALID_CAM_INDEX) || IS_SQ_CREATED_FW(sqIndex))
    {
        return Nvme_MakeCommandSpecificErrorCode(cInvalidQueueIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if ( (cqIndex == INVALID_CAM_INDEX) || !IS_CQ_CREATED_FW(cqIndex))
    {
         return Nvme_MakeCommandSpecificErrorCode(cCompletionQueueInvalid, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    // 6. If the parameters satify any condition listed below, then the controller should return an error of PRP Offset Invalid.
    // 1) The address pointer is not memory page aligned (based on the value in CC.MPS)
    if (!TEST_ALIGNED(prp, mpsSize))
    {
        return Nvme_MakeGenericCommandErrorCode(cPrpOffsetInvalid, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    // 7. If the parameters satify any condition listed below, then the controller should return an error of Invalid Field in Command.
    // 1) If this field is set to a non-zero value that is not specified in the NVM Set List (refer to Figure 250) and the SQ Associations feature is supported (refer to section 8.23),
    //    then the controller shall abort the command with a status code of Invalid Field in Command.
    if (contiguous == 0 && (HalNvme_ControllerGetContiguousQueuesRequired(fid) == 1))
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    // 8. save the parameters set by host
    if (cEcNoError != HalNvme_ControllerCreateSubmissionQueue(fid, prp, sqId, qSize, contiguous, priority, cqId, sqIndex))
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    // 9. Set Physical register sqIndex bitmap for firmware to check if the id of SQ is created
    // 1) Set M7 SQ FW bitmap
    CREATE_SQ_FW(sqIndex);
    // 2) Set the bitmap of the SQ corresponding to CQ
    #if SUPPORT_SQ_DELETE_BITMAP
    CREATE_SQ_OF_CQ(cqIndex, sqIndex);
    #endif
    // 10. Use IPC to update the corresponding SQ FW bitmap in R8 Core
    SyncUpSqInfoToProtocolCore(fid, sqId, cqId);

    tick = HalTimer_ReadGlobalTimerTick();
    while (waitDone)
    {
        IpcAdminStatusEntry_t* pEntry = (IpcAdminStatusEntry_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cHp2Ad_CqCrDeQueue], sizeof(IpcAdminStatusEntry_t));
        if(pEntry != NULL)
        {
            if (pEntry->opcode == cQsCreateOneSq)
            {
                waitDone = FALSE;
            }
            else
            {
                Debug_Log(cLogCommon, cLogAllLevels,("[ADMI] Unexpect Opcode|%d\n", pEntry->opcode));
            }
            HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cHp2Ad_CqCrDeQueue], sizeof(IpcAdminStatusEntry_t)); // Buffer should be operate before pointer is updated
        }
        if(HalTimer_GetElapsedTimeUsec(tick) > 1000*1000)
        {
            Debug_Log(cLogCommon, cLogError,("[ADMI] CreatIoQ TO FID.QID|%d.%d\n", fid, sqId));
            break;
        }
    }

    // 11. If no error occur, then this command execute successfully
    return (cEcNoError);
}

//-----------------------------------------------------------------------------
/**
    @brief Sync up Sq info to protocol core through IPC

    @param[in]  fid     FID
    @param[in]  qid     SQ ID

    @return     void
**/
//-----------------------------------------------------------------------------
static void SyncUpSqInfoToProtocolCore(uint32_t fid, uint32_t sqid, uint32_t cqid)
{
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    Debug_Log(cLogHost, cLogDebug, ("Sync up Subimission Queue infomation to protocol core through IPC!\n"));

    ipcAdminCmdEntry.internalOnly = 1;
    ipcAdminCmdEntry.internal.opc = cIpcOpcQueueSync;
    ipcAdminCmdEntry.internal.msg[0] = cQsCreateOneSq;
    ipcAdminCmdEntry.internal.msg[1] = fid;
    ipcAdminCmdEntry.internal.msg[2] = sqid;
    ipcAdminCmdEntry.internal.msg[4] = cqid;

    HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
}
