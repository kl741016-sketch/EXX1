/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file Commands.c
*
* The Serial monitor commands handler.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/

#include "ErrorCodes.h"
#include "MemoryMapR8.h"
#include "MemoryMapShared.h"

#include "HalApb.h"
#include "HalCpu.h"
#include "HalTimer.h"
#include "HalSflash.h"
#include "HalDramCaTraining.h"
#include "HalDramWriteLeveling.h"
#include "HalDramDqcSweep.h"
#include "HalDramVrefDllSweep.h"
#include "HalDramVrefDqcSweep.h"
#include "TargetRef.h"
#include "Debug.h"
#include "Xmodem.h"
#include "FirmwareConfig.h"
#include "LoaderFirmwareImage.h"
#include "LoaderMonitor.h"
#include "MemAlloc.h"
#include "TimBlock.h"
#include "HalSflash.h"
#include "SerialFlash.h"
#include "MemIo.h"
#include "Dram.h"
#include "DramTest.h"
#include "HalApb.h"
#include "TimBlock.h"
#include "HalDdr.h"
#include "tar.h"
#include "Mathematics.h"
#include "FirmwareImage.h"
#include "MediaTest.h"
#include "DeviceTypes.h"
#include "BuildPkg.h"
#include "SharedVarsSoc.h"
#include "FirmwareInformation.h"
#include "Secure.h"

#include "MstTool.h"
#include "Fio.h"
#include "FclMgr.h"
#include "FclLibDsm.h"
#include "FclLibNfid.h"

#include "SysInfoInit.h"
#include "HalI2c.h"
#include "HalNvmeMi.h"
#include "NvmeMi.h"

#include "HalUart.h"
#include "FwConfig.h"
#include "DebugDump.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#define cSpiTestSize            256
/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define SPI_SECTORE_SIZE        4096


#define MFG_MAX_PU_PER_RU  SI_MAX_PU_PER_RU
#define MFG_MAX_RU_PER_PU  SI_MAX_RU_PER_PU
#define MFG_MAX_PL_PER_RU  SI_MAX_PL_PER_RU
#define MFG_PU_RU_2_BYTEOFST(PU, RU) ((PU * MFG_MAX_RU_PER_PU * MFG_MAX_PL_PER_RU + RU * MFG_MAX_PL_PER_RU) >> 3)
#define MFG_PU_RU_2_BITOFST(RU, PL) ((RU * MFG_MAX_PL_PER_RU + PL) & 0x7)
#define MFG_GET_PU_RU_BMP(puId, ruId) (GET_BITS(*(gBadBlkBmp + MFG_PU_RU_2_BYTEOFST(puId, ruId)), MFG_PU_RU_2_BITOFST(ruId, (gNfInfo.numPlane - 1)), MFG_PU_RU_2_BITOFST(ruId, 0)))
#define MFG_CLR_PU_RU_PL_BMP(puId, ruId, pl) (BIT_CLR(*(gBadBlkBmp + MFG_PU_RU_2_BYTEOFST(puId, ruId)), BIT(MFG_PU_RU_2_BITOFST(ruId, pl))))
#define MFG_SET_PU_RU_PL_BMP(puId, ruId, pl) (BIT_SET(*(gBadBlkBmp + MFG_PU_RU_2_BYTEOFST(puId, ruId)), BIT(MFG_PU_RU_2_BITOFST(ruId, pl))))
#define MFG_CHK_PU_RU_PL_VALID(puId, ruId, pl) (*(gBadBlkBmp + MFG_PU_RU_2_BYTEOFST(puId, ruId)) & BIT(MFG_PU_RU_2_BITOFST(ruId, pl)))
#define MFG_RU_2_BLOCK_IDX(puId, ruId, pl) (ruId * MFG_MAX_PU_PER_RU * MFG_MAX_PL_PER_RU + puId * MFG_MAX_PL_PER_RU + pl)
#define MFG_GET_BUF_IDX(IDX) IDX*DEVICE_MAX_SUPPORT_PLANE
#define MFG_IBB_DIE_MAPPING(L,E,H)           (((L) << 6) | ((E) << gNfInfo.bitsCh) | (H))

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static Error_t CmdReboot(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDownloadIceLoader(uint32_t argc, const uint32_t argv[]);
static Error_t CmdExecuteFirmwareFromRam(uint32_t argc, const uint32_t argv[]);

static Error_t CmdDownloadFirmwareMain(uint32_t argc, const uint32_t argv[]);

static Error_t CmdInitSpi(uint32_t argc, const uint32_t argv[]);
static Error_t CmdEraseAllSflash(uint32_t argc, const uint32_t argv[]);
static Error_t CmdBlockEraseSflash(uint32_t argc, const uint32_t argv[]);
static void CmdBlockEraseSflashHelp(void);
static Error_t CmdSectorEraseSflash(uint32_t argc, const uint32_t argv[]);
static void CmdSectorEraseSflashHelp(void);
static Error_t CmdReadSerialflash(uint32_t argc, const uint32_t argv[]);
static void CmdReadSerialflashHelp(void);
static Error_t CmdWriteSerialFlash(uint32_t argc, const uint32_t argv[]);
static void CmdWriteSerialFlashHelp(void);

static Error_t CmdReadMemory(uint32_t argc, const uint32_t argv[]);
static void CmdReadMemoryHelp(void);
static Error_t CmdWriteMemory(uint32_t argc, const uint32_t argv[]);
static void CmdWriteMemoryHelp(void);

static Error_t CmdGpioStatus(uint32_t argc, const uint32_t argv[]);
static Error_t CmdFwCfgTab(uint32_t argc, const uint32_t argv[]);
static void CmdFwCfgTabHelp(void);

static Error_t CmdGetBootMode(uint32_t argc, const uint32_t argv[]);
static Error_t CmdFwVerionInfo(uint32_t argc, const uint32_t argv[]);

static Error_t CmdDownloadSBL(uint32_t argc, const uint32_t argv[]);
static Error_t CmdSramScreen(uint32_t argc, const uint32_t argv[]);

static Error_t CmdXmodemTest(uint32_t argc, const uint32_t argv[]);

static Error_t CmdNandInfo(uint32_t argc, const uint32_t argv[]);
static Error_t CmdMedia_DirectAccess(uint32_t argc, const uint32_t argv[]);
static Error_t CmdNKillQuickIndex(uint32_t argc, const uint32_t argv[]);

#if CHK_FW_TYPE(FW_NORMAL)
// static Error_t CmdNandDiagnosis(uint32_t argc, const uint32_t argv[]);
static void MFG_JobWait(uint32_t jobCnt,tMF_RES_Hdr *resp1,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3);
static void MFG_ProcJobComplete(tMF_RES_Hdr *resp1,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3);
static void MFG_ScanDefect(tMF_RES_Hdr *resp1,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3);
// static Error_t CmdNandChipId(uint32_t argc, const uint32_t argv[]);
// static Error_t CmdFastScanDefectManualMode(uint32_t argc, const uint32_t argv[]);
// static Error_t CmdFastScanDefectSeqMode(uint32_t argc, const uint32_t argv[]);
static void Bad_Block_Check(FclTestCmd_t* pFclTestCmd,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3);
static void BadBlock_Check_Pre(FclTestCmd_t* pFclTestCmd);
static void BadBlock_Check_loop(FclTestCmd_t* pFclTestCmd,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3);
static void Media_Reset(FclTestCmd_t* pFclTestCmd);
static DsmTrackCompletionEntry_t* ReadTrkComplQueueX(uint32_t delayTimeUsec);

#endif
static Error_t CmdInitMi(uint32_t argc, const uint32_t argv[]);
static Error_t CmdProcessMi(uint32_t argc, const uint32_t argv[]);

static Error_t CmdUartSwitch(uint32_t argc, const uint32_t argv[]);
static void CmdUartSwitchHelp(void);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// For release, only available command
const tMON_CMD_TBL monCoreCmdList[] =
{
    /// For warm reboot and firmware or loader download.
    { 0x00, "Reboot",                         CmdReboot,                      0, NULL },                             // 00
    // { 0x01, "Save loader",                    CmdSaveLoader,                  0, NULL },                          // 01
    // { 0x02, "Save firmware",                  CmdSaveFirmware,                0, NULL },                          // 02
    // { 0x03, "Execute firmware",               CmdExecuteFirmware,             0, NULL },                          // 03
    { 0x04, "Download Ice Loader",            CmdDownloadIceLoader,           0, NULL },                             // 04
    // { 0x05, "Run firmware from 0x1B220000",   CmdExecuteFirmwareFromRam,      0, NULL },                             // 05
    { 0x05, "Test Xmoden",                    CmdXmodemTest,           0, NULL },                             // 04
    { 0x07, "Download Main firmware",         CmdDownloadFirmwareMain,        0, NULL },                             // 07

    // /// Serial flash operation commands.
    { 0x10, "Erase all",                      CmdEraseAllSflash,              0, NULL },                             // 10
    { 0x11, "Block erase",                    CmdBlockEraseSflash,            2, CmdBlockEraseSflashHelp },          // 11
    { 0x12, "Sector erase",                   CmdSectorEraseSflash,           2, CmdSectorEraseSflashHelp },         // 12
    { 0x13, "Read flash",                     CmdReadSerialflash,             2, CmdReadSerialflashHelp },           // 13
    { 0x14, "Write flash",                    CmdWriteSerialFlash,            4, CmdWriteSerialFlashHelp },          // 14
    { 0x15, "SPI initial",                    CmdInitSpi,                     0, NULL },                             // 15

    /// Read or write the register or DDR by hardware address.
    { 0x20, "Read memory",                    CmdReadMemory,                  3, CmdReadMemoryHelp },             // 0A
    { 0x21, "Write memory",                   CmdWriteMemory,                 4, CmdWriteMemoryHelp },            // 0B

    { 0x40, "Bootstrap/GPIO status",          CmdGpioStatus,                0, NULL },                        // 40
    { 0x41, "Firmware configuration",         CmdFwCfgTab,                  3, CmdFwCfgTabHelp },             // 41
    { 0x44, "Get Boot Mode",                  CmdGetBootMode,               0, NULL },

    { 0x50, "Download SBL",                   CmdDownloadSBL,               0, NULL },                        // 50
    { 0x55, "Sram Screening",                 CmdSramScreen,                3, NULL },                        // 55

    { 0x60, "Media Direct Access",            CmdMedia_DirectAccess,        0, NULL},
    { 0x61, "Dump Nand Info",                 CmdNandInfo,                  0, NULL},
#if 0
#if CHK_FW_TYPE(FW_NORMAL)
    { 0x62, "NAND Diognose",                  CmdNandDiagnosis,             3, NULL},                         //use to Dbg ,will remove after
    { 0x63, "NAND CHIP ID",                   CmdNandChipId,                3, NULL},                         //use to Dbg ,will remove after
    { 0x64, "Fast Scan Defect Manual Mode",   CmdFastScanDefectManualMode,  3, NULL},                     //use to Dbg ,will remove after
    { 0x65, "Fast Scan Defect Seq Mode",      CmdFastScanDefectSeqMode,     3, NULL},                     //use to Dbg ,will remove after
#endif
#endif
    { 0xCD, "Dump Fw Information",            CmdFwVerionInfo,              0, NULL},
    { 0xF4, "Kill QS",                        CmdNKillQuickIndex,           0, NULL},
    { 0x90, "Uart Log Switch",                CmdUartSwitch,                2, CmdUartSwitchHelp},
    /// EOT
    { 0xFF, "",                               NULL,                         0, NULL }                         // EOT
};

/// IceLoader command numbers.
const uint32_t cNumberOfCommands = (sizeof(monCoreCmdList) / sizeof(monCoreCmdList[0])) - 1;

uint8_t respBuffer1[MST_RESP_BUFFER_SIZE];
extern NfInfo_t gNfInfo;

static uint32_t* gMFGWriteBuffAddr = NULL;
static uint32_t* gMFGReadBuffAddr  = NULL;
static uint16_t  gWiringFailIdx;
static uint8_t   gEraseFailBmp[DEVICE_MAX_SUPPORT_CHANNEL][DEVICE_MAX_SUPPORT_CE][DEVICE_MAX_SUPPORT_LUN][DEVICE_MAX_SUPPORT_PLANE];
static uint8_t*  gScanBuffer = NULL;
static uint8_t*  gBadBlkBmp = NULL;
static uint32_t  gIBBTableOffest;
static uint8_t*  gTEST_SBL_DramBuffer ;
static uint8_t*  gBadBlkBmptest = NULL;
static Paa_t gFastPaaBuffer[DEVICE_MAX_SUPPORT_PLANE];
/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
static Error_t CmdGetBootMode(uint32_t argc, const uint32_t argv[])
{
      Error_t result = cEcNoError;
      GetBootMode();
      return result;
}

static Error_t CmdFwVerionInfo(uint32_t argc, const uint32_t argv[])
{
    Error_t result = cEcNoError;
    FirmwareInformation_t *pFwInfo;
    uint8_t idx;

    pFwInfo = FirmwareInformation_GetFirmwareInfoPtr();
    Debug_Log(cLogMonitor, cLogInfo,("\nFw information\n"));
    Debug_Log(cLogMonitor, cLogInfo,("  HdrID:0x%x Version:%d size:%d\n", pFwInfo->identifier, pFwInfo->version, pFwInfo->sizeInBytes));
    Debug_Log(cLogMonitor, cLogInfo,("  Rev: %s\n", pFwInfo->firmwareRevision));
    Debug_Log(cLogMonitor, cLogInfo,("  Svn: %s\n", pFwInfo->svnRevision));
    Debug_Log(cLogMonitor, cLogInfo,("  Mac: %s\n", pFwInfo->macAddress));
    for(idx = 0; idx < pFwInfo->numberOfParameters; idx++)
    {
        Debug_Log(cLogMonitor, cLogInfo,(" Type:%d Value:0x%x\n", pFwInfo->parameters[idx].type, pFwInfo->parameters[idx].value));
    }
    Debug_Log(cLogMonitor, cLogInfo,("  check sum: %d\n", pFwInfo->checkSum));

    return result;
}


static Error_t CmdNKillQuickIndex(uint32_t argc, const uint32_t argv[])
{
    Error_t error = cEcNoError;
    uint32_t retryCount = 3;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    error = HalSflash_EraseSector(deviceId, SFH_ADDR(QUICK_IDX), SFH_SECTOR_CNT(QUICK_IDX), retryCount, pSfDevices);
    return error;
}

static Error_t CmdNandInfo(uint32_t argc, const uint32_t argv[])
{
    smNfInfo = FirmwareConfig_GetNfinfoPtr();
    M_PRINTF("\n[NAND]\n");
    M_PRINTF("FragSize      %5u\n",    smNfInfo->sizeFrag);
    M_PRINTF("PageSize      %5u\n",    smNfInfo->sizePage);
    M_PRINTF("FullPageSize  %5u\n",    smNfInfo->sizeFullPage);
    M_PRINTF("bCell         %5u\n",    smNfInfo->bitsPerCell);

    M_PRINTF("\n           Num  Bit  Mask\n");
    M_PRINTF("Ch        %4d   %2d    %d\n", smNfInfo->numCh,            smNfInfo->bitsCh,            smNfInfo->maskCh);
    M_PRINTF("Ce        %4d   %2d    %d\n", smNfInfo->numCe,            smNfInfo->bitsCe,            smNfInfo->maskCe);
    M_PRINTF("Lun       %4d   %2d    %d\n", smNfInfo->numLun,           smNfInfo->bitsLun,           smNfInfo->maskLun);
    M_PRINTF("Plane     %4d   %2d    %d\n", smNfInfo->numPlane,         smNfInfo->bitsPlane,         smNfInfo->maskPlane);
    M_PRINTF("Bank      %4d   %2d    %d\n", smNfInfo->numBank,          smNfInfo->bitsBank,          smNfInfo->maskBank);
    M_PRINTF("Die       %4d   %2d\n",       smNfInfo->numDie,           smNfInfo->bitsDie);
    M_PRINTF("Page      %4d   %2d\n",       smNfInfo->numPage,          smNfInfo->bitsPage);
    M_PRINTF("Frag      %4d   %2d    %d\n", smNfInfo->numFrag,          smNfInfo->bitsFrag,          smNfInfo->maskFrag);
    M_PRINTF("PhyBlk    %4d   %2d\n",       smNfInfo->numBlockPhysical, smNfInfo->bitsBlocksPerLun);
    M_PRINTF("LogBlk    %4d\n",             smNfInfo->numBlockLogical);
    M_PRINTF("ProgUnit  %4d\n",             smNfInfo->numProgUnit);

    M_PRINTF("WL        %4d   %2d\n",       smNfInfo->numWl,            smNfInfo->bitsWlPerBlock);
    M_PRINTF("Layer     %4d\n",             smNfInfo->numLayer);
    M_PRINTF("WLPerLayer%4d\n",             smNfInfo->wlPerLayer);
    return cEcNoError;
}

#if 0
#if CHK_FW_TYPE(FW_NORMAL)
DRAM_CODE static Error_t CmdFastScanDefectManualMode(uint32_t argc, const uint32_t argv[]) //just for test ,will remove after
{
    Error_t result = cEcNoError;
    // MfCmdSts_t status = cMFCmd_Sucess; //rebase error
    uint32_t channel, ce, lun,idx;
    uint8_t* chipIdbuffer;
    uint16_t chipid_resp_offest;
    uint8_t DiagnosBmp = argv[0];
    ManualIoAddress_t nandAddr = {0};

    if ((DiagnosBmp > 9) || (argv[1] != 0x8) || (argv[2] != 0)) //inspect DiagnosBmp and other input is valid
    {
        // status = cMFCmd_InvalidCommand; //rebase error
        D_PRINTF("UnknownCommand\n");
    }
    else
    {
        D_PRINTF("CmdFastScanDefectManualMode START\n");
        for (channel = 0; channel < gNfInfo.numCh; channel++)
        {
            for (ce = 0; ce < gNfInfo.numCe; ce++)
            {
                for (lun = 0; lun < gNfInfo.numLun; lun++)
                {
                    nandAddr.channel = channel;
                    nandAddr.ce = ce;
                    nandAddr.lun = lun;
                    Pkg_Defective_BBCheck(&nandAddr, lun, 0);
                }
            }
        }
        D_PRINTF("CmdFastScanDefectManualMode DONE\n");
    }
    return result;
}

DRAM_CODE static Error_t CmdFastScanDefectSeqMode(uint32_t argc, const uint32_t argv[]) //just for test ,will remove after
{
    Error_t result = cEcNoError;
    // MfCmdSts_t status = cMFCmd_Sucess; //rebase error
    uint64_t interval;
    uint32_t channel, ce, lun,idx;
    uint8_t* chipIdbuffer;
    uint16_t chipid_resp_offest;
    uint8_t DiagnosBmp = argv[0];
    ManualIoAddress_t nandAddr = {0};
    FclTestCmd_t fcltestcmd;
    FclTestCmd_t *pScanIBBCmd;

    tMF_RES_Hdr *pResp1 = (tMF_RES_Hdr *)respBuffer1;
    tMF_RES_NAND_Diagnose *pResp2 = (tMF_RES_NAND_Diagnose *)&respBuffer1[8];
    gTEST_SBL_DramBuffer = (uint8_t*)DDR_AllocBuffer("RESPBUFFER", MBYTE, 8);
    MEM_CLR((void*)gTEST_SBL_DramBuffer,ALIGN_CEIL(MBYTE, 8));
    tMF_RES_IBB_Table * pResp3 = (tMF_RES_IBB_Table*)(gTEST_SBL_DramBuffer+sizeof(tMF_RES_Hdr)+sizeof(tMF_RES_NAND_Diagnose));
    gBadBlkBmp = (uint8_t*)DDR_AllocBuffer("gBadBlkBmp", sizeof(tSI_PAYLOAD_PURUPLBMP), 8);
    D_PRINTF("gBadBlkBmp address = %x \n",gBadBlkBmp);
    MEM_CLR((void*)gBadBlkBmp,ALIGN_CEIL(sizeof(tSI_PAYLOAD_PURUPLBMP),8));
    MEM_SET(gBadBlkBmp, 0xFF, sizeof(tSI_PAYLOAD_PURUPLBMP));

    gIBBTableOffest = 0;
    MEM_CLR(pResp1, MST_RESP_BUFFER_SIZE);

    if ((DiagnosBmp > 9) || (argv[1] != 0x8) || (argv[2] != 0)) //inspect DiagnosBmp and other input is valid
    {
        // status = cMFCmd_InvalidCommand; //rebase error
        D_PRINTF("UnknownCommand\n");
    }
    else
    {
        D_PRINTF("CmdFastScanDefectSeqMode START\n");
        pScanIBBCmd = &fcltestcmd;
        TimerTick_t lastTick_1 = HalTimer_ReadGlobalTimerTick();
        Bad_Block_Check(pScanIBBCmd,pResp2,pResp3);
        interval = HalTimer_GetElapsedTimeMsec(lastTick_1);
        D_PRINTF("\nFAST IBB Test time = %d%d\n", U64_TO_U32_H(interval), U64_TO_U32_L(interval));
        D_PRINTF("CmdFastScanDefectSeqMode DONE\n");
    }
    return result;
}
/**
 *  Monitor command handler - Cmd Nand Diagnosis
 *
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values
 *  @return   error code
**/
DRAM_CODE static Error_t CmdNandDiagnosis(uint32_t argc, const uint32_t argv[]) //just for test ,will remove after
{
    Error_t result = cEcNoError;
    MfCmdSts111_t status = cMFCmd1_Sucess; //rebase error
    tMF_RES_Hdr *pResp1 = (tMF_RES_Hdr *)respBuffer1;
    tMF_RES_NAND_Diagnose *pResp2 = (tMF_RES_NAND_Diagnose *)&respBuffer1[8];

    DsmTrackCompletionEntry_t *pCompletion = NULL;
    DsmCqAdminDataEntry_t *pAdminData = NULL;
    FclTestCmd_t testCmd;
    uint32_t sqPendingDwCnt, wl, pattern, mediaBufAddr, dest, chipIdBufIdx, DumpchipIdBufIdx;
    uint16_t die,page, errbit, goodblk, block;
    uint16_t paaIdx, rid, ch, cacheIdx;
    uint64_t interval;

    uint8_t NandId[192] = {0};
    uint8_t NandIdTblOffest = 6; //NAND ID have 6byte
    uint8_t channel, ce, lun, plane, ReadIDidx, auCount;
    uint8_t DiagnosBmp = argv[0];
    bool ReadNandIdFail = FALSE;
    bool WiringInspectFail;
    FclCmd_t *pReadIdCmd;
    FclCmd_t *pReadChipIdCmd;
    Paa_t readPaa,writePaa, erasePaa, chipIdPaa;

    FioJob_t *pJob = NULL;

    uint32_t wBuffer = NULL;
    uint32_t rBuffer = NULL;
    uint8_t chipBuffer = NULL;


    gTEST_SBL_DramBuffer = (uint8_t*)DDR_AllocBuffer("RESPBUFFER", MBYTE, 8);
    MEM_CLR((void*)gTEST_SBL_DramBuffer,ALIGN_CEIL(MBYTE, 8));
    tMF_RES_IBB_Table * pResp3 = (tMF_RES_IBB_Table*)(gTEST_SBL_DramBuffer+sizeof(tMF_RES_Hdr)+sizeof(tMF_RES_NAND_Diagnose));

    gIBBTableOffest = 0;

    D_PRINTF("\n");

    MEM_CLR(pResp1, MST_RESP_BUFFER_SIZE);
    if ((DiagnosBmp > 9) || (argv[1] != 0x8) || (argv[2] != 0)) //inspect DiagnosBmp and other input is valid
    {
        status = cMFCmd1_InvalidCommand; //rebase error
        D_PRINTF("UnknownCommand\n");
    }
    else
    {
        gWiringFailIdx = 0;
        D_PRINTF("Input diagnisBmp = %x\n", DiagnosBmp);
        gBadBlkBmp = (uint8_t*)DDR_AllocBuffer("gBadBlkBmp", sizeof(tSI_PAYLOAD_PURUPLBMP), 8);
        D_PRINTF("gBadBlkBmp address = %x \n",gBadBlkBmp);
        MEM_CLR((void*)gBadBlkBmp,ALIGN_CEIL(sizeof(tSI_PAYLOAD_PURUPLBMP),8));
        MEM_SET(gBadBlkBmp, 0xFF, sizeof(tSI_PAYLOAD_PURUPLBMP));

        gBadBlkBmptest = (uint8_t*)DDR_AllocBuffer("BadBlkBmp", sizeof(tSI_PAYLOAD_PURUPLBMP), 8);
        D_PRINTF("gBadBlkBmptest address = %x \n",gBadBlkBmptest);
        MEM_CLR((void*)gBadBlkBmptest,ALIGN_CEIL(sizeof(tSI_PAYLOAD_PURUPLBMP),8));

        if (DiagnosBmp & BIT(NAND_DIAGNOSE_NANDID)) //implement read NAND ID
        {
            TimerTick_t lastTick_0 = HalTimer_ReadGlobalTimerTick();
            pReadIdCmd = Fcl_GetFclCmd();
            if (pReadIdCmd == NULL)
            {
                status = cMFCmd1_CanNotExecuteCommand; //rebase error
                ReadNandIdFail = TRUE;
            }
            else
            {
                ReadIDidx = 0;
                for (channel = 0; channel < gNfInfo.numCh; channel++)
                {
                    for (ce = 0; ce < gNfInfo.numCe; ce++)
                    {
                        pReadIdCmd->pMediaCtx->u.l2p.fields.channel = channel;
                        pReadIdCmd->pMediaCtx->u.l2p.fields.ce = ce;
                        pReadIdCmd->pMediaCtx->auCount = MAX_NAND_ID_READ_CNT;
                        pReadIdCmd->genericData[0] = 0x00; //Read ID address

                        pReadIdCmd->nandOp = cReadId;
                        sqPendingDwCnt = HandleNandPkgOperation(pReadIdCmd->nandOp, pReadIdCmd);
                        HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
                        if (!sqPendingDwCnt)
                        {
                            Debug_Log(cLogMediaNandCh, cLogInfo, ("Submit Read ID Command Fail!\n"));
                            status = cMFCmd1_CanNotExecuteCommand; //rebase error
                            ReadNandIdFail = TRUE;
                        }

                        pCompletion = ReadTrkComplQueue(50000);
                        if (pCompletion != NULL)
                        {
                            if ((pCompletion->field.TRK_STATUS == cDsmTrackSuccess) && (pCompletion->field.TRACK_ID == pReadIdCmd->attributes.bits.trackId))
                            {
                                pAdminData = ReadAdminComplQueue(50000);
                                MEM_COPY((void *)&NandId[ReadIDidx], (void *)pAdminData->field.ADMIN_DATA, sizeof(NandId[0]) * NandIdTblOffest);
                            }
                            else
                            {
                                status = cMFCmd1_CanNotExecuteCommand; //rebase error
                                ReadNandIdFail = TRUE;
                            }
                        }
                        D_PRINTF("NandId[%d] = %x %x %x %x %x %x \n", ReadIDidx, NandId[ReadIDidx], NandId[ReadIDidx + 1], NandId[ReadIDidx + 2], NandId[ReadIDidx + 3], NandId[ReadIDidx + 4], NandId[ReadIDidx + 5]);
                        if ((NandId[ReadIDidx] != gNfInfo.id[0]) || (NandId[ReadIDidx + 1] != gNfInfo.id[1]) || (NandId[ReadIDidx + 2] != gNfInfo.id[2]) || (NandId[ReadIDidx + 3] != gNfInfo.id[3]) || (NandId[ReadIDidx + 4] != gNfInfo.id[4]) || (NandId[ReadIDidx + 5] != gNfInfo.id[5]))
                        {
                            D_PRINTF("NandId miscompare!\n");
                        }
                        ReadIDidx += NandIdTblOffest;
                    }
                }
                Fcl_ReleaseFclCmd(pReadIdCmd);
            }
            interval = HalTimer_GetElapsedTimeMsec(lastTick_0);
            D_PRINTF("\nNAND ID time = %d%d\n", U64_TO_U32_H(interval), U64_TO_U32_L(interval));
        }

        if (DiagnosBmp & BIT(NAND_DIAGNOSE_WIRINGINSPECT)) // implement Wiring inspection
        {
            TimerTick_t lastTick_1 = HalTimer_ReadGlobalTimerTick();
            if (gMFGWriteBuffAddr == NULL)
            {
                gMFGWriteBuffAddr = (uint32_t *)DDR_AllocBuffer("gMFGWriteBuffAddr", 1 * MBYTE, 8);
                MEM_CLR(gMFGWriteBuffAddr ,ALIGN_CEIL(1 * MBYTE, 8));
                if (gMFGWriteBuffAddr == NULL)
                {
                    D_PRINTF("  [NAND diagnose] MEM_Alloc FAIL!\n");
                    result = cEcError;
                    return result;
                }
                MEM_CLR(gMFGWriteBuffAddr ,ALIGN_CEIL(1 * MBYTE, 8));
                wBuffer = (uint32_t)gMFGWriteBuffAddr;
            }
            else
            {
                HalCpu_DelayMsec(10);
                wBuffer = (uint32_t)gMFGWriteBuffAddr;
            }

            if (gMFGReadBuffAddr == NULL)
            {
                gMFGReadBuffAddr = (uint32_t *)DDR_AllocBuffer("gMFGReadBuffAddr", 1 * MBYTE, 8);
                MEM_CLR(gMFGReadBuffAddr ,ALIGN_CEIL(1 * MBYTE, 8));
                if (gMFGReadBuffAddr == NULL)
                {
                    D_PRINTF("  [NAND diagnose] MEM_Alloc FAIL!\n");
                    result = cEcError;
                    return result;
                }
                MEM_CLR(gMFGReadBuffAddr ,ALIGN_CEIL(1 * MBYTE, 8));
                rBuffer = (uint32_t)gMFGReadBuffAddr;
            }
            else
            {
                HalCpu_DelayMsec(10);
                rBuffer = (uint32_t)gMFGReadBuffAddr;
            }


            uint32_t eraseCnt = 0;
            MEM_CLR(gEraseFailBmp, sizeof(gEraseFailBmp));
            goodblk = 0;
            D_PRINTF("//////////////////////////Erase///////////////////////////////////////\n");
            for (plane = 0; plane < gNfInfo.numPlane; plane++)
            {
                for (lun = 0; lun < gNfInfo.numLun; lun++)
                {
                    for (ce = 0; ce < gNfInfo.numCe; ce++)
                    {
                        for (channel = 0; channel < gNfInfo.numCh; channel++)
                        {
                            pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
                            FIO_JobInit(pJob);
                            pJob->reqHdr.op = cReqMediaEraseSlc;
                            pJob->reqHdr.cpuId = (_CLUSTER_ * 4 + _CORE_);
                            pJob->reqHdr.die = LEH_TO_DIE(lun, ce, channel);
                            pJob->sq.flag |= FIO_F_NANDDBG;
                            // pJob->sq.plCnt = 1; //rebase error
                            pJob->sq.paaCnt = 1;
                            erasePaa.all = 0;
                            erasePaa.b.ch = channel;
                            erasePaa.b.ce = ce;
                            erasePaa.b.lun = lun;
                            erasePaa.b.plane = plane;
                            erasePaa.b.block = 0;

                            pJob->reqHdr.rid = (erasePaa.b.ch * gNfInfo.numCe * gNfInfo.numLun) + (erasePaa.b.ce * gNfInfo.numLun) + erasePaa.b.lun;
                            pJob->sq.paaAddr = (uint32_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)];

                            gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)].all = erasePaa.all;
                            Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
                        }
                    }
                    MFG_JobWait(FIO_MAX_JOB_NUM,pResp1, pResp2,pResp3);
                }
            }



            D_PRINTF("\n\n");
            MFG_JobWait(FIO_MAX_JOB_NUM,pResp1, pResp2,pResp3);
            D_PRINTF("gNfInfo.numWl = %d\n",gNfInfo.numWl);
            D_PRINTF("//////////////////////////Write///////////////////////////////////////\n");
            for (lun = 0; lun < gNfInfo.numLun; lun++)
            {
                for (wl = 0; wl < gNfInfo.numWl; wl++)
                {
                    for (plane = 0; plane < gNfInfo.numPlane; plane++)
                    {
                        for (ce = 0; ce < gNfInfo.numCe; ce++)
                        {
                            for (channel = 0; channel < gNfInfo.numCh; channel++)
                            {
                                if (!(gEraseFailBmp[channel][ce][lun][plane] == 1))
                                {
                                    pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
                                    FIO_JobInit(pJob);
                                    pJob->reqHdr.op = cReqMediaWriteSlc;
                                    pJob->sq.flag  |= FIO_F_NANDDBG;
                                    pJob->reqHdr.cpuId = (_CLUSTER_ * 4 + _CORE_);
                                    pJob->sq.paaCnt = NAND_AUS_PER_PAGE;
                                    pJob->reqHdr.auFmt = cMediaAuFmtE2e4KB;
                                    pJob->reqHdr.die = LEH_TO_DIE(lun, ce, channel);

                                    writePaa.all = 0;
                                    writePaa.b.ch = channel;
                                    writePaa.b.ce = ce;
                                    writePaa.b.lun = lun;
                                    writePaa.b.plane = plane;
                                    writePaa.b.block = 0;
                                    writePaa.b.page = wl;

                                    pJob->reqHdr.rid = (writePaa.b.ch * gNfInfo.numCe * gNfInfo.numLun) + (writePaa.b.ce * gNfInfo.numLun) + writePaa.b.lun;
                                    pJob->sq.paaAddr = (uint32_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)];
                                    //D_PRINTF("reqHdr ID[%d]. rid[%d]\n", pJob->reqHdr.rid, FIO_GET_BUF_IDX(pJob->reqHdr.rid));
                                    gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)].all = writePaa.all;

                                    dest = wBuffer;
                                    pJob->sq.bufAddr = (dest >> SSD_ADDR_SHIFT);
                                    Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
                                }
                            }
                        }
                        MFG_JobWait(FIO_MAX_JOB_NUM,pResp1, pResp2,pResp3);
                    }
                }
                MFG_JobWait(FIO_MAX_JOB_NUM, pResp1,pResp2,pResp3);
            }

            MFG_JobWait(FIO_MAX_JOB_NUM,pResp1, pResp2,pResp3);

            for (uint8_t temp = 0; temp < 4; temp++)
            {
                D_PRINTF("%x\n", pResp2->BadChipBmp[3][temp]);
            }
            D_PRINTF("\n\n");

            uint8_t Maxerrbit;

            D_PRINTF("///////////////////////////ECC SCAN///////////////////////////////////\n");
            // MEM_CLR((void *)smDbgBuf.eccScanTbl, (gNfInfo.numDie * gNfInfo.numPlane * gNfInfo.numPage * gNfInfo.numFrag * HW_MAX_SUPPORTED_CWS_PER_AU * sizeof(uint16_t)));

            for(page = 0; page < gNfInfo.numWl; page++)
            {
                for (plane = 0; plane < gNfInfo.numPlane; plane++)
                {
                    for (lun = 0; lun < gNfInfo.numLun; lun++)
                    {
                        for (ce = 0; ce < gNfInfo.numCe; ce++)
                        {
                           for (channel = 0; channel < gNfInfo.numCh; channel++)
                           {
                               if (!(gEraseFailBmp[channel][ce][lun][plane] == 1))
                               {
                                    pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
                                    FIO_JobInit(pJob);
                                    pJob->reqHdr.op = cReqMediaReadSlc;
                                    pJob->reqHdr.cpuId = (_CLUSTER_ * 4 + _CORE_);
                                    pJob->sq.paaCnt = NAND_AUS_PER_PAGE;
                                    pJob->sq.flag |= (FIO_F_ECCSCAN|FIO_F_NANDDBG);
                                    pJob->reqHdr.auFmt = cMediaAuFmtE2e4KB;
                                    pJob->reqHdr.readFlowCtrl = cXferFwll;
                                    pJob->reqHdr.die = LEH_TO_DIE(lun, ce, channel);

                                    readPaa.all = 0;
                                    readPaa.b.ch = channel;
                                    readPaa.b.ce = ce;
                                    readPaa.b.lun = lun;
                                    readPaa.b.plane = plane;
                                    readPaa.b.block = 0;
                                    readPaa.b.page = page;

                                    pJob->reqHdr.rid = (readPaa.b.ch * gNfInfo.numCe * gNfInfo.numLun) + (readPaa.b.ce * gNfInfo.numLun) + readPaa.b.lun;
                                    //pJob->sq.paaAddr = (uint32_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)];
                                    //D_PRINTF("reqHdr ID[%d]. rid[%d]\n", pJob->reqHdr.rid, FIO_GET_BUF_IDX(pJob->reqHdr.rid));

                                    //gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)].all = readPaa.all;
                                    pJob->sq.paaAddr = readPaa.all;
                                    dest = rBuffer;
                                    pJob->sq.bufAddr = (dest >> SSD_ADDR_SHIFT);
                                    Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);

                               }
                           }
                        }
                    }
                    MFG_JobWait(FIO_MAX_JOB_NUM,pResp1, pResp2,pResp3);
                }
            }
            MFG_JobWait(FIO_MAX_JOB_NUM,pResp1, pResp2,pResp3);

            for (channel = 0; channel < gNfInfo.numCh; channel++)
            {
                for (ce = 0; ce < gNfInfo.numCe; ce++)
                {
                    for (lun = 0; lun < gNfInfo.numLun; lun++)
                    {
                        Maxerrbit = 0;
                        for (plane = 0; plane < gNfInfo.numPlane; plane++)
                        {
                            if (!(gEraseFailBmp[channel][ce][lun][plane] == 1))
                            {
                                D_PRINTF("///////////////////////////DUMP ECC ///////////////////////////////////\n");
                                D_PRINTF("[ECC ] PAA[CH%1d|CE%1d|LN%1d|PN|%1d|BK0x%3X]", channel, ce, lun, plane, readPaa.b.block);

                                for (page = 0; page < NAND_PAGES_PER_BLOCK; page++)
                                {
                                    if (!(page % 3))
                                        D_PRINTF("\n");

                                    D_PRINTF("(%03X)", page);
                                    for (uint8_t idx = 0; idx < NAND_AUS_PER_PAGE; idx++)
                                    {
                                        errbit = smDbgBuf.eccScanTbl[(LEH_TO_DIE(lun,ce,channel) * gNfInfo.numPlane * gNfInfo.numPage * gNfInfo.numFrag * HW_MAX_SUPPORTED_CWS_PER_AU) + page * NAND_PLANES * NAND_AUS_PER_PAGE * HW_MAX_SUPPORTED_CWS_PER_AU + idx];
                                        if (errbit >= Maxerrbit)
                                            Maxerrbit = errbit;
                                        if (errbit == 0xE00)
                                            D_PRINTF("\033[7;31m%03X\033[m ", errbit);
                                        else if (errbit == 0xF00)
                                            D_PRINTF("\033[7;31m%03X\033[m ", errbit);
                                        else
                                            D_PRINTF("%03X ", errbit);

                                        if (page == 0)
                                        {
                                            pResp2->TotalBitErrorPerPage += errbit;
                                        }
                                    }
                                }
                                D_PRINTF("\n");
                                D_PRINTF(" Current die's Blk MaxErrorBit per 4Kbit = (%03X)\n", Maxerrbit);
                                MEM_CLR((void *)smMstBuf.eccScanTbl, (NAND_PLANES * NAND_PAGES_PER_BLOCK * NAND_AUS_PER_PAGE * HW_MAX_SUPPORTED_CWS_PER_AU * sizeof(uint16_t)));
                                if (Maxerrbit >= pResp2->MaxBitErrorPer4KB[channel][ce][lun])
                                    pResp2->MaxBitErrorPer4KB[channel][ce][lun] = Maxerrbit;
                                goodblk++;
                            }
                        }
                    }
                }
            }
            interval = HalTimer_GetElapsedTimeMsec(lastTick_1);
            D_PRINTF("\nWiring Test time = %d%d\n", U64_TO_U32_H(interval), U64_TO_U32_L(interval));
            D_PRINTF("BadChipBmp = \n");
            for (uint8_t channel = 0; channel < 16; channel++)
            {
                for (uint8_t temp = 0; temp < 4; temp++)
                {
                    D_PRINTF("%x\n", pResp2->BadChipBmp[channel][temp]);
                }
                D_PRINTF("\n\n");
            }
            D_PRINTF("goodblk = %d\n", goodblk);
        }

        if (DiagnosBmp & BIT(NAND_DIAGNOSE_IBBSCAN))
        {
            uint16_t temp = 0;
            FclTestCmd_t fcltestcmd;
            FclTestCmd_t *pScanIBBCmd;
            TimerTick_t lastTick_2 = HalTimer_ReadGlobalTimerTick();
            pScanIBBCmd = &fcltestcmd;
            Bad_Block_Check(pScanIBBCmd,pResp2,pResp3);
            interval = HalTimer_GetElapsedTimeMsec(lastTick_2);
            D_PRINTF("\nFAST IBB Test time = %d%d\n", U64_TO_U32_H(interval), U64_TO_U32_L(interval));
            D_PRINTF("gBadBlkBmp = \n");
            for (uint16_t i = 0; i < 1024 ; i++)
            {
                if(i%16==0)D_PRINTF("\n");
                if(i%16==0)D_PRINTF("0x%xh : ",i);
                D_PRINTF("%2x  ",*(gBadBlkBmp+i));
            }
            for(die = 0;die < gNfInfo.numDie;die++)
            {
                for(plane = 0;plane < gNfInfo.numPlane;plane++)
                {
                    D_PRINTF("Die | %d Plane | %d,IBB = %d \n",die,plane,pResp2->IBBperPl[die][plane]);
                }
            }
            for (channel = 0; channel < gNfInfo.numCh; channel++)
            {
                for (ce = 0; ce < gNfInfo.numCe; ce++)
                {
                    for (lun = 0; lun < gNfInfo.numLun; lun++)
                    {
                        for (plane = 0; plane < gNfInfo.numPlane; plane++)
                        {
                            for (block = 0; block < gNfInfo.numBlockLogical; block++)
                            {

                                if (!(MFG_CHK_PU_RU_PL_VALID(LEH_TO_DIE(lun, ce, channel), block, plane)))
                                {
                                    temp++;
                                }
                            }
                            D_PRINTF("ch|%d , ce|%d , lun|%d , plane|%d  SBB = %d\n",channel,ce,lun,plane,temp);
                            temp = 0;

                        }
                    }
                }
            }
            MFG_JobWait(FIO_MAX_JOB_NUM, pResp1,pResp2,pResp3);
            interval = HalTimer_GetElapsedTimeMsec(lastTick_2);
            D_PRINTF("Scan IBB ALL time = %d%d\n", U64_TO_U32_H(interval), U64_TO_U32_L(interval));
        }
    }

    // pResp1->status = status; //rebase error
    //pResp1->subStatus = 0;
    pResp1->length = sizeof(tMF_RES_Hdr) + sizeof(tMF_RES_NAND_Diagnose) + (gIBBTableOffest*sizeof(IBBEntry_t));

    // if (status != cMFCmd_Sucess) //rebase error
    // {
    //     if ((DiagnosBmp & BIT(0)) && (ReadNandIdFail == TRUE))
    //     {
    //         pResp2->diagnosBmp += BIT(0);
    //     }
    // }



    D_PRINTF("\n");


    D_PRINTF("Output diagnisBmp = %x\n", pResp2->diagnosBmp);
    D_PRINTF("TotalBitErrorPerPage = %d\n", pResp2->TotalBitErrorPerPage);

    return result;
}

DRAM_CODE static void MFG_JobWait(uint32_t jobCnt,tMF_RES_Hdr *resp1,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3)
{
    uint32_t timeout = 0;

//#if (_MEDIA_ == MEDIA_NAND)
    // D_PRINTF("SyInJobWait issue.Done.WaitCnt|%x.%x.%x\n", gFioJobInfo->jobIssueCnt, gFioJobInfo->jobDoneCnt, gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT]);
    while ((gFioJobInfo->jobIssueCnt != gFioJobInfo->jobDoneCnt) || (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT]))
    {
        // if((gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT]))
        // {
        //     D_PRINTF("issue.Done.WaitCnt|%x.%x.%x\n", gFioJobInfo->jobIssueCnt, gFioJobInfo->jobDoneCnt, gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT]);
        // }
        if (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT] > 0)
        {
            Media_ProcessJob();
        }

        Fcl_HandleIoCmdCompletion();

        if (gFioJobInfo->jobCnt[FIO_JOB_POOL_DONE])
        {
            MFG_ProcJobComplete(resp1,resp2,resp3);
        }

        if (gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] >= jobCnt)
        {
            break;
        }
    }
//#endif
    // D_PRINTF("WAIT COMP issue.Done.WaitCnt|%x.%x.%x\n", gFioJobInfo->jobIssueCnt, gFioJobInfo->jobDoneCnt, gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT]);
}

DRAM_CODE static void MFG_ProcJobComplete(tMF_RES_Hdr *resp1,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3)
{
    FioJob_t   *pJob;
    Paa_t paaDone;
    MsgReqCq_t Msg ;
    pJob = Fio_PopJob(FIO_JOB_POOL_DONE);
    if ((pJob->reqHdr.status & FIO_ERR_HANDLE_MASK) && ((pJob->reqHdr.op == cReqMediaEraseSlc)||(pJob->reqHdr.op == cReqMediaWriteSlc)||(pJob->reqHdr.op == cReqMediaReadSlc)))
    {
        paaDone.all = gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)].all;
        resp1->status = cMFCmd1_NandBadWiring;
        RECORD_BAD_CHIP_BMP(paaDone.b.ch,paaDone.b.ce,paaDone.b.lun);
        resp2->diagnosBmp |= BIT(NAND_DIAGNOSE_WIRINGINSPECT);

        if (pJob->reqHdr.op == cReqMediaEraseSlc)
        {
            resp2->WiringFailEntry[gWiringFailIdx].ErrType = WIRINGINSPECT_ERASE_FAIL;
            gEraseFailBmp[paaDone.b.ch][paaDone.b.ce][paaDone.b.lun][paaDone.b.plane] = 1;
        }
        else if (pJob->reqHdr.op == cReqMediaWriteSlc)
        {
            resp2->WiringFailEntry[gWiringFailIdx].ErrType = WIRINGINSPECT_PROGRAM_FAIL;
        }
        else if (pJob->reqHdr.op == cReqMediaReadSlc)
        {
            resp2->WiringFailEntry[gWiringFailIdx].ErrType = WIRINGINSPECT_READ_FAIL;
        }
        resp2->WiringFailEntry[gWiringFailIdx].Channel      = paaDone.b.ch;
        resp2->WiringFailEntry[gWiringFailIdx].Ce           = paaDone.b.ce;
        resp2->WiringFailEntry[gWiringFailIdx].Lun          = paaDone.b.lun;
        resp2->WiringFailEntry[gWiringFailIdx].Block        = paaDone.b.plane;
        gWiringFailIdx++;
    }
    else if ((pJob->reqHdr.status & FIO_ERR_HANDLE_MASK) && (pJob->reqHdr.op ==cReqMediaErase) && (gIBBTableOffest < IBB_ENTRY_LOG_SIZE)) //IBB
    {
        MEM_COPY((uint8_t*)(&(Msg.error)), (uint8_t*)(&(pJob->error)) , sizeof(Error_t));
        // paaDone.all = gFioPaaBuf[MFG_GET_BUF_IDX(pJob->reqHdr.rid)].all;
        paaDone.b.ch = DIE_TO_CH(pJob->reqHdr.die);
        paaDone.b.ce = DIE_TO_CE(pJob->reqHdr.die);
        paaDone.b.lun = DIE_TO_LN(pJob->reqHdr.die);
        paaDone.b.block = pJob->sq.paaL.ru;
        resp2->diagnosBmp |= BIT(NAND_DIAGNOSE_IBBSCAN);
        for(uint8_t i = 0;i < gNfInfo.numPlane;i++)
        {
            if ((Msg.error & BIT(i)))
            {
                // D_PRINTF("[  E  ] ch = %x , ce = %x , lun = %x, plane = %x , block = %x  \n",paaDone.b.ch,paaDone.b.ce,paaDone.b.lun,i,paaDone.b.block);
                RECORD_IBB_ENTRY(paaDone.b.ch,paaDone.b.ce,paaDone.b.lun,i,paaDone.b.block,IBB_ERASE_FAIL);
                // resp3->IBBEntry[gIBBTableOffest].Ch_Ce_lun   = paaDone.b.ch << 4 | paaDone.b.ce << 2 | paaDone.b.lun;
                // resp3->IBBEntry[gIBBTableOffest].Plane_Block = paaDone.b.block << 2 | i;
                // resp3->IBBEntry[gIBBTableOffest].ErrType     = IBB_ERASE_FAIL;
                resp2->IBBperPl[MFG_IBB_DIE_MAPPING(paaDone.b.lun, paaDone.b.ce, paaDone.b.ch)][i]++;
                // gIBBTableOffest++;
                MFG_CLR_PU_RU_PL_BMP(LEH_TO_DIE(paaDone.b.lun, paaDone.b.ce, paaDone.b.ch),paaDone.b.block,i);
            }
        }
    }
    Fio_PushJob(FIO_JOB_POOL_FREE, pJob);
}

/**
 *  Monitor command handler - Cmd Nand Diagnosis
 *
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values
 *  @return   error code
**/
DRAM_CODE static Error_t CmdNandChipId(uint32_t argc, const uint32_t argv[]) //just for test ,will remove after
{
    Error_t result = cEcNoError;
    // MfCmdSts_t status = cMFCmd_Sucess; //rebase error
    uint32_t channel, ce, lun,idx;
    uint8_t* chipIdbuffer;
    uint16_t chipid_resp_offest;
    uint8_t DiagnosBmp = argv[0];
    ManualIoAddress_t nandAddr = {0};
    chipIdbuffer = (uint8_t *)DDR_AllocBuffer("Chip Id Buffer", CHIP_ID_LOG_SIZE, 8);
    MEM_CLR(chipIdbuffer, ALIGN_CEIL(CHIP_ID_LOG_SIZE,8));

    if ((DiagnosBmp > 9) || (argv[1] != 0x8) || (argv[2] != 0)) //inspect DiagnosBmp and other input is valid
    {
        // status = cMFCmd_InvalidCommand; //rebase error
        D_PRINTF("UnknownCommand\n");
    }
    else
    {
        chipid_resp_offest = 0;
        for (channel = 0; channel < gNfInfo.numCh; channel++)
        {
            for (ce = 0; ce < gNfInfo.numCe; ce++)
            {
                for (lun = 0; lun < gNfInfo.numLun; lun++)
                {
                    MEM_CLR(chipIdbuffer, CHIP_ID_LOG_SIZE);
                    nandAddr.channel= channel;
                    nandAddr.ce= ce;
                    nandAddr.lun= lun;
                    D_PRINTF("Channel | %d , Ce | %d , Lun | %d\n",nandAddr.channel,nandAddr.ce,nandAddr.lun);

                    if(Pkg_UROM_Read_ChipID(&nandAddr,chipIdbuffer)!=cEcNoError)
                        // status = cMFCmd_NandChipIdReadError; //rebase error

                    chipid_resp_offest = (channel * DEVICE_MAX_SUPPORT_CE * DEVICE_MAX_SUPPORT_LUN + ce * DEVICE_MAX_SUPPORT_LUN + lun) * NAND_CHIP_ID;



                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO1_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO2_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO3_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO4_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO5_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO6_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO7_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO8_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO9_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO10_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO11_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO12_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+LOT_NO13_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+WAF_NO1_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+WAF_NO2_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+XADD_MAP1_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+XADD_MAP2_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+YADD_MAP1_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+YADD_MAP2_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PARAM_VER1_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PARAM_VER2_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PARAM_VER3_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PARAM_VER4_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER1_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER2_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER3_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER4_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER5_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER6_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER7_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER8_OFFEST);
                    // pResp2->Nand_Chip_ID[chipid_resp_offest++] = *(chipIdbuffer+PROG_VER9_OFFEST);
                }

            }

        }
    }


    return result;
}

DRAM_CODE static void MFG_ScanDefect(tMF_RES_Hdr *resp1,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3)
{
    uint32_t block, page, paaIdx, buffPg;
    uint8_t die,ch, ce, lun, plane, frag, issueCnt;
    FioJob_t *pJob = NULL;
    MAFPba4B_t paaAddr;
    gScanBuffer = (uint8_t *)DDR_AllocBuffer("ScanDefect ReadBuffer", sizeof(uint16_t) * MBYTE, 8);
    uint16_t* BlkRepeatBuff = (uint16_t*)DDR_AllocBuffer("BlkRepeatBuff",gNfInfo.numDie * gNfInfo.numPlane * sizeof(uint16_t), 8);

    MEM_CLR(gScanBuffer,ALIGN_CEIL(sizeof(uint16_t) * MBYTE, 8));
    MEM_CLR(BlkRepeatBuff,ALIGN_CEIL(gNfInfo.numDie * gNfInfo.numPlane * sizeof(uint16_t), 8));

    // lastTick_3 = HalTimer_ReadGlobalTimerTick();
    for (block = 0; block < gNfInfo.numBlockLogical; block++)
    {
        for (page = 0; page < gNfInfo.numPage; page += (gNfInfo.numPage - 1))
        {
            for (plane = 0; plane < gNfInfo.numPlane; plane++)
            {
                for (lun = 0; lun < gNfInfo.numLun; lun++)
                {
                    for (ce = 0; ce < gNfInfo.numCe; ce++)
                    {
                        for (ch = 0; ch < gNfInfo.numCh; ch++)
                        {
                            if (MFG_CHK_PU_RU_PL_VALID(LEH_TO_DIE(lun, ce, ch),block,plane) && ( *(BlkRepeatBuff+(LEH_TO_DIE(lun, ce, ch)*gNfInfo.numPlane + plane)) != block))
                            {
                                pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
                                FIO_JobInit(pJob);
                                pJob->reqHdr.rid = (ch * gNfInfo.numCe * gNfInfo.numLun) + (ce * gNfInfo.numLun) + lun;
                                paaIdx = FIO_GET_BUF_IDX(pJob->reqHdr.rid);
                                // for (frag = 0; frag < 4; frag++)
                                // {
                                //     gFioPaaBuf[paaIdx].all = 0;
                                //     gFioPaaBuf[paaIdx].b.plane = plane;
                                //     gFioPaaBuf[paaIdx].b.block = block;
                                //     gFioPaaBuf[paaIdx].b.page = page;
                                //     gFioPaaBuf[paaIdx].b.frag = frag;
                                //     gFioPaaBuf[paaIdx].b.ch = ch;
                                //     gFioPaaBuf[paaIdx].b.ce = ce;
                                //     gFioPaaBuf[paaIdx].b.lun = lun;

                                //     paaIdx++;
                                // }

                                paaAddr.b.wl           = page / gNfInfo.bitsPerCell;
                                paaAddr.b.plane        = plane;
                                paaAddr.b.block        = block;
                                paaAddr.b.ch           = ch;
                                paaAddr.b.clst         = 0;
                                paaAddr.b.pageType     = page % gNfInfo.bitsPerCell;
                                paaAddr.b.ce           = ce;
                                paaAddr.b.lun          = lun;
                                pJob->sq.paaAddr     = paaAddr.all32;
                                // D_PRINTF("paaAddr.wl = %d \n",paaAddr.wl);
                                // D_PRINTF("paaAddr.plane = %d \n",paaAddr.plane);
                                // D_PRINTF("paaAddr.block = %d \n",paaAddr.block);
                                // D_PRINTF("paaAddr.ch = %d \n",paaAddr.ch);
                                // D_PRINTF("paaAddr.clst = %d \n",paaAddr.clst);
                                // D_PRINTF("paaAddr.pageType = %d \n",paaAddr.pageType);
                                // D_PRINTF("paaAddr.ce = %d \n",paaAddr.ce);
                                // D_PRINTF("paaAddr.lun = %d \n",paaAddr.lun);
                                // D_PRINTF("[aaaaaa]paaAddr.all32 = %x\n",paaAddr.all32);
                                pJob->reqHdr.op = cReqMediaScanDefect;
                                pJob->reqHdr.cpuId = (_CLUSTER_ * 4 + _CORE_);
                                pJob->reqHdr.die = LEH_TO_DIE(lun, ce, ch);
                                // pJob->sq.flag = FIO_F_NANDDBG;
                                // pJob->rsvd[0] |= BIT(2);
                                // pJob->issueAuCnt = 4;
                                pJob->reqHdr.auFmt = cMediaAuFmtLong;
                                pJob->reqHdr.readFlowCtrl = cXferFwll;
                                pJob->sq.paaCnt = 4;
                                issueCnt = (lun * gNfInfo.numCe * gNfInfo.numCh) + (ce * gNfInfo.numCh) + ch;
                                // pJob->sq.paaAddr = (uint32_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pJob->reqHdr.rid)];
                                pJob->sq.bufAddr = (((uint32_t)gScanBuffer) + (issueCnt * gNfInfo.sizeFullPage)) >> SSD_ADDR_SHIFT;
                                //D_PRINTF("ce = %d , ch = %d,issueCnt = %d , bufAddr = %x\n",ce,ch,(((uint32_t)gScanBuffer) + (issueCnt * gNfInfo.sizeFullPage)));
                                // a = gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE];
                                // D_PRINTF("a = %d\n",a);
                                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
                                Media_ProcessJob();

                            }

                        }
                    }
                }

                MFG_JobWait(FIO_MAX_JOB_NUM, resp1,resp2,resp3);

                /////////////////Record IBB/////////////////////////
                for (lun = 0; lun < gNfInfo.numLun; lun++)
                {
                    for (ce = 0; ce < gNfInfo.numCe; ce++)
                    {
                        for (ch = 0; ch < gNfInfo.numCh; ch++)
                        {
                            if(MFG_CHK_PU_RU_PL_VALID(LEH_TO_DIE(lun, ce, ch),block,plane))
                            {
                                buffPg = ((lun * gNfInfo.numCe * gNfInfo.numCh) + (ce * gNfInfo.numCh) + ch)*gNfInfo.sizeFullPage;
                                if ((*(BlkRepeatBuff+(LEH_TO_DIE(lun, ce, ch)*gNfInfo.numPlane + plane)) != block) && ((gScanBuffer[buffPg] != 0XFF) || (gScanBuffer[buffPg + gNfInfo.sizePage] != 0XFF)))
                                {
                                    *(BlkRepeatBuff+(LEH_TO_DIE(lun, ce, ch)*gNfInfo.numPlane + plane)) = block;
                                    resp2->IBBperPl[MFG_IBB_DIE_MAPPING(lun, ce, ch)][plane]++;
                                    if((gIBBTableOffest < IBB_ENTRY_LOG_SIZE))
                                    {
                                        resp3->IBBEntry[gIBBTableOffest].Ch_Ce_lun   = ch << 4 | ce << 2 | lun;
                                        resp3->IBBEntry[gIBBTableOffest].Plane_Block = block << 2 | plane;
                                        resp3->IBBEntry[gIBBTableOffest].ErrType     = IBB_READ_DATA_NOT_FF;
                                        gIBBTableOffest++;
                                    }
                                    MFG_CLR_PU_RU_PL_BMP(LEH_TO_DIE(lun, ce, ch),block,plane);
                                }
                            }
                        }
                    }
                }
            }
            // MFG_JobWait(FIO_MAX_JOB_NUM, resp1,resp2,resp3);
        }
    }

    // interval = HalTimer_GetElapsedTimeUsec(lastTick_3);
    // D_PRINTF(" 333time = %d%d\n", U64_TO_U32_H(interval), U64_TO_U32_L(interval));
    MFG_JobWait(FIO_MAX_JOB_NUM, resp1,resp2,resp3);
}

DRAM_CODE static void Bad_Block_Check(FclTestCmd_t* pFclTestCmd,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3)
{
    DsmNotiEntry_t* pError;
    uint32_t ch, ce, lun, status,temp = 0;
    uint32_t Rstcmd = 0xFF, block,plane = 0;
    uint32_t rowaddress = 0x00;
    uint16_t coladdress = 0x00;

    Media_Reset(pFclTestCmd);
    for (lun = 0; lun < gNfInfo.numLun;lun++)
    {
        for (ce = 0;ce < gNfInfo.numCe;ce++)
        {
            for (ch = 0;ch < gNfInfo.numCh;ch++)
            {
                pFclTestCmd->field.channel = ch;
                pFclTestCmd->field.ce = ce;
                pFclTestCmd->field.lun = lun;
                pFclTestCmd->field.block = 0;
                pFclTestCmd->field.plane = plane;
                BadBlock_Check_Pre(pFclTestCmd);
                BadBlock_Check_loop(pFclTestCmd,resp2,resp3);
            }
        }
    }
    Media_Reset(pFclTestCmd);
    for (ch = 0; ch < gNfInfo.numCh; ch++)
    {
        for (ce = 0; ce < gNfInfo.numCe; ce++)
        {
            for (lun = 0; lun < gNfInfo.numLun; lun++)
            {
                for (plane = 0; plane < gNfInfo.numPlane; plane++)
                {
                    for (block = 0; block < gNfInfo.numBlockLogical; block++)
                    {

                        if (!(MFG_CHK_PU_RU_PL_VALID(LEH_TO_DIE(lun, ce, ch), block, plane)))
                        {
                            temp++;
                        }
                    }
                    D_PRINTF("ch|%d , ce|%d , lun|%d , plane|%d  FBB = %d\n",ch,ce,lun,plane,temp);
                    temp = 0;

                }
            }
        }
    }
}
DRAM_CODE static void BadBlock_Check_Pre(FclTestCmd_t* pFclTestCmd)
{
    FclCmd_t* pFclCmd = NULL;
    uint32_t coreId = HalCpu_GetCoreId();
    DsmTrackCompletionEntry_t* pCompletion = NULL;
    uint32_t sqPendingDwCnt = 0;
    pFclCmd = Fcl_GetFclCmd();

    pFclCmd->pCmpHandler = NULL;
    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;
    pFclCmd->attributes.bits.nandCmdMode = 0;
    pFclCmd->pMediaCtx->planeCount = 1;
    pFclCmd->pMediaCtx->debugPrintDisable = 1;

    pFclCmd->pMediaCtx->ioOpCode = cErase;
    pFclCmd->pMediaCtx->auCount = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)pFclTestCmd->field.channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce = (uint8_t)pFclTestCmd->field.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun = (uint8_t)pFclTestCmd->field.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.block = pFclTestCmd->field.block;
    pFclCmd->pMediaCtx->u.l2p.fields.page   = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.plane  = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.offset = 0;
    pFclCmd->pMediaCtx->pBuffer = 0;
    pFclCmd->pMediaCtx->status = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtLong;

    pFclCmd->nandOp = cBadBlock_Check_Pre;
    sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    pFclCmd = Fcl_WaitCompletion();
    Fcl_ReleaseFclCmd(pFclCmd);
}

DRAM_CODE static void BadBlock_Check_loop(FclTestCmd_t* pFclTestCmd,tMF_RES_NAND_Diagnose *resp2,tMF_RES_IBB_Table *resp3)
{
    uint32_t ch, ce, lun, plane, block,status;


    uint32_t coreId = HalCpu_GetCoreId();
    uint32_t sqPendingDwCnt = 0;
    uint32_t auCnt;
    bool bSinglePlane;
    sqPendingDwCnt = 0;
    for (block = 0; block < gNfInfo.numBlockLogical;block++)
    {
        FclCmd_t* pFclCmd = NULL;
        pFclCmd = Fcl_GetFclCmd();

        pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;
        pFclCmd->attributes.bits.nandCmdMode = 0;
        pFclCmd->pMediaCtx->debugPrintDisable = 1;
        pFclCmd->pMediaCtx->ioOpCode = cErase;
        pFclCmd->pMediaCtx->auCount = 0;
        pFclCmd->pMediaCtx->u.l2p.fields.channel = (uint8_t)pFclTestCmd->field.channel;
        pFclCmd->pMediaCtx->u.l2p.fields.ce = (uint8_t)pFclTestCmd->field.ce;
        pFclCmd->pMediaCtx->u.l2p.fields.lun = (uint8_t)pFclTestCmd->field.lun;
        pFclCmd->pMediaCtx->u.l2p.fields.plane = pFclTestCmd->field.plane;
        pFclCmd->pMediaCtx->u.l2p.fields.offset = 0;
        pFclCmd->pMediaCtx->pBuffer = 0;
        pFclCmd->pMediaCtx->status = cIoStatePass;
        pFclCmd->pMediaCtx->flowCtrl = cXferFwll;
        pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtNormal;
        pFclCmd->nandOp = cBadBlock_Check;

        sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
        HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
        pFclCmd = Fcl_WaitCompletion();
        status = pFclCmd->hwErrorContent->field.dw2to5.nfidSttMsg.nandSttFail.NAND_STT;

        if (status != 0)
        {
           D_PRINTF("CH : %d CE : %d LUN : %d BLK : %d Status : %2x \n ", pFclTestCmd->field.channel,  pFclTestCmd->field.ce,  pFclTestCmd->field.lun,  block, status);
           for (uint8_t pln = 0; pln < gNfInfo.numPlane; pln++)
           {
                if (GET_BIT(status, pln + READ_STATUS_71h_PLANE_BASE))
                {
                    resp2->IBBperPl[MFG_IBB_DIE_MAPPING(pFclTestCmd->field.lun, pFclTestCmd->field.ce, pFclTestCmd->field.channel)][pln]++;
                    if ((gIBBTableOffest < IBB_ENTRY_LOG_SIZE))
                    {
                        RECORD_IBB_ENTRY(pFclTestCmd->field.channel,pFclTestCmd->field.ce,pFclTestCmd->field.lun,pln,block,IBB_READ_DATA_NOT_FF);
                    }
                    MFG_CLR_PU_RU_PL_BMP(LEH_TO_DIE(pFclTestCmd->field.lun, pFclTestCmd->field.ce, pFclTestCmd->field.channel),block,pln);
                }
           }


        //    if (GET_BIT(status, 1)) //case plane 0
        //    {
        //         resp2->IBBperPl[MFG_IBB_DIE_MAPPING(pFclTestCmd->field.lun, pFclTestCmd->field.ce, pFclTestCmd->field.channel)][0]++;
        //         if ((gIBBTableOffest < IBB_ENTRY_LOG_SIZE))
        //         {
        //             RECORD_IBB_ENTRY(pFclTestCmd->field.channel,pFclTestCmd->field.ce,pFclTestCmd->field.lun,0,block,IBB_READ_DATA_NOT_FF);
        //             // resp3->IBBEntry[gIBBTableOffest].Ch_Ce_lun   = pFclTestCmd->field.channel << 4 | pFclTestCmd->field.ce << 2 | pFclTestCmd->field.lun;
        //             // resp3->IBBEntry[gIBBTableOffest].Plane_Block = block << 2 | 0;
        //             // resp3->IBBEntry[gIBBTableOffest].ErrType     = IBB_READ_DATA_NOT_FF;
        //             // gIBBTableOffest++;
        //         }
        //         MFG_CLR_PU_RU_PL_BMP(LEH_TO_DIE(pFclTestCmd->field.lun, pFclTestCmd->field.ce, pFclTestCmd->field.channel),block,0);
        //    }
        //    if (GET_BIT(status, 2)) //case plane 1
        //    {
        //         resp2->IBBperPl[MFG_IBB_DIE_MAPPING(pFclTestCmd->field.lun, pFclTestCmd->field.ce, pFclTestCmd->field.channel)][1]++;
        //         if ((gIBBTableOffest < IBB_ENTRY_LOG_SIZE))
        //         {
        //             RECORD_IBB_ENTRY(pFclTestCmd->field.channel,pFclTestCmd->field.ce,pFclTestCmd->field.lun,1,block,IBB_READ_DATA_NOT_FF);
        //             // resp3->IBBEntry[gIBBTableOffest].Ch_Ce_lun   = pFclTestCmd->field.channel << 4 | pFclTestCmd->field.ce << 2 | pFclTestCmd->field.lun;
        //             // resp3->IBBEntry[gIBBTableOffest].Plane_Block = block << 2 | 1;
        //             // resp3->IBBEntry[gIBBTableOffest].ErrType     = IBB_READ_DATA_NOT_FF;
        //             // gIBBTableOffest++;
        //         }
        //         MFG_CLR_PU_RU_PL_BMP(LEH_TO_DIE(pFclTestCmd->field.lun, pFclTestCmd->field.ce, pFclTestCmd->field.channel),block,1);
        //    }
           pFclCmd->hwErrorContent->field.dw2to5.nfidSttMsg.nandSttFail.NAND_STT = 0;
        }
       Fcl_ReleaseFclCmd(pFclCmd);
    }
}

DRAM_CODE static void Media_Reset(FclTestCmd_t* pFclTestCmd)
{
    FclCmd_t* pFclCmd = NULL;
    uint32_t coreId = HalCpu_GetCoreId();
    uint32_t sqPendingDwCnt = 0;

    //D_PRINTF("block %d\n", pFclTestCmd->field.block);

    pFclCmd = Fcl_GetFclCmd();
    pFclCmd->pMediaCtx->xlcMode = cNonSlcMode;
    pFclCmd->attributes.bits.nandCmdMode = 0;
    pFclCmd->pMediaCtx->planeCount = 1;
    pFclCmd->pMediaCtx->ioOpCode = cErase;
    pFclCmd->pMediaCtx->auCount = 0;
    pFclCmd->pMediaCtx->u.l2p.fields.channel = pFclTestCmd->field.channel;
    pFclCmd->pMediaCtx->u.l2p.fields.ce = pFclTestCmd->field.ce;
    pFclCmd->pMediaCtx->u.l2p.fields.lun = pFclTestCmd->field.lun;
    pFclCmd->pMediaCtx->u.l2p.fields.plane = pFclTestCmd->field.plane;
    pFclCmd->pMediaCtx->u.l2p.fields.offset = 0;
    pFclCmd->pMediaCtx->pBuffer = 0;
    pFclCmd->pMediaCtx->status = cIoStatePass;
    pFclCmd->pMediaCtx->flowCtrl = cXferFwll;
    pFclCmd->pMediaCtx->dataFormat = cMediaAuFmtNormal;
    pFclCmd->pMediaCtx->u.l2p.fields.block = pFclTestCmd->field.block;

    pFclCmd->nandOp = cReset;
    sqPendingDwCnt += HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);

    HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
    pFclCmd = Fcl_WaitCompletion();

    Fcl_ReleaseFclCmd(pFclCmd);
}

DRAM_CODE static DsmTrackCompletionEntry_t* ReadTrkComplQueueX(uint32_t delayTimeUsec)
{
    DsmTrackCompletionEntry_t *pCompletion;
    TimerTick_t lastTick;

    lastTick = HalTimer_ReadGlobalTimerTick();

    do
    {
        pCompletion = (DsmTrackCompletionEntry_t*)HalDsm_PopCqEntryUsePhaseBit(gFclDsmQueueMgr.cqPacks[0].pTrkCmplQueue, sizeof(DsmTrackCompletionEntry_t) / 4);
        if (pCompletion != NULL)
        {
            HalDsm_UpdateCqRdPtr(gFclDsmQueueMgr.cqPacks[0].pTrkCmplQueue, sizeof(DsmTrackCompletionEntry_t) / 4);
            return pCompletion;
        }

        if (HalTimer_GetElapsedTimeUsec(lastTick) >= delayTimeUsec)
        {
            break;
        }

    } while (TRUE);

    return NULL;
}
#endif
#endif

static Error_t CmdMedia_DirectAccess(uint32_t argc, const uint32_t argv[])
{
    // MsgMon_t msg;
    #if (_MEDIA_==MEDIA_NAND)
    FclTestCmd_t pCmd;
    uint32_t auFormatIdx = 0;
    uint32_t mediaBufAddr = NULL;
    Error_t error = cEcNoError;

    // MEM_CLR((void*)&msg, sizeof(msg));
    // MSG_SET_HEADER(msg, 0, cIpcOpcMediaDirectAccess, 0, 0);

    /// mda OP CH CE LUN PL BLK WL PAGE AUOFFSET ATTR
    /// OP       => 0:read, 1:write, 2:erase
    /// AUOFFSET => start AU
    /// WL       =>
    /// PAGE     => 0:lower, 1:meddle, 2:Upper
    /// ATTR     => 1:SLC, 0:TLC
    /// Ex: Read ch0 ce0 lun0 pl0 blk0 wl0 page AU0 in SLC mode
    ///    mda 0 0 0 0 0 0 0 0 1

    pCmd.field.cmd =           argc > 0 ? argv[0] : 0;       // Command
    pCmd.field.channel =       argc > 1 ? argv[1] : 0;       // channel
    pCmd.field.ce =            argc > 2 ? argv[2] : 0;       // ce
    pCmd.field.lun =           argc > 3 ? argv[3] : 0;       // lun
    pCmd.field.plane =         argc > 4 ? argv[4] : 0;       // plane
    pCmd.field.block =         argc > 5 ? argv[5] : 0;       // block1
    pCmd.field.wl =            argc > 6 ? argv[6] : 0;       // WL
    pCmd.field.subPage =       argc > 7 ? argv[7] : 0;       // subPage
    pCmd.field.startOffset =   argc > 8 ? argv[8] : 0;       // start offset
    pCmd.field.attribute.dw =  argc > 9 ? argv[9] : 0;       // option: cNonSlcMode

    pCmd.field.planes =        GET_PLANE_FROM_CMD(pCmd.field.cmd);
    pCmd.field.xferCnt =       NAND_AUS_PER_PAGE - pCmd.field.startOffset;  // read transfer unit
    pCmd.field.bufferAddress = NULL;  // buffer address

    // R/W BLK force parameter to 0
    if (GET_GP_FROM_CMD(pCmd.field.cmd))
    {
        pCmd.field.wl          = 0;
        pCmd.field.subPage     = 0;
        pCmd.field.startOffset = 0;
    }

    // HostProtocol_SendIpcMonMsg(CPU_FUNC_MEDIA_MAIN, (void*)&msg, sizeof(msg));
    D_PRINTF("MDA_S: cmd[%2Xh] pls[%d] ch[%d] ce[%d] lun[%d] pl[%d] block[%4Xh] wl[%d] subPage[%d] offset[%d] slc[%d]\n",
           pCmd.field.cmd, pCmd.field.planes, pCmd.field.channel, pCmd.field.ce, pCmd.field.lun, pCmd.field.plane,
           pCmd.field.block, pCmd.field.wl, pCmd.field.subPage, pCmd.field.startOffset, pCmd.field.attribute.dw);

    MediaTest_ProcessFclTestCmd(&pCmd);
    #endif
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Monitor command handler - reboot.

    @param[in]  argc        argument count
    @param[in]  argv        argument values

    @return     Error_t     error code
**/
//-----------------------------------------------------------------------------
static Error_t CmdReboot(uint32_t argc, const uint32_t argv[])
{
    Debug_Log(cLogMonitor, cLogInfo,("\nReboot now\n"));
    HalTimer_DelayMsec(100);   /// Wait for log out.

    HalCpu_Reboot();

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Monitor command handler - download and start the main fw.

    @param[in]  argc          argument count
    @param[in]  argv          argument values

    @return     Error_t       error code
**/
//-----------------------------------------------------------------------------
static Error_t CmdDownloadIceLoader(uint32_t argc, const uint32_t argv[])
{
    Error_t error = cEcNoError;
    uint32_t imageSize;
    uint8_t  *pFwBuffer = NULL;
    DfwActFlag_t  fwActFlag = {0};

    fwActFlag.b.allUpdate   = ENABLE;
    fwActFlag.b.nandProgram = DISABLE;
    fwActFlag.b.forceUpdate = ENABLE;
    fwActFlag.b.download    = ENABLE;
    fwActFlag.b.bootNewFw   = ENABLE;
    fwActFlag.b.fwSignCheck = DISABLE;
    /// Allocate the buffer to store the SBL image.
    pFwBuffer   = (uint8_t*) HW_IDS_ADDR;
    /// Receiving firmware by Uart.
    error = Xmodem_Receive(pFwBuffer, 0, &imageSize);
    if (error == cEcNoError)
    {
        #if ((_FWSIGN_ == FWSIGN_AES) || (_FWSIGN_ == FWSIGN_RSA3))
        DfwModule_t pModule = {"IceLoader", 9,   TIM_UNIQUEID_ICE,     0, SFH_ADDR(LOADER), SFH_SECTOR_CNT(LOADER) / 2, FirmwareImage_UpdateLoader_RSA3};
        error = FirmwareImage_UpdateLoader_RSA3(pFwBuffer, &fwActFlag, &pModule, NULL);
        #elif (_FWSIGN_ == FWSIGN_NONE)
        DfwModule_t pModule = {"IceLoader", 9,   TIM_UNIQUEID_ICE,     0, SFH_ADDR(LOADER), SFH_SECTOR_CNT(LOADER) / 2, FirmwareImage_UpdateLoader};
        #endif
        error = FirmwareImage_UpdateLoader(pFwBuffer, &fwActFlag, &pModule, NULL);
        if(error)
        {
            D_PRINTF("Error|%x\n", error);
        }
    }

    return error;
}

static Error_t CmdXmodemTest(uint32_t argc, const uint32_t argv[])
{
    Error_t error = cEcNoError;
    uint8_t  index;
    uint32_t imageSize, version, retryCount = 3;
    uint32_t address, numberOfBytes, numberOfSectors;
    uint8_t           **pBuffer;
    uint8_t           *pFwBuffer = NULL;
    TimHeader_t       *OlderTimHdr    = NULL;
    TimHeader_t       *TimHeader      = NULL;
    TimLoadImage_t    *BootLoadHeader = NULL;
    TimHashImage_t    *BootHashHeader = NULL;
    TimCoreControl_t  *BootCtrlHeader = NULL;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    /// Allocate the buffer to store the SBL image.
    pFwBuffer   = (uint8_t*) HW_IDS_ADDR;
    OlderTimHdr = (TimHeader_t*) (HW_IDS_ADDR + ((SFH_SECTOR_CNT(LOADER) / 2) * SFLASH_SIZE_SECTOR));
    address     = SFH_ADDR(LOADER);

    pBuffer     = &pFwBuffer;
    Debug_Log(cLogMonitor, cLogInfo,("In| 0x%x, 0x%x!\n", *pBuffer, pFwBuffer));

    for(index = 0;index < 128; index++)
    {
        pFwBuffer[index] = index;
    }
    Debug_DumpMemU8((uint32_t)pFwBuffer, 134);

    error = XmodemCRC_Send(pFwBuffer, 128);
    Debug_Log(cLogMonitor, cLogInfo,("CalCrc| 0x%x\n", CalcCrc16(pFwBuffer, 128)));


    Debug_Log(cLogMonitor, cLogInfo,("Test Done!\n"));

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief  Monitor command handler - download and start the SBL.

    @param[in]  argc          argument count
    @param[in]  argv          argument values

    @return     Error_t       error code
**/
//-----------------------------------------------------------------------------
static Error_t CmdDownloadSBL(uint32_t argc, const uint32_t argv[])
{
    Error_t error = cEcNoError;
    uint32_t imageSize;
    uint8_t  *pFwBuffer = NULL;
    DfwActFlag_t  fwActFlag = {0};

    fwActFlag.b.allUpdate   = ENABLE;
    fwActFlag.b.nandProgram = DISABLE;
    fwActFlag.b.forceUpdate = ENABLE;
    fwActFlag.b.download    = ENABLE;
    fwActFlag.b.bootNewFw   = ENABLE;
    fwActFlag.b.fwSignCheck = DISABLE;
    /// Allocate the buffer to store the SBL image.
    pFwBuffer   = (uint8_t*) HW_IDS_ADDR;
    /// Receiving firmware by Uart.
    error = Xmodem_Receive(pFwBuffer, 0, &imageSize);
    if (error == cEcNoError)
    {
        DfwModule_t pModule = {"SBL",       3,   TIM_UNIQUEID_SBL,     0, SFH_ADDR(SBL)   , SFH_SECTOR_CNT(SBL) / 2,    FirmwareImage_UpdateLoader};

        error = FirmwareImage_UpdateLoader(pFwBuffer, &fwActFlag, &pModule, NULL);
        if(error)
        {
            D_PRINTF("Error|%x\n", error);
        }
    }

    return error;
}


static Error_t CmdSramScreen(uint32_t argc, const uint32_t argv[])
{
    Error_t error = cEcNoError;
    uint32_t pattern, sAddr, eAddr, tmpAddr;

    sAddr   = argv[0];
    eAddr   = argv[1];
    pattern = argv[2];
    Debug_Log(cLogMonitor, cLogInfo,("Sram Test 0x%08x...0x%08x Pattern: 0x%08x!\n", sAddr, eAddr, pattern));

    // Fill Pattern
    tmpAddr = sAddr;
    while(tmpAddr < eAddr)
    {
        Mrvl_MemCopyU32((void*)tmpAddr, (void*)&pattern, sizeof(uint32_t));
        tmpAddr += sizeof(uint32_t);
    }
    // Check Pattern
    tmpAddr = sAddr;
    while(tmpAddr < eAddr)
    {
        if(MEM_CMP((void*)tmpAddr, (void*)&pattern, sizeof(uint32_t)))
        {
            Debug_Log(cLogMonitor, cLogInfo,("Sram Test 0x%08x Pattern: 0x%08x != 0x%08x!\n", tmpAddr, *((uint32_t*)tmpAddr), pattern));
            error = cEcError;
            break;
        }
        tmpAddr += sizeof(uint32_t);
    }
    return error;
}
//-----------------------------------------------------------------------------
/**
    @brief  Monitor command handler - download and start the main fw.

    @param[in]  argc          argument count
    @param[in]  argv          argument values

    @return     Error_t       error code
**/
//-----------------------------------------------------------------------------
static Error_t CmdDownloadFirmwareMain(uint32_t argc, const uint32_t argv[])
{
    Error_t       error;
    uint8_t*      pBuffer = NULL;
    uint32_t      imageSize;
    DfwActFlag_t  fwActFlag;

    /// Allocate the buffer to store the firmware image.
    // pBuffer = (uint8_t*) HW_DDR_R8DWFW_ADDR;
    pBuffer = (uint8_t*) HW_DDR_R8OTFDATA_ADDR;
    // MEM_CLR(pBuffer, HW_DDR_OTFDATA_SIZE);

    fwActFlag.b.slot        = DFW_NVME_SLOT1;
    fwActFlag.b.nandProgram = DISABLE;
    fwActFlag.b.forceUpdate = ENABLE;
    fwActFlag.b.download    = ENABLE;
    fwActFlag.b.bootNewFw   = ENABLE;
    fwActFlag.b.fwSignCheck = ENABLE;
    fwActFlag.b.allUpdate   = ENABLE;

    /// Receiving firmware by Uart.
    error = Xmodem_Receive(pBuffer, 0, &imageSize);

    D_PRINTF("Image Size|%X , Dram address:%X\n", imageSize, pBuffer);
    if (error == cEcNoError)
    {
        error = FirmwareImage_Download(pBuffer, imageSize, &fwActFlag, NULL);
    }

    // DebugDump Erase
    HalSflash_EraseSector(cSfDeviceIndex0, SFH_ADDR(MINIDUMP), SFH_SECTOR_CNT(MINIDUMP), 3, SerailFlash_GetDeviceTable());
    DebugDump_InfoClear();
    Debug_Log(cLogDebugDump, cLogInfo, ("[MD] Erase Finish\n"));

    if (error != cEcNoError)
    {
        D_PRINTF("[HMOD] Fail|%X o_O\n", error);
    }
    else
    {
        D_PRINTF("[LDFW] Pass ^_^\n");
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief  Monitor command handler - start the main fimware from IDS or DDR memory.

    @param[in]  argc          argument count
    @param[in]  argv          argument values

    @return     Error_t       error code
**/
//-----------------------------------------------------------------------------
static Error_t CmdExecuteFirmwareFromRam(uint32_t argc, const uint32_t argv[])
{
    uint8_t* pFwImageBuf = NULL;
    BootRomHeader_t* pBootHdr = NULL;

    /// Pointer to the firmware image buffer.
    pFwImageBuf = (uint8_t*) 0x1B220000;

    /// Get the firmware header.
    pBootHdr = (BootRomHeader_t*) pFwImageBuf;
    if (pBootHdr->imageType == cFirmwareImage_Main)
    {
        bool succes = FirmwareImage_UnpackFirmware(pFwImageBuf, cInitBootCold);
        if (succes)
        {
            /// Start executing the firmware
            Debug_Log(cLogMonitor, cLogInfo,("\nStart firmware at 0x%X\n", pBootHdr->pExecutionAddr));
            pBootHdr->pExecutionAddr();
        }
    }
    else
    {
        Debug_Log(cLogMonitor, cLogInfo,("Fail: image is not a main image!\n"));
    }

    return cEcNoError;
}

/**
 *  Monitor command handler - erase all serial flash memory data.
 *
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values
 *  @return   error code
**/
static Error_t CmdEraseAllSflash(uint32_t argc, const uint32_t argv[])
{
    Error_t error;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    uint32_t retryCount = 3, addr, size, count;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t NorAddr[] = {SFH_LOADER_BYTE,          SFH_SBL_BYTE,                  SFH_FCL_BYTE,          SFH_FW_BYTE,
                          SFH_HWINFO_BYTE,          /*SFH_DRAMINFO_BYTE,*/         SFH_OVERRIDR_BYTE,     /*SFH_JOURNAL_BYTE,*/
                          SFH_REMAP_BYTE,           SFH_QUICK_IDX_BYTE,            SFH_CRC_BYTE,          /*SFH_HEADER_BYTE*/
                        //   SFH_MPINFO_BYTE,          SFH_PLTCNT_BYTE,               SFH_PLIST1_BYTE,       SFH_PLIST2_BYTE,
                        //   SFH_DEVICEPROPERTY_BYTE,  SFH_DEVICEPROPERTYBACKUP_BYTE, SFH_SP_BYTE,           SFH_LF_BYTE,
                          SFH_PLPINFO_BYTE,         SFH_MINIDUMP_BYTE,             SFH_MINIDUMPINFO_BYTE, SFH_WORKLOADLOG_BYTE,
                          SFH_WORKLOADLOGPREV_BYTE, /*SFH_EOLLOOP_BYTE,*/          /*SFH_HDM_BYTE,*/          SFH_TRACE_BYTE,
                          SFH_PLPMRK0_BYTE,          SFH_PLPEXD_BYTE};

    //aging data : SFH_PLTCNT_BYTE , SFH_PLIST1_BYTE , SFH_PLIST2_BYTE , SFH_EOLLOOP_BYTE , SFH_LF_BYTE
    uint32_t NorByteCount[] = {SFH_LOADER_COUNT,          SFH_SBL_COUNT,                  SFH_FCL_COUNT,          SFH_FW_COUNT,
                               SFH_HWINFO_COUNT,          /*SFH_DRAMINFO_COUNT,*/         SFH_OVERRIDR_COUNT,     /*SFH_JOURNAL_COUNT,*/
                               SFH_REMAP_COUNT,           SFH_QUICK_IDX_COUNT,            SFH_CRC_COUNT,          /*SFH_HEADER_COUNT*/
                            //    SFH_MPINFO_COUNT,          SFH_PLTCNT_COUNT,               SFH_PLIST1_COUNT,       SFH_PLIST2_COUNT,
                            //    SFH_DEVICEPROPERTY_COUNT,  SFH_DEVICEPROPERTYBACKUP_COUNT, SFH_SP_COUNT,           SFH_LF_COUNT,
                               SFH_PLPINFO_COUNT,         SFH_MINIDUMP_COUNT,             SFH_MINIDUMPINFO_COUNT, SFH_WORKLOADLOG_COUNT,
                               SFH_WORKLOADLOGPREV_COUNT, /*SFH_EOLLOOP_COUNT,*/          /*SFH_HDM_COUNT,*/         SFH_TRACE_COUNT,
                               SFH_PLPMRK0_COUNT,          SFH_PLPEXD_COUNT};

    if(argc == 1 && argv[0] == 0xf)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("Erase NOR , please waiting...\n"));
        for(uint32_t index = 0;index < (sizeof(NorAddr) / sizeof(uint32_t));index++)
        {
            // Debug_Log(cLogMonitor, cLogInfo, ("index:%d start...\n", index));
            addr = NorAddr[index];
            size = NorByteCount[index];

            if(((addr % BLOCK_SIZE_64K) == 0) && ((size % BLOCK_SIZE_64K) == 0) && (size >= BLOCK_SIZE_64K))
            {
                count = size / BLOCK_SIZE_64K;
                error = HalSflash_Erase64KBlock(deviceId, addr, count, retryCount, cWaitForCompletion, pSfDevices);
            }
            else if(((addr % BLOCK_SIZE_32K) == 0) && ((size % BLOCK_SIZE_32K) == 0) && (size >= BLOCK_SIZE_32K))
            {
                count = size / BLOCK_SIZE_32K;
                error = HalSflash_Erase32KBlock(deviceId, addr, count, retryCount, cWaitForCompletion, pSfDevices);
            }
            else
            {
                error = HalSflash_EraseSector(deviceId, addr, size, retryCount, pSfDevices);
            }

            // Debug_Log(cLogMonitor, cLogInfo, ("index:%d end , error = %x\n", index, error));
            // if (error != cEcNoError)
            // {
            //     Debug_Log(cLogMonitor, cLogInfo, ("CmdEraseAllSflash failed (%X)\n", error));
            //     break;
            // }
        }
    }
    else
    {
        Debug_Log(cLogMonitor, cLogInfo, ("Erase all of NOR , please waiting...\n"));
        error = HalSflash_EraseChip(deviceId, retryCount, pSfDevices, CHIP_ERASE_TIMEOUT_US);

        if (error == cEcNoError)
        {
            Debug_Log(cLogMonitor, cLogInfo, ("CmdEraseAllSflash success\n"));
        }
        else
        {
            Debug_Log(cLogMonitor, cLogInfo, ("CmdEraseAllSflash failed (%X)\n", error));
        }
    }
    return cEcNoError;
}

/**
 *  Monitor command handler - erase a 64k block in serial flash.
 *
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values
 *  @return   error code
**/
static Error_t CmdBlockEraseSflash(uint32_t argc, const uint32_t argv[])
{
    uint32_t retryCount = 3;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t  error = cEcNoError;

    error = HalSflash_Erase64KBlock(deviceId, argv[0], argv[1], retryCount, cWaitForCompletion, pSfDevices);
    Debug_Log(cLogMonitor, cLogInfo, ("CmdBlockEraseSflash: error=%X\n", error));

    return error;
}

/**
 *  Monitor command handler help - erase a 64k block in serial flash.
 *
 *  @return   nothing
**/
static void CmdBlockEraseSflashHelp(void)
{
    Debug_Log(cLogMonitor, cLogInfo,("Erase flash params: [0]Block address [1]Block count\n"));
}

/**
 *  Monitor command handler - erase 4K-sectors in serial flash.
 *
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values
 *  @return   error code
**/
static Error_t CmdSectorEraseSflash(uint32_t argc, const uint32_t argv[])
{
    uint32_t retryCount = 3;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t  error = cEcNoError;

    error = HalSflash_EraseSector(deviceId, argv[0], argv[1], retryCount, pSfDevices);
    Debug_Log(cLogMonitor, cLogInfo, ("CmdSectorEraseSflash: error=%X\n", error));

    return error;
}

/**
 *  Monitor command handler help - erase 4K-sectors in serial flash.
 *
 *  @return   nothing
**/
static void CmdSectorEraseSflashHelp(void)
{
    Debug_Log(cLogMonitor, cLogInfo,("Erase flash params: [0]Sector address [1]Sector count\n"));
}

/**
 *  Monitor command handler - read data from serial flash.
 *
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values
 *  @return   error code
**/
static Error_t CmdReadSerialflash(uint32_t argc, const uint32_t argv[])
{
    uint32_t address             = argv[0];
    uint32_t numberOfReadByte    = argv[1];
    uint32_t i;
    Error_t  error;
    uint8_t  buffer[cSpiTestSize];

    Debug_Log(cLogMonitor, cLogInfo, ("CmdReadSerialflash: address=0x%X size=0x%X\n", address, numberOfReadByte));

    numberOfReadByte = (numberOfReadByte > cSpiTestSize) ? cSpiTestSize: numberOfReadByte;
    error = HalSflash_Read(cSfDeviceIndex0, buffer, address, numberOfReadByte, SerailFlash_GetDeviceTable());

    if (error == cEcNoError)
    {
        for (i = 0; i < numberOfReadByte; i += 1)
        {
            Debug_Log(cLogMonitor, cLogInfo, ("CmdReadSflash data(%X)=%X\n", i, buffer[i]));
        }
    }
    else
    {
        Debug_Log(cLogSerialFlash, cLogWarning, ("HalSflash_Read Failed(%d)!\n", error));
    }

    return cEcNoError;
}

/**
 *  Monitor command handler help - read data from serial flash..
 *
 *  @return   nothing
**/
static void CmdReadSerialflashHelp(void)
{
    Debug_Log(cLogMonitor, cLogInfo,("Read flash params: [0]Start adress [1]Bytes to read\n"));
}

/**
 *  Monitor command handler help - write serial flash
 *
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values
 *  @return   error code
**/
static Error_t CmdWriteSerialFlash(uint32_t argc, const uint32_t argv[])
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t  address       = argv[0];
    uint32_t  numberOfBytes = argv[1];
    uint32_t  unitSize      = argv[2];
    uint32_t  pattern       = argv[3];
    uint32_t  i;
    uint8_t  buffer[cSpiTestSize];
    Error_t error = cEcNoError;

    Debug_Log(cLogMonitor, cLogInfo,("Write flash @0x%X numberOfBytes = 0x%X unitSize = %d pattern = 0x%X\n", address, numberOfBytes, unitSize, pattern));

    numberOfBytes = (numberOfBytes > cSpiTestSize) ? cSpiTestSize : numberOfBytes;
    for (i = 0 ; i < numberOfBytes ; i ++)
        buffer[i] = (uint8_t) i & 0xFF;

    error = HalSflash_Program(deviceId, buffer, address, numberOfBytes, pSfDevices);
    Debug_Log(cLogMonitor, cLogInfo, ("CmdWriteSerialFlash: error=%X\n", error));

    return cEcNoError;
}

/**
 *  Monitor command handler help - write serial flash
 *
 *  @return   nothing
**/
static void CmdWriteSerialFlashHelp(void)
{
    Debug_Log(cLogMonitor, cLogInfo,("Write serial flash: param[0] = address param[1] = numberOfBytes param[2] = unitSize (1,2,4) param[3] = pattern to write\n"));
}

/**
 *  Monitor command handler - serial flash initial
 *
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values
 *
 *  @return     Error_t     error code
**/
static Error_t CmdInitSpi(uint32_t argc, const uint32_t argv[])
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    bool quadMode = FALSE;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t error;
    SfDeviceIndentifyId_t deviceIdentify;

    /// Change SPI Clock
    if (HW_TYPE == HW_TYPE_SOC)
    {
        HalSflash_SetPreScaleClock(cSpiClockPrescaleEnable, cSystemClockDevide14);
    }
    else
    {
        HalSflash_SetPreScaleClock(cSpiClockPrescaleEnable, cSystemClockDevide7);
    }

    error = HalSflash_FindDeviceIdInfo(deviceId, &deviceIdentify);
    if (error == cEcNoError)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("SPI: VID=0x%X, DID=0x%X\n", deviceIdentify.manufactureId, deviceIdentify.deviceId));
    }
    else
    {
        Debug_Log(cLogMonitor, cLogInfo, ("HalSflash_FindDeviceIdInfo=0x%X\n", error));
    }

    error = HalSflash_InitDevice(deviceId, pSfDevices, quadMode);
    if (error != cEcNoError)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("HalSflash_InitDevice=%X\n", error));
    }

    return cEcNoError;
}

/**
 *  Monitor command handler help - read memory
 *
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values
 *  @return   error code
**/
static Error_t CmdReadMemory(uint32_t argc, const uint32_t argv[])
{
    uint32_t address = argv[0];
    uint32_t numberOfBytes = argv[1];
    uint32_t unitSize = argv[2];

    Debug_Log(cLogMonitor, cLogInfo,("Read memory @0x%X  len = 0x%X  unit = %d\n", address, numberOfBytes, unitSize));

    if (unitSize == 1)
    {
        Debug_DumpMemU8(address, numberOfBytes);
    }
    else if (unitSize == 2)
    {
        Debug_DumpMemU16(address, numberOfBytes);
    }
    else
    {
        Debug_DumpMemU32(address, numberOfBytes);
    }

    return cEcNoError;
}

/**
 *  Monitor command handler help - read memory
 *
 *  @return   nothing
**/
static void CmdReadMemoryHelp(void)
{
    Debug_Log(cLogMonitor, cLogInfo,("Read memory: 20 addr bytes [unit(1, 2, 4)]\n"));
}

/**
 *  Monitor command handler help - write memory
 *
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values
 *  @return   error code
**/
static Error_t CmdWriteMemory(uint32_t argc, const uint32_t argv[])
{
    uint32_t* pAddress = (uint32_t*)argv[0];
    uint32_t pattern = argv[1];
    uint32_t numberOfBytes = argv[2];
    uint32_t unitSize = argv[3];

    Debug_Log(cLogMonitor, cLogInfo,("Write memory @0x%X len = 0x%X pattern = 0x%X unit = %d\n", pAddress, pattern, numberOfBytes, unitSize));

    if (unitSize == 1)
    {
        MEM_SET(pAddress, (uint8_t)pattern, numberOfBytes);
    }
    else if (unitSize == 2)
    {
        MemFillModes_t mode;
        mode.all = 0;
        mode.b.pattern = true;
        MemFillPattern(pAddress, (uint16_t)numberOfBytes, mode, (uint16_t)pattern, 0);
    }
    else
    {
        MemFillU32(pAddress, pattern, numberOfBytes);
    }

    return cEcNoError;
}

/**
 *  Monitor command handler help - write memory
 *
 *  @return   nothing
**/
static void CmdWriteMemoryHelp(void)
{
    Debug_Log(cLogMonitor, cLogInfo,("Write memory: 21 addr bytes pattern [unit(1, 2 , 4)].\n"));
}


/**
 *  Monitor command handler - show GPIO status
 *
 *  @return   nothing
**/
static Error_t CmdGpioStatus(uint32_t argc, const uint32_t argv[])
{
    for (BootStrapPin_t i = 0; i < 5; i++) //BootStrap 0-4
    {
        uint32_t output = HalApb_GetBootStrapPinLatchInputValue(i);
        Debug_Log(cLogMonitor, cLogInfo, ("BootStrapPin %d output is %d\n", i, output));
    }

    uint32_t bootStrapPinOffset = 5;

    for (BootStrapPin_t i = bootStrapPinOffset; i < 9; i++) //BootStrap 5-8 (BootStrap 5 is in REG bit 17)
    {
        uint32_t output = HalApb_GetBootStrapPinLatchInputValue(cBootStrapGpio12 + i - bootStrapPinOffset);
        Debug_Log(cLogMonitor, cLogInfo, ("BootStrapPin %d output is %d\n", i, output));
    }
    for (GpioPinSel_t i = cPin0; i <= cPin13; i++) //GPIO 0-12
    {
        uint32_t output = HalApb_GetGpioInputValue(i);
        Debug_Log(cLogMonitor, cLogInfo, ("GPIO %d output is %d\n", i, output));
    }

    return cEcNoError;
}

/**
 *  Monitor command handler - Update firmware configuration table.
 *
 *  @return   nothing
**/
static Error_t CmdFwCfgTab(uint32_t argc, const uint32_t argv[])
{
      Error_t result = cEcNoError;
      uint32_t index = argv[0];
      uint32_t entrySize = argv[1];
      uint32_t data = argv[2];

      FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
      MEM_COPY((uint8_t*)(pFwCfg) +(sizeof(uint8_t) * index), &data, entrySize * sizeof(uint8_t));
      pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);

      return result;
}


/**
 *  Monitor command handler help - write memory
 *
 *  @return   nothing
**/
static void CmdFwCfgTabHelp(void)
{
    Debug_Log(cLogMonitor, cLogInfo,("Update firmware configuration: 41 [index] [size] [entry].\n"));
}

static Error_t CmdInitMi(uint32_t argc, const uint32_t argv[])
{
    Debug_Log(cLogMonitor, cLogInfo, ("Loader Mi Init Start\n"));
    NvmeMi_LoaderOneTimeInit();
    return cEcNoError;
}

static Error_t CmdProcessMi(uint32_t argc, const uint32_t argv[])
{
    Debug_Log(cLogMonitor, cLogInfo, ("Process Mi Message\n"));
    while (TRUE)
    {
        SmbusI2c_IrqHandler();
        NvmeMi_RecvMsgHandler(cSmbus, &gMiMgr[cSmbus]);;
    }

    return cEcNoError;
}

static Error_t CmdUartSwitch(uint32_t argc, const uint32_t argv[])
{
    if ((argv[0] != UART_SWITCH_PASSWORD) || (argv[1] > ENABLE) || (argc < 2))
    {
        D_PRINTF("Wrong Password or Illegal Input.");
        return cEcNoError;
    }

    D_PRINTF("Uart Open/Close command | %d\n", argv[1]);
    Debug_BufferOutCtrl(argv[1]);
    uartEN = argv[1];

    return cEcNoError;

}

static void CmdUartSwitchHelp(void)
{
    Debug_Log(cLogMonitor, cLogInfo,("Uart Switch params: [0]Password [1]Open : 1 / Close : 0\n"));
}
/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
