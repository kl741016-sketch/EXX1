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

#include "Taa.h"

#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDump.h"
#endif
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
    @brief  Dump Lut Core Ftl Info\n

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdLut_DumpFtlInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  idx;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcLutDumpFtlInfo, 0, 0);
    for(idx = 0 ;idx < 10 ;idx++)
    {
        msg.param[idx] = argv[idx];
    }

    HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void*)&msg, sizeof(msg));
}
//-----------------------------------------------------------------------------
/**
    @brief  Dump Lut Core Info\n

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdLut_DumpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  idx;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcLutDumpInfo, 0, 0);
    for(idx = 0 ;idx < 10 ;idx++)
    {
        msg.param[idx] = argv[idx];
    }

    HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void*)&msg, sizeof(msg));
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
void MonCmdLut_DumpIPCC(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcLutDumpIPCC, 0, 0);

    HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void*)&msg, sizeof(msg));
}

#if (XOR_SUPPORT_CQ == TRUE)
//-----------------------------------------------------------------------------
/**
    LUT DMACQ Test

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdLut_XorTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcFtlTestXor, 0, 0);

    msg.param[0]    = argv[0];  // operation
    msg.param[1]    = argv[1];  // src  addr 1
    msg.param[2]    = argv[2];  // src  addr 2
    msg.param[3]    = argv[3];  // dest addr
    msg.param[4]    = argv[4];  // block size / byte count
    msg.param[5]    = argv[5];  // block count
    msg.param[6]    = argv[6];  // pattern
    msg.param[7]    = argv[7];  // bit value/width
    msg.param[8]    = argv[8];  // operate(or/and/xor)
    msg.param[9]    = argv[9];  // mask (search)
    msg.param[10]   = argv[10]; // mode (search/copy)

    HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void*)&msg, sizeof(msg));
}

//-----------------------------------------------------------------------------
/**
    Dump LUT DMACQ Status

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdLut_XorDump(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcFtlDumpXor, 0, 0);

    msg.param[0]    = argv[0];  // dump all

    HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void*)&msg, sizeof(msg));
}
#endif
void MonCmdLut_DumpRuMgr(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  idx;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcRuMgrDumpInfo, 0, 0);
    for(idx = 0 ;idx < 5 ;idx++)
    {
        msg.param[idx] = argv[idx];
    }

    HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void*)&msg, sizeof(msg));
}
void MonCmdLut_DumpMiniRuMgr(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  idx;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcMiniRuMgrDumpInfo, 0, 0);
    for(idx = 0 ;idx < 5 ;idx++)
    {
        msg.param[idx] = argv[idx];
    }

    HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void*)&msg, sizeof(msg));
}

//-----------------------------------------------------------------------------
/**
    Lut Dbg command handler - Issue Read/Write/Erase Command.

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
void MonCmdLut_DataDbg(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcLutDbgCenter, 0, 0);

    D_PRINTF("seq OP MODE DIE PL BK PG\n");

    msg.param[0] = argv[0]; // opcode
    msg.param[1] = argv[1]; // mode
    msg.param[2] = argv[2]; // die
    msg.param[3] = argv[3]; // plane
    msg.param[4] = argv[4]; // Block
    msg.param[5] = argv[5]; // Page

    HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void*)&msg, sizeof(msg));
}
#if (PLP_SERVICE_TEST)
//-----------------------------------------------------------------------------
/**
    Lut QuickSort command handler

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
void MonCmdLut_QuickSort(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcQuickSort, 0, 0);

    D_PRINTF("Get %s test cmd\n", argv[0]? "QuickSort": "MergeSort");
    msg.param[0] = argv[0]; // opcode
    msg.param[1] = argv[1]; // mode
    // msg.param[2] = argv[2]; // die
    // msg.param[3] = argv[3]; // plane
    // msg.param[4] = argv[4]; // Block
    // msg.param[5] = argv[5]; // Page

    HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void*)&msg, sizeof(msg));
}
#endif
#if (ENABLE_GC == TRUE)&&(CHK_FW_TYPE(FW_NORMAL))
//-----------------------------------------------------------------------------
/**
    Lut Dbg command handler - Issue Read/Write/Erase Command.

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
void MonCmdLut_DumpGC(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcGcDumpInfo, 0, 0);

    msg.param[0] = argv[0]; // dump level
    msg.param[1] = argv[1]; // puId
    msg.param[2] = argv[2]; // checkIdx
    msg.param[3] = argv[3]; // checkLevel

    HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void*)&msg, sizeof(msg));
}
#endif

#if (NPD_FEATURE_ENABLE)
//-----------------------------------------------------------------------------
/**
    NPD Information - Issue NPD Command.

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
                            argv[0] : OP
                            argv[1] : case
                            argv[2] : value

    @return   error code
**/
//-----------------------------------------------------------------------------
void MonCmdLut_NpdInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;

    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcNpdInfo, 0, 0);

    msg.param[0] = argv[0]; // dump NPD OP code
    msg.param[1] = argv[1]; // case
    msg.param[2] = argv[2]; // value
    msg.param[3] = argv[3]; // value
    if (msg.param[0] == 2 && argc < 3)
    {
        msg.param[1] = 0xFFFF;
        msg.param[2] = 0xFFFF;
    }
    D_PRINTF("NPD INFO\n");

    HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void*)&msg, sizeof(msg));
}
#endif
#if (DEBUGDUMP_ENABLE == TRUE) || (WORKLOADLOG_ENABLE == TRUE)
//-----------------------------------------------------------------------------
/**
    @brief  Debug dump write, read and trigger 

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        not used
    @param[in]  argv        not used

    @return     void
**/
//-----------------------------------------------------------------------------
void MonCmdLut_DebugAction(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    MsgMon_t msg;
    uint8_t  idx;

    MEM_CLR((void*)&msg, sizeof(msg));

    if (argv[0] <= 1)
    {
        MSG_SET_HEADER(msg, 0, cIpcOpcLutProcDebugFeature, 0, 0);
        for(idx = 0 ;idx < 10 ;idx++)
        {
            msg.param[idx] = argv[idx];
        }

        HostProtocol_SendIpcMonMsg(CPU_FUNC_LUT_MAIN, (void*)&msg, sizeof(msg));
    }
    else
    {
        msg.param[1] = argv[1];
        msg.param[2] = argv[2];
        MSG_SET_HEADER(msg, 0, cIpcOpExtraWorkLoadLog, 0, 0);
        HostProtocol_SendIpcMonMsg(CPU_FUNC_EXTRA_MAIN, (void*)&msg, sizeof(msg));
    }

}
#endif