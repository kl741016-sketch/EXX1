/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//!
//! @file   MonCmdFtl.c
//! @brief  Source of Ftl Core Monitor Command.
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


//-----------------------------------------------------------------------------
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
    @brief  Dump Lut Core Info\n

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdBuffer_DumpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  idx;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcBufferDumpInfo, 0, 0);
    for(idx = 0 ;idx < 10 ;idx++)
    {
        msg.param[idx] = argv[idx];
    }

    HostProtocol_SendIpcMonMsg(CPU_FUNC_BUFF_MAIN, (void*)&msg, sizeof(msg));
}
//-----------------------------------------------------------------------------
/**
    @brief  Dump Ftl Core IPCC Info\n

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdBuffer_DumpIPCC(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcBufferDumpIPCC, 0, 0);

    HostProtocol_SendIpcMonMsg(CPU_FUNC_BUFF_MAIN, (void*)&msg, sizeof(msg));
}

void MonCmdBuffer_DumpRuMgr(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  idx;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcRuMgrDumpInfo, 0, 0);
    for(idx = 0 ;idx < 5 ;idx++)
    {
        msg.param[idx] = argv[idx];
    }

    HostProtocol_SendIpcMonMsg(CPU_FUNC_BUFF_MAIN, (void*)&msg, sizeof(msg));
}

#if (ENABLE_GC == TRUE)
void MonCmdBuffer_DumpGC(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  idx;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcGcDumpInfo, 0, 0);
    for(idx = 0 ;idx < 5 ;idx++)
    {
        msg.param[idx] = argv[idx];
    }

    HostProtocol_SendIpcMonMsg(CPU_FUNC_BUFF_MAIN, (void*)&msg, sizeof(msg));
}
#endif

//-----------------------------------------------------------------------------
/**
    Dump BUFF DMACQ Status

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdBuffer_XorDump(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcBuffDumpXor, 0, 0);

    msg.param[0]    = argv[0];  // dump all

    HostProtocol_SendIpcMonMsg(CPU_FUNC_BUFF_MAIN, (void*)&msg, sizeof(msg));
}

#if (PLP_SERVICE_TEST)
void MonCmdBuffer_PlpTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  idx;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcPlpTest, 0, 0);
    for(idx = 0 ;idx < 5 ;idx++)
    {
        msg.param[idx] = argv[idx];
    }

    HostProtocol_SendIpcMonMsg(CPU_FUNC_BUFF_MAIN, (void*)&msg, sizeof(msg));
}
#endif
