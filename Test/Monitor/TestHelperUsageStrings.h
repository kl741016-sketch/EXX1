//-----------------------------------------------------------------------------
//
// Copyright (c) 2018-2019 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

#pragma once

//=============================================================================
//
//! @file TestHelperUsageStrings.h
//! @brief Header file for Test Helper/Usage Strings.
//!
//=============================================================================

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
//  Exported variable reference
//-----------------------------------------------------------------------------
///< String for Helper and Usage for Monitor Commands
extern char strHelperCmdHelp[];
extern char strUsageCmdHelp[];
extern char strHelperCmdDispInfo[];
extern char strUsageCmdDispInfo[];
extern char strHelperCmdSetDebugFlags[];
extern char strUsageCmdSetDebugFlags[];
extern char strHelperCmdAllocMem[];
extern char strUsageCmdAllocMem[];
extern char strHelperCmdReadMem[];
extern char strUsageCmdReadMem[];
extern char strHelperCmdWriteMem[];
extern char strUsageCmdWriteMem[];
extern char strHelperCmdWriteBitsMem[];
extern char strUsageCmdWriteBitsMem[];
extern char strHelperCmdFindMem[];
extern char strUsageCmdFindMem[];
extern char strHelperCmdMemSet[];
extern char strUsageCmdMemSet[];
extern char strHelperCmdMemCopy[];
extern char strUsageCmdMemCopy[];
extern char strHelperCmdMemCmp[];
extern char strUsageCmdMemCmp[];
extern char strHelperCmdMemCmpOut[];
extern char strUsageCmdMemCmpOut[];
extern char strHelperCmdMemFil[];
extern char strUsageCmdMemFil[];
extern char strHelperCmdReadSflash[];
extern char strUsageCmdReadSflash[];
extern char strHelperCmdEraseSflash[];
extern char strUsageCmdEraseSflash[];
extern char strHelperCmdEraseAllSflash[];
extern char strUsageCmdEraseAllSflash[];
extern char strHelperCmdProgramSflash[];
extern char strUsageCmdProgramSflash[];
extern char strHelperCmdXmodemReceive[];
extern char strUsageCmdXmodemReceive[];
extern char strHelperCmdXmodemSend[];
extern char strUsageCmdXmodemSend[];
extern char strHelperCmdDownloadFirmware[];
extern char strUsageCmdDownloadFirmware[];
extern char strHelperCmdDownloadLoader[];
extern char strUsageCmdDownloadLoader[];
extern char strHelperCmdReboot[];
extern char strUsageCmdReboot[];
extern char strHelperCmdDumpMemExtDb[];
extern char strUsageCmdDumpMemExtDb[];
extern char strHelperCmdDumpMemExtDs[];
extern char strUsageCmdDumpMemExtDs[];
extern char strHelperCmdDumpMemExtDl[];
extern char strUsageCmdDumpMemExtDl[];
extern char strHelperCmdModifyMemExtMb[];
extern char strUsageCmdModifyMemExtMb[];
extern char strHelperCmdModifyMemExtMs[];
extern char strUsageCmdModifyMemExtMs[];
extern char strHelperCmdModifyMemExtMl[];
extern char strUsageCmdModifyMemExtMl[];
extern char strHelperCmdCallCpu0[];
extern char strUsageCmdCallCpu0[];
extern char strHelperCmdConnectCpu[];
extern char strUsageCmdConnectCpu[];
extern char strHelperCmdModifyVdd[];
extern char strUsageCmdModifyVdd[];
extern char strHelperCmdSetTbgClock[];
extern char strUsageCmdSetTbgClock[];
extern char strHelperCmdTestTempSensor[];
extern char strUsageCmdTestTempSensor[];
extern char strHelperCmdTestTmp102Sensor[];
extern char strUsageCmdTestTmp102Sensor[];

///< String for Helper and Usage for Test Memory commands
extern char  strHelperCmdSpinLockTest[];
extern char  strUsageCmdSpinLockTest[];
extern char  strHelperCmdPingTest[];
extern char  strUsageCmdPingTest[];
extern char  strHelperCmdDmaMemSet[];
extern char  strUsageCmdDmaMemSet[];
extern char  strHelperCmdDmaMemCopy[];
extern char  strUsageCmdDmaMemCopy[];
extern char  strHelperCmdDmaMemCmp[];
extern char  strUsageCmdDmaMemCmp[];
extern char  strHelperCmdMemBench[];
extern char  strUsageCmdMemBench[];
extern char  strHelperCmdMemTest[];
extern char  strUsageCmdMemTest[];
extern char  strHelperCmdMemCacheTest[];
extern char  strUsageCmdMemCacheTest[];
extern char  strHelperCmdMpuSetTest[];
extern char  strUsageCmdMpuSetTest[];
extern char  strHelperCmdMemCoherencyTest[];
extern char  strUsageCmdMemCoherencyTest[];
#if (DDR_DFC_FEATURE == FEATURE_SUPPORTED)
extern char  strHelperCmdMemDfcTest[];
extern char  strUsageCmdMemDfcTest[];
#endif

///< String for helper and usage for PAE test command
#if (PAE_FEATURE == FEATURE_SUPPORTED)
extern char strHelperCmdPaeIndexTest[];
extern char strUsageCmdPaeIndexTest[];
extern char strHelperCmdPaePageTest[];
extern char strUsageCmdPaePageTest[];
extern char strHelperCmdPaePageMode[];
extern char strUsageCmdPaePageMode[];
extern char strHelperCmdPaePageRead[];
extern char strUsageCmdPaePageRead[];
extern char strHelperCmdPaePageWrite[];
extern char strUsageCmdPaePageWrite[];
#endif

///< String for helper and usage for IPC test command.
extern char strHelperCmdIpcTest[];
extern char strUsageCmdIpcTest[];
extern char strHelperCmdDmacSearchTest[];
extern char strUsageCmdDmacSearchTest[];

///< String for Helper and Usage for Test Host command
extern char strHelperCmdDumpHostInfo[];
extern char strUsagCmdDumpHostInfo[];
extern char strHelperCmdTestIoCommand[];
extern char strUsagCmdTestIoCommand[];
extern char strHelperCmdHcmdBurstLength[];
extern char strUsagCmdHcmdBurstLength[];
extern char strHelperCmdDumpFtlInfo[];
extern char strUsageCmdDumpFtlInfo[];
extern char strHelperCmdFormatDrive[];
extern char strUsageCmdFormatDrive[];
extern char strHelperCmdFormatDisc[];
extern char strUsageCmdFormatDisc[];
extern char strHelperCmdFITDrive[];
extern char strUsageCmdFITDrive[];
extern char strHelperCmdProcessDrive[];
extern char strUsageCmdProcessDrive[];

#if (HOST_NVME_FEATURE_HMB == FEATURE_SUPPORTED)
extern char strHelperCmdHmbReadWrite[];
extern char strUsageCmdHmbReadWrite[];
extern char strHelperCmdHmbDma[];
extern char strUsageCmdHmbDma[];
extern char strHelperCmdHmbPrintMemory[];
extern char strUsageCmdHmbPrintMemory[];
#endif

///< String for Helper and Usage for Test Media command
extern char  strHelperCmdDumpMediaInfo[];
extern char  strUsageCmdDumpMediaInfo[];
extern char  strHelperCmdDumpMediaJobInfo[];
extern char  strUsageCmdDumpMediaJobInfo[];
extern char  strHelperCmdDumpNandInfo[];
extern char  strUsageCmdDumpNandInfo[];
extern char  strHelperCmdDumpLdpcInfo[];
extern char  strUsageCmdDumpLdpcInfo[];
extern char  strHelperCmdDumpFctInfo[];
extern char  strUsageCmdDumpFctInfo[];
extern char  strHelperCmdNandPkgConfigure[];
extern char  strUsageCmdNandPkgConfigure[];
extern char  strHelperCmdManageNandParameters[];
extern char  strUsageCmdManageNandParameters[];
extern char  strHelperCmdManageNandSets[];
extern char  strUsageCmdManageNandSets[];
extern char  strHelperCmdCalibrateNand[];
extern char  strUsageCmdCalibrateNand[];
extern char  strHelperCmdSetNandPhy[];
extern char  strUsageCmdSetNandPhy[];
extern char  strHelperCmdNandCmdReset[];
extern char  strUsageCmdNandCmdReset[];
extern char  strHelperCmdNandCmdReadStatus[];
extern char  strUsageCmdNandCmdReadStatus[];
extern char  strHelperCmdNandCmdReadId[];
extern char  strUsageCmdNandCmdReadId[];
extern char  strHelperCmdNandCmdReadParameterPage[];
extern char  strUsageCmdNandCmdReadParameterPage[];
extern char  strHelperCmdNandCmdGetFeature[];
extern char  strUsageCmdNandCmdGetFeature[];
extern char  strHelperCmdNandCmdSetFeature[];
extern char  strUsageCmdNandCmdSetFeature[];
extern char  strHelperCmdMediaCmdBasicAccess[];
extern char  strUsageCmdMediaCmdBasicAccess[];
extern char strHelperCmdMediaCmdProgramEraseSuspendResume[];
extern char strUsageCmdMediaCmdProgramEraseSuspendResume[];
#if (MEDIA_MIO_RAID == FEATURE_SUPPORTED)
extern char strHelperCmdMediaCmdSetRaidMode[];
extern char strUsageCmdMediaCmdSetRaidMode[];
extern char strHelperCmdMediaCmdTestRaidMode[];
extern char strUsageCmdMediaCmdTestRaidMode[];
#endif
extern char strHelperCmdMediaCmdPowerdownFCT[];
extern char strUsageCmdMediaCmdPowerdownFCT[];

#if (NAND_CHAR==FEATURE_SUPPORTED)
///< String for Helper and Usage for Test NAND Char.
extern char strHelperCmdSetDdrLineCount[];
extern char strUsageCmdSetDdrLineCount[];
extern char strHelperCmdFillDdrLineContent[];
extern char strUsageCmdFillDdrLineContent[];
extern char strHelperCmdShowDdrLineContent[];
extern char strUsageCmdShowDdrLineContent[];
extern char strHelperCmdSetXlc[];
extern char strUsageCmdSetXlc[];
extern char strHelperCmdBlockErase[];
extern char strUsageCmdBlockErase[];
extern char strHelperCmdBlockWrite[];
extern char strUsageCmdBlockWrite[];
extern char strHelperCmdBlockRead[];
extern char strUsageCmdBlockRead[];
extern char strHelperCmdPgBufWrite[];
extern char strUsageCmdPgBufWrite[];
extern char strHelperCmdPgBufRead[];
extern char strUsageCmdPgBufRead[];
extern char strHelperCmdSetNandChannelCount[];
extern char strUsageCmdSetNandChannelCount[];
extern char strHelperCmdSetNandChannel[];
extern char strUsageCmdSetNandChannel[];
extern char strHelperCmdShowNandChannel[];
extern char strUsageCmdShowNandChannel[];
extern char strHelperCmdSetNandBlockCount[];
extern char strUsageCmdSetNandBlockCount[];
extern char strHelperCmdSetNandBlock[];
extern char strUsageCmdSetNandBlock[];
extern char strHelperCmdShowNandBlock[];
extern char strUsageCmdShowNandBlock[];
extern char strHelperCmdSetNandPage[];
extern char strUsageCmdSetNandPage[];
extern char strHelperCmdPkgCheckNandIf[];
extern char strUsageCmdPkgCheckNandIf[];
extern char strHelperCmdShiftVref[];
extern char strUsageCmdShiftVref[];
extern char strHelperCmdReadVref[];
extern char strUsageCmdReadVref[];
extern char strHelperCmdPkgCellRead[];
extern char strUsageCmdPkgCellRead[];
extern char strHelperCmdUpdRrTbl[];
extern char strUsageCmdUpdRrTbl[];
extern char strHelperCmdDmpRrTbl[];
extern char strUsageCmdDmpRrTbl[];
extern char strHelperCmdCheckBlock[];
extern char strUsageCmdCheckBlock[];
extern char strHelperCmdPkgCheckBlock[];
extern char strUsageCmdPkgCheckBlock[];
extern char strHelperCmdPkgCheckBlockShiftVref[];
extern char strUsageCmdPkgCheckBlockShiftVref[];
extern char strHelperCmdPkgCheckMultiBlockShiftVref[];
extern char strUsageCmdPkgCheckMultiBlockShiftVref[];
extern char strHelperCmdPkgScanDefect[];
extern char strUsageCmdPkgScanDefect[];
extern char strHelperCmdSetLapTime[];
extern char strUsageCmdSetLapTime[];
extern char strHelperCmdPkgCycle[];
extern char strUsageCmdPkgCycle[];
#endif

#if (MEDIA_READ_RETRY == FEATURE_SUPPORTED)
extern char strHelperCmdErrRecoveryFlow[];
extern char strUsageCmdErrRecoveryFlow[];
extern char strHelperCmdConfigRecipeTblContent[];
extern char strUsageCmdConfigRecipeTblContent[];
extern char strHelperCmdDumpRecipeTblContent[];
extern char strUsageCmdDumpRecipeTblContent[];
#endif

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
