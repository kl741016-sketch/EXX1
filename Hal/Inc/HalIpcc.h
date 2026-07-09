// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

/*******************************************************************************
*
* @file HalIpcc.h
*
* IPCC API and Data Struct Declaration
*
*******************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalFwQueueMgr.h"
#include "HalCpu.h"
#include "BuildCommon.h"
/*******************************************************************************
*                                                                              *
* Constant Definitions                                                         *
*                                                                              *
*******************************************************************************/

/*******************************************************************************
*                                                                              *
* Macros Definitions                                                           *
*                                                                              *
*******************************************************************************/
#define INVALID_IPCC_POINTER                        (0xFFFF)
#define INVAILD_IPCC_PARAM                          (0xFFFFFFFF)

#define IPCC_ENGINE_NUM                             28

#define HW_IPCC_DIRECT_INDIRECT_QUEUE_NUM           (512)
#define HW_IPCC_DIRECT_ONLY_QUEUE_NUM               (256)
#define IPCC_GET_TOTAL_QUEUE_SIZE(realQsize)        ((realQsize) + sizeof(HalFwQueueMgr_t)) //realQsize is Byte unit
#define IPCC_QUEUE_ALIGN                            (64)

typedef void (*IpccPrintf_t)(Cstr_t fmtStr, ...);

#define HALIPCC_PEEK_CQ_ENTRY(CQ_PTR, ENTRY_SIZE)                                                                                                                                                 \
({                                                                                                                                                                                                \
    uint32_t wrPtr = (CQ_PTR->queueMgr.cq.enPtrPost == 1) ? CQ_PTR->queueMgr.cq.ptrPost1.wrPtr : *(CQ_PTR->queueMgr.cq.noPtrPost.pHwWrPtr);                                                       \
    void *pEntry = NULL;                                                                                                                                                                          \
    if (!(((wrPtr < CQ_PTR->queueMgr.cq.fwRdPtr) && ((CQ_PTR->queueMgr.cq.queueSize - CQ_PTR->queueMgr.cq.fwRdPtr) + wrPtr < ENTRY_SIZE)) || (wrPtr - CQ_PTR->queueMgr.cq.fwRdPtr < ENTRY_SIZE))) \
    {                                                                                                                                                                                             \
        pEntry = (void *)((uint32_t)CQ_PTR + sizeof(HalFwQueueMgr64B_t) + CQ_PTR->queueMgr.cq.fwRdPtr);                                                                                           \
    }                                                                                                                                                                                             \
    pEntry;                                                                                                                                                                                       \
})

// #define HalIpcc_PopConsumerQueueEntry(HalFwQueueMgr64B_t* pQueueMgr, uint32_t entrySize)
#define HALIPCC_POP_CQ_ENTRY(CQ_PTR, ENTRY_SIZE) \
({ \
    uint32_t wrPtr = (CQ_PTR->queueMgr.cq.enPtrPost == 1) ? CQ_PTR->queueMgr.cq.ptrPost1.wrPtr : *(CQ_PTR->queueMgr.cq.noPtrPost.pHwWrPtr); \
    void* pEntry = NULL; \
    if (!(((wrPtr < CQ_PTR->queueMgr.cq.fwRdPtr) && ((CQ_PTR->queueMgr.cq.queueSize - CQ_PTR->queueMgr.cq.fwRdPtr) + wrPtr < ENTRY_SIZE)) || (wrPtr - CQ_PTR->queueMgr.cq.fwRdPtr < ENTRY_SIZE))) \
    { \
        pEntry = (void*)((uint32_t)CQ_PTR + sizeof(HalFwQueueMgr64B_t) + CQ_PTR->queueMgr.cq.fwRdPtr); \
        CQ_PTR->queueMgr.cq.fwRdPtr = (CQ_PTR->queueMgr.cq.fwRdPtr + ENTRY_SIZE) & CQ_PTR->queueMgr.cq.queueSizeMask; \
    } \
    pEntry; \
})

// uint32_t HalIpcc_UpdateConsumerQueueRdPtr(HalFwQueueMgr64B_t* pQueueMgr, uint32_t increment)
#define HALIPCC_UPDT_CQ_RDPTR(QMGR_PTR, SIZE) \
({ \
    QMGR_PTR->queueMgr.cq.hwRdPtr = (QMGR_PTR->queueMgr.cq.hwRdPtr + SIZE) & QMGR_PTR->queueMgr.cq.queueSizeMask; \
    *(QMGR_PTR->queueMgr.cq.pHwRdPtr) = QMGR_PTR->queueMgr.cq.hwRdPtr; \
    QMGR_PTR->queueMgr.cq.hwRdPtr; \
})

#define HALLIPCC_NEXT_ENTRY(IPC_INFO, IPC_TYPE, ENTRY)       \
    IPC_INFO.bufLen0 -= sizeof(IPC_TYPE);        \
    if (IPC_INFO.bufLen0 == 0)                   \
    {                                             \
        ENTRY = (IPC_TYPE *)IPC_INFO.pBufAddr1;  \
    }                                             \
    else                                          \
    {                                             \
        ENTRY++;                                  \
    }

// void* HalIpcc_RequestProducerQueueEntry(HalFwQueueMgr64B_t* pQueueMgr, uint32_t entrySize);
#define HALIPCC_REQ_PQ_ENTRY(QMGR, ENTRYSIZE) \
({ \
    uint32_t rdPtr = QMGR->queueMgr.sq.enPtrPost == 1 ? QMGR->queueMgr.sq.ptrPost1.rdPtr : *(QMGR->queueMgr.sq.noPtrPost.pHwRdPtr); \
    void* pEntry = NULL; \
    if (!(((QMGR->queueMgr.sq.fwWrPtr < rdPtr) && ((rdPtr - QMGR->queueMgr.sq.fwWrPtr) <= ENTRYSIZE)) || (((QMGR->queueMgr.sq.queueSize - QMGR->queueMgr.sq.fwWrPtr) + rdPtr) <= ENTRYSIZE))) \
    { \
        pEntry = (void*)((uint32_t)QMGR + sizeof(HalFwQueueMgr64B_t) + QMGR->queueMgr.sq.fwWrPtr); \
        QMGR->queueMgr.sq.fwWrPtr = (uint32_t)((QMGR->queueMgr.sq.fwWrPtr + ENTRYSIZE) & QMGR->queueMgr.sq.queueSizeMask); \
    } \
    pEntry; \
})

// uint32_t HalIpcc_UpdateProducerQueueWrPtr(HalFwQueueMgr64B_t* pQueueMgr, uint32_t increment);
// HalCpu_InsertDataMemoryBarrier();
#define HALIPCC_UPDT_PQ_WR_PTR(QMGR, INCREASE) \
({ \
    __asm volatile("DMB        \n"); \
    QMGR->queueMgr.sq.hwWrPtr = (QMGR->queueMgr.sq.hwWrPtr + INCREASE) & QMGR->queueMgr.sq.queueSizeMask; \
    *(QMGR->queueMgr.sq.pHwWrPtr) = QMGR->queueMgr.sq.hwWrPtr; \
    QMGR->queueMgr.sq.hwWrPtr; \
})


/*******************************************************************************
*                                                                              *
* Data type definitions: typedef, struct or class                              *
*                                                                              *
*******************************************************************************/
/// @brief IPCC Queue Index
typedef enum
{
    cIpccQueueIndexDirectAndIndirect = 0,                                                                    ///< Start queue index of Direct and Indirect mode
    cIpccQueueIndexDirectOnly        = cIpccQueueIndexDirectAndIndirect + HW_IPCC_DIRECT_INDIRECT_QUEUE_NUM,   ///< Start queue index of Direct-ONLY mode
    cIpccInvalidQueueIndex           = cIpccQueueIndexDirectOnly + HW_IPCC_DIRECT_ONLY_QUEUE_NUM               ///< Invalid queue index
} IpccQueueIndex_t;

/// @brief IPCC Queue type
typedef enum
{
    cIpccProducerQueue,                  ///< Producer queue
    cIpccConsumerQueue,                  ///< Consumer queue
    cIpccMemoryQueue                     ///< Memory queue
} IpccQueueType_t;

/// @brief IPCC Queue status
typedef enum
{
    cIpccQueueFull,                      ///< Queue full
    cIpccQueueEmpty,                     ///< Queue empty
    cIpccQueueNotFullEmpty,              ///< Queue neither full nor empty
    cIpccQueueStatusError                ///< Queue error status
} IpccQueueStatus_t;

/// @brief IPCC Producer/Consumer Queue Location
typedef enum
{
    cQueueLocationC0core0 = 0,          ///< CPU0 Core0 TCM
    cQueueLocationC0core1,              ///< CPU0 Core1 TCM
    cQueueLocationC0core2,              ///< CPU0 Core2 TCM
    cQueueLocationC0core3,              ///< CPU0 Core3 TCM

    cQueueLocationC1core0,              ///< CPU1 Core0 TCM
    cQueueLocationC1core1,              ///< CPU1 Core1 TCM
    cQueueLocationC1core2,              ///< CPU1 Core2 TCM
    cQueueLocationC1core3,              ///< CPU1 Core3 TCM

    cQueueLocationM7core0,              ///< M7 Core0 TCM
    cQueueLocationM7core1               ///< M7 Core1 TCM
} IpccQueueLocation_t;

/// @brief IPCC Memory Queue Location
typedef enum
{
    cQueueLocationIdsWindow0 = 0,       ///< IDS Window #0
    cQueueLocationIdsWindow1,           ///< IDS Window #1
    cQueueLocationIdsWindow2,           ///< IDS Window #2
    cQueueLocationIdsWindow3,           ///< IDS Window #3

    cQueueLocationDdrWindow0,           ///< DDR Window #0
    cQueueLocationDdrWindow1,           ///< DDR Window #1
    cQueueLocationDdrWindow2,           ///< DDR Window #2
    cQueueLocationDdrWindow3            ///< DDR Window #3
} IpccMemQueueLocation_t;

/// IPCC queue size
typedef enum
{
    cQueueSize32B   = 32,               ///< Queue size 32 bytes
    cQueueSize64B   = 64,               ///< Queue size 64 bytes
    cQueueSize128B  = 128,              ///< Queue size 128 bytes
    cQueueSize256B  = 256,              ///< Queue size 256bytes
    cQueueSize512B  = 512,              ///< Queue size 512 bytes
    cQueueSize1024B = 1024              ///< Queue size 1024 bytes
} IpccQueueSize_t;

/// IPCC memory queue size
typedef enum
{
    cMemQueueSize64B   = 64,            ///< Memory Queue size 64 bytes
    cMemQueueSize128B  = 128,           ///< Memory Queue size 128 bytes
    cMemQueueSize256B  = 256,           ///< Memory Queue size 256bytes
    cMemQueueSize512B  = 512,           ///< Memory Queue size 512 bytes
    cMemQueueSize1024B = 1024,          ///< Memory Queue size 1024 bytes
    cMemQueueSize2048B = 2048,          ///< Memory Queue size 2048 bytes
    cMemQueueSize4096B = 4096           ///< Memory Queue size 4096 bytes
} IpccMemQueueSize_t;

/// @brief IPCC Monitor block select
typedef enum IpccMonBlk_t
{
    cMcodBlk = 0,                  ///< MCOD block
    cMcIpccBlk,                    ///< MC_IPCC block
    cMc0AcpBlk,                    ///< MC0_ACP block
    cMc0CmdBlk,                    ///< MC0_CMD block
    cMc1AcpBlk,                    ///< MC1_ACP block
    cMc1CmdBlk,                    ///< MC1_CMD block
} IpccMonBlk_t;


/// @brief IPCC Interrupt Type
typedef enum
{
    IPCC_IRQ_CMDCOMPTLT,
    IPCC_IRQ_BUS_ERR,
    IPCC_IRQ_PARITY_INTR,
    IPCC_IRQ_UNDRED,
} IpccIrqType_t;


///@brief ipcc ecc interrupt type
typedef enum
{
    cIpccInterruptTypeComplt          = (0x00),         ///< ipcc cmd complete interrupt.
    cIpccInterruptTypeBusError,                         ///< ipcc bus error interrupt.
    cIpccInterruptTypeUndreg,                           ///< ipcc undreg error interrupt.
    cIpccInterruptTypeSbe,                              ///< ipcc single bit error interrupt,only used for B0
    cIpccInterruptTypeDbe,                              ///< ipcc double bit error interrupt,only used for B0
    cNumberOfIpccInterruptType,                         ///< number of ipcc interrupt type
}IpccInterruptType_t;

///@brief ipcc ecc error type,only used for B0.
typedef enum
{
    cIpccEccErrorTypeSbe               = (0x00),        ///< ecc single bit error.
    cIpccEccErrorTypeDbe,                               ///< ecc double bit error.
}IpccEccErrorType_t;

///@brief ipcc sram_dout range for injecting error,only used for B0.
typedef enum
{
    cIpccSramDout00                    = (0x00),        ///< for sbe,flip sram_dout[0]; for dbe,flip sram_dout[1:0].
    cIpccSramDout64,                                    ///< for sbe,flip sram_dout[64];for dbe,flip sram_dout[65:64].
}IpccEccSramdout_t;

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

///@brief ipcc interrupt status bitmap.
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t intrCompltStatus   :1;      ///< BIT [0] cmd complete interrupt status
        uint32_t intrBusErrorStatus :1;      ///< BIT [1] bus error interrupt status
        uint32_t intrUndregStatus   :1;      ///< BIT [2] undreg interrupt status
        uint32_t intrSbeStatus      :1;      ///< BIT [3] sbe interrupt status,only used for B0
        uint32_t intrDbeStatus      :1;      ///< BIT [4] deb interrupt status,only used for B0
        uint32_t intrReservedStatus :27;     ///< BIT [31:5] RSVD
    } b;
} IpccIntrStatusBitmap_t;

///@brief dbe and sbe error Information,only used for B0.
typedef struct
{
    uint32_t lHitm2Sram00:1;    ///< ECC Error Hit flag for mem256x103 sram_dout[63:0],  Latched the first sbe/dbe Bit Error.
    uint32_t lHitm2Sram64:1;    ///< ECC Error Hit flag for mem256x103 sram_dout[86:64], Latched the first sbe/dbe Bit Error.
    uint32_t lHitm5Sram00:1;    ///< ECC Error Hit flag for mem512x142 sram_dout[63:0],  Latched the first sbe/dbe Bit Error.
    uint32_t lHitm5Sram64:1;    ///< ECC Error Hit flag for mem512x142 sram_dout[125:64],Latched the first sbe/dbe Bit Error.
    uint32_t hitm2Sram00:1;     ///< ECC Error Hit flag for mem256x103 sram_dout[63:0],  sbe/dbe Error Status.
    uint32_t hitm2Sram64:1;     ///< ECC Error Hit flag for mem256x103 sram_dout[86:64], sbe/dbe Error Status.
    uint32_t hitm5Sram00:1;     ///< ECC Error Hit flag for mem512x142 sram_dout[63:0],  sbe/dbe Error Status.
    uint32_t hitm5Sram64:1;     ///< ECC Error Hit flag for mem512x142 sram_dout[125:64],sbe/dbe Error Status.
    uint32_t eccData:16;        ///< the ECC of data
    uint32_t reserved:8;        ///< reserved for used.

    uint32_t qid:16;            ///< QID (the sram address) when the first dbe or sbe occurrence.
    uint32_t hitCnt:16;         ///< Ecc Error Counter.

    uint32_t eccCData0;         ///< Dbe_sbe_corrected data[31:0]
    uint32_t eccCData1;         ///< Dbe_sbe_corrected data[63:32]
    uint32_t eccCData2;         ///< Dbe_sbe_corrected data[95:64] (Q <= 511: Dbe_sbe_crdata[95:64],Q >= 512: {9’h0, dbe_sbe_crdata[86:64]})
    uint32_t eccCData3;         ///< Dbe_sbe_corrected data[125:96](Q <= 511: {2’h0, dbe_sbe_crdata[125:96]},Q >= 512: 32’h0)
}IpccEccErrorInfo_t;
/// Firmware local information type
typedef struct
{
    uint32_t qId                :10;    ///< Queue ID
    IpccQueueType_t qType       : 2;    ///< Queue Type
    uint32_t qLoc               : 4;    ///< queue location IpccQueueLocation_t or IpccMemQueueLocation_t
    uint32_t ptrPostEn          : 1;    ///< Pointer posting enable, only available for SQ/CQ
    uint32_t rsvd0              :15;    ///< Reserved

    uint32_t entrySize          : 8;    ///< Entry size in byte
    uint32_t qSize              :13;    ///< Queue Size in byte, SQ/CQ: 32B,64B,128B,256B,512B,1024B, MQ:64B,128B,...,4096B
    uint32_t qIrqEnable         : 1;    ///< Enable queue IRQ feature
    uint32_t rsvd1              :10;    ///< Reserved
} IpccQueueInfo_t;
COMPILE_ASSERT((2 * 4) == sizeof(IpccQueueInfo_t), "sizeof(IpccQueueInfo_t) shall be (2 * 4) bytes!");
///  @brief offset 0x00 SQ Configuration
typedef union
{
    uint32_t all;                               ///< All bits.
    struct
    {
        uint32_t POINTER_POSTING_ENABLE : 1;    ///<BIT [0] Pointer Posting Enable
        uint32_t RSVD                   :31;    ///<BIT [31:1] Reserved
    } b;
} IpcSqCfg_t;

///  @brief offset 0x04 SQ Control
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t RESET          : 1;        ///<BIT [0] Reset
        uint32_t RSVD           :31;        ///<BIT [31:1] Reserved
    } b;
} IpcSqCtrl_t;

///  @brief offset 0x08 SQ Status
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t EMPTY          : 1;        ///<BIT [0] Empty
        uint32_t FULL           : 1;        ///<BIT [1] Full
        uint32_t RSVD           :30;        ///<BIT [31:2] Reserved
    } b;
} IpcSqStatus_t;

///  @brief offset 0x0C SQ Base Address
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t BASE_ADDR      : 18;       ///<BIT [17:0] SQ Base Address
        uint32_t LOCATION       : 4;        ///<BIT [21:18] SQ Location
        uint32_t RSVD           :10;        ///<BIT [31:22] Reserved
    } b;
} IpcSqBaseAddr_t;

///  @brief offset 0x10 SQ Size
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t SIZE           : 3;        ///<BIT [2:0] Size
        uint32_t RSVD           :29;        ///<BIT [31:3] Reserved
    } b;
} IpcSqSize_t;

///  @brief offset 0x14 SQ Write Pointer
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t WR_PTR         :10;        ///<BIT [9:0] SQ Write Pointer
        uint32_t RSVD           :22;        ///<BIT [31:10] Reserved
    } b;
} IpcSqWrPtr_t;

///  @brief offset 0x18 SQ Read Pointer
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t RD_PTR         :10;        ///<BIT [9:0] SQ Read Pointer
        uint32_t RSVD           :22;        ///<BIT [31:10] Reserved
    } b;
} IpcSqRdPtr_t;

/// @brief offset 0x1C SQ CMD Complete Interrupt Enable
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMDCOMPLT_INT_EN         :1;      ///<BIT [0] SQ_CMDCOMPLT_INT_EN
        uint32_t CMDCOMPLT_INT_EN_RSVD    :31;     ///<BIT [31:1] SQ_CMDCOMPLT_INT_EN_RSVD
    } b;
} IpcSqCmdCompltIntEn_t;

/// @brief IPCC Producer Queue attribute
typedef struct IpcSq_t
{
    IpcSqCfg_t sqCfg;
    IpcSqCtrl_t sqCtrl;
    IpcSqStatus_t sqStatus;

    IpcSqBaseAddr_t sqBaseAddr;
    IpcSqSize_t sqSize;
    IpcSqWrPtr_t sqWrPtr;
    IpcSqRdPtr_t sqRdPtr;
    IpcSqCmdCompltIntEn_t sqCmdCompltIntEn;
    uint32_t rsvd;
} IpcSq_t;

///  @brief offset 0x24 CQ Configuration
typedef union
{
    uint32_t all;                               ///< All bits.
    struct
    {
        uint32_t POINTER_POSTING_ENABLE : 1;    ///<BIT [0] Pointer Posting Enable
        uint32_t RSVD                   :31;    ///<BIT [31:1] Reserved
    } b;
} IpcCqCfg_t;

///  @brief offset 0x28 CQ Control
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t RESET          : 1;        ///<BIT [0] Reset
        uint32_t RSVD           :31;        ///<BIT [31:1] Reserved
    } b;
} IpcCqCtrl_t;

///  @brief offset 0x2C CQ Status
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t EMPTY          : 1;        ///<BIT [0] Empty
        uint32_t FULL           : 1;        ///<BIT [1] Full
        uint32_t RSVD           :30;        ///<BIT [31:2] Reserved
    } b;
} IpcCqStatus_t;

///  @brief offset 0x30 CQ Base Address
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t BASE_ADDR      : 18;       ///<BIT [17:0] SQ Base Address
        uint32_t LOCATION       : 4;        ///<BIT [21:18] SQ Location
        uint32_t RSVD           :10;        ///<BIT [31:22] Reserved
    } b;
} IpcCqBaseAddr_t;

///  @brief offset 0x34 CQ Size
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t SIZE           : 3;        ///<BIT [2:0] Size
        uint32_t RSVD           :29;        ///<BIT [31:3] Reserved
    } b;
} IpcCqSize_t;

///  @brief offset 0x38 CQ Write Pointer
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t WR_PTR         :10;        ///<BIT [9:0] SQ Write Pointer
        uint32_t RSVD           :22;        ///<BIT [31:10] Reserved
    } b;
} IpcCqWrPtr_t;

///  @brief offset 0x3C CQ Read Pointer
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t RD_PTR         :10;        ///<BIT [9:0] SQ Read Pointer
        uint32_t RSVD           :22;        ///<BIT [31:10] Reserved
    } b;
} IpcCqRdPtr_t;

/// @brief offset 0x40 CQ CMD Complete Interrupt Enable
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMDCOMPLT_INT_EN         :1;      ///<BIT [0] CQ_CMDCOMPLT_INT_EN
        uint32_t CMDCOMPLT_INT_EN_RSVD    :31;     ///<BIT [31:1] CQ_CMDCOMPLT_INT_EN_RSVD
    } b;
} IpcCqCmdCompltIntEn_t;

/// @brief IPCC Consumer Queue attribute
typedef struct IpcCq_t
{
    IpcCqCfg_t cqCfg;
    IpcCqCtrl_t cqCtrl;
    IpcCqStatus_t cqStatus;

    IpcCqBaseAddr_t cqBaseAddr;
    IpcCqSize_t cqSize;
    IpcCqWrPtr_t cqWrPtr;
    IpcCqRdPtr_t cqRdPtr;
    IpcCqCmdCompltIntEn_t cqCmdCompltIntEn;
    uint32_t rsvd;
} IpcCq_t;

///  @brief offset 0x48 MQ Base Address
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t BASE_ADDR      :18;        ///<BIT [17:0] SQ Base Address
        uint32_t LOCATION       : 4;        ///<BIT [21:18] SQ Location
        uint32_t RSVD           :10;        ///<BIT [31:22] Reserved
    } b;
} IpcMqBaseAddr_t;

///  @brief offset 0x4C MQ Size
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t SIZE           : 3;        ///<BIT [2:0] Size
        uint32_t RSVD           :29;        ///<BIT [31:3] Reserved
    } b;
} IpcMqSize_t;

///  @brief offset 0x50 MQ Write Pointer
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t WR_PTR         :12;        ///<BIT [11:0] MQ Write Pointer
        uint32_t RSVD           :20;        ///<BIT [31:12] Reserved
    } b;
} IpcMqWrPtr_t;

///  @brief offset 0x54 MQ Read Pointer
typedef union
{
    uint32_t all;                           ///< All bits.
    struct
    {
        uint32_t RD_PTR         :12;        ///<BIT [11:0] MQ Read Pointer
        uint32_t RSVD           :20;        ///<BIT [31:12] Reserved
    } b;
} IpcMqRdPtr_t;

/// @brief IPCC Memory Queue attribute
typedef struct IpcMq_t
{
    IpcMqBaseAddr_t mqBaseAddr;
    IpcMqSize_t mqSize;
    IpcMqWrPtr_t mqWrPtr;
    IpcMqRdPtr_t mqRdPtr;
} IpcMq_t;

/// @brief IPCC queue context table information
typedef struct IpccQueue_t
{
    IpcSq_t sq;
    IpcCq_t cq;
    IpcMq_t mq;
} IpccQueue_t;





typedef enum IpccInterruptBit_t
{
    cIpccCommandCompletionM7Core0Bit       = BIT(0),    ///< Command completion interrupt M7Cluster2Core0 status bit.
    cIpccCommandCompletionM7Core1Bit       = BIT(1),    ///< Command completion interrupt M7Cluster2Core1 status bit.
    cIpccReservedBit2                      = BIT(2),    ///< Reserved.
    cIpccReservedBit3                      = BIT(3),    ///< Reserved.
    cIpccCommandCompletionCluster0Core0Bit = BIT(4),    ///< Command completion interrupt R8Cluster0Core0 status bit.
    cIpccCommandCompletionCluster0Core1Bit = BIT(5),    ///< Command completion interrupt R8Cluster0Core1 status bit.
    cIpccCommandCompletionCluster0Core2Bit = BIT(6),    ///< Command completion interrupt R8Cluster0Core2 status bit.
    cIpccCommandCompletionCluster0Core3Bit = BIT(7),    ///< Command completion interrupt R8Cluster0Core3 status bit.
    cIpccCommandCompletionCluster1Core0Bit = BIT(8),    ///< Command completion interrupt R8Cluster1Core0 status bit.
    cIpccCommandCompletionCluster1Core1Bit = BIT(9),    ///< Command completion interrupt R8Cluster1Core1 status bit.
    cIpccCommandCompletionCluster1Core2Bit = BIT(10),   ///< Command completion interrupt R8Cluster1Core2 status bit.
    cIpccCommandCompletionCluster1Core3Bit = BIT(11),   ///< Command completion interrupt R8Cluster1Core3 status bit.
    cIpccBusErrIntr                        = BIT(12),   ///< Bus error interrupt.
    cIpccParityIntr                        = BIT(13),   ///< Parity interrupt.
    cIpccC0C0UndregFlag                    = BIT(14),   ///< CPU access of undefined register.
    cIpccC0C1UndregFlag                    = BIT(15),   ///< CPU access of undefined register.
    cIpccC0C2UndregFlag                    = BIT(16),   ///< CPU access of undefined register.
    cIpccC0C3UndregFlag                    = BIT(17),   ///< CPU access of undefined register.
    cIpccC1C0UndregFlag                    = BIT(18),   ///< CPU access of undefined register.
    cIpccC1C1UndregFlag                    = BIT(19),   ///< CPU access of undefined register.
    cIpccC1C2UndregFlag                    = BIT(20),   ///< CPU access of undefined register.
    cIpccC1C3UndregFlag                    = BIT(21),   ///< CPU access of undefined register.
    cIpccMc0UndregFlag                     = BIT(22),   ///< CPU access of undefined register.
    cIpccMc1UndregFlag                     = BIT(23),   ///< CPU access of undefined register.
    cMc0Dma0UndregFlag                     = BIT(24),   ///< CPU access of undefined register.
    cMc0Dma1UndregFlag                     = BIT(25),   ///< CPU access of undefined register.
    cMc1Dma0UndregFlag                     = BIT(26),   ///< CPU access of undefined register.
    cMc1Dma1UndregFlag                     = BIT(27),   ///< CPU access of undefined register.
}IpccInterruptBit_t;
/*******************************************************************************
*                                                                              *
* Exported variable reference                                                  *
*                                                                              *
*******************************************************************************/

/*******************************************************************************
*                                                                              *
* Exported function reference                                                  *
*                                                                              *
*******************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Reset IPCC engine, firmware need to call to poll reset completed.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIpcc_Reset(void);

//-----------------------------------------------------------------------------
/**
    @brief check if reset completed.

    @param[in]  void

    @return     bool                true: completed
                                    false: in progress
**/
//-----------------------------------------------------------------------------
bool HalIpcc_IsResetCompleted(void);

//-----------------------------------------------------------------------------
/**
    @brief Clear engine assignment, then IPCC not work on the specified core, before assign engine to the core, recommend to clear the default assignment.

    @param[in]  clusterId           cluster ID
    @param[in]  coreId              core ID within cluster

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIpcc_ClearEngineAssignment(ClusterId_t clusterId, CoreId_t coreId);

//-----------------------------------------------------------------------------
/**
    @brief Clear IPCC interrupt.

    @param[in]  clusterId           cluster ID
    @param[in]  coreId              core ID within cluster
    @param[in]  irqType             irqType

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIpcc_ClearIrq(ClusterId_t clusterId, CoreId_t coreId, IpccIrqType_t irqType);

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
Error_t HalIpcc_AssignEngine(ClusterId_t clusterId, CoreId_t coreId, uint32_t engineId);

//-----------------------------------------------------------------------------
/**
    @brief  IPCC configure the Queue (SQ/CQ/MQ).

    @param[in]  qInfo           Queue information including queue id, size, etc.
    @param[in]  pQueueMgr       FW queue manager which has queue header and queue buffer.

    @return     Error_t         returns a error code.
                                cEcNoError            : No Error
                                cEcOutOfRange         : entryCount(qid) is out of range
                                cEcQueueInvalidSize   : qSize is not supported
                                cEcQueueInvalidLocation    : qLoc  is unsupported
                                cEcNotAligned         : queueBase or pQueueMgr is DW unaligned
                                cEcQueueEntrySizeNotAligned: Queuesize % Entrysize != 0
**/
//-----------------------------------------------------------------------------
Error_t HalIpcc_InitQueue(IpccQueueInfo_t qInfo, HalFwQueueMgr64B_t* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief IPCC Enable/Disable. Before firmware enable IPCC, firmware have to
           set up all allocated producer and consumer queue context.

    @param[in]  enable   True or false

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIpcc_Enable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Check if IPCC is enabled. Before firmware enable IPCC, firmware have to
           set up all allocated producer and consumer queue context.

    @param[in]  N/A

    @return     bool        true: enabled
                            false: not enabled
**/
//-----------------------------------------------------------------------------
bool HalIpcc_IsEnabled(void);

//-----------------------------------------------------------------------------
/**
    @brief IPCC IRQ Enable/Disable.

    @param[in]  clusterId           cluster ID
    @param[in]  coreId              core ID within cluster
    @param[in]  irqType             irqType

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIpcc_EnableIrq(ClusterId_t clusterId, CoreId_t coreId, IpccIrqType_t irqType);

//-----------------------------------------------------------------------------
/**
    @brief IPCC set the memory queue window.

    @param[in]  windowId        Memory queue window ID
    @param[in]  windowAddr      Memory queue window Address

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIpcc_SetMemWindow(IpccMemQueueLocation_t windowId, uint32_t windowAddr);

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
Error_t HalIpcc_QueueReset(uint32_t hwQid, IpccQueueType_t qt);

//-----------------------------------------------------------------------------
/**
    @brief request one entry from the Producer queue

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  entrySize       Entry Size to be requested, Byte Unit

    @return     void*           returns a pointer to the available IPCC queue entry
                                NULL: entrySize is unaligned with 4 bytes (UT check) or
                                      pQueueMgr is NULL(UT check) or
                                      queue status is full, no avaliable entry
**/
//-----------------------------------------------------------------------------
void* HalIpcc_RequestProducerQueueEntry(HalFwQueueMgr64B_t* pQueueMgr, uint32_t entrySize);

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
// uint32_t HalIpcc_RequestProducerQueueEntries(HalFwQueueMgr64B_t* pQueueMgr, uint32_t reqSize, HalFwAvailBufAddr_t* pAvailInfo);
uint32_t HalIpcc_RequestProducerQueueEntries(HalFwQueueMgr64B_t *pQueueMgr, uint32_t reqSize, uint32_t entrySize, HalFwAvailBufAddr_t *pAvailInfo);
//-----------------------------------------------------------------------------
/**
    @brief IPCC update producer write pointer.

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  increment       size in byte

    @return     uint32_t        returns current write pointer or
                                INVAILD_IPCC_PARAM: if 'pQueueMgr' is NULL(UT check)
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_UpdateProducerQueueWrPtr(HalFwQueueMgr64B_t* pQueueMgr, uint32_t increment);

//-----------------------------------------------------------------------------
/**
    @brief Consumer pop the queue entry from the IPCC queue

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  entrySize       size in byte

    @return     void*           returns the pointer of the entry
                                NULL: if 'pQueueMgr' is NULL(UT check)
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void* HalIpcc_PopConsumerQueueEntry(HalFwQueueMgr64B_t* pQueueMgr, uint32_t entrySize);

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
// uint32_t HalIpcc_PopConsumerQueueEntries(HalFwQueueMgr64B_t* pQueueMgr, HalFwAvailBufAddr_t* pAvailInfo);
#if _CPU_FUNC_ != CPU_FUNC_EXTRA_MAIN
uint32_t HalIpcc_PopConsumerQueueEntries(HalFwQueueMgr64B_t *pQueueMgr, HalFwAvailBufAddr_t *pAvailInfo, uint32_t entrySize, uint32_t maxByteCount);

// uint32_t HalIpcc_PopConsumerQueueEntries(HalFwQueueMgr64B_t *pQueueMgr, HalFwAvailBufAddr_t *pAvailInfo, uint32_t maxByteCount);
#endif
//-----------------------------------------------------------------------------
/**
    @brief IPCC update consumer queue read pointer.

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  increment       Target Read pointer in byte (aligned to queue entry)

    @return     uint32_t        returns read pointer or
                                INVAILD_IPCC_PARAM: if 'pQueueMgr' is NULL(UT check)
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_UpdateConsumerQueueRdPtr(HalFwQueueMgr64B_t *pQueueMgr, uint32_t increment);

//-----------------------------------------------------------------------------
/**
    @brief IPCC recall producer queue firmware write pointer.

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  decrement       Target write pointer in byte (aligned to queue entry)

    @return     uint32_t        returns write pointer or
                                INVAILD_IPCC_PARAM: if 'pQueueMgr' is NULL(UT check)
**/
//-----------------------------------------------------------------------s------
uint32_t HalIpcc_RecallProducerQueueFwWrPtr(HalFwQueueMgr64B_t *pQueueMgr, uint32_t decrement);
//-----------------------------------------------------------------------------
/**
    @brief IPCC recall consumer queue firmware read pointer.

    @param[in]  pQueueMgr       FW queue manager
    @param[in]  decrement       Target Read pointer in byte (aligned to queue entry)

    @return     uint32_t        returns read pointer or
                                INVAILD_IPCC_PARAM: if 'pQueueMgr' is NULL(UT check)
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_RecallConsumerQueueFwRdPtr(HalFwQueueMgr64B_t* pQueueMgr, uint32_t decrement);

//-----------------------------------------------------------------------------
/**
    @brief IPCC get queue status.               - debug purpose

    @param[in]  hwQid               Hardware Queue ID
    @param[in]  qt                  Queue type should be producer queue or consumer queue

    @return     IpccQueueStatus_t    Ipc Queue full/empty or Not full/empty
**/
//-----------------------------------------------------------------------------
// IpccQueueStatus_t HalIpcc_GetQueueStatus(uint32_t hwQid, IpccQueueType_t qt);

//-----------------------------------------------------------------------------
/**
    @brief IPCC get producer queue write pointer - debug purpose.

    @param[in]  qid         Producer queue id

    @return     uint32_t    returns write pointer or INVALID_IPCC_POINTER
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetProducerQueueWrPtr(uint32_t qid);

//-----------------------------------------------------------------------------
/**
    @brief IPCC get producer queue write pointer - debug purpose.

    @param[in]  qid         Producer queue user id

    @return     uint32_t    returns read pointer  or INVALID_IPCC_POINTER
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetProducerQueueRdPtr(uint32_t qid);

//-----------------------------------------------------------------------------
/**
    @brief IPCC get consumer queue write pointer - debug purpose.

    @param[in]  qid         Consumer queue user id

    @return     uint32_t    returns write pointer or INVALID_IPCC_POINTER
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetConsumerQueueWrPtr(uint32_t qid);

//-----------------------------------------------------------------------------
/**
    @brief IPCC get consumer queue read pointer - debug purpose.

    @param[in]  qid         Consumer queue user id

    @return     uint32_t    returns read pointer or INVALID_IPCC_POINTER
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetConsumerQueueRdPtr(uint32_t qid);

//-----------------------------------------------------------------------------
/**
    @brief IPCC get memory queue write pointer - debug purpose.

    @param[in]  qid         Memory queue user id

    @return     uint32_t    returns write pointer or INVALID_IPCC_POINTER
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetMemoryQueueWrPtr(uint32_t qid);

//-----------------------------------------------------------------------------
/**
    @brief IPCC get memory queue read pointer - debug purpose.

    @param[in]  qid         Memory queue user id

    @return     uint32_t    returns read pointer or INVALID_IPCC_POINTER
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetMemoryQueueRdPtr(uint32_t qid);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the IPCC producer queue current available entry size.

    @param[in]  pQueueMgr       Queue manager.

    @return                     0xFFFFFFFF:input pointer is null
                                others:The available entry Size,byte Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetProducerQueueAvailableSize(HalFwQueueMgr64B_t const* pQueueMgr);
ATTR_ALWAYS_INLINE uint32_t HalIpcc_GetProducerQueueEntry(HalFwQueueMgr64B_t* pQueueMgr, uint32_t entrySize);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the IPCC Consumer Queue current available entry size.

    @param[in]  pQueueMgr       Queue manager.

    @return                     0xFFFFFFFF:input pointer is null
                                others:The available entry Size,byte Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetConsumerQueueAvailableSize(HalFwQueueMgr64B_t const* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for select the IPCC monitor block. (debug purpose).

    @param[in]  block       Monitor block select.

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalIpcc_SetMontiorBlk(IpccMonBlk_t block);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for select the IPCC monitor bus. (debug purpose).

    @param[in]  value       The value set for IPCC monitor bus. The range is between 0 to 15.

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalIpcc_SetMontiorBus(uint32_t vlaue);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the IPCC debug control signal. (debug purpose).

    @param[in]  void

    @return                     uint32_t:debug signal value.

**/
//-----------------------------------------------------------------------------
uint32_t HalIpcc_GetDebugCtrlSignal(void);

//-----------------------------------------------------------------------------
/**
    @brief Enable the interrupt of the IPCC

    @return     void
**/
//----------------------------------------------------------------------------
Error_t HalIpcc_EnableInterrupt(IpccInterruptType_t intrType,ClusterId_t clusterId,CoreId_t coreId,bool state);

//-----------------------------------------------------------------------------
/**
    @brief Disable the interrupt of the IPCC

    @return     void
**/
//----------------------------------------------------------------------------
void HalIpcc_DisableInterrupt(void);

//-----------------------------------------------------------------------------
/**
    @brief  Get the value of interrupt status of IPCC

    @param[in]  void

    @return     uint32_t        return the value of interrupt status
**/
//-----------------------------------------------------------------------------
IpccIntrStatusBitmap_t HalIpcc_GetInterruptStatus(ClusterId_t clusterId,CoreId_t coreId);

//-----------------------------------------------------------------------------
/**
    @brief Clear specific IPCC interrupt.

    @return     void
**/
//-----------------------------------------------------------------------------
//void HalIpcc_ClearStatus(uint32_t irqId);

//-----------------------------------------------------------------------------
/**
    @brief This API is used for IPCC queue information dumpping.

    @param[in]  printf      debug printf function.

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalIpcc_DebugDump(IpccPrintf_t );

#ifdef __cplusplus
}
#endif

ATTR_ALWAYS_INLINE uint32_t HalIpcc_PeekProducerQueueEntry(HalFwQueueMgr64B_t* pQueueMgr, uint32_t entrySize);
uint32_t HalIpcc_PeekConsumerQueueEntry(HalFwQueueMgr64B_t* pQueueMgr, uint32_t entrySize);