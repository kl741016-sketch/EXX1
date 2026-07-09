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

#pragma once

//=============================================================================
//
//! @file TestHelperUsageStrings.c
//! @brief Source file for Test Helper/Usage Strings.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"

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
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
char strHelperCmdHelp[]                                   = "List of commands";
char strUsageCmdHelp[]                                    = "";
char strHelperCmdDispInfo[]                               = "Display information";
char strUsageCmdDispInfo[]                                = "";
char strHelperCmdSetDebugFlags[]                          = "Set debug dump flags";
char strUsageCmdSetDebugFlags[]                           = " Usage: DEBUG [FLAG] [SIDE]\r\n"\
                                                            " SIDE:\r\n"\
                                                            " 0 - SHARE\r\n"\
                                                            " 1 - HOST\r\n"\
                                                            " 2 - MEDIA\r\n"\
                                                            " 3 - FTL\r\n"\
                                                            " FFh - ALL\r\n";
char strHelperCmdAllocMem[]                               = "Allocate/De-Allocate memory";
char strUsageCmdAllocMem[]                                = " Usage: ALLOC [OP] [BYTES]\r\n"\
                                                            " OP:\r\n"\
                                                            " 0 - Free\r\n"\
                                                            " 1 - Allocation\r\n";
char strHelperCmdReadMem[]                                = "Read memories";
char strUsageCmdReadMem[]                                 = " Usage: RMEM [ADDR] [COUNT] [DATA_SIZE]\r\n"\
                                                            " DATA_SIZE:\r\n"\
                                                            " 1 - BYTE\r\n"\
                                                            " 2 - WORD (Default)\r\n"\
                                                            " 4 - DWORD\r\n";
char strHelperCmdWriteMem[]                               = "Write a data to memory";
char strUsageCmdWriteMem[]                                = " Usage: WMEM [ADDR] [DATA] [DATA_SIZE]\r\n"\
                                                            " DATA_SIZE:\r\n"\
                                                            " 1 - BYTE\r\n"\
                                                            " 2 - WORD (Default)\r\n"\
                                                            " 4 - DWORD\r\n";
char strHelperCmdWriteBitsMem[]                           = "Write bits data to memory";
char strUsageCmdWriteBitsMem[]                            = " Usage: WBMEM [ADDR] [End Bit] [Start Bit] [DATA] [DATA_SIZE]\r\n"\
                                                            " DATA_SIZE:\r\n"\
                                                            " 1 - BYTE\r\n"\
                                                            " 2 - WORD (Default)\r\n"\
                                                            " 4 - DWORD\r\n";
char strHelperCmdFindMem[]                                = "Find pattern in memory";
char strUsageCmdFindMem[]                                 = " Usage: FMEM [Pattern] [Inc. Step] [SADDR] [EADDR]\r\n";
char strHelperCmdMemSet[]                                 = "C - memset";
char strUsageCmdMemSet[]                                  = " Usage: MEMSET [ADDR] [DATA] [COUNT]\r\n";
char strHelperCmdMemCopy[]                                = "C - memcpy";
char strUsageCmdMemCopy[]                                 = " Usage: MEMCPY [DEST] [SRC] [COUNT]\r\n";
char strHelperCmdMemCmp[]                                 = "C - memcmp";
char strUsageCmdMemCmp[]                                  = " Usage: MEMCMP [ADDR1] [ADDR2] [COUNT]\r\n";
char strHelperCmdMemCmpOut[]                              = "Memory compare output";
char strUsageCmdMemCmpOut[]                               = " Usage: MEMCMPOUT [ADDR1] [ADDR2] [ADDR3] [LEN]\r\n";
char strHelperCmdMemFil[]                                 = "Memory fill";
char strUsageCmdMemFil[]                                  = " Usage: MEMFIL [ADDR] [Pattern] [LEN]\r\n";
char strHelperCmdReadSflash[]                             = "Read Serial flash";
char strUsageCmdReadSflash[]                              = " Usage: RSFLASH [ADDR] [COUNT]\r\n";
char strHelperCmdEraseSflash[]                            = "Sector Erase Serial flash";
char strUsageCmdEraseSflash[]                             = " Usage: ESFLASH [ADDR] [COUNT]\r\n";
char strHelperCmdEraseAllSflash[]                         = "Chip Erase Serial flash";
char strUsageCmdEraseAllSflash[]                          = "";
char strHelperCmdProgramSflash[]                          = "Program Serial flash";
char strUsageCmdProgramSflash[]                           = " Usage: PSFLASH [ADDR] [FLASH_ADDR] [COUNT]\r\n";
char strHelperCmdXmodemReceive[]                          = "XModem Receive";
char strUsageCmdXmodemReceive[]                           = " Usage: XMREC [ADDR]\r\n";
char strHelperCmdXmodemSend[]                             = "XModem Send";
char strUsageCmdXmodemSend[]                              = " Usage: XMSEND [ADDR]\r\n";
char strHelperCmdDownloadFirmware[]                       = "Download firmware";
char strUsageCmdDownloadFirmware[]                        = "";
char strHelperCmdDownloadLoader[]                         = "Download loader";
char strUsageCmdDownloadLoader[]                          = "";
char strHelperCmdReboot[]                                 = "Reboot";
char strUsageCmdReboot[]                                  = "";
char strHelperCmdDumpMemExtDb[]                           = "Dump BYTE";
char strUsageCmdDumpMemExtDb[]                            = " Usage: DB [ADDR] [COUNT]\r\n";
char strHelperCmdDumpMemExtDs[]                           = "Dump WORD";
char strUsageCmdDumpMemExtDs[]                            = " Usage: DS [ADDR] [COUNT]\r\n";
char strHelperCmdDumpMemExtDl[]                           = "Dump DWORD";
char strUsageCmdDumpMemExtDl[]                            = " Usage: DL [ADDR] [COUNT]\r\n";
char strHelperCmdModifyMemExtMb[]                         = "Modify BYTE";
char strUsageCmdModifyMemExtMb[]                          = " Usage: MB [ADDR] [COUNT]\r\n";
char strHelperCmdModifyMemExtMs[]                         = "Modify WORD";
char strUsageCmdModifyMemExtMs[]                          = " Usage: MS [ADDR] [COUNT]\r\n";
char strHelperCmdModifyMemExtMl[]                         = "Modify DWORD";
char strUsageCmdModifyMemExtMl[]                          = " Usage: ML [ADDR] [COUNT]\r\n";
char strHelperCmdCallCpu0[]                               = "Call a CPU0's subroutine";
char strUsageCmdCallCpu0[]                                = " Usage: CA [ADDR] [ARG1] [ARG2] [ARG3] [ARG4]\r\n";
char strHelperCmdConnectCpu[]                             = "Select CPU";
char strUsageCmdConnectCpu[]                              = " Usage: CPU [ID]\r\n";
char strHelperCmdModifyVdd[]                              = "Modify VDD setting";
char strUsageCmdModifyVdd[]                               = " Usage: VDD [Voltage]\r\n";
char strHelperCmdSetTbgClock[]                            = "Set TBG clock frequency";
char strUsageCmdSetTbgClock[]                             = "Usage: TBG [ID] [FREQ]\r\n"\
                                                            " ID:\r\n"\
                                                            " 1 - TBG_A\r\n"\
                                                            " 2 - TBG_B\r\n"\
                                                            " 3 - TBG_C\r\n"\
                                                            " 4 - TBG_D\r\n"\
                                                            " FREQ: in MHz\r\n";
char strHelperCmdTestTempSensor[]                         = "Test On Die Temperature Sensor";
char strUsageCmdTestTempSensor[]                          = "";
char strHelperCmdTestTmp102Sensor[]                       = "Test TMP102 Temperature Sensor";
char strUsageCmdTestTmp102Sensor[]                        = "";

///< String for Helper and Usage for Test Monitor commands
char strHelperCmdSpinLockTest[]                           = "Spin lock test";
char strUsageCmdSpinLockTest[]                            = "Usage: SPIN [ID] [COUNT] [ADDR]\r\n";
char strHelperCmdPingTest[]                               = "Measure message turnaround time";
char strUsageCmdPingTest[]                                = "Usage: PING [COUNT]\r\n";
char strHelperCmdDmaMemSet[]                              = "DMAC - memset";
char strUsageCmdDmaMemSet[]                               = "Usage: DMASET [ADDR] [DATA] [BYTES]\r\n";
char strHelperCmdDmaMemCopy[]                             = "DMAC - memcpy";
char strUsageCmdDmaMemCopy[]                              = "Usage: DMACPY [DST] [SRC] [BYTES]\r\n";
char strHelperCmdDmaMemCmp[]                              = "DMAC - memcmp";
char strUsageCmdDmaMemCmp[]                               = "Usage: DMACMP [DST] [SRC] [BYTES]\r\n";
char strHelperCmdMemBench[]                               = "Memory access speed benchmark";
char strUsageCmdMemBench[]                                = "";
char strHelperCmdMemTest[]                                = "Memory test(random or MarchX)";
char strUsageCmdMemTest[]                                 = "Usage: MEMTEST [SADDR] [BYTES] [LOOP] [Pattern] [Method]\r\n"\
                                                            " Method:\r\n"\
                                                            " 0 - Random pattern\r\n"\
                                                            " 1 - MarchX\r\n"\
                                                            " 2 - Fixed pattern\r\n";
char strHelperCmdMemCacheTest[]                           = "Memory cache test";
char strUsageCmdMemCacheTest[]                            = "Usage: MEMCACHETEST [ADDR]\r\n";
char strHelperCmdMpuSetTest[]                             = "MPU setting test";
char strUsageCmdMpuSetTest[]                              = "";

char strHelperCmdMemCoherencyTest[]                       = "Memory coherency test";
char strUsageCmdMemCoherencyTest[]                        = "Usage: MEMCT [ADDR] [PATTERN] [LOOP]\r\n";
#if (DDR_DFC_FEATURE == FEATURE_SUPPORTED)
char strHelperCmdMemDfcTest[]                             = "Memory dynamical frequency change test";
char strUsageCmdMemDfcTest[]                              = "Usage: MEMDFC [FREQ]\r\n";
#endif

///< String for helper and usage for PAE test command
#if (PAE_FEATURE == FEATURE_SUPPORTED)
char strHelperCmdPaeIndexTest[]                           = "PAE index mode test";
char strUsageCmdPaeIndexTest[]                            = "Usage: PAEINDEXTEST [CPU] [DDR ADDR[33:16]] [LENGTH] [MODE]\r\n"  \
                                                            " MODE:\r\n"                    \
                                                            " 0 - Byte address mode\r\n"    \
                                                            " 1 - Word address mode\r\n";
char strHelperCmdPaePageTest[]                            = "PAE page mode Test";
char strUsageCmdPaePageTest[]                             = "Usage: PAEPAGETEST [CPU] [PAGE] [Length]\r\n";
char strHelperCmdPaePageMode[]                            = "PAE page mode enable";
char strUsageCmdPaePageMode[]                             = "Usage: PAEPAGEMODE [CPU] [WINDOW] [PAGE]\r\n";
char strHelperCmdPaePageRead[]                            = "PAE page mode memory read";
char strUsageCmdPaePageRead[]                             = "Usage: PAEPAGEREAD [CPU] [PAGE] [OFFSET] [LENGTH]\r\n";
char strHelperCmdPaePageWrite[]                           = "PAE page mode memory write";
char strUsageCmdPaePageWrite[]                            = "Usage: PAEPAGEWRITE [CPU] [PAGE] [OFFSET] [DATA]\r\n";
#endif

///< String for Helper and Usage for IPC test command
char strHelperCmdIpcTest[]                                = "IPC test";
char strUsageCmdIpcTest[]                                 = "Usage: IPCTEST [SOURCE CPU] [TARGET CPU]\r\n";

///< String for Helper and Usage for DMAC Search test command
char strHelperCmdDmacSearchTest[]                         = "DMAC Search test";
char strUsageCmdDmacSearchTest[]                          = "Usage: Search test [CPU] [Address] [Pattern] [Mask] [Byte Count] [SearchWidth] [SearchMode]\r\n";

///< String for Helper and Usage for Test Host command
char strHelperCmdDumpHostInfo[]                           = "[HOST] Display Host information";
char strUsagCmdDumpHostInfo[]                             = "";
char strHelperCmdTestIoCommand[]                          = "[HOST] Test IO command";
char strUsagCmdTestIoCommand[]                            = "Usage: TIO  [IO type] [# of CMD]\r\n"\
                                                            " IO type:\r\n"\
                                                            " 0 - H2M\r\n"\
                                                            " 1 - H2F\r\n"\
                                                            " 2 - H2A\r\n"\
                                                            " 3 - F2M\r\n"\
                                                            " 4 - A2M\r\n";
char strHelperCmdHcmdBurstLength[]                        = "[HOST] Host Cmd Handling Burst Length";
char strUsagCmdHcmdBurstLength[]                          = "Usage: HCMDBL  [Fetch Count] [Completion Count]\r\n";

#if (HOST_NVME_FEATURE_HMB == FEATURE_SUPPORTED)
char strHelperCmdHmbReadWrite[]                          = "[HOST] Host Multi Cmd HMB CPU Direct READ/Write";
char strUsageCmdHmbReadWrite[]                           = "Usage: HMBCPURW  [CPU bitmap] [Read/Write] [HMB Address] [Byte Count]\r\n";

char strHelperCmdHmbDma[]                                 = "[HOST] Host Multi Cmd HMB DMA READ/Write";
char strUsageCmdHmbDma[]                                  = "Usage: HMBDMA  [CPU bitmap] [Read/Write] [HMB Address] [Byte Count] [Cmd Count]\r\n";

char strHelperCmdHmbPrintMemory[]                         = "[HOST] Host Cmd HMB Print Local Memory";
char strUsageCmdHmbPrintMemory[]                          = "Usage: HMBPM  [Address] [Size]\r\n";

#endif

///< String for Helper and Usage for Test FTL command
char strHelperCmdDumpFtlInfo[]                            = "[FTL] Display FTL information";
char strUsageCmdDumpFtlInfo[]                             = "Usage: FINFO [SIDE] \r\n"\
                                                            " SIDE:\r\n"\
                                                            " 0 - FTL\r\n"\
                                                            " 1 - FTL1\r\n";

char strHelperCmdFormatDrive[]                            = "[FTL] Format Drive";
char strUsageCmdFormatDrive[]                             = "Usage: FORMAT \r\n";

char strHelperCmdFormatDisc[]                            = "[FTL] Format Disc";
char strUsageCmdFormatDisc[]                             = "Usage: FD <OPTION><PARA1><PARA2>\r\n"\
                                                            " OPTION :\r\n"\
                                                            " 0 - Erase only\r\n"\
                                                            " 1 - Scan defect and create Factory LUT\r\n"\
                                                            " 2 - Working LUT\r\n"\
                                                            " 3 - Grown LUT\r\n"\
                                                            " 4 - Fast LUT\r\n"\
                                                            " 5 - Available PMA\r\n"\
                                                            " 6 - Dsiaplay LUT\r\n"\
                                                            " 7 - Clear all the LUT\r\n"\
                                                            " PARA1 :\r\n"\
                                                            " PARA2 :\r\n";

char strHelperCmdFITDrive[]                            = "[FTL] Internal Test";
char strUsageCmdFITDrive[]                             = "Usage: FIT <OPTION> <COUNT><LBA><LENGTH>\r\n"\
                                                            " OPTION :\r\n"\
                                                            " 0 - Write\r\n"\
                                                            " 1 - Read\r\n"
                                                            " COUNT : execute times\r\n"\
                                                            " LBA: start lba\r\n"\
                                                            " LENGTH: transfer len one times\r\n";

char strHelperCmdProcessDrive[]                            = "[FTL] Process Drive";
char strUsageCmdProcessDrive[]                             = "Usage: Process <TYPE>  <OPTION>\r\n"\
                                                            " TYPE : \r\n"\
                                                            " 0 - WritePerformance\r\n"\
                                                            " 1 - ReadPerformance\r\n"\
                                                            " 2 - SlcPerformance\r\n"\
                                                            " OPTION :\r\n"\
                                                            " 0 - not clear LUT\r\n"\
                                                            " 1 - clear LUT\r\n";

///< String for Helper and Usage for Test Media command
char strHelperCmdDumpMediaInfo[]                          = "[MEDIA] Display Media information";
char strUsageCmdDumpMediaInfo[]                           = "";
char strHelperCmdDumpMediaJobInfo[]                       = "[MEDIA] Display Media JOB information";
char strUsageCmdDumpMediaJobInfo[]                        = "Usage: JOBINFO  [ID] [LEVEL]\r\n"\
                                                            " LEVEL:\r\n"\
                                                            " 0 - Default\r\n"\
                                                            " 1 - Descriptor template\r\n";
char strHelperCmdDumpNandInfo[]                           = "[MEDIA] Display NAND information";
char strUsageCmdDumpNandInfo[]                            = "";
char strHelperCmdDumpLdpcInfo[]                           = "[MEDIA] Display NAND information";
char strUsageCmdDumpLdpcInfo[]                            = "";
char strHelperCmdDumpFctInfo[]                            = "[MEDIA] Display FCT information";
char strUsageCmdDumpFctInfo[]                             = "Usage: FCTINFO  [MODULE]\r\n"\
                                                            " MODULE: Module name to dump\r\n"\
                                                            " 1 - TOP\r\n"\
                                                            " 2 - NFID\r\n"\
                                                            "     Sub-parameter <TYPE>\r\n"\
                                                            "      TYPE : Type of dump (Default:0)\r\n"\
                                                            "      00h - NFID configuration\r\n"\
                                                            "      FFh - NFID HW\r\n"\
                                                            "       Sub-parameter: <OPTION>\r\n"\
                                                            "       OPTION: (Default:0)\r\n"\
                                                            "       0:NFID Register\r\n"\
                                                            "       1:NFID TestBus\r\n"\
                                                            "       FFh:All\r\n"\
                                                            " 3 - SQCR\r\n"\
                                                            "     Sub-parameter <TYPE>\r\n"\
                                                            "      TYPE : Type of dump (Default:0)\r\n"\
                                                            "       00h - SQCR configuration\r\n"\
                                                            "       01h - Track status\r\n"\
                                                            "        Sub-parameter: <ID>\r\n"\
                                                            "         ID :  (Default:0)\r\n"\
                                                            "         0-800h - Dump a certain Track\r\n"\
                                                            "         >800 - Dump all Tracks\r\n"\
                                                            "      FFh - SQCR HW\r\n"\
                                                            "       Sub-parameter: <OPTION>\r\n"\
                                                            "        OPTION: (Default:0)\r\n"\
                                                            "        0:SQCR Register\r\n"\
                                                            "        1:SQCR TestBus\r\n"\
                                                            "        2:Track memory\r\n"\
                                                            "        FFh:All\r\n"\
                                                            " 4 - ECU\r\n" \
                                                            "     Sub-parameter <TYPE>\r\n"\
                                                            "      TYPE : Type of dump (Default:0)\r\n"\
                                                            "       00h - ECU configuration\r\n"\
                                                            "       01h - AU format\r\n"\
                                                            "        Sub-parameter: <ID>\r\n"\
                                                            "         ID : AU format ID (Default:0)\r\n"\
                                                            "         0-1Fh - Dump a certain AU format\r\n"\
                                                            "         FFh - Dump all AU format\r\n"\
                                                            "       02h - AU format register\r\n"\
                                                            "        Sub-parameter: <ID>\r\n"\
                                                            "         ID : AU format ID (Default:0)\r\n"\
                                                            "         0-1Fh - Dump a certain AU format\r\n"\
                                                            "         FFh - Dump all AU format\r\n"\
                                                            "      FFh - ECU HW\r\n"\
                                                            "       Sub-parameter: <OPTION>\r\n"\
                                                            "        OPTION: (Default:0)\r\n"\
                                                            "        0:ECU Register\r\n"\
                                                            "        1:ECU TestBus\r\n"\
                                                            "        FFh:All\r\n"\
                                                            " 5 - FLC\r\n"\
                                                            "     Sub-parameter <TYPE>\r\n"\
                                                            "      TYPE : Type of dump (Default:0)\r\n"\
                                                            "       00h - FLC configuration\r\n"\
                                                            "       01h - FLC SSD\r\n"\
                                                            "        Sub-parameter: <SEG>\r\n"\
                                                            "         SEG :  FLC Segment (Default:0)\r\n"\
                                                            "         0-Fh - Dump a certain FLC Segment\r\n"\
                                                            "         FFh - Dump all FLC segment\r\n"\
                                                            "      FFh - FLC HW\r\n"\
                                                            "       Sub-parameter: <OPTION>\r\n"\
                                                            "        OPTION: (Default:0)\r\n"\
                                                            "        0:FLC Register\r\n"\
                                                            "        1:FLC TestBus\r\n"\
                                                            "        FFh:All\r\n";
char strHelperCmdNandPkgConfigure[]                       = "[MEDIA] Configure NAND package";
char strUsageCmdNandPkgConfigure[]                        = "Usage: PKGCFG  [OP] [MODE] [SPEED]\r\n"\
                                                            " OP:\r\n"\
                                                            " 0 - Get\r\n"\
                                                            " 1 - Set\r\n"\
                                                            " MODE: NAND I/F mode\r\n"\
                                                            " 4 - NVDDR2\r\n"\
                                                            " 5 - Toggle2\r\n"\
                                                            " SPEED: NAND I/F speed\r\n"\
                                                            " 4 - 200MT/s\r\n"\
                                                            " 5 - 266MT/s\r\n"\
                                                            " 6 - 333MT/s\r\n"\
                                                            " 7 - 400MT/s\r\n"\
                                                            " 8 - 533MT/s\r\n"\
                                                            " 9 - 666MT/s\r\n"\
                                                            " 10- 800MT/s\r\n"\
                                                            " 11- 1066MT/s\r\n"\
                                                            " 12- 1200MT/s\r\n";
char strHelperCmdManageNandParameters[]                   = "[MEDIA] Manage NAND_PARAM table";
char strUsageCmdManageNandParameters[]                    = "Usage: NANDPARAM [OP] [BANK] [ENTRY]\r\n"\
                                                            " OP:\r\n"\
                                                            " 0 - INIT\r\n"\
                                                            " 1 - SET\r\n"\
                                                            " 2 - GET\r\n"\
                                                            " 3 - DUMP\r\n"\
                                                            " BANK: 0-15\r\n";
char strHelperCmdManageNandSets[]                         = "[MEDIA] Manage NAND_SET table";
char strUsageCmdManageNandSets[]                          = "Usage: NANDSET [OP] [BANK] [ENTRY]\r\n"\
                                                            " OP:\r\n"\
                                                            " 0 - INIT\r\n"\
                                                            " 1 - SET\r\n"\
                                                            " 2 - DUMP\r\n"\
                                                            " 3 - SAVE to SF\r\n"\
                                                            " 4 - RESTORE from SF\r\n"\
                                                            " 5 - ERASE SF\r\n"\
                                                            " BANK: 0-15\r\n";
char strHelperCmdCalibrateNand[]                          = "[MEDIA] NAND Calibration";
char strUsageCmdCalibrateNand[]                           = "Usage: NANDCAL [OP]\r\n"\
                                                            " OP:\r\n"\
                                                            " 0 - NAND PHY PAD calibration\r\n"\
                                                            " 1 - NAND PHY DLL calibration [NAND/SOC] [StartRange] [EndRange] [StartVal] [EndVal]\r\n"\
                                                            "  NAND/SOC:\r\n"\
                                                            "  0 - NAND driver strength\r\n"\
                                                            "  1 - SOC driver strength\r\n"\
                                                            "  StartRange: Start DLL phase\r\n"\
                                                            "  EndRange : End DLL phase\r\n"\
                                                            "  StartVal : Start driver strength\r\n"\
                                                            "  EndVal: End driver strength\r\n"\
                                                            " 2 - NAND PHY DQS calibration\r\n"\
                                                            " 3 - NAND ZQ calibration [TYPE]\r\n"\
                                                            "  TYPE:\r\n"\
                                                            "  D9h - Short ZQ\r\n"\
                                                            "  F9h - Long ZQ\r\n"\
                                                            " 4 - NAND DCC Training\r\n"\
                                                            " 5 - NAND Read DQ Training [DATA] [BYTE] [BFR]\r\n"\
                                                            "  DATA: address byte\r\n"\
                                                            "  BYTE: bytes for Training\r\n"\
                                                            "  BFR: buffer address\n"\
                                                            " 6 - NAND Write DQ Training [BYTE] [BFR]\r\n"\
                                                            "  BYTE: byte for training\r\n"\
                                                            "  BFR: buffer address\r\n";
char strHelperCmdSetNandPhy[]                             = "[MEDIA] Set NAND PHY";
char strUsageCmdSetNandPhy[]                              = "Usage: SETNPHY [TYPE]\r\n"\
                                                            "  TYPE:\r\n"\
                                                            "    0 - NAND PHY core voltage [0]-1.8v [1]-1.2v\r\n";
char strHelperCmdNandCmdReset[]                           = "[MEDIA] NAND Reset command";
char strUsageCmdNandCmdReset[]                            = "Usage: RST  [CMD] <CH> <CE> <LUN>\r\n"\
                                                            "  CMD:\r\n"\
                                                            "    FAh - RESET LUN\r\n"\
                                                            "    FCh - SYNC RESET\r\n"\
                                                            "    FFh - RESET\r\n";
char strHelperCmdNandCmdReadStatus[]                      = "[MEDIA] NAND Read Status command";
char strUsageCmdNandCmdReadStatus[]                       = "Usage: RDS [CMD] <Address Cycle> <CH> <CE> <LUN> <BLOCK>\r\n"\
                                                            "  CMD:\r\n"\
                                                            "    70h - READ STATUS\r\n"\
                                                            "    78h - READ STATUS ENHANCED\r\n"\
                                                            "    Fnh - READ STATUS LUN\r\n";
char strHelperCmdNandCmdReadId[]                          = "[MEDIA] NAND Read ID command";
char strUsageCmdNandCmdReadId[]                           = "Usage: ID [FA] <BYTES> <CH> <CE> \r\n"\
                                                            "  FA:\r\n"\
                                                            "    00h - Manufacture ID\r\n"\
                                                            "    40h - JEDEC standard ID \r\n";
char strHelperCmdNandCmdReadParameterPage[]               = "[MEDIA] NAND Read Parameter Page command";
char strUsageCmdNandCmdReadParameterPage[]                = "Usage: RDPP [FA] <BYTES> <CH> <CE>\r\n"\
                                                            "  FA:\r\n"\
                                                            "    00h - ONFI\r\n"\
                                                            "    40h - JEDEC\r\n";
char strHelperCmdNandCmdGetFeature[]                      = "[MEDIA] NAND Get Feature command";
char strUsageCmdNandCmdGetFeature[]                       = "Usage: GETF [CMD] <FA> <BYTES> <CH> <CE> <LUN>\r\n"\
                                                            "  CMD:\r\n"\
                                                            "    EEh - GET FEATURE\r\n"\
                                                            "    D4h - GET FEATURE LUN\r\n";
char strHelperCmdNandCmdSetFeature[]                      = "[MEDIA] NAND Set Feature command";
char strUsageCmdNandCmdSetFeature[]                       = "Usage: SETF [CMD] <FA> <PARAMETER> <CH> <CE> <LUN>\r\n"\
                                                            "  CMD:\r\n"\
                                                            "    EFh - SET FEATURE\r\n"\
                                                            "    D5h - SET FEATURE LUN\r\n";
char strHelperCmdMediaCmdBasicAccess[]                    = "[MEDIA] Media Side baisc access";
char strUsageCmdMediaCmdBasicAccess[]                     = "Usage: MSRW [code]\r\n"\
                                                            "  code[1:0]: Operation code\r\n"\
                                                            "    0 - Read or SetCH\r\n"\
                                                            "    1 - Write or SetCE\r\n"\
                                                            "    2 - Erase or SetLUN\r\n"\
                                                            "    3 - Read Data Out\r\n"\
                                                            "  code[3:2]:Number of Planes\r\n"\
                                                            "    0 - Single Plane\r\n"\
                                                            "    1 - Dual Plane\r\n"\
                                                            "    2 - Quad Plane\r\n"\
                                                            "  code[7:4]: Group code\r\n"\
                                                            "    0 - SINGLE-DIE\r\n"\
                                                            "        Additional Parameters: <CH> <CE> <LUN> <BlockOffset> <WL> <SubPage> <StartOffset> <xferCnt> <OPTION> <BUFFER>\r\n"\
                                                            "      CH: NAND channel number (Default: 0)\r\n"\
                                                            "      CE: NAND CE number (Default: 0)\r\n"\
                                                            "      LUN: NAND LUN number (Default: 0)\r\n"\
                                                            "      BlockOffset: NAND block Offset (Default: 0)\r\n"\
                                                            "      WL: NAND Wordline number (Default: 0)\r\n"\
                                                            "      Subpage: Page in WL (Default: 0)\r\n"\
                                                            "      StartOffset:\r\n"\
                                                            "        - Start AU offset to read in Normal Mode\r\n"\
                                                            "        - Start byte to read in Long Mode\r\n"\
                                                            "      xferCnt:\r\n"\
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
                                                            "  1 - MULTI-DIE|SERIAL-ACCESS\r\n"\
                                                            "      Sub-parameters <StartOffset> <xferCnt> <OPTION> <# of CH> <# of CE> <# of LUN> <BUFFER>\r\n"\
                                                            "       StartOffset: Start block offset to operate (Default:0)\r\n"\
                                                            "       xferCnt: Block count to operate (Default:1)\r\n"\
                                                            "       OPTION[0] - XLC mode (Default:0)\r\n"\
                                                            "        0 - non-SLC mode\r\n"\
                                                            "        1 - SLC mode\r\n"\
                                                            "       OPTION[4] - Enable/disable data compare during Read operation (Default:0)\r\n"\
                                                            "        0 - Disable data compare\r\n"\
                                                            "        1 - Enable data compare\r\n"\
                                                            "       # of CH : number of NAND channel to operate (Default:0 - for all NAND channels)\r\n"\
                                                            "       # of CE : number of NAND CE to operate (Default:0 - for all NAND CEs)\r\n"\
                                                            "       # of LUN: number of NAND LUN to operate (Default:0 - for all NAND LUNs)\r\n"\
                                                            "  2 - MULTI-DIE|PARALLEL-ACCESS\r\n"\
                                                            "      Sub-parameters <StartOffset> <xferCnt> <OPTION> <# of CH> <# of CE> <# of LUN> <BUFFER>\r\n"\
                                                            "       StartOffset: Start block offset to operate (Default:0)\r\n"\
                                                            "       xferCnt: Block count to operate (Default:1)\r\n"\
                                                            "       OPTION[0] - XLC mode\r\n"\
                                                            "        0 - non-SLC mode\r\n"\
                                                            "        1 - SLC mode\r\n"\
                                                            "       # of CH : number of NAND channel to operate (Default:0 - for all NAND channels)\r\n"\
                                                            "       # of CE : number of NAND CE to operate (Default:0 - for all NAND CEs)\r\n"\
                                                            "       # of LUN: number of NAND LUN to operate (Default:0 - for all NAND LUNs)\r\n"\
                                                            "  3 - Configure\r\n"\
                                                            "      Sub-parameters <INDEX> <VALUE>\r\n";
char strHelperCmdMediaCmdProgramEraseSuspendResume[]      = "[MEDIA] Program & Erase Suspend/Resume";
char strUsageCmdMediaCmdProgramEraseSuspendResume[]       = "Usage: PESR [OP] <CASE> <CH> <CE> <LUN> <BLOCKPLANE>\r\n"\
                                                            "  OP:\r\n"\
                                                            "    0 - Program Suspend/Resume\r\n"\
                                                            "    1 - Erase Suspend/Resume\r\n";
#if (MEDIA_MIO_RAID == FEATURE_SUPPORTED)
char strHelperCmdMediaCmdSetRaidMode[]                    = "Media Set Raid Mode";
char strUsageCmdMediaCmdSetRaidMode[]                     = "Usage:SETRM [Mode] <camDepth>\r\n"
                                                            "Mode\r\n"\
                                                            "0-ECU_RAID_LEGACY_MODE\r\n"\
                                                            "1-ECU_RAID_SWAP_MODE\r\n";
char strHelperCmdMediaCmdTestRaidMode[]                   = "Media Test Raid Mode";
char strUsageCmdMediaCmdTestRaidMode[]                    = "Usage:TESTR [Type] <blockCount><blockOffset>\r\n";

#endif
char strHelperCmdMediaCmdPowerdownFCT[]                   = "[MEDIA] Powerdown FCT";
char strUsageCmdMediaCmdPowerdownFCT[]                    = "Usage: PDFCT [OP] <OPTION>\r\n"\
                                                            "  OP:\r\n"\
                                                            "    1 - POWER DOWN\r\n"\
                                                            "    0 - POWER UP\r\n";

#if (NAND_CHAR==FEATURE_SUPPORTED)
///< String for Helper and Usage for Test NAND Char.
char strHelperCmdSetDdrLineCount[]                        = "[NCHAR] Set DDR line count";
char strUsageCmdSetDdrLineCount[]                         = "Usage: SETLINE [LINE-CNT]\r\n"\
                                                            " LINE-CNT: PRIME number\r\n";
char strHelperCmdFillDdrLineContent[]                     = "[NCHAR] Fill DDR line content";
char strUsageCmdFillDdrLineContent[]                      = "Ussage: FILLLINE [SEED]";
char strHelperCmdShowDdrLineContent[]                     = "[NCHAR] Show DDR line content";
char strUsageCmdShowDdrLineContent[]                      = "Usage: SHOWLINE [LINE] <BYTES>\r\n"\
                                                            " LINE : DDR Line number\r\n"\
                                                            " BYTES : bytes to show (Default:32 bytes)\r\n";
char strHelperCmdSetXlc[]                                 = "[NCHAR] Set XLC Mode";
char strUsageCmdSetXlc[]                                  = "Usage: SETXLC [Mode]\r\n"\
                                                             " MODE:\r\n"\
                                                             " 0 - Non-SLC\r\n"\
                                                             " 1 - SLC\r\n";
char strHelperCmdBlockErase[]                             = "[NCHAR] Erase block";
char strUsageCmdBlockErase[]                              = "Usage: BLKERASE [CH] <CE> <ROW>\r\n";
char strHelperCmdBlockWrite[]                             = "[NCHAR] Write block";
char strUsageCmdBlockWrite[]                              = "Usage: BLKWRITE [CH] <CE> <ROW> <SEED>\r\n";
char strHelperCmdBlockRead[]                              = "[NCHAR] Read block";
char strUsageCmdBlockRead[]                               = "Usage: BLKREAD [CH] <CE> <LUN> <BLOCKPLANE>\r\n";
char strHelperCmdPgBufWrite[]                             = "[NCHAR] Page Buffer Write";
char strUsageCmdPgBufWrite[]                              = "Usage: PGBUFWRITE  [CH] <CE> <ROW> <SEED> <BFR>\r\n";
char strHelperCmdPgBufRead[]                              = "[NCHAR] Page Buffer Read";
char strUsageCmdPgBufRead[]                               = "Usage: PGBUFREAD  [CH] <CE> <ROW> <BFR>\r\n";
char strHelperCmdSetNandChannelCount[]                    = "[NCHAR] Set NAND channel count";
char strUsageCmdSetNandChannelCount[]                     = "Usage: SETCHCNT [CH-CNT]\r\n";
char strHelperCmdSetNandChannel[]                         = "[NCHAR] Set NAND channel";
char strUsageCmdSetNandChannel[]                          = "Usage: SETCH [INDEX] [CH]\r\n";
char strHelperCmdShowNandChannel[]                        = "[NCHAR] Show NAND channel";
char strUsageCmdShowNandChannel[]                         = "";
char strHelperCmdSetNandBlockCount[]                      = "[NCHAR] Set NAND blockPlane count";
char strUsageCmdSetNandBlockCount[]                       = "Usage: SETBLKCNT [BLOCKPLANE-CNT]\r\n";
char strHelperCmdSetNandBlock[]                           = "[NCHAR] Set NAND blockPlane";
char strUsageCmdSetNandBlock[]                            = "Usage: SETBLK [CH] <CE> <LUN> <INDEX> <BLOCKPLANE>\r\n";
char strHelperCmdShowNandBlock[]                          = "[NCHAR] Show NAND blockPlane";
char strUsageCmdShowNandBlock[]                           = "Usage: SHOWBLK [CH] <CE> <LUN>\r\n";
char strHelperCmdSetNandPage[]                            = "[NCHAR] Set NAND page";
char strUsageCmdSetNandPage[]                             = "Usage: SETPG [STARTPAGE] <ENDPAGE>\r\n";
char strHelperCmdPkgCheckNandIf[]                         = "[NCHAR] Check NAND I/F for all packages";
char strUsageCmdPkgCheckNandIf[]                          = "Usage: PKGCHECK [SEED] <ITERATION> <OPTION>\r\n"\
                                                            " OPTIIO[0] : Read back\r\n"\
                                                            " 0 - Do not read back\r\n"\
                                                            " 1 - Read back\r\n"\
                                                            " OPTION[1] : Check correction bits\r\n"\
                                                            " 0 - Do not check\r\n"\
                                                            " 1 - Check correction bits\r\n"\
                                                            " OPTION[2] : Compare data\r\n"\
                                                            " 0 - Do no compare\r\n"\
                                                            " 1 - Compare data\r\n";
char strHelperCmdShiftVref[]                              = "[NCHAR] Shift Vref.";
char strUsageCmdShiftVref[]                               = "Usage: SHIFTVREF [CH] <CE> <LUN> <OPTION> <PARAM-CNT> <BFR>\r\n";
char strHelperCmdReadVref[]                               = "[NCHAR] Read Vref.";
char strUsageCmdReadVref[]                                = "Usage: READVREF [CH] <CE> <LUN> <OPTION> <PARAM-CNT> <BFR>\r\n";
char strHelperCmdPkgCellRead[]                            = "[NCHAR] Reading cell w/o data transfer for all NAND packages.";
char strUsageCmdPkgCellRead[]                             = "Usage: PKGCELLREAD [BLOCKPLANE-CNT] <STARTPAGE> <ENDPAGE> <ITERATION>\r\n";
char strHelperCmdUpdRrTbl[]                               = "[NCHAR] Upload Read Retry Table";
char strUsageCmdUpdRrTbl[]                                = "Usage: UPDRRTBL [ECNT] <ELEN> <BFR>\r\n"\
                                                            " ECNT: Number of entries [Max: 100h (Default 1)]\r\n"\
                                                            " ELEN: Number of bytes per entry\r\n"\
                                                            "  10h - TLC/MLC(Default)\r\n"\
                                                            "  08h - SLC\r\n"\
                                                            " BFR: Table Base Address [Default: %08Xh]\r\n";
char strHelperCmdDmpRrTbl[]                               = "[NCHAR] Dump Read Retry Table";
char strUsageCmdDmpRrTbl[]                                = "Usage: DUMPRRTBL [TSEL]\r\n"\
                                                            " TSEL : Table Select\r\n"\
                                                            " 1h - TLC\r\n"\
                                                            " 2h - SLC\r\n"\
                                                            " Fh - ALL(Default)]\r\n";
char strHelperCmdCheckBlock[]                             = "[NCHAR] Check block";
char strUsageCmdCheckBlock[]                              = "Usage: CHECKBLK [CH] <CE> <LUN> <BLOCKPLANE> <OPTION>\r\n"\
                                                            " OPTION[0] : 4bit AU status(Default)\r\n"\
                                                            " 0 - Do not display\r\n"\
                                                            " 1 - Display 4bit AU status\r\n"\
                                                            " OPTION[1] : 16 bit AU status\r\n"\
                                                            " 0 - Do not display\r\n"\
                                                            " 1 - Display 16bit AU status\r\n"\
                                                            " OPTION[2] : 32bit CW status\r\n"\
                                                            " 0 - Do not display\r\n"\
                                                            " 1 - Display 32bit CW status\r\n"\
                                                            " OPTION[3] : Statistics\r\n"\
                                                            " 0 - Do not display\r\n"\
                                                            " 1 - Display statistics\r\n";
char strHelperCmdPkgCheckBlock[]                          = "[NCHAR] Check block for all packages";
char strUsageCmdPkgCheckBlock[]                           = "Usage: PKGCHECKBLK [BLOCKPLANE-CNT] <OPTION>\r\n"\
                                                            " OPTION[0] : 4bit AU status(Default)\r\n"\
                                                            " 0 - Do not display\r\n"\
                                                            " 1 - Display 4bit AU status\r\n"\
                                                            " OPTION[1] : 16 bit AU status\r\n"\
                                                            " 0 - Do not display\r\n"\
                                                            " 1 - Display 16bit AU status\r\n"\
                                                            " OPTION[2] : 32bit CW status\r\n"\
                                                            " 0 - Do not display\r\n"\
                                                            " 1 - Display 32bit CW status\r\n"\
                                                            " OPTION[3] : Statistics\r\n"\
                                                            " 0 - Do not display\r\n"\
                                                            " 1 - Display statistics\r\n";
char strHelperCmdPkgCheckBlockShiftVref[]                 = "[NCHAR] Check block for all packages by shifting Vref.";
char strUsageCmdPkgCheckBlockShiftVref[]                  = "Usage: CHECKBLKPVREF [CH] <CE> <LUN> <BLOCKPLANE>\r\n";
char strHelperCmdPkgCheckMultiBlockShiftVref[]            = "[NCHAR] Check multiple block for all packages by shifting Vref.";
char strUsageCmdPkgCheckMultiBlockShiftVref[]             = "Usage: RCVREF [STARTBLOCK] <BLOCKPLANE-CNT>\r\n";
char strHelperCmdPkgScanDefect[]                          = "[NCHAR] Scan defective block for all packages";
char strUsageCmdPkgScanDefect[]                           = "Usage: PKGSCANDEFECT [BLOCKPLANE-CNT] <OPTION>\r\n"\
                                                            " OPTION[0]: Skip erase\r\n"\
                                                            " 0 - Do not skip\r\n"\
                                                            " 1 - Skip erae\r\n"\
                                                            " OPTION[1]: Check last page\r\n"\
                                                            " 0 - Do not check\r\n"\
                                                            " 1 - Check last page\r\n"\
                                                            " OPTION[2] : Report to buffer\r\n"\
                                                            " 0 - Display output\r\n"\
                                                            " 1 - Do not display and report to buffer\r\n";
char strHelperCmdSetLapTime[]                             = "[NCHAR] Set Cycling LAP time";
char strUsageCmdSetLapTime[]                              = "Usage: SETLAPTIME [SECOND]\r\n";
char strHelperCmdPkgCycle[]                               = "[NCHAR] Cycle for all packages";
char strUsageCmdPkgCycle[]                                = "Usage: PKGCYCLE [SEED] <BLOCKPLANE-CNT> <ITERATION> <OPTION>\r\n"\
                                                            " OPTION:\r\n"\
                                                            " 1 - Initialize and fill line buffer\r\n"\
                                                            " 2 - Report to buffer\r\n";
#endif
#if (MEDIA_READ_RETRY == FEATURE_SUPPORTED)
///< String for Helper and Usage for Test NAND Char.
char strHelperCmdErrRecoveryFlow[]                        = "[RR] Configure Read Recipe Table";
char strUsageCmdErrRecoveryFlow[]                         = "Usage: ERF [OP]\r\n"\
                                                            " OP:\r\n"\
                                                            " -TODO-\r\n";

char strHelperCmdConfigRecipeTblContent[]                 = "[RR] Configure Read Recipe Table";
char strUsageCmdConfigRecipeTblContent[]                  = "Usage: CONFIGRT [RECIPEIDX][MODE]\r\n"\
                                                            " RECIPEIDX:\r\n"\
                                                            " 0 - NAND Vendor\r\n"\
                                                            " 1 - 2 bit type 0\r\n"\
                                                            " 2 - 2 bit type 1\r\n"\
                                                            " 3 - 2 bit type 2\r\n"\
                                                            " 4 - Deep retry Bin index generate mode\r\n"\
                                                            " 5 - Deep retry Bin index bypass mode\r\n"\
                                                            " MODE:\r\n"\
                                                            " 0 - Non-SLC\r\n"\
                                                            " 1 - SLC\r\n";

char strHelperCmdDumpRecipeTblContent[]                   = "[RR] Dump Read Recipe Table";
char strUsageCmdDumpRecipeTblContent[]                    = "Usage: DUMPRT [MODE]\r\n"\
                                                            " MODE:\r\n"\
                                                            " 0 - Non-SLC\r\n"\
                                                            " 1 - SLC\r\n";
#endif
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
//  Private function definitions
//-----------------------------------------------------------------------------
