// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This file contains information that is confidential and proprietary to Marvell
//  International Ltd. Commercial use of this code is subject to licensing terms
//  and is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates. Distribution subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//
//! @file TestHostCommands.c
//! @brief Source of Host monitor commands.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_CODE_IDS

#include "Monitor.h"
#include "Debug.h"
#include "HalNvmeDump.h"
#include "HalPcieDump.h"
#include "HalFwQueueMgr.h"
#include "HalIpcc.h"
#include "Ipc.h"
#include "MonitorIpcc.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
static char hinfoCmdHelper[]         = "[HOST] Display Host information";
static char hinfoCmdUsage[]          = "Usage: HINFO [PCIe_Type] [NVMe_Type] \r\n"                         \
                                                                " PCIe_Type:\r\n"                          \
                                                                " BIT(0) - Dump PCIe PF info\r\n"          \
                                                                " BIT(1) - Dump PCIe Core info\r\n"        \
                                                                " BIT(2) - Dump PCIe PHY info\r\n"         \
                                                                " BIT(3) - Dump PCIe IATU info\r\n"        \
                                                                " BIT(4) - Dump PCIe Mask info\r\n"        \
                                                                " BIT(5) - Dump PCIe Vf info\r\n"          \
                                                                " BIT(6) - Dump PCIe X2 Assist info\r\n"   \
                                                                " BIT(7) - Dump all module\r\n"            \
                                                                " NVMe_Type:\r\n"                          \
                                                                " BIT(0) - Dump All NVMe Registers\r\n"    \
                                                                " BIT(1) - dump Error FIFO\r\n"            \
                                                                " BIT(2) - dump CSRM and BSRAM\r\n"        \
                                                                " BIT(3) - dump Controller\r\n"            \
                                                                " BIT(4) - dump Monitor signal\r\n"        \
                                                                " BIT(5) - dump HWLL tables\r\n"           \
                                                                " BIT(6) - dump PRP information\r\n"       \
                                                                " BIT(7) - dump LCE SRAM\r\n"              \
                                                                " BIT(8) - dump Queue Status\r\n"          \
                                                                " BIT(9) - dump SSD table\r\n";

static char nvmeCmbCmdHelper[]     = "Enable or Disable CMB";
static char nvmeCmbCmdUsage[]      = "Usage: NVMECMB [OP] \r\n"            \
                                        " OP:\r\n"                         \
                                        " 0 - Disable\r\n"                 \
                                        " 1 - Enable\r\n";

static char ipccPpCmbCmdHelper[]     = "send admin cmd to protocol core";
static char ipccPpCmbCmdUsage[]      = "Usage: IPCCPP [OP1] [OP2]\r\n"     \
                                        " OP:\r\n"                         \
                                        " OP1 - uint32\r\n"                \
                                        " OP2 - uint32\r\n";

static char mcodCmdHelper[]     = "Enable or Disable MCOD";
static char mcodCmdUsage[]      = "Usage: MCOD [OP] \r\n"                  \
                                        " OP:\r\n"                         \
                                        " 0 - Disable\r\n"                 \
                                        " 1 - Enable\r\n";

static char fctActNvmeCmdHelper[]   = "Enable or Disable Fct Activate Nvme";
static char fctActNvmeCmdUsage[]    = "Usage: FCTACTNVME [OP] \r\n"        \
                                        " OP:\r\n"                         \
                                        " 0 - Disable\r\n"                 \
                                        " 1 - Enable\r\n";

static char nsMgrCmdHelper[]     = "Enable or Disable NS MGR";
static char nsMgrCmdUsage[]      = "Usage: NSMGR [OP] \r\n"                \
                                        " OP:\r\n"                         \
                                        " 0 - Disable NS MGR\r\n"          \
                                        " 1 - Enable NS MGR\r\n";

static char sriovCmdHelper[]     = "Enable or Disable SRIOV";
static char sriovCmdUsage[]      = "Usage: SRIOV [OP] \r\n"                \
                                        " OP:\r\n"                         \
                                        " 0 - Disable SRIOV\r\n"           \
                                        " 1 - Enable SRIOV\r\n";

static char nvmeTestCmdHelper[]     = "General Nvme Test option";
static char nvmeTestCmdUsage[]      = "Usage: Nvme Test [OP] \r\n"         \
                                        " OP:\r\n"                         \
                                        " 0 - Cmd Abort Test\r\n";

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
static void CmdDumpHostInfo(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
static void CmdNvmeCmb(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdFctActNvme(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
/*static void CmdTestIoCommand(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdHcmdBurstLen(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);
void TestIoCompletion(HostCmd_t* hostCmd);*/

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
static const MonCmdTbl_t monHostCmdList[] =
{
//======================================================================================================================
//   cmd string,  help string,          usage string,     min-argc, auto-dec, exe_time,     handeler
//======================================================================================================================

    // Dump Host Information
    { "HINFO",      hinfoCmdHelper,      hinfoCmdUsage,       0,       ON,       OFF,      (MonCmdFunc_t)CmdDumpHostInfo   },
    { "NVMECMB",    nvmeCmbCmdHelper,    nvmeCmbCmdUsage,     1,       ON,       OFF,      (MonCmdFunc_t)CmdNvmeCmb        },
    { "FCTACTNVME", fctActNvmeCmdHelper, fctActNvmeCmdUsage,  1,       ON,       OFF,      (MonCmdFunc_t)CmdFctActNvme     },
    #if 0
    { "MCOD",       mcodCmdHelper,       mcodCmdUsage,        1,       ON,       OFF,      (MonCmdFunc_t)CmdMcod           },
    { "NSMGR",      nsMgrCmdHelper,      nsMgrCmdUsage,       1,       ON,       OFF,      (MonCmdFunc_t)CmdNsMgr          },
    { "SRIOV",      sriovCmdHelper,      sriovCmdUsage,       1,       ON,       OFF,      (MonCmdFunc_t)CmdSriov          },
    { "NVMETEST",   nvmeTestCmdHelper,   nvmeTestCmdUsage,    1,       ON,       OFF,      (MonCmdFunc_t)CmdNvmeTest       },
    #endif
    // The last line (DON'T CHANGE BELOW).
    { "",           "",                  "",                  0,      OFF,       OFF,      NULL                            }    // EOT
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

/**
 *  @brief One time initialization of generic Host monitor commands.
 */
void MonHostCmds_OneTimeInit(void)
{
    Error_t error;

    /// Registers the generic test commands.
    error = Monitor_RegisterCmdList(monHostCmdList);

    if (error == cEcNoError)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("Register the monitor Host commands list successfully.\n"));
    }
    else
    {
        Debug_Log(cLogMonitor, cLogInfo, ("Register the monitor Host commands list error.\n"));
    }
}

/**
 *  @brief Display Host debug information.
 *         HOST [Parameter]
 *
 *  @param[in]  pCmdStr     command line string
 *  @param[in]  argc        argument count if auto-decode is enabled
 *  @param[in]  argv        argument values if auto-decode is enabled
 *                          argv[0] : Debugging features to display
 */
void CmdDumpHostInfo(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
    if (argv[0])
    {
        Debug_Log(cLogHost, cLogInfo, ("\n[PCIe]\n"));
        HalPcie_DumpInfo(Debug_Printf, argv[0]);
    }
    else
    {
        Debug_Log(cLogHost, cLogInfo, ("\nInvalid Dump Flag: %X\n", argv[0]));
    }

    if (argv[1])
    {
        Debug_Log(cLogHost, cLogInfo, ("\n[NVMe]\n"));
        HalNvme_DebugDump(Debug_Printf, argv[1]);
    }
    else
    {
        Debug_Log(cLogHost, cLogInfo, ("\nInvalid Dump Flag: %X\n", argv[1]));
    }
}

/**
 *  @brief Monitor command handler - NVMECMB
 *
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : operation
 */
void CmdNvmeCmb(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (argc > 0)
    {
        IpcAdminCmdEntry_t* pEntry = NULL;
        Debug_Log(cLogHost, cLogInfo, ("\n[CmdNvmeCmb] %d\n", argv[0]));
        pEntry = (IpcAdminCmdEntry_t*)HalIpcc_RequestProducerQueueEntry(gMonitorIpccSqMgr[cBeC0IpcToAdmin], sizeof(IpcAdminCmdEntry_t));
        if (pEntry == NULL)
        {
            Debug_Log(cLogHost, cLogInfo, ("\n no availble SQ entry to submit admin Cmd.\n"));
            return;
        }
        pEntry->internalOnly = 1;
        pEntry->internal.opc = cIpcOpcBeMonitorCmdInfo;
        pEntry->internal.msg[0] = cMonCmdOpcNvmeCmb;
        pEntry->internal.msg[1] = argv[0];
        HalIpcc_UpdateProducerQueueWrPtr(gMonitorIpccSqMgr[cBeC0IpcToAdmin], sizeof(IpcAdminCmdEntry_t));
    }
}

/**
 *  @brief Send Admin message thru Ipc from monitor module to data processore core
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : operation
 */
void CmdFctActNvme(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (argc > 0)
    {
        IpcAdminCmdEntry_t* pEntry = NULL;
        Debug_Log(cLogHost, cLogInfo, ("\n[UartCmdToDp0] %d\n", argv[0]));
        pEntry = (IpcAdminCmdEntry_t*)HalIpcc_RequestProducerQueueEntry(gMonitorIpccSqMgr[cBeC0IpcToDp0], sizeof(IpcAdminCmdEntry_t));
        if (pEntry == NULL)
        {
            Debug_Log(cLogHost, cLogInfo, ("\n no availble SQ entry to submit admin Cmd.\n"));
            return;
        }
        pEntry->internalOnly = 1;
        pEntry->internal.opc = cIpcOpcBeMonitorCmdInfo;
        pEntry->internal.msg[0] = cMonCmdOpcFctActNvme;
        pEntry->internal.msg[1] = argv[0];
        HalIpcc_UpdateProducerQueueWrPtr(gMonitorIpccSqMgr[cBeC0IpcToDp0], sizeof(IpcAdminCmdEntry_t));

        Debug_Log(cLogHost, cLogInfo, ("\n[UartCmdToDp1] %d\n", argv[0]));
        pEntry = (IpcAdminCmdEntry_t*)HalIpcc_RequestProducerQueueEntry(gMonitorIpccSqMgr[cBeC0IpcToDp1], sizeof(IpcAdminCmdEntry_t));
        if (pEntry == NULL)
        {
            Debug_Log(cLogHost, cLogInfo, ("\n no availble SQ entry to submit admin Cmd.\n"));
            return;
        }
        pEntry->internalOnly = 1;
        pEntry->internal.opc = cIpcOpcBeMonitorCmdInfo;
        pEntry->internal.msg[0] = cMonCmdOpcFctActNvme;
        pEntry->internal.msg[1] = argv[0];
        HalIpcc_UpdateProducerQueueWrPtr(gMonitorIpccSqMgr[cBeC0IpcToDp1], sizeof(IpcAdminCmdEntry_t));
    }
}
