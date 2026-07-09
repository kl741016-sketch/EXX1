//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief NVME host I/F protocol service code
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "Debug.h"
#include "HalApb.h"
#include "HalNvme.h"
#include "HalNvmeController.h"
#include "HalNvmeDatm.h"
#include "Mathematics.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "NvmeAdminCommands.h"
#include "NvmeAdminDataTransfer.h"
#include "NvmeStatusCodes.h"
#include "State.h"
#include "HostAdminVar.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

static int State_Prp1DataTransfer(state_ctx_t* sctx);
static int State_Prp2DataTransfer(state_ctx_t* sctx);
static int State_DataXferDone(state_ctx_t* sctx);

static int State_GetPrpList(state_ctx_t* sctx);
static int State_PrpListDataTransfer(state_ctx_t* sctx);

static void CommonPrpTransferDone(void* pContext);
static void Prp2DataTransferDone(void* pContext);
static void CommonPrpListTransferDone(void* pContext);
static void LastPrpListTransferDone(void* pContext);
static void DwAlignedDataTransferDone(void* pContext);
static Error_t TransferLastDwAlignedData(HostAdminCmdCtx_t* pAdminCmd, uint64_t prp, HcmdHandler_t handlerFptr);
static void SetAdminDataTransferInfo(AdminDataTransferInfo_t *pAdminTransferInfo, HostAdminCmdCtx_t* pAdminCmd,
    void *pBuffer, uint32_t xferCount, uint32_t prp2XferSize, AutoFreeBuffer_t autoFreeBuffer, HcmdHandler_t handlerFptr);
static void SinglePrpTransfer(HostAdminCmdCtx_t* pAdminCmd, void* pBuffer, uint64_t prp1, uint32_t xferCount, AutoFreeBuffer_t autoFreeBuffer, HcmdHandler_t handlerFptr);

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

// for Admin Write Command, SoC supports up to 2MB transfer, but for Admin Read Command, SoC supports up to 4KB, because SoC doesn't support PRP list for Admin Read Command.
static const uint32_t cMaxAdminDataXferSize = 4 * KBYTE;

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
const st_func_t adminPrp1Prp2States[] =
{
    (st_func_t) State_Prp1DataTransfer,
    (st_func_t) State_Prp2DataTransfer,
    (st_func_t) State_DataXferDone
};

const state_machine_t adminPrp1Prp2StateMachine =
{
    'apps',
    adminPrp1Prp2States,
    ARRAY_SIZE(adminPrp1Prp2States),
    NULL
};

const st_func_t adminPrpListStates[] =
{
    (st_func_t) State_GetPrpList,
    (st_func_t) State_Prp1DataTransfer,
    (st_func_t) State_PrpListDataTransfer,
    (st_func_t) State_DataXferDone
};

const state_machine_t adminPrpListStateMachine =
{
    'apls',
    adminPrpListStates,
    ARRAY_SIZE(adminPrpListStates),
    NULL
};

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
uint8_t gMiAdminXferType;
MiAdminTransferInfo_t gMiAdminInfo[2];  // cMaxPortType == 2

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
Error_t HostProtocol_TransferAdminData(HostAdminCmdCtx_t* pAdminCmd, void* pBuffer, uint32_t xferCount, AutoFreeBuffer_t autoFreeBuffer, HcmdHandler_t handlerFptr)
{
    HostCmd_t* pHostCmd = &pAdminCmd->ctx;
    NvmeAdminCmd_t* pAdminCmdCdb = (NvmeAdminCmd_t*)pAdminCmd->adminCmd.ADW;
    uint64_t prp1 = pAdminCmdCdb->PRP1_SGL;
    uint64_t prp2 = pAdminCmdCdb->PRP2_SGL;
    uint32_t mps = 1 << (12 + HalNvme_ControllerGetMemoryPageSize(NVME_GET_FUNCTION_INDEX(pHostCmd->cmdId)));
    uint32_t prp2XferSize = 0;

    if ((pHostCmd->attr.b.xferDir != cXferH2d) && (pAdminCmd->miFlag))
    {
        // MI admin command flow
        TransferMiResp(pAdminCmd, pBuffer, xferCount);
        return cEcNoError;
    }

    if (ALIGN_FLOOR(prp1, mps) != ALIGN_FLOOR((prp1 + xferCount - 1), mps))
    {
        prp2XferSize = xferCount - (mps - (uint32_t)(prp1 % mps));
    }

    Debug_Log(cLogNvme, cLogDebug, ("xferDir=%d, xferCount=%x, prp2XferSize=%x\n", pHostCmd->attr.b.xferDir, xferCount, prp2XferSize));
    if ( (xferCount > cMaxAdminDataXferSize))
    {
        AdminDataTransferInfo_t* pAdminDataTransferInfo = gAdminCmdXferMgr.pAdminXferInfo;

        if (pAdminDataTransferInfo == NULL)
        {
            Debug_Log(cLogNvme, cLogInfo, ("No buffer to get struct pAdminDataTransferInfo!\n"));
            return cEcOutOfResources;
        }

        Debug_Log(cLogNvme, cLogDebug, ("xferCount=%x, prp2XferSize=%x\n", xferCount, prp2XferSize));
        SetAdminDataTransferInfo(pAdminDataTransferInfo, pAdminCmd, pBuffer, xferCount, prp2XferSize, autoFreeBuffer, handlerFptr);

        if ((prp2XferSize <= mps) && TEST_ALIGNED(prp2, mps))
        {
            State_InitState(&pAdminDataTransferInfo->state, &adminPrp1Prp2StateMachine, 0, 0);
            State_RunStateMachine(&pAdminDataTransferInfo->state);
            return cEcNoError;
        }
        else if ((prp2XferSize > mps) && TEST_ALIGNED(prp2, 8))
        {
            uint32_t prp2EntryCount = prp2XferSize / mps + ((prp2XferSize % mps)? 1 : 0);
            pAdminDataTransferInfo->prp2EntryCount = prp2EntryCount;
            pAdminDataTransferInfo->currentPrpEntry = 0;

            State_InitState(&pAdminDataTransferInfo->state, &adminPrpListStateMachine, 0, 0);
            State_RunStateMachine(&pAdminDataTransferInfo->state);
            return cEcNoError;
        }
        else
        {
            Debug_Log(cLogNvme, cLogError, ("prp1 0x%08x prp2 0x%08x\n", (uint32_t)prp1, (uint32_t)prp2));
            pHostCmd->error = Nvme_MakeGenericCommandErrorCode(cPrpOffsetInvalid, NO_MORE_STATUS_INFO, DO_NOT_RETRY);   // Never return this error code
            return cEcError;
        }
    }
    else if ( ((xferCount % sizeof(uint32_t)) != 0) && (gSocRevision < SOC_REV_B0))
    {
        uint64_t prp = 0;
        AdminDataTransferInfo_t* pAdminDataTransferInfo = gAdminCmdXferMgr.pAdminXferInfo;

        Debug_Log(cLogNvme, cLogInfo, ("Non-DW aligned data, size is 0x%x.\n", xferCount));

        if (pAdminDataTransferInfo == NULL)
        {
            Debug_Log(cLogNvme, cLogInfo, ("No buffer to get struct pAdminDataTransferInfo!\n"));
            return cEcOutOfResources;
        }

        SetAdminDataTransferInfo(pAdminDataTransferInfo, pAdminCmd, pBuffer, xferCount, prp2XferSize, autoFreeBuffer, handlerFptr);

        if (prp2XferSize == 0)
        {
            prp = pAdminCmdCdb->PRP1_SGL + xferCount / sizeof(uint32_t) * sizeof(uint32_t);
        }
        else
        {
            prp = pAdminCmdCdb->PRP2_SGL + xferCount / sizeof(uint32_t) * sizeof(uint32_t);
        }

        Error_t error = TransferLastDwAlignedData(pAdminCmd, prp, &DwAlignedDataTransferDone);
        if (error == cEcOutOfResources)
        {
            //MEM_FreeBuffer(pAdminDataTransferInfo);
        }
        return error;
    }
    else
    {
        if ((xferCount % sizeof(uint32_t)) != 0)
        {
            ASSERT(gSocRevision >= SOC_REV_B0);
            NvmeCmd_TransferNonDwordAlignedWholeData(pAdminCmd, pBuffer, xferCount, autoFreeBuffer, handlerFptr);
        }
        else
        {
            NvmeCmd_TransferDwordAlignedWholeData(pAdminCmd, pBuffer, xferCount, autoFreeBuffer, handlerFptr);
        }

        return cEcNoError;
    }
}

static void
SetAdminDataTransferInfo(AdminDataTransferInfo_t *pAdminTransferInfo, HostAdminCmdCtx_t* pAdminCmd, void *pBuffer, uint32_t xferCount, uint32_t prp2XferSize, AutoFreeBuffer_t autoFreeBuffer, HcmdHandler_t handlerFptr)
{
    MEM_CLR((void*)pAdminTransferInfo, sizeof(AdminDataTransferInfo_t));
    pAdminTransferInfo->totalTransferSize = xferCount;
    pAdminTransferInfo->prp2TransferSize = prp2XferSize;
    pAdminTransferInfo->autoFreeBuffer = autoFreeBuffer;
    pAdminTransferInfo->xferEoC = pAdminCmd->ctx.attr.b.xferEoC;
    pAdminTransferInfo->handlerFptr = handlerFptr;
    pAdminTransferInfo->targetBuffer = pBuffer;
    pAdminTransferInfo->req = pAdminCmd;
    pAdminTransferInfo->xferDir = pAdminCmd->ctx.attr.b.xferDir;
    pAdminCmd->xferInfo = (void*)pAdminTransferInfo;
}

static void AdminDataTransferDone(void* pContext)
{
    HostAdminCmdCtx_t *pAdminCmd = (HostAdminCmdCtx_t *)pContext;
    AdminDataTransferInfo_t *pAdminDataTransferInfo = (AdminDataTransferInfo_t *)pAdminCmd->xferInfo;

    if (pAdminDataTransferInfo->handlerFptr != NULL)
    {
        pAdminDataTransferInfo->handlerFptr(pAdminCmd);
    }

    if ((pAdminDataTransferInfo->autoFreeBuffer == cAutoFreeBuffer) && (pAdminDataTransferInfo->targetBuffer != NULL))
    {
        //MEM_FreeBuffer(pAdminDataTransferInfo->targetBuffer);
    }

    if (pAdminDataTransferInfo->xferEoC == cXferEocAfterNotification)
    {
        NvmeCmd_AdminComplete(pAdminCmd, pAdminCmd->ctx.cmdId, &pAdminCmd->sdb, pAdminCmd->ctx.error);
    }

    //MEM_FreeBuffer(pAdminDataTransferInfo);
}

static void DwAlignedDataTransferDone(void* pContext)
{
    HostAdminCmdCtx_t *pAdminCmd = (HostAdminCmdCtx_t *)pContext;
    AdminDataTransferInfo_t *pAdminDataTransferInfo = (AdminDataTransferInfo_t *)pAdminCmd->xferInfo;
    HostCmd_t* pHostCmd = &pAdminCmd->ctx;
    NvmeAdminCmd_t* pAdminCmdCdb = (NvmeAdminCmd_t*)pAdminCmd->adminCmd.ADW;

    pHostCmd->attr.b.xferDir = pAdminDataTransferInfo->xferDir;
    if (pHostCmd->error == cEcNoError)
    {
        uint8_t *pSrcBuf = (uint8_t *)pHostCmd->bufferStartAddr + (pAdminDataTransferInfo->totalTransferSize % sizeof(uint32_t));
        uint8_t *pDestBuf = (uint8_t *)pAdminDataTransferInfo->targetBuffer + pAdminDataTransferInfo->totalTransferSize;
        uint8_t copySize = sizeof(uint32_t) - (pAdminDataTransferInfo->totalTransferSize % sizeof(uint32_t));

        HalNvme_DatmReleaseAdminCommand(pHostCmd->cmdId);
        MEM_COPY(pDestBuf, pSrcBuf, copySize);
        pAdminDataTransferInfo->totalTransferSize += copySize;
        NvmeAdminCmd_SetPrp(pAdminCmd->ctx.cmdId, pAdminCmdCdb->PRP1_SGL, pAdminCmdCdb->PRP2_SGL);
        pHostCmd->attr.b.xferEoC = cXferEocManual;
        NvmeCmd_TransferDwordAlignedWholeData(pAdminCmd, pAdminDataTransferInfo->targetBuffer, pAdminDataTransferInfo->totalTransferSize, cNoAutoFreeBuffer, &AdminDataTransferDone);
    }
    else
    {
        AdminDataTransferDone(pHostCmd);
    }
}

static void StateDwAlignedDataTransferDone(void* pContext)
{
    HostAdminCmdCtx_t *pAdminCmd = (HostAdminCmdCtx_t *)pContext;
    AdminDataTransferInfo_t *pAdminDataTransferInfo = (AdminDataTransferInfo_t *)pAdminCmd->xferInfo;
    HostCmd_t* pHostCmd = &pAdminCmd->ctx;

    pHostCmd->attr.b.xferDir = pAdminDataTransferInfo->xferDir;
    pHostCmd->attr.b.xferEoC = pAdminDataTransferInfo->xferEoC;

    if (pHostCmd->error == cEcNoError)
    {
        uint8_t *pSrcBuf = (uint8_t *)pHostCmd->bufferStartAddr + (pAdminDataTransferInfo->totalTransferSize % sizeof(uint32_t));
        uint8_t *pDestBuf = (uint8_t *)pAdminDataTransferInfo->targetBuffer + pAdminDataTransferInfo->totalTransferSize;
        uint8_t copySize = sizeof(uint32_t) - (pAdminDataTransferInfo->totalTransferSize % sizeof(uint32_t));

        HalNvme_DatmReleaseAdminCommand(pHostCmd->cmdId);
        MEM_COPY(pDestBuf, pSrcBuf, copySize);
        pAdminDataTransferInfo->totalTransferSize += copySize;
        pAdminDataTransferInfo->prp2TransferSize += copySize;

        if (pAdminDataTransferInfo->currentPrpEntry != 0)
        {
            state_step_set(&pAdminDataTransferInfo->state, cAdminLargeCmdPrpListXfer);
            State_RunStateMachine(&pAdminDataTransferInfo->state);
        }
        else
        {
            state_step_set(&pAdminDataTransferInfo->state, cAdminPrp2Xfer);
            State_RunStateMachine(&pAdminDataTransferInfo->state);
        }
    }
    else
    {
        State_DataXferDone(&pAdminDataTransferInfo->state);
    }
}

static Error_t TransferLastDwAlignedData(HostAdminCmdCtx_t* pAdminCmd, uint64_t prp, HcmdHandler_t handlerFptr)
{
    uint32_t transferSize = sizeof(uint32_t);
    // If PRP1 low address is xxxxxxx0 or xxxxxxx8, host transfer 2 DWs data from trace.
    uint32_t bufferSize = transferSize + 4;
    void *pBuffer = gAdminCmdXferMgr.pAdminXferLastBuff;

    if (pBuffer == NULL)
    {
        Debug_Log(cLogNvme, cLogInfo, ("No buffer to get last DW data! \n"));
        return cEcOutOfResources;
    }

    MEM_SET(pBuffer, 0, bufferSize);
    pAdminCmd->ctx.attr.b.xferDir = cXferH2d;
    SinglePrpTransfer(pAdminCmd, pBuffer, prp, transferSize, cNoAutoFreeBuffer, handlerFptr);

    return cEcNoError;
}

static int State_Prp1DataTransfer(state_ctx_t* sctx)
{
     AdminDataTransferInfo_t* pAdminDataTransferInfo = (AdminDataTransferInfo_t *)sctx;
     HostAdminCmdCtx_t* pAdminCmd = pAdminDataTransferInfo->req;
     NvmeAdminCmd_t* pAdminCmdCdb = (NvmeAdminCmd_t*)pAdminCmd->adminCmd.ADW;
     uint32_t transferSize = pAdminDataTransferInfo->totalTransferSize - pAdminDataTransferInfo->prp2TransferSize;

     Debug_Log(cLogNvme, cLogDebug, ("State_Prp1DataTransfer transferSize=%x\n", transferSize));

     SinglePrpTransfer(pAdminCmd, pAdminDataTransferInfo->targetBuffer, pAdminCmdCdb->PRP1_SGL,
        transferSize, cNoAutoFreeBuffer, &CommonPrpTransferDone);

     return stm_pause;
}

static int State_Prp2DataTransfer(state_ctx_t* sctx)
{
    AdminDataTransferInfo_t* pAdminDataTransferInfo = (AdminDataTransferInfo_t *)sctx;
    HostAdminCmdCtx_t* pAdminCmd = pAdminDataTransferInfo->req;
    NvmeAdminCmd_t* pAdminCmdCdb = (NvmeAdminCmd_t*)pAdminCmd->adminCmd.ADW;
    uint32_t prp1XferSize = pAdminDataTransferInfo->totalTransferSize - pAdminDataTransferInfo->prp2TransferSize;

    Debug_Log(cLogNvme, cLogDebug, ("State_Prp2DataTransfer prp1XferSize=%x\n", prp1XferSize));

    if (((pAdminDataTransferInfo->prp2TransferSize % sizeof(uint32_t)) != 0) && (gSocRevision < SOC_REV_B0))
    {
        Error_t errStatus = cEcNoError;
        uint64_t prp2 = pAdminCmdCdb->PRP2_SGL;

        Debug_Log(cLogNvme, cLogInfo, ("PRP2 is non-DW aligned data, size is 0x%x\n", pAdminDataTransferInfo->prp2TransferSize));

        pAdminDataTransferInfo->currentPrpEntry = 0;
        prp2 += pAdminDataTransferInfo->prp2TransferSize / sizeof(uint32_t) * sizeof(uint32_t);
        errStatus = TransferLastDwAlignedData(pAdminCmd, prp2, &StateDwAlignedDataTransferDone);
        if (errStatus == cEcOutOfResources)
        {
            Debug_Log(cLogNvme, cLogInfo, ("No buffer for PRP2 alignment!\n"));
            State_PendToStateList(&gStatePauseCtxQueue, sctx);
            return stm_pause;
        }
    }
    else
    {
        SinglePrpTransfer(pAdminCmd, (void*)((uintptr_t)pAdminDataTransferInfo->targetBuffer+prp1XferSize), pAdminCmdCdb->PRP2_SGL,
            pAdminDataTransferInfo->prp2TransferSize, cNoAutoFreeBuffer, &Prp2DataTransferDone);
    }

    return stm_pause;
}

static int State_DataXferDone(state_ctx_t* sctx)
{
    AdminDataTransferInfo_t* pAdminDataTransferInfo = (AdminDataTransferInfo_t *)sctx;
    HostAdminCmdCtx_t* pAdminCmd = pAdminDataTransferInfo->req;
    Debug_Log(cLogNvme, cLogDebug, ("State_DataXferDone\n"));

    if (pAdminDataTransferInfo->handlerFptr != NULL)
    {
        pAdminDataTransferInfo->handlerFptr(pAdminCmd);
    }
/*
    if ((pAdminDataTransferInfo->autoFreeBuffer == cAutoFreeBuffer) && (pAdminDataTransferInfo->targetBuffer != NULL))
    {
        //MEM_FreeBuffer(pAdminDataTransferInfo->targetBuffer);
    }

    if (pAdminDataTransferInfo->prpListBuffer != NULL)
    {
        //MEM_FreeBuffer(pAdminDataTransferInfo->prpListBuffer);
    }
*/
    if (pAdminDataTransferInfo->xferEoC == cXferEocAfterNotification)
    {
        NvmeCmd_AdminComplete(pAdminCmd, pAdminCmd->ctx.cmdId, &pAdminCmd->sdb, pAdminCmd->ctx.error);
    }

    //MEM_FreeBuffer(pAdminDataTransferInfo);

    return stm_quit;
}

static void CommonPrpTransferDone(void* pContext)
{
    HostAdminCmdCtx_t *pAdminCmd = (HostAdminCmdCtx_t *)pContext;
    AdminDataTransferInfo_t *pAdminDataTransferInfo = (AdminDataTransferInfo_t *)pAdminCmd->xferInfo;
    HostCmd_t* pHostCmd = &pAdminCmd->ctx;
    Debug_Log(cLogNvme, cLogDebug, ("CommonPrpTransferDone\n"));
    pHostCmd->attr.b.xferDir = pAdminDataTransferInfo->xferDir;

    if (pHostCmd->error == cEcNoError)
    {
        HalNvme_DatmReleaseAdminCommand(pHostCmd->cmdId);
        State_RunNextState(&pAdminDataTransferInfo->state);
    }
    else
    {
        Debug_Log(cLogNvme, cLogInfo, ("CommonPrpTransferDone error %x\n", pHostCmd->error));
        State_DataXferDone(&pAdminDataTransferInfo->state);
    }
}

static void Prp2DataTransferDone(void* pContext)
{
    Debug_Log(cLogNvme, cLogDebug, ("Prp2DataTransferDone\n"));

    HostAdminCmdCtx_t *pAdminCmd = (HostAdminCmdCtx_t *)pContext;
    AdminDataTransferInfo_t *pAdminDataTransferInfo = (AdminDataTransferInfo_t *)pAdminCmd->xferInfo;
    State_RunNextState(&pAdminDataTransferInfo->state);
}

void SinglePrpTransfer(HostAdminCmdCtx_t* pAdminCmd, void* pBuffer, uint64_t prp1, uint32_t xferCount, AutoFreeBuffer_t autoFreeBuffer, HcmdHandler_t handlerFptr)
{
    pAdminCmd->ctx.attr.b.xferEoC = cXferEocManual;
    NvmeAdminCmd_SetPrp(pAdminCmd->ctx.cmdId, prp1, 0);

    if ((xferCount % sizeof(uint32_t)) != 0)
    {
        ASSERT(gSocRevision >= SOC_REV_B0);
        NvmeCmd_TransferNonDwordAlignedWholeData(pAdminCmd, pBuffer, xferCount, autoFreeBuffer, handlerFptr);
    }
    else
    {
        NvmeCmd_TransferDwordAlignedWholeData(pAdminCmd, pBuffer, xferCount, autoFreeBuffer, handlerFptr);
    }
}

static int State_GetPrpList(state_ctx_t* sctx)
{
    AdminDataTransferInfo_t* pAdminDataTransferInfo = (AdminDataTransferInfo_t *)sctx;
    HostAdminCmdCtx_t* pAdminCmd = pAdminDataTransferInfo->req;
    NvmeAdminCmd_t* pAdminCmdCdb = (NvmeAdminCmd_t*)pAdminCmd->adminCmd.ADW;
    uint32_t bufferSize = pAdminDataTransferInfo->prp2EntryCount * sizeof(uint64_t);
    void *pBuffer = gAdminCmdXferMgr.pAdminXferPRP2Buff;

    Debug_Log(cLogNvme, cLogDebug, ("State_GetPrpList, bufferSize=%x\n", bufferSize));

    if (pBuffer == NULL)
    {
        Debug_Log(cLogNvme, cLogInfo, ("No buffer to fetch PRP list! \n"));
        State_PendToStateList(&gStatePauseCtxQueue, sctx);
        return stm_pause;
    }

    MEM_SET(pBuffer, 0, bufferSize);
    pAdminDataTransferInfo->prpListBuffer = pBuffer;
    pAdminCmd->ctx.attr.b.xferDir = cXferH2d; //Get RPR list need host from device

    SinglePrpTransfer(pAdminCmd, pBuffer, pAdminCmdCdb->PRP2_SGL, bufferSize, cNoAutoFreeBuffer, &CommonPrpTransferDone);

    return stm_pause;
}

static int State_PrpListDataTransfer(state_ctx_t* sctx)
{
    AdminDataTransferInfo_t* pAdminDataTransferInfo = (AdminDataTransferInfo_t *)sctx;
    HostAdminCmdCtx_t* pAdminCmd = pAdminDataTransferInfo->req;
    uint32_t *pBuffer = (uint32_t*)pAdminDataTransferInfo->prpListBuffer;
    uint32_t mps = 1 << (12 + HalNvme_ControllerGetMemoryPageSize(NVME_GET_FUNCTION_INDEX(pAdminCmd->ctx.cmdId)));
    uint32_t xferSize = 0;
    uint64_t prp = 0;
    uint32_t prp1XferSize = pAdminDataTransferInfo->totalTransferSize - pAdminDataTransferInfo->prp2TransferSize;
    uint32_t offset = prp1XferSize + (pAdminDataTransferInfo->currentPrpEntry * mps);

    xferSize = pAdminDataTransferInfo->prp2TransferSize - (pAdminDataTransferInfo->currentPrpEntry * mps);
    prp = MAKE_U64(*(pBuffer+pAdminDataTransferInfo->currentPrpEntry * 2 + 1), *(pBuffer + pAdminDataTransferInfo->currentPrpEntry * 2));

    Debug_Log(cLogNvme, cLogDebug, ("State_PrpListDataTransfer, xferSize=%x\n", xferSize));

    if (xferSize > mps)
    {
        xferSize = mps;

        SinglePrpTransfer(pAdminCmd, (void*)((uintptr_t)pAdminDataTransferInfo->targetBuffer + offset), prp,
             xferSize, cNoAutoFreeBuffer, &CommonPrpListTransferDone);
    }
    else // the last one
    {
        if (((xferSize % sizeof(uint32_t)) != 0) && (gSocRevision < SOC_REV_B0))
        {
            Error_t errStatus = cEcNoError;

            Debug_Log(cLogNvme, cLogInfo, ("Last PRP entry in PRP list, non-DW aligned data, size is 0x%x\n", xferSize));

            prp += xferSize / sizeof(uint32_t) * sizeof(uint32_t);
            errStatus = TransferLastDwAlignedData(pAdminCmd, prp, &StateDwAlignedDataTransferDone);
            if (errStatus != cEcNoError)
            {
                Debug_Log(cLogNvme, cLogInfo, ("No buffer for last PRP entry alignment!\n"));
                State_PendToStateList(&gStatePauseCtxQueue, sctx);
                return stm_pause;
            }
        }
        else
        {
            SinglePrpTransfer(pAdminCmd, (void*)((uintptr_t)pAdminDataTransferInfo->targetBuffer + offset), prp,
                xferSize, cNoAutoFreeBuffer, &LastPrpListTransferDone);
        }
    }

    return stm_pause;
}

static void CommonPrpListTransferDone(void* pContext)
{
    HostAdminCmdCtx_t *pAdminCmd = (HostAdminCmdCtx_t *)pContext;
    AdminDataTransferInfo_t* pAdminDataTransferInfo = (AdminDataTransferInfo_t *)pAdminCmd->xferInfo;
    HostCmd_t* pHostCmd = &pAdminCmd->ctx;
    pAdminDataTransferInfo->currentPrpEntry++;
    Debug_Log(cLogNvme, cLogDebug, ("CommonPrpListTransferDone, pAdminDataTransferInfo->currentPrpEntry=%x\n", pAdminDataTransferInfo->currentPrpEntry));

    if (pHostCmd->error == cEcNoError)
    {
        HalNvme_DatmReleaseAdminCommand(pHostCmd->cmdId);
        state_step_set(&pAdminDataTransferInfo->state, cAdminLargeCmdPrpListXfer);
        State_RunStateMachine(&pAdminDataTransferInfo->state);
    }
    else
    {
        state_step_set(&pAdminDataTransferInfo->state, cAdminLargeCmdXferDone);
        State_RunStateMachine(&pAdminDataTransferInfo->state);
    }
}

static void LastPrpListTransferDone(void* pContext)
{
    HostAdminCmdCtx_t *pAdminCmd = (HostAdminCmdCtx_t *)pContext;
    AdminDataTransferInfo_t* pAdminDataTransferInfo = (AdminDataTransferInfo_t *)pAdminCmd->xferInfo;
    Debug_Log(cLogNvme, cLogDebug, ("LastPrpListTransferDone\n"));

    state_step_set(&pAdminDataTransferInfo->state, cAdminLargeCmdXferDone);
    State_RunStateMachine(&pAdminDataTransferInfo->state);
}

void TransferMiResp(HostAdminCmdCtx_t* pHostCmd, void* pBuffer, uint32_t transferSize)
{
    MsgMi_t   msgMi = {0};
    NvmeSdb_t miSdb = {0};
    Error_t   error = cEcNoError;

    MEM_CLR((void*)&gMiAdminInfo[gMiAdminXferType], sizeof(MiAdminTransferInfo_t));
    gMiAdminXferType = 0x00;
    msgMi = (MsgMi_t)
    {
        .hdr.b.opCode = cExtraOpMiAdmin,
        .msgType      = 0x01,
        .miCmdSlot    = pHostCmd->miCmdSlot,
        .miPortType   = pHostCmd->miXferType
    };

    Debug_Log(cLogNvmeMI, cLogInfo, ("[MI] TransferMiResp, error: %x, DW0:%x, size:%d, S|%d, P|%d\n",
            pHostCmd->ctx.error,
            pHostCmd->sdb.DW0,
            transferSize,
            pHostCmd->miCmdSlot,
            pHostCmd->miXferType));

    if (pHostCmd->ctx.error == cEcNoError)
    {
        msgMi.miAdminRespSize = transferSize;
        msgMi.miAdminCQ_DW0 = pHostCmd->sdb.DW0;
        msgMi.miAdminCQ_DW1 = pHostCmd->sdb.DW1;
        msgMi.miAdminCQ_DW3 = 0x00;
        MEM_COPY((void *)&smMiAdminXferBuf, pBuffer, transferSize);
        do
        {
            error = AdminExtra_SendBackMiMessage(&msgMi);
        } while (error != cEcNoError);
    }
    else
    {
        msgMi.miAdminRespSize = 0x00;
        SetStatusFromErrorCode(&miSdb, pHostCmd->ctx.error);
        msgMi.miAdminCQ_DW0 = 0x00;
        msgMi.miAdminCQ_DW1 = 0x00;
        msgMi.miAdminCQ_DW3 = miSdb.DW3;
        do
        {
            error = AdminExtra_SendBackMiMessage(&msgMi);
        } while (error != cEcNoError);
    }
}