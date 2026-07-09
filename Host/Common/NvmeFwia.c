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

//=============================================================================
//
//! @file
//! @brief NVME module middle layer APIs
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "MemorySection.h"
#include "Debug.h"
#include "HalNvmeFwia.h"
#include "ErrorCodes.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "NvmeFwia.h"
#include "FirmwareConfig.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
///@bref Nvme Fwia CQ status type
typedef enum
{
    cCcSts  = 0,    ///< 0 the CQ indicates CMD completion status; The index field is CMD index;
    cDtdSts = 1,    ///< 1 the CQ indicates Data transfer done status; The index field is CMD index;
    cMrdSts = 2     ///< 2 the CQ indicates Manual request done status; The index field is Manual request index;
} NvmeFwiaCqStsType_t;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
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
    @brief Enable FWIA engine

    @param[in]  enable      enable/disable FWIA

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeFwia_Enable(bool enable)
{
    //check if all queue inited

    //Enable
    HalNvme_FwiaEnable(enable);
}

//-----------------------------------------------------------------------------
/**
    @brief Init the specified CQ of SQ/CQ pairs

    @param[in]  cqType              cAdminCmdCq or cIoCmdCq
    @param[in]  entrySize           Admin command struct size(NvmeFwAdmCmd_t) or IO command struct size in DW unit
    @param[in]  cqEntryNum          CQ cmd count.

    @return     queue mgr address if success; Null if failed
**/
//-----------------------------------------------------------------------------
HalFwQueueMgr_t *NvmeFwia_InitStandaloneCq(StandaloneCqType_t cqType, uint32_t entrySize, uint32_t cqEntryNum)
{
    uint32_t queueSize = cqEntryNum * entrySize;
    uint32_t queueBufferSize = NVME_FWIA_GET_TOTAL_QUEUE_SIZE(queueSize * sizeof(uint32_t));
    HalFwQueueMgr_t * pCqTcmAddr = NULL;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);


    pCqTcmAddr = FWIA_IN_IDS? (HalFwQueueMgr_t *)MEM_AllocSids(queueBufferSize, NVME_FWIA_QUEUE_ALIGN): (HalFwQueueMgr_t *)MEM_AllocDtcm(queueBufferSize, NVME_FWIA_QUEUE_ALIGN);

    ASSERT(pCqTcmAddr != NULL);
    MEM_CLR(pCqTcmAddr, queueBufferSize);

    HalNvme_FwiaInitStandaloneCq(cqType, queueSize, pCqTcmAddr, entrySize, true, 0, 0x10, false, 1, 0x10, (uint32_t)pFwCfg->bootMode);

    Debug_Log(cLogHost, cLogInfo, ("create FWIA standable CQ, address(0x%x)!\n", (uint32_t)pCqTcmAddr));
    //Debug_DumpMemU32((uint32_t)pCqTcmAddr, sizeof(HalFwQueueMgr_t));

    return (HalFwQueueMgr_t *)pCqTcmAddr;
}
//-----------------------------------------------------------------------------
/**
    @brief Init the specified SQ of SQ/CQ pairs

    @param[in]  qIndex          SQ/CQ pair Index. (0 to 11)
    @param[in]  entrySize       SQ entry Size.in unit of DWs. It's the sizeof the specified cmd/4
    @param[in]  entryCnt        SQ entry count.

    @return     queue mgr address if success; Null if failed
**/
//-----------------------------------------------------------------------------
HalFwQueueMgr_t * NvmeFwia_InitSq(uint32_t qIndex, uint32_t entrySize, uint32_t entryCnt)
{
    if (qIndex >= cNvmeFwiaSqCqMaxNumber)
    {
        return NULL;
    }

    if ((0 == entrySize) || (0 == entryCnt))
    {
        return NULL;
    }

    //Init SQ
    uint32_t queueSize = entrySize * entryCnt;
    uint32_t queueBufferSize = NVME_FWIA_GET_TOTAL_QUEUE_SIZE(queueSize * sizeof(uint32_t));
    void* pSqTcmAddr = FWIA_IN_IDS? MEM_AllocSids(queueBufferSize, NVME_FWIA_QUEUE_ALIGN): MEM_AllocDtcm(queueBufferSize, NVME_FWIA_QUEUE_ALIGN);

    ASSERT(pSqTcmAddr != NULL);
    MEM_CLR(pSqTcmAddr, queueBufferSize);
    Error_t result = HalNvme_FwiaInitSq(qIndex, queueSize, entrySize, (HalFwQueueMgr_t *)pSqTcmAddr);

    if (cEcNoError != result)
    {
        return NULL;
    }

    Debug_Log(cLogHost, cLogInfo, ("[FWIA] SQ(0x%x)Addr(0x%x)\n", qIndex, pSqTcmAddr));
    //Debug_DumpMemU32((uint32_t)pSqTcmAddr, sizeof(HalFwQueueMgr_t));

    return (HalFwQueueMgr_t *)pSqTcmAddr;
}

//-----------------------------------------------------------------------------
/**
    @brief Init the specified CQ of SQ/CQ pairs

    @param[in]  qIndex          SQ/CQ pair Index. (0 to 11)
    @param[in]  cqEntryNum      CQ cmd count.
    @param[in]  enBroadcast     Enable Broadcast CQ.

    @return     queue mgr address if success; Null if failed
**/
//-----------------------------------------------------------------------------
HalFwQueueMgr_t *NvmeFwia_InitCq(uint32_t qIndex, uint32_t cqEntryNum, bool enBroadcast)
{
    HalFwQueueMgr_t* pCqMgr = NULL;
    if (qIndex >= cNvmeFwiaSqCqMaxNumber)
    {
        return NULL;
    }

    uint32_t queueSize = cqEntryNum;
    uint32_t queueBufferSize = NVME_FWIA_GET_TOTAL_QUEUE_SIZE(queueSize * sizeof(uint32_t));
    void* pCqTcmAddr = NULL;
    pCqTcmAddr = FWIA_IN_IDS? MEM_AllocSids(queueBufferSize, NVME_FWIA_QUEUE_ALIGN): MEM_AllocDtcm(queueBufferSize, NVME_FWIA_QUEUE_ALIGN);
    ASSERT(pCqTcmAddr != NULL);
    MEM_CLR(pCqTcmAddr, queueBufferSize);
    pCqMgr = (HalFwQueueMgr_t *)pCqTcmAddr;
    pCqMgr->cq.enBroadcast = enBroadcast;

    Error_t result = HalNvme_FwiaInitCq(qIndex, queueSize, (HalFwQueueMgr_t *)pCqTcmAddr);
    if (cEcNoError != result)
    {
        return NULL;
    }

    Debug_Log(cLogHost, cLogInfo, ("create FWIA CQ(0x%x), address(0x%x)!\n", qIndex, pCqTcmAddr));
    //Debug_DumpMemU32((uint32_t)pCqTcmAddr, sizeof(HalFwQueueMgr_t));

    return (HalFwQueueMgr_t *)pCqTcmAddr;
}

//-----------------------------------------------------------------------------
/**
    @brief Preset Common HW IO CMD data in HW IO CMD SQ
        Common IO cmd sq. Preset NvmeHwIoCmdDw1 and rca/wca

    @param[in]  pQueueInfo      SQ information

    @return     Error code      cEcNoError: No Error
                                cEcIllegalRequest: Queueinfo error
**/
//-----------------------------------------------------------------------------
Error_t NvmeFwia_PresetIoCmdQueue(HalFwQueueMgr_t *pQueueInfo)
{
    if (NULL == pQueueInfo)
    {
        return cEcIllegalRequest;
    }

    NvmeFwiaFwllXferEntry_t *pCmd = (NvmeFwiaFwllXferEntry_t *)((uint32_t)pQueueInfo + sizeof(HalFwQueueMgr_t));
    uint32_t cmdCnt = pQueueInfo->sq.queueSize / NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t);

    for (uint32_t i = 0; i < cmdCnt; i++)
    {
        pCmd->dw1.dwId = 1;
        pCmd->dw1.did = cHwCsrm;
        pCmd->dw1.dataMask = 0;

        pCmd->rcaWca.did = cRcaFifo;
        pCmd->rcaWca.dw1v = 0;
        pCmd->rcaWca.dw2v = 0;
        pCmd++;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Preset Read HW IO CMD data in HW IO CMD SQ
        In Ids mode read cmd sq. Preset NvmeHwIoCmdDw0_t and rca

    @param[in]  pQueueInfo      SQ information

    @return     Error code      cEcNoError: No Error
                                cEcIllegalRequest: Queueinfo error
**/
//-----------------------------------------------------------------------------
Error_t NvmeFwia_PresetHwllReadCmdQueue(HalFwQueueMgr_t *pQueueInfo)
{
    if (NULL == pQueueInfo)
    {
        return cEcIllegalRequest;
    }

    NvmeFwiaHwllXferEntry_t *pCmd = (NvmeFwiaHwllXferEntry_t *)((uint32_t)pQueueInfo + sizeof(HalFwQueueMgr_t));
    uint32_t cmdCnt = pQueueInfo->sq.queueSize / NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaHwllXferEntry_t);

    for (uint32_t i = 0; i < cmdCnt; i++)
    {
        pCmd->rca.did = cRcaFifo;
        pCmd->rca.dw1v = 0;
        pCmd->rca.dw2v = 0;
        pCmd->rca.dw[0].all = 0;
        pCmd->rca.dw[1].all = 0;
        pCmd++;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Preset IO MR SQ data
          When use HW IO CQE mode.Preset dw3, dw4 of the mr fifo

    @param[in]  pQueueInfo      SQ information

    @return     Error code      cEcNoError: No Error
                                cEcIllegalRequest: Queueinfo error
**/
//-----------------------------------------------------------------------------
Error_t NvmeFwia_PresetMrCmdQueue(HalFwQueueMgr_t *pQueueInfo)
{
    if (NULL == pQueueInfo)
    {
        return cEcIllegalRequest;
    }

    NvmeFwiaMrEntry_t *pCmd = (NvmeFwiaMrEntry_t *)((uint32_t)pQueueInfo + sizeof(HalFwQueueMgr_t));
    uint32_t cmdCnt = pQueueInfo->sq.queueSize / NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaMrEntry_t);

    for (uint32_t i = 0; i < cmdCnt; i++)
    {
        pCmd->entry[0].did = cMrFifo;
        pCmd->entry[0].data0 = 0;
        pCmd->entry[0].data1 = 0;

        pCmd->entry[1].did = cMrFifo;
        pCmd->entry[1].data0 = 0;
        pCmd->entry[1].data1 = 0;
        pCmd++;
    }

    return cEcNoError;
}
