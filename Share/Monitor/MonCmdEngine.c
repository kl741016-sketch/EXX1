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
//! @file   MonCmdEngine.c
//! @brief  Source of Engine Core Monitor Command.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_IDS

#include "AutoInit.h"
#include "MessageTypes.h"
#include "SysTypes.h"
#include "MemoryMapR8.h"
#include "HalCpu.h"
#include "Debug.h"
#include "MemIo.h"
#include "ProtocolProcessorIpc.h"
#include "Taa.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
//  Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------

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
//-----------------------------------------------------------------------------
/**
    Engine Monitor command handler - Display Ftl information.

    DC [level][HarshLvel][ResetCache]

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : level
                            argv[1] : HarshLvel
                            argv[2] : ResetCache

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdEngi_DumpFtl(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcEngDumpFtl, 0, 0);
    msg.param[0] = argv[0];

    HostProtocol_SendIpcMonMsg(CPU_FUNC_DATA1_MAIN, (void*)&msg, sizeof(msg));
}

//-----------------------------------------------------------------------------
/**
    Engine Monitor command handler - Look up L2p Data with Laa

    DC [level][HarshLvel][ResetCache]

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : level
                            argv[1] : HarshLvel
                            argv[2] : ResetCache

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdEngi_L2PLookUp(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcEngL2pLookup, 0, 0);
    msg.param[0] = argv[0];
    msg.param[1] = argv[1];

    HostProtocol_SendIpcMonMsg(CPU_FUNC_DATA1_MAIN, (void*)&msg, sizeof(msg));
}

//-----------------------------------------------------------------------------
/**
    Engine Monitor command handler - Display Fio Request information.

    DC [level][HarshLvel][ResetCache]

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : level
                            argv[1] : HarshLvel
                            argv[2] : ResetCache

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdEngi_DumpFioReq(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcEngDumpReqInfo, 0, 0);
    msg.param[0] = argv[0];

    HostProtocol_SendIpcMonMsg(CPU_FUNC_DATA1_MAIN, (void*)&msg, sizeof(msg));
}

//-----------------------------------------------------------------------------
/**
    Engine Monitor command handler - Display Cache information.

    DC [level][HarshLvel][ResetCache]

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : level
                            argv[1] : HarshLvel
                            argv[2] : ResetCache

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdEngi_DumpCache(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcEngDumpCacheInfo, 0, 0);
    msg.param[0] = argv[0];

    HostProtocol_SendIpcMonMsg(CPU_FUNC_DATA1_MAIN, (void*)&msg, sizeof(msg));
}

//-----------------------------------------------------------------------------
/**
    @brief  Dump Engine Msg & Engine Core Info\n

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdData1_DumpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcEngDumpInfo, 0, 0);
    msg.param[0] = argv[0];

    HostProtocol_SendIpcMonMsg(CPU_FUNC_DATA1_MAIN, (void*)&msg, sizeof(msg));
}

//-----------------------------------------------------------------------------
/**
    @brief  TAA CMD Test.\n

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdEngi_TestTaa(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcEngTaaTestFunc, 0, 0);

    msg.param[0]  = argv[0];
    msg.param[1]  = argv[1];
    msg.param[2]  = argv[2];
    msg.param[3]  = argv[3];
    msg.param[4]  = argv[4];
    msg.param[5]  = argv[5];
    msg.param[6]  = argv[6];
    msg.param[7]  = argv[7];
    msg.param[8]  = argv[8];
    msg.param[9]  = argv[9];
    msg.param[10] = argv[10];

    HostProtocol_SendIpcMonMsg(CPU_FUNC_DATA1_MAIN, (void*)&msg, sizeof(msg));
}
