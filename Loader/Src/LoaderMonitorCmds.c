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
#include "HalDram.h"
#include "DramTest.h"
#include "Dram_MFxApi.h"
#include "HalApb.h"
#include "TargetRef.h"
#include "TimBlock.h"
#include "HalDdr.h"
#include "HalPae.h"
#include "HalClock.h"
#include "MemoryEccTestR8.h"
#include "Mathematics.h"
#include "tar.h"
#include "FirmwareImage.h"
#include "TimBlock.h"
#include "HalPmu.h"
#include "FirmwareInformation.h"
#include "Secure.h"

#include "HalI2c.h"
#include "HalNvmeMi.h"
#include "NvmeMi.h"
#include "DebugDump.h"

#include "HalUart.h"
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

static Error_t CmdDdrParamLoad(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDdrBurnInTest(uint32_t argc, const uint32_t argv[]);
static void CmdDdrBurnInTestHelp(void);
static Error_t CmdDdrFullTest(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDdrCaTraining(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDdrWriteLeveling(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDdrDqcSweep(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDdrVrefDllSweep(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDdrVrefDqcSweep(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDdrTraining(uint32_t argc, const uint32_t argv[]);
static void CmdDdrWriteLevelingHelp(void);
static void CmdDdrCaTrainingHelp(void);
static void CmdDdrTrainingHelp(void);

static Error_t CmdGpioStatus(uint32_t argc, const uint32_t argv[]);
static Error_t CmdFwCfgTab(uint32_t argc, const uint32_t argv[]);
static void CmdFwCfgTabHelp(void);
static Error_t CmdDramAddressTest(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDramFX1CmdTest(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDramLargeTest(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDramEccTest(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDram64bitWrite(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDram64bitRead(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDramshowDramClock(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDramFullTraining(uint32_t argc, const uint32_t argv[]);
static Error_t CmdDramRandomPatternTest(uint32_t argc, const uint32_t argv[]);

static Error_t CmdDownloadSBL(uint32_t argc, const uint32_t argv[]);
static Error_t CmdGetBootMode(uint32_t argc, const uint32_t argv[]);
static Error_t CmdFwVerionInfo(uint32_t argc, const uint32_t argv[]);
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

    { 0x07, "Download Main firmware",         CmdDownloadFirmwareMain,        0, NULL },                             // 07

    // /// Serial flash operation commands.
    { 0x10, "Erase all",                      CmdEraseAllSflash,              0, NULL },                             // 10
    { 0x11, "Block erase",                    CmdBlockEraseSflash,            2, CmdBlockEraseSflashHelp },          // 11
    { 0x12, "Sector erase",                   CmdSectorEraseSflash,           2, CmdSectorEraseSflashHelp },         // 12
    { 0x13, "Read flash",                     CmdReadSerialflash,             2, CmdReadSerialflashHelp },           // 13
    { 0x14, "Write flash",                    CmdWriteSerialFlash,            4, CmdWriteSerialFlashHelp },          // 14
    { 0x15, "SPI initial",                    CmdInitSpi,                     0, NULL },                             // 15

    /// Read or write the register or DDR by hardware address.
    { 0x20, "Read memory",                    CmdReadMemory,                  3, CmdReadMemoryHelp },                // 0A
    { 0x21, "Write memory",                   CmdWriteMemory,                 4, CmdWriteMemoryHelp },               // 0B

    /// DDR test and tuning commands.
    { 0x30, "DDR parameter loading",          CmdDdrParamLoad,              0, NULL },                               // 30
    { 0x31, "DDR burnin test",                CmdDdrBurnInTest,             3, CmdDdrBurnInTestHelp },               // 31
    { 0x32, "DDR full test",                  CmdDdrFullTest,               0, NULL },                               // 32
    { 0x33, "DDR CA training",                CmdDdrCaTraining,             1, CmdDdrCaTrainingHelp },               // 33
    { 0x35, "DDR DQC sweep",                  CmdDdrDqcSweep,               0, NULL },                               // 35
    { 0x36, "DDR Vref DLL sweep",             CmdDdrVrefDllSweep,           0, NULL },                               // 36
    { 0x37, "DDR Vref DQC sweep",             CmdDdrVrefDqcSweep,           0, NULL },                               // 37
    { 0x38, "FX1 cmd Test",                   CmdDramFX1CmdTest,            1, NULL },                               // 38
    { 0x39, "DDR Address Test",               CmdDramAddressTest,           0, NULL },                               // 39

    { 0x40, "Bootstrap/GPIO status",          CmdGpioStatus,                0, NULL },                        // 40
    { 0x41, "Firmware configuration",         CmdFwCfgTab,                  3, CmdFwCfgTabHelp },             // 41
    { 0x44, "Get Boot Mode",                  CmdGetBootMode,               0, NULL },

    { 0x50, "DownLoad SBL",                   CmdDownloadSBL,               0, NULL },                        // 50

    { 0x51, "64 bit Read",                    CmdDram64bitRead,             2, NULL },                               // 42
    { 0x52, "64 bit Write",                   CmdDram64bitWrite,            3, NULL },                               // 43
    { 0x53, "DRAM Full Training",             CmdDramFullTraining,          0, NULL },                               // 44
    { 0x54, "Dump Dram Parameter Info",       CmdDramshowDramClock,         0, NULL },
    { 0x55, "Dram Random Pattern Test",       CmdDramRandomPatternTest,     0, NULL },
    { 0x56, "Dram Ecc Test",                  CmdDramEccTest,               2, NULL },
    { 0x57, "Dram Full Test large Test",      CmdDramLargeTest,             1, NULL },

    { 0xCD, "Dump Fw version",                CmdFwVerionInfo,              0, NULL },
    { 0x3A, "Init MI",                        CmdInitMi,                    0, NULL },
    { 0x3B, "Process MI",                     CmdProcessMi,                 0, NULL },

    { 0x90, "Uart Switch",                    CmdUartSwitch,                2, CmdUartSwitchHelp},                 
    /// EOT
    { 0xFF, "",                               NULL,                         0, NULL }                         // EOT
};

/// IceLoader command numbers.
const uint32_t cNumberOfCommands = (sizeof(monCoreCmdList) / sizeof(monCoreCmdList[0])) - 1;
uint8_t PaeSet = FALSE;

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
        error = FirmwareImage_UpdateLoader(pFwBuffer, &fwActFlag, &pModule, NULL);
#endif
        if(error)
        {
            D_PRINTF("Error|%x\n", error);
        }
    }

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
    Error_t error;
    uint8_t* pBuffer = NULL;
    uint32_t imageSize;
    DfwActFlag_t  fwActFlag;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);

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

    #if (_GENERATION_ != GENERATION_VAIL_E1L)
    if(pFwCfg->ddrInfo.status != DRAM_INIT_INDICATOR_GOOD)
    {
        error = cEcHalDramInitFail;
        D_PRINTF("[HMOD] Dram Init Fail|%X o_O\n", error);

        return error;
    }
    #endif

    /// Receiving firmware by Uart.
    error = Xmodem_Receive(pBuffer, 0, &imageSize);
    D_PRINTF("Image Size|%X , Dram address:%X\n", imageSize, pBuffer);
    if (error == cEcNoError)
    {
        error = FirmwareImage_Download(pBuffer, imageSize, &fwActFlag, NULL);
    }

    if (error != cEcNoError)
    {
        D_PRINTF("[HMOD] Fail|%X o_O\n", error);
    }
    else
    {
        if (GetBootMode() == cBootRomMode_Uart)
        {
            SfDeviceIndex_t deviceId = cSfDeviceIndex0;
            SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

            HalPmu_ConfigRomSafeMode(DISABLE);
            HalSflash_EraseSector(deviceId, SFH_ADDR(QUICK_IDX), SFH_SECTOR_CNT(QUICK_IDX), 3, pSfDevices);
            DebugDump_Recovery(TRUE);
        }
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
                          SFH_REMAP_BYTE,           SFH_QUICK_IDX_BYTE,            SFH_CRC_BYTE,         /*SFH_HEADER_BYTE*/
                        //   SFH_MPINFO_BYTE,          SFH_PLTCNT_BYTE,               SFH_PLIST1_BYTE,       SFH_PLIST2_BYTE,
                        //   SFH_DEVICEPROPERTY_BYTE,  SFH_DEVICEPROPERTYBACKUP_BYTE, SFH_SP_BYTE,           SFH_LF_BYTE,
                          SFH_PLPINFO_BYTE,         SFH_MINIDUMP_BYTE,             SFH_MINIDUMPINFO_BYTE, SFH_WORKLOADLOG_BYTE,
                          SFH_WORKLOADLOGPREV_BYTE, /*SFH_EOLLOOP_BYTE,*/          /*SFH_HDM_BYTE,*/          SFH_TRACE_BYTE,
                          SFH_PLPMRK0_BYTE,          SFH_PLPEXD_BYTE};

    //aging data : SFH_PLTCNT_BYTE , SFH_PLIST1_BYTE , SFH_PLIST2_BYTE , SFH_EOLLOOP_BYTE , SFH_LF_BYTE
    uint32_t NorByteCount[] = {SFH_LOADER_COUNT,          SFH_SBL_COUNT,                  SFH_FCL_COUNT,          SFH_FW_COUNT,
                               SFH_HWINFO_COUNT,          /*SFH_DRAMINFO_COUNT,*/         SFH_OVERRIDR_COUNT,    /*SFH_JOURNAL_COUNT,*/
                               SFH_REMAP_COUNT,           SFH_QUICK_IDX_COUNT,            SFH_CRC_COUNT,         /*SFH_HEADER_COUNT*/
                            //    SFH_MPINFO_COUNT,          SFH_PLTCNT_COUNT,               SFH_PLIST1_COUNT,       SFH_PLIST2_COUNT,
                            //    SFH_DEVICEPROPERTY_COUNT,  SFH_DEVICEPROPERTYBACKUP_COUNT, SFH_SP_COUNT,           SFH_LF_COUNT,
                               SFH_PLPINFO_COUNT,         SFH_MINIDUMP_COUNT,             SFH_MINIDUMPINFO_COUNT, SFH_WORKLOADLOG_COUNT,
                               SFH_WORKLOADLOGPREV_COUNT, /*SFH_EOLLOOP_COUNT,*/          /*SFH_HDM_COUNT,*/         SFH_TRACE_COUNT,
                               SFH_PLPMRK0_COUNT,          SFH_PLPEXD_COUNT};

    if(argc == 1 && argv[0] == 0xf)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("Erase NOR , please waiting...\n"));
        for (uint32_t index = 0; index < (sizeof(NorAddr) / sizeof(uint32_t)); index++)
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
 *  Monitor command handler - burn IceLoader to serial flash
 *
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values
 *
 *  @return     Error_t     error code
**/
static Error_t CmdBurnIceLoader(uint32_t argc, const uint32_t argv[])
{
    uint8_t* pIceLoaderBuf = NULL;
    uint8_t* pBufIndex = NULL;
    uint32_t retryCount = 3;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t  address       = 0;  //program form SPI address 0
    uint32_t  numberOfBytes;      // sizeof(iceLoader.tim)
    uint32_t  numberOfSectors;
    TimBlockHeader_t *pTimBlock;
    TimLoadImage_t *pTimLoadImage;
    bool  getSize = false;
    Error_t error = cEcNoError;

    Debug_Log(cLogMonitor, cLogInfo,("Burn IceLoader: load iceLoader.tim from address: 0x1B220000\n"));

    /// Pointer to the firmware image buffer.
    pBufIndex = pIceLoaderBuf = (uint8_t*) 0x1B220000;

    Debug_DumpMemU8((uint32_t)pIceLoaderBuf, 32);

    /// Get the iceloader.tim header.
    pTimBlock = (TimBlockHeader_t*) pBufIndex;
    // get the size of iceloader.tim
    while (getSize == false)
    {
        switch (pTimBlock->signatureId)
        {
            case TIM_SIGNATURE_HEADER:
                Debug_Log(cLogMonitor, cLogInfo, ("Burn IceLoader: found TIMH size=%X\n", pTimBlock->blockSize));
                break;

            case TIM_SIGNATURE_LOAD_IMAGE:
                Debug_Log(cLogMonitor, cLogInfo, ("Burn IceLoader: found LODI size=%X\n", pTimBlock->blockSize));
                pTimLoadImage = (TimLoadImage_t*) pBufIndex;
                numberOfBytes = (uint32_t)(pTimLoadImage->sourceAddress + pTimLoadImage->imageLength);
                Debug_Log(cLogMonitor, cLogInfo, ("Burn IceLoader: tim image size=%X\n", numberOfBytes));
                getSize = true;
                break;

            case TIM_SIGNATURE_HASH_IMAGE:
                Debug_Log(cLogMonitor, cLogInfo, ("Burn IceLoader: found HSHI size=%X\n", pTimBlock->blockSize));
                break;

            case TIM_SIGNATURE_CORE_CONTROL:
                Debug_Log(cLogMonitor, cLogInfo, ("Burn IceLoader: found CCTR size=%X\n", pTimBlock->blockSize));
                break;

            default:
                Debug_Log(cLogMonitor, cLogInfo, ("Burn IceLoader: unknlown signature=%X size=%X\n", pTimBlock->signatureId, pTimBlock->blockSize));
                return cEcError;
        }
        pBufIndex += pTimBlock->blockSize;
        pTimBlock = (TimBlockHeader_t*) pBufIndex;
    }

    // erase SPI before program
    numberOfSectors = (numberOfBytes + (SPI_SECTORE_SIZE - 1)) / SPI_SECTORE_SIZE;
    error = HalSflash_EraseSector(deviceId, address, numberOfSectors, retryCount, pSfDevices);
    Debug_Log(cLogMonitor, cLogInfo, ("CmdBurnIceLoader: HalSflash_EraseSector sectors=%d error=%X\n", numberOfSectors, error));

    error = HalSflash_Program(deviceId, pIceLoaderBuf, address, numberOfBytes, pSfDevices);
    Debug_Log(cLogMonitor, cLogInfo, ("CmdBurnIceLoader: HalSflash_Program error=%X\n", error));

    return cEcNoError;
}

/**
 *  Monitor command handler - burn IceLoader to serial flash
 *
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values
 *
 *  @return     Error_t     error code
**/
static Error_t CmdBurnMainCode(uint32_t argc, const uint32_t argv[])
{
    uint8_t* pMainCodeBuf = NULL;
    uint32_t retryCount = 3;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t  address       = 0x40000;  //program form SPI address 40000
    uint32_t  numberOfBytes;      // sizeof(iceLoader.tim)
    uint32_t  numberOfSectors;
    bool  getSize = false;
    Error_t error = cEcNoError;

    Debug_Log(cLogMonitor, cLogInfo,("Burn Main: load Main from address: 0x%X\n", HW_DDR_R8DWFW_ADDR));

    /// Pointer to the firmware image buffer.
    pMainCodeBuf = (uint8_t*) HW_DDR_R8DWFW_ADDR;

    BootRomHeader_t const* pBootHdr = (BootRomHeader_t*)pMainCodeBuf;

    // Get Main Code Size
    numberOfBytes = pBootHdr->sourceAddress + pBootHdr->blockSize; // src addr not include header size

    // erase SPI before program
    numberOfSectors = (numberOfBytes + (SPI_SECTORE_SIZE - 1)) / SPI_SECTORE_SIZE;
    error = HalSflash_EraseSector(deviceId, address, numberOfSectors, retryCount, pSfDevices);
    Debug_Log(cLogMonitor, cLogInfo, ("CmdBurnMainCode: HalSflash_EraseSector sectors=%d error=%X\n", numberOfSectors, error));

    error = HalSflash_Program(deviceId, pMainCodeBuf, address, numberOfBytes, pSfDevices);
    Debug_Log(cLogMonitor, cLogInfo, ("CmdBurnMainCode: HalSflash_Program error=%X\n", error));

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
 *   Monitotr command handler - Execute Ddr parameter binary file load
 *
 *  @return   error code
**/
Error_t CmdDdrParamLoad(uint32_t argc, const uint32_t argv[])
{
    volatile bool autoDlFlag = false;
    Error_t error = cEcNoError;
    uint8_t buffer[8192];
    uint32_t size;
    uint8_t *bufferForAutoDl= (uint8_t *)0x1B000000;

    if (!autoDlFlag)
    {
        /// 1. Receive the DDR settings from UART
        error = Xmodem_Receive(buffer, 4096, &size);
        if (error == cEcError)
        {
            Debug_Log(cLogMonitor, cLogInfo, ("\nReceive the DDR parameters binary failed!!\n"));
            return error;
        }
        /// 2. DDR initialize
        error = Dram_OneTimeInit((DramParamTable_t *)buffer, Debug_BufferOutCtrl);
    }
    else//Using Dstream script to set it true to do the automation
    {
        error = Dram_OneTimeInit((DramParamTable_t *)bufferForAutoDl, Debug_BufferOutCtrl);
    }

    if(error != cEcNoError)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("DDR initialize and test failed.\n"));
        return error;
    }

    return error;
}

/**
 *  Monitor command handler - DDR burn-in testing
 *
 *  @return   error code
**/
static Error_t CmdDdrBurnInTest(uint32_t argc, const uint32_t argv[])
{
    Debug_Log(cLogMonitor, cLogInfo,("Not implement yet.\n"));

    return cEcNoError;
}

/**
 *  Monitor command handler help - DDR burn-in testing
 *
 *  @return   error code
**/
static void CmdDdrBurnInTestHelp(void)
{
    Debug_Log(cLogMonitor, cLogInfo,("Not implement yet.\n"));
}

/**
 *  Monitor command handler - Execute Full DDR test
 *
 *  @return   error code
**/
static Error_t CmdDdrFullTest(uint32_t argc, const uint32_t argv[])
{
    uint64_t dramSize = Dram_GetSize();
    uint64_t startAddr = DRAM_PHYSICAL_ADDRESS;
    uint64_t endAddr = DRAM_PHYSICAL_ADDRESS + dramSize;
    uint32_t cpuStartAddr = DIRECT_DRAM_ADDR;
    uint32_t cpuEndAddr = DIRECT_DRAM_ADDR + (dramSize > 3 * GBYTE ? 3 * GBYTE : dramSize);

    Debug_Log(cLogMonitor, cLogInfo, ("Full memory (%u MB) testing. It will take a few minutes!\n", (uint32_t)(dramSize / MBYTE)));

    /// AXI access DDR testing - Pattern: 0x00000000
    MemTest_AxiAccessTest(startAddr, endAddr, 0x00000000);
    /// AXI access DDR testing - Pattern: 0xFFFFFFFF
    MemTest_AxiAccessTest(startAddr, endAddr, 0xFFFFFFFF);
    /// AXI access DDR testing - Pattern: 0x55555555
    MemTest_AxiAccessTest(startAddr, endAddr, 0x55555555);
    /// AXI access DDR testing - Pattern: 0xAAAAAAAA
    MemTest_AxiAccessTest(startAddr, endAddr, 0xAAAAAAAA);

    /// CPU access DDR testing - Pattern: Address
    MemTest_CpuAccessTest(cpuStartAddr, cpuEndAddr, cMemPattn_AddrPattn);
    /// CPU access DDR testing - Pattern: Random
    MemTest_CpuRandTest(cpuStartAddr, cpuEndAddr - cpuStartAddr, 0x0A1B2C4D, 3);

    return cEcNoError;
}

/**
 *  Monitotr command handler - DDR CA bus training
 *
 *  @return   error code
**/
static Error_t CmdDdrCaTraining(uint32_t argc, const uint32_t argv[])
{
    if(HW_TYPE == HW_TYPE_SOC)
    {
         switch (argv[0])
        {
            case 0: // 2501F1: LPDDR4 EVB
            case 1: // 2501F2: LPDDR4 EVB
                // Dram_LPDDR4CaTraining_2501Fx();
                break;
            case 2: // 2502F1: DDR4 EVB
            case 3: // 2502F2: DDR4 EVB
                Debug_Log(cLogMonitor, cLogInfo,("DDR CA training is NOT support on this platform.\n"));
                break;
            case 4: // 2503F1: LPDDR4 E1.S
            case 5: // 2504F1: LPDDR4 E1.S
                // Dram_LPDDR4CaTraining_2503Fx_2504Fx();
                break;
            default:
                Debug_Log(cLogMonitor, cLogInfo,("Please choose a correct PCB number.\n"));
                break;
        }
    }
    else
    {
        Debug_Log(cLogMonitor, cLogInfo,("DDR training is NOT support on this platform.\n"));
    }

    return cEcNoError;
}

/**
 *  Monitotr command handler - DDR write leveling
 *
 *  @return   error code
**/
static Error_t CmdDdrWriteLeveling(uint32_t argc, const uint32_t argv[])
{
    if(HW_TYPE == HW_TYPE_SOC)
    {
        switch (argv[0])
        {
            case 0: // 2501F1: LPDDR4 EVB
            case 1: // 2501F2: LPDDR4 EVB
                // Dram_WriteLevel_2501Fx();
                break;
            case 2: // 2502F1: DDR4 EVB
                // Dram_WriteLevel_2502Fx(cPcb2502F1);
                break;
            case 3: // 2502F2: DDR4 EVB
                // Dram_WriteLevel_2502Fx(cPcb2502F2);
                break;
            case 4: // 2503F1: LPDDR4 E1.S
            case 5: // 2504F1: LPDDR4 E1.S
                // Dram_WriteLevel_2503Fx_2504Fx();
                break;
            default:
                Debug_Log(cLogMonitor, cLogInfo,("Please choose a correct PCB number.\n"));
                break;
        }
    }
    else
    {
        Debug_Log(cLogMonitor, cLogInfo,("DDR training is NOT support on this platform.\n"));
    }

    return cEcNoError;
}
/**
 *  Monitor command handler help - DDR ca training help.
 *
 *  @return   nothing
**/

static void CmdDdrCaTrainingHelp(void)
{
    if(HW_TYPE == HW_TYPE_SOC)
    {
        Debug_Log(cLogMonitor, cLogInfo,("DDR training: 33 PCB\n"       \
                                         "  PCB:\n"                     \
                                         "    0 - MF1_2501_F1_A1\n"     \
                                         "    1 - MF1_2501_F2_A1\n"     \
                                         "    2 - MF1_2502_F1_A1\n"     \
                                         "    3 - MF1_2502_F2_A1\n"     \
                                         "    4 - MF1_2503_F1_A1\n"     \
                                         "    5 - MF1_2504_F1_A1\n"));
    }
    else
    {
        Debug_Log(cLogMonitor, cLogInfo,("DDR training is NOT support on this platform.\n"));
    }
}

/**
 *  Monitotr command handler - DDR DQC sweeping
 *
 *  @return   error code
**/
static Error_t CmdDdrDqcSweep(uint32_t argc, const uint32_t argv[])
{
    if (HW_TYPE == HW_TYPE_SOC)
    {
        HalDram_DqcDump(Debug_Printf);
        Debug_Log(cLogDram, cLogInfo, ("############## BEGIN DQC SWEEPING  ##############\n"));
        HalDram_DqcSweep();
        Debug_Log(cLogDram, cLogInfo, ("############## END   DQC SWEEPING  ##############\n"));
        HalDram_DqcDump(Debug_Printf);
    }
    else
    {
        Debug_Log(cLogMonitor, cLogInfo,("DDR training is NOT support on this platform.\n"));
    }

    return cEcNoError;
}

/**
 *  Monitotr command handler - DDR Vref-DLL sweeping
 *
 *  @return   error code
**/
static Error_t CmdDdrVrefDllSweep(uint32_t argc, const uint32_t argv[])
{
    if (HW_TYPE == HW_TYPE_SOC)
    {
        HalDram_VrefDllDump(Debug_Printf);
        Debug_Log(cLogDram, cLogInfo, ("############ BEGIN Vref-DLL TRAINING ############\n"));
        HalDram_VrefDllSweep(cDllSweepDiagonal, NULL);
        Debug_Log(cLogDram, cLogInfo, ("############ End   Vref-DLL TRAINING ############\n"));
        HalDram_VrefDllDump(Debug_Printf);
    }
    else
    {
        Debug_Log(cLogMonitor, cLogInfo,("DDR training is NOT support on this platform.\n"));
    }

    return cEcNoError;
}

/**
 *  Monitotr command handler - DDR Vref-DQC sweeping
 *
 *  @return   error code
**/
static Error_t CmdDdrVrefDqcSweep(uint32_t argc, const uint32_t argv[])
{
    if (HW_TYPE == HW_TYPE_SOC)
    {
        HalDram_VrefDqcDump(Debug_Printf);
        Debug_Log(cLogDram, cLogInfo, ("############ BEGIN Vref-DQC TRAINING ############\n"));
        HalDram_VrefDqcSweep();
        Debug_Log(cLogDram, cLogInfo, ("############ End   Vref-DQC TRAINING ############\n"));
        HalDram_VrefDqcDump(Debug_Printf);
    }
    else
    {
        Debug_Log(cLogMonitor, cLogInfo,("DDR training is NOT support on this platform.\n"));
    }

    return cEcNoError;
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

      FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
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

static Error_t CmdDramFX1CmdTest(uint32_t argc, const uint32_t argv[])
{
    #if 0
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(false);
    uint32_t size=0,burst[128];
    tScreening_Parameter_DramErrorLog_Hdr agingDramScreeningErrorInfo;
    size = pFwCfg->ddrInfo.size;
    Debug_Log(cLogMonitor, cLogInfo,("dram size:%d(10) , %x(16)\n",size,size));
    if(argv[0] == 1)
    {
        if(FX1_Dram_Diagnose(NULL,size) != cEcNoError)
        {
            Debug_Log(cLogMonitor, cLogInfo,("FX1 DRAM diagnose test Fail\n"));
        }
        else Debug_Log(cLogMonitor, cLogInfo,("FX1 DRAM diagnose test Pass\n"));
    }
    if(argv[0] == 2)
    {
        if(FX1_Dram_Refresh_Diagnose(NULL,size) != cEcNoError)
        {
            Debug_Log(cLogMonitor, cLogInfo,("FX1 DRAM self refresh test Fail\n"));
        }
        else Debug_Log(cLogMonitor, cLogInfo,("FX1 DRAM self refresh test Pass\n"));
    }
    if(argv[0] == 3)
    {
        // Dram_AgingTest(size,1,0x7,NULL,agingDramScreeningErrorInfo,cDramActionCount);
        // Dram_AgingTest(size,2,0x1f,NULL,agingDramScreeningErrorInfo,cDramActionCount);
        // for(uint32_t x=0;x<128;x++)
        //     burst[x] = x;
        // Dram_AgingTest(size,3,0x3,(void*)burst,agingDramScreeningErrorInfo,cDramActionCount);
        // Dram_AgingTest(size,4,0xf,NULL,agingDramScreeningErrorInfo,cDramActionWrite);
        // Dram_AgingTest(size,4,0xf,NULL,agingDramScreeningErrorInfo,cDramActionRead);
    }
    #endif
    return cEcNoError;
}

static Error_t CmdDramAddressTest(uint32_t argc, const uint32_t argv[])
{
    Error_t result = cEcNoError;
    PaePageCore_t paeCore;
    PaePageId_t pageId, endPae;
    uint32_t addr, readPattern, readPatternSec, writePattern, showSize, dramSize;
    uint64_t remapAddr, startAddr, endAddr, onePageSize;
    paeCore = (PaePageCore_t) HalCpu_GetCoreId();
    showSize =  256 * MBYTE; //0x10000000
    dramSize = Dram_GetTotalSize();

    onePageSize = (dramSize == DRAM_32GB_TO_MB_SIZE) ? (2*GBYTE) : (1*GBYTE);

    if(dramSize == DRAM_32GB_TO_MB_SIZE)
        endPae = cPaePage15;
    else if(dramSize == DRAM_16GB_TO_MB_SIZE)
        endPae = cPaePage13;
    else if(dramSize == DRAM_8GB_TO_MB_SIZE)
        endPae = cPaePage5;
    else
        endPae = cPaePage1;

    startAddr = FX1_DRAM_TEST_START_ADDRESS;
    endAddr = startAddr + onePageSize;

    Debug_Log(cLogMonitor, cLogInfo, ("DRAM Address Test Start\n"));
    Debug_Log(cLogMonitor, cLogInfo, ("Setting PaePage Address\n"));
    for (pageId = cPaePage0; pageId < endPae; pageId++)
    {
        if (pageId == cPaePage14)
        {
            remapAddr = DRAM_PHYSICAL_PAE_START_ADDRESS + ((uint64_t) 13 * onePageSize + (GBYTE));
            HalPae_SetupPage(paeCore, pageId, FX1_DRAM_TEST_START_ADDRESS, (FX1_DRAM_TEST_START_ADDRESS + GBYTE), remapAddr);
            Debug_Log(cLogDram, cLogError, ("pae=%d, remapAddress:%x_%x\n", pageId, U64_TO_U32_H(remapAddr), U64_TO_U32_L(remapAddr)));
        }
        else
        {
            remapAddr = DRAM_PHYSICAL_PAE_START_ADDRESS + ((uint64_t) (onePageSize) * (uint64_t) (pageId));
            HalPae_SetupPage(paeCore, pageId, FX1_DRAM_TEST_START_ADDRESS, (FX1_DRAM_TEST_START_ADDRESS + onePageSize), remapAddr);
            Debug_Log(cLogDram, cLogError, ("pae=%d, remapAddress:%x_%x\n", pageId, U64_TO_U32_H(remapAddr), U64_TO_U32_L(remapAddr)));
        }
    }

    // Write pattern
    writePattern = 0;
    Debug_Log(cLogMonitor, cLogInfo, ("Write DDR top 3 GB, Writing Pattern:%x\n", writePattern));
    for(addr = startAddr; addr < (startAddr+3*GBYTE); addr += 4)
    {
        MemWriteU32(addr, writePattern);
        writePattern += 4;
        if((addr % showSize) == 0) Debug_Log(cLogMonitor, cLogInfo, ("Write address %x complete\n", addr));
    }
    for(pageId = cPaePage0; pageId < endPae; pageId++)
    {
        HalPae_PageEnable(paeCore, pageId, TRUE);
        writePattern = showSize + (showSize * pageId);
        Debug_Log(cLogMonitor, cLogInfo, ("Enable PAE page %d, Writing Pattern:%x\n", pageId, writePattern));
        for(addr = startAddr; addr < endAddr; addr += 4)
        {
            MemWriteU32(addr, writePattern);
            writePattern += 4;
            if((addr % showSize) == 0) Debug_Log(cLogMonitor, cLogInfo, ("Write address %x complete\n", addr));
        }
        HalPae_PageEnable(paeCore, pageId, FALSE);
    }

    // Read pattern
    writePattern = 0;
    Debug_Log(cLogMonitor, cLogInfo, ("Reading DDR top 3 GB, Reading Pattern:%x\n", writePattern));
    for(addr = startAddr; addr < (startAddr+3*GBYTE); addr += 4)
    {
        readPattern = MemReadU32(addr);
        if(readPattern != writePattern)
        {
            readPatternSec = MemReadU32(addr);
            Debug_Log(cLogMonitor, cLogInfo,("address:%x, expect pattern:%x, 1st read:%x, 2nd read:%x\n", addr, writePattern, readPattern, readPatternSec));
            result = cEcError;
            return result;
        }
        if((addr % showSize) == 0) Debug_Log(cLogMonitor, cLogInfo, ("Read address %x complete\n", addr));
        writePattern += 4;
    }
    for(pageId = cPaePage0; pageId < endPae; pageId++)
    {
        HalPae_PageEnable(paeCore,pageId,TRUE);
        writePattern = showSize + (showSize * pageId);
        Debug_Log(cLogMonitor, cLogInfo,("Enable PAE page %d, Start Reading\n", pageId));
        for(addr = startAddr; addr < endAddr; addr += 4)
        {
            readPattern = MemReadU32(addr);
            if(readPattern != writePattern)
            {
                readPatternSec = MemReadU32(addr);
                Debug_Log(cLogMonitor, cLogInfo,("PAE page %d, address:%x, expect pattern:%x, 1st read:%x, 2nd read:%x\n", pageId, addr, writePattern, readPattern, readPatternSec));
                result = cEcError;
                return result;
            }
            if((addr % showSize) == 0) Debug_Log(cLogMonitor, cLogInfo, ("Read address %x complete\n", addr));
            writePattern += 4;
        }
        HalPae_PageEnable(paeCore, pageId, FALSE);
    }

    Debug_Log(cLogMonitor, cLogInfo,("DRAM Address Test end, error:%x\n", result));
    return result;
}

static Error_t CmdDramRandomPatternTest(uint32_t argc, const uint32_t argv[])
{
    Error_t result = cEcNoError;
    uint32_t startAddr,endAddr,oneGBSize,addr,readPattern,writePattern,errorCount;
    uint64_t remapAddr,testAddr;
    uint32_t pTestAddr = DIRECT_DRAM_ADDR;
    uint32_t seed,errCount=0;
    uint8_t type=argv[1];
    oneGBSize = 0x40000000;
    startAddr = 0x20000000;
    endAddr = startAddr + (3 * oneGBSize);

    Debug_Log(cLogMonitor, cLogInfo,("DRAM Rand pattern Test Start\n"));
    seed = cMemPattn_0xFFFFFFFF;

    for(addr=startAddr;addr<endAddr;addr += 4)
    {
        SRAND(seed);
        writePattern = RAND();

        MemWriteU32(addr,writePattern);
        readPattern = MemReadU32(addr);

        if(readPattern != writePattern)
        {
            Debug_Log(cLogMonitor, cLogInfo,("Random Pattern Test error , address:%x ,Read:%x ,Expected pattern:%x\n",addr,readPattern,writePattern));
            result = cEcError;
            errCount++;
        }
        if((addr % 0x4000000) == 0) Debug_Log(cLogMonitor, cLogInfo,("Test Addr:%x over , error count:%d\n",addr,errCount));
    }

    if(result == cEcNoError) Debug_Log(cLogMonitor, cLogInfo,("DRAM Rand pattern Test PASS!!!\n"));
    else Debug_Log(cLogMonitor, cLogInfo,("DRAM Rand pattern Test FAIL!!!\n"));

    Debug_Log(cLogMonitor, cLogInfo,("Random Pattern Test Command end!!!\n"));

    return result;
}

static Error_t CmdDram64bitWrite(uint32_t argc, const uint32_t argv[])
{
    Error_t result = cEcNoError;
    PaePageId_t pageId,endPae;
    PaePageCore_t paeCore;
    uint32_t startAddr,endAddr,oneGBSize,addr,dramAddr,showSize,writePattern,readPattern;
    uint64_t remapAddr,testAddr,DDRPhAddr;

    oneGBSize = 0x40000000;
    DDRPhAddr = 0x1000000000;
    startAddr = 0xa0000000;
    paeCore = (PaePageCore_t)HalCpu_GetCoreId();
    Debug_Log(cLogMonitor, cLogInfo,("ARGC = %d\n",argc));

    if(PaeSet == FALSE)
    {
        Debug_Log(cLogMonitor, cLogInfo,("Setting PaePage Address\n"));
        endPae = cPaePage8;
        endAddr = startAddr + oneGBSize;
        for(pageId=cPaePage0;pageId<endPae;pageId++)
        {
            remapAddr = testAddr + ((uint64_t)(oneGBSize) * (uint64_t)(pageId));
            Debug_Log(cLogMonitor, cLogInfo,("PageId %d ,address:%x%x\n",pageId,U64_TO_U32_H(remapAddr),U64_TO_U32_L(remapAddr)));
            result = HalPae_SetupPage(paeCore,pageId,startAddr,endAddr,remapAddr);
            if(result != cEcNoError) return result;
        }
        PaeSet = TRUE;
    }
    testAddr = (uint64_t)(argv[0]);
    testAddr = ((testAddr << 32) | (uint64_t)(argv[1]));
    Debug_Log(cLogMonitor, cLogInfo,("Write Address %x%x , %x_%x,data:%x\n",argv[0],argv[1],U64_TO_U32_H(testAddr),U64_TO_U32_L(testAddr),argv[2]));

    if(testAddr < DDRPhAddr)
    {
        Debug_Log(cLogMonitor, cLogInfo,("Not in DRAM physical range\n"));
    }

    pageId = (testAddr - DDRPhAddr) / oneGBSize;
    dramAddr = (testAddr - DDRPhAddr) % oneGBSize + startAddr;
    writePattern = argv[2];
    Debug_Log(cLogMonitor, cLogInfo,("PageId %d ,address:%x , DATA:%x\n",pageId,dramAddr,writePattern));
    HalPae_PageEnable(paeCore,pageId,TRUE);
    MemWriteU32(dramAddr,writePattern);
    HalPae_PageEnable(paeCore,pageId,FALSE);
    return result;
}

static Error_t CmdDram64bitRead(uint32_t argc, const uint32_t argv[])
{
    Error_t result = cEcNoError;
    PaePageId_t pageId,endPae;
    PaePageCore_t paeCore;
    uint32_t startAddr,endAddr,oneGBSize,addr,dramAddr,showSize,writePattern,readPattern;
    uint64_t remapAddr,testAddr,DDRPhAddr;

    oneGBSize = 0x40000000;
    DDRPhAddr = 0x1000000000;
    startAddr = 0xa0000000;
    paeCore = (PaePageCore_t)HalCpu_GetCoreId();

    if(PaeSet == FALSE)
    {
        Debug_Log(cLogMonitor, cLogInfo,("Setting PaePage Address\n"));
        endPae = cPaePage8;
        endAddr = startAddr + oneGBSize;
        for(pageId=cPaePage0;pageId<endPae;pageId++)
        {
            remapAddr = testAddr + ((uint64_t)(oneGBSize) * (uint64_t)(pageId));
            Debug_Log(cLogMonitor, cLogInfo,("PageId %d ,address:%x%x\n",pageId,U64_TO_U32_H(remapAddr),U64_TO_U32_L(remapAddr)));
            result = HalPae_SetupPage(paeCore,pageId,startAddr,endAddr,remapAddr);
            if(result != cEcNoError) return result;
        }
        PaeSet = TRUE;
    }
    testAddr = (uint64_t)(argv[0]);
    testAddr = ((testAddr << 32) | (uint64_t)(argv[1]));
    Debug_Log(cLogMonitor, cLogInfo,("Write Address %x%x , %x_%x,data:%x\n",argv[0],argv[1],U64_TO_U32_H(testAddr),U64_TO_U32_L(testAddr),argv[2]));

    if(testAddr < DDRPhAddr)
    {
        Debug_Log(cLogMonitor, cLogInfo,("Not in DRAM physical range\n"));
    }

    pageId = (testAddr - DDRPhAddr) / oneGBSize;
    dramAddr = (testAddr - DDRPhAddr) % oneGBSize + startAddr;
    HalPae_PageEnable(paeCore,pageId,TRUE);
    readPattern = MemReadU32(dramAddr);
    HalPae_PageEnable(paeCore,pageId,FALSE);
    Debug_Log(cLogMonitor, cLogInfo,("PageId %d ,address:%x , DATA:%x\n",pageId,dramAddr,readPattern));
    return result;
}

static Error_t CmdDramshowDramClock(uint32_t argc, const uint32_t argv[])
{
    Dram_DumpAllTrainData();
    return cEcNoError;
}

static Error_t CmdDramFullTraining(uint32_t argc, const uint32_t argv[])
{
    Error_t result = cEcNoError;
    result = Dram_CommonTraining(cDDRTrainingVrefDllSweep,TRUE);
    return result;
}

static Error_t CmdDramLargeTest(uint32_t argc, const uint32_t argv[])
{
    return Dram_FullTest(DIRECT_DRAM_ADDR,DRAM_PHYSICAL_ADDRESS,argv[0]);
}

static Error_t CmdDramEccTest(uint32_t argc, const uint32_t argv[])
{
    uint32_t pattern = argv[0],errorData = argv[1];

    D_PRINTF("[DRAM] Write pattern : %x ,error pattern : %x\n",pattern,errorData);
    MemWriteU32(DRAM_TEST_ADDR,pattern);
    MemEcc_DdrTest(errorData);
    return cEcNoError;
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
        NvmeMi_RecvMsgHandler(cSmbus, &gMiMgr[cSmbus]);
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
