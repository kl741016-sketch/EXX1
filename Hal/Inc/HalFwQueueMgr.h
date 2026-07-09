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
* @file HalFwQueueMgr.h
*
* <Include the data structures or functions used by HAL to manage the HW queues>
*
***********************************************************************************/

#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

#pragma pack(push, enterHalFwQueueMgrh)
#pragma pack(1)

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/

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
#define HAL_QUEUE_SIG                  0x5A

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

///  @brief FW Queue Manager
///Disable the Pointer Posting
//------------------------------------------------------------------------------
//|    Queue Manager (HalFwQueueMgr_t) |       Real Queue Buffer               |
//------------------------------------------------------------------------------
//                                     ^Queue base address(DW aligned)

///Enable the Pointer Posting
//------------------------------------------------------------------------------
//|    Queue Manager (HalFwQueueMgr_t) |       Real Queue Buffer               |
//------------------------------------------------------------------------------
//                            ^Queue base address| DSM, NVMe (DW aligned, real queue buffer - 1DW)
//                                               | IPCC, TAA, MCOD (DW aligned, real queue buffer - 2DW)

typedef union
{
    struct
    {
        uint32_t sig            : 8;        ///< Queue Signature
        uint32_t queueSize      :16;        ///< Submission Queue size in DW unit
        uint32_t enPtrPost      : 1;        ///< 1: enable, 0:disable
        uint32_t skipCnt        : 7;        ///< This parameter is used for DSM Descriptor Queue request, DW Unit.

        uint32_t hwWrPtr        :16;        ///< The local copy of the HW write pointer used in Pointer update
        uint32_t fwWrPtr        :16;        ///< The local write pointer of SQ used to request buffer from SQs
        uint32_t queueSizeMask;
        volatile uint32_t* pHwWrPtr;        ///< The pointer to the HW write pointer, it will be used when firmware update it after deposit an entry in the SQ
        union
        {
            // Type0: for DSM, NVMe
            struct
            {
                uint32_t doNotUse;          ///< DO NOT USE this field to avoid CPU and other IPs accessing same 8 bytes space through AXI slave port when the Pointer Posting feature is enabled
                uint32_t rdPtr  :16;        ///< [15:0] The read pointer of the SQ located at the queue header
                uint32_t wrPtr  :16;        ///< [31:16] The write pointer of the SQ located at the queue header
            } ptrPost0;
            // Type1: for IPCC, MCOD, TAA
            struct
            {
                uint32_t rdPtr  :16;        ///< [15:0] The read pointer of the SQ located at the queue header
                uint32_t wrPtr  :16;        ///< [31:16] The write pointer of the SQ located at the queue header
                uint32_t doNotUse;          ///< DO NOT USE this field to avoid CPU and other IPs accessing same 8 bytes space through AXI slave port when the Pointer Posting feature is enabled
            } ptrPost1;
            // No pointer posting
            struct
            {
                volatile uint32_t* pHwRdPtr;    ///< Non-pointer posting, this pointer point to the HW read pointer register directly
                uint32_t rsvd1;
            } noPtrPost;
        };
    } sq;

    struct
    {
        uint32_t sig            : 8;        ///< Queue Signature
        uint32_t queueSize      :16;        ///< Submission Queue size in DW unit
        uint32_t enPtrPost      : 1;        ///< 1: enable, 0:disable
        uint32_t fwPhaseTag     : 1;        ///< Phase Tag for CQ
        uint32_t enBroadcast    : 1;        ///< broadCast CQ
        uint32_t rsvd0          : 5;        ///< Reserved

        uint32_t hwRdPtr        :16;        ///< The local copy of the HW read pointer used in Pointer update
        uint32_t fwRdPtr        :16;        ///< The local read pointer of CQ used to Pop entries from CQs
        uint32_t queueSizeMask;
        volatile uint32_t* pHwRdPtr;        ///< The pointer to the HW read pointer, it will be used when firmware update it after consume an entry from the CQ
        union
        {
            struct
            {
                uint32_t doNotUse;          ///< DO NOT USE this field to avoid CPU and other IPs accessing same 8 bytes space through AXI slave port when the Pointer Posting feature is enabled
                uint32_t wrPtr  :16;        ///< [15:0] The write pointer of the CQ located at the queue header
                uint32_t rdPtr  :16;        ///< [31:16] The read pointer of the CQ located at the queue header
            } ptrPost0;
            struct
            {
                uint32_t wrPtr  :16;        ///< [15:0] The write pointer of the CQ located at the queue header
                uint32_t rdPtr  :16;        ///< [31:16] The read pointer of the CQ located at the queue header
                uint32_t doNotUse;          ///< DO NOT USE this field to avoid CPU and other IPs accessing same 8 bytes space through AXI slave port when the Pointer Posting feature is enabled
            } ptrPost1;
            struct
            {
                volatile uint32_t* pHwWrPtr;    ///< Non-pointer posting, this pointer point to the HW Write pointer register directly
                uint32_t rsvd2;
            } noPtrPost;
        };
    } cq;
} HalFwQueueMgr_t;
COMPILE_ASSERT(sizeof(HalFwQueueMgr_t) == (4 * 6), "HalFwQueueMgr_t size shall be 4*6");
COMPILE_ASSERT(sizeof(HalFwQueueMgr_t) % 8  == 0, "HalFwQueueMgr_t size shall be 8 Byte aligned");

///@brief FW Queue Manager for 64B aliganed requirements (IPCC, MCOD)
///Disable/Enable the Pointer Posting
//------------------------------------------------------------------------------
//|    Queue Manager (HalFwQueueMgr_t) |       Real Queue Buffer               |
//------------------------------------------------------------------------------
//                      ^Queue base address(64B aligned, real queue address - 8B)
typedef struct
{
    uint32_t reserved0[12];     ///< Reserved
    HalFwQueueMgr_t queueMgr;
} HalFwQueueMgr64B_t;
COMPILE_ASSERT(sizeof(HalFwQueueMgr64B_t) == (18 * 4), "HalFwQueueMgr64B_t size shall be 18*4");

/// @brief The data structure definition used when the Upper layer request queue buffer from HW queue, this type of varible shall be also allocated in the Upper layer
typedef struct
{
    uint32_t*   pBufAddr0;      ///< NO wrap around: This pointer point to the whole requested buffer
                                ///< Wrap around: It point to the first part of the available queue buffer located at the end of the queue, and the left buffer are located at where pointed by pBufAddr1.
    uint32_t    bufLen0;        ///< Buffer 0 Length,
                                ///< DSM: DW based
                                ///< TAA: entry size based
                                ///< IPCC: byte based
                                ///< MCOD: Entry size based (5DWs per entry)
    uint32_t*   pBufAddr1;      ///< This pointer point to the Head of the queue when the queue needs wrap around, and it is NULL in most of cases.
    uint32_t    bufLen1;
} HalFwAvailBufAddr_t;

///@brief This data structure is used when the upper layer request queue entry from the FCT Submmission Queues
typedef struct
{
    HalFwQueueMgr_t* pQueueAddr;
    uint32_t reqDwCnt;
} DsmReqQueueItem_t;

///@brief This data structure is used when the upper layer request queue entry from the FCT Submmission Queues
typedef struct
{
    DsmReqQueueItem_t descQueue;
    DsmReqQueueItem_t auxDataQueue;
    DsmReqQueueItem_t hlbaQueue;
    DsmReqQueueItem_t ecConfigQueue;
} DsmReqQueueParam_t;

///@brief This data structure is used when the upper layer request queue entry from the FCT Submmission Queues
typedef struct
{
    HalFwAvailBufAddr_t descQueue;
    HalFwAvailBufAddr_t auxDataQueue;
    HalFwAvailBufAddr_t hlbaQueue;
    HalFwAvailBufAddr_t ecConfigQueue;
} DsmAvailBufferInfo_t;

#pragma pack(pop, enterHalFwQueueMgrh)
#ifdef __cplusplus
}
#endif
