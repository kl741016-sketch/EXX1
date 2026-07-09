// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//
//! @file TestFtlCommands.c
//! @brief Source of Test FTL monitor command.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "SharePkg.h"
#include "FtlPkg.h"

#include "TestHelperUsageStrings.h"

#include "MemorySection.h"
//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
#define FTLPROCESS_TO_SVC_FN(x)     ((x) + (uint32_t)cSfnFtlProcessWritePerf)   // Using Start Offset
#define FTLONLYTEST_TO_SVC_FN(x)    ((x) + (uint32_t)cSfnFtlInternalTestWrite)  // Using Start Offset

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static void CmdDumpFtlInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdFormatDrive(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdFormatDisc(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdFtlInternalTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdProcessDrive(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DATA_SECTION_NORMAL const MonCmdTbl_t monTestFtlCmdList[] =
{
//======================================================================================================================
//   cmd string,  help string,                  usage string,                    min-argc, auto-dec, exe_time, handeler
//======================================================================================================================

    // System
    { "FINFO",    strHelperCmdDumpFtlInfo,      strUsageCmdDumpFtlInfo,          0,         ON,      OFF,       CmdDumpFtlInfo         },

    // FTL command
    { "FORMAT",   strHelperCmdFormatDrive,      strUsageCmdFormatDrive,          0,         ON,      OFF,       CmdFormatDrive         },

    // FTL Format Disc
    { "FD",       strHelperCmdFormatDisc,       strUsageCmdFormatDisc,           1,         ON,      OFF,       CmdFormatDisc          },

    // FTL internal test
    { "FTLTEST",      strHelperCmdFITDrive,     strUsageCmdFITDrive,             1,         ON,      OFF,       CmdFtlInternalTest     },

    // FTL process
    { "PROCESS",   strHelperCmdProcessDrive,    strUsageCmdProcessDrive,         1,         ON,      OFF,       CmdProcessDrive        },

    // The last line (DON'T CHANGE BELOW).
    { "",         "",                           "",                              0,         OFF,     OFF,       NULL                   }    // EOT
};

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    TestFtl - Display FTL information.\n

    FINFO [parameter]

    @param pCmdStr                  command string buffer pointer
    @param argc                     argument count if auto-decode is enabled
    @param argv                     argument values if auto-decode is enabled
                                        argv[0] : parameter

    @return none
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_IDS static void CmdDumpFtlInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg;

    MEM_CLR(&msg, sizeof(msg));
    MSG_SET_SERVICE_HEADER(msg, cSfnDumpInfo);

    if (argc != 0)
    {
        switch (argv[0])
        {
            case 0:
                Ipc_SendWaitMsg(cSyncH2fSQ, (Msg_t *)&msg, cIpcNoTimeout);
                return;
            case 1:
                Ipc_SendWaitMsg(cSyncH2aSQ, (Msg_t *)&msg, cIpcNoTimeout);
                return;
            default:
                break;
        }
    }

    Ipc_SendWaitMsg(cSyncH2fSQ, (Msg_t *)&msg, cIpcNoTimeout);
    Ipc_SendWaitMsg(cSyncH2aSQ, (Msg_t *)&msg, cIpcNoTimeout);
}

//-----------------------------------------------------------------------------
/**
    TestFtl - Format drive.\n

    FORMAT [SB] <OPTION>

    @param  pCmdStr                 command string buffer pointer
    @param  argc                    argument count if auto-decode is enabled
    @param  argv                    argument values if auto-decode is enabled

    @return none
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_IDS static void CmdFormatDrive(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg;

    MEM_CLR(&msg, sizeof(msg));
    MSG_SET_SERVICE_HEADER(msg, cSfnFtlCmdFormatDrive);

    Ipc_SendWaitMsg(cSyncH2fSQ, (Msg_t *)&msg, cIpcNoTimeout);
}

//-----------------------------------------------------------------------------
/**
    TestFtl - Format Disc.\n

    FORMAT [SB] <OPTION>

    @param  pCmdStr                 command string buffer pointer
    @param  argc                    argument count if auto-decode is enabled
    @param  argv                    argument values if auto-decode is enabled

    @return none
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_IDS static void CmdFormatDisc(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg;

    MEM_CLR(&msg, sizeof(msg));
    MSG_SET_SERVICE_HEADER(msg, cSfnFtlCmdFormatDisc);
    msg.param[0] = argc > 0 ? argv[0] : 0;                    // option
    msg.param[1] = argc > 1 ? argv[1] : 0;                    // pma
    msg.param[2] = argc > 1 ? argv[2] : NAND_BLOCKS_PER_PLANE;   // super block

    Ipc_SendWaitMsg(cSyncH2fSQ, (Msg_t *)&msg, cIpcNoTimeout);
}

//-----------------------------------------------------------------------------
/**
    TestFtl - Internal test.\n

    FIT [OPTION]<COUNT><LBA><LENGTH>

    @param  pCmdStr                 command string buffer pointer
    @param  argc                    argument count if auto-decode is enabled
    @param  argv                    argument values if auto-decode is enabled

    @return none
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_IDS static void CmdFtlInternalTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg;

    MEM_CLR(&msg, sizeof(msg));
    MSG_SET_SERVICE_HEADER(msg, FTLONLYTEST_TO_SVC_FN(argv[0]));
    msg.param[0] = argc > 1 ? argv[1] : 1;
    msg.param[1] = argc > 2 ? argv[2] : 0;
    msg.param[2] = argc > 3 ? argv[3] : 0x80;

    Ipc_SendWaitMsg(cSyncH2fSQ, (Msg_t *)&msg, cIpcNoTimeout);
}

//-----------------------------------------------------------------------------
/**
    TestFtl - Process drive.\n

    PROCESS <TYPE>  <OPTION>

    @param  pCmdStr                 command string buffer pointer
    @param  argc                    argument count if auto-decode is enabled
    @param  argv                    argument values if auto-decode is enabled

    @return none
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_IDS static void CmdProcessDrive(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg;

    MEM_CLR(&msg, sizeof(msg));
    MSG_SET_SERVICE_HEADER(msg, FTLPROCESS_TO_SVC_FN(argv[0]));
    msg.param[0] = argc > 1 ? argv[1] : 0;

    Ipc_SendWaitMsg(cSyncH2fSQ, (Msg_t *)&msg, cIpcNoTimeout);
}

//-----------------------------------------------------------------------------
//  Private function definitions
//-----------------------------------------------------------------------------
