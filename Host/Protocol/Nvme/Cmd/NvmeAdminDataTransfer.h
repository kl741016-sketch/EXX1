//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

#pragma once

//=============================================================================
//
//! @file
//! @brief Nvme Admin Data Transfer module
//!
//=============================================================================
#include "Host.h"
#include "NvmeAdminCommands.h"
#include "State.h"
#include "NvmeMrq.h"
#include "AdminProcessorIpc.h"

#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct tagAdminDataTransferInfo_t
{
    state_ctx_t      state;
    uint32_t         totalTransferSize;
    uint32_t         prp2TransferSize;
    uint32_t         prp2EntryCount;
    uint32_t         currentPrpEntry;
    AutoFreeBuffer_t autoFreeBuffer;
    XferEoc_t        xferEoC;
    HostAdminCmdCtx_t *req;
    void*            targetBuffer;
    void*            prpListBuffer;
    HcmdHandler_t    handlerFptr;
    HostXferDirection_t xferDir;
}AdminDataTransferInfo_t;

enum AdminPrp1Prp2States
{
    cAdminPrp1Xfer = 0,
    cAdminPrp2Xfer,
    cAdminXferDone,
};

enum AdminPrpListStates
{
    cAdminLargeCmdGetPrpList = 0,
    cAdminLargeCmdPrp1Xfer,
    cAdminLargeCmdPrpListXfer,
    cAdminLargeCmdXferDone,
};

typedef struct tagAdminForIoDataTransferInfo_t
{
    uint32_t                hostCmdId;         ///< host command index ID
    uint32_t                bufferAddress;     ///< source address in the pp core
}AdminForIoDataTransferInfo_t;

typedef struct
{
    uint8_t  miBufIndex;        ///< Index about smMiAdmin64Byte
    uint8_t  isMiErrorInject;
}MiAdminTransferInfo_t;

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern LinkHeadTail_t gStatePauseCtxQueue;   ///< Admin pending state machine list
extern uint8_t  gMiAdminXferType;
extern MiAdminTransferInfo_t gMiAdminInfo[2];

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------

Error_t HostProtocol_TransferAdminData(HostAdminCmdCtx_t* pAdminCmd, void* pBuffer, uint32_t xferCount, AutoFreeBuffer_t autoFreeBuffer, HcmdHandler_t handlerFptr);
void TransferMiResp(HostAdminCmdCtx_t* pHostCmd, void* pBuffer, uint32_t transferSize);

#ifdef __cplusplus
}
#endif
