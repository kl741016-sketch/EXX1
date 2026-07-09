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
* @file HalMcod.c
*
* The MCOD(overlap checker) module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_IDS

#include "RegMcod.h"
#include "HalMcod.h"
#include "MrvlGen.h"
#include "RegIpcc.h"
#include "string.h"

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
#ifdef UT_DEBUG
/// Check entry size aligned with specified 'align'
#define UT_CHECK_ENTRY_ALIGN(size, align, returnVal)        do\
{                                                         \
    if (!TEST_ALIGNED((size), (align)))                   \
    {                                                     \
        return (returnVal);                               \
    }                                                     \
} while(0)

/// Check input pointer whether null or not
#define UT_CHECK_PTR_IS_NULL(ptr, returnVal)              do\
{                                                         \
    if ((ptr) == NULL)                                    \
    {                                                     \
        return (returnVal);                               \
    }                                                     \
} while(0)
#else
#define UT_CHECK_ENTRY_ALIGN(size, align, returnVal)
#define UT_CHECK_PTR_IS_NULL(ptr, returnVal)
#endif

#define MCOD_QUEUE_ENTRY_SIZE_BYTE           (20)
/// mcod interrupt status bit index
typedef enum
{
    cMcodIntrStatIdxBusError        = 12,
    cMcodIntrStatIdxSbe,
    cMcodIntrStatIdxDbe,
    cMcodIntrStatUndregIdxC0C0,
    cMcodIntrStatUndregIdxC0C1,
    cMcodIntrStatUndregIdxC0C2,
    cMcodIntrStatUndregIdxC0C3,
    cMcodIntrStatUndregIdxC1C0,
    cMcodIntrStatUndregIdxC1C1,
    cMcodIntrStatUndregIdxC1C2,
    cMcodIntrStatUndregIdxC1C3,
    cMcodIntrStatUndregIdxC2C0,
    cMcodIntrStatUndregIdxC2C1,
}McodIntrStatIdxType_t;

/// mcod sbe/dbe interrupt mask bit index
typedef enum
{
    cMcodSbeDbeMaskIdxC2C0 = 0,
    cMcodSbeDbeMaskIdxC2C1,
    cMcodSbeDbeMaskIdxRsv0,
    cMcodSbeDbeMaskIdxRsv1,
    cMcodSbeDbeMaskIdxC0C0,
    cMcodSbeDbeMaskIdxC0C1,
    cMcodSbeDbeMaskIdxC0C2,
    cMcodSbeDbeMaskIdxC0C3,
    cMcodSbeDbeMaskIdxC1C0,
    cMcodSbeDbeMaskIdxC1C1,
    cMcodSbeDbeMaskIdxC1C2,
    cMcodSbeDbeMaskIdxC1C3,
}McodSbeDbeMaskIdxType_t;

/// mcod bus error/undreg interrupt mask bit index
typedef enum
{
    cMcodBusErrorMaskIdxC2C0 = 0,
    cMcodBusErrorMaskIdxC2C1,
    cMcodBusErrorMaskIdxRsv0,
    cMcodBusErrorMaskIdxRsv1,
    cMcodBusErrorMaskIdxC0C0,
    cMcodBusErrorMaskIdxC0C1,
    cMcodBusErrorMaskIdxC0C2,
    cMcodBusErrorMaskIdxC0C3,
    cMcodBusErrorMaskIdxC1C0,
    cMcodBusErrorMaskIdxC1C1,
    cMcodBusErrorMaskIdxC1C2,
    cMcodBusErrorMaskIdxC1C3,

    cMcodUndregMaskIdxC2C0,
    cMcodUndregMaskIdxC2C1,
    cMcodUndregMaskIdxRsv2,
    cMcodUndregMaskIdxRsv3,
    cMcodUndregMaskIdxC0C0,
    cMcodUndregMaskIdxC0C1,
    cMcodUndregMaskIdxC0C2,
    cMcodUndregMaskIdxC0C3,
    cMcodUndregMaskIdxC1C0,
    cMcodUndregMaskIdxC1C1,
    cMcodUndregMaskIdxC1C2,
    cMcodUndregMaskIdxC1C3,
}McodBusErrorUndregMaskIdxType_t;

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
///  @brief offset 0x00 SQ Configuration
typedef union
{
    uint32_t all;                               ///< All bits.
    struct
    {
        uint32_t POINTER_POSTING_ENABLE : 1;    ///<BIT [0] Pointer Posting Enable
        uint32_t RSVD                   :31;    ///<BIT [31:1] Reserved
    } b;
} McodSqCfg_t;

///  @brief offset 0x04 SQ Control
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t RESET          : 1;        ///<BIT [0] Reset
        uint32_t RSVD           :31;        ///<BIT [31:1] Reserved
    } b;
} McodSqCtrl_t;

///  @brief offset 0x0C SQ Base Address
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t BASE_ADDR      :18;        ///<BIT [17:0] SQ Base Address
        uint32_t LOCATION       : 4;        ///<BIT [21:18] SQ Location
        uint32_t RSVD           :10;        ///<BIT [31:22] Reserved
    } b;
} McodSqBaseAddr_t;

///  @brief offset 0x10 SQ Size
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t SIZE           : 3;        ///<BIT [ 2:0] Size
        uint32_t RSVD           :29;        ///<BIT [31:3] Reserved
    } b;
} McodSqSize_t;

///  @brief offset 0x14 SQ Write Pointer
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t WR_PTR         :10;        ///<BIT [9:0] SQ Write Pointer
        uint32_t RSVD           :22;        ///<BIT [31:10] Reserved
    } b;
} McodSqWrPtr_t;

///  @brief offset 0x18 SQ Read Pointer
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t RD_PTR         :10;        ///<BIT [9:0] SQ Read Pointer
        uint32_t RSVD           :22;        ///<BIT [31:10] Reserved
    } b;
} McodSqRdPtr_t;

/// @brief Mcod Producer Queue attribute
typedef struct McodSq_t
{
    McodSqCfg_t cfg;
    McodSqCtrl_t ctrl;
    uint32_t rsvd0;

    McodSqBaseAddr_t baseAddr;
    McodSqSize_t qSize;
    McodSqWrPtr_t wrPtr;
    McodSqRdPtr_t rdPtr;

    uint32_t rsvd1;
    uint32_t rsvd2;
} McodSq_t;

///  @brief offset 0x24 CQ Configuration
typedef union
{
    uint32_t all;                               ///< All bits.
    struct
    {
        uint32_t POINTER_POSTING_ENABLE : 1;    ///<BIT [0] Pointer Posting Enable
        uint32_t RSVD                   :31;    ///<BIT [31:1] Reserved
    } b;
} McodCqCfg_t;

///  @brief offset 0x28 CQ Control
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t RESET          : 1;        ///<BIT [0] Reset
        uint32_t RSVD           :31;        ///<BIT [31:1] Reserved
    } b;
} McodCqCtrl_t;

///  @brief offset 0x30 CQ Base Address
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t BASE_ADDR      :18;        ///<BIT [17:0] SQ Base Address
        uint32_t LOCATION       : 4;        ///<BIT [21:18] SQ Location
        uint32_t RSVD           :10;        ///<BIT [31:22] Reserved
    } b;
} McodCqBaseAddr_t;

///  @brief offset 0x34 CQ Size
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t SIZE           : 3;        ///<BIT [2:0] Size
        uint32_t RSVD           :29;        ///<BIT [31:3] Reserved
    } b;
} McodCqSize_t;

///  @brief offset 0x38 CQ Write Pointer
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t WR_PTR         :10;        ///<BIT [9:0] SQ Write Pointer
        uint32_t RSVD           :22;        ///<BIT [31:10] Reserved
    } b;
} McodCqWrPtr_t;

///  @brief offset 0x3C CQ Read Pointer
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t RD_PTR         :10;        ///<BIT [9:0] SQ Read Pointer
        uint32_t RSVD           :22;        ///<BIT [31:10] Reserved
    } b;
} McodCqRdPtr_t;

/// @brief Mcod Consumer Queue attribute
typedef struct McodCq_t
{
    McodCqCfg_t cfg;
    McodCqCtrl_t ctrl;
    uint32_t rsvd0;

    McodCqBaseAddr_t baseAddr;
    McodCqSize_t qSize;
    McodCqWrPtr_t wrPtr;
    McodCqRdPtr_t rdPtr;

    uint32_t rsvd1;
    uint32_t rsvd2;
} McodCq_t;

/// @brief Mcod queue context table information
typedef struct McodQueue_t
{
    McodSq_t sq;
    McodCq_t cq;
} McodQueue_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MCOD_TABLE_DW5_RSVD2 :4;       ///<BIT [3:0] mcod_table_dw5_RSVD2
        uint32_t SRCH_TYPE            :4;       ///<BIT [7:4] srch_type
        uint32_t ACTIVE               :1;       ///<BIT [8] active_flag
        uint32_t BUFFER               :1;       ///<BIT [9] buffer_flag
        uint32_t MCOD_TABLE_DW5_RSVD1 :22;      ///<BIT [31:10] mcod_table_dw5_RSVD1
    } b;
} McodTableEntryDw5_t;

typedef struct McodTableRowColEntry_t
{
    uint32_t mcodTableEntryDw[5];
    McodTableEntryDw5_t mcodTableEntryDw5;
    uint8_t rsvd[8];
} McodTableRowColEntry_t;

typedef struct
{
    uint32_t array[MAX_MCOD_TABLE_ROW][MAX_MCOD_TABLE_COLUMN][MAX_MCOD_TABLE_DWINDEX];
} McodTableEntry_t;
/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/
ATTR_ALWAYS_INLINE static volatile McodQueue_t* GetQueueContextAddress(uint32_t queueId);
ATTR_ALWAYS_INLINE static volatile McodTableRowColEntry_t* GetMcodTalbeEntryAddress(uint32_t row, uint32_t column);
ATTR_ALWAYS_INLINE static uint32_t ConvertQueueSize(uint32_t size);
static Error_t GetEccInformation(McodEccErrorType_t errorType,McodEccErrorHitInfo_t * errorInfo);
static uint32_t GetIntrUndregIdx(ClusterId_t clusterId,CoreId_t coreId);
static uint32_t GetSbeDbeMaskIdx(ClusterId_t clusterId,CoreId_t coreId);
static uint32_t GetBusErrorMaskIdx(ClusterId_t clusterId,CoreId_t coreId);
static uint32_t GetUndregMaskIdx(ClusterId_t clusterId,CoreId_t coreId);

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

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  Map MCOD queue to Cpu/Core
            restriction:
            •Queue0: R8 Cluster0 CPU0, R8 Cluster1 CPU0 and MC0
            •Queue1: R8 Cluster0 CPU1, R8 Cluster1 CPU1 and MC1
            •Queue2: R8 Cluster0 CPU2, R8 Cluster1 CPU2 and MC0
            •Queue3: R8 Cluster0 CPU3, R8 Cluster1 CPU3 and MC1.
            never assign MC cores to more than one queues

    @param[in]  clusterId           0:R8Cluster0, 1:R8Cluster1, 2:M7  the core ID Auto match to queue ID, call HalCpu_GetClusterId() to get current CPU ID
    @param[in]  coreId              R8: 0~3, M7: 0/1, call HalCpu_GetCoreId() to get core ID
    @param[in]  queueId             queue Id(0-3)

    @return     Error Code          cEcNoError: No Error
                                    cEcError: Error, Invalid operation
                                    cEcInvalidParameter: Invalid Parameter
                                    cEcOutOfRange: entryCount(queueId) is out of range
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_QueueMapToCore(ClusterId_t clusterId, CoreId_t coreId, McodQueueId_t queueId)
{
    // Add restriction to check CpuID/CoreId vs QueueId
    if ((clusterId >= cNumberOfClusters) || (coreId >= cNumberOfCores) || ((clusterId == cCluster2) && (coreId > cCore1)) || (queueId >= cMcodQueueIdEnd))
    {
        return cEcOutOfRange;
    }
    // check the coreID map to queue ID.
    if(((clusterId < cCluster2) && ((uint32_t)coreId != (uint32_t)queueId)) || ((clusterId == cCluster2) && ((uint32_t)coreId != ((uint32_t)queueId % 2))))
    {
        return  cEcInvalidParameter;
    }
    //never assign MC cores to more than one queues
    if (clusterId == cCluster2)
    {
        if (coreId == cCore0)
        {
            if (((queueId == 0) && (rIpcc.mcodQSel.all & 0x20)) || ((queueId == 2) && (rIpcc.mcodQSel.all & 0x2))) //rMCOD_Q_SEL
            {
                return cEcError;
            }
        }
        else
        {
            if (((queueId == 1) && (rIpcc.mcodQSel.all & 0x80)) || ((queueId == 3) && (rIpcc.mcodQSel.all & 0x8))) //rMCOD_Q_SEL
            {
                return cEcError;
            }
        }
    }

    rIpcc.mcodQSel.all |= clusterId << (queueId * 2);  // Firmware need to program MCOD_Q_SEL register bit 7-0, by default, R8 Cluster0 CPU0 ~ CPU3 have access to MCOD entry table
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  get Cpu/Core for MCOD queue
            restriction:
            •Queue0: R8 Cluster0 CPU0, R8 Cluster1 CPU0 and MC0
            •Queue1: R8 Cluster0 CPU1, R8 Cluster1 CPU1 and MC1
            •Queue2: R8 Cluster0 CPU2, R8 Cluster1 CPU2 and MC0
            •Queue3: R8 Cluster0 CPU3, R8 Cluster1 CPU3 and MC1.
            never assign MC cores to more than one queues

    @param[in]  queueId             queue Id(0-3)
    @param[out]  clusterId          0:R8Cluster0, 1:R8Cluster1, 2:M7  the core ID Auto match to queue ID, call HalCpu_GetClusterId() to get current CPU ID
    @param[out]  coreId             R8: 0~3, M7: 0/1, call HalCpu_GetCoreId() to get core ID

    @return     Error Code          cEcNoError: No Error
                                    cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_GetCoreIdByQueueId(McodQueueId_t queueId,ClusterId_t *clusterId, CoreId_t *coreId)
{
    uint32_t sel = 0;

    if((queueId >= cMcodQueueIdEnd)
        ||(clusterId == NULL)
        ||(coreId == NULL))
    {
        return cEcInvalidParameter;
    }

    switch(queueId)
    {
        case cMcodQueueId0:
            sel = rIpcc.mcodQSel.b.MCOD_Q0_SEL;
            break;

        case cMcodQueueId1:
            sel = rIpcc.mcodQSel.b.MCOD_Q1_SEL;
            break;

        case cMcodQueueId2:
            sel = rIpcc.mcodQSel.b.MCOD_Q2_SEL;
            break;

        case cMcodQueueId3:
            sel = rIpcc.mcodQSel.b.MCOD_Q3_SEL;
            break;

        default:
            break;
    }

    *coreId = (CoreId_t)queueId;
    if(sel == cCluster2)
    {
        //if cluster is M7,queueId0 and queue2 used for M7C0,queueId1 and queue3 used for M7C1 by spec.
        *coreId = queueId % cCluster2;
    }

    *clusterId = sel;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Mcod Operation

    @param[in]  enable            TURE:  enalbe operation
                                  FLASE: disable operation
    @return     Error Code        cEcNoError: No Error
                                  cEcTimeOut: Timeout Error
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_EnableOperation(bool enable)
{
    if (enable)
    {
        rMcod.mcodConfig0.b.INIT_REQ = 1;

        if (Mrvl_WaitValueU32((uint32_t)&rMcod.mcodSearchInfo.all, BIT(31), BIT(31), 1000*1000) != cEcNoError)
        {
            return cEcTimeOut;
        }
    }
    else
    {
        rMcod.mcodConfig0.b.STOP_MCOD = 1;

        if (Mrvl_WaitValueU32((uint32_t)&rMcod.mcodConfig0.all, BIT(20), BIT(20), 1000*1000) != cEcNoError)
        {
            return cEcTimeOut;
        }
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Reset Mcod module.

    @param[in]  none

    @return     None
**/
//-----------------------------------------------------------------------------
void HalMcod_Reset(void)
{
    rMcod.mcodConfig0.b.MCOD_RESET = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Config LBA range.

    @param[in] lbaRange     the lBA Range

    @return    None
**/
//-----------------------------------------------------------------------------
void HalMcod_ConfigLbaRange(uint64_t lbaRange)
{
    rMcod.mcodLbaLast0LbaLast0 = (uint32_t)lbaRange;
    rMcod.mcodLbaLast1LbaLast1 = (uint32_t)(lbaRange >> 32);
}

//-----------------------------------------------------------------------------
/**
    @brief Config LBA to LAA mapping for MCOD.
           restriction:
           Each bit set in the mask eliminates the corresponding bit of both elements compared.
           The following values are valid: 0x0, 0x1, 0x3, 0x7, 0xF, 0x1F, 0x3F, 0x7F, and 0xFF.

    @param[in] value                     value to be set

    @return    None
**/
//-----------------------------------------------------------------------------
void HalMcod_ConfigLbaToLaaMapping(uint32_t value)
{
    rMcod.mcodConfig1.b.PAGE_MASK = value;
}

//-----------------------------------------------------------------------------
/**
    @brief Config Started Sequence number.

    @param[in] seqNum                     the started sequcnce number

    @return    Error Code                 cEcNoError: No Error
                                          cEcOutOfRange: out of range
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_ConfigSeqNum(uint32_t seqNum)
{
    if (seqNum > 0xFFFFFFF)
    {
        return cEcOutOfRange;
    }

    rMcod.mcodSeqNum.b.SEQ_NUM = seqNum;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get current sequence number.

    @param[in] none

    @return    uint32_t current sequence number
**/
//-----------------------------------------------------------------------------
uint32_t HalMcod_GetCurrentSeqNum(void)
{
    return rMcod.mcodSeqNum.b.SEQ_NUM;
}

//-----------------------------------------------------------------------------
/**
    @brief Mcod configure the Queue (SQ/CQ).

    @param[in]  qInfo               Queue information including queue id, size, etc.
    @param[in]  pQueueMgr           FW queue manager which has queue header and queue buffer.

    @return     Error Code          cEcNoError: No Error
                                    cEcOutOfRange: entryCount(queueId) is out of range
                                    cEcQueueInvalidSize: qSize is not supported
                                    cEcQueueInvalidLocation: qLoc  is unsupported
                                    cEcNotAligned: queueBase is DW unaligned
                                    cEcQueueEntrySizeNotAligned: Queuesize % Entrysize !=0
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_InitQueue(McodQueueInfo_t qInfo, HalFwQueueMgr64B_t* pQueueMgr)
{
    uint32_t convertQueueSize = ConvertQueueSize(qInfo.qSize);
    if ((qInfo.qId >= cMcodQueueIdEnd) || (qInfo.qType > cMcodCq))
    {
        return cEcOutOfRange;
    }

    if (pQueueMgr == NULL || ((uint32_t)pQueueMgr & 0x3) != 0 || !(TEST_ALIGNED((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) - 8, 64)))
    {
        return cEcNotAligned;
    }

    if ((qInfo.qLoc > cMcodQueueLocationM7core1) || ((qInfo.qLoc <= cMcodQueueLocationC1core3) && (qInfo.qLoc % cMcodQueueIdEnd != qInfo.qId)) || ((qInfo.qLoc >= cMcodQueueLocationM7core0) && ((qInfo.qLoc % 2) != (qInfo.qId % 2))))
    {
        return cEcQueueInvalidLocation;
    }

    if (((qInfo.qSize % sizeof(McodSqEntry_t) != 0)) || (convertQueueSize == INVALID_QUEUE_SIZE))
    {
        return cEcQueueInvalidSize;
    }

    volatile McodQueue_t* pQueueContext = GetQueueContextAddress(qInfo.qId);

    switch (qInfo.qType)
    {
        case cMcodSq:
            /// Set up Mcod hardware SQ.
            pQueueContext->sq.wrPtr.b.WR_PTR = pQueueContext->sq.rdPtr.b.RD_PTR;
            pQueueContext->sq.baseAddr.b.LOCATION = qInfo.qLoc;
            pQueueContext->sq.qSize.b.SIZE = convertQueueSize;
            pQueueContext->sq.baseAddr.b.BASE_ADDR = (uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) - 8; //include read/write pointer posted
            /// Set up Mcod FW QMGR.
            pQueueMgr->queueMgr.sq.sig = HAL_QUEUE_SIG;
            pQueueMgr->queueMgr.sq.queueSize = qInfo.qSize;
            pQueueMgr->queueMgr.sq.enPtrPost = qInfo.ptrPostEn;
            pQueueMgr->queueMgr.sq.fwWrPtr = pQueueContext->sq.wrPtr.b.WR_PTR;
            pQueueMgr->queueMgr.sq.hwWrPtr = pQueueContext->sq.wrPtr.b.WR_PTR;
            pQueueMgr->queueMgr.sq.pHwWrPtr = (volatile uint32_t*)&pQueueContext->sq.wrPtr;
            if (qInfo.ptrPostEn == 0)
            {
                pQueueMgr->queueMgr.sq.noPtrPost.pHwRdPtr = (volatile uint32_t*)&pQueueContext->sq.rdPtr;
            }
            else
            {
                pQueueContext->sq.cfg.b.POINTER_POSTING_ENABLE = 1;
                pQueueMgr->queueMgr.sq.ptrPost1.rdPtr = pQueueContext->sq.rdPtr.b.RD_PTR;
                pQueueMgr->queueMgr.sq.ptrPost1.wrPtr = pQueueContext->sq.wrPtr.b.WR_PTR;
            }
            break;

        case cMcodCq:
            /// Set up Mcod hardware CQ.
            pQueueContext->cq.rdPtr.b.RD_PTR = pQueueContext->cq.wrPtr.b.WR_PTR;
            pQueueContext->cq.baseAddr.b.LOCATION = qInfo.qLoc;
            pQueueContext->cq.qSize.b.SIZE = convertQueueSize;
            pQueueContext->cq.baseAddr.b.BASE_ADDR = (uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) - 8;
            /// Set up Mcod FW QMGR.
            pQueueMgr->queueMgr.cq.sig = HAL_QUEUE_SIG;
            pQueueMgr->queueMgr.cq.queueSize = qInfo.qSize;
            pQueueMgr->queueMgr.cq.enPtrPost = qInfo.ptrPostEn;
            pQueueMgr->queueMgr.cq.fwRdPtr = pQueueContext->cq.rdPtr.b.RD_PTR;
            pQueueMgr->queueMgr.cq.hwRdPtr = pQueueContext->cq.rdPtr.b.RD_PTR;
            pQueueMgr->queueMgr.cq.pHwRdPtr = (volatile uint32_t*)&pQueueContext->cq.rdPtr;
            if (0 == qInfo.ptrPostEn)
            {
                pQueueMgr->queueMgr.cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)&pQueueContext->cq.wrPtr;
            }
            else
            {
                pQueueContext->cq.cfg.b.POINTER_POSTING_ENABLE = 1;
                pQueueMgr->queueMgr.cq.ptrPost1.rdPtr = pQueueContext->cq.rdPtr.b.RD_PTR;
                pQueueMgr->queueMgr.cq.ptrPost1.wrPtr = pQueueContext->cq.wrPtr.b.WR_PTR;
            }
            break;

        default:
            return cEcError;
            break;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Mcod reset SQ/CQ queue, indicates whether the queue (i.e. pointers) should be reset for init.

    @param[in]  queueId             Queue ID
    @param[in]  qType               Queue type should be post queue or consumer queue

    @return     Error Code          cEcNoError: No Error
                                    cEcOutOfRange: out of range
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_QueueReset(McodQueueId_t queueId, McodQueueType_t qType)
{
    volatile McodQueue_t* pQueue;
    if((queueId >= cMcodQueueIdEnd)|| (qType > cMcodCq))
    {
        return cEcOutOfRange;
    }
    pQueue = GetQueueContextAddress(queueId);

    if(qType == cMcodSq)
    {
        pQueue->sq.ctrl.b.RESET = 1;
    }
    else if(qType == cMcodCq)
    {
        pQueue->cq.ctrl.b.RESET = 1;
    }
    return cEcNoError;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief request one entry from the SQ

    @param[in]  pQueueMgr       FW queue manager

    @return     McodSqEntry_t*  Pointer to the available MCOD queue entry
**/
//-----------------------------------------------------------------------------
McodSqEntry_t* HalMcod_RequestSqEntry(HalFwQueueMgr64B_t* pQueueMgr)
{
    UT_CHECK_PTR_IS_NULL(pQueueMgr, NULL);

    uint32_t rdPtr = (pQueueMgr->queueMgr.sq.enPtrPost == 1)? pQueueMgr->queueMgr.sq.ptrPost1.rdPtr : *(pQueueMgr->queueMgr.sq.noPtrPost.pHwRdPtr);
    uint32_t targetWrPtr, fwWrPtr = pQueueMgr->queueMgr.sq.fwWrPtr, queueSize = pQueueMgr->queueMgr.sq.queueSize;
    McodSqEntry_t* pEntry = NULL;

    /// If Queue is full return NULL.
    if (((fwWrPtr < rdPtr) && ((fwWrPtr + sizeof(McodSqEntry_t)) >= rdPtr)) || ((rdPtr == 0) && ((fwWrPtr + sizeof(McodSqEntry_t)) >= queueSize)))
    {
        return NULL;
    }

    pEntry = (McodSqEntry_t*)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) + fwWrPtr);
    targetWrPtr = fwWrPtr + sizeof(McodSqEntry_t);

    if (targetWrPtr >= queueSize)
    {
        targetWrPtr -= queueSize;
    }

    pQueueMgr->queueMgr.sq.fwWrPtr = targetWrPtr;
    return pEntry;
}

MODULE_SECTION_ITCM
//----------------------------------------------------------------------------------
/**
    @brief Request multiple entries from the Submission queue.
    - if reqSize <= available Size, return reqSize
    - if reqSize > available Size && partial is true, return avaliable size
    - else return 0

    @param[in]  pQueueMgr                  FW queue manager
    @param[in]  reqSize                    requested size in byte
    @param[in]  partial                    partially output avaliable entries or not
    @param[out]  pAvailInfo                output informations: buffer address and length

    @return     uint32_t                   total available size in Byte Unit
**/
//----------------------------------------------------------------------------------
uint32_t HalMcod_RequestSqEntries(HalFwQueueMgr64B_t* pQueueMgr, uint32_t reqSize, HalFwAvailBufAddr_t* pAvailInfo, bool partial)
{
    UT_CHECK_PTR_IS_NULL(pQueueMgr, INVAILD_MCOD_INPUT_PARAM);
    UT_CHECK_PTR_IS_NULL(pAvailInfo, INVAILD_MCOD_INPUT_PARAM);

    uint32_t ret = 0;
    uint32_t rdPtr = pQueueMgr->queueMgr.sq.enPtrPost == 1? pQueueMgr->queueMgr.sq.ptrPost1.rdPtr : *(pQueueMgr->queueMgr.sq.noPtrPost.pHwRdPtr);

    if (pQueueMgr->queueMgr.sq.fwWrPtr >= rdPtr)
    {
        pAvailInfo->pBufAddr0 = (uint32_t*)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) + pQueueMgr->queueMgr.sq.fwWrPtr);

        if (reqSize < pQueueMgr->queueMgr.sq.queueSize - pQueueMgr->queueMgr.sq.fwWrPtr)
        {
            pAvailInfo->bufLen0 = reqSize;
            pQueueMgr->queueMgr.sq.fwWrPtr += reqSize;
            ret = reqSize;
        }
        else
        {
            pAvailInfo->bufLen0 = (pQueueMgr->queueMgr.sq.queueSize - pQueueMgr->queueMgr.sq.fwWrPtr);
            pAvailInfo->pBufAddr1 = (uint32_t*)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t));
            if ((reqSize - pAvailInfo->bufLen0) < rdPtr)
            {
                pQueueMgr->queueMgr.sq.fwWrPtr = reqSize - pAvailInfo->bufLen0;
                ret = reqSize;
            }
            else
            {
                if (partial)
                {
                    if (rdPtr == 0)
                    {
                        pAvailInfo->bufLen0 = pAvailInfo->bufLen0 - MCOD_QUEUE_ENTRY_SIZE_BYTE;
                        pQueueMgr->queueMgr.sq.fwWrPtr += pAvailInfo->bufLen0;
                        ret = pAvailInfo->bufLen0;
                    }
                    else
                    {
                        pQueueMgr->queueMgr.sq.fwWrPtr = rdPtr - MCOD_QUEUE_ENTRY_SIZE_BYTE;
                        ret = pAvailInfo->bufLen0 + pQueueMgr->queueMgr.sq.fwWrPtr;
                    }
                }
            }
        }
    }
    else
    {
        if (reqSize < rdPtr - pQueueMgr->queueMgr.sq.fwWrPtr)
        {
            pAvailInfo->pBufAddr0 = (uint32_t*)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) + pQueueMgr->queueMgr.sq.fwWrPtr);
            pAvailInfo->bufLen0 = reqSize;
            pQueueMgr->queueMgr.sq.fwWrPtr += reqSize;
            ret = reqSize;
        }
        else
        {
            if (partial)
            {
                pAvailInfo->pBufAddr0 = (uint32_t*)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) + pQueueMgr->queueMgr.sq.fwWrPtr);
                pAvailInfo->bufLen0 = rdPtr - pQueueMgr->queueMgr.sq.fwWrPtr - MCOD_QUEUE_ENTRY_SIZE_BYTE;
                pQueueMgr->queueMgr.sq.fwWrPtr += pAvailInfo->bufLen0;
                ret = pAvailInfo->bufLen0;
            }
        }
    }

    return ret;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Total avaliable SQ entries

    @param[in]  pQueueMgr       FW queue manager

    @return     uint32_t        Total avaliable SQ entry size in Byte Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalMcod_TotalAvaliableSqEntries(HalFwQueueMgr64B_t const* pQueueMgr)
{
    UT_CHECK_PTR_IS_NULL(pQueueMgr, INVAILD_MCOD_INPUT_PARAM);

    uint32_t rdPtr = pQueueMgr->queueMgr.sq.enPtrPost == 1? pQueueMgr->queueMgr.sq.ptrPost1.rdPtr : *(pQueueMgr->queueMgr.sq.noPtrPost.pHwRdPtr);
    uint32_t avaliableEntries = 0;

    if (pQueueMgr->queueMgr.sq.fwWrPtr >= rdPtr)
    {
        avaliableEntries += (pQueueMgr->queueMgr.sq.queueSize - pQueueMgr->queueMgr.sq.fwWrPtr);
        if (rdPtr > 0)
        {
            avaliableEntries += (rdPtr - MCOD_QUEUE_ENTRY_SIZE_BYTE);
        }
        else
        {
            avaliableEntries -= MCOD_QUEUE_ENTRY_SIZE_BYTE;
        }
    }
    else
    {
        if ((rdPtr - pQueueMgr->queueMgr.sq.fwWrPtr) > MCOD_QUEUE_ENTRY_SIZE_BYTE)
        {
            avaliableEntries = (rdPtr - pQueueMgr->queueMgr.sq.fwWrPtr) - MCOD_QUEUE_ENTRY_SIZE_BYTE;
        }
    }
    return avaliableEntries;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Update the SQ Write pointer.

    @param[in]  pQueueMgr                  FW queue manager
    @param[in]  increment                  size in byte

    @return     current write pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalMcod_UpdateSqWrPtr(HalFwQueueMgr64B_t* pQueueMgr, uint32_t increment)
{
    UT_CHECK_PTR_IS_NULL(pQueueMgr, INVAILD_MCOD_INPUT_PARAM);
    HalCpu_InsertDataMemoryBarrier();

    pQueueMgr->queueMgr.sq.hwWrPtr += increment;
    if (pQueueMgr->queueMgr.sq.hwWrPtr >= pQueueMgr->queueMgr.sq.queueSize)
    {
        pQueueMgr->queueMgr.sq.hwWrPtr -= pQueueMgr->queueMgr.sq.queueSize;
    }

    *(pQueueMgr->queueMgr.sq.pHwWrPtr) = pQueueMgr->queueMgr.sq.hwWrPtr;

    return pQueueMgr->queueMgr.sq.hwWrPtr;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Pop one available completion queue

    @param[in]  pQueueMgr       FW queue manager

    @return     McodCqEntry_t*  returns the available addr of the queue
**/
//-----------------------------------------------------------------------------
McodCqEntry_t* HalMcod_PopCqEntry(HalFwQueueMgr64B_t* pQueueMgr)
{
    UT_CHECK_PTR_IS_NULL(pQueueMgr, NULL);

    uint32_t wrPtr = (pQueueMgr->queueMgr.cq.enPtrPost == 1)? pQueueMgr->queueMgr.cq.ptrPost1.wrPtr : *(pQueueMgr->queueMgr.cq.noPtrPost.pHwWrPtr);
    McodCqEntry_t* pEntry = NULL;

    //Queue empty
    if(wrPtr == pQueueMgr->queueMgr.cq.fwRdPtr)
    {
        return NULL;
    }

    pEntry = (McodCqEntry_t*)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) + pQueueMgr->queueMgr.cq.fwRdPtr);

    if ((pQueueMgr->queueMgr.cq.fwRdPtr + sizeof(McodCqEntry_t)) >= pQueueMgr->queueMgr.cq.queueSize)
    {
        pQueueMgr->queueMgr.cq.fwRdPtr = (pQueueMgr->queueMgr.cq.fwRdPtr + sizeof(McodCqEntry_t)) - pQueueMgr->queueMgr.cq.queueSize;
    }
    else
    {
        pQueueMgr->queueMgr.cq.fwRdPtr = (pQueueMgr->queueMgr.cq.fwRdPtr + sizeof(McodCqEntry_t));
    }

    return pEntry;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Pop available Entries completion queue.

    @param[in]  pQueueMgr               Queue manager.
    @param[in]  maxByteCount            maximum byte count to pop.
    @param[out] pAvailInfo              output informations: buffer address and length(bytes)

    @return     uint32_t                total available entry count (bytes)
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalMcod_PopCqEntries(HalFwQueueMgr64B_t* pQueueMgr, uint32_t maxByteCount, HalFwAvailBufAddr_t* pAvailInfo)
{
    UT_CHECK_PTR_IS_NULL(pQueueMgr, INVAILD_MCOD_INPUT_PARAM);
    UT_CHECK_PTR_IS_NULL(pAvailInfo, INVAILD_MCOD_INPUT_PARAM);

    uint32_t wrPtr = pQueueMgr->queueMgr.cq.enPtrPost == 1? pQueueMgr->queueMgr.cq.ptrPost1.wrPtr : *(pQueueMgr->queueMgr.cq.noPtrPost.pHwWrPtr);

    pAvailInfo->pBufAddr0 = (uint32_t*)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) + pQueueMgr->queueMgr.cq.fwRdPtr);
    if (pQueueMgr->queueMgr.cq.fwRdPtr > wrPtr)
    {
        pAvailInfo->bufLen0 = pQueueMgr->queueMgr.cq.queueSize - pQueueMgr->queueMgr.cq.fwRdPtr;
        pAvailInfo->pBufAddr1 = (uint32_t*)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t));
        if ((pAvailInfo->bufLen0 + wrPtr) >= maxByteCount)
        {
            if (pAvailInfo->bufLen0 > maxByteCount)
            {
                pAvailInfo->bufLen0 = maxByteCount;
            }
            pQueueMgr->queueMgr.cq.fwRdPtr += maxByteCount;
            if (pQueueMgr->queueMgr.cq.fwRdPtr >= pQueueMgr->queueMgr.cq.queueSize)
            {
                pQueueMgr->queueMgr.cq.fwRdPtr -= pQueueMgr->queueMgr.cq.queueSize;
            }

            return maxByteCount;
        }
        else
        {
            pQueueMgr->queueMgr.cq.fwRdPtr = wrPtr;
            return pAvailInfo->bufLen0 + wrPtr;
        }
    }
    else
    {
        pAvailInfo->bufLen0 = wrPtr - pQueueMgr->queueMgr.cq.fwRdPtr;
        if (pAvailInfo->bufLen0 > maxByteCount)
        {
            pAvailInfo->bufLen0 = maxByteCount;
        }
        pQueueMgr->queueMgr.cq.fwRdPtr += pAvailInfo->bufLen0;
        return pAvailInfo->bufLen0;
    }
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Total pending CQ entries

    @param[in]  pQueueMgr       FW queue manager

    @return     uint32_t        Total pending CQ entry counts (bytes)
**/
//-----------------------------------------------------------------------------
uint32_t HalMcod_TotalPendingCqEntries(HalFwQueueMgr64B_t const* pQueueMgr)
{
    UT_CHECK_PTR_IS_NULL(pQueueMgr, INVAILD_MCOD_INPUT_PARAM);

    uint32_t pendingEntries = 0;
    uint32_t wrPtr = pQueueMgr->queueMgr.cq.enPtrPost == 1? pQueueMgr->queueMgr.cq.ptrPost1.wrPtr : *(pQueueMgr->queueMgr.cq.noPtrPost.pHwWrPtr);

    if (pQueueMgr->queueMgr.cq.fwRdPtr > wrPtr)
    {
        pendingEntries += pQueueMgr->queueMgr.cq.queueSize - pQueueMgr->queueMgr.cq.fwRdPtr;

        if (wrPtr > 0)
        {
            pendingEntries += wrPtr;
        }
    }
    else
    {
        pendingEntries += wrPtr - pQueueMgr->queueMgr.cq.fwRdPtr;
    }

    return pendingEntries;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief update the CQ read pointer

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  increment       Target Read pointer in byte (aligned to queue entry)

    @return     uint32_t        Read pointer
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalMcod_UpdateCqRdPtr(HalFwQueueMgr64B_t* pQueueMgr, uint32_t increment)
{
    UT_CHECK_PTR_IS_NULL(pQueueMgr, INVAILD_MCOD_INPUT_PARAM);

    //update the CQ read pointer
    pQueueMgr->queueMgr.cq.hwRdPtr += increment;
    if (pQueueMgr->queueMgr.cq.hwRdPtr >= pQueueMgr->queueMgr.cq.queueSize)
    {
        pQueueMgr->queueMgr.cq.hwRdPtr -= pQueueMgr->queueMgr.cq.queueSize;
    }
    *(pQueueMgr->queueMgr.cq.pHwRdPtr) = pQueueMgr->queueMgr.cq.hwRdPtr;

    return pQueueMgr->queueMgr.cq.hwRdPtr;
}

//-----------------------------------------------------------------------------
/**
    @brief Mcod get SQ read pointer - debug purpose.

    @param[in]  queueId     SQ user id

    @return     uint32_t    Write pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalMcod_GetSqRdPtr(McodQueueId_t queueId)
{
    if (queueId >= cMcodQueueIdEnd)
    {
        return INVALID_MCOD_POINTER;
    }

    volatile McodQueue_t* pQueueContex = GetQueueContextAddress(queueId);

    return pQueueContex->sq.rdPtr.b.RD_PTR;
}

//-----------------------------------------------------------------------------
/**
    @brief Mcod get Cq write pointer - debug purpose.

    @param[in]  queueId     Cq user id

    @return     uint32_t    Write pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalMcod_GetCqWrPtr(McodQueueId_t queueId)
{
    if (queueId >= cMcodQueueIdEnd)
    {
        return INVALID_MCOD_POINTER;
    }

    volatile McodQueue_t* pQueueContex = GetQueueContextAddress(queueId);

    return pQueueContex->cq.wrPtr.b.WR_PTR;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Get Mcod table entry by row and column

    @param[in]  row           row index
    @param[in]  column        column index
    @param[in]  pEentryInfo   Mcod table entry by row and column

    @return     Error Code    cEcNoError: No Error
                              cEcOutOfRange: The input parameter out of range
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_GetTableRowColEntry(uint32_t row, uint32_t column, McodTableRowColEntryInfo_t *pEentryInfo)
{
    if ((row >= MAX_MCOD_TABLE_ROW) || (column >= MAX_MCOD_TABLE_COLUMN))
    {
        return cEcOutOfRange;
    }

    volatile McodTableRowColEntry_t* pTableEntryContext = GetMcodTalbeEntryAddress(row, column);

    pEentryInfo->firstLBA = pTableEntryContext->mcodTableEntryDw[1];
    pEentryInfo->firstLBA = (pEentryInfo->firstLBA << 32) | pTableEntryContext->mcodTableEntryDw[0];
    pEentryInfo->lastLBA = pTableEntryContext->mcodTableEntryDw[3];
    pEentryInfo->lastLBA = (pEentryInfo->lastLBA << 32) | pTableEntryContext->mcodTableEntryDw[2];
    pEentryInfo->seqNum.all = pTableEntryContext->mcodTableEntryDw[4];
    pEentryInfo->status.all = pTableEntryContext->mcodTableEntryDw5.all;

    return cEcNoError;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Backup Mcod Table
           restriction:
           the buffer size should be allocated MAX_MCOD_TABLE_SIZE(unit: DWORD)

    @param[in]  pDesAddr      Destination Address pointer

    @return     Error Code    cEcNoError: No Error
                              cEcInvalidParameter: The input pointer is null
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_BackUpTable(uint32_t *pDesAddr)
{
    volatile McodTableEntry_t *pTableAddr = (volatile McodTableEntry_t *)&rMcod.mcodTableRow0Col0Dw[0];
    McodTableEntry_t *pMcodTableEntry = (McodTableEntry_t *)pDesAddr;;

    if (pDesAddr == NULL)
    {
        return cEcInvalidParameter;
    }

    (*pMcodTableEntry) = (*pTableAddr);

    return cEcNoError;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Restore Mcod Table

    @param[in]  pStartAddr    Start Address pointer

    @return     Error Code    cEcNoError: No Error
                              cEcInvalidParameter: The input pointer is null
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_RestoreTable(uint32_t *pStartAddr)
{
    volatile McodTableEntry_t *pTableAddr = (volatile McodTableEntry_t *)&rMcod.mcodTableRow0Col0Dw[0];
    McodTableEntry_t *pMcodTableEntry = (McodTableEntry_t *)pStartAddr;

    if (pStartAddr == NULL)
    {
        return cEcInvalidParameter;
    }

    (*pTableAddr) = (*pMcodTableEntry);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the Mcod SQ current available entry size.

    @param[in]  pQueueMgr       Queue manager.

    @return                     0xFFFF:input pointer is null
                                others:The available entry Size,byte Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalMcod_GetSqAvailableSize(HalFwQueueMgr64B_t const* pQueueMgr)
{
    UT_CHECK_PTR_IS_NULL(pQueueMgr, INVAILD_MCOD_INPUT_PARAM);
    uint32_t rdPtr = pQueueMgr->queueMgr.sq.enPtrPost == 1? pQueueMgr->queueMgr.sq.ptrPost1.rdPtr : *(pQueueMgr->queueMgr.sq.noPtrPost.pHwRdPtr);
    uint32_t availableSize = 0;

    if (pQueueMgr->queueMgr.sq.fwWrPtr >= rdPtr)
    {
        availableSize = (pQueueMgr->queueMgr.sq.queueSize - pQueueMgr->queueMgr.sq.fwWrPtr) + rdPtr;
    }
    else
    {
        availableSize = rdPtr - pQueueMgr->queueMgr.sq.fwWrPtr;
    }

    return availableSize - sizeof(McodSqEntry_t);
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the MCOD CQ current available entry size.

    @param[in]  pQueueMgr       Queue manager.

    @return                     0xFFFF:input pointer is null
                                others:The available entry Size,byte Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalMcod_GetCqAvailableSize(HalFwQueueMgr64B_t const* pQueueMgr)
{
    UT_CHECK_PTR_IS_NULL(pQueueMgr, INVAILD_MCOD_INPUT_PARAM);
    uint32_t wrPtr = pQueueMgr->queueMgr.cq.enPtrPost == 1? pQueueMgr->queueMgr.cq.ptrPost1.wrPtr : *(pQueueMgr->queueMgr.cq.noPtrPost.pHwWrPtr);
    uint32_t availableSize = 0;

    if (pQueueMgr->queueMgr.cq.fwRdPtr > wrPtr)
    {
        availableSize = (pQueueMgr->queueMgr.cq.queueSize - pQueueMgr->queueMgr.cq.fwRdPtr) + wrPtr;
    }
    else
    {
        availableSize = wrPtr - pQueueMgr->queueMgr.cq.fwRdPtr;
    }

    return availableSize;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear MCOD table Ecc Status.

    @param[in] none

    @return    Error_t
                                 cEcNoError:success
                        cEcInvalidParameter:failure
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_ClearEccStatus(McodEccErrorType_t erroType)
{
    Error_t ret = cEcNoError;

    if(erroType == cMcodEccErrorTypeSbe)
    {
        rMcod.mcodConfig0.b.CLR_SBE = 1;
        rMcod.mcodConfig0.b.CLR_LSBE = 1;
    }
    else if(erroType == cMcodEccErrorTypeDbe)
    {
        rMcod.mcodConfig0.b.CLR_DBE = 1;
        rMcod.mcodConfig0.b.CLR_LDBE = 1;
    }
    else
    {
        ret = cEcInvalidParameter;
    }

    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief set ECC enable/disable the ECC of each entry during table searches.
    @param[in]  state
                      1:the ECC of each entry is enable during table searches
                      0:the ECC of each entry is disable during table searches
    @return     void
**/
//-----------------------------------------------------------------------------
void HalMcod_EnableEcc(bool enable)
{
    if(enable)
    {
        rMcod.mcodConfig0.b.DISABLE_ECC = 0;
    }
    else
    {
        rMcod.mcodConfig0.b.DISABLE_ECC = 1;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief set sbe(single bit error) threshold value.
    @param[in]  threshod : sbe interrupt will be triggered when sbe happened times over it.
    @return     Error_t
                                 cEcNoError:success
                        cEcInvalidParameter:failure
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_SetSbeIntrThreshold(uint16_t threshod)
{
    rMcod.mcodSbeIntrMask.b.MCOD_SBE_CNTR_INT = threshod;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable the specific interrupt type of the Mcod
    @param[in]  intrType  Interrupt type to be enable.
    @param[in]  clusterId clusterID.
    @param[in]  coreId    coreID.
    @param[in]  state     0:disable 1:enable
    @return     Error_t
                                 cEcNoError:success
                        cEcInvalidParameter:failure
**/
//----------------------------------------------------------------------------
Error_t HalMcod_EnableInterrupt(McodInterruptType_t intrType,ClusterId_t clusterId,CoreId_t coreId,bool state)
{
    Error_t ret = cEcNoError;
    uint32_t idx = 0;
    uint32_t bitMask = 0;
    volatile uint32_t * maskReg =NULL;

    if((intrType >= cNumberOfMcodInterruptType)
        ||(clusterId >= cNumberOfClusters)
        || (coreId >= cNumberOfCores))
    {
        return cEcInvalidParameter;
    }

    switch(intrType)
    {
        case cMcodInterruptTypeBusError:
            idx = GetBusErrorMaskIdx(clusterId,coreId);
            bitMask = BIT(idx);
            maskReg = (volatile uint32_t *)&rMcod.mcodBusIntrMask;
            break;

        case cMcodInterruptTypeSbe:
            idx = GetSbeDbeMaskIdx(clusterId,coreId);
            bitMask = BIT(idx);
            maskReg = (volatile uint32_t *)&rMcod.mcodSbeIntrMask;
            break;

        case cMcodInterruptTypeDbe:
            idx = GetSbeDbeMaskIdx(clusterId,coreId);
            bitMask = BIT(idx);
            maskReg = (volatile uint32_t *)&rMcod.mcodDbeIntrMask;
            break;

        case cMcodInterruptTypeUndreg:
            idx = GetUndregMaskIdx(clusterId,coreId);
            bitMask = BIT(idx);
            maskReg = (volatile uint32_t *)&rMcod.mcodBusIntrMask;
            break;

        default:
            ret = cEcInvalidParameter;
            break;
    }

    if(state)
    {
        //enable interrupt
        *maskReg &= ~bitMask;
    }
    else
    {
        //disable interrupt
        *maskReg |= bitMask;
    }

    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief  Get MCOD interrupt status.

    @param[in]  clusterId:clusterID.
    @param[in]  coreId:   coreID.

    @return     McodIntrStatusBitmap_t   the value of interrupt status for current core.
                McodIntrStatusBitmap_t[3:0],setting 1 means that event hanppend,0 means that event not happened.
                McodIntrStatusBitmap_t[32:4] reserved.
**/
//-----------------------------------------------------------------------------
McodIntrStatusBitmap_t HalMcod_GetInterruptStatus(ClusterId_t clusterId,CoreId_t coreId)
{
    McodIntrStatusBitmap_t intrBitmap;
    uint32_t status = rMcod.mcodIntrStatus.all;
    uint32_t idx = 0;

    intrBitmap.all = 0;

    //get bus error interrupt status
    idx = cMcodIntrStatIdxBusError;
    intrBitmap.b.intrBusErrorStatus = (BIT(idx) & status)>>idx;

    //get undreg interrupt status
    idx = GetIntrUndregIdx(clusterId,coreId);
    intrBitmap.b.intrUndregStatus = (BIT(idx) & status)>>idx;

    //get sbe interrupt status
    idx = cMcodIntrStatIdxSbe;
    intrBitmap.b.intrSbeStatus = (BIT(idx) & status)>>idx;

    //get dbe interrupt status
    idx = cMcodIntrStatIdxDbe;
    intrBitmap.b.intrDbeStatus = (BIT(idx) & status)>>idx;

   return intrBitmap;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear specific MCOD interrupt.
    @param[in]  intrType: Interrupt type to be clear.
    @param[in]  clusterId:clusterID.
    @param[in]  coreId:   coreID.
    @return     void
**/
//-----------------------------------------------------------------------------
void HalMcod_ClrInterruptStatus(McodInterruptType_t intrType,ClusterId_t clusterId,CoreId_t coreId)
{
    uint32_t idx = 0;

    switch(intrType)
    {
         case cMcodInterruptTypeBusError:
            idx = cMcodIntrStatIdxBusError;
            break;

        case cMcodInterruptTypeSbe:
            idx = cMcodIntrStatIdxSbe;
            break;

        case cMcodInterruptTypeDbe:
            idx = cMcodIntrStatIdxDbe;
            break;

        case cMcodInterruptTypeUndreg:
            idx = GetIntrUndregIdx(clusterId,coreId);
            break;

        default:
            return;
    }

    rMcod.mcodIntrClr.all = BIT(idx);
}

//-----------------------------------------------------------------------------
/**
    @brief set inject sbe/dbe error to be enable/disable.
    @param[in]  errorType       ecc error type
    @param[in]  sramDoutType    sram_dout type
    @param[in]  enable          true:enable inject error;fasle:disable inject error
    @return     Error_t
                                 cEcNoError:success
                        cEcInvalidParameter:failure
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_EnableInjectEccError(McodEccErrorType_t errorType,McodEccSramdout_t sramDoutType,bool enable)
{
    Error_t ret = cEcNoError;
    uint32_t value = 0;

    if((errorType > cMcodEccErrorTypeDbe)
        ||(sramDoutType > cMcodSramDout128))
    {
        return cEcInvalidParameter;
    }

    value = BIT(sramDoutType);

    if(errorType == cMcodEccErrorTypeSbe)
    {
        if(enable)
        {
            rMcod.mcodSbe.b.SBE_FLIP_EN |= value;
        }
        else
        {
            rMcod.mcodSbe.b.SBE_FLIP_EN &= ~value;
        }
    }
    else
    {
        if(enable)
        {
            rMcod.mcodDbe.b.DBE_FLIP_EN |= value;
        }
        else
        {
            rMcod.mcodDbe.b.DBE_FLIP_EN &= ~value;
        }
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief get sbe/dbe error information.
    @param[in]  errorInfo:   to be stored ecc sbe/dbe error information
    @return     Error_t
                                 cEcNoError:success
                        cEcInvalidParameter:failure
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_GetSbeInformation(McodSbeErrorInfo_t * errorInfo)
{
    if(errorInfo == NULL)
    {
        return cEcInvalidParameter;
    }

    memset(errorInfo,0,sizeof(McodSbeErrorInfo_t));
    return GetEccInformation(cMcodEccErrorTypeSbe,&errorInfo->hitInfo);
}

//-----------------------------------------------------------------------------
/**
    @brief get sbe/dbe error information.
    @param[in]  errorInfo:   to be stored ecc sbe/dbe error information
    @return     Error_t
                                 cEcNoError:success
                        cEcInvalidParameter:failure
**/
//-----------------------------------------------------------------------------
Error_t HalMcod_GetDbeInformation(McodDbeErrorInfo_t * errorInfo)
{
    if(errorInfo == NULL)
    {
        return cEcInvalidParameter;
    }

    memset(errorInfo,0,sizeof(McodDbeErrorInfo_t));
    errorInfo->mpCol = rMcod.mcodTableAddress.b.MP_COL;
    errorInfo->mpWord = rMcod.mcodTableAddress.b.MP_WORD;
    errorInfo->rawData = rMcod.mcodTableDataData;
    return GetEccInformation(cMcodEccErrorTypeDbe,&errorInfo->hitInfo);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Abort Mcod Sq entries.

    @param[in]  pQueueMgr               Queue manager.
    @param[in]  reqSize                 Numbers of size to be aborted. (bytes)

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalMcod_AbortSqEntries(HalFwQueueMgr64B_t* pQueueMgr, uint32_t reqSize)
{
    if (pQueueMgr->queueMgr.sq.fwWrPtr < reqSize)
    {
        pQueueMgr->queueMgr.sq.fwWrPtr = pQueueMgr->queueMgr.sq.queueSize - (reqSize - pQueueMgr->queueMgr.sq.fwWrPtr);
    }
    else
    {
        pQueueMgr->queueMgr.sq.fwWrPtr -= reqSize;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set Mcod debug qulaifier value. (debug purpose)

    @param[in]  value               The value set for Mcod debug qulaifier. The range is between 0 to 15.

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalMcod_SetDebugQualifier(uint32_t value)
{
    rMcod.mcodTableAddress.b.DEBUG_QUALIFIER = value;
}

//-----------------------------------------------------------------------------
/**
    @brief MCOD get queue context base address per queue.

    @param[in]  queueId              Queue index

    @return     McodQueue_t*      Register base address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static volatile McodQueue_t* GetQueueContextAddress(McodQueueId_t queueId)
{
    volatile McodQueue_t* pQueueContext = NULL;
    uint32_t baseAddr = (uint32_t)&rMcod.mcodQ0SqCfg;

    if (queueId < cMcodQueueIdEnd)
    {
        pQueueContext = (volatile McodQueue_t*)(baseAddr + queueId * 128);
    }

    return pQueueContext;
}

//-----------------------------------------------------------------------------
/**
    @brief MCOD get table entry base address per row and column.

    @param[in]  row                          row index
    @param[in]  column                       column index

    @return     McodTableRowColEntry_t*      Register base address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static volatile McodTableRowColEntry_t* GetMcodTalbeEntryAddress(uint32_t row, uint32_t column)
{
    volatile McodTableRowColEntry_t* pTableEntryContext = NULL;

    pTableEntryContext = (volatile McodTableRowColEntry_t*)((uint32_t)(&rMcod.mcodTableRow0Col0Dw[0]) + row * 256 + column * 32);

    return pTableEntryContext;
}

//-----------------------------------------------------------------------------
/**
    @brief  Mcod convert SQ or CQ queue size.

    @param[in]  size        Queue size in byte

    @return     uint32_t    Queue size for register
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint32_t ConvertQueueSize(McodQueueSize_t size)
{
    return size == 40 ? 0:
            size == 60 ? 1:
            size == 120 ? 2:
            size == 240 ? 3:
            size == 500 ? 4:
            size == 1000 ? 5: 0xFF;
}

//-----------------------------------------------------------------------------
/**
    @brief get sbe/dbe error information.
    @param[in]  errorType:   ecc sbe/dbe type
    @param[in]  errorInfo:   to be stored ecc sbe/dbe error information
    @return     Error_t
                                 cEcNoError:success
                        cEcInvalidParameter:failure
**/
//-----------------------------------------------------------------------------
static Error_t GetEccInformation(McodEccErrorType_t errorType,McodEccErrorHitInfo_t * errorInfo)
{
    if(errorType == cMcodEccErrorTypeSbe)
    {
        errorInfo->lhit0 = rMcod.mcodSbeLhit.b.SBE_LHIT_0;
        errorInfo->lhit1 = rMcod.mcodSbeLhit.b.SBE_LHIT_1;
        errorInfo->lhit2 = rMcod.mcodSbeLhit.b.SBE_LHIT_2;

        errorInfo->hit0 = rMcod.mcodSbe.b.SBE_HIT_0;
        errorInfo->hit1 = rMcod.mcodSbe.b.SBE_HIT_1;
        errorInfo->hit2 = rMcod.mcodSbe.b.SBE_HIT_2;

        errorInfo->count = rMcod.mcodDbeSbeCnt.b.SBE_CNTR;
    }
    else
    {
        errorInfo->lhit0 = rMcod.mcodDbeLhit.b.DBE_LHIT_0;
        errorInfo->lhit1 = rMcod.mcodDbeLhit.b.DBE_LHIT_1;
        errorInfo->lhit2 = rMcod.mcodDbeLhit.b.DBE_LHIT_2;

        errorInfo->hit0 = rMcod.mcodDbe.b.DBE_HIT_0;
        errorInfo->hit1 = rMcod.mcodDbe.b.DBE_HIT_1;
        errorInfo->hit2 = rMcod.mcodDbe.b.DBE_HIT_2;

        errorInfo->count = rMcod.mcodDbeSbeCnt.b.DBE_CNTR;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
 *  get ipcc undreg interrupt bit index in interrupt status register by coreId.
 *
    @param[in]  clusterId:clusterID.
    @param[in]  coreId:   coreID.
 *
 *  @return             IpccInterruptSource_t
 */
//-----------------------------------------------------------------------------
static uint32_t GetIntrUndregIdx(ClusterId_t clusterId,CoreId_t coreId)
{
    const uint32_t intrIdx[] =
    {
        cMcodIntrStatUndregIdxC0C0,cMcodIntrStatUndregIdxC0C1,cMcodIntrStatUndregIdxC0C2,cMcodIntrStatUndregIdxC0C3,//Cluster 0 core0~3
        cMcodIntrStatUndregIdxC1C0,cMcodIntrStatUndregIdxC1C1,cMcodIntrStatUndregIdxC1C2,cMcodIntrStatUndregIdxC1C3,//Cluster 1 core0~3
        cMcodIntrStatUndregIdxC2C0,cMcodIntrStatUndregIdxC2C1                                                       //Cluster 2 core0~1
    };
    uint32_t idx = coreId + clusterId * cNumberOfCores;

    if(idx >= (sizeof(intrIdx)/sizeof(uint32_t)))
    {
        return intrIdx[0];
    }
    return intrIdx[idx];
}

//-----------------------------------------------------------------------------
/**
 *  get mcod sbe/dbe mask bit index by coreId.
 *
    @param[in]  clusterId:clusterID.
    @param[in]  coreId:   coreID.
 *
 *  @return             uint32_t
 */
//-----------------------------------------------------------------------------
static uint32_t GetSbeDbeMaskIdx(ClusterId_t clusterId,CoreId_t coreId)
{
    const uint32_t intrMaskIdx[] =
    {
        cMcodSbeDbeMaskIdxC0C0,cMcodSbeDbeMaskIdxC0C1,cMcodSbeDbeMaskIdxC0C2,cMcodSbeDbeMaskIdxC0C3,//Cluster 0 core0~3
        cMcodSbeDbeMaskIdxC1C0,cMcodSbeDbeMaskIdxC1C1,cMcodSbeDbeMaskIdxC1C2,cMcodSbeDbeMaskIdxC1C3,//Cluster 1 core0~3
        cMcodSbeDbeMaskIdxC2C0,cMcodSbeDbeMaskIdxC2C1                                               //Cluster 2 core0~1
    };
    uint32_t idx = coreId + clusterId * cNumberOfCores;

    if(idx >= (sizeof(intrMaskIdx)/sizeof(uint32_t)))
    {
        return intrMaskIdx[0];
    }
    return intrMaskIdx[idx];
}

//-----------------------------------------------------------------------------
/**
 *  get mcod bus error mask bit index by coreId.
 *
    @param[in]  clusterId:clusterID.
    @param[in]  coreId:   coreID.
 *
 *  @return             IpccInterruptSource_t
 */
//-----------------------------------------------------------------------------
static uint32_t GetBusErrorMaskIdx(ClusterId_t clusterId,CoreId_t coreId)
{
    const uint32_t intrMaskIdx[] =
    {
        cMcodBusErrorMaskIdxC0C0,cMcodBusErrorMaskIdxC0C1,cMcodBusErrorMaskIdxC0C2,cMcodBusErrorMaskIdxC0C3,//Cluster 0 core0~3
        cMcodBusErrorMaskIdxC1C0,cMcodBusErrorMaskIdxC1C1,cMcodBusErrorMaskIdxC1C2,cMcodBusErrorMaskIdxC1C3,//Cluster 1 core0~3
        cMcodBusErrorMaskIdxC2C0,cMcodBusErrorMaskIdxC2C1                                                   //Cluster 2 core0~1
    };
    uint32_t idx = coreId + clusterId * cNumberOfCores;

    if(idx >= (sizeof(intrMaskIdx)/sizeof(uint32_t)))
    {
        return intrMaskIdx[0];
    }
    return intrMaskIdx[idx];
}

//-----------------------------------------------------------------------------
/**
 *  get mcod undreg mask bit index by coreId.
 *
    @param[in]  clusterId:clusterID.
    @param[in]  coreId:   coreID.
 *
 *  @return             IpccInterruptSource_t
 */
//-----------------------------------------------------------------------------
static uint32_t GetUndregMaskIdx(ClusterId_t clusterId,CoreId_t coreId)
{
    const uint32_t intrMaskIdx[] =
    {
        cMcodUndregMaskIdxC0C0,cMcodUndregMaskIdxC0C1,cMcodUndregMaskIdxC0C2,cMcodUndregMaskIdxC0C3,//Cluster 0 core0~3
        cMcodUndregMaskIdxC1C0,cMcodUndregMaskIdxC1C1,cMcodUndregMaskIdxC1C2,cMcodUndregMaskIdxC0C3,//Cluster 1 core0~3
        cMcodUndregMaskIdxC2C0,cMcodUndregMaskIdxC2C1                                               //Cluster 2 core0~1
    };
    uint32_t idx = coreId + clusterId * cNumberOfCores;

    if(idx >= (sizeof(intrMaskIdx)/sizeof(uint32_t)))
    {
        return intrMaskIdx[0];
    }
    return intrMaskIdx[idx];
}
