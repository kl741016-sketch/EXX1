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
* @file HalIpcc.c
*
* Inter-processor communication APIs.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_ITCM
#include "RegIpcc.h"
#include "HalIpcc.h"

#include "Debug.h"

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
#define CHECK_ENTRY_SIZE(size, align, returnVal)        do\
{                                                         \
    if (!TEST_ALIGNED((size), (align)))                   \
    {                                                     \
        return (returnVal);                               \
    }                                                     \
} while(0)

/// Check input pointer whether null or not
#define CHECK_PTR_NOT_NULL(ptr, returnVal)              do\
{                                                         \
    if ((ptr) == NULL)                                    \
    {                                                     \
        return (returnVal);                               \
    }                                                     \
} while(0)
#else
#define CHECK_ENTRY_SIZE(size, align, returnVal)
#define CHECK_PTR_NOT_NULL(ptr, returnVal)
#endif
/// ipcc interrupt status bit index
typedef enum
{
    cIpccIntrStatIdxCompltC2C0    = 0,
    cIpccIntrStatIdxCompltC2C1,
    cIpccIntrStatIdxCompltRsv0,
    cIpccIntrStatIdxCompltRsv1,
    cIpccIntrStatIdxCompltC0C0,
    cIpccIntrStatIdxCompltC0C1,
    cIpccIntrStatIdxCompltC0C2,
    cIpccIntrStatIdxCompltC0C3,
    cIpccIntrStatIdxCompltC1C0,
    cIpccIntrStatIdxCompltC1C1,
    cIpccIntrStatIdxCompltC1C2,
    cIpccIntrStatIdxCompltC1C3,

    cIpccIntrStatIdxBusError,
    cIpccIntrStatIdxRsv3,

    cIpccIntrStatUndregIdxC0C0,
    cIpccIntrStatUndregIdxC0C1,
    cIpccIntrStatUndregIdxC0C2,
    cIpccIntrStatUndregIdxC0C3,
    cIpccIntrStatUndregIdxC1C0,
    cIpccIntrStatUndregIdxC1C1,
    cIpccIntrStatUndregIdxC1C2,
    cIpccIntrStatUndregIdxC1C3,
    cIpccIntrStatUndregIdxC2C0,
    cIpccIntrStatUndregIdxC2C1,

    cIpccIntrStatIdxAcpDma0C2C0,
    cIpccIntrStatIdxAcpDma1C2C0,
    cIpccIntrStatIdxAcpDma0C2C1,
    cIpccIntrStatIdxAcpDma1C2C1,

    cIpccIntrStatIdxSbe,
    cIpccIntrStatIdxDbe,
}IpccIntrStatIdxType_t;

/// ipcc sbe/dbe interrupt mask bit index
typedef enum
{
    cIpccSbeDbeMaskIdxC2C0 = 0,
    cIpccSbeDbeMaskIdxC2C1,
    cIpccSbeDbeMaskIdxRsv0,
    cIpccSbeDbeMaskIdxRsv1,
    cIpccSbeDbeMaskIdxC0C0,
    cIpccSbeDbeMaskIdxC0C1,
    cIpccSbeDbeMaskIdxC0C2,
    cIpccSbeDbeMaskIdxC0C3,
    cIpccSbeDbeMaskIdxC1C0,
    cIpccSbeDbeMaskIdxC1C1,
    cIpccSbeDbeMaskIdxC1C2,
    cIpccSbeDbeMaskIdxC1C3,
}IpccSbeDbeMaskIdxType_t;

/// ipcc bus error/undreg interrupt mask bit index
typedef enum
{
    cIpccBusErrorMaskIdxC2C0 = 0,
    cIpccBusErrorMaskIdxC2C1,
    cIpccBusErrorMaskIdxRsv0,
    cIpccBusErrorMaskIdxRsv1,
    cIpccBusErrorMaskIdxC0C0,
    cIpccBusErrorMaskIdxC0C1,
    cIpccBusErrorMaskIdxC0C2,
    cIpccBusErrorMaskIdxC0C3,
    cIpccBusErrorMaskIdxC1C0,
    cIpccBusErrorMaskIdxC1C1,
    cIpccBusErrorMaskIdxC1C2,
    cIpccBusErrorMaskIdxC1C3,

    cIpccUndregMaskIdxC2C0,
    cIpccUndregMaskIdxC2C1,
    cIpccUndregMaskIdxRsv2,
    cIpccUndregMaskIdxRsv3,
    cIpccUndregMaskIdxC0C0,
    cIpccUndregMaskIdxC0C1,
    cIpccUndregMaskIdxC0C2,
    cIpccUndregMaskIdxC0C3,
    cIpccUndregMaskIdxC1C0,
    cIpccUndregMaskIdxC1C1,
    cIpccUndregMaskIdxC1C2,
    cIpccUndregMaskIdxC1C3,
}IpccBusErrorUndregMaskIdxType_t;

/// ipcc complt interrupt mask bit index
typedef enum
{
    cIpccCompltMaskIdxC2C0 = 0,
    cIpccCompltMaskIdxC2C1,
    cIpccCompltMaskIdxRsv0,
    cIpccCompltMaskIdxRsv1,
    cIpccCompltMaskIdxC0C0,
    cIpccCompltMaskIdxC0C1,
    cIpccCompltMaskIdxC0C2,
    cIpccCompltMaskIdxC0C3,
    cIpccCompltMaskIdxC1C0,
    cIpccCompltMaskIdxC1C1,
    cIpccCompltMaskIdxC1C2,
    cIpccCompltMaskIdxC1C3,
}IpccCompltMaskIdxType_t;

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
///  @brief offset 0x00 SQ Configuration
// typedef union
// {
//     uint32_t all;                               ///< All bits.
//     struct
//     {
//         uint32_t POINTER_POSTING_ENABLE : 1;    ///<BIT [0] Pointer Posting Enable
//         uint32_t RSVD                   :31;    ///<BIT [31:1] Reserved
//     } b;
// } IpcSqCfg_t;

///  @brief offset 0x04 SQ Control
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t RESET          : 1;        ///<BIT [0] Reset
//         uint32_t RSVD           :31;        ///<BIT [31:1] Reserved
//     } b;
// } IpcSqCtrl_t;

///  @brief offset 0x08 SQ Status
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t EMPTY          : 1;        ///<BIT [0] Empty
//         uint32_t FULL           : 1;        ///<BIT [1] Full
//         uint32_t RSVD           :30;        ///<BIT [31:2] Reserved
//     } b;
// } IpcSqStatus_t;

///  @brief offset 0x0C SQ Base Address
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t BASE_ADDR      : 18;       ///<BIT [17:0] SQ Base Address
//         uint32_t LOCATION       : 4;        ///<BIT [21:18] SQ Location
//         uint32_t RSVD           :10;        ///<BIT [31:22] Reserved
//     } b;
// } IpcSqBaseAddr_t;

///  @brief offset 0x10 SQ Size
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t SIZE           : 3;        ///<BIT [2:0] Size
//         uint32_t RSVD           :29;        ///<BIT [31:3] Reserved
//     } b;
// } IpcSqSize_t;

///  @brief offset 0x14 SQ Write Pointer
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t WR_PTR         :10;        ///<BIT [9:0] SQ Write Pointer
//         uint32_t RSVD           :22;        ///<BIT [31:10] Reserved
//     } b;
// } IpcSqWrPtr_t;

///  @brief offset 0x18 SQ Read Pointer
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t RD_PTR         :10;        ///<BIT [9:0] SQ Read Pointer
//         uint32_t RSVD           :22;        ///<BIT [31:10] Reserved
//     } b;
// } IpcSqRdPtr_t;

/// @brief offset 0x1C SQ CMD Complete Interrupt Enable
// typedef union
// {
//     uint32_t all;///< All bits.
//     struct
//     {
//         uint32_t CMDCOMPLT_INT_EN         :1;      ///<BIT [0] SQ_CMDCOMPLT_INT_EN
//         uint32_t CMDCOMPLT_INT_EN_RSVD    :31;     ///<BIT [31:1] SQ_CMDCOMPLT_INT_EN_RSVD
//     } b;
// } IpcSqCmdCompltIntEn_t;

/// @brief IPCC Producer Queue attribute
// typedef struct IpcSq_t
// {
//     IpcSqCfg_t sqCfg;
//     IpcSqCtrl_t sqCtrl;
//     IpcSqStatus_t sqStatus;
//
//     IpcSqBaseAddr_t sqBaseAddr;
//     IpcSqSize_t sqSize;
//     IpcSqWrPtr_t sqWrPtr;
//     IpcSqRdPtr_t sqRdPtr;
//     IpcSqCmdCompltIntEn_t sqCmdCompltIntEn;
//     uint32_t rsvd;
// } IpcSq_t;

///  @brief offset 0x24 CQ Configuration
// typedef union
// {
//     uint32_t all;                               ///< All bits.
//     struct
//     {
//         uint32_t POINTER_POSTING_ENABLE : 1;    ///<BIT [0] Pointer Posting Enable
//         uint32_t RSVD                   :31;    ///<BIT [31:1] Reserved
//     } b;
// } IpcCqCfg_t;

///  @brief offset 0x28 CQ Control
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t RESET          : 1;        ///<BIT [0] Reset
//         uint32_t RSVD           :31;        ///<BIT [31:1] Reserved
//     } b;
// } IpcCqCtrl_t;

///  @brief offset 0x2C CQ Status
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t EMPTY          : 1;        ///<BIT [0] Empty
//         uint32_t FULL           : 1;        ///<BIT [1] Full
//         uint32_t RSVD           :30;        ///<BIT [31:2] Reserved
//     } b;
// } IpcCqStatus_t;

///  @brief offset 0x30 CQ Base Address
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t BASE_ADDR      : 18;       ///<BIT [17:0] SQ Base Address
//         uint32_t LOCATION       : 4;        ///<BIT [21:18] SQ Location
//         uint32_t RSVD           :10;        ///<BIT [31:22] Reserved
//     } b;
// } IpcCqBaseAddr_t;

///  @brief offset 0x34 CQ Size
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t SIZE           : 3;        ///<BIT [2:0] Size
//         uint32_t RSVD           :29;        ///<BIT [31:3] Reserved
//     } b;
// } IpcCqSize_t;

///  @brief offset 0x38 CQ Write Pointer
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t WR_PTR         :10;        ///<BIT [9:0] SQ Write Pointer
//         uint32_t RSVD           :22;        ///<BIT [31:10] Reserved
//     } b;
// } IpcCqWrPtr_t;

///  @brief offset 0x3C CQ Read Pointer
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t RD_PTR         :10;        ///<BIT [9:0] SQ Read Pointer
//         uint32_t RSVD           :22;        ///<BIT [31:10] Reserved
//     } b;
// } IpcCqRdPtr_t;

/// @brief offset 0x40 CQ CMD Complete Interrupt Enable
// typedef union
// {
//     uint32_t all;///< All bits.
//     struct
//     {
//         uint32_t CMDCOMPLT_INT_EN         :1;      ///<BIT [0] CQ_CMDCOMPLT_INT_EN
//         uint32_t CMDCOMPLT_INT_EN_RSVD    :31;     ///<BIT [31:1] CQ_CMDCOMPLT_INT_EN_RSVD
//     } b;
// } IpcCqCmdCompltIntEn_t;

/// @brief IPCC Consumer Queue attribute
// typedef struct IpcCq_t
// {
//     IpcCqCfg_t cqCfg;
//     IpcCqCtrl_t cqCtrl;
//     IpcCqStatus_t cqStatus;
//
//     IpcCqBaseAddr_t cqBaseAddr;
//     IpcCqSize_t cqSize;
//     IpcCqWrPtr_t cqWrPtr;
//     IpcCqRdPtr_t cqRdPtr;
//     IpcCqCmdCompltIntEn_t cqCmdCompltIntEn;
//     uint32_t rsvd;
// } IpcCq_t;

///  @brief offset 0x48 MQ Base Address
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t BASE_ADDR      :18;        ///<BIT [17:0] SQ Base Address
//         uint32_t LOCATION       : 4;        ///<BIT [21:18] SQ Location
//         uint32_t RSVD           :10;        ///<BIT [31:22] Reserved
//     } b;
// } IpcMqBaseAddr_t;

///  @brief offset 0x4C MQ Size
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t SIZE           : 3;        ///<BIT [2:0] Size
//         uint32_t RSVD           :29;        ///<BIT [31:3] Reserved
//     } b;
// } IpcMqSize_t;

///  @brief offset 0x50 MQ Write Pointer
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t WR_PTR         :12;        ///<BIT [11:0] MQ Write Pointer
//         uint32_t RSVD           :20;        ///<BIT [31:12] Reserved
//     } b;
// } IpcMqWrPtr_t;

///  @brief offset 0x54 MQ Read Pointer
// typedef union
// {
//     uint32_t all;                           ///< All bits.
//     struct
//     {
//         uint32_t RD_PTR         :12;        ///<BIT [11:0] MQ Read Pointer
//         uint32_t RSVD           :20;        ///<BIT [31:12] Reserved
//     } b;
// } IpcMqRdPtr_t;

/// @brief IPCC Memory Queue attribute
// typedef struct IpcMq_t
// {
//     IpcMqBaseAddr_t mqBaseAddr;
//     IpcMqSize_t mqSize;
//     IpcMqWrPtr_t mqWrPtr;
//     IpcMqRdPtr_t mqRdPtr;
// } IpcMq_t;

/// @brief IPCC queue context table information
// typedef struct IpccQueue_t
// {
//     IpcSq_t sq;
//     IpcCq_t cq;
//     IpcMq_t mq;
// } IpccQueue_t;

/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/
ATTR_ALWAYS_INLINE static volatile IpccQueue_t* GetQueueContextAddress(uint32_t queueId);
ATTR_ALWAYS_INLINE static uint32_t ConvertQueueSize(uint32_t size);
ATTR_ALWAYS_INLINE static uint32_t ConvertMemQueueSize(uint32_t size);
static void DumpMemU32PerLine4Dw(IpccPrintf_t printf, uint32_t address, uint32_t dumpByteSize);
static uint32_t GetIntrCompltIdx(ClusterId_t clusterId,CoreId_t coreId);
static uint32_t GetIntrUndregIdx(ClusterId_t clusterId,CoreId_t coreId);
static uint32_t GetSbeDbeMaskIdx(ClusterId_t clusterId,CoreId_t coreId);
static uint32_t GetBusErrorMaskIdx(ClusterId_t clusterId,CoreId_t coreId);
static uint32_t GetUndregMaskIdx(ClusterId_t clusterId,CoreId_t coreId);
static uint32_t GetCompltMaskIdx(ClusterId_t clusterId,CoreId_t coreId);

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
    @brief Reset IPCC engine, firmware need to call to poll reset completed.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIpcc_Reset(void)
{
    rIpcc.ipccMeminf.b.MC_IPCC_RESET = 1;       //auto-clear
}

//-----------------------------------------------------------------------------
/**
    @brief check if reset completed.

    @param[in]  void

    @return     bool                true: completed
                                    false: in progress
**/
//-----------------------------------------------------------------------------
bool HalIpcc_IsResetCompleted(void)
{
    return (rIpcc.ipccCtrl.b.SRAM_INIT_DONE == 1);
}

//-----------------------------------------------------------------------------
/**
    @brief Clear engine assignment, then IPCC not work on the specified core, before assign engine to the core, recommend to clear the default assignment.

    @param[in]  clusterId           cluster ID
    @param[in]  coreId              core ID within cluster

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIpcc_ClearEngineAssignment(ClusterId_t clusterId, CoreId_t coreId)
{
    volatile IpccDef0EngAsil_t* pEngineAssign = NULL;
    uint32_t addr = 0;

    if (clusterId == cCluster2)
    {
        addr = (uint32_t)&rIpcc.ipccDef0EngAsil;
        pEngineAssign = (volatile IpccDef0EngAsil_t*)(addr + coreId * 8);
    }
    else
    {
        addr = (uint32_t)&rIpcc.ipccDef2EngAsil;
        pEngineAssign = (volatile IpccDef0EngAsil_t*)(addr + (clusterId * 32) + (coreId * 8));
    }
    pEngineAssign->b.IPCC_DEF0_ENG_ASIL = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear IPCC interrupt.

    @param[in]  clusterId           cluster ID
    @param[in]  coreId              core ID within cluster
    @param[in]  irqType             irqType

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIpcc_ClearIrq(ClusterId_t clusterId, CoreId_t coreId, IpccIrqType_t irqType)
{
    switch (irqType)
    {
        case IPCC_IRQ_CMDCOMPTLT:
            rIpcc.ipccIntrClr.b.IPCC_INTR_CLR |= ((clusterId == 2) ? (1 << coreId) : (1 << (((clusterId + 1) * 4) + coreId)));
            break;
        case IPCC_IRQ_BUS_ERR:
            //TODO: IPCC_IRQ_BUS_ERR
            ASSERT(FALSE);
            break;
        case IPCC_IRQ_PARITY_INTR:
            //TODO: IPCC_IRQ_BUS_ERR
            ASSERT(FALSE);
            break;
        case IPCC_IRQ_UNDRED:
            //TODO: IPCC_IRQ_BUS_ERR
            ASSERT(FALSE);
            break;
        default:
            ASSERT(FALSE);
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Assign IPCC engines to Core, totally have 28 engines.

    @param[in]  clusterId           cluster ID
    @param[in]  coreId              core ID within cluster
    @param[in]  engineId            engine ID 0~27

    @return     Error Code          cEcNoError: No error
                                    cEcOutOfRange: engine ID exceed 27
**/
//-----------------------------------------------------------------------------
Error_t HalIpcc_AssignEngine(ClusterId_t clusterId, CoreId_t coreId, uint32_t engineId)
{
    if (engineId >= IPCC_ENGINE_NUM)
    {
        return cEcOutOfRange;
    }

    volatile IpccDef0EngAsil_t* pEngineAssign = NULL;
    uint32_t addr = 0;

    if (clusterId == cCluster2)
    {
        addr = (uint32_t)&rIpcc.ipccDef0EngAsil;
        pEngineAssign = (volatile IpccDef0EngAsil_t*)(addr +  coreId * 8);
    }
    else
    {
        addr = (uint32_t)&rIpcc.ipccDef2EngAsil;
        pEngineAssign = (volatile IpccDef0EngAsil_t*)(addr + (clusterId * 32) + (coreId * 8));
    }
    pEngineAssign->b.IPCC_DEF0_ENG_ASIL |= BIT(engineId);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  IPCC configure the Queue (SQ/CQ/MQ).

    @param[in]  qInfo       Queue information including queue id, size, etc.
    @param[in]  pQueueMgr   FW queue manager which has queue header and queue buffer.

    @return     Error_t  returns a error code.
                            cEcNoError            : No Error
                            cEcOutOfRange         : entryCount(qid) is out of range
                            cEcQueueInvalidSize   : qSize is not supported
                            cEcQueueInvalidLocation    : qLoc  is unsupported
                            cEcNotAligned         : queueBase or pQueueMgr is DW unaligned
                            cEcQueueEntrySizeNotAligned: Queuesize % Entrysize !=0
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalIpcc_InitQueue(IpccQueueInfo_t qInfo, HalFwQueueMgr64B_t* pQueueMgr)
{
    if (qInfo.qId >= cIpccInvalidQueueIndex || (qInfo.qType == cIpccMemoryQueue && qInfo.qId >= cIpccQueueIndexDirectOnly))
    {
        return cEcOutOfRange;
    }

    if (pQueueMgr == NULL || ((uint32_t)pQueueMgr & 0x3) != 0)
    {
        return cEcNotAligned;
    }

    if ((qInfo.qType < cIpccMemoryQueue && qInfo.qLoc > cQueueLocationM7core1)
        || (qInfo.qType == cIpccMemoryQueue && qInfo.qLoc > cQueueLocationDdrWindow3))
    {
        return cEcQueueInvalidLocation;
    }

    if (qInfo.qType < cIpccMemoryQueue && ConvertQueueSize(qInfo.qSize) == 0xFF)
    {
        return cEcQueueInvalidSize;
    }

    if ((qInfo.qSize % qInfo.entrySize != 0) || !(TEST_ALIGNED((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) - 8, 64)))
    {
        return cEcQueueEntrySizeNotAligned;
    }

    /// Get the IPCC queue context base address.
    volatile IpccQueue_t* pQueueContext = GetQueueContextAddress(qInfo.qId);

    switch (qInfo.qType)
    {
        case cIpccProducerQueue:
            pQueueContext->sq.sqRdPtr.b.RD_PTR = 0;

            /// Set up IPCC hardware SQ.
            pQueueContext->sq.sqWrPtr.b.WR_PTR = 0;
            pQueueContext->sq.sqBaseAddr.b.LOCATION = qInfo.qLoc;
            pQueueContext->sq.sqSize.b.SIZE = ConvertQueueSize(qInfo.qSize);
            pQueueContext->sq.sqBaseAddr.b.BASE_ADDR = (uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) - 8; //include read/write pointer posted
            pQueueContext->sq.sqCfg.b.POINTER_POSTING_ENABLE = qInfo.ptrPostEn;
            pQueueContext->sq.sqCmdCompltIntEn.b.CMDCOMPLT_INT_EN = qInfo.qIrqEnable;

            /// Set up IPCC FW QMGR.
            pQueueMgr->queueMgr.sq.sig = HAL_QUEUE_SIG;
            pQueueMgr->queueMgr.sq.queueSize = qInfo.qSize;
            pQueueMgr->queueMgr.sq.enPtrPost = qInfo.ptrPostEn;
            pQueueMgr->queueMgr.sq.fwWrPtr = pQueueContext->sq.sqWrPtr.b.WR_PTR;
            pQueueMgr->queueMgr.sq.hwWrPtr = pQueueContext->sq.sqWrPtr.b.WR_PTR;
            pQueueMgr->queueMgr.sq.pHwWrPtr = (volatile uint32_t*)&pQueueContext->sq.sqWrPtr;
            pQueueMgr->queueMgr.sq.queueSizeMask = qInfo.qSize - 1;
            if (qInfo.ptrPostEn == 0)
            {
                pQueueMgr->queueMgr.sq.noPtrPost.pHwRdPtr = (volatile uint32_t*)&pQueueContext->sq.sqRdPtr;
            }
            else
            {
                pQueueMgr->queueMgr.sq.ptrPost1.rdPtr = pQueueContext->sq.sqRdPtr.b.RD_PTR;
                pQueueMgr->queueMgr.sq.ptrPost1.wrPtr = pQueueContext->sq.sqWrPtr.b.WR_PTR;
            }
            break;

        case cIpccConsumerQueue:
            pQueueContext->cq.cqWrPtr.b.WR_PTR = 0;

            /// Set up IPCC hardware CQ.
            pQueueContext->cq.cqRdPtr.b.RD_PTR = 0;
            pQueueContext->cq.cqBaseAddr.b.LOCATION = qInfo.qLoc;
            pQueueContext->cq.cqSize.b.SIZE = ConvertQueueSize(qInfo.qSize);
            pQueueContext->cq.cqBaseAddr.b.BASE_ADDR = (uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) - 8;
            pQueueContext->cq.cqCfg.b.POINTER_POSTING_ENABLE = qInfo.ptrPostEn;
            pQueueContext->cq.cqCmdCompltIntEn.b.CMDCOMPLT_INT_EN = qInfo.qIrqEnable;

            /// Set up IPCC FW QMGR.
            pQueueMgr->queueMgr.cq.sig = HAL_QUEUE_SIG;
            pQueueMgr->queueMgr.cq.queueSize = qInfo.qSize;
            pQueueMgr->queueMgr.cq.enPtrPost = qInfo.ptrPostEn;
            pQueueMgr->queueMgr.cq.fwRdPtr = pQueueContext->cq.cqRdPtr.b.RD_PTR;
            pQueueMgr->queueMgr.cq.hwRdPtr = pQueueContext->cq.cqRdPtr.b.RD_PTR;
            pQueueMgr->queueMgr.cq.queueSizeMask = qInfo.qSize - 1;
            pQueueMgr->queueMgr.cq.pHwRdPtr = (volatile uint32_t*)&pQueueContext->cq.cqRdPtr;
            if (qInfo.ptrPostEn == 0)
            {
                pQueueMgr->queueMgr.cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)&pQueueContext->cq.cqWrPtr;
            }
            else
            {
                pQueueMgr->queueMgr.cq.ptrPost1.rdPtr = pQueueContext->cq.cqRdPtr.b.RD_PTR;
                pQueueMgr->queueMgr.cq.ptrPost1.wrPtr = pQueueContext->cq.cqWrPtr.b.WR_PTR;
            }
            break;

        case cIpccMemoryQueue:
            /// Set up IPCC hardware MQ.
            pQueueContext->mq.mqBaseAddr.b.LOCATION = qInfo.qLoc;
            pQueueContext->mq.mqBaseAddr.b.BASE_ADDR = (uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t);
            pQueueContext->mq.mqSize.b.SIZE = ConvertMemQueueSize(qInfo.qSize);
            pQueueContext->mq.mqWrPtr.b.WR_PTR = 0;
            pQueueContext->mq.mqRdPtr.b.RD_PTR = 0;
            break;

        default:
            return cEcError;
            break;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief IPCC Enable/Disable. Before firmware enable IPCC, firmware have to
           set up all allocated producer and consumer queue context.

    @param[in]  enable   True or false

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIpcc_Enable(bool enable)
{
    /// Start or stop IPCC.
    if(enable)
    {
        rIpcc.ipccCtrl.b.IPCC_STOP = 0;
        rIpcc.ipccCtrl.b.IPCC_ENABLE = 1;
    }
    else
    {
        rIpcc.ipccCtrl.b.IPCC_ENABLE = 0;
        rIpcc.ipccCtrl.b.IPCC_STOP = 1;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief IPCC Enable/Disable. Before firmware enable IPCC, firmware have to
           set up all allocated producer and consumer queue context.

    @param[in]  void

    @return     bool    TRUE: IPCC is enabled
                        FALSE: IPCC is disabled
**/
//-----------------------------------------------------------------------------
bool HalIpcc_IsEnabled(void)
{
    if ((1 == rIpcc.ipccCtrl.b.IPCC_ENABLE) && (0 == rIpcc.ipccCtrl.b.IPCC_STOP))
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
    @brief IPCC IRQ Enable/Disable.

    @param[in]  clusterId           cluster ID
    @param[in]  coreId              core ID within cluster
    @param[in]  irqType             irqType

    @return     void
**/
//-----------------------------------------------------------------------------
IDS_CODE void HalIpcc_EnableIrq(ClusterId_t clusterId, CoreId_t coreId, IpccIrqType_t irqType)
{
    uint32_t regData = 0;

    switch (irqType)
    {
    case IPCC_IRQ_CMDCOMPTLT:
        regData = ((clusterId == 2) ? (1 << coreId) : (1 << (((clusterId + 1) * 4) + coreId)));
        rIpcc.ipccCmdcompltMask.b.IPCC_CMDCOMPLT_MASK &= ~regData;
        break;
    case IPCC_IRQ_BUS_ERR:
        //TODO: IPCC_IRQ_BUS_ERR
        ASSERT(FALSE);
        break;
    case IPCC_IRQ_PARITY_INTR:
        //TODO: IPCC_IRQ_BUS_ERR
        ASSERT(FALSE);
        break;
    case IPCC_IRQ_UNDRED:
        //TODO: IPCC_IRQ_BUS_ERR
        ASSERT(FALSE);
        break;
    default:
        ASSERT(FALSE);
        break;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief IPCC set the memory queue window.

    @param[in]  windowId        Memory queue window ID
    @param[in]  windowAddr      Memory queue window Address

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIpcc_SetMemWindow(IpccMemQueueLocation_t windowId, uint32_t windowAddr)
{
    if (windowId >= cQueueLocationDdrWindow0)
    {
        rIpcc.ddrWindow0[windowId - 4].b.DDR_WINDOW0 = windowAddr;
    }
    else
    {
        rIpcc.idsWindow0[windowId].b.IDS_WINDOW0 = windowAddr;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief IPCC reset producer/consumer queue.

    @param[in]  hwQid           Hardware Queue ID
    @param[in]  qt              Queue type should be post queue or consumer queue

    @return     Error_t         returns a error code.
                                cEcNoError   : No Error
                                cEcOutOfRange: hwQid is out of range or qt is not producer/consumer type
**/
//-----------------------------------------------------------------------------
Error_t HalIpcc_QueueReset(uint32_t hwQid, IpccQueueType_t qt)
{
    volatile IpccQueue_t* pQueue;

    pQueue = GetQueueContextAddress(hwQid);
    if (pQueue == NULL)
    {
        return cEcOutOfRange;
    }

    if(qt == cIpccProducerQueue)
    {
        pQueue->sq.sqCtrl.b.RESET = 1;
        pQueue->sq.sqCtrl.b.RESET = 0;
    }
    else if(qt == cIpccConsumerQueue)
    {
        pQueue->cq.cqCtrl.b.RESET = 1;
        pQueue->cq.cqCtrl.b.RESET = 0;
    }
    else
    {
        return cEcOutOfRange;
    }

    return cEcNoError;
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief request one entry from the Producer queue

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  entrySize       Entry Size to be requested, Byte Unit

    @return     void*           returns a pointer to the available IPCC queue entry or
                                NULL: entrySize is unaligned with 4 bytes (UT check) or
                                      pQueueMgr is NULL(UT check) or
                                      queue status is full, no avaliable entry
**/
//-----------------------------------------------------------------------------
void* HalIpcc_RequestProducerQueueEntry(HalFwQueueMgr64B_t* pQueueMgr, uint32_t entrySize)
{
    CHECK_PTR_NOT_NULL(pQueueMgr, NULL);
    CHECK_ENTRY_SIZE(entrySize, 4, NULL);

    uint32_t rdPtr = pQueueMgr->queueMgr.sq.enPtrPost == 1?
                            pQueueMgr->queueMgr.sq.ptrPost1.rdPtr :
                            *(pQueueMgr->queueMgr.sq.noPtrPost.pHwRdPtr);
    uint32_t targetWrPtr;
    void* pEntry = NULL;

    if (pQueueMgr->queueMgr.sq.fwWrPtr < rdPtr)
    {
        if ((rdPtr - pQueueMgr->queueMgr.sq.fwWrPtr) <= entrySize)
        {
            /// If Queue is full return NULL.
            return NULL;
        }
    }
    else
    {
        if (((pQueueMgr->queueMgr.sq.queueSize - pQueueMgr->queueMgr.sq.fwWrPtr) + rdPtr) <= entrySize)
        {
            /// If Queue is full return NULL.
            return NULL;
        }
    }

    pEntry = (void*)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) + pQueueMgr->queueMgr.sq.fwWrPtr);
    // the queue size must be pow of 2, use mask to speed up operation.
    targetWrPtr = (pQueueMgr->queueMgr.sq.fwWrPtr + entrySize) & pQueueMgr->queueMgr.sq.queueSizeMask;

    pQueueMgr->queueMgr.sq.fwWrPtr = targetWrPtr;
    return pEntry;
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief request multiple entries from the Producer queue.

    @param[in]  pQueueMgr       Queue manager.
    @param[in]  reqSize         requested size in byte
    @param[out] pAvailInfo      output informations: buffer address and length(byte count)

    @return     uint32_t        returns total available entry count, if 'reqSize' is not greater than available Size
                                0                : if 'reqSize' is greater than available size
                                INVAILD_IPCC_PARAM: if 'pQueueMgr' is NULL(UT check)
                                                   if 'pAvailInfo' is NULL(UT check)
                                                   if 'reqSize' is unaligned with 4 bytes(UT check)
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_RequestProducerQueueEntries(HalFwQueueMgr64B_t *pQueueMgr, uint32_t reqSize, uint32_t entrySize, HalFwAvailBufAddr_t *pAvailInfo)
{
    CHECK_PTR_NOT_NULL(pQueueMgr, INVAILD_IPCC_PARAM);
    CHECK_PTR_NOT_NULL(pAvailInfo, INVAILD_IPCC_PARAM);
    CHECK_ENTRY_SIZE(reqSize, 4, INVAILD_IPCC_PARAM);

    uint32_t rdPtr = pQueueMgr->queueMgr.sq.enPtrPost == 1 ? pQueueMgr->queueMgr.sq.ptrPost1.rdPtr : *(pQueueMgr->queueMgr.sq.noPtrPost.pHwRdPtr);
    uint32_t targetWrPtr = pQueueMgr->queueMgr.sq.fwWrPtr;
    uint32_t ret = 0;
    if (targetWrPtr >= rdPtr)
    {
        pAvailInfo->pBufAddr0 = (uint32_t *)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) + targetWrPtr);
        // pAvailInfo->pBufAddr1 = (uint32_t *)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t));

        if (reqSize < pQueueMgr->queueMgr.sq.queueSize - targetWrPtr)
        {
            ret = pAvailInfo->bufLen0 = reqSize;
        }
        else
        {
            pAvailInfo->bufLen0 = pQueueMgr->queueMgr.sq.queueSize - targetWrPtr;
            pAvailInfo->pBufAddr1 = (uint32_t *)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t));

            if ((reqSize - pAvailInfo->bufLen0) < rdPtr)
            {
                ret = reqSize;
            }
            else
            {
                if (rdPtr == 0)
                {
                    pAvailInfo->bufLen0 -= entrySize;
                    ret = pAvailInfo->bufLen0;
                }
                else
                {
                    if (rdPtr <= entrySize)
                    {
                        ret = pAvailInfo->bufLen0;
                    }
                    else
                    {
                        uint32_t sizeMask = (~(entrySize - 1));
                        ret = (pAvailInfo->bufLen0 + ((rdPtr - entrySize) & sizeMask));
                    }
                }
            }
        }
    }
    else
    {
        if (reqSize < rdPtr - targetWrPtr)
        {
            pAvailInfo->pBufAddr0 = (uint32_t *)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) + targetWrPtr);
            ret = pAvailInfo->bufLen0 = reqSize;
        }
        else
        {
            if (rdPtr - targetWrPtr > entrySize)
            {
                uint32_t sizeMask = (~(entrySize - 1));
                pAvailInfo->pBufAddr0 = (uint32_t *)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) + targetWrPtr);
                ret = pAvailInfo->bufLen0 = ((rdPtr - targetWrPtr - entrySize) & sizeMask);
            }
        }
    }
    pQueueMgr->queueMgr.sq.fwWrPtr = ((targetWrPtr + ret) & pQueueMgr->queueMgr.sq.queueSizeMask);
    return ret;
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief IPCC update producer write pointer.

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  increment       size in byte

    @return     uint32_t        returns current write pointer or
                                INVAILD_IPCC_PARAM: if 'pQueueMgr' is NULL(UT check)
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_UpdateProducerQueueWrPtr(HalFwQueueMgr64B_t* pQueueMgr, uint32_t increment)
{
    CHECK_PTR_NOT_NULL(pQueueMgr, INVAILD_IPCC_PARAM);
    HalCpu_InsertDataMemoryBarrier();

    // the queue size must be pow of 2, use mask to speed up operation.
    pQueueMgr->queueMgr.sq.hwWrPtr = (pQueueMgr->queueMgr.sq.hwWrPtr + increment) & pQueueMgr->queueMgr.sq.queueSizeMask;

    *(pQueueMgr->queueMgr.sq.pHwWrPtr) = pQueueMgr->queueMgr.sq.hwWrPtr;

    return pQueueMgr->queueMgr.sq.hwWrPtr;
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief Consumer pop the queue entry from the IPCC queue

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  entrySize       size in byte

    @return     void*           returns the pointer of the entry or
                                NULL: if 'pQueueMgr' is NULL(UT check)
**/
//-----------------------------------------------------------------------------
void* HalIpcc_PopConsumerQueueEntry(HalFwQueueMgr64B_t* pQueueMgr, uint32_t entrySize)
{
    CHECK_PTR_NOT_NULL(pQueueMgr, NULL);

    uint32_t wrPtr = (pQueueMgr->queueMgr.cq.enPtrPost == 1)?
                            pQueueMgr->queueMgr.cq.ptrPost1.wrPtr :
                            *(pQueueMgr->queueMgr.cq.noPtrPost.pHwWrPtr);
    void* pEntry = NULL;

    if (wrPtr < pQueueMgr->queueMgr.cq.fwRdPtr)
    {
        if ((pQueueMgr->queueMgr.cq.queueSize - pQueueMgr->queueMgr.cq.fwRdPtr) + wrPtr < entrySize)
        {
            /// If Queue is full return NULL.
            return NULL;
        }
    }
    else
    {
        if (wrPtr - pQueueMgr->queueMgr.cq.fwRdPtr < entrySize)
        {
            /// If Queue is full return NULL.
            return NULL;
        }
    }

    pEntry = (void*)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) + pQueueMgr->queueMgr.cq.fwRdPtr);
    // the queue size must be pow of 2, use mask to speed up operation.
    pQueueMgr->queueMgr.cq.fwRdPtr = (pQueueMgr->queueMgr.cq.fwRdPtr + entrySize) & pQueueMgr->queueMgr.cq.queueSizeMask;

    return pEntry;
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief Pop all of available entries from Consumer queue

    @param[in]  pQueueMgr       Queue manager.
    @param[out] pAvailInfo      output informations: buffer address and length(bytes)

    @return     uint32_t        returns total available entry count (bytes) or
                                INVAILD_IPCC_PARAM: if 'pQueueMgr' is NULL(UT check) or
                                                   if 'pAvailInfo' is NULL(UT check)
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_PopConsumerQueueEntries(HalFwQueueMgr64B_t *pQueueMgr, HalFwAvailBufAddr_t *pAvailInfo, uint32_t entrySize, uint32_t maxByteCount)
{
    CHECK_PTR_NOT_NULL(pQueueMgr, INVAILD_IPCC_PARAM);
    CHECK_PTR_NOT_NULL(pAvailInfo, INVAILD_IPCC_PARAM);

    uint32_t wrPtr = pQueueMgr->queueMgr.cq.enPtrPost == 1? pQueueMgr->queueMgr.cq.ptrPost1.wrPtr : *(pQueueMgr->queueMgr.cq.noPtrPost.pHwWrPtr);

    pAvailInfo->pBufAddr0 = (uint32_t*)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t) + pQueueMgr->queueMgr.cq.fwRdPtr);
    wrPtr &= (~(entrySize - 1));
    if (pQueueMgr->queueMgr.cq.fwRdPtr > wrPtr)
    {
        pAvailInfo->bufLen0 = pQueueMgr->queueMgr.cq.queueSize - pQueueMgr->queueMgr.cq.fwRdPtr;

        if (wrPtr > 0)
        {
            pAvailInfo->bufLen1 = wrPtr;
            pAvailInfo->pBufAddr1 = (uint32_t *)((uint32_t)pQueueMgr + sizeof(HalFwQueueMgr64B_t));
        }
        else
        {
            pAvailInfo->pBufAddr1 = NULL;
        }
        if ((pAvailInfo->bufLen0 + wrPtr) > maxByteCount)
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
            return (pAvailInfo->bufLen0 + wrPtr);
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
ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief IPCC recall producer queue firmware write pointer.

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  decrement       Target write pointer in byte (aligned to queue entry)

    @return     uint32_t        returns write pointer or
                                INVAILD_IPCC_PARAM: if 'pQueueMgr' is NULL(UT check)
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_RecallProducerQueueFwWrPtr(HalFwQueueMgr64B_t *pQueueMgr, uint32_t decrement)
{
    CHECK_PTR_NOT_NULL(pQueueMgr, INVAILD_IPCC_PARAM);

    if (pQueueMgr->queueMgr.sq.fwWrPtr < decrement)
    {
        pQueueMgr->queueMgr.sq.fwWrPtr = (pQueueMgr->queueMgr.sq.queueSize - (decrement - pQueueMgr->queueMgr.sq.fwWrPtr));
    }
    else
    {
        pQueueMgr->queueMgr.sq.fwWrPtr = pQueueMgr->queueMgr.sq.fwWrPtr - decrement;
    }

    return pQueueMgr->queueMgr.sq.fwWrPtr;
}

//-----------------------------------------------------------------------------
/**
    @brief IPCC recall consumer queue firmware read pointer.

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  decrement       Target Read pointer in byte (aligned to queue entry)

    @return     uint32_t        returns read pointer or
                                INVAILD_IPCC_PARAM: if 'pQueueMgr' is NULL(UT check)
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_RecallConsumerQueueFwRdPtr(HalFwQueueMgr64B_t* pQueueMgr, uint32_t decrement)
{
    CHECK_PTR_NOT_NULL(pQueueMgr, INVAILD_IPCC_PARAM);

    if (decrement > pQueueMgr->queueMgr.cq.fwRdPtr)
    {
        pQueueMgr->queueMgr.cq.fwRdPtr = pQueueMgr->queueMgr.cq.queueSize - (decrement - pQueueMgr->queueMgr.cq.fwRdPtr);
    }
    else
    {
        pQueueMgr->queueMgr.cq.fwRdPtr = (pQueueMgr->queueMgr.cq.fwRdPtr - decrement);
    }

    return pQueueMgr->queueMgr.cq.fwRdPtr;
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief IPCC update consumer queue read pointer.

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  increment       Target Read pointer in byte (aligned to queue entry)

    @return     uint32_t        returns read pointer or
                                INVAILD_IPCC_PARAM: if 'pQueueMgr' is NULL(UT check)
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_UpdateConsumerQueueRdPtr(HalFwQueueMgr64B_t* pQueueMgr, uint32_t increment)
{
    CHECK_PTR_NOT_NULL(pQueueMgr, INVAILD_IPCC_PARAM);

    // the queue size must be pow of 2, use mask to speed up operation.
    pQueueMgr->queueMgr.cq.hwRdPtr = (pQueueMgr->queueMgr.cq.hwRdPtr + increment) & pQueueMgr->queueMgr.cq.queueSizeMask;

    *(pQueueMgr->queueMgr.cq.pHwRdPtr) = pQueueMgr->queueMgr.cq.hwRdPtr;

    return pQueueMgr->queueMgr.cq.hwRdPtr;
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief IPCC get queue status.               - debug purpose

    @param[in]  hwQid               Hardware Queue ID
    @param[in]  qt                  Queue type should be producer queue or consumer queue

    @return     IpccQueueStatus_t    Ipc Queue full/empty or Not full/empty
**/
//-----------------------------------------------------------------------------
// IpccQueueStatus_t HalIpcc_GetQueueStatus(uint32_t hwQid, IpccQueueType_t qt)
// {
//     volatile IpccQueue_t* pQueue;

//     pQueue = GetQueueContextAddress(hwQid);

//     if (pQueue == NULL)
//     {
//         return cIpccQueueStatusError;
//     }

//     if(qt == cIpccProducerQueue)
//     {
//         if(pQueue->sq.sqStatus.b.FULL)
//         {
//             return cIpccQueueFull;
//         }

//         if(pQueue->sq.sqStatus.b.EMPTY)
//         {
//             return cIpccQueueEmpty;
//         }
//     }
//     else if(qt == cIpccConsumerQueue)
//     {
//         if(pQueue->cq.cqStatus.b.FULL)
//         {
//             return cIpccQueueFull;
//         }

//         if(pQueue->cq.cqStatus.b.EMPTY)
//         {
//             return cIpccQueueEmpty;
//         }
//     }
//     else
//     {
//         return cIpccQueueStatusError;
//     }

//     return cIpccQueueNotFullEmpty;
// }

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief IPCC get producer queue write pointer - debug purpose.

    @param[in]  qid         Producer queue id

    @return     uint32_t    returns write pointer or INVALID_IPCC_POINTER
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetProducerQueueWrPtr(uint32_t qid)
{
    if (qid >= cIpccInvalidQueueIndex)
    {
        return INVALID_IPCC_POINTER;
    }

    volatile IpccQueue_t* pQueueContex = GetQueueContextAddress(qid);

    return pQueueContex->sq.sqWrPtr.b.WR_PTR;
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief IPCC get producer queue write pointer - debug purpose.

    @param[in]  qid         Producer queue user id

    @return     uint32_t    returns read pointer  or INVALID_IPCC_POINTER
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetProducerQueueRdPtr(uint32_t qid)
{
    if (qid >= cIpccInvalidQueueIndex)
    {
        return INVALID_IPCC_POINTER;
    }

    volatile IpccQueue_t* pQueueContex = GetQueueContextAddress(qid);

    return pQueueContex->sq.sqRdPtr.b.RD_PTR;
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief IPCC get consumer queue write pointer - debug purpose.

    @param[in]  qid         Consumer queue user id

    @return     uint32_t    returns write pointer or INVALID_IPCC_POINTER
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetConsumerQueueWrPtr(uint32_t qid)
{
    if (qid >= cIpccInvalidQueueIndex)
    {
        return INVALID_IPCC_POINTER;
    }

    volatile IpccQueue_t* pQueueContex = GetQueueContextAddress(qid);

    return pQueueContex->cq.cqWrPtr.b.WR_PTR;
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief IPCC get consumer queue read pointer - debug purpose.

    @param[in]  queueId     Consumer queue user id

    @return     uint32_t    returns read pointer or INVALID_IPCC_POINTER
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetConsumerQueueRdPtr(uint32_t qid)
{
    if (qid >= cIpccInvalidQueueIndex)
    {
        return INVALID_IPCC_POINTER;
    }

    volatile IpccQueue_t* pQueueContex = GetQueueContextAddress(qid);

    return pQueueContex->cq.cqRdPtr.b.RD_PTR;
}

//-----------------------------------------------------------------------------
/**
    @brief IPCC get memory queue write pointer - debug purpose.

    @param[in]  queueId     Memory queue user id

    @return     uint32_t    returns write pointer or INVALID_IPCC_POINTER
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetMemoryQueueWrPtr(uint32_t qid)
{
    if (qid >= cIpccQueueIndexDirectOnly)
    {
        return INVALID_IPCC_POINTER;
    }

    volatile IpccQueue_t* pQueueContex = GetQueueContextAddress(qid);

    return pQueueContex->mq.mqWrPtr.b.WR_PTR;
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief IPCC get memory queue read pointer - debug purpose.

    @param[in]  queueId     Memory queue user id

    @return     uint32_t    returns read pointer or INVALID_IPCC_POINTER
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetMemoryQueueRdPtr(uint32_t qid)
{
    if (qid >= cIpccQueueIndexDirectOnly)
    {
        return INVALID_IPCC_POINTER;
    }

    volatile IpccQueue_t* pQueueContex = GetQueueContextAddress(qid);

    return pQueueContex->mq.mqRdPtr.b.RD_PTR;
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the IPCC producer queue current available entry size.

    @param[in]  pQueueMgr       Queue manager.

    @return                     0xFFFFFFFF:input pointer is null
                                others:The available entry Size,byte Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetProducerQueueAvailableSize(HalFwQueueMgr64B_t const* pQueueMgr)
{
    CHECK_PTR_NOT_NULL(pQueueMgr, INVAILD_IPCC_PARAM);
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

    return availableSize - 1;
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the IPCC Consumer Queue current available entry size.

    @param[in]  pQueueMgr       Queue manager.

    @return                     0xFFFFFFFF:input pointer is null
                                others:The available entry Size,byte Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetConsumerQueueAvailableSize(HalFwQueueMgr64B_t const* pQueueMgr)
{
    CHECK_PTR_NOT_NULL(pQueueMgr, INVAILD_IPCC_PARAM);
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
ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief request one entry from the Producer queue

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  entrySize       Entry Size to be requested, Byte Unit

    @return     void*           returns a pointer to the available IPCC queue entry or
                                NULL: entrySize is unaligned with 4 bytes (UT check) or
                                      pQueueMgr is NULL(UT check) or
                                      queue status is full, no avaliable entry
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalIpcc_PeekProducerQueueEntry(HalFwQueueMgr64B_t* pQueueMgr, uint32_t entrySize)
{
    CHECK_PTR_NOT_NULL(pQueueMgr, NULL);
    CHECK_ENTRY_SIZE(entrySize, 4, NULL);

    uint32_t rdPtr = pQueueMgr->queueMgr.sq.enPtrPost == 1?
                            pQueueMgr->queueMgr.sq.ptrPost1.rdPtr :
                            *(pQueueMgr->queueMgr.sq.noPtrPost.pHwRdPtr);
    uint32_t status = TRUE;

    if (pQueueMgr->queueMgr.sq.fwWrPtr < rdPtr)
    {
        if ((rdPtr - pQueueMgr->queueMgr.sq.fwWrPtr) <= entrySize)
        {
            /// If Queue is full return NULL.
            status =  FALSE;
        }
    }
    else
    {
        if (((pQueueMgr->queueMgr.sq.queueSize - pQueueMgr->queueMgr.sq.fwWrPtr) + rdPtr) <= entrySize)
        {
            /// If Queue is full return NULL.
            status =  FALSE;
        }
    }
    return(status);
}
//-----------------------------------------------------------------------------
/**
    @brief request one entry from the Consumer queue

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  entrySize       Entry Size to be requested, Byte Unit

    @return     void*           returns a pointer to the available IPCC queue entry or
                                NULL: entrySize is unaligned with 4 bytes (UT check) or
                                      pQueueMgr is NULL(UT check) or
                                      queue status is full, no avaliable entry
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalIpcc_PeekConsumerQueueEntry(HalFwQueueMgr64B_t* pQueueMgr, uint32_t entrySize)
{
    CHECK_PTR_NOT_NULL(pQueueMgr, NULL);
    CHECK_ENTRY_SIZE(entrySize, 4, NULL);

    uint32_t wrPtr = (pQueueMgr->queueMgr.cq.enPtrPost == 1)?
                            pQueueMgr->queueMgr.cq.ptrPost1.wrPtr :
                            *(pQueueMgr->queueMgr.cq.noPtrPost.pHwWrPtr);
    uint32_t status = TRUE;

    if (wrPtr < pQueueMgr->queueMgr.cq.fwRdPtr)
    {
        if ((pQueueMgr->queueMgr.cq.queueSize - pQueueMgr->queueMgr.cq.fwRdPtr) + wrPtr < entrySize)
        {
            /// If Queue is full return NULL.
            status =  FALSE;
        }
    }
    else
    {
        if (wrPtr - pQueueMgr->queueMgr.cq.fwRdPtr < entrySize)
        {
            /// If Queue is full return NULL.
            status =  FALSE;
        }
    }
    return(status);
}
//-----------------------------------------------------------------------------
/**
    @brief This API is using for select the IPCC monitor block. (debug purpose).

    @param[in]  block       Monitor block select.

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalIpcc_SetMontiorBlk(IpccMonBlk_t block)
{
    rIpcc.ipccDebugCtrl.b.SEL_MONITOR_BLK = block;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for select the IPCC monitor bus. (debug purpose).

    @param[in]  value       The value set for IPCC monitor bus. The range is between 0 to 15.

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalIpcc_SetMontiorBus(uint32_t vlaue)
{
    rIpcc.ipccDebugCtrl.b.SEL_MONITOR_BUS = vlaue;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the IPCC debug control signal. (debug purpose).

    @param[in]  void

    @return                     uint32_t:debug signal value
                                         BIT [3:0]: Monitor bus select
                                         BIT [7:4]: Monitor blk select
                                         BIT [15:8]: Ipcc engine select
                                         BIT [31:16]: Reserved
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetDebugCtrlSignal(void)
{
    return rIpcc.ipccDebugCtrl.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable the specific interrupt type of the IPCC
    @param[in]  intrType  Interrupt type to be enable.
    @param[in]  clusterId clusterID.
    @param[in]  coreId    coreID.
    @param[in]  state     0:disable 1:enable
    @return     Error_t   cEcNoError for success,cEcOutOfRange for failure.
**/
//----------------------------------------------------------------------------
IDS_CODE Error_t HalIpcc_EnableInterrupt(IpccInterruptType_t intrType,ClusterId_t clusterId,CoreId_t coreId,bool state)
{
    Error_t ret = cEcNoError;
    uint32_t idx = 0;
    uint32_t bitMask = 0;
    volatile uint32_t * maskReg =NULL;

    if((intrType >= cNumberOfIpccInterruptType)
        ||(clusterId >= cNumberOfClusters)
        || (coreId >= cNumberOfCores))
    {
        return cEcOutOfRange;
    }

    switch(intrType)
    {
        case cIpccInterruptTypeComplt:
            idx = GetCompltMaskIdx(clusterId,coreId);
            bitMask = BIT(idx);
            maskReg = (volatile uint32_t *)&rIpcc.ipccCmdcompltMask;
            break;

        case cIpccInterruptTypeBusError:
            idx = GetBusErrorMaskIdx(clusterId,coreId);
            bitMask = BIT(idx);
            maskReg = (volatile uint32_t *)&rIpcc.ipccBusMask;
            break;

        case cIpccInterruptTypeUndreg:
            idx = GetUndregMaskIdx(clusterId,coreId);
            bitMask = BIT(idx);
            maskReg = (volatile uint32_t *)&rIpcc.ipccBusMask;
            break;

        case cIpccInterruptTypeSbe:
            idx = GetSbeDbeMaskIdx(clusterId,coreId);
            bitMask = BIT(idx);
            maskReg = (volatile uint32_t *)&rIpcc.ipccSbeIntrMask;
            break;

        case cIpccInterruptTypeDbe:
            idx = GetSbeDbeMaskIdx(clusterId,coreId);
            bitMask = BIT(idx);
            maskReg = (volatile uint32_t *)&rIpcc.ipccDbeIntrMask;
            break;

        default:
            ret = cEcOutOfRange;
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
    @brief set sbe(single bit error) threshold value.
    @param[in]  threshod : sbe interrupt will be triggered when sbe happened times over it.
    @return     Error_t    cEcNoError for success,cEcOutOfRange for failure.
**/
//-----------------------------------------------------------------------------
Error_t HalIpcc_SetSbeIntrThreshold(uint16_t threshod)
{
    Error_t ret = cEcOutOfRange;

    if(threshod > 0)
    {
        rIpcc.ipccSbeIntrMask.b.IPCC_SBE_CNTR_INTR = threshod;
        ret = cEcNoError;
    }

    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief set dbe(double bit error) ECC enable/disable.
    @param[in]  state
                      1:the memories dbe ECC is enable during memory read
                      0:the memories dbe ECC is ignored during memory read
    @return     void
**/
//-----------------------------------------------------------------------------
void HalIpcc_EnableDbeEcc(bool state)
{
    rIpcc.ipccDbeIntrMask.b.IPCC_DISABLE_ECC = (state)?0:1;
}

//-----------------------------------------------------------------------------
/**
    @brief set inject sbe/dbe error to be enable/disable.
    @param[in]  errorType       ecc error type
    @param[in]  sramDoutType    sram_dout type
    @param[in]  enable          true:enable inject error;fasle:disable inject error
    @return     Error_t
                                   cEcNoError:success
                                cEcOutOfRange:failure
**/
//-----------------------------------------------------------------------------
IDS_CODE Error_t HalIpcc_EnableInjectEccError(IpccEccErrorType_t errorType,IpccEccSramdout_t sramDoutType,bool enable)
{
    uint32_t value =0;

    if((errorType > cIpccEccErrorTypeDbe) || (sramDoutType > cIpccSramDout64))
    {
        return cEcOutOfRange;
    }

    value = (1<<sramDoutType);

    if(errorType == cIpccEccErrorTypeSbe)
    {
        if(enable)
        {
            rIpcc.ipccSbeCtrlInfo.b.IPCC_SBE_FLIP_EN |= value;
        }
        else
        {
            rIpcc.ipccSbeCtrlInfo.b.IPCC_SBE_FLIP_EN &= ~value;
        }
    }
    else
    {
        if(enable)
        {
            rIpcc.ipccDbeCtrlInfo.b.IPCC_DBE_FLIP_EN |= value;
        }
        else
        {
            rIpcc.ipccDbeCtrlInfo.b.IPCC_DBE_FLIP_EN &= ~value;
        }
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief get sbe/dbe error information.
    @param[in]  errorType:   ecc sbe/dbe type
    @param[in]  errorInfo:   to be stored ecc sbe/dbe error information
    @return     Error_t   cEcNoError for success,cEcOutOfRange for failure.
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalIpcc_GetEccInformation(IpccEccErrorType_t errorType,IpccEccErrorInfo_t * errorInfo)
{
    if((errorType > cIpccEccErrorTypeDbe) || (errorInfo == NULL))
    {
        return cEcOutOfRange;
    }

    if(errorType == cIpccEccErrorTypeSbe)
    {
        errorInfo->lHitm2Sram00 = (rIpcc.ipccSbeCtrlInfo.b.IPCC_SBE_LHITM2>>0) & 0x1;
        errorInfo->lHitm2Sram64 = (rIpcc.ipccSbeCtrlInfo.b.IPCC_SBE_LHITM2>>1) & 0x1;

        errorInfo->lHitm5Sram00 = (rIpcc.ipccSbeCtrlInfo.b.IPCC_SBE_LHITM5>>0) & 0x1;
        errorInfo->lHitm5Sram64 = (rIpcc.ipccSbeCtrlInfo.b.IPCC_SBE_LHITM5>>1) & 0x1;

        errorInfo->hitm2Sram00 = (rIpcc.ipccSbeCtrlInfo.b.IPCC_SBE_HITM2>>0) & 0x1;
        errorInfo->hitm2Sram64 = (rIpcc.ipccSbeCtrlInfo.b.IPCC_SBE_HITM2>>1) & 0x1;

        errorInfo->hitm5Sram00 =  (rIpcc.ipccSbeCtrlInfo.b.IPCC_SBE_HITM5>>0) & 0x1;
        errorInfo->hitm5Sram64 = (rIpcc.ipccSbeCtrlInfo.b.IPCC_SBE_HITM5>>1) & 0x1;

        errorInfo->hitCnt = rIpcc.ipccSbeCtrlInfo.b.IPCC_SBE_CNTR;
    }
    else
    {
        errorInfo->lHitm2Sram00 = (rIpcc.ipccDbeCtrlInfo.b.IPCC_DBE_LHITM2>>0) & 0x1;
        errorInfo->lHitm2Sram64 = (rIpcc.ipccDbeCtrlInfo.b.IPCC_DBE_LHITM2>>1) & 0x1;

        errorInfo->lHitm5Sram00 = (rIpcc.ipccDbeCtrlInfo.b.IPCC_DBE_LHITM5>>0) & 0x1;
        errorInfo->lHitm5Sram64 = (rIpcc.ipccDbeCtrlInfo.b.IPCC_DBE_LHITM5>>1) & 0x1;

        errorInfo->hitm2Sram00 = (rIpcc.ipccDbeCtrlInfo.b.IPCC_DBE_HITM2>>0) & 0x1;
        errorInfo->hitm2Sram64 = (rIpcc.ipccDbeCtrlInfo.b.IPCC_DBE_HITM2>>1) & 0x1;

        errorInfo->hitm5Sram00 = (rIpcc.ipccDbeCtrlInfo.b.IPCC_DBE_HITM5>>0) & 0x1;
        errorInfo->hitm5Sram64 = (rIpcc.ipccDbeCtrlInfo.b.IPCC_DBE_HITM5>>1) & 0x1;

        errorInfo->hitCnt = rIpcc.ipccDbeCtrlInfo.b.IPCC_DBE_CNTR;
    }

    errorInfo->eccData = rIpcc.ipccEccQid.b.IPCC_ECC_DATA;
    errorInfo->eccCData0 = rIpcc.ipccEccCdata[0];
    errorInfo->eccCData1 = rIpcc.ipccEccCdata[1];
    errorInfo->eccCData2 = rIpcc.ipccEccCdata[2];
    errorInfo->eccCData3 = rIpcc.ipccEccCdata[3];
    errorInfo->qid = rIpcc.ipccEccQid.b.IPCC_ECC_QID;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief clear sbe/dbe error information.
    @param[in]  errorType    ecc error type
    @return     void
**/
//-----------------------------------------------------------------------------
void HalIpcc_ClrEccInformation(IpccEccErrorType_t errorType)
{
    if(errorType == cIpccEccErrorTypeSbe)
    {
        rIpcc.ipccSbeCtrlInfo.b.IPCC_SBE_CLR_HIT  = 1;
        rIpcc.ipccSbeCtrlInfo.b.IPCC_SBE_CLR_LHIT = 1;
    }
    else
    {
        rIpcc.ipccDbeCtrlInfo.b.IPCC_DBE_CLR_HIT  = 1;
        rIpcc.ipccDbeCtrlInfo.b.IPCC_DBE_CLR_LHIT = 1;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Get IPCC interrupt status.

    @param[in]  clusterId:clusterID.
    @param[in]  coreId:   coreID.

    @return     IpccIntrStatusBitmap_t   the value of interrupt status for current core.
                IpccIntrStatusBitmap_t[4:0],setting 1 means that event hanppend,0 means that event not happened.
                IpccIntrStatusBitmap_t[32:5] reserved.
**/
//-----------------------------------------------------------------------------
IDS_CODE IpccIntrStatusBitmap_t HalIpcc_GetInterruptStatus(ClusterId_t clusterId,CoreId_t coreId)
{
    IpccIntrStatusBitmap_t intrBitmap;
    uint32_t status = rIpcc.ipccIntrStatus.all;
    uint32_t idx = 0;

    intrBitmap.all = 0;

    //get cmd complete interrupt status
    idx = GetIntrCompltIdx(clusterId,coreId);
    intrBitmap.b.intrCompltStatus = (BIT(idx) & status)>>idx;

    //get bus error interrupt status
    idx = cIpccIntrStatIdxBusError;
    intrBitmap.b.intrBusErrorStatus = (BIT(idx) & status)>>idx;

    //get undreg interrupt status
    idx = GetIntrUndregIdx(clusterId,coreId);
    intrBitmap.b.intrUndregStatus = (BIT(idx) & status)>>idx;

    //get sbe interrupt status
    idx = cIpccIntrStatIdxSbe;
    intrBitmap.b.intrSbeStatus = (BIT(idx) & status)>>idx;

    //get dbe interrupt status
    idx = cIpccIntrStatIdxDbe;
    intrBitmap.b.intrDbeStatus = (BIT(idx) & status)>>idx;

   return intrBitmap;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear specific IPCC interrupt.
    @param[in]  intrType: Interrupt type to be clear.
    @param[in]  clusterId:clusterID.
    @param[in]  coreId:   coreID.
    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalIpcc_ClrInterruptStatus(IpccInterruptType_t intrType,ClusterId_t clusterId,CoreId_t coreId)
{
    uint32_t idx = 0;

    switch(intrType)
    {
        case cIpccInterruptTypeComplt:
            idx = GetIntrCompltIdx(clusterId,coreId);
            break;

         case cIpccInterruptTypeBusError:
            idx = cIpccIntrStatIdxBusError;
            break;

        case cIpccInterruptTypeUndreg:
            idx = GetIntrUndregIdx(clusterId,coreId);
            break;

        case cIpccInterruptTypeSbe:
            idx = cIpccIntrStatIdxSbe;
            break;

        case cIpccInterruptTypeDbe:
            idx = cIpccIntrStatIdxDbe;
            break;

        default:
            return;
    }

    rIpcc.ipccIntrClr.all = BIT(idx);
}

//-----------------------------------------------------------------------------
/**
    @brief  Enable or disable one IPCC CQ complition interrupt.

    @param[in]  irqId: IRQ ID for set.
    @param[in]  enableOrNot: Enable or disable.

    @return     void.
**/
//-----------------------------------------------------------------------------
void HalIpcc_EnableIpccCqInterrupt(uint32_t irqId, bool enable)
{
    volatile IpccQueue_t* pQueueContex = GetQueueContextAddress(irqId);

    if(NULL != pQueueContex)
    {
        pQueueContex->cq.cqCmdCompltIntEn.b.CMDCOMPLT_INT_EN = enable;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used for IPCC queue information dumpping.

    @param[in]  printf      debug printf function.

    @return     N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalIpcc_DebugDump(IpccPrintf_t printf)
{
    uint32_t offsetLut[10] = {0x08800000, 0x0A800000, 0x0C800000, 0x0E800000,
                              0x09800000, 0x0B800000, 0x0D800000, 0x0F800000,
                              0x13030000, 0x13050000};

    uint32_t baseSqAddr = (uint32_t)&rIpcc.ipccQ0SqBaddr;
    uint32_t baseCqAddr = (uint32_t)&rIpcc.ipccQ0CqBaddr;
    uint32_t baseMqAddr = (uint32_t)&rIpcc.ipccQ0MqBaddr;
    uint32_t baseSqCfg  = (uint32_t)&rIpcc.ipccQ0SqCfg;
    uint32_t baseCqCfg  = (uint32_t)&rIpcc.ipccQ0CqCfg;

    printf("##:: [IPCC  CTRL REG] ::##\n");
    DumpMemU32PerLine4Dw(printf, (uint32_t)&rIpcc, 0x170);

    uint32_t qId;
    for(qId = 0; qId < cIpccInvalidQueueIndex; qId++)
    {
        IpccQ0SqBaddr_t sqBase;
        uint32_t* sqMgr;

        /// Calculates the submission queue manager base address.
        sqBase.all = REG_U32((uint32_t)(baseSqAddr + (qId * 0x80)));
        sqMgr = (uint32_t*)(((sqBase.b.SQ_BASE_ADDR + offsetLut[sqBase.b.SQ_LOCATION]) - sizeof(HalFwQueueMgr_t)) + 8);

        /// Calculates the completion queue manager base address.
        IpccQ0CqBaddr_t cqBase;
        uint32_t* cqMgr;

        cqBase.all = REG_U32((uint32_t)(baseCqAddr + (qId * 0x80)));
        cqMgr = (uint32_t*)(((cqBase.b.CQ_BASE_ADDR + offsetLut[cqBase.b.CQ_LOCATION]) - sizeof(HalFwQueueMgr_t)) + 8);

        if((sqBase.b.SQ_BASE_ADDR != 0) && (cqBase.b.CQ_BASE_ADDR != 0))
        {
            printf("\n##:: [IPCC SQ - %d MGR] ::##\n", qId);
            printf("0x%x: 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n", sqMgr, sqMgr[0], sqMgr[1], sqMgr[2], sqMgr[3], sqMgr[4], sqMgr[5]);
            printf("##:: [IPCC SQ - %d REG] ::##\n", qId);
            DumpMemU32PerLine4Dw(printf, (uint32_t)(baseSqCfg + (qId * 0x80)), 0x20);

            printf("##:: [IPCC CQ - %d MGR] ::##\n", qId);
            printf("0x%x: 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n", cqMgr, cqMgr[0], cqMgr[1], cqMgr[2], cqMgr[3], cqMgr[4], cqMgr[5]);
            printf("##:: [IPCC CQ - %d REG] ::##\n", qId);
            DumpMemU32PerLine4Dw(printf, (uint32_t)(baseCqCfg + (qId * 0x80)), 0x20);

            if(qId < cIpccQueueIndexDirectOnly)
            {
                printf("##:: [IPCC MQ - %d REG] ::##\n", qId);
                DumpMemU32PerLine4Dw(printf, (uint32_t)(baseMqAddr + (qId * 0x80)), 0x10);
            }
        }
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief IPCC get queue context base address per queue.

    @param[in]  queueId             Queue index

    @return     IpccQueueCtx_t*      Register base address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static volatile IpccQueue_t* GetQueueContextAddress(uint32_t queueId)
{
    volatile IpccQueue_t* pQueueContext = NULL;

    if (queueId < cIpccInvalidQueueIndex)
    {
        uint32_t addr = (uint32_t)(&rIpcc.ipccQ0SqCfg);
        pQueueContext = (volatile IpccQueue_t*)(addr + queueId * 128);
    }

    return pQueueContext;
}

//-----------------------------------------------------------------------------
/**
    @brief  IPCC convert producer or consumer queue size.

    @param[in]  size        Queue size in byte

    @return     uint32_t    Queue size for register
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint32_t ConvertQueueSize(uint32_t size)
{
    return size == 32 ? 0:
            size == 64 ? 1:
            size == 128 ? 2:
            size == 256 ? 3:
            size == 512 ? 4:
            size == 1024 ? 5: 0xFF;
}

//-----------------------------------------------------------------------------
/**
    @brief  IPCC convert memory queue size.

    @param[in]  size        Queue size in byte

    @return     uint32_t    Queue size for register
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint32_t ConvertMemQueueSize(uint32_t size)
{
    return size == 64 ? 1:
            size == 128 ? 2:
            size == 256 ? 3:
            size == 512 ? 4:
            size == 1024 ? 5:
            size == 2048 ? 6:
            size == 4096 ? 7: 0;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the memory inforamtion.

    @param[in]  printf              stand for that the 'printf' function will be input as an input parameter
    @param[in]  address             start data address to dump
    @param[in]  dumpByteSize        byte size to dump

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DumpMemU32PerLine4Dw(IpccPrintf_t printf, uint32_t address, uint32_t dumpByteSize)
{
    uint32_t dwCount = 0, lineNum, lastLineDwNum;
    uint32_t itemPerLine = 4;
    uint32_t* pData = (uint32_t *)address;
    uint32_t i;

    dwCount = dumpByteSize / sizeof(uint32_t);
    lineNum = dwCount / itemPerLine;
    lastLineDwNum = dwCount % itemPerLine;

    for (i = 0 ; i <= lineNum ; i++ )
    {
        if (i == lineNum)
        {
            switch(lastLineDwNum)
            {
                case 1:
                    printf("0x%x: 0x%08x \n", (uint32_t)pData, *pData);
                    break;

                case 2:
                    printf("0x%x: 0x%08x 0x%08x \n", (uint32_t)pData, *pData, *(pData + 1));
                    break;

                case 3:
                    printf("0x%x: 0x%08x 0x%08x 0x%08x \n", (uint32_t)pData, *pData, *(pData + 1), *(pData + 2));
                    break;

                default:
                    break;
            }
        }
        else
        {
            printf("0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n", (uint32_t)pData, *pData, *(pData + 1), *(pData + 2), *(pData + 3));
            pData = pData + 4;
        }
   }
}

//-----------------------------------------------------------------------------
/**
 *  get ipcc complt interrupt bit index in interrupt status register by coreId.
 *
 *  @param[in]          void.
 *
 *  @return             IpccInterruptSource_t
 */
//-----------------------------------------------------------------------------
static uint32_t GetIntrCompltIdx(ClusterId_t clusterId,CoreId_t coreId)
{
    const uint32_t intrIdx[] =
    {
        cIpccIntrStatIdxCompltC0C0,cIpccIntrStatIdxCompltC0C1,cIpccIntrStatIdxCompltC0C2,cIpccIntrStatIdxCompltC0C3,//Cluster 0 core0~3
        cIpccIntrStatIdxCompltC1C0,cIpccIntrStatIdxCompltC1C1,cIpccIntrStatIdxCompltC1C2,cIpccIntrStatIdxCompltC1C3,//Cluster 1 core0~3
        cIpccIntrStatIdxCompltC2C0,cIpccIntrStatIdxCompltC2C1                                                       //Cluster 2 core0~1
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
        cIpccIntrStatUndregIdxC0C0,cIpccIntrStatUndregIdxC0C1,cIpccIntrStatUndregIdxC0C2,cIpccIntrStatUndregIdxC0C3,//Cluster 0 core0~3
        cIpccIntrStatUndregIdxC1C0,cIpccIntrStatUndregIdxC1C1,cIpccIntrStatUndregIdxC1C2,cIpccIntrStatUndregIdxC1C3,//Cluster 1 core0~3
        cIpccIntrStatUndregIdxC2C0,cIpccIntrStatUndregIdxC2C1                                                       //Cluster 2 core0~1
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
 *  get ipcc sbe/dbe mask bit index by coreId.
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
        cIpccSbeDbeMaskIdxC0C0,cIpccSbeDbeMaskIdxC0C1,cIpccSbeDbeMaskIdxC0C2,cIpccSbeDbeMaskIdxC0C3,//Cluster 0 core0~3
        cIpccSbeDbeMaskIdxC1C0,cIpccSbeDbeMaskIdxC1C1,cIpccSbeDbeMaskIdxC1C2,cIpccSbeDbeMaskIdxC1C3,//Cluster 1 core0~3
        cIpccSbeDbeMaskIdxC2C0,cIpccSbeDbeMaskIdxC2C1                                               //Cluster 2 core0~1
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
 *  get ipcc bus error mask bit index by coreId.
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
        cIpccBusErrorMaskIdxC0C0,cIpccBusErrorMaskIdxC0C1,cIpccBusErrorMaskIdxC0C2,cIpccBusErrorMaskIdxC0C3,//Cluster 0 core0~3
        cIpccBusErrorMaskIdxC1C0,cIpccBusErrorMaskIdxC1C1,cIpccBusErrorMaskIdxC1C2,cIpccBusErrorMaskIdxC1C3,//Cluster 1 core0~3
        cIpccBusErrorMaskIdxC2C0,cIpccBusErrorMaskIdxC2C1                                                   //Cluster 2 core0~1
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
 *  get ipcc undreg mask bit index by coreId.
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
        cIpccUndregMaskIdxC0C0,cIpccUndregMaskIdxC0C1,cIpccUndregMaskIdxC0C2,cIpccUndregMaskIdxC0C3,//Cluster 0 core0~3
        cIpccUndregMaskIdxC1C0,cIpccUndregMaskIdxC1C1,cIpccUndregMaskIdxC1C2,cIpccUndregMaskIdxC0C3,//Cluster 1 core0~3
        cIpccUndregMaskIdxC2C0,cIpccUndregMaskIdxC2C1                                               //Cluster 2 core0~1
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
 *  get ipcc cmd complt mask bit index by coreId.
 *
    @param[in]  clusterId:clusterID.
    @param[in]  coreId:   coreID.
 *
 *  @return             uint32_t
 */
//-----------------------------------------------------------------------------
static uint32_t GetCompltMaskIdx(ClusterId_t clusterId,CoreId_t coreId)
{
    const uint32_t intrMaskIdx[] =
    {
        cIpccCompltMaskIdxC0C0,cIpccCompltMaskIdxC0C1,cIpccCompltMaskIdxC0C2,cIpccCompltMaskIdxC0C3,//Cluster 0 core0~3
        cIpccCompltMaskIdxC1C0,cIpccCompltMaskIdxC1C1,cIpccCompltMaskIdxC1C2,cIpccCompltMaskIdxC1C3,//Cluster 1 core0~3
        cIpccCompltMaskIdxC2C0,cIpccCompltMaskIdxC2C1                                               //Cluster 2 core0~1
    };
    uint32_t idx = coreId + clusterId * cNumberOfCores;

    if(idx >= (sizeof(intrMaskIdx)/sizeof(uint32_t)))
    {
        return intrMaskIdx[0];
    }
    return intrMaskIdx[idx];
}
