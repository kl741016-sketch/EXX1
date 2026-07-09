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

//=============================================================================
//!
//! @file   MonCmds.c
//! @brief  Source of Serial monitor command.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_IDS

#include "AutoInit.h"
#include "SysTypes.h"
#include "MemoryMapR8.h"
#include "HalCpu.h"
#include "Debug.h"
#include "MemIo.h"
#include "Monitor.h"
#include "ProtocolProcessorIpc.h"
#include "MessageTypes.h"

//-----------------------------------------------------------------------------
//  Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------
/// Generic commands help and usage descriptions.


//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------
/// System commands list.

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------
void MonCmdAdmin_DumpIpcc(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcAdminDumpIPCC, 0, 0);
    msg.param[0] = argv[0];
    
    
    //Send Mon Msg to Core 8 (Admin)
    HostProtocol_SendIpcMonMsg(8, (void*)&msg, sizeof(msg));
}

void MonCmdAdmin_DumpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcAdminDumpInfo, 0, 0);
    msg.param[0] = argv[0];
    
    
    //Send Mon Msg to Core 8 (Admin)
    HostProtocol_SendIpcMonMsg(8, (void*)&msg, sizeof(msg));
}

void MonCmdAdmin_DumpNsInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcAdminDumpNsInfo, 0, 0);
    msg.param[0] = argv[0];
    
    
    //Send Mon Msg to Core 8 (Admin)
    HostProtocol_SendIpcMonMsg(8, (void*)&msg, sizeof(msg));
}
