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

//=============================================================================
//
//! @file
//! @brief NVMe abort command handle
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "NvmeAbort.h"
#include "NvmeAdminCommands.h"
#include "NvmeStatusCodes.h"
#include "NvmeSramData.h"
#include "HalCpu.h"
#include "HalNvmeBsrm.h"
#include "HalNvmeCsrm.h"
#include "HalNvmeDump.h"
#include "NvmeCmds.h"
#include "FirmwareConfig.h"
#include "Debug.h"
#include "AdminProcessorIpc.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define COMMAND_STATUS_ABORT_FAIL      0x1
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static bool IsCmdAlive(uint32_t fid, uint32_t sqId, uint32_t cid, uint32_t cmdIndex);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
/// @brief NVMe Admin Command structure - Abort
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    uint32_t SQID:16;              ///< Submission Queue Identifier (DW10 bits[15:0])
    uint32_t CID: 16;              ///< Command Identifier to be aborted (DW10 bits[31:16])

    uint32_t reserved11[5];        ///< DW15..11
} NvmeAdminAbortCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminAbortCommand_t)==64, "NVMe command size shall be 64");

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
extern Error_t  NvmeCmd_AsynchronousEventAbort(uint32_t cmdId);

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
   @brief Abort Completion

   @param[in]   pIpcEntry    pointer to Ipc entry

   @return      N/A
 **/
//-----------------------------------------------------------------------------
void AbortCompletion(void* pIpcEntry)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pIpcEntry;
    HostAdminCmdCtx_t* pHostCmd = &gHostAdminCmd[pIpcStsEntry->hostCmdId];
    NvmeSdb_t* pNvmeAdminCmdStatus = &pHostCmd->sdb;

    Debug_Log(cLogHostNonRw, cLogInfo, ("%s : %x\n", __FUNCTION__, pIpcStsEntry->param0));

    if (pIpcStsEntry->param0)
    {
        pNvmeAdminCmdStatus->DW0 = COMMAND_STATUS_ABORT_FAIL;
    }
    else
    {
        pNvmeAdminCmdStatus->DW0 = 0;
    }
    NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);
}

DRAM_CODE
Error_t MdlNvme_AbortCommand(HostAdminCmdCtx_t* pHostCmd, uint16_t fId, uint16_t cmdId, uint16_t sqId)
{
    uint16_t index;
    Error_t  status   = cEcError;
    uint32_t acbm = HalNvme_DatmGetAcbm();
    volatile NvmeHwAdmCmd_t* pHwAdmCmd = NULL;
    Error_t result = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminAbortEntry;
    NvmeSdb_t* pNvmeAdminCmdStatus = &pHostCmd->sdb;
    
    //Admin CMD
    if ((sqId == 0) && (fId == 0))
    {
        if (NvmeCmd_AsynchronousEventAbort(cmdId) == cEcNoError)
        {
            pNvmeAdminCmdStatus->DW0 = 0;
        }
        status = cEcNoError;
    }
    else  //  I/O CMD
    {
        // if ((fId == 0) ? (!IS_SQ_CREATED_FW(sqId)) : 1)
        // {
        //     D_PRINTF("[debug] fId:%d  sqId:%d\n", fId, sqId);
        //     return (cEcError);
        // }

        Error_t result = cEcNoError;
        IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

        ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
        {
            .internalOnly   = 1,
            .pCallBack      = (IpcCallback_t)(&AbortCompletion),
            .hostCmdId      = pHostCmd->intCmdId,
            .internal.opc   = cIpcOpcAbortIoCmd,
            .internal.fId   = fId,
            .internal.cmdId = cmdId,
            .internal.sqId  = sqId
        };
        result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        if (result != cEcNoError) 
        {
            Debug_Log(cLogHost, cLogAllLevels, ("Error result:%d\n", result));
        }
        else
        {
            pHostCmd->ctx.attr.b.overlapped = true;
            status = cEcNoError;
        }

    }
    return status;
}

//-----------------------------------------------------------------------------
/**
    Abort I/O command - Admin 08h

    @param[in]  pHostCmd   Host command queue pointer

    @return     None
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeCmd_Abort(HostAdminCmdCtx_t* pHostCmd)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
    NvmeAdminAbortCommand_t* pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminAbortCommand_t*, &pHostCmd->adminCmd);
    NvmeSdb_t* pNvmeAdminCmdStatus = &pHostCmd->sdb;
    uint32_t funId = (Pcie_IsSriovEnable() || (pFwCfg->pcieFeatureSelect == cMultiPf)) ? NVME_GET_FUNCTION_INDEX(pHostCmd->ctx.cmdId) : 0;
    bool cmdComplete = TRUE;
    uint32_t nsId  = pNvmeAdminCmd->DW9_0.NSID;

    // Dump debug support information
    Debug_Log(cLogHostNonRw, cLogInfo, ("%s FID=%2X CID=%X SQID=%X nsId=%x\n", __FUNCTION__, funId, pNvmeAdminCmd->CID, pNvmeAdminCmd->SQID, nsId));
 
    if (nsId != 0)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    /*
    for (uint32_t cmdIndex = 0; cmdIndex < NUMBER_OF_HW_IO_CMD; cmdIndex++)
    {
        if(IsCmdAlive(funId, pNvmeAdminCmd->SQID, pNvmeAdminCmd->CID, cmdIndex))
        {
            Debug_Log(cLogHost, cLogInfo, ("The Aborted CmdId = %X\n", cmdIndex));
            //HalNvme_DebugDumpHwIoInfo(Debug_Printf, cmdIndex);
            cmdComplete = FALSE;
            break;
        }
    }
    */
    pNvmeAdminCmdStatus->DW0 = COMMAND_STATUS_ABORT_FAIL;  // command was not aborted
    if (MdlNvme_AbortCommand( pHostCmd, funId, pNvmeAdminCmd->CID, pNvmeAdminCmd->SQID) != cEcNoError)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    /*
    if (cmdComplete == TRUE)
    {
        Debug_Log(cLogHostNonRw, cLogInfo, ("Command CID=%X had been completed!\n", pNvmeAdminCmd->CID));
    }

    // Force the command to fail
    pHostCmd->ctx.error = cEcNoError;
    pNvmeAdminCmdStatus->DW0 = COMMAND_STATUS_ABORT_FAIL;  // command was not aborted
    */
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether a cmd is alive.

    @param[in]  fid             Function Identifier
    @param[in]  sqid            Submission Queue Identifier
    @param[in]  cid             I/O command Identifier
    @param[in]  cmdIndex        Command index

    @return     None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static bool IsCmdAlive(uint32_t fid, uint32_t sqId, uint32_t cid, uint32_t cmdIndex)
{
    return ((HalNvme_BsrmIsCiabmSet(cmdIndex)) &&
        (HalNvme_CsrmGetCurrentCommandFid(cmdIndex) == fid) &&
        (HalNvme_CsrmGetCurrentCommandFqid(cmdIndex) == sqId) &&
        (HalNvme_CsrmGetIoCmdCid(cmdIndex) == cid));
}

//-----------------------------------------------------------------------------
/**
    @brief Update R8 Core Cmd Abort bitmap

    @param[in]  cmdIndex       I/O command Identifier
    @param[in]  set            1:Set Abort bitmap, 0: Clear Abort bitmap

    @return     None
**/
//-----------------------------------------------------------------------------
IDS_CODE void Host_UpdateCmdAbortBitmap(uint32_t cmdIndex, bool set)
{
    ClusterId_t clusterId;
    CoreId_t coreId;
    uint32_t* pCmdAbortBitmap;

    for (clusterId = cCluster0; clusterId < cCluster2; clusterId++)
    {
        for (coreId = cCore0; coreId < cNumberOfCores; coreId++)
        {
            if (gNvmeIfMgr.cmdAbortBitmapAddr[clusterId][coreId] != 0)
            {
                pCmdAbortBitmap = (uint32_t*)gNvmeIfMgr.cmdAbortBitmapAddr[clusterId][coreId];

                if (set)
                {
                    BA_SET_U32_L2M(pCmdAbortBitmap, cmdIndex);
                }
                else
                {
                    BA_CLR_U32_L2M(pCmdAbortBitmap, cmdIndex);
                }
            }
        }
    }
}



