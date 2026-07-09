// =================================================================================
//
//  Copyright (C) 2021 Marvell International Ltd.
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

//=============================================================================
//!
//! @file   SyncAck.h
//! @brief  Header file of SyncAck.c
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "MessageTypes.h"

/**********************************************************************************
* *                                                                               *
* Constant Definitions *                                                          *
* *                                                                               *
***********************************************************************************/
/// Entry type definition for the Sync Entry Mgr
enum
{
    cSyncItemStart = 0,
    cSyncItemNfif = cSyncItemStart,
    cSyncItemSsdIdx,
    cSyncItemNum
};

/**********************************************************************************
* *                                                                               *
* Macros Definitions *                                                            *
* *                                                                               *
***********************************************************************************/
#define SYNC_UPD_DATA(I, ADDR, SIZE)       SyncAck_Upd_Date((I), (ADDR), (SIZE));
#define SYNC_GET_DATA(I, ADDR)             SyncAck_Get_Date((I), (ADDR));

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
/// @brief Sync Ack Data Entry
typedef struct
{
    uint32_t dataAddr;
    uint16_t dataSize;
    uint16_t dataReady;
} SyncEntry_t;
COMPILE_ASSERT(sizeof(SyncEntry_t) == 8, "SyncEntry_t == 4 bytes");

/// @brief Sync Ack Manager
typedef struct
{
    SyncEntry_t entry[cSyncItemNum];
    uint16_t    freeNodeCnt;  // Not Used
    uint16_t    currNode;     // Not Used
} SyncMgr_t;
COMPILE_ASSERT((sizeof(SyncMgr_t) & 0x03) == 0, "4B aligned");


//-----------------------------------------------------------------------------
//  Public Exported Variable Reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
void    SyncAck_InitSyncMgr(SyncMgr_t* pSyncMgr);
void    SyncAck_Upd_Date(uint32_t dataIdx, void* dataAddr, uint32_t dataSize);
void    SyncAck_Get_Date(uint32_t dataIdx, void* dataAddr);
Error_t SyncAck_MsgHandler(SyncMgr_t* syncMgr, MsgSync_t* pMsg);
