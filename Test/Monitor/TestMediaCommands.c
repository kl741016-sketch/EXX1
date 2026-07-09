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
//
//! @file TestMediaCommands.c
//! @brief Source of Test Media command
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_IDS

#include "Monitor.h"
#include "MessageTypes.h"
#include "ErrorCodes.h"
#include "Media.h"
#include "MediaTest.h"
#include "MediaIpc.h"
#include "MemIo.h"
#include "HalIpcc.h"
#include "MemAlloc.h"
#include "Debug.h"
#include "Taa.h"
#include "SharedRegion.h"
#include "MediaUtil.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------
const uint32_t cTestMediaTimeout = (10*1000*2000); //10 sec, (2000=1ms)
const uint32_t cTestMediaNoTimeout = 0xFFFFFFFF;
static char mDumpCmdHelper[]        = "[MEDIA] Display Media information";
static char mDumpCmdUsage[]         = "Usage: MINFO [MODULE_ID] [DUMP_FLAG]\r\n"\
                                      " MODULE_ID                                 \r\n"\
                                      "  BIT(0) - DSM Module                      \r\n"\
                                      "    DUMP_FLAG                              \r\n"\
                                      "     BIT(0) - DUMP REG                     \r\n"\
                                      "     BIT(1) - DUMP BUS MONITOR             \r\n"\
                                      "     BIT(2) - DUMP SQ                      \r\n"\
                                      "     BIT(3) - DUMP CQ                      \r\n"\
                                      "     BIT(4) - DUMP ARQ                     \r\n"\
                                      "     BIT(5) - DUMP ACQ                     \r\n"\
                                      "     BIT(6) - DUMP AIM MEM                 \r\n"\
                                      "     BIT(7) - DUMP AIM LUTLut              \r\n"\
                                      "     BIT(8) - DUMP ADTT                    \r\n"\
                                      "     BIT(9) - DUMP ADTT                    \r\n"\
                                      "  BIT(1) - ECU Module                      \r\n"\
                                      "    DUMP_FLAG                              \r\n"\
                                      "      BIT(0) - DUMP REG                    \r\n"\
                                      "      BIT(1) - DUMP BUS MONITOR            \r\n"\
                                      "  BIT(2) - FLC Module                      \r\n"\
                                      "  BIT(3) - NFID Module                     \r\n"\
                                      "    DUMP_FLAG                              \r\n"\
                                      "      BIT(0) - DUMP REG                    \r\n"\
                                      "      BIT(1) - DUMP BUS MONITOR            \r\n"\
                                      "  BIT(4) - BDS Module                      \r\n"\
                                      "    DUMP_FLAG                              \r\n"\
                                      "      BIT(0) - DUMP REG                    \r\n"\
                                      "      BIT(1) - DUMP BUS MONITOR            \r\n"\
                                      "  BIT(5) - FCT_TOP Module                  \r\n"\
                                       "\r\n";
static char memTestCmdHelper[]      = "[MEDIA] Media Memory Test - IO";
static char memTestCmdUsage[]       = "Usage: MTEST [OPT]\r\n";

static char msrwCmdHelper[]         = "[MEDIA] Media Side basic access";
static char msrwCmdUsage[]          = "Usage: MSRW [code]\r\n"\
                                      "  code[1:0]: Operation code\r\n"\
                                      "    0 - Read  \r\n"\
                                      "    1 - Write \r\n"\
                                      "    2 - Erase \r\n"\
                                      "  code[3:2]:Number of Planes\r\n"\
                                      "    0 - Single Plane\r\n"\
                                      "    1 - Dual Plane\r\n"\
                                      "    2 - Quad Plane\r\n"\
                                      "        Additional Parameters: <CH> <CE> <LUN> <BlockOffset> <WL> <SubPage> <StartOffset> <transferUnit> <OPTION> <BUFFER>\r\n"\
                                      "      CH: NAND channel number \r\n"\
                                      "      CE: NAND CE number \r\n"\
                                      "      LUN: NAND LUN number \r\n"\
                                      "      PLANE: NAND PLANE number \r\n"\
                                      "      BlockOffset: NAND block Offset \r\n"\
                                      "      WL: NAND Wordline number \r\n"\
                                      "      Subpage: Page in WL \r\n"\
                                      "      Operation mode[0]:\r\n"\
                                      "        0 - XLC mode \r\n"\
                                      "        1 - SLC mode\r\n"\
                                      "      Media Buffer Operation[0]\r\n"\
                                      "        0 - Allocate mode\r\n"\
                                      "        1 - Release mode\r\n"\
                                      "\r\n";
static char suspendTestCmdHelper[]  = "[MEDIA] Media Suspend Test - IO";
static char suspendTestCmdUsage[]   = "Usage: SUSPEND [CH] [SUSPEND_TYPE] [SP] [SLC]\r\n"\
                                      "  CH: The test channel ID for suspend\r\n"\
                                      "    0 - Channel 0\r\n"\
                                      "    1 - Channel 1\r\n"\
                                      "    2 - Channel 2\r\n"\
                                      "    3 - Channel 3\r\n"\
                                      "    4 - Channel 4\r\n"\
                                      "    5 - Channel 5\r\n"\
                                      "    6 - Channel 6\r\n"\
                                      "    7 - Channel 7\r\n"\
                                      "    8 - Channel 8\r\n"\
                                      "    9 - Channel 9\r\n"\
                                      "    10 - Channel 10\r\n"\
                                      "    11 - Channel 11\r\n"\
                                      "    12 - Channel 12\r\n"\
                                      "    13 - Channel 13\r\n"\
                                      "    14 - Channel 14\r\n"\
                                      "    15 - Channel 15\r\n"\
                                      "  SUSPEND_TYPE: Suspend type\r\n"\
                                      "    0 - Read suspend erase operation\r\n"\
                                      "    1 - Read suspend program operation\r\n"\
                                      "    2 - Program suspend erase operation\r\n"\
                                      "  SP: Using singlpe plane or multi plane\r\n"\
                                      "    0 - Single plane operation\r\n"\
                                      "    1 - Multi plane operation\r\n"\
                                      "  SLC: SLC mode or TLC mode\r\n"\
                                      "    0 - SLC mode\r\n"\
                                      "    1 - TLC mode\r\n"\
                                      "\r\n";
static char raidCmdHelper[]         = "RAID Recovery";
static char raidCmdsuage[]          = "Usage: RAID [MODE] [MEDIA CORE ID]\r\n"\
                                      "  MODE: RAID mode\r\n"\
                                      "    0 - normal mode\r\n"\
                                      "    1 - extend mode\r\n"\
                                      "    2 - external mode\r\n"\
                                      "  MEDIA CORE ID:media core id\r\n"\
                                      "    0 - media core 0\r\n"\
                                      "    1 - media core 1\r\n"\
                                      "    2 - media core 2\r\n"\
                                      "    3 - media core 3\r\n"\
                                      "\r\n";
static char auxTestCmdHelper[]         = "AUX TEST";
static char auxTestCmdsuage[]          = "Usage: AUX [code]\r\n"\
                                      "  code[3:2]:Number of Planes\r\n"\
                                      "    0 - Single Plane\r\n"\
                                      "    1 - Dual Plane\r\n"\
                                      "    Additional Parameters: <CH> <CE> <LUN> <BlockOffset> <WL> <SubPage> <StartOffset> <transferUnit> <OPTION>\r\n"\
                                      "      CH: NAND channel number (Default: 0)\r\n"\
                                      "      CE: NAND CE number (Default: 0)\r\n"\
                                      "      LUN: NAND LUN number (Default: 0)\r\n"\
                                      "      BlockOffset: NAND block Offset (Default: 0)\r\n"\
                                      "      WL: NAND Wordline number (Default: 0)\r\n"\
                                      "      Subpage: Page in WL (Default: 0)\r\n"\
                                      "      StartOffset:\r\n"\
                                      "        - Start AU offset to read in Normal Mode\r\n"\
                                      "        - Start byte to read in Long Mode\r\n"\
                                      "      TransferUnit:\r\n"\
                                      "        - AU count to read in Normal Mode\r\n"\
                                      "        - Bytes to read in Long Mode\r\n"\
                                      "      OPTION[0]:\r\n"\
                                      "        0 - XLC mode (Default)\r\n"\
                                      "        1 - SLC mode\r\n"\
                                      "      OPTION[3:1] - NAND command mode\r\n"\
                                      "        0 - Normal mode (Default)\r\n"\
                                      "        1 - Long mode\r\n"\
                                      "        2 - Page register <-> Host mode\r\n"\
                                      "        3 - NAND cell to Page register\r\n"\
                                      "      OPTION[4] - Data compare enable or disable\r\n"\
                                      "        0 - enable data compare\r\n"\
                                      "        1 - disable data compare\r\n"\
                                      "\r\n";
static char epdTestCmdHelper[]         = "ERASE PAGE DETECT";
static char epdTestCmdsuage[]          = "Usage: EPD [code]\r\n"\
                                      "  code[3:2]:Number of Planes\r\n"\
                                      "    0 - Single Plane\r\n"\
                                      "    1 - Dual Plane\r\n"\
                                      " Additional Parameters: <OPTION> \r\n"\
                                      "      OPTION[0]:\r\n"\
                                      "        0 - XLC mode (Default)\r\n"\
                                      "        1 - SLC mode\r\n"\
                                      "\r\n";
//                                      "  1 - MULTI-DIE|SERIAL-ACCESS\r\n"\
//                                      "      Sub-parameters <StartOffset> <TransferUnit> <OPTION> <# of CH> <# of CE> <# of LUN> <BUFFER>\r\n"\
//                                      "       StartOffset: Start block offset to operate (Default:0)\r\n"\
//                                      "       TransferUnit: Block count to operate (Default:1)\r\n"\
//                                      "       OPTION[0] - XLC mode (Default:0)\r\n"\
//                                      "        0 - non-SLC mode\r\n"\
//                                      "        1 - SLC mode\r\n"\
//                                      "       OPTION[4] - Enable/disable data compare during Read operation (Default:0)\r\n"\
//                                      "        0 - Disable data compare\r\n"\
//                                      "        1 - Enable data compare\r\n"\
//                                      "       # of CH : number of NAND channel to operate (Default:0 - for all NAND channels)\r\n"\
//                                      "       # of CE : number of NAND CE to operate (Default:0 - for all NAND CEs)\r\n"\
//                                      "       # of LUN: number of NAND LUN to operate (Default:0 - for all NAND LUNs)\r\n"\
//                                      "  2 - MULTI-DIE|PARALLEL-ACCESS\r\n"\
//                                      "      Sub-parameters <StartOffset> <TransferUnit> <OPTION> <# of CH> <# of CE> <# of LUN> <BUFFER>\r\n"\
//                                      "       StartOffset: Start block offset to operate (Default:0)\r\n"\
//                                      "       TransferUnit: Block count to operate (Default:1)\r\n"\
//                                      "       OPTION[0] - XLC mode\r\n"\
//                                      "        0 - non-SLC mode\r\n"\
//                                      "        1 - SLC mode\r\n"\
//                                      "       # of CH : number of NAND channel to operate (Default:0 - for all NAND channels)\r\n"\
//                                      "       # of CE : number of NAND CE to operate (Default:0 - for all NAND CEs)\r\n"\
//                                      "       # of LUN: number of NAND LUN to operate (Default:0 - for all NAND LUNs)\r\n"\
//                                      "  3 - Configure\r\n"\
//                                      "      Sub-parameters <INDEX> <VALUE>\r\n";

static char FtlFormatHelper[]         = "[MEDIA] Ftl Side baisc access";
static char FtlFormatUsage[]          = "Usage: FORMAT [FTL TEST OP] [SUB OP] [PARAM1] [PARAM2]\r\n"\
                                      "  FTL TEST OP:\r\n"\
                                      "    0 - Format Drive\r\n"\
                                      "    1 - Format Disc\r\n"\
                                      "    2 - Performance Mode\r\n"\
                                      "    3 - Ftl Dump\r\n"\
                                      "  SUB OP\r\n"\
                                      "  FTL TEST OP = 1\r\n"\
                                      "    0 - Ftl Erase\r\n"\
                                      "        PARAM1: block offset, PARAM2: block count, if = 0, erase the block to end\r\n"\
                                      "    1 - Scan Defect\r\n"\
                                      "    2 - Clear Defect\r\n"\
                                      "    3 - Clear L2P\r\n"\
                                      "  FTL TEST OP = 2\r\n"\
                                      "    0 - Write Performance mode\r\n"\
                                      "    1 - Read Performance mode\r\n"\
                                      "    2 - SLC Performance mode\r\n"\
                                      "  FTL TEST OP = 3\r\n"\
                                      "    0 - Dump Ftl Cmd\r\n"\
                                      "    1 - Dump Ftl Defect\r\n"\
                                      "    2 - Dump Ftl L2P\r\n"\
                                      "    3 - Dump Ftl Derived Information\r\n"\
                                      "\r\n";

char NandPkgConfigureHelper[]         = "[MEDIA] Configure NAND package";
char NandPkgConfigureUsage[]          = "Usage: PKGCFG  [OP] [SPEED]\r\n"\
                                      " OP:\r\n"\
                                      " 0 - Get\r\n"\
                                      " 1 - Set\r\n"\
                                      " SPEED: NAND I/F speed\r\n"\
                                      " 4 - 200MT/s\r\n"\
                                      " 5 - 266MT/s\r\n"\
                                      " 6 - 333MT/s\r\n"\
                                      " 7 - 400MT/s\r\n"\
                                      " 8 - 533MT/s\r\n"\
                                      " 9 - 666MT/s\r\n"\
                                      " 10- 800MT/s\r\n"\
                                      " 11- 1066MT/s\r\n"\
                                      " 12- 1200MT/s\r\n"\
                                      " 13- 1600MT/s\r\n"\
                                      "\r\n";
static char taaCounterCmdHelper[]      = "TAA Counter Update Enable";
static char taaCounterCmdUsage[]       = "Usage: TAACOUNTERUPDATE  [Type] [Action]]\r\n"\
                                      "Type:\r\n"\
                                      "0 - Treatment counter\r\n"\
                                      "1 - Fast communication counter \r\n"
                                      "2 - Communication counter\r\n"
                                      "Action:\r\n"\
                                      "1 - If type is treatment counter, mean enable counter\r\n"\
                                      "   - If type is fast/communication counter, mean enable counter\r\n"\
                                      "2 - If type is treatment counter, mean re-trigger counter\r\n"
                                      "  - If type is fast/communication counter, mean reset counter\r\n";

static char regTaaCounterCmdHelper[]      = "TAA Counter Register (Currently only support fast/communcation 1 counter for IO read/write data szie satatsic";
static char regTaaCounterCmdUsage[]       = "Usage: REGCOUNTER  [Type]  [Counter value] [High threhold] [Low threhold] [Monitor resource]\r\n"\
                                      "Type:\r\n"\
                                      "  0 - Fast communication counter\r\n"\
                                      "  1 - Communication counter  \r\n"
                                      "Counter value:\r\n"\
                                      "Counter initial value\r\n"\
                                      "High threhold:\r\n"\
                                      "Upperbound of counter value\r\n"
                                      "Low threhold:\r\n"
                                      "Lowerbound of counter value\r\n"
                                      "Monitor statsic value:\r\n"
                                      "  0 - Monitor read data size in byte\r\n"
                                      "  1 - Monitor write data size in byte\r\n";
static char fctsoftresetCmdHelper[]   = "FCT Soft Reset";
static char fctsoftresetCmdsuage[]    = "Usage: FCTRST [OPERATION]\r\n"\
                                      "\r\n";

static char checkFctHangCmdHelper[]  = "[MEDIA] Check whether FCT hang due to the issue of SSDD-20918 - IO";
static char checkFctHangCmdUsage[]   = "Usage: CHECKFCTHANG [EN_INTERAL_INFO]\r\n"\
                                      "  EN_INTERAL_INFO - Will Print interal informatin when FCT hang cased by known issue\r\n"\
                                      "\r\n";
//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------
/// Taa counter type
typedef enum TaaCounterType_t
{
   cFastCommuncationCounter         = 0x01,
   cCommuncationCounter             = 0x02
} TaaCounterType_t;
///  Record taa counter monitor data
typedef struct TaaConterStatistics_t
{
    uint32_t type;
    uint32_t counterValue;
} TaaConterStatistics_t;

typedef struct ParameterCheck_t
{
    uint32_t value;
    uint32_t min;
    uint32_t max;
} ParameterCheck_t;

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------
static void CmdDumpMediaInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdMTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdMediaCmdBasicAccess(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdMediaSuspend(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdRaidRecovery(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdMediaFtlFormat(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdMediaAux(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdNandPkgConfigure(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdMediaErasePageDetect(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdRegTaaCounter(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdTaaCounter(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdMediaFctSoftReset(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
static void CmdMediaCheckFctHang(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------
/// Taa counter statistics data
TaaConterStatistics_t taaReadData;
TaaConterStatistics_t taaWriteData;
uint32_t *mediaWriteBuffAddr = NULL;
uint32_t *mediaReadBuffAddr = NULL;

const MonCmdTbl_t monTestMediaCmdList[] =
{
//======================================================================================================================
//   cmd string,  help string,                  usage string,                    min-argc, auto-dec, exe_time,    handeler
//======================================================================================================================
    // Media Info Dump
    { "MINFO"       , mDumpCmdHelper           , mDumpCmdUsage,                       1,        ON,       OFF,      CmdDumpMediaInfo         },
    // Media command
    { "MSRW"        , msrwCmdHelper            , msrwCmdUsage,                        1,        ON,       OFF,      CmdMediaCmdBasicAccess   },
    { "SUSPEND"     , suspendTestCmdHelper     , suspendTestCmdUsage,                 1,        ON,       OFF,      CmdMediaSuspend          },
    { "RAID"        , raidCmdHelper            , raidCmdsuage,                        1,        ON,        ON,      CmdRaidRecovery          },
    { "Format"      , FtlFormatHelper          , FtlFormatUsage,                      0,        ON,       OFF,      CmdMediaFtlFormat        },
    { "AUX"         , auxTestCmdHelper         , auxTestCmdsuage,                     1,        ON,       OFF,      CmdMediaAux              },
    { "PKGCFG"      , NandPkgConfigureHelper   , NandPkgConfigureUsage,               1,        ON,       OFF,      CmdNandPkgConfigure      },
    { "EPD"         , epdTestCmdHelper         , epdTestCmdsuage,                     1,        ON,       OFF,      CmdMediaErasePageDetect  },
    { "REGCOUNTER"  , regTaaCounterCmdHelper   , regTaaCounterCmdUsage,               5,        ON,       OFF,      CmdRegTaaCounter         },
    { "TAACOUNTER"  , taaCounterCmdHelper      , taaCounterCmdUsage,                  2,        ON,       OFF,      CmdTaaCounter            },
    { "FCTRST"      , fctsoftresetCmdHelper    , fctsoftresetCmdsuage,                0,        ON,       OFF,      CmdMediaFctSoftReset     },
    { "CHECK"       , checkFctHangCmdHelper    , checkFctHangCmdUsage,                1,        ON,       OFF,      CmdMediaCheckFctHang     },
    // The last line (DON'T CHANGE BELOW).
    { ""            , ""                       , "",                                  0,       OFF,       OFF,      NULL                     }    // EOT
};

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
extern Fcl_t gFcl;

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------
extern void HandleDumpQueueMgr_Test(uint32_t type);
extern Error_t Media_Ipc_SendWaitMsg(SyncQueue_t syncQ, Msg_t *pMsg, uint32_t timeOutUsec);
extern Error_t Monitor_RegisterCmdList(const MonCmdTbl_t* pCmdTable);
//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------
/**
 *   TestMedia - Display Media information.\n
 *
 *   MINFO [parameter]
 *
 *   @param pCmdStr                  command string buffer pointer
 *   @param argc                     argument count if auto-decode is enabled
 *   @param argv                     argument values if auto-decode is enabled
 *                                       argv[0] : parameter
 *
 *    @return none
 */
static void CmdDumpMediaInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg = {0};

    MSG_SET_SERVICE_HEADER(msg, cSfnDumpInfo);
    msg.param[0] = (argc > 0) ? argv[0] : 0xFF;
    msg.param[1] = (argc > 1) ? argv[1] : 0xFF;

    Media_Ipc_SendWaitMsg(cSyncUart2MediaSq, (Msg_t *)&msg, cTestMediaNoTimeout);
}

/**
 *   TestMedia - Media Side basic access
 *
 *   MSRW [command]
 *
 *   @param pCmdStr                  command string buffer pointer
 *   @param argc                     argument count if auto-decode is enabled
 *   @param argv                     argument values if auto-decode is enabled
 *                                       argv[0] : command
 *
 *   @return none
 */

void CmdMediaCmdBasicAccess(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Error_t err = cEcNoError;
    uint32_t auFormatIdx = 0;
    uint32_t mediaBufAddr = 0;
    Msg_t msg = {0};
    FclTestCmd_t *pCmd = (FclTestCmd_t *)&msg.param[0];
    uint32_t idx;

    if (GET_GP_FROM_CMD(argv[0]) == cMediaFclTestSingleAccess)
    {
        ParameterCheck_t ParameterCheck[]=
        {
            { GET_OP_FROM_CMD(argv[0]), 0, cErase + 1},                             // Command
            { GET_PLANE_FROM_CMD(argv[0]), 1, NAND_PLANES + 1},                     // plane operation
            { argc > 1 ? argv[1] : 0,                  0, NAND_CHANNELS},           // channel
            { argc > 2 ? argv[2] : 0,                  0, NAND_CES},                // ce
            { argc > 3 ? argv[3] : 0,                  0, NAND_LUNS},               // lun
            { argc > 4 ? argv[4] : 0,                  0, NAND_PLANES},             // plane
            { argc > 5 ? argv[5] : 0,                  0, NAND_BLOCKS_PER_PLANE},   // block
            { argc > 6 ? argv[6] : 0,                  0, NAND_WLS_PER_BLOCK},      // wl
            { argc > 7 ? argv[7] : 0,                  0, NAND_SUBPAGES_PER_WL},    // subPage
            { argc > 8 ? argv[8] : 0,                  0, NAND_AUS_PER_PLANE},      // start offset
            { argc > 9 ? argv[9] & 0x1 : 0,            0, cSlcMode + 1},            // Nand Operation mode
            { argc > 10 ? argv[10] : 0,                0, cBufferModeEnd}           // Media buffer Operation mode
        };

        if (argv[10] == cBufferReleaseMode)
        {
            if ((mediaWriteBuffAddr != NULL) || (mediaReadBuffAddr != NULL))
            {
                //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
                //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
                mediaWriteBuffAddr = NULL;
                mediaReadBuffAddr = NULL;
                Debug_Log(cLogMedia, cLogInfo, ("Memory Release Done!!!\n"));
                return;
            }
        }

        uint32_t parameterCheckNum = sizeof(ParameterCheck)/sizeof(ParameterCheck_t);

        for (idx = 0; idx < parameterCheckNum ; idx++)
        {
            Debug_Log(cLogMedia, cLogDebug, (" argcNum =%d, value = %d, min=%d, max=%d\n", i, ParameterCheck[idx].value, ParameterCheck[idx].min, ParameterCheck[idx].max));
            PARAMETER_CHECK((ParameterCheck[i].value >= ParameterCheck[idx].min) && (ParameterCheck[idx].value < ParameterCheck[idx].max), err)
            Debug_Log(cLogMedia, cLogDebug, ("errorStatus = %d\n", err));

            if (err != cEcNoError)
            {
                Debug_Log(cLogMedia, cLogError, ("Invalid parameter, Please check!!!\n"));
                return;
            }
        }

        if (argv[9] == cSlcMode)
        {
            PARAMETER_CHECK(argv[7] == 0, err)

            if (err != cEcNoError)
            {
                Debug_Log(cLogMedia, cLogError, ("Invalid parameter, Please check!!!\n"));
                return;
            }
        }

        if ((GET_PLANE_FROM_CMD(argv[0]) == NAND_PLANES) && (argv[8] != 0) && (GET_OP_FROM_CMD(argv[0]) ==cIoRead))
        {
            Debug_Log(cLogMedia, cLogError, ("Invalid parameter, Please check!!!\n"));
            return;
        }

        uint32_t auSize = gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize;

        if (GET_OP_FROM_CMD(argv[0]) == cIoRead)
        {
            if (mediaReadBuffAddr == NULL)
            {
                mediaReadBuffAddr = (uint32_t *)DDR_AllocBuffer("mediaReadBuff", (gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize +
                                                                 gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) *
                                                                    8,
                                                                8);
                if (mediaReadBuffAddr == NULL)
                {
                    Debug_Log(cLogMedia, cLogError, ("Failed to allocate memory!!!\n"));
                    return;
                }
                else
                {
                    MEM_CLR(mediaReadBuffAddr , ALIGN_CEIL((gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize +
                                                                 gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) *
                                                                    8 , 8));
                    mediaBufAddr = (uint32_t)mediaReadBuffAddr;
                }
            }
            else
            {
                mediaBufAddr = (uint32_t)mediaReadBuffAddr;
            }
        }
        else// cIoWrite case
        {
            if (mediaWriteBuffAddr == NULL)
            {
                mediaWriteBuffAddr = (uint32_t *)DDR_AllocBuffer("mediaWriteBuff", (gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize +
                                                                  gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) *
                                                                     24,
                                                                 8);
                if (mediaWriteBuffAddr == NULL)
                {
                    Debug_Log(cLogMedia, cLogError, ("Failed to allocate memory!!!\n"));
                    return;
                }
                else
                {
                    MEM_CLR(mediaWriteBuffAddr , ALIGN_CEIL((gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize +
                                                                  gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) *
                                                                     24 , 8));
                    mediaBufAddr = (uint32_t)mediaWriteBuffAddr;
                }
            }
            else
            {
                mediaBufAddr = (uint32_t)mediaWriteBuffAddr;
            }
        }
        MSG_SET_SERVICE_HEADER(msg, cSfnMediaCmdBasicAccess);

        pCmd->field.cmd = argc > 0 ? argv[0] : 0; // Command
        pCmd->field.planes = GET_PLANE_FROM_CMD(pCmd->field.cmd);

        pCmd->field.channel =       argc > 1 ? argv[1] : 0;       // channel
        pCmd->field.ce =            argc > 2 ? argv[2] : 0;       // ce
        pCmd->field.lun =           argc > 3 ? argv[3] : 0;       // lun
        pCmd->field.plane =         argc > 4 ? argv[4] : 0;       // plane
        pCmd->field.block =         argc > 5 ? argv[5] : 0;       // block1
        pCmd->field.wl =            argc > 6 ? argv[6] : 0;       // WL
        pCmd->field.subPage =       argc > 7 ? argv[7] : 0;       // subPage
        pCmd->field.startOffset =   argc > 8 ? argv[8] : 0;       // start offset
        pCmd->field.attribute.dw =  argc > 9 ? argv[9] : 0;     // option: cNonSlcMode
        pCmd->field.xferCnt =       NAND_AUS_PER_PLANE - pCmd->field.startOffset ;  // transfer unit
        pCmd->field.bufferAddress = mediaBufAddr;  // buffer address

        Media_Ipc_SendWaitMsg(cSyncUart2MediaSq, (Msg_t *)&msg, cTestMediaNoTimeout);
        if (GET_OP_FROM_CMD(argv[0]) == cIoRead)
        {
            uint32_t page = pCmd->field.wl * cTlcPage + pCmd->field.subPage;

            Media_BufferCompare((uint8_t *)((uint32_t)mediaWriteBuffAddr + (auSize * (4 * NandPkg_GetSubpageIndex(page) + pCmd->field.startOffset) * pCmd->field.planes)), (uint8_t *)mediaReadBuffAddr, auSize * pCmd->field.xferCnt * pCmd->field.planes);
        }
    }
    else if (GET_GP_FROM_CMD(argv[0]) == cMediaFclTestMultipleAccessOneByOne)
    {
        Debug_Log(cLogMedia, cLogInfo, ("tMultipleAccessOneByOne!!!\n"));

        uint32_t mediaBufAddr = (uint32_t)DDR_AllocBuffer("mediaBufferAddr", (gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize +
                                                           gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) *
                                                              24,
                                                          8);
        if (mediaBufAddr == NULL)
        {
            Debug_Log(cLogMedia, cLogError, ("Failed to allocate memory!!!\n"));
            return;
        }
        MEM_CLR(mediaBufAddr , ALIGN_CEIL((gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize +
                                                           gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) *
                                                              24 , 8));
        MSG_SET_SERVICE_HEADER(msg, cSfnMediaCmdBasicAccess);

        pCmd->field.cmd = argc > 0 ? argv[0] : 0; // Command
        pCmd->field.planes = GET_PLANE_FROM_CMD(pCmd->field.cmd);

        pCmd->field.startOffset   =  (argc > 1) ? argv[1] : 0;  // start offset
        pCmd->field.block         =  (argc > 2) ? argv[2] : 1;  // transfer unit
        pCmd->field.attribute.dw  =  (argc > 3) ? argv[3] : 0;  // option
        pCmd->field.channel       =  (argc > 4) ? argv[4] : 0;  // # of channel
        pCmd->field.ce            =  (argc > 5) ? argv[5] : 0;  // # of ce
        pCmd->field.lun           =  (argc > 6) ? argv[6] : 0;  // # of lun
        pCmd->field.xferCnt       =  NAND_AUS_PER_PLANE;
        pCmd->field.bufferAddress = mediaBufAddr; // buffer address

        Media_Ipc_SendWaitMsg(cSyncUart2MediaSq, (Msg_t *)&msg, cTestMediaNoTimeout);
        //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
    }
    else if (GET_GP_FROM_CMD(argv[0]) == cMediaFclTestMultipleAccess)
    {
        Debug_Log(cLogMedia, cLogInfo, ("MultipleAccess!!!\n"));

        uint32_t mediaBufAddr = (uint32_t)DDR_AllocBuffer("mediaBufAddr", (gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) * 24, 8);
        if (mediaBufAddr == NULL)
        {
            Debug_Log(cLogMedia, cLogError, ("Failed to allocate memory!!!\n"));
            return;
        }
        MEM_CLR(mediaBufAddr , ALIGN_CEIL((gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) * 24 , 8));
        MSG_SET_SERVICE_HEADER(msg, cSfnMediaCmdBasicAccess);
        pCmd->field.cmd = (argc > 0) ? argv[0] : 0; // Command
        pCmd->field.planes = GET_PLANE_FROM_CMD(pCmd->field.cmd);

        pCmd->field.startOffset   =  (argc > 1) ? argv[1] : 0; // start offset
        pCmd->field.xferCnt       =  (argc > 2) ? argv[2] : 1; // transfer unit
        pCmd->field.attribute.dw  =  (argc > 3) ? argv[3] : 0; // option
        pCmd->field.channel       =  (argc > 4) ? argv[4] : 0; // # of channel
        pCmd->field.ce            =  (argc > 5) ? argv[5] : 0; // # of ce
        pCmd->field.lun           =  (argc > 6) ? argv[6] : 0; // # of lun
        pCmd->field.bufferAddress =  (argc > 7) ? argv[7] : mediaBufAddr; // buffer address

        Media_Ipc_SendWaitMsg(cSyncUart2MediaSq, (Msg_t *)&msg, cTestMediaNoTimeout);
        //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
    }
}

/**
 *   TestMedia - Media suspend test case.\n
 *
 *   MINFO [parameter]
 *
 *   @param pCmdStr                  command string buffer pointer
 *   @param argc                     argument count if auto-decode is enabled
 *   @param argv                     argument values if auto-decode is enabled
 *                                       argv[0] : parameter
 *
 *   @return none
 */
//-----------------------------------------------------------------------------
static void CmdMediaSuspend(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg = {0};

    MSG_SET_SERVICE_HEADER(msg, cSfnMediaCmdProgramEraseSuspendResume);
    uint32_t testBuffer = (uint32_t)DDR_AllocBuffer("testBuffer", (gFcl.flcEcuAuFmtInfo[cMediaAuFmtNormal].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[cMediaAuFmtNormal].mediaMetadataSize) * 24, 8);
    MEM_CLR(testBuffer , ALIGN_CEIL((gFcl.flcEcuAuFmtInfo[cMediaAuFmtNormal].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[cMediaAuFmtNormal].mediaMetadataSize) * 24 , 8));

    msg.param[0] = (argc > 0) ? argv[0] : 0;                                // Test channel ID
    msg.param[1] = (argc > 1) ? argv[1] : cMediaFclTestReadSuspendErase;    // Test suspend type
    msg.param[2] = (argc > 2) ? argv[2] : true;                             // Single plane or Multi plane
    msg.param[3] = (argc > 3) ? argv[3] : false;                            // SLC or TLC
    msg.param[4] = testBuffer;                                              // Test buffer address

    //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
    Media_Ipc_SendWaitMsg(cSyncUart2MediaSq, (Msg_t *)&msg, cTestMediaNoTimeout);
}

/**
 *   TestMedia - Ftl test case.\n
 *
 *   FTL [parameter]
 *
 *    @param pCmdStr                  command string buffer pointer
 *    @param argc                     argument count if auto-decode is enabled
 *    @param argv                     argument values if auto-decode is enabled
 *                                        argv[0] : parameter
 *
 *    @return none
 */
//-----------------------------------------------------------------------------
static void CmdMediaFtlFormat(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg = {0};

    MSG_SET_SERVICE_HEADER(msg, cSfnMediaFtlFormat);

    msg.param[0] = (argc > 0) ? argv[0] : 0;                                //ftl type
    msg.param[1] = (argc > 1) ? argv[1] : 0;
    msg.param[2] = (argc > 2) ? argv[2] : 0;
    msg.param[3] = (argc > 3) ? argv[3] : 0;

    Media_Ipc_SendWaitMsg(cSyncUart2MediaSq, (Msg_t *)&msg, cTestMediaNoTimeout);
}

/**
 *    One time Initialization of Test monitor commands.\n
 *    - Register test monitor commands.
 *    - Alloc temporary buffer for NAND access.
 *
 *   @return void
 **/
void MonMediaCmds_OneTimeInit(void)
{
    Error_t error = cEcNoError;

#if (_MEDIA_ == MEDIA_NAND)
    error = Monitor_RegisterCmdList(monTestMediaCmdList);
    //error = 0;
    if (error == cEcNoError)
    {
        Debug_Log(cLogMedia, cLogInfo, ("Register the monitor system commands list successfully.\n"));
    }
    else
    {
        Debug_Log(cLogMedia, cLogInfo, ("Register the monitor system commands list error.\n"));
    }
#endif

}

/**
 *   @brief  Monitor command handler - RAID recovery test.\n
 *
 *           PSFLASH bufferAddress flashAddress count\n
 *
 *   @param[in]  pCmdStr     command string buffer pointer
 *   @param[in]  argc        argument count
 *   @param[in]  argv        argument values list pointer
 *                           argv[0] : RAID mode
 *                                   0:normal mode
 *                                   1:extend mode
 *                                   2:external mode
 *                           argv[0] : media core Id
 *                                   - 0:core 0
 *                                   - 1:core 1
 *                                   - 2:core 2
 *                                   - 3:core 3
 *
 *    @return     void
 **/
void CmdRaidRecovery(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg = {0};

    MSG_SET_SERVICE_HEADER(msg, cSfnEcuRaidTest);

    msg.param[0] = (argc > 0) ? argv[0] : 0;
    msg.param[1] = (argc > 1) ? argv[1] : 0;

    Media_Ipc_SendWaitMsg(cSyncUart2MediaSq, (Msg_t *)&msg, cTestMediaNoTimeout);
}

/**
 *    TestMedia - Media Side basic access with aux test.\n
 *
 *   MSRW [command]
 *
 *   @param pCmdStr                  command string buffer pointer
 *   @param argc                     argument count if auto-decode is enabled
 *   @param argv                     argument values if auto-decode is enabled
 *                                       argv[0] : command
 *
 *   @return none
 **/
void CmdMediaAux(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg = {0};
    FclTestCmd_t *pCmd = (FclTestCmd_t *)&msg.param[0];
    uint32_t auFormatIdx = 0;
    uint32_t block = 0, plane = 0;
    // Allocate DRAM size: AU size (4KB = 4108) * 24 (2 planes * 3 pages * 4 AUs) = 96 KB
    uint32_t mediaBufAddr = (uint32_t)DDR_AllocBuffer("mediaBufAddr", (gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize +
                                                       gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) * 24, 8);
    if (mediaBufAddr == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("Failed to allocate memory!!!\n"));
        return;
    }
    MEM_CLR(mediaBufAddr , ALIGN_CEIL((gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize +
                                                       gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) * 24 , 8));

    MSG_SET_SERVICE_HEADER(msg, cSfnMediaCmdAuxTest);
    pCmd->field.cmd = (argc > 0) ? argv[0] : 0; // Command
    pCmd->field.planes = GET_PLANE_FROM_CMD(pCmd->field.cmd);

    if (argc > 4)
    {
        plane = GET_L2P_PLANE(argv[4]);
        block = GET_L2P_BLOCK(argv[4]);
        Debug_Log(cLogMedia, cLogDebug, ("argv[4]=%d, planes=%d, plane=%d, block=%d\n", argv[4], pCmd->field.planes, plane, block));
    }
    pCmd->field.channel       = (argc > 1) ? argv[1] : 0;   // channel
    pCmd->field.ce            = (argc > 2) ? argv[2] : 0;   // ce
    pCmd->field.lun           = (argc > 3) ? argv[3] : 0;   // lun
    pCmd->field.plane         = (argc > 4) ? plane   : 0;   // plane
    pCmd->field.block         = (argc > 4) ? block   : 0;   // block
    pCmd->field.wl            = (argc > 5) ? argv[5] : 0;   // WL
    pCmd->field.subPage       = (argc > 6) ? argv[6] : 0;   // subPage
    pCmd->field.startOffset   = (argc > 7) ? argv[7] : 0;   // start offset
    pCmd->field.xferCnt       = (argc > 8) ? argv[8] : 0;   // transfer unit
    pCmd->field.attribute.dw  = (argc > 9) ? argv[9] : 0;   // option: cNonSlcMode
    pCmd->field.bufferAddress = mediaBufAddr;               // buffer address
    Media_Ipc_SendWaitMsg(cSyncUart2MediaSq, (Msg_t *)&msg, cTestMediaNoTimeout);

    //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
}

/**
 *    TestMedia - Configure NAND Package.\n
 *
 *   PKGCFG [op] [mode] [speed]
 *
 *   @param pCmdStr                  command string buffer pointer
 *   @param argc                     argument count if auto-decode is enabled
 *   @param argv                     argument values if auto-decode is enabled
 *                                       argv[0] : Operation - Get(0), Set(1)
 *                                       argv[1] : NAND I/F Speed
 *
 *   @return none
 **/
static void CmdNandPkgConfigure(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg = {0};

    if (argv[0] == 0)
    {
        MSG_SET_SERVICE_HEADER(msg, cSfnGetNandPkgCfg);
    }
    else
    {
        MSG_SET_SERVICE_HEADER(msg, cSfnSetNandPkgCfg);
        msg.param[0] = (argc > 0) ? argv[0] : 0;
        msg.param[1] = (argc > 1) ? argv[1] : 0;
    }

    Media_Ipc_SendWaitMsg(cSyncUart2MediaSq, (Msg_t *)&msg, cTestMediaNoTimeout);
}

/**
 *   TestMedia - Media Side basic access with Erase Page Detect test.\n
 *
 *   MSRW [command]
 *
 *   @param pCmdStr                  command string buffer pointer
 *   @param argc                     argument count if auto-decode is enabled
 *   @param argv                     argument values if auto-decode is enabled
 *                                   argv[0] : command
 *
 *   @return none
 **/
void CmdMediaErasePageDetect(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg = {0};
    FclTestCmd_t *pCmd = (FclTestCmd_t *)&msg.param[0];
    uint32_t auFormatIdx = 0;
    uint32_t mediaBufAddr = (uint32_t)DDR_AllocBuffer("mediaBufAddr", (gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) * 12, 8);
    if (mediaBufAddr == NULL)
    {
        Debug_Log(cLogMedia, cLogError, ("Failed to allocate memory!!!\n"));
        return;
    }
    MEM_CLR(mediaBufAddr , ALIGN_CEIL((gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize + gFcl.flcEcuAuFmtInfo[auFormatIdx].mediaMetadataSize) * 12 , 8));

    MSG_SET_SERVICE_HEADER(msg, cSfnMediaCmdErasePageDetectTest);
    pCmd->field.cmd           = (argc > 0) ? argv[0] : 0;             // Command
    pCmd->field.planes        = GET_PLANE_FROM_CMD(pCmd->field.cmd);
    pCmd->field.attribute.dw  = (argc > 1) ? argv[1] : 0;             // option: cNonSlcMode
    pCmd->field.bufferAddress = mediaBufAddr;                         // buffer address

    Media_Ipc_SendWaitMsg(cSyncUart2MediaSq, (Msg_t *)&msg, cTestMediaNoTimeout);

    //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
}

/**
 *  Register Taa Counter  command
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : type
 *                                  0 - Fast communication counter
 *                                  1 - Communication counter
 *                          argv[1] : Counter value
 *                                  Counter initial value
 *                          argv[2] : High threshold
 *                                  Counter upper bound
 *                          argv[3] : Low threshold
 *                                  Counter lower bound
 *                          argv[4] : Monitor statistic value
 *                                  0 - monitor read data size in byte
 *                                  1 - monitor write data size in byte
 */
void CmdRegTaaCounter(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t taaType = argv[0];
    uint32_t taaCounterValue = argv[1];
    uint32_t taaHighThreshold = argv[2];
    uint32_t taaLowThreshold = argv[3];
    uint32_t taaMoniterData = argv[4];

    gTaaCounterUpdateEnable = 1;
    if (taaType == 0)
    {
        if (taaMoniterData == 0)
        {
            taaReadData.type = cFastCommuncationCounter;
            taaReadData.counterValue =  taaCounterValue;
            if (gPFcReadCommCtx != NULL)
            {
                //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
            }
            gPFcReadCommCtx = Taa_InitCommuncationCounter(taaCounterValue, taaHighThreshold, taaLowThreshold);
        }
        else
        {
            taaWriteData.type = cFastCommuncationCounter;
            taaWriteData.counterValue =  taaCounterValue;
            if (gPFcWriteCommCtx != NULL)
            {
                //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
            }
            gPFcWriteCommCtx = Taa_InitCommuncationCounter(taaCounterValue, taaHighThreshold, taaLowThreshold);
        }
    }
    else if (taaType == 1)
    {
       if (taaMoniterData == 0)
       {
            taaReadData.type = cCommuncationCounter;
            taaReadData.counterValue =  taaCounterValue;
            if (gPReadCommCtx != NULL)
            {
                //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
            }
            gPReadCommCtx = Taa_InitCommuncationCounter(taaCounterValue, taaHighThreshold, taaLowThreshold);
        }
        else
        {
            taaWriteData.type = cCommuncationCounter;
            taaWriteData.counterValue =  taaCounterValue;
            if (gPWriteCommCtx != NULL)
            {
                //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
            }
            gPWriteCommCtx = Taa_InitCommuncationCounter(taaCounterValue, taaHighThreshold, taaLowThreshold);
        }
    }
 }

/**
 *  Taa Counter Update test command
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : type:
 *                                  0 - Treatment counte
 *                                  1 - Fast communication counter
 *                                  2 - Communication counter
 *                          argv[1] : action:
 *                                  1 - If type is treatment counter, mean enable counter
 *                                    - If type is fast communication counter or communication counter  , mean enable counter
 *                                  2 - If type is treatment counter, mean re-trigger counter
 *                                    - If type is fast communication counter or communication counter, mean reset counter
 */
void CmdTaaCounter(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    uint32_t taaType = argv[0];
    uint32_t taaAction = argv[1];

    uint32_t treatmentCounterDefault = 0x13;
    uint32_t incrementMax = 0xFFFF;
    uint32_t dataReadSize = gIoReadTotalSizeInByte;
    uint32_t dataWriteSize = gIoWriteTotalSizeInByte;
    uint32_t ioReadCount =  gIoReadTotalSizeInByte / incrementMax;
    uint32_t ioWriteCount = gIoWriteTotalSizeInByte / incrementMax;
    uint32_t idx;

    Debug_Log(cLogMonitor, cLogInfo, ("\n Read Cmd Count =%X,  Write Cmd Count =%X\n", gIoReadCount, gIoWriteCount));
    Debug_Log(cLogMonitor, cLogInfo, ("\n data Read Size =%X,  data Write Size =%X\n", dataReadSize, dataWriteSize));

    if (taaType == 0)
    {
        if (taaAction == 1)
        {
             Debug_Log(cLogMonitor, cLogInfo, ("\n Enable TAA treatment Counter\n"));
             HalTaa_InitTreatmentCounter((uint64_t)gPTreatCtx,0x1,TRUE,0x500,0); ///<initial timer()
        }
        else if (taaAction == 2)
        {
             Debug_Log(cLogMonitor, cLogInfo, ("\n Reset TAA treatment Counter value to default\n"));
             ResetCommunicationCouter((uint64_t)gPTreatCtx, treatmentCounterDefault);
        }

        HalCpu_DelayUsec(1000);
        gTaaCounterUpdateEnable = 1;
    }
    else if (taaType == 1)
    {
        if (taaAction == 1)
        {
            Debug_Log(cLogMonitor, cLogInfo, ("\n Enable or re-trigger TAA Fast/Commnucation Counter\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("\n Current IO read data:0x%X, write data:0x%X\n", gIoReadTotalSizeInByte, gIoWriteTotalSizeInByte));

            // Update counter value by IO read/write count
            if (taaReadData.type == cFastCommuncationCounter)
            {
                if (gPFcReadCommCtx == NULL)
                {
                    Debug_Log(cLogMonitor, cLogInfo, ("\n Please Register TAA Fast Commnucation for statsic read data countby command REGCOUNTER first\n"));
                }
                else
                {
                    for (idx = 0; idx <= ioReadCount; idx++)
                    {
                       if (dataReadSize < incrementMax)
                       {
                           FastCommunicationCouterUpdate((uint64_t)gPFcReadCommCtx, cTaaIncrement, dataReadSize); ///< increase Fast Communication counter value
                       }
                       else
                       {
                           FastCommunicationCouterUpdate((uint64_t)gPFcReadCommCtx, cTaaIncrement, incrementMax); ///< increase Fast Communication counter value
                           dataReadSize -= incrementMax;
                       }
                    }
                }
            }
            if (taaWriteData.type == cFastCommuncationCounter)
            {
                if (gPFcWriteCommCtx == NULL)
                {
                    Debug_Log(cLogMonitor, cLogInfo, ("\n Please Register TAA Fast Commnucation for statsic write data count by command REGCOUNTER first\n"));
                }
                else
                {
                    for (i = 0; i <= ioWriteCount; i++)
                    {
                        if (dataWriteSize < incrementMax)
                        {
                            FastCommunicationCouterUpdate((uint64_t)gPFcWriteCommCtx, cTaaIncrement, dataWriteSize); ///< increase Fast Communication counter value
                        }
                        else
                        {
                            FastCommunicationCouterUpdate((uint64_t)gPFcWriteCommCtx, cTaaIncrement, incrementMax); ///< increase Fast Communication counter value
                            dataWriteSize -= incrementMax;
                        }
                    }
                }
            }
            HalCpu_DelayUsec(1000);
            gTaaCounterUpdateEnable = 1;
        }
        else if (taaAction == 2)
        {
             Debug_Log(cLogMonitor, cLogInfo, ("\n Reset and Disable Counting for TAA Fast Commnucation Counter\n"));
             // Disable counter check in media fiber
             gTaaCounterUpdateEnable = 0;

             if (taaReadData.type == cFastCommuncationCounter)
             {
                 if (gPFcReadCommCtx == NULL)
                 {
                     Debug_Log(cLogMonitor, cLogInfo, ("\n Please Register TAA Fast Commnucation for statsic read count by command REGCOUNTER first\n"));
                 }
                 else
                 {
                     ResetFastCommunicationCouter((uint64_t)gPFcReadCommCtx, taaReadData.counterValue);
                 }
             }
             if (taaWriteData.type == cFastCommuncationCounter)
             {
                 if (gPFcWriteCommCtx == NULL)
                 {
                     Debug_Log(cLogMonitor, cLogInfo, ("\n Please Register TAA Fast Commnucation for statsic write data count by command REGCOUNTER first\n"));
                 }
                 else
                 {
                     ResetFastCommunicationCouter((uint64_t)gPFcWriteCommCtx, taaWriteData.counterValue);
                 }
             }
        }
    }
    else if (taaType == 2)
    {
        if (taaAction == 1)
        {
            Debug_Log(cLogMonitor, cLogInfo, ("\n Enable or re-trigger TAA Commnucation Counter\n"));
            Debug_Log(cLogMonitor, cLogInfo, ("\n Read Cmd Count =%X,  Write Cmd Count =%X\n", gIoReadCount, gIoWriteCount));
            Debug_Log(cLogMonitor, cLogInfo, ("\n Current IO read data:0x%X, write data:0x%X\n", gIoReadTotalSizeInByte, gIoWriteTotalSizeInByte));

            // Update counter value by IO read/write count
            if (taaReadData.type == cCommuncationCounter)
            {
                if (gPReadCommCtx == NULL)
                {
                    Debug_Log(cLogMonitor, cLogInfo, ("\n Please Register TAA Commnucation for statsic read data count by command REGCOUNTER first\n"));
                }
                else
                {
                    for (idx = 0; idx <= ioReadCount; idx++)
                    {
                        if (dataReadSize < incrementMax)
                        {
                            CommunicationCouterUpdate((uint64_t)gPReadCommCtx, cTaaIncrement, dataReadSize); // increase Communication counter value
                        }
                        else
                        {
                            CommunicationCouterUpdate((uint64_t)gPReadCommCtx, cTaaIncrement, incrementMax); // increase Communication counter value
                            dataReadSize -= incrementMax;
                        }
                    }
                }
            }
            if (taaWriteData.type == cCommuncationCounter)
            {
                if (gPWriteCommCtx == NULL)
                {
                    Debug_Log(cLogMonitor, cLogInfo, ("\n Please Register TAA Commnucation for statsic write data count by command REGCOUNTER first\n"));
                }
                else
                {
                    for (idx = 0; idx <= ioWriteCount; idx++)
                    {
                        if (dataWriteSize < incrementMax)
                        {
                            CommunicationCouterUpdate((uint64_t)gPWriteCommCtx, cTaaIncrement, dataWriteSize); // increase Communication counter value
                        }
                        else
                        {
                            CommunicationCouterUpdate((uint64_t)gPWriteCommCtx, cTaaIncrement, incrementMax); // increase Communication counter value
                            dataWriteSize -= incrementMax;
                        }
                    }
                }
            }
            HalCpu_DelayUsec(1000);
            gTaaCounterUpdateEnable = 1;
        }
        else if (taaAction == 2)
        {
            Debug_Log(cLogMonitor, cLogInfo, ("\n Reset and Disable Counting for TAA Commnucation Counter\n"));
            // Disable counter check in media fiber
            gTaaCounterUpdateEnable = 0;
            // Reset IO read/write count to default
            if (taaReadData.type == cCommuncationCounter)
            {
                if (gPReadCommCtx == NULL)
                {
                    Debug_Log(cLogMonitor, cLogInfo, ("\n Please Register TAA Commnucation by command REGCOUNTER first\n"));
                }
                else
                {
                    ResetCommunicationCouter((uint64_t)gPReadCommCtx, taaReadData.counterValue);
                }
            }
            if (taaWriteData.type == cCommuncationCounter)
            {
                if (gPWriteCommCtx == NULL)
                {
                    Debug_Log(cLogMonitor, cLogInfo, ("\n Please Register TAA Commnucation for statsic write data count by command REGCOUNTER first\n"));
                }
                else
                {
                    ResetCommunicationCouter((uint64_t)gPWriteCommCtx, taaWriteData.counterValue);
                }
            }
        }
    }
}
//-----------------------------------------------------------------------------
/**
    @brief  FCT Soft Reset test.\n

    @param[in]  pCmdStr     command string buffer pointer
    @param[in]  argc        argument count
    @param[in]  argv        argument values list pointer
                            argv[0] : media core Id
                                    - 0:core 0
                                    - 1:core 1
                                    - 2:core 2
                                    - 3:core 3

    @return     void
**/
//-----------------------------------------------------------------------------
static void CmdMediaFctSoftReset(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg = {0};

    MSG_SET_SERVICE_HEADER(msg, cSfnFctSoftReset);
    msg.param[0] = (argc > 0) ? argv[0] : 0;
    Media_Ipc_SendWaitMsg(cSyncUart2MediaSq, (Msg_t *)&msg, cTestMediaNoTimeout);
}

/**
 *   TestMedia - Check whether FCT hang is cased by known issue.\n
 *
 *   MINFO [parameter]
 *
 *   @param pCmdStr                  command string buffer pointer
 *   @param argc                     argument count if auto-decode is enabled
 *   @param argv                     argument values if auto-decode is enabled
 *                                       argv[0] : parameter
 *
 *   @return none
 */
static void CmdMediaCheckFctHang(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    Msg_t msg;

    MSG_SET_SERVICE_HEADER(msg, cSfnMediaFtlFormat);

    MSG_SET_SERVICE_HEADER(msg, cSfnMediaCmdCheckFctHang);

    msg.param[0] = (argc > 0) ? argv[0] : FALSE;   // Disable printf detail information

    Media_Ipc_SendWaitMsg(cSyncUart2MediaSq, (Msg_t *)&msg, cTestMediaNoTimeout);
}

//-----------------------------------------------------------------------------
//  Private function definitions
//-----------------------------------------------------------------------------
