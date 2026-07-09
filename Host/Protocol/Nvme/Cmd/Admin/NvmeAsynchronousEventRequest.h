/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

#pragma once
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------

#include "LinkList.h"
#include "HalNvme.h"
#include "NvmeSramData.h"
#include "NvmeIdentify.h"
#include "NvmeAdminCommands.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#define ASYNC_SRIOV_TOTAL_FUNC   (NUMBER_OF_HW_PCIE_VF+1) //(NUMBER_OF_HW_FUNC)
#define ASYNC_TOTAL_NUM          (NVME_ASYNC_EVENT_LIMIT * ASYNC_SRIOV_TOTAL_FUNC)  // Final refer from "cNvmeNumOfFuncSupport"
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef enum
{
    cHAsyncWait,         ///< asynchronous notification wait
    cHAsyncReport,
    cHCount
} AsyncState;

typedef struct
{
    volatile uint32_t count;            ///< elements count in list
    LinkHeadTail_t headTail;            ///< head and tail pointer
} HcmdStateList_t;


typedef struct
{
    uint32_t type       :3;   ///< Asynchronous Event Type [02:00]
    uint32_t reserved3  :5;   ///< Reserved [07:03]
    uint32_t info       :8;   ///< information regarding the asynchronous event [15:08]
    uint32_t logPage    :8;   ///< Indicates the log page associated with the asynchronous event [23:16]
    uint32_t reserved24 :8;   ///< Reserved [31:24]
} AsyEventCplDw0_t;
COMPILE_ASSERT(sizeof(AsyEventCplDw0_t) == 4, "NVMe DW0 size shall be 4");

typedef struct
{
    DlinkEntry_t        dlink;     // 8
    HcmdHandler_t       fptr;      // 4
    NvmeCommandId_t     dw0Id;     // 4
    AsyEventCplDw0_t    status;    // 4
    uint16_t            index;     // 2
    uint8_t             abortFlag; // 1
    uint8_t             used;      // 1
} AsyncQ_t;
COMPILE_ASSERT(sizeof(AsyncQ_t) == 24, "AsyncQ_t size shall be 24");

/// @brief host error handle information per Namespace structure
typedef struct
{
    uint16_t  count[ASYNC_SRIOV_TOTAL_FUNC];
    AsyncQ_t  cmd[ASYNC_TOTAL_NUM];
} AsyncBrief_t;

typedef union
{
     U32 all;
    struct
    {
        // Vendor specific log page type
        U32 Smart_Extend      : 1;    // [0]
        U32 Err_Recovery       : 1;    // [1]
        U32 Fw_Act_History      : 1;    // [2]
        U32 Latency_Monitor      : 1;    // [3]
        U32 Dev_Capabilities      : 1;    // [4]
        U32 UnSup_Reqiurements   : 1;    // [5]
        U32 rsvd31_6            : 26;   // [31:6]
    }VendorLogType;
}Vendor_Async_Mask_t;

/**
 * @brief Asynchronous event - Total info
 */
typedef struct
{
    Vendor_Async_Mask_t VendorAsyncMask;
}async_event_info_t;

typedef struct
{
    //HcmdStatistics_t    info;  ///< host command statistic
    HcmdStateList_t     stateList[cHCount]; ///< command state list array
    async_event_info_t  gAsyncEventInfo;
    AsyncBrief_t        gAsyncQ;
} HostIfMgr_t;

enum
{
    CONDITION_FID = 0,
    CONDITION_FID_KEEP,
    CONDITION_CID,
    CONDITION_NUM
};

typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    uint32_t reserved11[6];        ///< DW15..10
} NvmeAdminAERCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminAERCommand_t)==64, "NVMe command size shall be 64");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
//extern async_event_info_t  gAsyncEventInfo;
extern HostIfMgr_t     gHostIfMgr;

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
void Asynchronous_LoadfromStatic(HostIfMgr_t *ptr);
extern void Asynchronous_Reset(AsyncState pool, uint8_t allInit, uint32_t fid);
void NvmeCmd_AsyncEventHandling(void);
uint16_t NvmeCmd_AsynchronousEventPeek(uint32_t cmdId, uint8_t type, uint32_t info);
void AsynchronousEventErrorStatus(uint32_t cmdId, uint32_t error);
void NotifyPersistentInternalError(uint32_t errorCode);
Error_t NvmeCmd_AsynchronousEventClear(uint8_t asyncEventType);
void NvmeCmd_AsynchronousOutstandingAborted(uint32_t funId);

