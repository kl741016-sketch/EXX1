//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief NVME host I/F protocol service code - Command Completion
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "NvmeMrq.h"
#include "HalFwQueueMgr.h"
#include "HalNvmeBsrm.h"
#include "HalNvmeFwia.h"
#include "NvmeFwia.h"
#include "Debug.h"
#include "NvmeStatusCodes.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "PerfMonitor.h"
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
#include "PersistentEventLog.h"
#endif
#include "ErrorInformationLog.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static Error_t SendStatus(uint32_t cmdId,const NvmeSdb_t *pSdb, bool isIoCmd);
void SetStatusFromErrorCode(NvmeSdb_t* pSdb, Error_t error);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
static HalFwQueueMgr_t* gFwiaMrSq = NULL;      ///< M7 map to cNvmeFwiaQosQueue0, R8 map to cNvmeFwiaQosQueue0
static HalFwQueueMgr_t* gFwiaMrdCq = NULL;     ///< M7 map to cNvmeFwiaQosQueue0, R8 map to cNvmeFwiaQosQueue0
static uint32_t *mcqFifo[MRQ_ENTRY_CNT];       ///< MCQ FIFOs Backup. Used by CQ full error handling.
static uint32_t gMcqRepostBitmap = 0;          ///< MCQ repost bitmap, (0 means not reposted, 1 means that may be reposted. Used by CQ full error handling.)
NvmeCmplEntry_t* gHostCmdStatus;
uint32_t gMcqMapping[MRQ_ENTRY_CNT];
HalFwQueueMgr_t* gNvmeFwiaBeWrDoneSqMgr = NULL;
HalFwQueueMgr_t* gNvmeFwiaBeWrDoneCqMgr = NULL;
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Init Manual request queue pair

    @param[in]  qIndex      Queue Index

    @return None
**/
//-----------------------------------------------------------------------------
void Nvme_InitManualRequestQueuePair(uint32_t qIndex)
{
    HalFwQueueMgr_t *pAddr = NULL;
    bool bTimeout = false;

    do
    {
        Mrvl_WaitUntil((gNvmeFwiaSig == NVME_FWIA_SIG), 160000 * 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogCommon, cLogError, ("FWIA init Timeout\n"));
        }
    } while (bTimeout);

    //init MR SQ and preset
    pAddr = NvmeFwia_InitSq(qIndex, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaMrEntry_t), MRQ_ENTRY_CNT);
    gFwiaMrSq = pAddr;
    NvmeFwia_PresetMrCmdQueue(pAddr);

    pAddr = NvmeFwia_InitCq(qIndex, MRQ_ENTRY_CNT, 0);
    gFwiaMrdCq = pAddr;

    for (uint32_t i = 0; i < MRQ_ENTRY_CNT; i++)
    {
        gMcqMapping[i] = INVALID_NVME_CID;
    }

    void *buffer = MEM_AllocDtcm(sizeof(uint32_t) * 4 * MRQ_ENTRY_CNT, 4);
    ASSERT(buffer != NULL);
    for (int i = 0; i < MRQ_ENTRY_CNT; i++)
    {
        mcqFifo[i] = buffer + i * sizeof(uint32_t) * 4;
    }

    Debug_Log(cLogNvme, cLogInfo, ("Manual request Q pair(0x%X) MR(0x%X), MRD(0x%X)\n", qIndex, gFwiaMrSq, gFwiaMrdCq));
}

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
Error_t NvmeCmd_Complete(uint32_t cmdId, NvmeSdb_t *pSdb, Error_t cmdError, bool isIoCmd, bool needReleaseCiabm)
{
    Error_t result = cEcNoError;

    if (cmdError != cEcNoError)
    {
        SetStatusFromErrorCode(pSdb, cmdError);

        #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        if (pSdb->SCT == cMediaErrors)
        {
            if ((pSdb->SC != cAccessDenied) && (pSdb->SC != cDeallocatedOrUnwrittenLogicalBlock))
            {
                UpdatePersistentHardwareEvent(cMEDIA_STS, pSdb);
            }
        }
        #endif

        if (pSdb->M)
        {
            // Extended error information is provided when the More (M) bit is set to ‘1’ in the Status Field for the completion queue entry associated with the command that completed with error
            BuildErrorInfoLogEntry(TRUE, isIoCmd, cmdId, pSdb, cmdError);
        }
        result = SendStatus(cmdId, pSdb, isIoCmd);
    }
    else
    {
        result = SendStatus(cmdId, pSdb, isIoCmd);
    }

    // if (isAutoEoc)
    // {
    //     return result;
    // }

    // result = SendStatus(cmdId, pSdb, isIoCmd);

    if ((result == cEcNoError) && (needReleaseCiabm))
    {
         HalNvme_ReleaseCommand(isIoCmd, cmdId);
    }
    else
    {
        if(result) Debug_Log(cLogHostEoc, cLogInfo, ("[HCMD_C:%X][%x]\n", cmdId, result));
    }
    return result;
}

void NvmeMrq_ResetRepostBitmap(void)
{
    gMcqRepostBitmap = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Release command's manual CQ request ID.

    @param[in] cmdId      host command index

    @return None
**/
//-----------------------------------------------------------------------------
void NvmeMrq_ReleaseCmdMcqId(uint32_t cmdId)
{
    uint32_t i;

    for(i = 0; i < MRQ_ENTRY_CNT; i++)
    {
        if(gMcqMapping[i] == cmdId)
        {
            Debug_Log(cLogHost, cLogDebug, ("NvmeMrq_ReleaseCmdMcqId Cmd[%x %x]\n", cmdId, i));
            HalNvme_FreeMcqIndex(i);
            gMcqMapping[i] = INVALID_NVME_CID;
            break;
        }
    }
}

IDS_CODE
void NvmeMrq_ReleaseMcq(uint8_t mcqId)
{
    Debug_Log(cLogHost, cLogDebug, ("NvmeMrq_ReleaseMcq %x\n", mcqId));
    HalNvme_FreeMcqIndex(mcqId);
    gMcqMapping[mcqId] = INVALID_NVME_CID;
}

DRAM_CODE void NvmeMrq_RepostMcq(uint8_t mcqId)
{
    Error_t result = cEcNoError;

    if (gMcqRepostBitmap & BIT(mcqId))
    {
        // mcq id is in repostbitmap
        if (gMcqMapping[mcqId] != INVALID_NVME_CID)
        {
            // HW I/O mode (cmd activated), clear CABM
            uint32_t cmdIndex = gMcqMapping[mcqId];
            if(HalNvme_BsrmIsCabmSet(cmdIndex))
            {
                HalNvme_BsrmClrDtdbm(cmdIndex);
                HalNvme_BsrmClrCcbm(cmdIndex);
                HalNvme_BsrmClrCabm0(cmdIndex);
                HalNvme_BsrmClrRdrbm0(cmdIndex);
            }
            else
            {
                if(HalNvme_BsrmIsCiabmSet(cmdIndex))
                {
                    HalNvme_BsrmClrCiabm(cmdIndex);
                }
            }
        }
        // default mode, do nothing.

        // release MCQ index
        NvmeMrq_ReleaseMcq(mcqId);
        // AEN
    }
    else
    {
        // repost
        if (FWIA_EN)
        {
            result = HalNvme_RepostNvmeCqByFwia(gFwiaMrSq, mcqFifo[mcqId]);
            if (result != cEcNoError)
            {
                // repost out of resource handling
                Debug_Log(cLogHost, cLogDebug, ("repost CQ fail. MCQ index %x, result %x\n", mcqId, result));
            }
        }
        else
        {
            HalNvme_RepostNvmeCqByFifo(mcqFifo[mcqId]);
        }

        // set mcq id in repostbitmap
        gMcqRepostBitmap |= BIT(mcqId);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Update MCQ in use bitmap for FWIA mode and release the CQ done's command resource.

    @param[in] None

    @return None
**/
//-----------------------------------------------------------------------------
inline void NvmeMrq_UpdateMcqIdexByFwia(void)
{
    Error_t result = cEcNoError;
    uint32_t mcqDoneBitmap = 0;
    uint32_t mcqIndex = 0;

    HalNvme_UpdateMcqIndexByFwia(gFwiaMrdCq, &mcqDoneBitmap);
    if ((mcqDoneBitmap != 0) && (gMcqRepostBitmap != 0))
    {
        // clear done mcq id in repost bitmap
        gMcqRepostBitmap &= ~mcqDoneBitmap;
    }
    while (mcqDoneBitmap != 0)
    {
        mcqIndex = 31 - __clz(mcqDoneBitmap);
        mcqDoneBitmap &= ~BIT(mcqIndex);

        if(gMcqMapping[mcqIndex] != INVALID_NVME_CID)
        {
            HalNvme_ReleaseCommand(TRUE, gMcqMapping[mcqIndex]);
        }
        gMcqMapping[mcqIndex] = INVALID_NVME_CID;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Send status to host, Completion of Host command.

    @param[in]  cmdId             hardware command identifier
    @param[in]  pSdbBuf           Status data buffer pointer
    @param[in]  isIoCmd           admin cmd or io cmd

    @return                       cEcNoError: No error
                                  cEcOutOfResources: No valid mcq index or mcq entry
**/
//-----------------------------------------------------------------------------
Error_t SendStatus(uint32_t cmdId, const NvmeSdb_t *pSdb, bool isIoCmd)
{
    Error_t result = cEcNoError;
    uint32_t mcqDoneBitmap;

    if (FWIA_EN)
    {
        ASSERT(gFwiaMrSq != NULL);
        NvmeMrq_UpdateMcqIdexByFwia();
        uint32_t mcqIndex = HalNvme_GetFreeMcqIndex();
        if (U32_MAX == mcqIndex)
        {
            return cEcOutOfResources;
        }

        result = HalNvme_PostNvmeCqByFwia(cmdId, pSdb, (isIoCmd? cCqeHwIo : cCqeDefault), gFwiaMrSq, mcqIndex, mcqFifo[mcqIndex]);
        if ((cEcNoError == result) && isIoCmd)
        {
            // HW IO mode, save cmd index
            gMcqMapping[mcqIndex] = cmdId;
        }
    }
    else
    {
        HalNvme_UpdateMcqIndexByFifo();

        uint32_t mcqIndex = HalNvme_GetFreeMcqIndex();
        if (U32_MAX == mcqIndex)
        {
            return cEcOutOfResources;
        }

        HalNvme_PostNvmeCqByFifo(cmdId, pSdb, (isIoCmd? cCqeHwIo : cCqeDefault), mcqIndex, mcqFifo[mcqIndex]);
        if (isIoCmd)
        {
            // HW IO mode, save cmd index
            gMcqMapping[mcqIndex] = cmdId;
        }
    }
    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Set status according to the error code

    @param[in]  pSdb      pointer to command status block
    @param[in]  error     error code

    @return host command handler function pointer
**/
//-----------------------------------------------------------------------------
void SetStatusFromErrorCode(NvmeSdb_t* pSdb, Error_t error)
{
    if (Nvme_IsStatusErrorCode(error) || Nvme_IsMediaReadErrorCode(error))
    {
        pSdb->SC  = ((uint32_t)error >> 0) & 0xFF;
        pSdb->SCT = ((uint32_t)error >> STATUS_CODE_TYPE_OFFSET) & 0x07;
        pSdb->M   = ((uint32_t)error >> MORE_OFFSET) & 0x01;
        pSdb->DNR = ((uint32_t)error >> DO_NOT_RETRY_OFFSET) & 0x01;
    }
    else
    {
        pSdb->SC  = (uint32_t)error;
        pSdb->SCT = (uint32_t)cVendorSpecific;
        pSdb->M   = (uint32_t)MORE_STATUS_INFO;
        pSdb->DNR = (uint32_t)DO_NOT_RETRY;
    }
}

void PresetBeWriteDoneQueue(HalFwQueueMgr_t *pQueueInfo)
{
    uint32_t idx;

    if (pQueueInfo != NULL)
    {
        NvmeFwiaBeWrDoneEntry_t *pCmd = (NvmeFwiaBeWrDoneEntry_t *)((uint32_t)pQueueInfo + sizeof(HalFwQueueMgr_t));
        uint32_t cmdCnt = pQueueInfo->sq.queueSize / NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaBeWrDoneEntry_t);

        NvmeHwIoCmdDw0_t wrDw0;
        MEM_CLR((void*)&wrDw0, sizeof(NvmeHwIoCmdDw0_t));

        for (idx = 0; idx < cmdCnt; idx++)
        {
            pCmd->dw0.dwId = 0;
            pCmd->dw0.did = cHwCsrm;
            pCmd->dw0.data = wrDw0.all;
            pCmd->dw0.dataMask = U32_ALL_BIT_SET & (~ (BE_WRITE_DONE_BIT));
            pCmd++;
        }
    }
}

void InitBeWriteDoneQueuePair(void)
{
    //if (_HOST_CORES_ != 1)
    {
        HalFwQueueMgr_t *pAddr = NvmeFwia_InitSq(cNvmeFwiaQosBeWriteDoneQueue, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaBeWrDoneEntry_t), BE_WRITE_DONE_QUEUE_ENTRY_CNT);
        gNvmeFwiaBeWrDoneSqMgr = pAddr;
        //Preset BE write done SQ
        PresetBeWriteDoneQueue(pAddr);
        pAddr = NvmeFwia_InitCq(cNvmeFwiaQosBeWriteDoneQueue, BE_WRITE_DONE_QUEUE_ENTRY_CNT, 0);
        gNvmeFwiaBeWrDoneCqMgr = pAddr;
    }
}
