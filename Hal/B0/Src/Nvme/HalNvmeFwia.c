//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file HalNvmeFwia.c
*
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "BuildCommon.h"
MODULE_SECTION_ITCM

#include "HalNvmeFwia.h"
#include "RegNvmeFwscqe.h"
#include "NvmeSramData.h"
#include "HalCpu.h"
#include "DeviceTypes.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
//Check whether the specified queue index is valid.
#ifdef UT_DEBUG
#define CHECK_QUEUE_INDEX_RANGE(qIndex, error)   do\
{                                                  \
    if ((qIndex) >= NVME_MAX_NUM_OF_SQ_CQ_PAIR)    \
    {                                              \
        return (error);                            \
    }                                              \
} while(0)
#else
#define CHECK_QUEUE_INDEX_RANGE(qIndex, error)
#endif

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
ATTR_ALWAYS_INLINE static void* FwiaPopCqEntry(HalFwQueueMgr_t *pCqInfo, uint32_t entrySize);
ATTR_ALWAYS_INLINE static uint32_t FwiaPopCqEntries(HalFwQueueMgr_t *pCqInfo, HalFwAvailBufAddr_t* pAvailInfo, uint32_t maxDwCount);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Enable FW Interaction Accelerator

    @param[in]  enable          true:enable; false:disable

    @return    none
**/
//-----------------------------------------------------------------------------
DRAM_CODE
void HalNvme_FwiaEnable(bool enable)
{
    if (enable)
    {
        rNvmeFwscqe.engineCfg.b.EN = 1;
    }
    else
    {
        rNvmeFwscqe.engineCfg.b.EN = 0;
    }
}

void HalNvme_FwiaSqEnable(uint32_t sqIndex, bool enable)
{
    if (enable)
    {
        rNvmeFwscqe.sqControl[sqIndex].b.EN = 1;
    }
    else
    {
        rNvmeFwscqe.sqControl[sqIndex].b.EN = 0;
    }
}

bool HalNvme_CheckFwiaSqEnable(uint32_t sqIndex)
{
    if (rNvmeFwscqe.sqControl[sqIndex].b.EN)
    {
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Configure all SQ pointer posting.This is the configuration for all SQs
         12 SQ/CQ pair share the same coalescing thresholds for posting feature

    @param[in]  enable          true: Enable pointer posting; false:disable pointer posting
    @param[in]  entryThreshold  This field specifies the entry threshold of the Pointer Posting feature. This is a 0's based value
    @param[in]  timeThreshold   This field specifies the time threshold of the Pointer Posting feature. This is a 0's based value

    @return    none
**/
//-----------------------------------------------------------------------------
IDS_CODE
void HalNvme_FwiaConfigureAllSqPointerPosting(bool enable, uint32_t entryThreshold, uint32_t timeThreshold)
{
    if (enable)
    {
        rNvmeFwscqe.sqCfg.b.ENABLEPOINTERPOSTING = 1;
        rNvmeFwscqe.sqPointerPostingEntryThr.b.ENTRYTHRESHOLD = entryThreshold;
        rNvmeFwscqe.sqPointerPostingTimeThr.b.TIMETHRESHOLD = timeThreshold;
    }
    else
    {
        rNvmeFwscqe.sqCfg.b.ENABLEPOINTERPOSTING = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Configure all CQ pointer posting.This is the configuration for all CQs

    @param[in]  enable          true: Enable pointer posting; false:disable pointer posting
    @param[in]  entryThreshold  This field specifies the entry threshold of the Pointer Posting feature. This is a 0's based value
    @param[in]  timeThreshold   This field specifies the time threshold of the Pointer Posting feature. This is a 0's based value

    @return    none
**/
//-----------------------------------------------------------------------------
IDS_CODE
void HalNvme_FwiaConfigureAllCqPointerPosting(bool enable, uint32_t entryThreshold, uint32_t timeThreshold)
{
    if (enable)
    {
        rNvmeFwscqe.cqCfg.b.ENABLEPOINTERPOSTING = 1;
        rNvmeFwscqe.cqPointerPostingEntryThr.b.ENTRYTHRESHOLD = entryThreshold;
        rNvmeFwscqe.cqPointerPostingTimeThr.b.TIMETHRESHOLD = timeThreshold;
    }
    else
    {
        rNvmeFwscqe.cqCfg.b.ENABLEPOINTERPOSTING = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Configure CQ interrupt threshold.This is the configuration for all CQs

    @param[in]  enable          CQ Interrupt Enable. true:enable; false:disable
    @param[in]  entryThreshold  This field specifies the entry threshold for triggering the interrupt. This is a 0's based value
    @param[in]  timeThreshold   This field specifies the time threshold for triggering the interrupt. This is a 0's based value

    @return    none
**/
//-----------------------------------------------------------------------------
IDS_CODE
void HalNvme_FwiaConfigureAllCqIntrThreshold(bool enable, uint32_t entryThreshold, uint32_t timeThreshold)
{
    if (enable)
    {
        rNvmeFwscqe.cqCfg.b.ENABLEINTERRUPT = 1;
        rNvmeFwscqe.cqIntrEntryThr.b.ENTRYTHRESHOLD = entryThreshold;
        rNvmeFwscqe.cqIntrTimeThr.b.TIMETHRESHOLD = timeThreshold;
    }
    else
    {
        rNvmeFwscqe.cqCfg.b.ENABLEINTERRUPT = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Configure SQ fetch threshold.This is the configuration for all SQs

    @param[in]  fetchThreshold  SQ fetching threshold in unit of DWs. This is a 0's based value.
                                When the valid DW entries in SQ internal buf is less than or equal to the threshold
                                SQ fetching will be trigggered if TCM SQ is not empty

    @return    none
**/
//-----------------------------------------------------------------------------
DRAM_CODE
void HalNvme_FwiaConfigureAllSqFetchThreshold(uint32_t fetchThreshold)
{
    rNvmeFwscqe.sqFetchThr.b.THRESHOLD = fetchThreshold;
}
//-----------------------------------------------------------------------------
/**
    @brief Init the specified SQ of SQ/CQ pair
      Since all the SQs share the same configure of the pointer posting feature,
      The caller should make sure first use HalNvme_FwiaConfigureAllSqPointerPosting to config the pointer posting once
      then call this API to init the specified SQ

    @param[in]  sqIndex         SQ Index. (0 to 11)
    @param[in]  sqSize          SQ Size.1's based; in unit of DWs. Make sure its multiples of 3DWs. HW not support wrap-around condition
                                caller must make sure allocate the buffer size = queue size + queue mgr size. Use HalNvme_FwiaCalcQueueSize to calc the queue size
    @param[in]  entrySize       The entry size is sizeof the specified entry / 4. In unit of DWs.The specified entry include NvmeFwiaFwllXferEntry_t, NvmeFwiaHwllXferEntry_t and NvmeFwiaMrEntry_t
                                eg: entrySize = sizeof(NvmeFwiaFwllXferEntry_t) / 4;
    @param[out]  pSqInfo        Pointer to FW SQ information. HAL will convert it to AXI address when set to HW.

    @return     Error code      cEcNoError: No Error
                                cEcInvalidParameter: pSqInfo == NULL
                                cEcOutOfRange: queue index out of range
                                cEcNotAligned: real queue buffer not entry size aligned or not DW aligned
**/
//-----------------------------------------------------------------------------
DRAM_CODE
Error_t HalNvme_FwiaInitSq(uint32_t sqIndex, uint32_t sqSize, uint32_t entrySize, HalFwQueueMgr_t *pSqInfo)
{
    CHECK_POINTER_VALUE(pSqInfo, cEcInvalidParameter);
    CHECK_QUEUE_INDEX_RANGE(sqIndex, cEcOutOfRange);

    uint32_t lsbAddr = (uint32_t)pSqInfo + sizeof(HalFwQueueMgr_t);

    if (((sqSize % NVME_SQ_ENTRY_SIZE) != 0) || ((sqSize % entrySize) != 0) || ((entrySize % NVME_SQ_ENTRY_SIZE) != 0) || (!TEST_ALIGNED(lsbAddr, NVME_FWIA_QUEUE_ALIGN)))
    {
        return cEcNotAligned;
    }

    if(rNvmeFwscqe.sqReadPointer[sqIndex].b.RPTR % entrySize)
    {
        return cEcNotAligned;
    }
    rNvmeFwscqe.sqWritePointer[sqIndex].b.WPTR = rNvmeFwscqe.sqReadPointer[sqIndex].b.RPTR;
    //Init FW Queue MGR
    if (rNvmeFwscqe.sqCfg.b.ENABLEPOINTERPOSTING)
    {
        lsbAddr -= 4;
        pSqInfo->sq.enPtrPost = 1;
        pSqInfo->sq.ptrPost0.rdPtr = rNvmeFwscqe.sqReadPointer[sqIndex].b.RPTR;
        pSqInfo->sq.ptrPost0.wrPtr = rNvmeFwscqe.sqWritePointer[sqIndex].b.WPTR;
    }
    else
    {
        pSqInfo->sq.enPtrPost = 0;
        pSqInfo->sq.noPtrPost.pHwRdPtr = (volatile uint32_t *)(&rNvmeFwscqe.sqReadPointer[sqIndex]);
    }
    pSqInfo->sq.sig = HAL_QUEUE_SIG;
    pSqInfo->sq.queueSize = sqSize;
    pSqInfo->sq.fwWrPtr = rNvmeFwscqe.sqWritePointer[sqIndex].b.WPTR; //local write pointer of SQ
    pSqInfo->sq.hwWrPtr = rNvmeFwscqe.sqWritePointer[sqIndex].b.WPTR;
    pSqInfo->sq.pHwWrPtr = (volatile uint32_t*)(&rNvmeFwscqe.sqWritePointer[sqIndex]);

    //Configure Q property
    uint64_t axiAddress = HalCpu_GetAxiAddr((uint64_t)lsbAddr);
    rNvmeFwscqe.sqLsbBaseAddress[sqIndex] = LOW32(axiAddress);
    rNvmeFwscqe.sqMsbBaseAddress[sqIndex].b.MSBADDR = 0;
    rNvmeFwscqe.sqSize[sqIndex].b.SIZE = sqSize - 1;

    //Enable SQ
    rNvmeFwscqe.sqControl[sqIndex].b.EN = 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Init the specified CQ of SQ/CQ pairs
      Since all the CQ of SQ/CQ pairs share the same configure of the pointer posting feature,
      The caller should make sure first use HalNvme_FwiaConfigureAllCqPointerPosting to config the pointer posting once
      then call this API to init the specified CQ of SQ/CQ pairs

    @param[in]  cqIndex         CQ Index. (0 to 11)
    @param[in]  cqSize          CQ Size.1's based; in unit of DWs
                                caller must make sure allocate the buffer size = queue size + queue mgr size
    @param[out]  pCqInfo        Pointer to FW CQ information. HAL will convert it to AXI address when set to HW.

    @return     Error code      cEcNoError: No Error
                                cEcInvalidParameter: pCqInfo == NULL
                                cEcOutOfRange: queue index out of range
                                cEcNotAligned: real queue buffer not DW aligned
**/
//-----------------------------------------------------------------------------
DRAM_CODE
Error_t HalNvme_FwiaInitCq(uint32_t cqIndex, uint32_t cqSize, HalFwQueueMgr_t *pCqInfo)
{
    CHECK_POINTER_VALUE(pCqInfo, cEcInvalidParameter);
    CHECK_QUEUE_INDEX_RANGE(cqIndex, cEcOutOfRange);

    uint32_t lsbAddr = (uint32_t)pCqInfo + sizeof(HalFwQueueMgr_t);

    if (!TEST_ALIGNED(lsbAddr, NVME_FWIA_QUEUE_ALIGN))
    {
        return cEcNotAligned;
    }

    rNvmeFwscqe.cqReadPointer[cqIndex].b.RPTR = rNvmeFwscqe.cqWritePointer[cqIndex].b.WPTR;
    //Init CQ MGR
    if (rNvmeFwscqe.cqCfg.b.ENABLEPOINTERPOSTING)
    {
        lsbAddr -= 4;
        pCqInfo->cq.enPtrPost = 1;
        pCqInfo->cq.ptrPost0.rdPtr = rNvmeFwscqe.cqReadPointer[cqIndex].b.RPTR;
        pCqInfo->cq.ptrPost0.wrPtr = rNvmeFwscqe.cqWritePointer[cqIndex].b.WPTR;
    }
    else
    {
        pCqInfo->cq.enPtrPost = 0;
        pCqInfo->cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)(&rNvmeFwscqe.cqWritePointer[cqIndex]);
    }
    pCqInfo->cq.sig = HAL_QUEUE_SIG;
    pCqInfo->cq.queueSize = cqSize;
    pCqInfo->cq.fwPhaseTag = 0;
    pCqInfo->cq.fwRdPtr = rNvmeFwscqe.cqReadPointer[cqIndex].b.RPTR;
    pCqInfo->cq.hwRdPtr = rNvmeFwscqe.cqReadPointer[cqIndex].b.RPTR;
    pCqInfo->cq.pHwRdPtr = (volatile uint32_t*)(&rNvmeFwscqe.cqReadPointer[cqIndex]);

    //Configure CQ property
    uint64_t axiAddress = HalCpu_GetAxiAddr((uint64_t)lsbAddr);
    rNvmeFwscqe.cqLsbBaseAddress[cqIndex] = LOW32(axiAddress);
    rNvmeFwscqe.cqMsbBaseAddress[cqIndex].b.MSBADDR = 0;
    rNvmeFwscqe.cqSize[cqIndex].b.SIZE = cqSize - 1;

    //Enable CQ
    rNvmeFwscqe.cqControl[cqIndex].b.EN = 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Init the Standalone command CQ(Admin Cmd CQ or IO Cmd CQ)

    @param[in]  cqType              Standalone cq type(admin cmd cq or io cmd cq)
    @param[in]  queueSize           CMD CQ Size.1's based; in unit of DWs. Make sure its multiples of entry size. HW not support wrap-around condition
                                    caller must make sure allocate the buffer size = queue size + queue mgr size
    @param[out]  pQueueInfo         Pointer to CQ information. HAL will convert it to AXI address when set to HW.
    @param[in]  entrySize           Entry size. in unit of DWs. For admin cq,it's 17DWs; For io cq, it's depend on the cmd mode
    @param[in]  ppEnable            Pointer Posting Enable. true:enable; false:disable
    @param[in]  entryThreshold      This field specifies the entry threshold of the Pointer Posting feature. This is a 0's based value
    @param[in]  timeThreshold       This field specifies the time threshold of the Pointer Posting feature. This is a 0's based value
    @param[in]  intrEnable          Interrupt Enable. true:enable; false:disable
    @param[in]  intrEntryThreshold  This field specifies the entry threshold for triggering the interrupt. This is a 0's based value
    @param[in]  intrTimeThreshold   This field specifies the time threshold for triggering the interrupt. This is a 0's based value

    @return     Error code          cEcNoError: No Error
                                    cEcInvalidParameter: pQueueInfo == NULL
                                    cEcNotAligned: real queue buffer not entry size aligned or not DW aligned
**/
//-----------------------------------------------------------------------------
IDS_CODE
Error_t HalNvme_FwiaInitStandaloneCq(StandaloneCqType_t cqType, uint32_t queueSize, HalFwQueueMgr_t *pQueueInfo, uint32_t entrySize,
                                     bool ppEnable, uint32_t entryThreshold, uint32_t timeThreshold,
                                     bool intrEnable, uint32_t intrEntryThreshold, uint32_t intrTimeThreshold, uint32_t bootMode)
{
    CHECK_POINTER_VALUE(pQueueInfo, cEcInvalidParameter);

    uint32_t lsbAddr = (uint32_t)pQueueInfo + sizeof(HalFwQueueMgr_t);

    if (((queueSize % entrySize) != 0) || (!TEST_ALIGNED(lsbAddr, NVME_FWIA_QUEUE_ALIGN)))
    {
        return cEcNotAligned;
    }

    if ((cqType == cAdminCmdCq) && (rNvmeFwscqe.fwAcmdBufWritePointer.b.WPTR % entrySize))
    {
        return cEcNotAligned;
    }

    if ((cqType == cIoCmdCq) && (rNvmeFwscqe.fwIocmdBufWritePointer.b.WPTR % entrySize))
    {
        return cEcNotAligned;
    }

    //Init Queue MGR
    if (ppEnable)
    {
        lsbAddr -= 4;
        pQueueInfo->cq.enPtrPost = 1;
    }
    else
    {
        pQueueInfo->cq.enPtrPost = 0;
        if (cAdminCmdCq == cqType)
        {
            pQueueInfo->cq.noPtrPost.pHwWrPtr = (volatile uint32_t *)(&rNvmeFwscqe.fwAcmdBufWritePointer);
        }
        else
        {
            pQueueInfo->cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)(&rNvmeFwscqe.fwIocmdBufWritePointer);
        }
    }
    pQueueInfo->cq.sig = HAL_QUEUE_SIG;
    pQueueInfo->cq.queueSize = queueSize;
    pQueueInfo->cq.fwPhaseTag = 1;

    //Configure Queue property
    if (cAdminCmdCq == cqType)
    {
        if (bootMode == cInitBootCold)
        {
            rNvmeFwscqe.fwAcmdBufReadPointer.b.RPTR = rNvmeFwscqe.fwAcmdBufWritePointer.b.WPTR;
        }
        if (ppEnable)
        {
            pQueueInfo->cq.ptrPost0.rdPtr = rNvmeFwscqe.fwAcmdBufReadPointer.b.RPTR;
            pQueueInfo->cq.ptrPost0.wrPtr = rNvmeFwscqe.fwAcmdBufWritePointer.b.WPTR;
        }
        pQueueInfo->cq.fwRdPtr = rNvmeFwscqe.fwAcmdBufReadPointer.b.RPTR;
        pQueueInfo->cq.hwRdPtr = rNvmeFwscqe.fwAcmdBufReadPointer.b.RPTR;
        pQueueInfo->cq.pHwRdPtr = (volatile uint32_t*)(&rNvmeFwscqe.fwAcmdBufReadPointer);
        //Configure admin pointer posting
        if (ppEnable)
        {
            rNvmeFwscqe.fwAcmdBufCfg.b.ENABLEPOINTERPOSTING = 1;
            rNvmeFwscqe.fwAcmdBufPointerPostingEntryThr.b.ENTRYTHRESHOLD = entryThreshold;
            rNvmeFwscqe.fwAcmdBufPointerPostingTimeThr.b.TIMETHRESHOLD = timeThreshold;
        }

        //Configure admin interrupt
        if (intrEnable)
        {
            rNvmeFwscqe.fwAcmdBufCfg.b.ENABLEINTERRUPT = 1;
            rNvmeFwscqe.fwAcmdBufIntrEntryThr.b.ENTRYTHRESHOLD = intrEntryThreshold;
            rNvmeFwscqe.fwAcmdBufIntrTimeThr.b.TIMETHRESHOLD = intrTimeThreshold;
        }
        //Configure admin cmd property
        rNvmeFwscqe.fwAcmdBufLsbBaseAddress = LOW32(HalCpu_GetAxiAddr((uint64_t)lsbAddr));
        rNvmeFwscqe.fwAcmdBufMsbBaseAddress.b.MSBADDR = 0;
        rNvmeFwscqe.fwAcmdBufSize.b.SIZE = queueSize - 1;
        rNvmeFwscqe.fwAcmdBufControl.b.EN = 1;
    }
    else
    {
        if (bootMode == cInitBootCold)
        {
            rNvmeFwscqe.fwIocmdBufReadPointer.b.RPTR = rNvmeFwscqe.fwIocmdBufWritePointer.b.WPTR;
        }

        if (ppEnable)
        {
            pQueueInfo->cq.ptrPost0.rdPtr = rNvmeFwscqe.fwIocmdBufReadPointer.b.RPTR;
            pQueueInfo->cq.ptrPost0.wrPtr = rNvmeFwscqe.fwIocmdBufWritePointer.b.WPTR;
        }
        pQueueInfo->cq.fwRdPtr = rNvmeFwscqe.fwIocmdBufReadPointer.b.RPTR;
        pQueueInfo->cq.hwRdPtr = rNvmeFwscqe.fwIocmdBufReadPointer.b.RPTR;
        pQueueInfo->cq.pHwRdPtr = (volatile uint32_t*)&rNvmeFwscqe.fwIocmdBufReadPointer;

        //Configure IO Q pointer posting
        if (ppEnable)
        {
            rNvmeFwscqe.fwIocmdBufCfg.b.ENABLEPOINTERPOSTING = 1;
            rNvmeFwscqe.fwIocmdBufPointerPostingEntryThr.b.ENTRYTHRESHOLD = entryThreshold;
            rNvmeFwscqe.fwIocmdBufPointerPostingTimeThr.b.TIMETHRESHOLD = timeThreshold;
        }
        //Configure IO Q interrupt
        if (intrEnable)
        {
            rNvmeFwscqe.fwIocmdBufCfg.b.ENABLEINTERRUPT = 1;
            rNvmeFwscqe.fwIocmdBufIntrEntryThr.b.ENTRYTHRESHOLD = intrEntryThreshold;
            rNvmeFwscqe.fwIocmdBufIntrTimeThr.b.TIMETHRESHOLD = intrTimeThreshold;
        }
        //Configure IO Q property
        rNvmeFwscqe.fwIocmdBufLsbBaseAddress = LOW32(HalCpu_GetAxiAddr((uint64_t)lsbAddr));
        rNvmeFwscqe.fwIocmdBufMsbBaseAddress.b.MSBADDR = 0;
        rNvmeFwscqe.fwIocmdBufSize.b.SIZE = queueSize - 1;
        rNvmeFwscqe.fwIocmdBufControl.b.EN = 1;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get a valid entry of the specified SQ of SQ/CQ pair

    @param[in]  pSqInfo         SQ information.
    @param[in]  entrySize       The entry size is sizeof the specified entry / 4. In unit of DWs.The specified entry include NvmeFwiaFwllXferEntry_t, NvmeFwiaHwllXferEntry_t and NvmeFwiaMrEntry_t
                                eg: entrySize = sizeof(NvmeFwiaFwllXferEntry_t) / 4;

    @return                     The pointer to the entry address.Null if no valid entry
**/
//-----------------------------------------------------------------------------
NvmeFwiaSqEntry_t * HalNvme_FwiaRequestSqEntry(HalFwQueueMgr_t *pSqInfo, uint32_t entrySize)
{
    CHECK_POINTER_VALUE(pSqInfo, NULL);
    CHECK_ALIGNMENT_VALUE(entrySize, NVME_SQ_ENTRY_SIZE, NULL);

    uint32_t rdPointer = (pSqInfo->sq.enPtrPost)? pSqInfo->sq.ptrPost0.rdPtr : *(pSqInfo->sq.noPtrPost.pHwRdPtr);
    uint32_t targetPtr;
    NvmeFwiaSqEntry_t* pEntry = NULL;

    if (((pSqInfo->sq.fwWrPtr < rdPointer) && ((pSqInfo->sq.fwWrPtr + entrySize) >= rdPointer)) || ((rdPointer == 0) && ((pSqInfo->sq.fwWrPtr + entrySize) >= pSqInfo->sq.queueSize)))
    {
        return NULL;
    }

    pEntry = (NvmeFwiaSqEntry_t *)((uint32_t)pSqInfo + sizeof(HalFwQueueMgr_t) + (pSqInfo->sq.fwWrPtr << 2));
    targetPtr = (pSqInfo->sq.fwWrPtr + entrySize);
    if (targetPtr >= pSqInfo->sq.queueSize)
    {
        targetPtr -= pSqInfo->sq.queueSize;
    }

    pSqInfo->sq.fwWrPtr = targetPtr;

    return pEntry;
}

//-----------------------------------------------------------------------------
/**
    @brief Get specified number of entry of the specified SQ of SQ/CQ pair
      When get multi entry, after process, caller should also increase multi write pointer

    @param[in]  pSqInfo         SQ information.
    @param[in]  entrySize       The entry size is sizeof the specified entry / 4. In unit of DWs.The specified entry include NvmeFwiaFwllXferEntry_t, NvmeFwiaHwllXferEntry_t and NvmeFwiaMrEntry_t
                                eg: entrySize = sizeof(NvmeFwiaFwllXferEntry_t) / 4;
    @param[in]  entryCnt        The entry count
    @param[out] pAvailInfo      output informations: buffer address and length(entry count)

    @return                     total available DW count of entries
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaRequestSqEntries(HalFwQueueMgr_t *pSqInfo, uint32_t entrySize, uint32_t entryCnt, HalFwAvailBufAddr_t* pAvailInfo)
{
    CHECK_POINTER_VALUE(pSqInfo, 0);
    CHECK_POINTER_VALUE(pAvailInfo, 0);

    if ((entrySize % NVME_SQ_ENTRY_SIZE) != 0)
    {
        return 0;
    }

    uint32_t rdPointer = (pSqInfo->sq.enPtrPost)? pSqInfo->sq.ptrPost0.rdPtr : *(pSqInfo->sq.noPtrPost.pHwRdPtr);
    uint32_t reqDwCnt = entryCnt * entrySize;
    if (pSqInfo->sq.fwWrPtr >= rdPointer)
    {
        if (reqDwCnt < pSqInfo->sq.queueSize - pSqInfo->sq.fwWrPtr)
        {
            pAvailInfo->pBufAddr0 = (uint32_t *)((uint32_t)pSqInfo + sizeof(HalFwQueueMgr_t) + pSqInfo->sq.fwWrPtr * sizeof(uint32_t));
            pAvailInfo->bufLen0 = reqDwCnt;
            pSqInfo->sq.fwWrPtr += reqDwCnt;
            return reqDwCnt;
        }
        else
        {
            uint32_t leftDwCnt = reqDwCnt - pAvailInfo->bufLen0;
            if (leftDwCnt < rdPointer)
            {
                pAvailInfo->pBufAddr0 = (uint32_t *)((uint32_t)pSqInfo + sizeof(HalFwQueueMgr_t) + pSqInfo->sq.fwWrPtr * sizeof(uint32_t));
                pAvailInfo->bufLen0 = pSqInfo->sq.queueSize - pSqInfo->sq.fwWrPtr;
                pAvailInfo->pBufAddr1 = (uint32_t *)((uint32_t)pSqInfo + sizeof(HalFwQueueMgr_t));
                pSqInfo->sq.fwWrPtr = leftDwCnt;
                return reqDwCnt;
            }
            else
            {
                return 0;
            }
        }
    }
    else
    {
        if (reqDwCnt < rdPointer - pSqInfo->sq.fwWrPtr)
        {
            pAvailInfo->pBufAddr0 = (uint32_t *)((uint32_t)pSqInfo + sizeof(HalFwQueueMgr_t) + pSqInfo->sq.fwWrPtr * sizeof(uint32_t));
            pAvailInfo->bufLen0 = reqDwCnt;
            pSqInfo->sq.fwWrPtr += reqDwCnt;
            return reqDwCnt;
        }
        else
        {
            return 0;
        }
    }
}

NvmeFwiaSqEntry_t* HalNvme_FwiaAbortSqEntry(HalFwQueueMgr_t *pSqInfo, uint32_t entrySize)
{
    uint32_t rdPointer = (pSqInfo->sq.enPtrPost) ? pSqInfo->sq.ptrPost0.rdPtr : *(pSqInfo->sq.noPtrPost.pHwRdPtr);
    NvmeFwiaSqEntry_t *pEntry;

    if (pSqInfo->sq.fwWrPtr < entrySize)
    {
        pSqInfo->sq.fwWrPtr = pSqInfo->sq.queueSize - (entrySize - pSqInfo->sq.fwWrPtr);
    }
    else
    {
        pSqInfo->sq.fwWrPtr -= entrySize;
    }
    pEntry = (NvmeFwiaSqEntry_t *)((uint32_t)pSqInfo + sizeof(HalFwQueueMgr_t) + (pSqInfo->sq.fwWrPtr << 2));
    return pEntry;
}


void HalNvme_FwiaAbortSqEntries(HalFwQueueMgr_t *pSqInfo, uint32_t reqSize)
{
    if (pSqInfo->sq.fwWrPtr < reqSize)
    {
        pSqInfo->sq.fwWrPtr = pSqInfo->sq.queueSize - (reqSize - pSqInfo->sq.fwWrPtr);
    }
    else
    {
        pSqInfo->sq.fwWrPtr -= reqSize;
    }
}
//-----------------------------------------------------------------------------
/**
    @brief Get a valid entry of the specified CQ
         It can use to get the entry of CQ of SQ/CQ pairs or Standalone CQ

    @param[in]  pCqInfo         CQ information.

    @return                     The pointer to the entry address.Null if no valid entry
**/
//-----------------------------------------------------------------------------
void* HalNvme_FwiaPopCqEntry(HalFwQueueMgr_t *pCqInfo)
{
    CHECK_POINTER_VALUE(pCqInfo, NULL);

    return FwiaPopCqEntry(pCqInfo, 1);
}

//-----------------------------------------------------------------------------
/**
    @brief Pop all valid entry of the specified CQ
         When pop multi entry, after process, caller should also increase related read pointer

    @param[in]  pCqInfo         CQ information
    @param[out] pAvailInfo      output informations: buffer address and length(entry count)
    @param[in]  maxDwCount      maximun DW count to pop

    @return                     total available DW count of entries
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaPopCqEntries(HalFwQueueMgr_t *pCqInfo, HalFwAvailBufAddr_t* pAvailInfo, uint32_t maxDwCount)
{
    CHECK_POINTER_VALUE(pCqInfo, 0);
    CHECK_POINTER_VALUE(pAvailInfo, 0);

    return FwiaPopCqEntries(pCqInfo, pAvailInfo, maxDwCount);
}

//-----------------------------------------------------------------------------
/**
    @brief Get a valid entry of the specified CQ

    @param[in]  pCqInfo         CQ information.
    @param[in]  entrySize       size of CQ entry(in unit of DWs, for cq pair, it's 1Dw, for Admin cmd cq, it's 17DWs, for io cmd cq, it's based on the cmd mode)

    @return                     The pointer to the entry address.Null if no valid entry
**/
//-----------------------------------------------------------------------------
void* HalNvme_FwiaPopStandaloneCqEntry(HalFwQueueMgr_t *pCqInfo, uint32_t entrySize)
{
    CHECK_POINTER_VALUE(pCqInfo, NULL);

    return FwiaPopCqEntry(pCqInfo, entrySize);
}

//-----------------------------------------------------------------------------
/**
    @brief Pop all valid entry of the specified CQ
         When pop multi entry, after process, caller should also increase related read pointer

    @param[in]  pCqInfo         CQ information
    @param[out] pAvailInfo      output informations: buffer address and length(entry count)
    @param[in]  maxDwCount      maximun DW count to pop

    @return                     total available DW count of entries
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaPopStandaloneCqEntries(HalFwQueueMgr_t *pCqInfo, HalFwAvailBufAddr_t* pAvailInfo, uint32_t maxDwCount)
{
    CHECK_POINTER_VALUE(pCqInfo, 0);
    CHECK_POINTER_VALUE(pAvailInfo, 0);

    return FwiaPopCqEntries(pCqInfo, pAvailInfo, maxDwCount);
}

//-----------------------------------------------------------------------------
/**
    @brief Increase the specified SQ's write pointer by specified number of entry
         SQ entry size is fixed 3DWs, so add multiple of 3DWs.

    @param[in]  pQueueInfo      SQ/CQ information.
    @param[in]  dwCnt           DW count to be added to the write pointer(When write to HW CSRM, or MR need multi entry)

    @return                     Current HW write pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaUpdateSqWritePointer(HalFwQueueMgr_t *pQueueInfo, uint32_t dwCnt)
{
    CHECK_POINTER_VALUE(pQueueInfo, NVME_INVALID_PARAM);
    HalCpu_InsertDataMemoryBarrier();

    if ((pQueueInfo->sq.hwWrPtr + dwCnt) >= pQueueInfo->sq.queueSize)
    {
        pQueueInfo->sq.hwWrPtr = (pQueueInfo->sq.hwWrPtr + dwCnt) - pQueueInfo->sq.queueSize;
    }
    else
    {
        pQueueInfo->sq.hwWrPtr = (pQueueInfo->sq.hwWrPtr + dwCnt);
    }

    *(pQueueInfo->sq.pHwWrPtr) = pQueueInfo->sq.hwWrPtr;

    return pQueueInfo->sq.hwWrPtr;
}

void HalNvme_FwiaAbortSqWritePointer(HalFwQueueMgr_t *pQueueInfo, uint32_t dwCnt)
{
    HalCpu_InsertDataMemoryBarrier();
    if (pQueueInfo->sq.hwWrPtr < dwCnt)
    {
        pQueueInfo->sq.hwWrPtr = pQueueInfo->sq.queueSize - (dwCnt - pQueueInfo->sq.hwWrPtr);
    }
    else
    {
        pQueueInfo->sq.hwWrPtr -= dwCnt;
    }
    *(pQueueInfo->sq.pHwWrPtr) = pQueueInfo->sq.hwWrPtr;
    HalCpu_InsertDataMemoryBarrier();
}
//-----------------------------------------------------------------------------
/**
    @brief Increase the specified CQ's read pointer

    @param[in]  pQueueInfo      CQ information.
    @param[in]  dwCnt           DW count to be added to the read pointer
                                - for cq pair, it's 1Dw
                                - for Admin cmd cq, it's 17DWs
                                - for io cmd cq, it's based on the cmd mode

    @return                     Current HW read pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaUpdateCqReadPointer(HalFwQueueMgr_t *pQueueInfo, uint32_t dwCnt)
{
    CHECK_POINTER_VALUE(pQueueInfo, NVME_INVALID_PARAM);

    if ((pQueueInfo->cq.hwRdPtr + dwCnt) >= pQueueInfo->cq.queueSize)
    {
        pQueueInfo->cq.hwRdPtr = (pQueueInfo->cq.hwRdPtr + dwCnt) - pQueueInfo->cq.queueSize;
    }
    else
    {
        pQueueInfo->cq.hwRdPtr = (pQueueInfo->cq.hwRdPtr + dwCnt);
    }

    *(pQueueInfo->cq.pHwRdPtr) = pQueueInfo->cq.hwRdPtr;

    return pQueueInfo->cq.hwRdPtr;
}

//-----------------------------------------------------------------------------
/**
    @brief Abort Fwia Cq entries.

    @param[in]  pCqInfo         CQ information.
    @param[in]  dwCnt           Numbers of DW count to be aborted.

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalNvme_FwiaAbortCqEntries(HalFwQueueMgr_t *pCqInfo, uint32_t dwCnt)
{
    if (pCqInfo->cq.fwRdPtr < dwCnt)
    {
        pCqInfo->cq.fwRdPtr = pCqInfo->cq.queueSize - (dwCnt - pCqInfo->cq.fwRdPtr);
    }
    else
    {
        pCqInfo->cq.fwRdPtr -= dwCnt;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Check the specified SQ is full (Only use for debug)

    @param[in]  sqIndex          SQ Index. (0 to 11)

    @return    true: full;
               false:not full or queue index out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsSqFull(uint32_t sqIndex)
{
    CHECK_QUEUE_INDEX_RANGE(sqIndex, FALSE);
    return rNvmeFwscqe.sqStatus[sqIndex].b.FULL;
}

//-----------------------------------------------------------------------------
/**
    @brief Check the specified SQ is empty  (Only use for debug)

    @param[in]  sqIndex          SQ Index. (0 to 11)

    @return    true: empty
               false:not empty or queue index out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsSqEmpty(uint32_t sqIndex)
{
    CHECK_QUEUE_INDEX_RANGE(sqIndex, FALSE);
    return rNvmeFwscqe.sqStatus[sqIndex].b.EMPTY;
}

//-----------------------------------------------------------------------------
/**
    @brief Check the specified CQ is full  (Only use for debug)

    @param[in]  cqIndex          CQ Index. (0 to 11)

    @return    true: full
               false:not full or queue index out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsCqFull(uint32_t cqIndex)
{
    CHECK_QUEUE_INDEX_RANGE(cqIndex, FALSE);
    return rNvmeFwscqe.cqStatus[cqIndex].b.FULL;
}

//-----------------------------------------------------------------------------
/**
    @brief Check the specified CQ is empty  (Only use for debug)

    @param[in]  cqIndex          CQ Index. (0 to 11)

    @return    true: empty
               false:not empty or queue index out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsCqEmpty(uint32_t cqIndex)
{
    CHECK_QUEUE_INDEX_RANGE(cqIndex, FALSE);
    return rNvmeFwscqe.cqStatus[cqIndex].b.EMPTY;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the FW ACMD buffer is full  (Only use for debug)

    @param[in]  None

    @return    true: full; false:not full
**/
//-----------------------------------------------------------------------------
DRAM_CODE
bool HalNvme_FwiaIsAcmdQueueFull(void)
{
    return rNvmeFwscqe.fwAcmdBufStatus.b.FULL;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the ACMD buffer is empty  (Only use for debug)

    @param[in]  None
    @return    true: empty; false:not empty
**/
//-----------------------------------------------------------------------------
DRAM_CODE
bool HalNvme_FwiaIsAcmdQueueEmpty(void)
{
    return rNvmeFwscqe.fwAcmdBufStatus.b.EMPTY;
}

//-----------------------------------------------------------------------------
/**
    @brief Check the FW IO buffer is full  (Only use for debug)

    @param[in]  None

    @return    true: full; false:not full
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsIoQueueFull(void)
{
    return rNvmeFwscqe.fwIocmdBufStatus.b.FULL;
}

//-----------------------------------------------------------------------------
/**
    @brief Check the IO buffer is empty  (Only use for debug)

    @param[in]  None
    @return    true: empty; false:not empty
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsIoQueueEmpty(void)
{
    return rNvmeFwscqe.fwIocmdBufStatus.b.EMPTY;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the FIFO Error count

    @param[in]  None

    @return     The number of Error Messages in Error Report FIFO
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaGetErrorCount(void)
{
    return rNvmeFwscqe.errFifoCnt.b.COUNTER;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the error message from error FIFO
           Usage: 1. Read the number of error Messages from Error FIFO
                2. Read related error Message

    @param[in]  None

    @return     errMsg     The error message in error FIFO
**/
//-----------------------------------------------------------------------------
QueueErrorMsg_t HalNvme_FwiaGetErrorMessage(void)
{
    uint32_t errMsgl, errMsgh;
    errMsgh = rNvmeFwscqe.errFifoDw[1];
    errMsgl = rNvmeFwscqe.errFifoDw[0];
    return (QueueErrorMsg_t)(MAKE_U64(errMsgh, errMsgl));
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the FWIA SQ current available buffer size.

    @param[in]  pQueueMgr       Queue manager.

    @return                     0xFFFFFFFF:input pointer is null
                                others:The available buffer Size,DW Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaGetSqAvailableSize(HalFwQueueMgr_t const *pSqInfo)
{
    CHECK_POINTER_VALUE(pSqInfo, 0xFFFFFFFF);

    uint32_t rdPointer = (pSqInfo->sq.enPtrPost)? pSqInfo->sq.ptrPost0.rdPtr : *(pSqInfo->sq.noPtrPost.pHwRdPtr);
    uint32_t availableSize = 0;

    if (pSqInfo->sq.fwWrPtr >= rdPointer)
    {
        availableSize = (pSqInfo->sq.queueSize - pSqInfo->sq.fwWrPtr) + rdPointer;
    }
    else
    {
        availableSize = rdPointer - pSqInfo->sq.fwWrPtr;
    }

    return availableSize - 1;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the Nvme FWIA CQ current available buffer size.

    @param[in]  pQueueMgr       Queue manager.

    @return                     0xFFFFFFFF:input pointer is null
                                others:The available buffer Size,DW Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaGetCqAvailableSize(HalFwQueueMgr_t const *pCqInfo)
{
    CHECK_POINTER_VALUE(pCqInfo, 0xFFFFFFFF);
    uint32_t wrPointer = (pCqInfo->cq.enPtrPost) ? pCqInfo->cq.ptrPost0.wrPtr : *(pCqInfo->cq.noPtrPost.pHwWrPtr);
    uint32_t availableSize = 0;

    if (pCqInfo->cq.fwRdPtr > wrPointer)
    {
        availableSize = (pCqInfo->cq.queueSize - pCqInfo->cq.fwRdPtr) + wrPointer;
    }
    else
    {
        availableSize = wrPointer - pCqInfo->cq.fwRdPtr;
    }

    return availableSize;
}

//-----------------------------------------------------------------------------
/**
    @brief Get a valid entry of the specified CQ
         It can use to get the entry of CQ of SQ/CQ pairs or Standalone CQ

    @param[in]  pCqInfo         CQ information.
    @param[in]  entrySize       size of CQ entry(in unit of DWs, for cq pair, it's 1Dw, for Admin cmd cq, it's 17DWs, for io cmd cq, it's based on the cmd mode)

    @return                     The pointer to the entry address.Null if no valid entry
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void* FwiaPopCqEntry(HalFwQueueMgr_t *pCqInfo, uint32_t entrySize)
{
    CHECK_POINTER_VALUE(pCqInfo, NULL);

    uint32_t wrPointer = (pCqInfo->cq.enPtrPost) ? pCqInfo->cq.ptrPost0.wrPtr : *(pCqInfo->cq.noPtrPost.pHwWrPtr);
    void* pEntry = NULL;

    if (pCqInfo->cq.fwRdPtr == wrPointer) //CQ Empty
    {
        return NULL;
    }

    pEntry = (void *)((uint32_t)pCqInfo + sizeof(HalFwQueueMgr_t) + pCqInfo->cq.fwRdPtr * sizeof(uint32_t));

    if ((pCqInfo->cq.fwRdPtr + entrySize) >= pCqInfo->cq.queueSize)
    {
        pCqInfo->cq.fwRdPtr = (pCqInfo->cq.fwRdPtr + entrySize) - pCqInfo->cq.queueSize;
    }
    else
    {
        pCqInfo->cq.fwRdPtr = (pCqInfo->cq.fwRdPtr + entrySize);
    }

    return pEntry;
}

//-----------------------------------------------------------------------------
/**
    @brief Pop all valid entry of the specified CQ
         It can use to get the entry of CQ of SQ/CQ pairs or Standalone CQ
         When pop multi entry, after process, caller should also increase related read pointer

    @param[in]  pCqInfo         CQ information
    @param[out] pAvailInfo      output informations: buffer address and length(entry count)
    @param[in]  maxDwCount      maximun DW count to pop

    @return                     total available DW count of entries
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint32_t FwiaPopCqEntries(HalFwQueueMgr_t *pCqInfo, HalFwAvailBufAddr_t* pAvailInfo, uint32_t maxDwCount)
{
    CHECK_POINTER_VALUE(pCqInfo, 0);
    CHECK_POINTER_VALUE(pAvailInfo, 0);

    uint32_t wrPointer = (pCqInfo->cq.enPtrPost) ? pCqInfo->cq.ptrPost0.wrPtr : *(pCqInfo->cq.noPtrPost.pHwWrPtr);

    pAvailInfo->pBufAddr0 = (uint32_t *)((uint32_t)pCqInfo + sizeof(HalFwQueueMgr_t) + pCqInfo->cq.fwRdPtr * sizeof(uint32_t));

    if (pCqInfo->cq.fwRdPtr > wrPointer)
    {
        pAvailInfo->bufLen0 = pCqInfo->cq.queueSize - pCqInfo->cq.fwRdPtr;

        if (wrPointer > 0)
        {
            pAvailInfo->bufLen1 = wrPointer;
            pAvailInfo->pBufAddr1 = (uint32_t *)((uint32_t)pCqInfo + sizeof(HalFwQueueMgr_t));
        }
        else
        {
            pAvailInfo->pBufAddr1 = NULL;
        }
        if ((pAvailInfo->bufLen0 + wrPointer) > maxDwCount)
        {
            if (pAvailInfo->bufLen0 > maxDwCount)
            {
                pAvailInfo->bufLen0 = maxDwCount;
            }
            pCqInfo->cq.fwRdPtr += maxDwCount;
            if (pCqInfo->cq.fwRdPtr >= pCqInfo->cq.queueSize)
            {
                pCqInfo->cq.fwRdPtr -= pCqInfo->cq.queueSize;
            }

            return maxDwCount;
        }
        else
        {
            pCqInfo->cq.fwRdPtr = wrPointer;
            return pAvailInfo->bufLen0 + wrPointer;
        }
    }
    else
    {
        pAvailInfo->bufLen0 = wrPointer - pCqInfo->cq.fwRdPtr;
        if (pAvailInfo->bufLen0 > maxDwCount)
        {
            pAvailInfo->bufLen0 = maxDwCount;
        }
        pCqInfo->cq.fwRdPtr += pAvailInfo->bufLen0;

        return pAvailInfo->bufLen0;
    }
}
