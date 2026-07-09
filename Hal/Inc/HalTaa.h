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
/***********************************************************************************
*
* @file HalTaa.h
*
* <Pure HAL API definition for Taa(Table Access Assist) HW control>
*
***********************************************************************************/

#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalFwQueueMgr.h"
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
#define INVALID_TAA_POINTER                         (0xFFFF)
#define INVAILD_TAA_PARAM                           (0xFFFFFFFF)

#define LIST_LENGTH_MAX                              0x20         /// support the max entries for list-based access
#define LIST_LENGTH_MIN                              0x01         /// support the min entries for list-based access
#define TAA_GET_TOTAL_QUEUE_SIZE(realQsize)          ((realQsize) + sizeof(HalFwQueueMgr_t)) //realQsize is Byte unit
#define TAA_QUEUE_ALIGN                              64

#define TAA_SQ_ENTRY_LEN                             0x20         ///< TAA submission queue entry length(8 * 4 BYTE)
#define TAA_FAST_COUNTER_SQ_ENTRY_LEN                0x10         ///< TAA fast communication counter queue entry length(4 * 4 BYTE)
#define TAA_CQ_ENTRY_LEN                             0x08         ///< TAA completion queue entry length(2 * 4 BYTE)
/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
///@brief Table Access Assist Descriptor Function Encoding
typedef enum
{
    cTaaRandomWrite,                                    ///< Random Write Function
    cTaaRandomRead,                                     ///< Random Read Function
    cTaaRandomExchange,                                 ///< Random Exchange Function
    cTaaListWrite,                                      ///< Write List Function
    cTaaListRead,                                       ///< Read List Function
    cTaaListExchange,                                   ///< List Exchange Function
    cTaaListTestCheck,                                  ///< Test and Check List Function
    cTaaListTestSet,                                    ///< Test and Set List Function
    cTaaClear,                                          ///< Conmmunication Counter Clear Threshold Alert Message Flag
    cTaaIncrement,                                      ///< Conmmunication Counter Increment Function
    cTaaDecrement,                                      ///< Conmmunication Counter Decrement Function
    cTaaLoad,                                           ///< Conmmunication Counter Load Function
    cTaaTestListSetReturn,                              ///< Test Set Return List Function only for Queue mode
    cTaaTestRandomSetReturn,                            ///< Random Test Set Return Function only for Queue mode
    cTaaFuncEncEnd
} TaaFuncEncoding_t;

///@brief Table Access Assist Submission Queue Command Descriptor
typedef union
{
    uint32_t dw[8];
    struct
    {
        ///dw 0
        uint32_t FUNCTION                           : 8; ///< BIT[ 7: 0] Random or List Function Encoding:
        uint32_t RSVD                               : 2; ///< BIT[ 9: 8] Reserved
        uint32_t LIST_LEN                           : 6; ///< BIT[15:10] List Length. (used only in List functions), range from 1 to 32.
        uint32_t CMD_ID                             :16; ///< BIT[31:16] TAA Command ID.

        ///dw 1
        uint32_t ADDR_0;                                 ///< BIT[31: 0]: Random/List Address 0

        ///dw 2
        uint32_t ADDR_1;                                 ///< BIT[63:32] Random/List Address 1

        ///dw 3
        uint32_t ADDR_2;                                 ///< BIT[31: 0] Random/List Address 2

        ///dw 4
        uint32_t ADDR_0_HI                          : 8; ///< BIT[ 7: 0] Random/List Address 0 high BIT[39:32]
        uint32_t ADDR_1_HI                          : 8; ///< BIT[15: 8] Random/List Address 1 high BIT[39:32]
        uint32_t ADDR_2_HI                          : 8; ///< BIT[23:16] Random/List Address 2 high BIT[39:32]
        uint32_t ADDR_3_HI                          : 8; ///< BIT[31:24] Random/List Address 3 high BIT[39:32]

        ///dw 5
        uint32_t WR_RD_DATA_OR_MASK;                     ///< When the function is random function, this field specifies the Write Data for Random Write Function.
                                                         ///< When the function is Test Set List, Test Check List, Test Set Return List or Random Test Set Return,
                                                         ///< this field is used as a 32 bit mask the compare between the entries in the DDR with the entry provided
                                                         ///< by firmware either from the command descriptor for from the list.

        ///dw 6
        uint32_t ADDR_3_OR_RANDOM_REPLACE_ENTRY;         ///< This field specifies the address (Address[31:0] of List Address 3) for the List function or the replace
                                                         ///< value for the Random Test Set Return function.

        ///dw 7
        uint32_t RAND_EXP_DATA;                          ///< Random Expected Compare Data.For the Random Test Set and Return function, this field specifies the expected
                                                         ///< value to be compared with the entry in the DDR. If the compare matches, the replace value in Command Descriptor
                                                         ///< Dword 6 is written to the same DDR location.
    }field;
}TaaSqEntry_t;                                           /// TAA submission queue entry
COMPILE_ASSERT((8 * 4) == sizeof(TaaSqEntry_t), "sizeof(TaaSqEntry_t) shall be (8 * 4) bytes!");

///@brief Table Access Assist Completion Queue Command Status
typedef union
{
    uint32_t dw[2];
    struct
    {
        ///dw 0
        uint32_t ERR_CODE                         : 2;   ///< BIT[ 1: 0] Error Code:This indicates the TAA error type:0: No Error.1-7: Reserved.Reserved.
        uint32_t RSVD0                            : 6;   ///< BIT[ 7: 2] Reserved.
        uint32_t LIST_CNT                         : 6;   ///< BIT[13: 8] List Count.
        uint32_t RSVD1                            : 2;   ///< BIT[15:14] Reserved.
        uint32_t CMD_ID                           :16;   ///< BIT[31:16] TAA Command ID.This field is copied from the Command Dword 0.

        ///dw 1
        uint32_t FUNCTION_STATUS_OR_RETURN_DATA;         ///< Function Status Or Returned Data:
                                                         ///< For the List functions, this field specified the List Status for the list function operation.
                                                         ///< For the Random Exchange or Test Set and Return functions, it captures the Returned  data from DDR.
    }field;
}TaaCqEntry_t;                                           /// TAA Completion queue entry
COMPILE_ASSERT((2 * 4) == sizeof(TaaCqEntry_t), "sizeof(TaaCqEntry_t) shall be (2 * 4) bytes!");

typedef struct
{
    HalFwAvailBufAddr_t *taaAvaInfo;
    TaaSqEntry_t *pTaaSq;
    uint32_t taaCount;
} taaResourceInfo_t;

///@brief Communication Counter Context Entry
typedef union
{
    uint32_t dw[4];
    struct
    {
        ///dw 0
        uint32_t COUNTER_VALID                    : 1;   ///< BIT[0] This bit indicates the counter is valid.
        uint32_t RESERVED                         : 31;  ///< BIT[31:1] This field is reserved.

        ///dw 1
        uint32_t LOW_THRESHOLD;                          ///< This 32 bits specifies the lower range threshold.

        ///dw 2
        uint32_t HIGH_THRESHOLD;                         ///< This 32 bits specifies the high range threshold.

        ///dw 3
        uint32_t COUNTER_VAL;                            ///< This field specifies the value of the counter.
    }field;
}TaaCommCounterCtx_t;                             /// TAA Communication Counter context
COMPILE_ASSERT((4 * 4) == sizeof(TaaCommCounterCtx_t), "sizeof(TaaCommCounterCtx_t) shall be (4 * 4) bytes!");

///@brief Treatment Counter Context Entry
typedef union
{
    uint32_t dw[4];
    struct
    {
        ///dw 0
        uint32_t COUNTER_VALID                    : 1;   ///< BIT[0] This bit indicates the counter is valid.
        uint32_t UP_DOWN_COUNT                    : 1;   ///< BIT[1] This field specifies the up or down count type:0: Down counter,1: Up counter.
        uint32_t RESERVED                         : 14;  ///< BIT[15:2] This field is reserved.
        uint32_t INCR_DECR_RATE                   : 16;  ///< BIT[31:16] This field specifies the rate of increment or decrement of the counter upon a timer tick event.

        ///dw 1
        uint32_t LOW_THRESHOLD;                          ///< This 32 bits specifies the low range threshold
        ///dw 2
        uint32_t HIGH_THRESHOLD;                         ///< This 32 bits specifies the high range threshold

        ///dw 3
        uint32_t COUNTER_VAL;                            ///< This field specifies the upper value of the  counter.
    }field;
}TaaTreatCounterCtx_t;                                 /// TAA Treatment Counter Context Entry
COMPILE_ASSERT((4 * 4) == sizeof(TaaTreatCounterCtx_t), "sizeof(TaaTreatCounterCtx_t) shall be (4 * 4) bytes!");

///@brief TAA Communication Counter Submission queue entry
typedef union
{
    uint32_t dw[4];
    struct
    {
        ///dw 0
        uint32_t FUNCTION                           : 8; ///< BIT[7:0] Function Encoding:0-7: TAA Random and List-Based Functions.8: Clear Threshold Alert Message Flag.9: Increment.10: Decrement.11: Load. Others: Reserved.
        uint32_t SKIP_CQ                            : 1; ///< BIT[8] Skip the sending of Completion Entry:This bit when set, hardware skips the sending of the completion entry.
        uint32_t RESERVED                           : 7; ///< BIT[15:9] This field is reserved.
        uint32_t CMD_ID                             :16; ///< BIT[31:16] TAA Command ID: This field is copied from the Command Dword 0.

        ///dw 1
        uint32_t ADDR_0;                                 ///< Low Address[31:0] of the accessed counter

        ///dw 2
        uint32_t ADDR_1;                                 ///< High Address[63:32] of the accessed counter

        ///dw 3 When the descriptor function is:
        //.Decrement: This operand value[15:0] is the decrement value.
        //.Increment: This operand value[15:0] is the increment value.
        //.Load: This operand value[31:0] is the load value.
        uint32_t COUNT_OP_VAL;                           ///< Counter Operand Value High Value:
    }field;
}TaaCommCounterSqEntry_t;                                          /// TAA Communication Counter Submission queue entry
COMPILE_ASSERT((4 * 4) == sizeof(TaaCommCounterSqEntry_t), "sizeof(TaaCommCounterSqEntry_t) shall be (4 * 4) bytes!");

typedef TaaCqEntry_t TaaCommCounterCqEntry_t;                  ///< TAA communication counter completion queue entry is same as the generic completion queue.

///@brief Alert Message FIFO Entry
typedef struct
{
    ///dw 0
    uint32_t ADDR_0;                                     ///< Address[31:0] Address of the counter that sends the alert message.

    ///dw 1
    uint32_t ADDR_1                               : 8;   ///< BIT[7:0]: Address[39:32] Address of the counter that sends the alert message
    uint32_t THRESHOLD_LOW_HIT                    : 1;   ///< BIT[8]: This bit when set specify that the counter updating goes across the low threshold.
    uint32_t THRESHOLD_HIGH_HIT                   : 1;   ///< BIT[9]: This bit when set specify that the counter updating goes across the high threshold.
    uint32_t RESERVED                             :22;   ///< BIT[31:10]: reserved
}TaaAlertMsgFifo_t;                                         /// TAA Alert Message FIFO Entry
COMPILE_ASSERT((2 * 4) == sizeof(TaaAlertMsgFifo_t), "sizeof(TaaAlertMsgFifo_t) shall be (2 * 4) bytes!");

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

// ATTR_ALWAYS_INLINE static void* PopCqEntry(HalFwQueueMgr_t* pQueueManager, uint32_t entrySize)
#define TAA_POP_CQ(QMGR_PTR, SIZE) \
({ \
    uint32_t wrPtr = QMGR_PTR->cq.enPtrPost == 1? QMGR_PTR->cq.ptrPost1.wrPtr : *(QMGR_PTR->cq.noPtrPost.pHwWrPtr); \
    void* pEntry = NULL; \
    if (QMGR_PTR->cq.fwRdPtr != wrPtr) \
    { \
        pEntry = (void*)((uint32_t)QMGR_PTR + sizeof(HalFwQueueMgr_t) + QMGR_PTR->cq.fwRdPtr * SIZE); \
        if ((QMGR_PTR->cq.fwRdPtr + 1) >= QMGR_PTR->cq.queueSize) \
        { \
            QMGR_PTR->cq.fwRdPtr = (QMGR_PTR->cq.fwRdPtr + 1) - QMGR_PTR->cq.queueSize; \
        } \
        else \
        { \
            QMGR_PTR->cq.fwRdPtr = (QMGR_PTR->cq.fwRdPtr + 1); \
        } \
    } \
    pEntry; \
})

// ATTR_ALWAYS_INLINE static uint32_t UpdateCqHeadPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount)
// uint32_t HalTaa_UpdateCqHeadPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount)
#define TAA_UPDT_CQ(QMGR_PTR, COUNT) \
({ \
    QMGR_PTR->cq.hwRdPtr += COUNT; \
    if (QMGR_PTR->cq.hwRdPtr >= QMGR_PTR->cq.queueSize) \
    { \
        QMGR_PTR->cq.hwRdPtr -= QMGR_PTR->cq.queueSize; \
    } \
    *(QMGR_PTR->cq.pHwRdPtr) = QMGR_PTR->cq.hwRdPtr; \
    QMGR_PTR->cq.hwRdPtr; \
})

// TaaSqEntry_t* HalTaa_RequestSqEntry(HalFwQueueMgr_t* pQueueManager);
#define HALTAA_GET_SQ_ENTRY(QMGR_PTR) \
({ \
    uint32_t rdPtr = QMGR_PTR->sq.enPtrPost == 1? QMGR_PTR->sq.ptrPost1.rdPtr : *(QMGR_PTR->sq.noPtrPost.pHwRdPtr); \
    uint32_t targetPtr; \
    uint32_t* pEntry = NULL; \
    if (!(((QMGR_PTR->sq.fwWrPtr < rdPtr) && ((QMGR_PTR->sq.fwWrPtr + 1) >= rdPtr)) || ((rdPtr == 0) && ((QMGR_PTR->sq.fwWrPtr + 1) >= QMGR_PTR->sq.queueSize)))) \
    { \
        pEntry = (uint32_t*)((uint32_t)QMGR_PTR + sizeof(HalFwQueueMgr_t) + QMGR_PTR->sq.fwWrPtr * TAA_SQ_ENTRY_LEN); \
        targetPtr = QMGR_PTR->sq.fwWrPtr + 1; \
        if (targetPtr >= QMGR_PTR->sq.queueSize) \
        { \
            targetPtr -= QMGR_PTR->sq.queueSize; \
        } \
        QMGR_PTR->sq.fwWrPtr = targetPtr; \
    } \
    pEntry; \
})

//TaaCommCounterSqEntry_t* HalTaa_RequestFastCommCounterSqEntry(HalFwQueueMgr_t* pQueueManager)
#define HALTAA_GET_FAST_SQ_ENTRY(QMGR_PTR) \
({ \
    uint32_t rdPtr = QMGR_PTR->sq.enPtrPost == 1? QMGR_PTR->sq.ptrPost1.rdPtr : *(QMGR_PTR->sq.noPtrPost.pHwRdPtr); \
    uint32_t targetPtr = (QMGR_PTR->sq.fwWrPtr + 1) % QMGR_PTR->sq.queueSize; \
    uint32_t* pEntry = NULL; \
    if ((targetPtr != rdPtr)) \
    { \
        pEntry = (uint32_t*)((uint32_t)QMGR_PTR + sizeof(HalFwQueueMgr_t) + QMGR_PTR->sq.fwWrPtr * TAA_FAST_COUNTER_SQ_ENTRY_LEN); \
        QMGR_PTR->sq.fwWrPtr = targetPtr;\
    } \
    pEntry; \
})

// uint32_t HalTaa_UpdateSqTailPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount);
#define HALTAA_UPDT_SQ_TAIL_PTR(QMGR_PTR, ENTRYS) \
({ \
    __asm volatile("DMB        \n"); \
    QMGR_PTR->sq.hwWrPtr += ENTRYS; \
    if (QMGR_PTR->sq.hwWrPtr >= QMGR_PTR->sq.queueSize) \
    { \
        QMGR_PTR->sq.hwWrPtr -= QMGR_PTR->sq.queueSize; \
    } \
    *(QMGR_PTR->sq.pHwWrPtr) = QMGR_PTR->sq.hwWrPtr; \
    QMGR_PTR->sq.hwWrPtr; \
})
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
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
Error_t HalTaa_InitSq(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, bool ptrPostEn);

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
Error_t HalTaa_InitCq(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, bool ptrPostEn);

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
// Error_t HalTaa_InitAlertFifoQueue(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, bool ptrPostEn, uint32_t IntEntryThr);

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
// Error_t HalTaa_InitFastCommCounterAlertFifoQueue(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, bool ptrPostEn, uint32_t IntEntryThr);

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
Error_t HalTaa_InitFastCommCounterSq(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, bool ptrPostEn);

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
Error_t HalTaa_InitFastCommCounterCq(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, bool ptrPostEn);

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
// Error_t HalTaa_InitTreatmentCounter(uint64_t counterAddress, uint32_t numberOfCounter, bool tickEn, uint32_t tickLv, uint32_t tickHv);

//-----------------------------------------------------------------------------
/**
    @brief request an Available Random and List-based access and communication counter submission queue entry
    Note: the communication counter address field of queue entry must 4-byte or 8-byte alignment

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)

    @return     TaaSqEntry_t*           pointer point to the queue entry
**/
//-----------------------------------------------------------------------------
TaaSqEntry_t* HalTaa_RequestSqEntry(HalFwQueueMgr_t* pQueueManager);

uint32_t HalTaa_GetSqEntries(HalFwQueueMgr_t *pQueueManager, uint32_t entryCount, HalFwAvailBufAddr_t *pAvailInfo);
uint32_t HalTaa_RecallSqFwPtr(HalFwQueueMgr_t *pQueueManager, uint32_t decrement);

//-----------------------------------------------------------------------------
/**
    @brief request an Available fast communication counter submission queue entry
    Note: the address field of queue entry must 8-byte alignment

    @param[in]  pQueueManager            The pointer point to the memory(queue information memory + HW queue)

    @return     TaaCommCounterSqEntry_t* pointer point to the queue entry
**/
//-----------------------------------------------------------------------------
TaaCommCounterSqEntry_t* HalTaa_RequestFastCommCounterSqEntry(HalFwQueueMgr_t* pQueueManager);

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
uint32_t HalTaa_RequestSqEntries(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, HalFwAvailBufAddr_t* pAvailInfo);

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
uint32_t HalTaa_RequestFastCommCounterSqEntries(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount, HalFwAvailBufAddr_t* pAvailInfo);

//-----------------------------------------------------------------------------
/**
    @brief Update Random and List-based access and communication counter Submission queue tail pointer to initiates the operation.

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Submission queue entry count

    @return     current tail pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_UpdateSqTailPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount);

//-----------------------------------------------------------------------------
/**
    @brief Update Fast Communication Counter Submission Queue tail pointer to initiates the operation

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Submission queue entry count

    @return     current tail pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_UpdateFastCommCounterSqTailPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount);

//-----------------------------------------------------------------------------
/**
    @brief Pop an Available Random and List-based access and Communication counter completion queue entry

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entrySize               sizeof(TaaCqEntry_t) for Random and List-based access CQ

    @return     TaaCqEntry_t*           pointer point to the queue entry
**/
//-----------------------------------------------------------------------------
TaaCqEntry_t* HalTaa_PopCqEntry(HalFwQueueMgr_t* pQueueManager, uint32_t entrySize);

//-----------------------------------------------------------------------------
/**
    @brief pop an Available Alert Message Fifo Queue entry for treatment counter and communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entrySize               sizeof(TaaAlertMsgFifo_t) for Alert Queue

    @return     TaaAlertMsgFifo_t*      pointer point to the queue entry
**/
//-----------------------------------------------------------------------------
TaaAlertMsgFifo_t* HalTaa_PopAlertFifoCqEntry(HalFwQueueMgr_t* pQueueManager, uint32_t entrySize);

//-----------------------------------------------------------------------------
/**
    @brief pop an Available Fast counter Alert Message Fifo Queue entry for fast communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entrySize               sizeof(TaaAlertMsgFifo_t) for Alert Queue

    @return     TaaAlertMsgFifo_t*      pointer point to the queue entry
**/
//-----------------------------------------------------------------------------
TaaAlertMsgFifo_t* HalTaa_PopFastCommCounterAlertFifoCqEntry(HalFwQueueMgr_t* pQueueManager, uint32_t entrySize);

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
TaaCommCounterCqEntry_t* HalTaa_PopFastCommCounterCqEntry(HalFwQueueMgr_t* pQueueManager, uint32_t entrySize);

//-----------------------------------------------------------------------------
/**
    @brief Pop multiple available Random and List-based access and Communication counter completion queue entries

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[out] pAvailInfo              output informations: buffer address and length(entry count)
    @param[in]  entrySize               sizeof(TaaCqEntry_t) for Random and List-based access CQ

    @return     uint32_t                total available entry count
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_PopCqEntries(HalFwQueueMgr_t* pQueueManager, HalFwAvailBufAddr_t* pAvailInfo, uint32_t entrySize);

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
uint32_t HalTaa_PopAlertFifoCqEntries(HalFwQueueMgr_t* pQueueManager, HalFwAvailBufAddr_t* pAvailInfo, uint32_t entrySize);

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
uint32_t HalTaa_PopFastCommCounterAlertFifoCqEntries(HalFwQueueMgr_t* pQueueManager, HalFwAvailBufAddr_t* pAvailInfo, uint32_t entrySize);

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
uint32_t HalTaa_PopFastCommCounterCqEntries(HalFwQueueMgr_t* pQueueManager, HalFwAvailBufAddr_t* pAvailInfo, uint32_t entrySize);

//-----------------------------------------------------------------------------
/**
    @brief Update Random and List-based access and Communication counter Completion queue head pointer

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Completion queue entry count

    @return     uint32_t                current head pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_UpdateCqHeadPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount);

//-----------------------------------------------------------------------------
/**
    @brief Update Alert Message Fifo Queue head pointer for treatment counter and communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Alert Message Fifo queue entry count

    @return     uint32_t                current head pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_UpdateAlertFifoCqHeadPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount);

//-----------------------------------------------------------------------------
/**
    @brief Update Fast counter Alert Message Fifo Queue head pointer for fast communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  pQueueManager           The pointer point to the memory(queue information memory + HW queue)
    @param[in]  entryCount              Alert Message Fifo queue entry count

    @return     uint32_t                current head pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_UpdateFastCommCounterAlertFifoCqHeadPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount);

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
uint32_t HalTaa_UpdateFastCommCounterCqHeadPointer(HalFwQueueMgr_t* pQueueManager, uint32_t entryCount);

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
void HalTaa_SetIntrMask(uint32_t intrMsk);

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
uint32_t HalTaa_GetQmIntrStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Checks whether the Random and List-based access and communication counter completion queue is empty.

    @param[in]  none

    @return     bool                    TRUE: The completion queue is empty.
                                        FALSE: The completion queue is not empty.
**/
//-----------------------------------------------------------------------------
bool HalTaa_isCqEmpty(void);

//-----------------------------------------------------------------------------
/**
    @brief Checks whether the Random and List-based access and communication counter submission queue head pointer
    has been updated.

    @param[in]  none

    @return     bool                     TRUE: indicates TAA just updated the pointer.
                                         FALSE: indicates TAA has not updated the pointer.
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsSqHeadPtrUpdated(void);

//-----------------------------------------------------------------------------
/**
    @brief Checks whether the Random and List-based access and communication counter completion queue tail pointer
    has been updated.

    @param[in]  none

    @return     bool                     TRUE: indicates TAA just updated the pointer.
                                         FALSE: indicates TAA has not updated the pointer.
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsCqTailPtrUpdated(void);

//-----------------------------------------------------------------------------
/**
    @brief Checks whether the fast communication counter submission queue head pointer has been updated.

    @param[in]  none

    @return     bool                     TRUE: indicates TAA just updated the pointer.
                                         FALSE: indicates TAA has not updated the pointer.
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsFastCommCounterSqHeadPtrUpdated(void);

//-----------------------------------------------------------------------------
/**
    @brief Checks whether the fast communication counter completion queue is empty.

    @param[in]  none

    @return     bool                    TRUE: The completion queue is empty.
                                        FALSE: The completion queue is not empty.
**/
//-----------------------------------------------------------------------------
bool HalTaa_isFastCommCounterCqEmpty(void);

//-----------------------------------------------------------------------------
/**
    @brief Check whether fast communication counter completion queue is updated

    @param[in]  none

    @return     bool                     TRUE: indicates TAA just updated the pointer.
                                         FALSE: indicates TAA has not updated the pointer.
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsFastCommCounterCqTailPtrUpdated(void);

//-----------------------------------------------------------------------------
/**
    @brief Checks whether the alert fifo is empty for communication counter and treatment counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  none

    @return     bool                    TRUE: The Alert message fifo queue is empty.
                                        FALSE: The Alert message fifo queue is not empty.
**/
//-----------------------------------------------------------------------------
bool HalTaa_isAlertFifoEmpty(void);

//-----------------------------------------------------------------------------
/**
    @brief Check whether alert message fifo is updated for communication counter and treatment counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  none

    @return     bool                     TRUE: indicates TAA just updated the pointer.
                                         FALSE: indicates TAA has not updated the pointer.
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsAlertFifoUpdated(void);

//-----------------------------------------------------------------------------
/**
    @brief Check whether alert message fifo reaches threshold for communication counter and treatment counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  none

    @return     bool                    TRUE: indicates TAA just reach threshold
                                        FALSE: indicates TAA has not reach threshold
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsAlertFifoReachThr(void);

//-----------------------------------------------------------------------------
/**
    @brief Checks whether the fast counter alert fifo is empty for fast communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  none

    @return     bool                    TRUE: The Alert message fifo queue is empty.
                                        FALSE: The Alert message fifo queue is not empty.
**/
//-----------------------------------------------------------------------------
bool HalTaa_isFastCommCounterAlertFifoEmpty(void);

//-----------------------------------------------------------------------------
/**
    @brief Check whether fast counter alert message fifo is updated for fast communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  none

    @return     bool                     TRUE: indicates TAA just updated the pointer.
                                         FALSE: indicates TAA has not updated the pointer.
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsFastCommCounterAlertFifoUpdated(void);

//-----------------------------------------------------------------------------
/**
    @brief Check whether fast counter alert message fifo reaches threshold for fast communication counter
    Note: the alert fifo is shared for all the R8 cores

    @param[in]  none

    @return     bool                    TRUE: indicates TAA just reach threshold
                                        FALSE: indicates TAA has not reach threshold
**/
//-----------------------------------------------------------------------------
bool HalTaa_IsFastCommCounterAlertFifoReachThr(void);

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
void HalTaa_MiscellaneousControl(uint32_t misCtr);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the TAA SQ current availiable entry count.

    @param[in]  pQueueManager          The pointer point to the memory(queue information memory + HW queue)

    @return                            0xFFFFFFFF:input pointer is null
                                       others:The available entry count.
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_GetSqAvailableSize(HalFwQueueMgr_t const* pQueueManager);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the TAA CQ current availiable entry count.

    @param[in]  pQueueManager          The pointer point to the memory(queue information memory + HW queue)

    @return                            0xFFFFFFFF:input pointer is null
                                       others:The available entry count.
**/
//-----------------------------------------------------------------------------
uint32_t HalTaa_GetCqAvailableSize(HalFwQueueMgr_t const* pQueueManager);

#ifdef __cplusplus
}
#endif
