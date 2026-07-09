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
#include "FirmwareConfig.h"
#include "SysTypes.h"
#include "MemoryMapR8.h"
#include "HalCpu.h"
#include "Debug.h"
#include "MemIo.h"
#include "Monitor.h"

#include "ProtocolProcessorIpc.h"

#include "MonCmdHost.h"
#include "MonCmdEngine.h"
#include "MonCmdXfer.h"
#include "MonCmdAdmin.h"
#include "MonCmdMedia.h"
#include "MonCmdFtl.h"
#include "MonCmdExtra.h"
#include "MonCmdBuffer.h"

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
static char helpCmdHelper[]         = "List all of the commands";
static char helpCmdUsage[]          = "";

static char dispCmdHelper[]         = "Display information";
static char dispCmdUsage[]          = "";

static char allocMemCmdHelper[]     = "Allocate or free memory";
static char allocMemCmdUsage[]      = "Usage: ALLOC [OP] [BYTES]\r\n"   \
                                        " OP:\r\n"                      \
                                        " 0 - Free\r\n"                 \
                                        " 1 - Allocation\r\n";

static char readMemCmdHelper[]      = "Read memories";
static char readMemCmdUsage[]       = "Usage: RMEM [ADDR] [COUNT] [DATA_SIZE]\r\n" \
                                            " DATA_SIZE:\r\n"           \
                                            " 1 - BYTE\r\n"             \
                                            " 2 - WORD (Default)\r\n"   \
                                            " 4 - DWORD\r\n";

static char writeMemCmdHelper[]     = "Write a data to memory";
static char writeMemCmdUsage[]      = "Usage: WMEM [ADDR] [DATA] [DATA_SIZE]\r\n"   \
                                            " DATA_SIZE:\r\n"           \
                                            " 1 - BYTE\r\n"             \
                                            " 2 - WORD (Default)\r\n"   \
                                            " 4 - DWORD\r\n";

static char wbmemCmdHelper[]        = "Write bits data to memory";
static char wbmemCmdUsage[]         = "Usage: WBMEM [ADDR] [End Bit] [Start Bit] [DATA] [DATA_SIZE]\r\n"   \
                                            " DATA_SIZE:\r\n"           \
                                            " 1 - BYTE\r\n"             \
                                            " 2 - WORD (Default)\r\n"   \
                                            " 4 - DWORD\r\n";

static char findMemCmdHelper[]      = "Find pattern in memory";
static char findMemCmdUsage[]       = "Usage: FMEM [Pattern] [Inc. Step] [SADDR] [EADDR]\r\n";

static char memSetCmdHelper[]       = "C - memset";
static char memSetCmdUsage[]        = "Usage: MEMSET [ADDR] [DATA] [COUNT]\r\n";

static char memCopyCmdHelper[]      = "C - memcpy";
static char memCopyCmdUsage[]       = "Usage: MEMCPY [DEST] [SRC] [COUNT]\r\n";

static char memCmpCmdHelper[]       = "C - memcmp";
static char memCmpCmdUsage[]        = "Usage: MEMCMP [ADDR1] [ADDR2] [COUNT]\r\n";

static char memCmpOutCmdHelper[]    = "Memory compare output";
static char memCmpOutCmdUsage[]     = "Usage: MEMCMPOUT [ADDR1] [ADDR2] [ADDR3] [LEN]\r\n";

static char memFillCmdHelper[]      = "Memory fill";
static char memFillCmdUsage[]       = "Usage: MEMFIL [ADDR] [Pattern] [LEN]\r\n";

static char memRequestCmdHelper[]   = "memory request";
static char memRequestCmdUsage[]    = "Usage: MEMREQUEST [MEMTYPE] [SIZE]\r\n"\
                                      "MEMTYPE:\r\n"\
                                      "0 - allocate buffer in DRAM\r\n"\
                                      "1 - allocate buffer in DTCM\r\n"\
                                      "2 - allocate buffer in IDS\r\n"\
                                      "SIZE must be 4 bytes aligned\r\n";

static char memFreeCmdHelper[]      = "memory buffer free";
static char memFreeCmdUsage[]       = "Usage: MEMFREE [ADDR]\r\n"\
                                      "Note: memory free ony support DRAM, IDS/DTCM not support\r\n";

#if 0
static char xorCopyCmdHelper[]      = "C - xorcpy";
static char xorCopyCmdUsage[]       = "Usage: XORCPY [SRC] [DEST] [LEN] [ISBCRC] [ISHLBA] [ISMPECC] [HLBA]\r\n";

static char xorSearchCmdHelper[]    = "xor pattern search";
static char xorSearchCmdUsage[]     = "Usage: XORSEARCH [ADDR] [Pattern] [LEN] [MASK] [WIDTH] [MODE] [LIMIT]\r\n";

static char xorBitCntCmdHelper[]    = "xor zero bit count";
static char xorBitCntCmdUsage[]     = "Usage: XORBITCNT [ADDR] [LEN] [BIT]\r\n";

static char xorCompareCmdHelper[]   = "xor compare";
static char xorCompareCmdUsage[]    = "Usage: XORCOMPARE [ADDR1] [ADDR2] [LEN]\r\n";

static char xorFillCmdHelper[]      = "xor pattern fill";
static char xorFillCmdUsage[]       = "Usage: XORFILL [ADDR] [PATTERN] [LEN] [BCRCEN] [HLBAEN] [MPECCEN] [HLBA]\r\n";

static char xorGeneralCmdHelper[]   = "xor general command";
static char xorGeneralCmdUsage[]    = "Usage: XORGENERAL [ADDR1] [ADDR2] [DEST] [OPERATE] [LEN] [BCRC] [MPECC]\r\n";

static char xorMemChkCmdHelper[]    = "xor memory self-check";
static char xorMemChkCmdUsage[]     = "Usage: XORMEMCHK [ADDR] [PATTERN] [LEN]r\n";
#endif

static char paeMappingCmdHelper[]   = "PAE page mapping setup";
static char paeMappingCmdUsage[]    = "Usage: PAEMAP [PAGEID] [STARTADDR] [PAGESIZE] [MAPADDR]\r\n";

static char paeEnableCmdHelper[]    = "PAE page enable/disable";
static char paeEnableCmdUsage[]     = "Usage: PAEENABLE [PAGEID] [ENABLE/DISABLE]\r\n";

static char readSfCmdHelper[]       = "Read Serial flash";
static char readSfCmdUsage[]        = "Usage: RSFLASH [ADDR] [COUNT]\r\n";

static char eraseSfCmdHelper[]      = "Sector Erase Serial flash";
static char eraseSfCmdUsage[]       = "Usage: ESFLASH [ADDR] [COUNT]\r\n";

static char eraseAllCmdHelper[]     = "Chip Erase Serial flash";
static char eraseAllCmdUsage[]      = "";

static char programSfCmdHelper[]    = "Program Serial flash";
static char programSfCmdUsage[]     = "Usage: PSFLASH [ADDR] [FLASH_ADDR] [COUNT]\r\n";

static char esMainCodeCmdHelper[]   = "Erase Main at Serial flash";
static char esMainCodeCmdUsage[]    = "Usage: ESMAIN \r\n";

static char XmodemRecvCmdHelper[]   = "XModem Receive";
static char XmodemRecvCmdUsage[]    = "Usage: XMREC [ADDR]\r\n";

static char xmodemSendCmdHelper[]   = "XModem Send";
static char xmodemSendCmdUsage[]    = "Usage: XMSEND [ADDR]\r\n";

static char downFwCmdhelper[]       = "Download firmware";
static char downFwCmdUsage[]        = "";

static char dumpDdrMaphelper[]      = "Dump DDR Map";
static char dumpDdrMapUsage[]       = "Usage: ddrmap [sortBy] [mode]";

static char killSyInCmdhelper[]     = "Kill SysInfo";
static char killSyInCmdUsage[]      = "";

static char SyInCmdhelper[]         = "SysInfo test";
static char SyInCmdUsage[]          = "";

static char downLdrCmdHelper[]      = "Download loader";
static char downLdrCmdUsage[]       = "";

static char rebootCmdHelper[]       = "Reboot";
static char rebootCmdUsage[]        = "";

static char elaCmdHelper[]          = "ELA Configuration";
static char elaCmdUsage[]           = "Usage: ELA [operation] [param1] [param2] [param3] [param4] [param5] [param6] [param7] [param8] [param9]\r\n"\
                                      "In different operation, parameters have different meanings.\r\n"\
                                      "See Exerciser design document to get more information.\r\n"\
                                      "operation:\r\n"\
                                      "0 - Dram operation\r\n"\
                                      "1 - Enable or dsable ELA\r\n"\
                                      "2 - ELA configuration\r\n"\
                                      "3 - Mc_Aux test sample\r\n";

static char wdtInitCmdHelper[]      = "Watchdog timer initialization";
static char wdtInitCmdUsage[]       = "Usage: WDTINIT [Initial milliseconds] [autoFeed] [Compare value] [Feed Freq] [Reboot Mode]\r\n"\
                                      "autoFeed:\r\n"\
                                      "0 - disable, never feed WDT. set '0' for Feed Freq\r\n"\
                                      "1 - auto feed, feed frequency in milliseconds Feed Freq\r\n"\
                                      "Compare value:\r\n"\
                                      "Compare value in milliseconds\r\n"\
                                      "Reboot Mode:\r\n"\
                                      "reboot option (WdtRebootMode_t)\r\n";

static char tempCmdHelper[]         = "Dump Temperature sensor degree";
static char tempCmdUsage[]          = "Usage: TEMP [timeSec]\r\n"\
                                      "timerSec:0 - close timer\r\n";

// static char i2cCmdHelper[]          = "I2C master read temperature sensor";
// static char i2cCmdUsage[]           = "Usage: I2C [timeSec]\r\n"\
//                                       "timeSec: 0 - close timer\r\n";

static char smbusCmdHelper[]        = "SMBus master read/write";
static char smbusCmdUsage[]         = "Usage: SMBUS [Read/Write]\r\n"\
                                      "Read/Wtire: 0 - Mster read\r\n"\
                                      "Read/Wtire: 1 - Mster write\r\n";

static char LutHelper[]             = "Dump Lut Core Info";
static char LutUsage[]              = "Usage: DLINFO [option] \r\n"\
                                      "option:\r\n"\
                                      "0 - common info\r\n"\
                                      "1 - msg info\r\n"\
                                      "2 - req info\r\n";

static char RuMgrHelper[]           = "Dump RuMgr Info";
static char RuMgrUsage[]            = "Usage: DRUMI [op] [pu] [pool] [ru] [lv]\r\n"\
                                      "option:\r\n"\
                                      "level:\r\n"\
                                      "pu:\r\n"\
                                      "ru:\r\n"\
                                      "pool:\r\n";

#if (_PLP_ != PLP_NONE)
static char plpCmdHelper[]          = "Plp Operate";
static char plpCmdUsage[]           = "Usage: PLP [Cmd] [PARAM]\r\n"\
                                            " Cmd:\r\n"\
                                            " 0 - Dump Info\r\n"\
                                            " 1 - Read Voltage\r\n"\
                                            "   PARAM 0 : Auto Boost(MP5515)\r\n"\
                                            "   PARAM 1 : Disable Boost(MP5515)\r\n"\
                                            " 2 - Cap Test\r\n"\
                                            " 3 - MFG Test\r\n"\
                                            "   PARAM 0 : Cap Test\r\n"\
                                            "   PARAM 1 : Leakage current Test\r\n"\
                                            " 4 - Set Reg Value\r\n";
#endif
static char dataHelper[]             = "Dump Data Core Info";
static char dataUsage[]              = "Usage: Dinfo [core] [level] \r\n"\
                                      "core:\r\n"\
                                      "0 - Data_0\r\n"\
                                      "1 - Data_1\r\n"\
                                      "level:\r\n"\
                                      "0    - normal\r\n"\
                                      "0x10 - dumpAll";
#if (DEBUGDUMP_ENABLE == TRUE) || (WORKLOADLOG_ENABLE == TRUE)
static char debugCmdHelper[]        = "Debug feature process";
static char debugCmdUsage[]         = "Usage: debug [type] [action]\r\n"\
                                      "type:\r\n"\
                                      "0 - Debug dump\r\n"\
                                      "1 - work load log\r\n"\
                                      "action:\r\n"\
                                      "0 - Debug dump write\r\n"\
                                      "1 - Debug dump read\r\n"\
                                      "2 - Trigger Debug dump\r\n"\
                                      "3 - Recovery\r\n";
#endif
#if (THERMAL_THROTTLING_CONTROL == TRUE)
static char ttCmdHelper[]           = "Disable/Enable thermal throttling";
static char ttCmdUsage[]            = "Usage: TT [control]\r\n"\
                                      "control:\r\n"\
                                      "0 - Enable thermal throttling\r\n"\
                                      "1 - Disable thermal throttling\r\n";
#endif
/// System commands list.
static const MonCmdTbl_t monCmdList[] =
{
    //========================================================================================================================
    // Cmd ,        Help description,       Usage description,              Min-argc, Auto-dec, Exe_time, Handeler
    //========================================================================================================================
    { "HELP",       helpCmdHelper,          helpCmdUsage,                   0,        ON,       OFF,      MonCmdHost_Help           },
    { "INFO",       dispCmdHelper,          dispCmdUsage,                   0,        ON,       OFF,      MonCmdHost_DispInfo       },
    { "PCIE",       "Dump PCIe Status",     dispCmdUsage,                   0,       OFF,       OFF,      MonCmdHost_PCIeStatus     },
    { "PINFO",      "Dump PCIe Info",       dispCmdUsage,                   0,        ON,       OFF,      MonCmdHost_PCIeInfo       },
    { "DINFO",      dataHelper,             dataUsage,                      0,        ON,       OFF,      MonCmdHost_DumpPerfInfo   },
    { "DAR",        "Dump Data Req Info",   "Dump Data Req Info",           0,        ON,       OFF,      MonCmdHost_DumpDataReq    },
    { "VERSION",    "Dump FW Version Info", "Dump FW Version Info",         0,       OFF,       OFF,      MonCmdHost_DumpVersion    },
    { "LOCK",       "Lock CPU Debug",       "Lock CPU Debug",               1,        ON,       OFF,      MonCmdHost_CpuLock        },
    { "UNLOCK",     "Unlock CPU",           "Unlock CPU",                   0,        ON,       OFF,      MonCmdHost_CpuUnlock      },

    { "ALLOC",      allocMemCmdHelper,      allocMemCmdUsage,               1,        ON,       OFF,      MonCmdHost_AllocMem       },
    { "RMEM",       readMemCmdHelper,       readMemCmdUsage,                2,        ON,       OFF,      MonCmdHost_ReadMem        },
    { "WMEM",       writeMemCmdHelper,      writeMemCmdUsage,               2,        ON,       OFF,      MonCmdHost_WriteMem       },
    { "WBMEM",      wbmemCmdHelper,         wbmemCmdUsage,                  4,        ON,       OFF,      MonCmdHost_WriteBitsMem   },
    { "FMEM",       findMemCmdHelper,       findMemCmdUsage,                1,        ON,       OFF,      MonCmdHost_FindMem        },
    { "MEMSET",     memSetCmdHelper,        memSetCmdUsage,                 3,        ON,        ON,      MonCmdHost_MemSet         },
    { "MEMCPY",     memCopyCmdHelper,       memCopyCmdUsage,                3,        ON,        ON,      MonCmdHost_MemCopy        },
    { "MEMCMP",     memCmpCmdHelper,        memCmpCmdUsage,                 3,        ON,        ON,      MonCmdHost_MemCmp         },
    { "MEMCMPOUT",  memCmpOutCmdHelper,     memCmpOutCmdUsage,              4,        ON,        ON,      MonCmdHost_MemCmpOut      },
    { "MEMFIL",     memFillCmdHelper,       memFillCmdUsage,                2,        ON,        ON,      MonCmdHost_MemFill        },
    { "MEMREQUEST", memRequestCmdHelper,    memRequestCmdUsage,             2,        ON,        ON,      MonCmdHost_MemAllocate    },
    { "MEMFREE",    memFreeCmdHelper,       memFreeCmdUsage,                1,        ON,        ON,      MonCmdHost_MemFree        },
#if 0
    { "XORCPY",     xorCopyCmdHelper,       xorCopyCmdUsage,                7,        ON,        ON,      MonCmdHost_XorCopy        },
    { "XORSEARCH",  xorSearchCmdHelper,     xorSearchCmdUsage,              7,        ON,        ON,      MonCmdHost_XorSearch      },
    { "XORBITCNT",  xorBitCntCmdHelper,     xorBitCntCmdUsage,              3,        ON,        ON,      MonCmdHost_XorBitCount    },
    { "XORCOMPARE", xorCompareCmdHelper,    xorCompareCmdUsage,             3,        ON,        ON,      MonCmdHost_XorCompare     },
    { "XORFILL",    xorFillCmdHelper,       xorFillCmdUsage,                7,        ON,        ON,      MonCmdHost_XorPatternFill },
    { "XORGENERAL", xorGeneralCmdHelper,    xorGeneralCmdUsage,             7,        ON,        ON,      MonCmdHost_XorGeneral     },
    { "XORMEMCHK",  xorMemChkCmdHelper,     xorMemChkCmdUsage,              3,        ON,        ON,      MonCmdHost_XorMemSelfChk  },
#endif
    { "PAEMAP",     paeMappingCmdHelper,    paeMappingCmdUsage,             4,        ON,        ON,      MonCmdHost_PaeMapping     },
    { "PAEENABLE",  paeEnableCmdHelper,     paeEnableCmdUsage,              2,        ON,        ON,      MonCmdHost_PaeEnable      },

    { "RSFLASH",    readSfCmdHelper,        readSfCmdUsage,                 2,        ON,       OFF,      MonCmdHost_ReadSflash     },
    { "ESFLASH",    eraseSfCmdHelper,       eraseSfCmdUsage,                2,        ON,        ON,      MonCmdHost_EraseSflash    },
    { "EASFLASH",   eraseAllCmdHelper,      eraseAllCmdUsage,               0,        ON,        ON,      MonCmdHost_EraseAllSflash },
    { "PSFLASH",    programSfCmdHelper,     programSfCmdUsage,              3,        ON,        ON,      MonCmdHost_ProgramSflash  },
    { "ESMAIN",     esMainCodeCmdHelper,    esMainCodeCmdUsage,             0,        ON,        ON,      MonCmdHost_EraseMainCode  },
    { "PLL",        "PLL",                  "PLL",                          0,        ON,        ON,      MonCmdHost_PLL            },
    { "XMREC",      XmodemRecvCmdHelper,    XmodemRecvCmdUsage,             1,        ON,        ON,      MonCmdHost_XmodemReceive  },
    { "XMSEND",     xmodemSendCmdHelper,    xmodemSendCmdUsage,             1,        ON,        ON,      MonCmdHost_XmodemSend     },
    { "DOWNFW",     downFwCmdhelper,        downFwCmdUsage,                 0,        ON,       OFF,      MonCmdHost_DownFirmware   },
    { "DOWNFWOB",   downFwCmdhelper,        downFwCmdUsage,                 0,        ON,       OFF,      MonCmdHost_DwFirmware1Bin },
    { "DDRMAP",     dumpDdrMaphelper,       dumpDdrMapUsage,                2,        ON,       OFF,      MonCmdHost_DumpDDRMap     },
    { "SAFEMODE",   "Reboot to Safe Mode",  "Reboot to Safe Mode",          0,        ON,       OFF,      MonCmdHost_Reboot2SafeMode},
    { "SN",         "Set Drive SN",         "Set Drive SN",                 0,        ON,       OFF,      MonCmdHost_SetSn          },
    { "FWINFO",     "FW Info",              "FW Info",                      0,       OFF,       OFF,      MonCmdHost_FwInfo         },
    { "AINFO",      "Dump Admin Info",      "Dump Admin Info",              0,        ON,       OFF,      MonCmdAdmin_DumpInfo      },

    { "REBOOT",     rebootCmdHelper,        rebootCmdUsage,                 1,        ON,       OFF,      MonCmdHost_Reboot         },
    { "WDTINIT",    wdtInitCmdHelper,       wdtInitCmdUsage,                5,        ON,       OFF,      MonCmdHost_WdtInit        },
    { "TEMP",       tempCmdHelper,          tempCmdUsage,                   1,        ON,       OFF,      MonCmdExtra_CmdI2c        },
    { "SMBUS",      smbusCmdHelper,         smbusCmdUsage,                  0,        ON,       OFF,      MonCmdExtra_CmdSmbus      },
    { "LED",        "",                     "",                             0,        ON,       OFF,      MonCmdExtra_Led           },
    { "TIME",       "Get Msg Elapsed Time", "Get Msg Elapsed Time",         0,        ON,       OFF,      MonCmdHost_ElapsedTime    },

    { "ELA",        elaCmdHelper,           elaCmdUsage,                    1,        ON,       OFF,      MonCmdHost_Ela            },
    { "DIPCC",      "Dump IPCC",            "Dump IPCC Info",               0,        ON,       OFF,      MonCmdHost_DumpIpcc       },
    // { "IPCC",       "Test IPCC",            "Test IPCC Func",               0,        ON,       OFF,      MonCmdHost_TestIpcc       },
    { "IRQ",        "Gen Soft IRQ",         "Gen Soft IRQ",                 1,        ON,       OFF,      MonCmdHost_GenSoftIrq     },
    { "MCOD",       "MCOD Enable",          "MCOD Enable",                  1,        ON,       OFF,      MonCmdHost_McodEnable     },
    { "DXFIPCC",    "Dump Xfer IPCC",       "Dump Xfer IPCC",               0,        ON,       OFF,      MonCmdXfer_DumpIpcc       },
    { "DADIPCC",    "Dump Admin IPCC",      "Dump Admin IPCC",              0,        ON,       OFF,      MonCmdAdmin_DumpIpcc      },
    { "DEXIPCC",    "Dump Extra IPCC",      "Dump Extra IPCC",              0,        ON,       OFF,      MonCmdExtra_DumpIpcc      },
    { "DNS",        "Dump Namespace Info",  "Dump Namespace Info",          0,        ON,       OFF,      MonCmdAdmin_DumpNsInfo    },
    { "EHSM",       "Input test bin ",      "Input test bin",               0,        ON,       OFF,      MonCmdHost_ehsm           },
#if (UNC_TABLE_ENABLE)
    { "DUNC",       "Dump Unc Table Info",  "Dump Unc Table Info",          0,        ON,       OFF,      MonCmdHost_DumpUncInfo    },
#endif
#if (SUPPORT_NVMEQRWT_WORKAROUND)
    { "DIEN",       "Dump IEN Bmp Info",    "Dump IEN Bmp Info",            0,        ON,       OFF,      MonCmdHost_DumpIenBmpInfo },
#endif
    // { "TAA",        "Test TAA Cmd",         "Test TAA Cmd",                 2,        ON,       OFF,      MonCmdEngi_TestTaa        },
    { "KSI",        killSyInCmdhelper,      killSyInCmdUsage,               0,        ON,        ON,      MonCmdHost_KillSyInfo     },
    { "SYIN",       SyInCmdhelper,          SyInCmdUsage,                   5,        ON,        ON,      MonCmdHost_SyInfo         },
    { "DSI",        SyInCmdhelper,          SyInCmdUsage,                   0,        ON,        ON,      MonCmdHost_DumpSyInfo     },

    { "MINFO",      "Dump Media Info",      "Dump Media Info",              1,        ON,       OFF,      MonCmdMedia_DumpInfo      },
    { "MDA",        "Media Direct Access",  "Media Direct Access",          1,        ON,       OFF,      MonCmdMedia_DirectAccess  },
    { "FCTINFO",    "Dump Fct Info",        "Dump Fct Info",                1,        ON,       OFF,      MonCmdMedia_DumpFctInfo   },
    { "DJ",         "Dump Fio Job Info",    "Dump Fio Job Info",            1,        ON,       OFF,      MonCmdMedia_DumpFioJob    },
    { "DFCL",       "Dump Fio FCL Info",    "Dump Fio FCL Info",            1,        ON,       OFF,      MonCmdMedia_DumpFioFcl    },
    { "ECC",        "ECC SCAN",             "ECC SCAN",                     1,        ON,       OFF,      MonCmdMedia_EccScan       },
    { "DUMPDDR",    "Dump DDR Data",        "Dump DDR Data"       ,         0,        ON,        ON,      MonCmdHost_DumpDdrData    },
    { "DUMPECC",    "Dump DDR ECC",         "Dump DDR ECC"        ,         0,        ON,        ON,      MonCmdHost_DumpEccErrorCnt},
    { "INJECC",     "Inject Dram ECC",      "Inject Dram ECC",              3,        ON,        ON,      MonCmdExtra_InjectDdrEcc   },
    { "DDRREFRESH", "DDR refresh rate",     "DDR refresh rate",             1,        ON,        ON,      MonCmdExtra_Dram_RefreshRate},
    { "DDRSI",      "DDR SI",               "DDR SI",                       2,        ON,        ON,      MonCmdExtra_Dram_SI},
    { "DDRDLY",     "DDRTiming Delay CTRL", "DDRTiming Delay CTRL",         3,        ON,       OFF,      MonCmdExtra_DramDlyTimingCTRL},
    { "LDDBG",      "Issue R/W/E Cmd",      "Issue R/W/E Cmd",              0,        ON,       OFF,      MonCmdLut_DataDbg         },
#if (XOR_SUPPORT_CQ == TRUE)
    { "MDMACQT",    "Media DMACQ Test",     "Media DMACQ Test",             12,       ON,       OFF,      MonCmdMedia_XorTest       },
    { "DMXOR",      "Dump Media Xor Info",  "Dump Media Xor Info",          2,        ON,       OFF,      MonCmdMedia_XorDump       },
    { "XCOPY",      "Xor Encrypt copy",     "Xor Encrypt copy",             0,        ON,       OFF,      MonCmdMedia_XorCopy       },
    { "MDAX",       "MDA Xor decrypt",      "MDA Xor decrypt",              0,        ON,       OFF,      MonCmdMedia_MdaDecryptXorCopy},
#endif

#if (LOADER == DISABLE && MEDIA_DRR_ENABLE)
    { "DRR",        "Dump DRR",             "Dump DRR",                     0,        ON,       OFF,      MonCmdMedia_DrrDumpInfo   },
#endif
#if (LOADER == DISABLE)
    { "SCH",        "Dump SCH",             "Dump SCH",                     0,        ON,       OFF,      MonCmdMedia_SchDumpInfo   },
#endif
    { "PCC",        "Power Credit Ctrl",    "Power Credit Ctrl",            0,        ON,       OFF,      MonCmdMedia_FctPowerCredit},

#ifdef MEDIA_IPC_SOFT_TEST
    { "msit",       "Media Soft IPC Test",  "Media Soft IPC Test",          1,        ON,       OFF,      MonCmdMedia_SoftIpcTest   },
#endif
    { "FINFO",      "Dump Lut FTL Info",    "Dump Lut FTL Info",            1,        ON,       OFF,      MonCmdLut_DumpFtlInfo     },
    { "DLINFO",     LutHelper,              LutUsage,                       1,        ON,       OFF,      MonCmdLut_DumpInfo        },
    { "DFIPCC",     "Dump Ftl IPCC",        "Dump Ftl IPCC",                0,        ON,       OFF,      MonCmdLut_DumpIPCC        },
    { "DBINFO",     "Dump Buffer Core Info","Dump Buffer Core Info",        1,        ON,       OFF,      MonCmdBuffer_DumpInfo     },
    { "DBIPCC",     "Dump Buffer IPCC",     "Dump Buffer IPCC",             1,        ON,       OFF,      MonCmdBuffer_DumpIPCC     },

#if (XOR_SUPPORT_CQ == TRUE)
    { "LDMACQT",    "Lut DMACQ Test",       "Lut DMACQ Test",               11,       ON,       OFF,      MonCmdLut_XorTest         },
    { "DLXOR",      "Dump Lut Xor Info",    "Dump Lut Xor Info",            1,        ON,       OFF,      MonCmdLut_XorDump         },
    { "DBXOR",      "Dump Buff Xor Info",   "Dump Buff Xor Info",           1,        ON,       OFF,      MonCmdBuffer_XorDump      },
#endif
    { "DRUMI",      RuMgrHelper,            RuMgrUsage,                     5,        ON,       OFF,      MonCmdBuffer_DumpRuMgr    },
    { "DMINI",      RuMgrHelper,            RuMgrUsage,                     1,        ON,       OFF,      MonCmdLut_DumpMiniRuMgr   },

#if (_PLP_ != PLP_NONE)
    { "PLP",        plpCmdHelper,           plpCmdUsage,                    1,        ON,       OFF,      MonCmdHost_PLP            },
#endif
#if (ENABLE_GC == TRUE)&&(CHK_FW_TYPE(FW_NORMAL))
    { "DBGC",       "Dump BUF GC Info",     "Dump BUF GC Info",             0,        ON,       OFF,      MonCmdBuffer_DumpGC       },
    { "DLGC",       "Dump LUT GC Info",     "Dump LUT GC Info",             0,        ON,       OFF,      MonCmdLut_DumpGC          },
#endif
#if SUPPORT_POWER_DOWN
    { "PD",         "Power Down",           "Power Down",                   0,        ON,       OFF,      MonCmdHost_PowerDown      },
#endif
#if (PLP_SERVICE_TEST)
    { "QS",         "Quick Sort",           "Quick Sort",                   0,        ON,       OFF,      MonCmdLut_QuickSort       },
    { "PLPTEST",    "PLP TEST",             "PLP TEST",                     0,        ON,       OFF,      MonCmdBuffer_PlpTest      },
#endif
#if (NPD_FEATURE_ENABLE)
    { "NPDINFO",    "Dump NPD Info",        "Dump NPD Info",                1,        ON,       OFF,      MonCmdLut_NpdInfo         },
    { "NPDMINFO",   "Dump NPD Media Info",  "Dump NPD Media Info",          2,        ON,       OFF,      MonCmdMedia_NpdInfo       },
#endif
#if (DEBUGDUMP_ENABLE == TRUE) || (WORKLOADLOG_ENABLE == TRUE)
    { "DEBUG",      debugCmdHelper,      debugCmdUsage,                     4,        ON,       OFF,      MonCmdLut_DebugAction     },
#endif
#if (THERMAL_THROTTLING_CONTROL ==TRUE)
    { "TT",         ttCmdHelper,         ttCmdUsage,                        1,        ON,       OFF,      MonCmdExtra_CmdThmlThrottling },
#endif
#if (TCG_ENABLE == TRUE)
    { "TCG",        "TCG debug",             "TCG debug",                   0,        ON,       OFF,      MonCmdExtra_DumpTcg       },
#endif
    { "KDP",        "Kill Device Property",  "Kill Device Property",        0,        ON,        ON,      MonCmdHost_KillDeviceProperty },
    { "EDTHML",     "Edit THML Params",      "Edit THML Params",            0,        ON,        ON,      MonCmdExtra_EditThmlParam      },
    { "UART",       "UART Log Op",           "UART Log Op",                 2,        ON,       OFF,      MonCmdHost_UartSwitch     },
    { "FDE",        "Full Disk Encryption",  "Full Disk Encryption",        0,        ON,       OFF,      MonCmdExtra_Fde           },
    { "MI",         "MI",  "MI",                                            0,        ON,       OFF,      MonCmdExtra_MI            },

///< Commands list eot
    { "",           "",                     "",                             0,       OFF,       OFF,      NULL                      }
};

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
void MonCmd_OneTimeInit(void)
{
    Error_t error;

    /// Registers the generic test commands.
    error = Monitor_RegisterCmdList(monCmdList);

    D_PRINTF("[MON ] Register CMD List\n");

    if (error == cEcNoError)
    {
        D_PRINTF("Pass\n");
    }
    else
    {
        D_PRINTF("Err\n");
    }
}

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------
