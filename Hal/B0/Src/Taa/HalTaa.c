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
* @file HalTaa.c
*
* The Table Access Assist APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_IDS

#include "HalTaa.h"
#include "RegTaa.h"
#include "HalCpu.h"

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
#ifdef UT_DEBUG
#define TAA_POINTER_CHECK_RET_NULL(ptr)         do{                                             \
                                                    if ((ptr) == NULL)                          \
                                                    {                                           \
                                                        return NULL;                            \
                                                    }                                           \
                                                 }while(0)
/// Check input pointer whether null or not
#define CHECK_PTR_RET_VAL(ptr, returnVal)      do{                                            \
                                                    if ((ptr) == NULL)                        \
                                                    {                                         \
                                                        return (returnVal);                   \
                                                    }                                         \
                                                 } while(0)
#else
#define TAA_POINTER_CHECK_RET_NULL(ptr)
#define CHECK_PTR_RET_VAL(ptr, returnVal)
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
ATTR_ALWAYS_INLINE static uint32_t* GetSqEntry(HalFwQueueMgr_t* pQueueManager);
ATTR_ALWAYS_INLINE static uint32_t GetSqEntries(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, HalFwAvailBufAddr_t* pAvailInfo);
ATTR_ALWAYS_INLINE static uint32_t UpdateSqTailPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount);
ATTR_ALWAYS_INLINE static void* PopCqEntry(HalFwQueueMgr_t* pQueueManager, uint32_t entrySize);
ATTR_ALWAYS_INLINE static uint32_t PopCqEntries(HalFwQueueMgr_t* pQueueManager, HalFwAvailBufAddr_t* pAvailInfo, uint32_t entrySize);
ATTR_ALWAYS_INLINE static uint32_t UpdateCqHeadPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount);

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
    @brief Initialize Taa Submission queue for Random and List-based access functions and communication counter
    update,include Set the base address and entry count of Submission Queue and whether need to enable or disable
    the TAA queue pointer post feature.

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Queue entry count
    @param[in]  ptrPostEn               pointer posting enable/disable

    @return     TAA error code          cEcNoError: No Error
                                        cEcInvalidParameter: pQueueManager == NULL
                                        cEcNotAligned: real queue buffer not 8B aligned
**/
//-----------------------------------------------------------------------------
DRAM_CODE
Error_t HalTaa_InitSq(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, bool ptrPostEn)
{
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    if (pQueueManager == NULL || entryCount == 0)
    {
        return cEcInvalidParameter;
    }

    if (!TEST_ALIGNED((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t), 8))
    {
        return cEcNotAligned;
    }

    rTaa.submissionQueueTailPointer.b.SQ_TAIL_PTR = rTaa.submissionQueueHeadPointer.b.SQ_HEAD_PTR;
    if (ptrPostEn)
    {
        // Enable pointer posting
        rTaa.queueAttr.b.DIS_PTR_POST_SQ_CQ = 0;
        pQueueManager->sq.ptrPost1.rdPtr = rTaa.submissionQueueHeadPointer.b.SQ_HEAD_PTR;
        pQueueManager->sq.ptrPost1.wrPtr = rTaa.submissionQueueTailPointer.b.SQ_TAIL_PTR;
    }
    else
    {
        pQueueManager->sq.noPtrPost.pHwRdPtr = (volatile uint32_t*)&rTaa.submissionQueueHeadPointer;
        // Disable pointer posting
        rTaa.queueAttr.b.DIS_PTR_POST_SQ_CQ = 1;
    }

    pQueueManager->sq.enPtrPost = ptrPostEn? 1 : 0;
    pQueueManager->sq.queueSize = entryCount;
    pQueueManager->sq.sig = HAL_QUEUE_SIG;
    pQueueManager->sq.fwWrPtr = rTaa.submissionQueueTailPointer.b.SQ_TAIL_PTR;
    pQueueManager->sq.hwWrPtr = rTaa.submissionQueueTailPointer.b.SQ_TAIL_PTR;
    pQueueManager->sq.pHwWrPtr = (volatile uint32_t*)&rTaa.submissionQueueTailPointer;

    queueBaseAddr = (uint64_t)pQueueManager + sizeof(HalFwQueueMgr_t) - 8;
    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);
    rTaa.submissionQueueBaseAddressLowSqAddrLow = LOW32(queueBaseAxiAddr);
    rTaa.submissionQueueBaseAddressHighSqAddrHigh = HIGH32(queueBaseAxiAddr);
    rTaa.queueAttr.b.SQ_SIZE = entryCount;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Initialize Taa Completion queue for Random and List-based access functions and communication counter update,
    include Set the base address and entry count of Completion Queue and whether need to enable or disable the TAA queue
    pointer post feature.

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Queue entry count
    @param[in]  ptrPostEn               pointer posting enable/disable

    @return     TAA error code          cEcNoError: No Error
                                        cEcInvalidParameter: pQueueManager == NULL or qSize == 0
                                        cEcNotAligned: queue size not aligned with entry size, or real queue buffer not 8B aligned
**/
//-----------------------------------------------------------------------------
DRAM_CODE
Error_t HalTaa_InitCq(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, bool ptrPostEn)
{
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    if (pQueueManager == NULL || entryCount == 0)
    {
        return cEcInvalidParameter;
    }

    if (!TEST_ALIGNED((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t), 8))
    {
        return cEcNotAligned;
    }

    rTaa.completionQueueHeadPointer.b.CQ_HEAD_PTR = rTaa.completionQueueTailPointer.b.CQ_TAIL_PTR;
    if (ptrPostEn)
    {
        // Enable pointer posting
        rTaa.queueAttr.b.DIS_PTR_POST_SQ_CQ = 0;
        pQueueManager->cq.ptrPost1.wrPtr = rTaa.completionQueueTailPointer.b.CQ_TAIL_PTR;
        pQueueManager->cq.ptrPost1.rdPtr = rTaa.completionQueueHeadPointer.b.CQ_HEAD_PTR;
    }
    else
    {
        pQueueManager->cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)&rTaa.completionQueueTailPointer;
        // Disable pointer posting
        rTaa.queueAttr.b.DIS_PTR_POST_SQ_CQ = 1;
    }

    pQueueManager->cq.enPtrPost = ptrPostEn? 1 : 0;
    pQueueManager->cq.queueSize = entryCount;
    pQueueManager->cq.sig = HAL_QUEUE_SIG;
    pQueueManager->cq.fwRdPtr = rTaa.completionQueueHeadPointer.b.CQ_HEAD_PTR;
    pQueueManager->cq.hwRdPtr = rTaa.completionQueueHeadPointer.b.CQ_HEAD_PTR;
    pQueueManager->cq.pHwRdPtr = (volatile uint32_t*)&rTaa.completionQueueHeadPointer;

    queueBaseAddr = (uint64_t)pQueueManager + sizeof(HalFwQueueMgr_t) - 8;
    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);
    rTaa.completionQueueBaseAddressLowCqAddrLow = LOW32(queueBaseAxiAddr);
    rTaa.completionQueueBaseAddressHighCqAddrHigh = HIGH32(queueBaseAxiAddr);
    rTaa.queueAttr.b.CQ_SIZE = entryCount;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Initialize Taa Alert Message Fifo queue for communication counter and treatment counter, include Set the
    base address and entry count of Alert Fifo Queue and whether need to enable or disable the TAA queue pointer post
    feature.
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue), the queue base address
                                        is shared for 8 R8 cores.
    @param[in]  entryCount              Queue entry count
    @param[in]  ptrPostEn               pointer posting enable/disable
    @param[in]  IntEntryThr             entry threshold for interrupt if interrupt is enabled

    @return     TAA error code          cEcNoError: No Error
                                        cEcInvalidParameter: pQueueManager == NULL or qSize == 0
                                        cEcNotAligned: queue size not aligned with entry size, or real queue buffer not 8B aligned
**/
//-----------------------------------------------------------------------------
// Error_t HalTaa_InitAlertFifoQueue(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, bool ptrPostEn, uint32_t IntEntryThr)
// {
//     uint64_t queueBaseAddr;
//     uint64_t queueBaseAxiAddr;
//     if (pQueueManager == NULL || entryCount == 0)
//     {
//         return cEcInvalidParameter;
//     }

//     if (!TEST_ALIGNED((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t), 8))
//     {
//         return cEcNotAligned;
//     }

//     rTaa.alertMessageFifoHeadPointerAlertFifoHeadPtr = rTaa.alertMessageFifoTailPointerAlertFifoTailPtr;
//     if (ptrPostEn)
//     {
//         rTaa.alertMessageFifoAttr.b.DIS_PTR_POST_ALERT_FIFO = 0;
//         pQueueManager->cq.ptrPost1.wrPtr = rTaa.alertMessageFifoTailPointerAlertFifoTailPtr;
//         pQueueManager->cq.ptrPost1.rdPtr = rTaa.alertMessageFifoHeadPointerAlertFifoHeadPtr;
//     }
//     else
//     {
//         rTaa.alertMessageFifoAttr.b.DIS_PTR_POST_ALERT_FIFO = 1;
//         pQueueManager->cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)&rTaa.alertMessageFifoTailPointerAlertFifoTailPtr;
//     }

//     pQueueManager->cq.enPtrPost = ptrPostEn? 1 : 0;
//     pQueueManager->cq.queueSize = entryCount;
//     pQueueManager->cq.sig = HAL_QUEUE_SIG;
//     pQueueManager->cq.fwRdPtr = rTaa.alertMessageFifoHeadPointerAlertFifoHeadPtr;
//     pQueueManager->cq.hwRdPtr = rTaa.alertMessageFifoHeadPointerAlertFifoHeadPtr;
//     pQueueManager->cq.pHwRdPtr = (volatile uint32_t*)&rTaa.alertMessageFifoHeadPointerAlertFifoHeadPtr;

//     queueBaseAddr = (uint64_t)pQueueManager + sizeof(HalFwQueueMgr_t) - 8;
//     queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);
//     rTaa.alertMessageFifoBaseAddressLowAlertFifoAddrLow = LOW32(queueBaseAxiAddr);
//     rTaa.alertMessageFifoBaseAddressHighAlertFifoAddrHigh = HIGH32(queueBaseAxiAddr);
//     rTaa.alertMessageFifoAttr.b.FIFO_SIZE = entryCount;
//     rTaa.alertMessageFifoAttr.b.INT_THRESHOLD = IntEntryThr;

//     return cEcNoError;
// }

//-----------------------------------------------------------------------------
/**
    @brief Initialize Taa Alert Message Fifo queue for fast communication counter, include Set the base address and
    entry count of Alert Fifo Queue and whether need to enable or disable the TAA queue pointer post feature.
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue), the queue base address
                                        is shared for 8 R8 cores.
    @param[in]  entryCount              Queue entry count
    @param[in]  ptrPostEn               pointer posting enable/disable
    @param[in]  IntEntryThr             entry threshold for interrupt if interrupt is enabled

    @return     TAA error code          cEcNoError: No Error
                                        cEcInvalidParameter: pQueueManager == NULL or qSize == 0
                                        cEcNotAligned: queue size not aligned with entry size, or real queue buffer not 8B aligned
**/
//-----------------------------------------------------------------------------
// Error_t HalTaa_InitFastCommCounterAlertFifoQueue(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, bool ptrPostEn, uint32_t IntEntryThr)
// {
//     uint64_t queueBaseAddr;
//     uint64_t queueBaseAxiAddr;
//     if (pQueueManager == NULL || entryCount == 0)
//     {
//         return cEcInvalidParameter;
//     }

//     if (!TEST_ALIGNED((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t), 8))
//     {
//         return cEcNotAligned;
//     }

//     rTaa.fcAlertMessageFifoHeadPointerFcAlertFifoHeadPtr = rTaa.fcAlertMessageFifoTailPointerFcAlertFifoTailPtr;
//     if (ptrPostEn)
//     {
//         rTaa.fcAlertMessageFifoAttr.b.DIS_PTR_POST_ALERT_FIFO = 0;
//         pQueueManager->cq.ptrPost1.wrPtr = rTaa.fcAlertMessageFifoTailPointerFcAlertFifoTailPtr;
//         pQueueManager->cq.ptrPost1.rdPtr = rTaa.fcAlertMessageFifoHeadPointerFcAlertFifoHeadPtr;
//     }
//     else
//     {
//         rTaa.fcAlertMessageFifoAttr.b.DIS_PTR_POST_ALERT_FIFO = 1;
//         pQueueManager->cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)&rTaa.fcAlertMessageFifoTailPointerFcAlertFifoTailPtr;
//     }

//     pQueueManager->cq.enPtrPost = ptrPostEn? 1 : 0;
//     pQueueManager->cq.queueSize = entryCount;
//     pQueueManager->cq.sig = HAL_QUEUE_SIG;
//     pQueueManager->cq.fwRdPtr = rTaa.fcAlertMessageFifoHeadPointerFcAlertFifoHeadPtr;
//     pQueueManager->cq.hwRdPtr = rTaa.fcAlertMessageFifoHeadPointerFcAlertFifoHeadPtr;
//     pQueueManager->cq.pHwRdPtr = (volatile uint32_t*)&rTaa.fcAlertMessageFifoHeadPointerFcAlertFifoHeadPtr;

//     queueBaseAddr = (uint64_t)pQueueManager + sizeof(HalFwQueueMgr_t) - 8;
//     queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);
//     rTaa.fcAlertMessageFifoBaseAddressLowFcAlertFifoAddrLow = LOW32(queueBaseAxiAddr);
//     rTaa.fcAlertMessageFifoBaseAddressHighFcAlertFifoAddrHigh = HIGH32(queueBaseAxiAddr);
//     rTaa.fcAlertMessageFifoAttr.b.FIFO_SIZE = entryCount;
//     rTaa.fcAlertMessageFifoAttr.b.INT_THRESHOLD = IntEntryThr;

//     return cEcNoError;
// }

//-----------------------------------------------------------------------------
/**
    @brief Initialize Taa fast communication counter submission queue, include Set the base address and entry count
    of fast communication counter Queue and whether need to enable or disable the TAA queue pointer post feature. FW
    need to prepare the communication counter entry through the TaaCounterDesc_t, and then send the counter to the TAA
    through the queue.

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Queue entry count
    @param[in]  ptrPostEn               pointer posting enable/disable

    @return     TAA error code          cEcNoError: No Error
                                        cEcInvalidParameter: pQueueManager == NULL
                                        cEcNotAligned: real queue buffer not 8B aligned
**/
//-----------------------------------------------------------------------------
Error_t HalTaa_InitFastCommCounterSq(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, bool ptrPostEn)
{
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    if (pQueueManager == NULL || entryCount == 0)
    {
        return cEcInvalidParameter;
    }

    if (!TEST_ALIGNED((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t), 8))
    {
        return cEcNotAligned;
    }

    rTaa.counterUpdateSubmissionQueueTailPointer.b.CNT_SQ_TAIL_PTR = rTaa.counterUpdateSubmissionQueueHeadPointer.b.CNT_SQ_HEAD_PTR;
    if (ptrPostEn)
    {
        // Enable pointer posting
        rTaa.counterUpdateQueueAttr.b.CNT_DIS_PTR_POST_SQ_CQ = 0;
        pQueueManager->sq.ptrPost1.wrPtr = rTaa.counterUpdateSubmissionQueueTailPointer.b.CNT_SQ_TAIL_PTR;
        pQueueManager->sq.ptrPost1.rdPtr = rTaa.counterUpdateSubmissionQueueHeadPointer.b.CNT_SQ_HEAD_PTR;
    }
    else
    {
        pQueueManager->sq.noPtrPost.pHwRdPtr = (volatile uint32_t*)&rTaa.counterUpdateSubmissionQueueHeadPointer;
        // Disable pointer posting
        rTaa.counterUpdateQueueAttr.b.CNT_DIS_PTR_POST_SQ_CQ = 0;
    }

    pQueueManager->sq.enPtrPost = ptrPostEn? 1 : 0;
    pQueueManager->sq.queueSize = entryCount;
    pQueueManager->sq.sig = HAL_QUEUE_SIG;
    pQueueManager->sq.fwWrPtr = rTaa.counterUpdateSubmissionQueueTailPointer.b.CNT_SQ_TAIL_PTR;
    pQueueManager->sq.hwWrPtr = rTaa.counterUpdateSubmissionQueueTailPointer.b.CNT_SQ_TAIL_PTR;
    pQueueManager->sq.pHwWrPtr = (volatile uint32_t*)&rTaa.counterUpdateSubmissionQueueTailPointer;

    queueBaseAddr = (uint64_t)pQueueManager + sizeof(HalFwQueueMgr_t) - 8;
    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);
    rTaa.counterUpdateSubmissionQueueBaseAddressLowCntSqAddrLow = LOW32(queueBaseAxiAddr);
    rTaa.counterUpdateSubmissionQueueBaseAddressHighCntSqAddrHigh = HIGH32(queueBaseAxiAddr);
    rTaa.counterUpdateQueueAttr.b.CNT_SQ_SIZE = entryCount;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Initialize Taa fast communication counter completion queue, include Set the base address and entry count of
    fast communication counter completion queue and whether need to enable or disable the TAA queue pointer post feature.
    When FW decides to enable the SKIP_CQ in the communication counter SQ entry, the fast communication counter completion
    queue can be ignored. The TAA send the communication counter message to the Alert message fifo, FW can receive the message
    from the Alert Message Fifo.

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Queue entry count
    @param[in]  ptrPostEn               pointer posting enable/disable

    @return     TAA error code          cEcNoError: No Error
                                        cEcInvalidParameter: pQueueManager == NULL or qSize == 0
                                        cEcNotAligned: queue size not aligned with entry size, or real queue buffer not 8B aligned
**/
//-----------------------------------------------------------------------------
Error_t HalTaa_InitFastCommCounterCq(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, bool ptrPostEn)
{
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    if (pQueueManager == NULL || entryCount == 0)
    {
        return cEcInvalidParameter;
    }

    if (!TEST_ALIGNED((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t), 8))
    {
        return cEcNotAligned;
    }
    rTaa.counterUpdateCompletionQueueHeadPointer.b.CNT_CQ_HEAD_PTR = rTaa.counterUpdateCompletionQueueTailPointer.b.CNT_CQ_TAIL_PTR;
    if (ptrPostEn)
    {
        // Enable pointer posting
        rTaa.counterUpdateQueueAttr.b.CNT_DIS_PTR_POST_SQ_CQ = 0;
        pQueueManager->cq.ptrPost1.wrPtr = rTaa.counterUpdateCompletionQueueTailPointer.b.CNT_CQ_TAIL_PTR;
        pQueueManager->cq.ptrPost1.rdPtr = rTaa.counterUpdateCompletionQueueHeadPointer.b.CNT_CQ_HEAD_PTR;
    }
    else
    {
        pQueueManager->cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)&rTaa.counterUpdateCompletionQueueTailPointer;
        // Disable pointer posting
        rTaa.counterUpdateQueueAttr.b.CNT_DIS_PTR_POST_SQ_CQ = 1;
    }

    pQueueManager->cq.enPtrPost = ptrPostEn? 1 : 0;
    pQueueManager->cq.queueSize = entryCount;
    pQueueManager->cq.sig = HAL_QUEUE_SIG;
    pQueueManager->cq.fwRdPtr = rTaa.counterUpdateCompletionQueueHeadPointer.b.CNT_CQ_HEAD_PTR;
    pQueueManager->cq.hwRdPtr = rTaa.counterUpdateCompletionQueueHeadPointer.b.CNT_CQ_HEAD_PTR;
    pQueueManager->cq.pHwRdPtr = (volatile uint32_t*)&rTaa.counterUpdateCompletionQueueHeadPointer;

    queueBaseAddr = (uint64_t)pQueueManager + sizeof(HalFwQueueMgr_t) - 8;
    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);
    rTaa.counterUpdateCompletionQueueBaseAddressLowCntCqAddrLow = LOW32(queueBaseAxiAddr);
    rTaa.counterUpdateCompletionQueueBaseAddressHighCntCqAddrHigh = HIGH32(queueBaseAxiAddr);
    rTaa.counterUpdateQueueAttr.b.CNT_CQ_SIZE = entryCount;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Initilize Taa Treatment Counter, include set counter address and count number, and set a programmable timer
    tick event of triggering the counter update. The alert fifo (not fast alert) is used for treatment counter
    Note: the setting of treatment counter is shared for all the R8 cores

    @param[in]  counterAddress      treatment counter start address
    @param[in]  numberOfCounter     the number of treatment counters
    @param[in]  tickEn              tick enable/disable
    @param[in]  tickLv              initial tick low value [31:0]
    @param[in]  tickHv              initial tick high value [63:32]

    @return     TAA error code      cEcNoError: No error
                                    cEcNotAligned: counterAddress not 8B alignment
**/
//-----------------------------------------------------------------------------
// Error_t HalTaa_InitTreatmentCounter(uint64_t counterAddress, uint32_t numberOfCounter, bool tickEn, uint32_t tickLv, uint32_t tickHv)
// {
//     if (!TEST_ALIGNED(counterAddress, 8))
//     {
//         return cEcNotAligned;
//     }

//     rTaa.trtmntCounterBaseAddressLowTrCounterAddrLow = (uint32_t)counterAddress;
//     rTaa.trtmntCounterBaseAddressHighTrCounterAddrHigh = (uint32_t)(counterAddress>>32);
//     rTaa.trtmntCounterAttr.b.TREATMENT_CNTER_NUM = numberOfCounter;
//     rTaa.trtmntCounterAttr.b.TICK_ENABLE = (tickEn == true) ? 1 : 0;
//     rTaa.tickValueLow = tickLv;
//     rTaa.tickValueHigh = tickHv;

//     return cEcNoError;
// }

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief request an Available Random and List-based access and communication counter submission queue entry
    Note:the communication counter address field of queue entry must 4-byte or 8-byte alignment

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)

    @return     TaaSqEntry_t*           pointer point to the queue entry
**/
//-----------------------------------------------------------------------------
TaaSqEntry_t* HalTaa_RequestSqEntry(HalFwQueueMgr_t* pQueueManager)
{
    return (TaaSqEntry_t*)GetSqEntry(pQueueManager);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief request an Available fast communication counter submission queue entry
    Note: the address field of queue entry must 8-byte alignment

    @param[in]  pQueueManager            The pointer point to the memory(queue information memory + HW queue)

    @return     TaaCommCounterSqEntry_t* pointer point to the queue entry
**/
//-----------------------------------------------------------------------------
TaaCommCounterSqEntry_t* HalTaa_RequestFastCommCounterSqEntry(HalFwQueueMgr_t* pQueueManager)
{
    TAA_POINTER_CHECK_RET_NULL(pQueueManager);
    uint32_t rdPtr = pQueueManager->sq.enPtrPost == 1? pQueueManager->sq.ptrPost1.rdPtr : *(pQueueManager->sq.noPtrPost.pHwRdPtr);
    uint32_t targetPtr = (pQueueManager->sq.fwWrPtr + 1) % pQueueManager->sq.queueSize;
    uint32_t* pEntry = NULL;

    if (targetPtr == rdPtr)
    {
        return NULL;
    }

    pEntry = (uint32_t*)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t) + pQueueManager->sq.fwWrPtr * TAA_FAST_COUNTER_SQ_ENTRY_LEN);
    pQueueManager->sq.fwWrPtr = targetPtr;
    return (TaaCommCounterSqEntry_t*)pEntry;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief request multiple available Random and List-based access and communication counter submission queue entries
    Note: the communication counter address field of queue entry must 4-byte or 8-byte alignment

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              requested entry count
    @param[out] pAvailInfo              output informations: buffer address and length(entry count)

    @return     total available entry count
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_RequestSqEntries(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, HalFwAvailBufAddr_t* pAvailInfo)
{
    return GetSqEntries(pQueueManager, entryCount, pAvailInfo);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief request multiple available fast communication counter submission queue entries
    Note: the address field of queue entry must 8-byte alignment

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              requested entry count
    @param[out] pAvailInfo              output informations: buffer address and length(entry count)

    @return     total available entry count
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_RequestFastCommCounterSqEntries(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, HalFwAvailBufAddr_t* pAvailInfo)
{
    CHECK_PTR_RET_VAL(pQueueManager, INVAILD_TAA_PARAM);
    CHECK_PTR_RET_VAL(pAvailInfo, INVAILD_TAA_PARAM);
    uint32_t rdPtr = pQueueManager->sq.enPtrPost == 1? pQueueManager->sq.ptrPost1.rdPtr : *(pQueueManager->sq.noPtrPost.pHwRdPtr);

    if (pQueueManager->sq.fwWrPtr >= rdPtr)
    {
        pAvailInfo->pBufAddr0 = (uint32_t*)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t) + pQueueManager->sq.fwWrPtr * TAA_FAST_COUNTER_SQ_ENTRY_LEN);

        if (entryCount < (pQueueManager->sq.queueSize - pQueueManager->sq.fwWrPtr))
        {
            pAvailInfo->bufLen0 = entryCount;
            pQueueManager->sq.fwWrPtr += entryCount;
            return entryCount;
        }
        else
        {
            pAvailInfo->bufLen0 = pQueueManager->sq.queueSize - pQueueManager->sq.fwWrPtr;
            pAvailInfo->pBufAddr1 = (uint32_t*)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t));
            if ((entryCount - pAvailInfo->bufLen0) < rdPtr)
            {
                pQueueManager->sq.fwWrPtr = entryCount - pAvailInfo->bufLen0;
                return entryCount;
            }
            else
            {
                return 0;
            }
        }
    }
    else
    {
        pAvailInfo->pBufAddr0 = (uint32_t*)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t) + pQueueManager->sq.fwWrPtr * TAA_FAST_COUNTER_SQ_ENTRY_LEN);
        if (entryCount < rdPtr - pQueueManager->sq.fwWrPtr)
        {
            pAvailInfo->bufLen0 = entryCount;
            pQueueManager->sq.fwWrPtr += entryCount;
        }
        else
        {
            return 0;
        }
        return pAvailInfo->bufLen0;
    }
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Update Random and List-based access and communication counter Submission queue tail pointer to initiates the operation.

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Submission queue entry count

    @return     current tail pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_UpdateSqTailPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount)
{
    return UpdateSqTailPointer(pQueueManager, entryCount);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Update Fast Communication Counter Submission Queue tail pointer to initiates the operation

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Submission queue entry count

    @return     current tail pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_UpdateFastCommCounterSqTailPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount)
{
    return UpdateSqTailPointer(pQueueManager, entryCount);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Pop an Available Random and List-based access and Communication counter completion queue entry

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entrySize               sizeof(TaaCqEntry_t) for Random and List-based access CQ

    @return     TaaCqEntry_t*           pointer point to the queue entry
**/
//-----------------------------------------------------------------------------
TaaCqEntry_t* HalTaa_PopCqEntry(HalFwQueueMgr_t* pQueueManager, uint32_t entrySize)
{
    return (TaaCqEntry_t*)PopCqEntry(pQueueManager, entrySize);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief pop an Available Alert Message Fifo Queue entry for treatment counter and communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entrySize               sizeof(TaaAlertMsgFifo_t) for Alert Queue

    @return     TaaAlertMsgFifo_t*      pointer point to the queue entry
**/
//-----------------------------------------------------------------------------
TaaAlertMsgFifo_t* HalTaa_PopAlertFifoCqEntry(HalFwQueueMgr_t* pQueueManager, uint32_t entrySize)
{
    return (TaaAlertMsgFifo_t*)PopCqEntry(pQueueManager, entrySize);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief pop an Available Fast counter Alert Message Fifo Queue entry for fast communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entrySize               sizeof(TaaAlertMsgFifo_t) for Alert Queue

    @return     TaaAlertMsgFifo_t*      pointer point to the queue entry
**/
//-----------------------------------------------------------------------------
TaaAlertMsgFifo_t* HalTaa_PopFastCommCounterAlertFifoCqEntry(HalFwQueueMgr_t* pQueueManager, uint32_t entrySize)
{
    return (TaaAlertMsgFifo_t*)PopCqEntry(pQueueManager, entrySize);
}

//-----------------------------------------------------------------------------
/**
    @brief Pop an Available Fast Communication counter completion queue entry. Note: When FW enables the SKIP_CQ in the SQ
    entry,the fast communication counter completion queue can be ignored. The TAA send the fast communication counter message
    to the fast counter alert message Fifo,FW can receive the message from the Alert Message Fifo.

    @param[in]  pQueueManager            The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entrySize                sizeof(TaaCommCounterCqEntry_t) for Communication counter CQ

    @return     TaaCommCounterCqEntry_t* pointer point to the queue entry
**/
//-----------------------------------------------------------------------------
TaaCommCounterCqEntry_t* HalTaa_PopFastCommCounterCqEntry(HalFwQueueMgr_t* pQueueManager, uint32_t entrySize)
{
    return (TaaCommCounterCqEntry_t*)PopCqEntry(pQueueManager, entrySize);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Pop multiple available Random and List-based access and Communication counter completion queue entries

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[out] pAvailInfo              output informations: buffer address and length(entry count)
    @param[in]  entrySize               sizeof(TaaCqEntry_t) for Random and List-based access CQ

    @return     uint32_t                total available entry count
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_PopCqEntries(HalFwQueueMgr_t* pQueueManager, HalFwAvailBufAddr_t* pAvailInfo, uint32_t entrySize)
{
    return PopCqEntries(pQueueManager, pAvailInfo, entrySize);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Pop multiple available Alert Message Fifo Queue entries for treatment counter and communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[out] pAvailInfo              output informations: buffer address and length(entry count)
    @param[in]  entrySize               sizeof(TaaAlertMsgFifo_t) for Alert Queue

    @return     uint32_t                total available entry count
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_PopAlertFifoCqEntries(HalFwQueueMgr_t* pQueueManager, HalFwAvailBufAddr_t* pAvailInfo, uint32_t entrySize)
{
    return PopCqEntries(pQueueManager, pAvailInfo, entrySize);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Pop multiple available Fast counter Alert Message Fifo Queue entries for fast communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[out] pAvailInfo              output informations: buffer address and length(entry count)
    @param[in]  entrySize               sizeof(TaaAlertMsgFifo_t) for Alert Queue

    @return     uint32_t                total available entry count
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_PopFastCommCounterAlertFifoCqEntries(HalFwQueueMgr_t* pQueueManager, HalFwAvailBufAddr_t* pAvailInfo, uint32_t entrySize)
{
    return PopCqEntries(pQueueManager, pAvailInfo, entrySize);
}

//-----------------------------------------------------------------------------
/**
    @brief Pop multiple available fast communication counter completion queue entries. Note: When FW enables the SKIP_CQ
    in the SQ entry the fast communication counter completion queue can be ignored. The TAA send the fast communication
    counter message to the fast counter alert message fifo,FW can recive the message from the fast counter Alert Message
    Fifo.

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[out] pAvailInfo              output informations: buffer address and length(entry count)
    @param[in]  entrySize               sizeof(TaaCommCounterCqEntry_t) for Communication counter CQ

    @return     uint32_t                total available entry count
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_PopFastCommCounterCqEntries(HalFwQueueMgr_t* pQueueManager, HalFwAvailBufAddr_t* pAvailInfo, uint32_t entrySize)
{
    return PopCqEntries(pQueueManager, pAvailInfo, entrySize);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Update Random and List-based access and Communication counter Completion queue head pointer

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Completion queue entry count

    @return     uint32_t                current head pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_UpdateCqHeadPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount)
{
    return UpdateCqHeadPointer(pQueueManager, entryCount);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Update Alert Message Fifo Queue head pointer for treatment counter and communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Alert Message Fifo queue entry count

    @return     uint32_t                current head pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_UpdateAlertFifoCqHeadPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount)
{
    return UpdateCqHeadPointer(pQueueManager, entryCount);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Update Fast counter Alert Message Fifo Queue head pointer for fast communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Alert Message Fifo queue entry count

    @return     uint32_t                current head pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_UpdateFastCommCounterAlertFifoCqHeadPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount)
{
    return UpdateCqHeadPointer(pQueueManager, entryCount);
}

//-----------------------------------------------------------------------------
/**
    @brief Update fast communication counter completion queue head pointer.
    Note: When FW enables the SKIP_CQ in the Counter Update Descriptor, the fast communication counter completion queue
    can be ignored. The TAA send the fast communication counter message to the fast counter alert message fifo, FW can
    receive the message from the fast counter alert Message Fifo.

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Completion queue entry count

    @return     uint32_t                current head pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_UpdateFastCommCounterCqHeadPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount)
{
    return UpdateCqHeadPointer(pQueueManager, entryCount);
}

//-----------------------------------------------------------------------------
/**
    @brief Set Queue Manager Interrupt Status Mask

    @param[in]  intrMsk                Interrupt Status Mask.
                                       BIT[0] SQ_HEAD_UPDATE_MSK
                                       BIT[1] CQ_TAIL_UPDATE_MSK
                                       BIT[2] CQ_FULL_MSK
                                       BIT[3] CQ_EMPTY_MSK
                                       BIT[4] ALERT_FIFO_FULL_MSK
                                       BIT[5] ALERT_FIFO_EMPTY_MSK
                                       BIT[6] ALERT_FIFO_UPDATE_MSK
                                       BIT[7] ALERT_FIFO_UPDATE_THRESHOLD_MSK
                                       BIT[8] CNT_SQ_HEAD_UPDATE_MSK
                                       BIT[9] CNT_CQ_TAIL_UPDATE_MSK
                                       BIT[10] CNT_CQ_FULL_MSK
                                       BIT[11] CNT_Q_EMPTY_MSK
                                       BIT[12] ALERT_FIFO_FULL_FC_MSK
                                       BIT[13] ALERT_FIFO_EMPTY_FC_MSK
                                       BIT[14] ALERT_FIFO_UPDATE_FC_MSK
                                       BIT[15] ALERT_FIFO_UPDATE_THRESHOLD_FC_MSK
                                       BIT[16] TAA_AXI_ERROR_MSK
                                       BIT[17] L2P_AXI_ERROR_MSK
                                       BIT[18] FC_AXI_ERROR_MSK
                                       BIT[31:19] Reserve

    @return     none
**/
//-----------------------------------------------------------------------------
void HalTaa_SetIntrMask(uint32_t intrMsk)
{
    rTaa.queueManagerIntrStatusMask.all = intrMsk;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Queue Manager Interrupt Status

    @param[in]  none

    @return     Interrupt Status,
                BIT[0] SQ_HEAD_UPDATE
                BIT[1] CQ_TAIL_UPDATE
                BIT[2] CQ_FULL
                BIT[3] CQ_EMPTY
                BIT[4] ALERT_FIFO_FULL
                BIT[5] ALERT_FIFO_EMPTY
                BIT[6] ALERT_FIFO_UPDATE
                BIT[7] ALERT_FIFO_UPDATE_THRESHOLD
                BIT[8] CNT_SQ_HEAD_UPDATE
                BIT[9] CNT_CQ_TAIL_UPDATE
                BIT[10] CNT_CQ_FULL
                BIT[11] CNT_Q_EMPTY
                BIT[12] ALERT_FIFO_FULL_FC
                BIT[13] ALERT_FIFO_EMPTY_FC
                BIT[14] ALERT_FIFO_UPDATE_FC
                BIT[15] ALERT_FIFO_UPDATE_THRESHOLD_FC
                BIT[16] TAA_AXI_ERROR
                BIT[17] L2P_AXI_ERROR
                BIT[18] FC_AXI_ERROR
                BIT[31:19] Reserve
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_GetQmIntrStatus(void)
{
    return rTaa.queueManagerIntrStatus.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Checks whether the Random and List-based access and communication counter completion queue is empty.

    @param[in]  none

    @return     bool                    TRUE: The completion queue is empty.
                                        FALSE: The completion queue is not empty.
**/
//-----------------------------------------------------------------------------
bool HalTaa_isCqEmpty(void)
{
    return (rTaa.queueManagerIntrStatus.b.CQ_EMPTY == 1) ? TRUE : FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Checks whether the Random and List-based access and communication counter submission queue head pointer
    has been updated.

    @param[in]  none

    @return     bool                     TRUE: indicates TAA just updated the pointer.
                                         FALSE: indicates TAA has not updated the pointer.
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsSqHeadPtrUpdated(void)
{
    return (rTaa.queueManagerIntrStatus.b.SQ_HEAD_UPDATE == 1) ? TRUE : FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Checks whether the Random and List-based access and communication counter completion queue tail pointer
    has been updated.

    @param[in]  none

    @return     bool                     TRUE: indicates TAA just updated the pointer.
                                         FALSE: indicates TAA has not updated the pointer.
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsCqTailPtrUpdated(void)
{
    return (rTaa.queueManagerIntrStatus.b.CQ_TAIL_UPDATE == 1) ? TRUE : FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Checks whether the fast communication counter submission queue head pointer has been updated.

    @param[in]  none

    @return     bool                     TRUE: indicates TAA just updated the pointer.
                                         FALSE: indicates TAA has not updated the pointer.
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsFastCommCounterSqHeadPtrUpdated(void)
{
    return (rTaa.queueManagerIntrStatus.b.CNT_SQ_HEAD_UPDATE == 1) ? TRUE : FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Checks whether the fast communication counter completion queue is empty.

    @param[in]  none

    @return     bool                    TRUE: The completion queue is empty.
                                        FALSE: The completion queue is not empty.
**/
//-----------------------------------------------------------------------------
bool HalTaa_isFastCommCounterCqEmpty(void)
{
    return (rTaa.queueManagerIntrStatus.b.CNT_CQ_EMPTY == 1) ? TRUE : FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether fast communication counter completion queue is updated

    @param[in]  none

    @return     bool                     TRUE: indicates TAA just updated the pointer.
                                         FALSE: indicates TAA has not updated the pointer.
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsFastCommCounterCqTailPtrUpdated(void)
{
    return (rTaa.queueManagerIntrStatus.b.CNT_CQ_TAIL_UPDATE == 1) ? TRUE : FALSE;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Checks whether the alert fifo is empty for communication counter and treatment counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  none

    @return     bool                    TRUE: The Alert message fifo queue is empty.
                                        FALSE: The Alert message fifo queue is not empty.
**/
//-----------------------------------------------------------------------------
bool HalTaa_isAlertFifoEmpty(void)
{
    return (rTaa.alertFifoStatus.b.ALERT_FIFO_EMPTY == 1) ? TRUE : FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether alert message fifo is updated for communication counter and treatment counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  none

    @return     bool                     TRUE: indicates TAA just updated the pointer.
                                         FALSE: indicates TAA has not updated the pointer.
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsAlertFifoUpdated(void)
{
    return (rTaa.queueManagerIntrStatus.b.ALERT_FIFO_UPDATE == 1) ? TRUE : FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether alert message fifo reaches threshold for communication counter and treatment counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  none

    @return     bool                    TRUE: indicates TAA just reach threshold
                                        FALSE: indicates TAA has not reach threshold
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsAlertFifoReachThr(void)
{
    return (rTaa.queueManagerIntrStatus.b.ALERT_FIFO_UPDATE_THRESHOLD == 1) ? TRUE : FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Checks whether the fast counter alert fifo is empty for fast communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  none

    @return     bool                    TRUE: The Alert message fifo queue is empty.
                                        FALSE: The Alert message fifo queue is not empty.
**/
//-----------------------------------------------------------------------------
bool HalTaa_isFastCommCounterAlertFifoEmpty(void)
{
    return (rTaa.fcAlertFifoStatus.b.FC_ALERT_FIFO_EMPTY == 1) ? TRUE : FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether fast counter alert message fifo is updated for fast communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  none

    @return     bool                     TRUE: indicates TAA just updated the pointer.
                                         FALSE: indicates TAA has not updated the pointer.
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsFastCommCounterAlertFifoUpdated(void)
{
    return (rTaa.queueManagerIntrStatus.b.ALERT_FIFO_UPDATE_FC == 1) ? TRUE : FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether fast counter alert message fifo reaches threshold for fast communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  none

    @return     bool                    TRUE: indicates TAA just reach threshold
                                        FALSE: indicates TAA has not reach threshold
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsFastCommCounterAlertFifoReachThr(void)
{
    return (rTaa.queueManagerIntrStatus.b.ALERT_FIFO_UPDATE_THRESHOLD_FC == 1) ? TRUE : FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Queue Manager Set Miscellaneous Control, include TAA rest etc.

    @param[in]  misCtr                   Miscellaneous Control
                                         BIT[0]:TREATMENT_CNTER_RESET
                                         BIT[1]:TREATMENT_CNTER_PAUSE
                                         BIT[2]:ALERT_FIFO_RESET
                                         BIT[3]:ALERT_FIFO_PAUSE
                                         BIT[4]:COM_COUNT_RESET
                                         BIT[5]:COM_COUNT_PAUSE
                                         BIT[6]:TAA_RESET
                                         BIT[7]:TAA_PAUSE
                                         BIT[8]:TAA_AXI_RESET
                                         BIT[9]:TAA_ARB_RESET
                                         BIT[10]:ADDRESS_LOAD
                                         BIT[31:11]:RESERVED

    @return     none
**/
//-----------------------------------------------------------------------------
void HalTaa_MiscellaneousControl(uint32_t misCtr)
{
    rTaa.miscellaneousControl.all = misCtr;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the TAA SQ current availiable entry count.

    @param[in]  pQueueManager          The pointer point to the memory(queue information memory + HW queue)

    @return                            0xFFFFFFFF:input pointer is null
                                       others:The available entry count.
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_GetSqAvailableSize(HalFwQueueMgr_t const* pQueueManager)
{
    CHECK_PTR_RET_VAL(pQueueManager, INVAILD_TAA_PARAM);
    uint32_t rdPtr = pQueueManager->sq.enPtrPost == 1? pQueueManager->sq.ptrPost1.rdPtr : *(pQueueManager->sq.noPtrPost.pHwRdPtr);
    uint32_t availableEntryCount = 0;

    if (pQueueManager->sq.fwWrPtr >= rdPtr)
    {
        availableEntryCount = (pQueueManager->sq.queueSize - pQueueManager->sq.fwWrPtr) + rdPtr;
    }
    else
    {
        availableEntryCount = rdPtr - pQueueManager->sq.fwWrPtr;
    }

    return availableEntryCount - 1;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the TAA CQ current availiable entry count.

    @param[in]  pQueueManager          The pointer point to the memory(queue information memory + HW queue)

    @return                            0xFFFFFFFF:input pointer is null
                                       others:The available entry count.
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_GetCqAvailableSize(HalFwQueueMgr_t const* pQueueManager)
{
    CHECK_PTR_RET_VAL(pQueueManager, INVAILD_TAA_PARAM);
    uint32_t wrPtr = pQueueManager->cq.enPtrPost == 1? pQueueManager->cq.ptrPost1.wrPtr : *(pQueueManager->cq.noPtrPost.pHwWrPtr);
    uint32_t availableEntryCount = 0;

    if (pQueueManager->cq.fwRdPtr > wrPtr)
    {
        availableEntryCount = pQueueManager->cq.queueSize - pQueueManager->cq.fwRdPtr + wrPtr;
    }
    else
    {
        availableEntryCount = wrPtr - pQueueManager->cq.fwRdPtr;
    }

    return availableEntryCount;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the base address of Alert Fifo.

    @param[in]                         void

    @return                            the base address of Alert Fifo.
**/
//-----------------------------------------------------------------------------
uint64_t HalTaa_GetTreatmentCounterAlertFifoBaseAddress()
{
    uint64_t baseAddress = rTaa.alertMessageFifoBaseAddressHighAlertFifoAddrHigh;
    baseAddress <<= 32;
    baseAddress |= rTaa.alertMessageFifoBaseAddressLowAlertFifoAddrLow;
    return baseAddress;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the base address of fast communication counter Alert Fifo.

    @param[in]                         void

    @return                            the base address of fast communication counter Alert Fifo.
**/
//-----------------------------------------------------------------------------
uint64_t HalTaa_GetFastCommCounterAlertFifoBaseAddress()
{
    uint64_t baseAddress = rTaa.fcAlertMessageFifoBaseAddressHighFcAlertFifoAddrHigh;
    baseAddress <<= 32;
    baseAddress |= rTaa.fcAlertMessageFifoBaseAddressLowFcAlertFifoAddrLow;
    return baseAddress;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Get an Available submission queue entry

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)

    @return     void*                   pointer point to the queue entry
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
ATTR_ALWAYS_INLINE static uint32_t* GetSqEntry(HalFwQueueMgr_t* pQueueManager)
{
    TAA_POINTER_CHECK_RET_NULL(pQueueManager);
    uint32_t rdPtr = pQueueManager->sq.enPtrPost == 1? pQueueManager->sq.ptrPost1.rdPtr : *(pQueueManager->sq.noPtrPost.pHwRdPtr);
    uint32_t targetPtr;
    uint32_t* pEntry = NULL;

    if (((pQueueManager->sq.fwWrPtr < rdPtr) && ((pQueueManager->sq.fwWrPtr + 1) >= rdPtr)) || ((rdPtr == 0) && ((pQueueManager->sq.fwWrPtr + 1) >= pQueueManager->sq.queueSize)))
    {
        return NULL;
    }

    pEntry = (uint32_t*)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t) + pQueueManager->sq.fwWrPtr * TAA_SQ_ENTRY_LEN);
    targetPtr = pQueueManager->sq.fwWrPtr + 1;
    if (targetPtr >= pQueueManager->sq.queueSize)
    {
        targetPtr -= pQueueManager->sq.queueSize;
    }

    pQueueManager->sq.fwWrPtr = targetPtr;

    return pEntry;
}

MODULE_SECTION_ITCM
uint32_t HalTaa_GetSqEntries(HalFwQueueMgr_t *pQueueManager, uint32_t entryCount, HalFwAvailBufAddr_t *pAvailInfo)
{
    CHECK_PTR_RET_VAL(pQueueManager, INVAILD_TAA_PARAM);
    CHECK_PTR_RET_VAL(pAvailInfo, INVAILD_TAA_PARAM);
    uint32_t rdPtr = pQueueManager->sq.enPtrPost == 1 ? pQueueManager->sq.ptrPost1.rdPtr : *(pQueueManager->sq.noPtrPost.pHwRdPtr);

    uint32_t targetWrPtr = pQueueManager->sq.fwWrPtr;
    uint32_t ret = 0;
    if (targetWrPtr >= rdPtr)
    {
        pAvailInfo->pBufAddr0 = (uint32_t *)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t) + targetWrPtr * TAA_SQ_ENTRY_LEN);

        if (entryCount < (pQueueManager->sq.queueSize - targetWrPtr))
        {
            ret = pAvailInfo->bufLen0 = entryCount;
        }
        else
        {
            pAvailInfo->bufLen0 = pQueueManager->sq.queueSize - targetWrPtr;
            pAvailInfo->pBufAddr1 = (uint32_t *)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t));
            if ((entryCount - pAvailInfo->bufLen0) < rdPtr)
            {
                ret = entryCount;
            }
            else
            {
                if (rdPtr == 0)
                {
                    pAvailInfo->bufLen0--;
                    ret = pAvailInfo->bufLen0;
                }
                else
                {
                    ret = pAvailInfo->bufLen0 + rdPtr - 1;
                }
            }
        }
    }
    else
    {
        pAvailInfo->pBufAddr0 = (uint32_t *)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t) + targetWrPtr * TAA_SQ_ENTRY_LEN);
        if (entryCount < rdPtr - targetWrPtr)
        {
            pAvailInfo->bufLen0 = entryCount;
        }
        else
        {
            pAvailInfo->bufLen0 = rdPtr - targetWrPtr - 1;
        }
        ret = pAvailInfo->bufLen0;
    }
    targetWrPtr = pQueueManager->sq.fwWrPtr + ret;
    if (targetWrPtr >= pQueueManager->sq.queueSize)
    {
        targetWrPtr -= pQueueManager->sq.queueSize;
    }
    pQueueManager->sq.fwWrPtr = targetWrPtr;
    return ret;
}

uint32_t HalTaa_RecallSqFwPtr(HalFwQueueMgr_t *pQueueManager, uint32_t decrement)
{
    if (pQueueManager->sq.fwWrPtr < decrement)
    {
        pQueueManager->sq.fwWrPtr = (pQueueManager->sq.queueSize - (decrement - pQueueManager->sq.fwWrPtr));
    }
    else
    {
        pQueueManager->sq.fwWrPtr -= decrement;
    }
    return pQueueManager->sq.fwWrPtr;
}

//-----------------------------------------------------------------------------
/**
    @brief Get multiple available submission queue

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              requested entry count
    @param[out] pAvailInfo              output informations: buffer address and length(entry count)

    @return     total available entry count
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
ATTR_ALWAYS_INLINE static uint32_t GetSqEntries(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, HalFwAvailBufAddr_t* pAvailInfo)
{
    CHECK_PTR_RET_VAL(pQueueManager, INVAILD_TAA_PARAM);
    CHECK_PTR_RET_VAL(pAvailInfo, INVAILD_TAA_PARAM);
    uint32_t rdPtr = pQueueManager->sq.enPtrPost == 1? pQueueManager->sq.ptrPost1.rdPtr : *(pQueueManager->sq.noPtrPost.pHwRdPtr);

    if (pQueueManager->sq.fwWrPtr >= rdPtr)
    {
        pAvailInfo->pBufAddr0 = (uint32_t*)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t) + pQueueManager->sq.fwWrPtr * TAA_SQ_ENTRY_LEN);

        if (entryCount < (pQueueManager->sq.queueSize - pQueueManager->sq.fwWrPtr))
        {
            pAvailInfo->bufLen0 = entryCount;
            pQueueManager->sq.fwWrPtr += entryCount;
            return entryCount;
        }
        else
        {
            pAvailInfo->bufLen0 = pQueueManager->sq.queueSize - pQueueManager->sq.fwWrPtr;
            pAvailInfo->pBufAddr1 = (uint32_t*)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t));
            if ((entryCount - pAvailInfo->bufLen0) < rdPtr)
            {
                pQueueManager->sq.fwWrPtr = entryCount - pAvailInfo->bufLen0;
                return entryCount;
            }
            else
            {
                return 0;
            }
        }
    }
    else
    {
        pAvailInfo->pBufAddr0 = (uint32_t*)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t) + pQueueManager->sq.fwWrPtr * TAA_SQ_ENTRY_LEN);
        if (entryCount < rdPtr - pQueueManager->sq.fwWrPtr)
        {
            pAvailInfo->bufLen0 = entryCount;
            pQueueManager->sq.fwWrPtr += entryCount;
        }
        else
        {
            return 0;
        }
        return pAvailInfo->bufLen0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Update Submission queue tail pointer to initiates the operation

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Submission queue entry count

    @return     current tail pointer
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
ATTR_ALWAYS_INLINE static uint32_t UpdateSqTailPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount)
{
    CHECK_PTR_RET_VAL(pQueueManager, INVAILD_TAA_PARAM);
    HalCpu_InsertDataMemoryBarrier();

    pQueueManager->sq.hwWrPtr += entryCount;
    if (pQueueManager->sq.hwWrPtr >= pQueueManager->sq.queueSize)
    {
        pQueueManager->sq.hwWrPtr -= pQueueManager->sq.queueSize;
    }
    *(pQueueManager->sq.pHwWrPtr) = pQueueManager->sq.hwWrPtr;

    return pQueueManager->sq.hwWrPtr;
}

//-----------------------------------------------------------------------------
/**
    @brief Pop an Available completion queue entry

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entrySize               sizeof(TaaCqEntry_t) for generic CQ, sizeof(TaaAlertMsgFifo_t) for Alert Queue

    @return     void*                   pointer point to the queue entry, TaaCqEntry_t for generic CQ, TaaAlertMsgFifo_t for Alert Queue
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
ATTR_ALWAYS_INLINE static void* PopCqEntry(HalFwQueueMgr_t* pQueueManager, uint32_t entrySize)
{
    TAA_POINTER_CHECK_RET_NULL(pQueueManager);
    uint32_t wrPtr = pQueueManager->cq.enPtrPost == 1? pQueueManager->cq.ptrPost1.wrPtr : *(pQueueManager->cq.noPtrPost.pHwWrPtr);
    void* pEntry = NULL;

    if (pQueueManager->cq.fwRdPtr == wrPtr)
    {
        return NULL;
    }

    pEntry = (void*)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t) + pQueueManager->cq.fwRdPtr * entrySize);

    if ((pQueueManager->cq.fwRdPtr + 1) >= pQueueManager->cq.queueSize)
    {
        pQueueManager->cq.fwRdPtr = (pQueueManager->cq.fwRdPtr + 1) - pQueueManager->cq.queueSize;
    }
    else
    {
        pQueueManager->cq.fwRdPtr = (pQueueManager->cq.fwRdPtr + 1);
    }

    return pEntry;
}

//-----------------------------------------------------------------------------
/**
    @brief Pop multiple available completion queue entries

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[out] pAvailInfo              output informations: buffer address and length(entry count)
    @param[in]  entrySize               sizeof(TaaCqEntry_t) for generic CQ, sizeof(TaaAlertMsgFifo_t) for Alert Queue

    @return     uint32_t                total available entry count
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
ATTR_ALWAYS_INLINE static uint32_t PopCqEntries(HalFwQueueMgr_t* pQueueManager, HalFwAvailBufAddr_t* pAvailInfo, uint32_t entrySize)
{
    CHECK_PTR_RET_VAL(pQueueManager, INVAILD_TAA_PARAM);
    CHECK_PTR_RET_VAL(pAvailInfo, INVAILD_TAA_PARAM);
    uint32_t wrPtr = pQueueManager->cq.enPtrPost == 1? pQueueManager->cq.ptrPost1.wrPtr : *(pQueueManager->cq.noPtrPost.pHwWrPtr);

    pAvailInfo->pBufAddr0 = (uint32_t*)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t) + pQueueManager->cq.fwRdPtr * entrySize);
    if (pQueueManager->cq.fwRdPtr > wrPtr)
    {
        pAvailInfo->bufLen0 = pQueueManager->cq.queueSize - pQueueManager->cq.fwRdPtr;

        pQueueManager->cq.fwRdPtr = wrPtr;
        if (wrPtr > 0)
        {
            pAvailInfo->pBufAddr1 = (uint32_t*)((uint32_t)pQueueManager + sizeof(HalFwQueueMgr_t));
            pAvailInfo->bufLen1   = wrPtr;
            return (pAvailInfo->bufLen0 + pAvailInfo->bufLen1);
        }
        else
        {
            pAvailInfo->pBufAddr1 = NULL;
            return pAvailInfo->bufLen0;
        }
    }
    else
    {
        pAvailInfo->bufLen0 = wrPtr - pQueueManager->cq.fwRdPtr;
        pQueueManager->cq.fwRdPtr = wrPtr;
        return pAvailInfo->bufLen0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Update Completion queue head pointer that mean one submission entry has been completed.

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Completion queue entry count

    @return     current head pointer
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
ATTR_ALWAYS_INLINE static uint32_t UpdateCqHeadPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount)
{
    CHECK_PTR_RET_VAL(pQueueManager, INVAILD_TAA_PARAM);
    pQueueManager->cq.hwRdPtr += entryCount;
    if (pQueueManager->cq.hwRdPtr >= pQueueManager->cq.queueSize)
    {
        pQueueManager->cq.hwRdPtr -= pQueueManager->cq.queueSize;
    }
    *(pQueueManager->cq.pHwRdPtr) = pQueueManager->cq.hwRdPtr;

    return pQueueManager->cq.hwRdPtr;
}

