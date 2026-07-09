//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief NVMe Reservation related command handler
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_ITCM


#include "HostProtocol.h"
#include "HalNvmeDatm.h"
#include "Debug.h"

#include "NvmeCmds.h"
#include "NvmeIoCommands.h"
#include "NvmeStatusCodes.h"
#include "HostIpc.h"
#include "DeviceDataFormat.h"
#include "MrvlGen.h"
#include "SharedVarsSoc.h"
#include "ProtocolProcessorIpc.h"
#include "MemIo.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
//ATTR_ALWAYS_INLINE void Host_IpcSendVerifyAllocCacheMsg(HostCmd_t* pHostCmd);
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern NvmeIoCmdMgr_t sNvmeIoMgr;
//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**

    @param[in]  pHostCmd   Host command queue pointer
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void NvmeCmd_Verify(HostCmd_t* pHostCmd)
{
    IpcIoCmdEntry_t* ioEntry = GetHcmdXferEntryPtr(pHostCmd);

    Host_IpcSendReadAllocCacheMsg(pHostCmd);
    Debug_Log(cLogVerify, cLogDebug,("%s nsid|%x cmdID|%d\n", __FUNCTION__, ioEntry->nsId, ioEntry->hostCmdId));
    
}

ATTR_ALWAYS_INLINE void Host_ChkVerifyInfo(NvmeFwIoCmdFmtExt_t *pCmdInfo, HostCmd_t *pCmd, uint32_t nsId)
{
    if(!sNvmeIoMgr.nsInfo.ns[nsId - 1].Create)
    {
        pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if((sNvmeIoMgr.nsInfo.ns[nsId - 1].PI == cPiType1) && (pCmdInfo->ILBRT != pCmdInfo->SLBA_LO_CDW10))
    {
        pCmd->error = Nvme_MakeCommandSpecificErrorCode(cInvalidProtectionInformation, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    
    if((pCmdInfo->DW12.PRINFO & DPC_TYPE1) && (sNvmeIoMgr.nsInfo.ns[nsId - 1].PI == cPiType3))
    {
        pCmd->error = Nvme_MakeCommandSpecificErrorCode(cInvalidProtectionInformation, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if (pCmdInfo->DW12.PRINFO & PRINFO_PRACT)
    {
        pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
 
}
