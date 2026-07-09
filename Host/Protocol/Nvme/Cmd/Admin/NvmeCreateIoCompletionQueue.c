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
* @file NvmeCreateCompletionQueue.c
*
* NVMe Create completion Queue Source file
*
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "NvmeCmds.h"
#include "NvmeStatusCodes.h"
#include "NvmeAdminCommands.h"
#include "HalNvmeController.h"
#include "HalNvmeCreg.h"
#include "SharedVarsSoc.h"
#include "NvmeFeatures.h"
#include "AdminProcessorIpc.h"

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
/// @brief NVMe Admin Command structure - Create I/O Completion Queue
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    uint32_t QID:16;        ///< Queue Identifier (DW10 bits[15:0])
    uint32_t QSIZE:16;      ///<Queue Size (DW10 bits[31:16])

    uint32_t PC:1;          ///< Physically Contiguous (DW11[0])
    uint32_t IEN:1;         ///< Interrupts Enabled (DW11[1])
    uint32_t reserved11:14; ///< Reserved (DW11 bits[15:2])
    uint32_t IV:16;         ///< Interrupt Vector (DW11 bits[31:16])

    uint32_t reserved12[4]; ///< DW15..12

} NvmeAdminCreateIoCqCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminCreateIoCqCommand_t)==64, "NVMe command size shall be 64");

/***********************************************************************************
* *                                                                                *
* Private Function Proto-type Definitions *                                        *
* *                                                                                *
***********************************************************************************/
static Error_t CreateIoCompletionQueue(uint16_t fid, uint64_t prp, uint32_t cqId, uint32_t qSize, uint32_t contiguous, uint32_t interruptEnable, uint32_t interruptVector);
static void SyncUpCqInfoToProtocolCore(uint16_t fid, uint64_t prp, uint32_t cqId, uint32_t qSize, uint32_t contiguous, uint32_t interruptEnable, uint32_t interruptVector);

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
    @brief Create I/O completion queue - Admin 05h

    @param[in]  pHostCmd   Host command queue pointer

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_CreateIoCompletionQueue(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminCreateIoCqCommand_t* pNvmeAdminCmd;

    //1.Get function Id, each function have its own controller attribute
    uint16_t funId = NVME_GET_FUNCTION_INDEX(pHostCmd->ctx.cmdId);

    if (!CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone))
    {
        bool bTimeout = FALSE;
        Debug_Log(cLogNvme, cLogInfo,("[CMD ][Bert] Create IO CQ wait 3s before Lut done\n"));
        Mrvl_WaitUntil((CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone)), 3*1000000, &bTimeout);
    }

    //2. Convert Nvme SQ entry to NvmeAdminCreateIoCqCommand_t
    pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminCreateIoCqCommand_t *, NvmeCmd_GetAdminCmdPointer());

    if ((pNvmeAdminCmd->DW9_0.NSID != 0) || (pNvmeAdminCmd->PC == 0))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    //3. Parameter check
    if(   (pNvmeAdminCmd->QID == 0)
       || (pNvmeAdminCmd->QID > (currentFeatureValue.numberOfQueues[funId].NCQA + 1)))
    {
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidQueueIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    //3.Create IO Comopletion queue and return create result
    pHostCmd->ctx.error = CreateIoCompletionQueue(funId, pNvmeAdminCmd->DW9_0.PRP1, pNvmeAdminCmd->QID, pNvmeAdminCmd->QSIZE, pNvmeAdminCmd->PC, pNvmeAdminCmd->IEN, pNvmeAdminCmd->IV);

    Debug_Log(cLogNvme, cLogInfo, ("[CMD ] %s FID=%2X CQID=%4X iV  =%4X SIZE=%4X Error=%X IEN=%X\n", "CreateIoCQ", funId, pNvmeAdminCmd->QID, pNvmeAdminCmd->IV, pNvmeAdminCmd->QSIZE, pHostCmd->ctx.error, pNvmeAdminCmd->IEN));

    //Debug_Log(cLogHostNonRw, cLogDebug, ("%s FID=%X PRP=%X:%X CQID=%X SIZE=%X, PC=%X, IEN=%X, IV=%X, err=%x\n",
    //     __FUNCTION__, funId, GET_B63_32(pNvmeAdminCmd->DW9_0.PRP1), GET_B31_00(pNvmeAdminCmd->DW9_0.PRP1),
    //     pNvmeAdminCmd->QID, pNvmeAdminCmd->QSIZE, pNvmeAdminCmd->PC, pNvmeAdminCmd->IEN, pNvmeAdminCmd->IV, pHostCmd->ctx.error));
}

//-----------------------------------------------------------------------------
/**
    @brief Create I/O completion queue

    @param[in]  fid                function id
    @param[in]  prp                PRP Entry 1, If CDW11.PC is set to ‘1’, then this field specifies
                                   a 64-bit base memory address pointer of the Completion Queue that is physically contiguous.
                                   The address pointer is memory page aligned (based on the value in CC.MPS) unless otherwise specified.
                                   If CDW11.PC is cleared to ‘0’, then this field specifies a PRP List pointer that describes the
                                   list of pages that constitute the Completion Queue.
    @param[in]  cqId               completion queue id of this function
    @param[in]  qSize              queue size, the number of slots in the queue
    @param[in]  contiguous         Physically Contiguous (PC): If set to ‘1’, then the Completion Queue is physically contiguous
                                   and PRP Entry 1 (PRP1) is the address of a contiguous physical buffer.
                                   If cleared to ‘0’, then the Completion Queue is not physically contiguous
                                   and PRP Entry 1 (PRP1) is a PRP List pointer.
    @param[in]  interruptEnable    interrupt enable, 1: interrupts are enabled for this Completion Queue
                                                     0: interrupts are disabled for this Completion Queue
    @param[in]  interruptVector    interrupr vector index of this function

    @return                        cEcNoError: command execute successfully
                                   Nvme_MakeCommandSpecificErrorCode(cInvalidQueueIdentifier...): Invalid Queue Identifier
                                   Nvme_MakeCommandSpecificErrorCode(cInvalidQueueSize...): Invalid Queue Size
                                   Nvme_MakeCommandSpecificErrorCode(cInvalidInterruptVector...): Invalid Interrupt Vector
                                   Nvme_MakeGenericCommandErrorCode(cPrpOffsetInvalid...): PRP Offset Invalid
**/
//-----------------------------------------------------------------------------
static Error_t CreateIoCompletionQueue(uint16_t fid, uint64_t prp, uint32_t cqId, uint32_t qSize, uint32_t contiguous, uint32_t interruptEnable, uint32_t interruptVector)
{
    // 1. Get Memory page size
    uint32_t mpsSize = (1 << (12 + HalNvme_ControllerGetMemoryPageSize(fid)));
    uint32_t cqIndex, ivIndex;

    /// 2. Map host CQ ID to device CQ index
    cqIndex = HalNvme_CtrlRegCamSearchExist(cQueueCam, fid, cqId);
    if (cqIndex == INVALID_CAM_INDEX)
    {
        cqIndex = HalNvme_CtrlRegCamSearchAlloc(cQueueCam);
        HalNvme_ControllerSetQueueCamEntry(cqIndex, fid, cqId, TRUE);
    }

    /// 3. Map host MSI-X ID to device interrupt vector index
    ivIndex = HalNvme_CtrlRegCamSearchExist(cVectorCam, fid, interruptVector);
    if (ivIndex == INVALID_CAM_INDEX)
    {
        return Nvme_MakeCommandSpecificErrorCode(cInvalidInterruptVector, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    //Debug_Log(cLogNvme, cLogAllLevels, ("[ADMI]   ivIndex=%4X\n", ivIndex));
    // 4. If the parameters satify any condition listed below, then the controller should return an error of Invalid Queue Identifier
    // 1) The creation of the I/O Completion Queue failed due to an invalid queue identifier specified as part of the command.
    // 2) cqId is 0 (admin cqId)
    // 3) exceeds the Number of Queues reported(Set feature 07h NCQR)
    // 4) corresponds to an identifier already in use
    // if ((cqIndex == INVALID_CAM_INDEX) || (cqId == 0) || (cqId > (SetFeatureVal.NCQA + 1)) || IS_CQ_CREATED_FW(cqIndex))
    // {
    //     return Nvme_MakeCommandSpecificErrorCode(cInvalidQueueIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    // }

    // 5. If the parameters satify any condition listed below, then the controller should return an error of Invalid Queue Size
    // 1) If the size is 0h
    // 2) larger than the controller supports in (MQES)
    // 3) before initializing the CC.IOCQES field.
    if ((qSize == 0) || (qSize > HalNvme_ControllerGetMaxSupportedQueueEntries(fid))) // qSize0 is zero based value
    {
        return Nvme_MakeCommandSpecificErrorCode(cInvalidQueueSize, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    // 6. If the parameters satify any condition listed below, then the controller should return an error of Invalid Interrupt Vector.
    // 1) This value set to a value greater than the number of messages the controller supports (refer to MSICAP.MC.MME or MSIXCAP.MXC.TS)
    // Note: use constant instead of reading PCIe register (this cause hung without PCIe clock, PCIe ASPM L1.x CLK_REQ)
    //if (interruptVector >= NUMBER_OF_HW_QUEUE) // use NUMBER_OF_HW_QUEUE temporaily for single function scene, need to update when Dual-port or SRIOV is enabled
    if (interruptVector > NUMBER_OF_FW_IO_QUEUE)
    {
        return Nvme_MakeCommandSpecificErrorCode(cInvalidInterruptVector, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    // 7. If CDW11.PC is set to ‘1’, then this field specifies a 64-bit base memory address pointer of the Completion Queue that is physically contiguous.
    // If the parameters satify any condition listed below, then the controller should return an error of PRP Offset Invalid.
    // 1) The address pointer is not memory page aligned (based on the value in CC.MPS)
    if (!TEST_ALIGNED(prp, mpsSize))
    {
        return Nvme_MakeGenericCommandErrorCode(cPrpOffsetInvalid, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    // 8. save the parameters set by host
    if (cEcNoError != HalNvme_ControllerCreateCompletionQueue(fid, prp, cqId, qSize, contiguous, interruptEnable, ivIndex, cqIndex))
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    // 9. check whether cqIndex is valid
    if(IS_CQ_CREATED_FW(cqIndex) || (cqIndex == INVALID_CAM_INDEX))
    {
        return Nvme_MakeCommandSpecificErrorCode(cInvalidQueueIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    // 10. Set Physical register cqIndex bitmap for firmware to check if the id of CQ is created
    CREATE_CQ_FW(cqIndex);

    #if (SUPPORT_NVMEQRWT_WORKAROUND)
    // 11. Use IPC to update the corresponding CQ FW bitmap in R8 Core
    SyncUpCqInfoToProtocolCore(fid, prp, cqId, qSize, contiguous, interruptEnable, interruptVector);
    #endif
    // 12. If no error occur, then this command execute successfully
    return (cEcNoError);
}

//-----------------------------------------------------------------------------
/**
    @brief Sync up Cq info to protocol core through IPC

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static void SyncUpCqInfoToProtocolCore(uint16_t fid, uint64_t prp, uint32_t cqId, uint32_t qSize, uint32_t contiguous, uint32_t interruptEnable, uint32_t interruptVector)
{
    Debug_Log(cLogHost, cLogDebug, ("Sync up completion Queue infomation to protocol core through IPC!\n"));
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry.internalOnly    = 1;
    ipcAdminCmdEntry.internal.opc    = cIpcOpcQueueSync;
    ipcAdminCmdEntry.internal.msg[0] = cQsCreateOneCq;
    ipcAdminCmdEntry.internal.msg[1] = fid;
    ipcAdminCmdEntry.internal.msg[2] = cqId;
    ipcAdminCmdEntry.internal.msg[3] = interruptEnable;

    HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
}
