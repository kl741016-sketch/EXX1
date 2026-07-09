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
#include "HalSflash.h"
#include "TargetRef.h"
#include "Debug.h"
#include "Xmodem.h"
#include "FirmwareConfig.h"
#include "LoaderFirmwareImage.h"
#include "MstTool.h"
#include "MemAlloc.h"
#include "TimBlock.h"
#include "SerialFlash.h"
#include "MemIo.h"
#include "HalApb.h"
#include "TargetRef.h"
#include "TimBlock.h"
#include "tar.h"
#include "Mathematics.h"
#include "FirmwareImage.h"
#include "ProtocolProcessorIpc.h"

#include "HalDsm.h"
#include "SharedVarsSoc.h"
#include "FirmwareInformation.h"

#include "MonMstCmd.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"

#include "ScreeningParameter.h"
#include "DeviceProperty.h"
#include "NamingRule.h"
#include "FirmwareRevision.h"
#include "Aging.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/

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
static uint8_t * MfCmdReboot(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdDownloadFW(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdReadMNTData(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdVersionInformation(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdMst2FactoryRom(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdWriteProductInformation(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdReadProductInformation(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdWriteScreeningParameter(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdEraseScreeningParameterLog(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdEOLDoneCnt(uint8_t *buffer, uint32_t length);
static uint8_t * MfCmdReadAgingOneTimeInitStep(uint8_t *buffer, uint32_t length);
/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// For release, only available command
/// inLength & outlength :
///    - 0x00 : variable
///    - 0xXX : fixed
const tMF_CMD_TBL MfCmdList[] =
{
    { 0x30,       MfCmdDownloadFW,                      0x00,       0x00},       // 30
    { 0xB0,       MfCmdWriteScreeningParameter,         0x2008,     0x00},       // B0
    { 0xB1,       MfCmdWriteProductInformation,         0x100,      0x00},       // B1
    { 0xB2,       MfCmdReadProductInformation,          0x08,       0x00},       // B2
    { 0xB3,       MfCmdReadMNTData,                     0x08,       0x100008},   // B3
    { 0xB4,       MfCmdEraseScreeningParameterLog,      0x08,       0x10},
    { 0xB5,       MfCmdVersionInformation,              0x08,       0x00},       // B5
    { 0xB6,       MfCmdMst2FactoryRom,                  0x08,       0x08},       // B6
    { 0xB7,       MfCmdEOLDoneCnt,                      0x08,       0x00},       // B7
    { 0xB8,       MfCmdReboot,                          0x08,       0x08},
    { 0xB9,       MfCmdReadAgingOneTimeInitStep,        0x08,       0x00}, 
};

/// Manufacture command numbers.
const uint32_t cNumberOfMfCommands = (sizeof(MfCmdList) / sizeof(tMF_CMD_TBL));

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
// extern uint8_t respBuffer[MST_RESP_BUFFER_SIZE];
extern uint8_t* respBuffer;
extern NfInfo_t gNfInfo;

uint32_t *MFGWriteBuffAddr = NULL;
uint16_t WiringFailIdx;
uint32_t gAgTlcErrorNum;

static uint8_t * MfCmdReboot(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    
    Debug_Log(cLogMonitor, cLogInfo,("\nReboot now\n"));
    HalTimer_DelayMsec(100);   /// Wait for log out.
    HalCpu_Reboot();

    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x08;
    return respBuffer;
}

static uint8_t* MfCmdDownloadFW(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    Error_t error = cEcNoError;
    uint8_t* pFwBuffer = NULL;
    uint32_t imageSize;
    DfwActFlag_t  fwActFlag;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);

    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);

    pFwBuffer = (uint8_t*)buffer + sizeof(tMF_CMD_Hdr);
    // pFwBuffer = (uint8_t*)HW_DDR_R8DWFW_ADDR + sizeof(tMF_CMD_Hdr);
    imageSize = length - sizeof(tMF_CMD_Hdr);

    fwActFlag.b.slot        = DFW_NVME_SLOT1;
    fwActFlag.b.nandProgram = DISABLE;
    fwActFlag.b.forceUpdate = ENABLE;
    fwActFlag.b.download    = ENABLE;
    fwActFlag.b.bootNewFw   = ENABLE;
    fwActFlag.b.fwSignCheck = DISABLE;
    fwActFlag.b.allUpdate   = ENABLE;
    // Debug_BufferOutCtrl(ENABLE);
    #if (_GENERATION_ != GENERATION_VAIL_E1L)
    if(pFwCfg->ddrInfo.status != DRAM_INIT_INDICATOR_GOOD)
    {
        status = cMFCmd_FwUpdtErr;
        // D_PRINTF("[HMOD] Dram Init Fail|%X o_O\n", error);
        error  = cEcHalDramInitFail;
        // return;
    }
    #endif

    /// Receiving firmware by Uart.
    if (error == cEcNoError)
    {
        error = FirmwareImage_Download(pFwBuffer, imageSize, &fwActFlag, NULL);
    }

    if (error != cEcNoError)
    {
        // D_PRINTF("[HMOD] Fail|%X o_O\n", error);
        status = cMFCmd_FwUpdtErr;
    }
    else
    {
        #if (NAND_BOOT_ENABLE == TRUE)
        TimerTick_t lastTick;
        #if ((AGING_MST_UART_ENABLE == TRUE) && CHK_FW_TYPE(FW_AGING))

        smMsfFwUpdate = SYSINFO_FW_UPDATE_PROC;
        // /// Need Add Ipcc for Sysinfo Host <-> Lut Case
        // MsgMon_t msg;
        // uint32_t result;
        // MEM_CLR((void*)&msg, sizeof(msg));
        // MSG_SET_HEADER(msg, 0, cIpcOpcLutSysInfo, 0, 0);

        // if (fwActFlag.b.nandProgram == ENABLE) msg.param[0] = SI_AREA_FIRMWARE;
        // else                                   msg.param[0] = SI_AREA_MISC;

        // msg.param[1] = SYSINFO_WRITE;    // SYSINFO_WRITE
        // msg.param[2] = SI_SYNC_BY_UART; // SI_SYNC_BY_UART

        uint32_t syncArea = (fwActFlag.b.nandProgram == ENABLE) ? SI_AREA_FIRMWARE : SI_AREA_MISC;

        if( SyIn_Synchronize(syncArea, SYSINFO_WRITE, SI_SYNC_BY_AGING, SI_REQUEST_DEFAULT_ID, NULL, TRUE) != cEcNoError)
        {
            Debug_Log(cLogFwImage, cLogDebug, ("[HMOD] Null Msg\n"));
            status = cMFCmd_FwUpdtErr;
        }
        else
        {
            lastTick = HalTimer_ReadGlobalTimerTick();
            while(smMsfFwUpdate == SYSINFO_FW_UPDATE_PROC)
            {
                if(smMsfFwUpdate == SYSINFO_FW_UPDATE_DONE) break;
                else if(HalTimer_GetElapsedTimeMsec(lastTick) > 10000)
                {
                    status = cMFCmd_FwUpdtErr;
                    break;
                }
            }
        }


        #endif
        // TODO: Add Wait Done
        Debug_Log(cLogFwImage, cLogDebug, ("[HMOD] Synchronize SI message|0x%x\n", status));
        #endif
    }

    // cMFCmd_FwSignatureChkErr
    // cMFCmd_FwUpdtErr
    // cMFCmd_FwDecryptionErr
    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x10;
    // Debug_Log(cLogFwImage, cLogInfo, ("[DOWN] status|0x%x length|0x%x\n", pResp->status, pResp->length));
    // Debug_BufferOutCtrl(DISABLE);
    return respBuffer;
}

static uint8_t* MfCmdWriteProductInformation(uint8_t *buffer, uint32_t length)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint8_t  i;
    uint16_t did, vid, sdid, svid;
    uint32_t wetlccnt = 0;
    uint32_t maxdefectfirst = 0;
    uint32_t maxdefect = 0;
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    tMF_WPI_CMD_Hdr *pCmd = (tMF_WPI_CMD_Hdr*)buffer;

    gDeviceproperty       = (DeviceProperty_t*) (HW_DDR_R8DP_ADDR);
    uint32_t dpbuffer     = (uint32_t) gDeviceproperty;
    uint32_t size         = sizeof(DeviceProperty_t);


    if ((pCmd->subCmd != 0) || pCmd->length != 0x100 || pCmd->signature != 0xA5)
    {
        if(pCmd->length != 0x100)
        {
            status = cMFCmd_CommandParamSizeIllegal;
        }
        else
            status = cMFCmd_InvalidCommand;
        pResp->status    = status;
        pResp->subStatus = 0;
        pResp->length    = 0x08;
        return respBuffer;
    }

    uint8_t chksum = 0;
    uint8_t* pData = (uint8_t*) pCmd;
    for (i = 0; i < (sizeof(tMF_WPI_CMD_Hdr) - sizeof(uint8_t)); i++)
    {
        chksum = (chksum + *pData) & 0xFF;
        pData++;
    }
    chksum = ((~chksum & 0xFF) + 1);
    if((chksum == pCmd->chksum) && (pCmd->signature == 0xA5))
    {
        if(pCmd->modifyflag)
        {
            if(pCmd->flag.firmwarename)
            {
                memcpy((uint8_t*)gDeviceproperty->productInfo.manufacturerName.manufacturerName, pCmd->firmwarename, sizeof(pCmd->firmwarename));
            }
            if(pCmd->flag.modelname)
            {
                memcpy((uint8_t*)gDeviceproperty->productInfo.controlModelNumber.controlModelNumber, pCmd->modelname, sizeof(pCmd->modelname));
            }
            if(pCmd->flag.serialnumber)
            {
                memcpy((uint8_t*)gDeviceproperty->productInfo.serialNumber.serialNumber, pCmd->serialnumber, sizeof(pCmd->serialnumber));
            }
            if(pCmd->flag.pcieDID)
            {
                did = 0;
                for(i = 0; i < sizeof(uint16_t); i++)
                {
                    did |= (uint16_t)(pCmd->pcieDID[i]<< i * 8);
                }
                gDeviceproperty->productInfo.massStoragePcieDeviceID.pcieDeviceID = did;
            }
            if(pCmd->flag.pcieVID)
            {
                vid = 0;
                for(i = 0; i < sizeof(uint16_t); i++)
                {
                    vid |= (uint16_t)(pCmd->pcieVID[i]<< i * 8);
                }
                gDeviceproperty->productInfo.massStoragePcieVendorID.pcieVendorID = vid;
            }
            if(pCmd->flag.pciesubsystemID)
            {
                sdid = 0;
                for(i = 0; i < sizeof(uint16_t); i++)
                {
                    sdid |= (uint16_t)(pCmd->pciesubsystemID[i]<< i * 8);
                }
                gDeviceproperty->productInfo.massStoragePcieSubsystemID.pcieSubsystemID = sdid;
            }
            if(pCmd->flag.pciesubsystemVID)
            {
                svid = 0;
                for(i = 0; i < sizeof(uint16_t); i++)
                {
                    svid |= (uint16_t)(pCmd->pciesubsystemVID[i]<< i * 8);
                }
                gDeviceproperty->productInfo.massStoragePcieSubsystemVendorID.pcieSubsystemVendorID = svid;
            }
            if(pCmd->flag.eui64)
            {
                for(i = 0;i < sizeof(uint64_t); i++)
                {
                    gDeviceproperty->productInfo.eui64.eui_64[i] = pCmd->eui64[i];
                }
            }
            if(pCmd->flag.totalNVMeCapacity)
            {
                for(i = 0;i < sizeof(uint64_t); i++)
                {
                    gDeviceproperty->capacityInfo.totalNVMCapacity |= (uint64_t)(pCmd->totalNVMeCapacity[i])<< (i * 8);
                }
            }
            if(pCmd->flag.thfbLBBlk)
            {
                for(i = 0; i < sizeof(uint16_t); i++)
                {
                    maxdefectfirst |= (uint16_t)(pCmd->thfbLBBlk[i]<< i * 8);
                }
                gDeviceproperty->nandReliabiltyInfo.maxDefectNumberAtFirst = maxdefectfirst;
            }
            if(pCmd->flag.thLBBlk)
            {
                for(i = 0; i < sizeof(uint16_t); i++)
                {
                    maxdefect |= (uint16_t)(pCmd->thLBBlk[i]<< i * 8);
                }
                gDeviceproperty->nandReliabiltyInfo.maxDefectNumber = maxdefect;

            }
            if(pCmd->flag.limitWEcnt)
            {
                for(i = 0; i < sizeof(uint32_t); i++)
                {
                    wetlccnt |= (uint32_t)(pCmd->limitWEcnt[i]<< i * 8);
                }
                gDeviceproperty->nandReliabiltyInfo.maxCount = wetlccnt;

            }
            if(pCmd->flag.hostIFspeed)
            {
                gDeviceproperty->functionalityOption.hostIFSpeed = pCmd->hostIFspeed;
            }
            if(pCmd->flag.numofPCIeLane)
            {
                gDeviceproperty->functionalityOption.pcieLanesNum = pCmd->numofPCIeLane;
            }
            if(pCmd->flag.boardVariation)
            {
                gDeviceproperty->productInfo.boardVariation = pCmd->boardVariation;
            }
            if(pCmd->flag.PCBSN)
            {
                memcpy((uint8_t*)gDeviceproperty->productInfo.pcbSN.pcbSerialNumber, pCmd->PCBSN, sizeof(PCBSerialNumber_t));
            }
        }
    }
    else status = cMFCmd_InvalidCommand;


    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x08;
    D_PRINTF("%d %d\n", pResp->status, status);
    if(status == cMFCmd_Sucess) devProp_Write(deviceId, dpbuffer, size, pSfDevices);
    return respBuffer;
}

static uint8_t* MfCmdReadProductInformation(uint8_t *buffer, uint32_t length)
{
    uint32_t i;
    MfCmdSts_t status  = cMFCmd_Sucess;
    uint32_t bitnumber;
    uint32_t datalength;
    tMF_CMD_Hdr *pCmd  = (tMF_CMD_Hdr*)buffer;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    gDeviceproperty    = (DeviceProperty_t*) (HW_DDR_R8DP_ADDR);

    if ((pCmd->subCmd > 31) || (pCmd->length != 8))
    {
        if (pCmd->length != 8) status = cMFCmd_CommandParamSizeIllegal;
        else status = cMFCmd_InvalidCommand;

        pResp->status    = status;
        pResp->subStatus = 0;
        pResp->length    = 0x08;
        return respBuffer;
    }

    bitnumber = pCmd->subCmd;
    switch (bitnumber)
    {
        case cFirmwareName:
            MEM_COPY((void*)&respBuffer[MST_RESP_OFFSET], (void*)gDeviceproperty->productInfo.manufacturerName.manufacturerName, sizeof(ManufacturerName_t));
            pResp->length = 0x08 + sizeof(ManufacturerName_t);
            break;
        case cModelNumber:
            MEM_COPY((void*)&respBuffer[MST_RESP_OFFSET], (void*)gDeviceproperty->productInfo.controlModelNumber.controlModelNumber, sizeof(ControlModelNumber_t));
            pResp->length = 0x08 + sizeof(ControlModelNumber_t);
            break;
        case cSerialNumber:
            MEM_COPY((void*)&respBuffer[MST_RESP_OFFSET], (void*)gDeviceproperty->productInfo.serialNumber.serialNumber, sizeof(gDeviceproperty->productInfo.serialNumber.serialNumber));
            pResp->length = 0x08 + sizeof(gDeviceproperty->productInfo.serialNumber.serialNumber);
            break;
        case cPCIeDeviceID:
            for(i = 0; i < sizeof(gDeviceproperty->productInfo.massStoragePcieDeviceID.pcieDeviceID); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = gDeviceproperty->productInfo.massStoragePcieDeviceID.pcieDeviceID >> (i * 8);
            }
            pResp->length = 0x08 + sizeof(uint16_t);
            break;
        case cPCIeVendorID:
            for(i = 0; i < sizeof(gDeviceproperty->productInfo.massStoragePcieVendorID.pcieVendorID); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = gDeviceproperty->productInfo.massStoragePcieVendorID.pcieVendorID >> (i * 8);
            }
            pResp->length = 0x08 + sizeof(uint16_t);
            break;
        case cPCIeSubsystemID:
            for(i = 0; i < sizeof(gDeviceproperty->productInfo.massStoragePcieSubsystemID.pcieSubsystemID); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = gDeviceproperty->productInfo.massStoragePcieSubsystemID.pcieSubsystemID >> (i * 8);
            }
            pResp->length = 0x08 + sizeof(uint16_t);
            break;
        case cPCIeSubsystemVecdorID:
            for(i = 0; i < sizeof(gDeviceproperty->productInfo.massStoragePcieSubsystemVendorID.pcieSubsystemVendorID); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = gDeviceproperty->productInfo.massStoragePcieSubsystemVendorID.pcieSubsystemVendorID >> (i * 8);
            }
            pResp->length = 0x08 + sizeof(uint16_t);
            break;
        case cEUI64:
            for(i = 0;i < sizeof(uint64_t); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = gDeviceproperty->productInfo.eui64.eui_64[i];
            }
            pResp->length = 0x08 + sizeof(uint64_t);
            break;
        case cTotalNVMeCapacity:
            for(i = 0;i < sizeof(uint64_t); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = (gDeviceproperty->capacityInfo.totalNVMCapacity >> (i * 8)) % 256;
            }
            break;
            pResp->length = 0x08 + sizeof(uint64_t);
            break;
        case cThfbLBBlk:
            for(i = 0; i < sizeof(uint16_t); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = (gDeviceproperty->nandReliabiltyInfo.maxDefectNumberAtFirst >> (i * 8)) % 256;
            }
            pResp->length = 0x08 + sizeof(uint16_t);
            break;
        case cThLBBlk:
            for(i = 0; i < sizeof(uint16_t); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = (gDeviceproperty->nandReliabiltyInfo.maxDefectNumber >> (i * 8)) % 256;
            }
            pResp->length = 0x08 + sizeof(uint16_t);
            break;
        case cLimitWETLCCnt:
            for(i = 0; i < sizeof(uint32_t); i++)
            {
                respBuffer[MST_RESP_OFFSET + i] = (gDeviceproperty->nandReliabiltyInfo.maxCount >> (i * 8) % 256); // 10000
            }
            pResp->length = 0x08 + sizeof(uint32_t);
            break;
        case cHostIFSpeed:
            respBuffer[MST_RESP_OFFSET] = gDeviceproperty->functionalityOption.hostIFSpeed; // 0x05
            pResp->length = 0x08 + sizeof(uint8_t);
            break;
        case cNumPCIeLane:
            respBuffer[MST_RESP_OFFSET] = gDeviceproperty->functionalityOption.pcieLanesNum; // 0x04
            pResp->length = 0x08 + sizeof(uint8_t);
            break;
        case cBoardVariation:
            respBuffer[MST_RESP_OFFSET] = gDeviceproperty->productInfo.boardVariation; // 0xff
            pResp->length = 0x08 + sizeof(uint8_t);
            break;
        case cPCBSN:
            MEM_COPY((void*)&respBuffer[MST_RESP_OFFSET], (void*)gDeviceproperty->productInfo.pcbSN.pcbSerialNumber, sizeof(PCBSerialNumber_t));
            pResp->length = 0x08 + sizeof(PCBSerialNumber_t);
            break;
        default:
            status = cMFCmd_CanNotExecuteCommand;
            break;
    }

    pResp->status    = status;
    pResp->subStatus = 0;

    return respBuffer;
}

static uint8_t* MfCmdReadMNTData(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_CMD_Hdr *pCmd = (tMF_CMD_Hdr*)buffer;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    MEM_CLR(pResp, MBYTE);
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Log_Format_t* pLog_Format;
    uint32_t addr;
    pLog_Format = (Log_Format_t*) DDR_AllocBuffer("LogFormat", sizeof(Log_Format_t), 8);
    addr = (uint32_t)pLog_Format;
    if (pLog_Format == NULL)
    {
        gAgTlcErrorNum = NAND_SCREEN_TLC_ERRORLOGNUM;
    }
    else
    {
        if ((HalSflash_Aging_Read(deviceId, (void*)addr, SFH_LF_BYTE, sizeof(Log_Format_t), pSfDevices ) == cEcNoError))
        {
            gAgTlcErrorNum = pLog_Format-> Screening_Execution_Log_Table_Information.Life_End_Test_TLC_Error_Num;
        }
        else
        {
            gAgTlcErrorNum = NAND_SCREEN_TLC_ERRORLOGNUM;
        }
    }
    // HalSflash_Read(deviceId, (void*)(&gAgTlcErrorNum), SFH_LF_START + 8856 + 8 * sizeof(uint32_t), sizeof(uint32_t), pSfDevices);

    if(pCmd->subCmd == 0)
    {
        status = LF_Read((uint8_t*)pResp,gAgTlcErrorNum);
    }
    else
    {
        status    = cMFCmd_InvalidCommand;
        pResp->subStatus = 0;
        pResp->length    = 0x08;
    }
    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = sizeof(Log_Format_t) + 0x08 - (sizeof(NAND_Error_Log_t) * (NAND_SCREEN_TLC_ERRORLOGNUM - gAgTlcErrorNum));
    return respBuffer;
}

static uint8_t* MfCmdVersionInformation(uint8_t *buffer, uint32_t length)
{
    uint32_t ii;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    uint8_t *pVersion  = (uint8_t*)&respBuffer[MST_RESP_OFFSET];
    FirmwareInformation_t *pFwInfo;

    pFwInfo = FirmwareInformation_GetFirmwareInfoPtr();
    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);

    // External version number // 8 bytes
    MEM_COPY((void*)pVersion, (void*)pFwInfo->firmwareRevision, 8);
    pVersion += 8;
    // SVN revision
    // MEM_COPY((void*)pVersion, (void*)pFwInfo->svnRevision, 10);
    // pVersion += 10;

    pResp->status    = cMFCmd_Sucess;
    pResp->subStatus = 0;
    pResp->length    = (uint32_t)(pVersion - respBuffer);

    return respBuffer;
}

static uint8_t* MfCmdMst2FactoryRom(uint8_t *buffer, uint32_t length)
{
    uint32_t ii, address, retryCount, numOfSectors;
    MfCmdSts_t status  = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t error = cEcNoError;

    // 1. clear spi
    retryCount = 3;
    error = HalSflash_EraseChip(deviceId, retryCount, pSfDevices, CHIP_ERASE_TIMEOUT_US);

    if (error != cEcNoError)
    {
        status = cMFCmd_CanNotExecuteCommand;
        Debug_Log(cLogMonitor, cLogInfo, ("CmdEraseAllSflash failed (%X)\n", error));
    }

    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x08;

    return respBuffer;
}

static uint8_t* MfCmdWriteScreeningParameter(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status  = cMFCmd_CanNotExecuteCommand;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    tMF_CMD_Hdr *pCmd = (tMF_CMD_Hdr*)buffer;
    uint8_t *pSpbuffer = (uint8_t*)buffer + sizeof(tMF_CMD_Hdr);

    if(pCmd->subCmd == 0)
    {
        status = SP_Write(pSpbuffer);
    }
    else
        status = cMFCmd_InvalidCommand;

    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x8;
    return respBuffer;
}

static uint8_t* MfCmdEraseScreeningParameterLog(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status = cMFCmd_CanNotExecuteCommand;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    tMF_CMD_Hdr *pCmd = (tMF_CMD_Hdr*)buffer;

    if((pCmd->subCmd) & (BIT(0))||(pCmd->subCmd) & (BIT(1)))
    {
        if((pCmd->subCmd) & (BIT(0)))
        {
            if(SP_erase() == cEcNoError)
                status    = cMFCmd_Sucess;
            else
                status    = cMFCmd_SflashErFail;
        }
        if((pCmd->subCmd) & (BIT(1)))
        {
            if(LF_erase() == cEcNoError)
                status    = cMFCmd_Sucess;
            else
                status    = cMFCmd_SflashErFail;
        }
    }
    else
        status = cMFCmd_InvalidCommand;


    MEM_CLR(pResp, MST_RESP_BUFFER_SIZE);
    pResp->status = status;
    pResp->subStatus = 0;
    pResp->length    = 0x8;
    return respBuffer;
}
static uint8_t* MfCmdEOLDoneCnt(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t eolCnt;
    if(HalSflash_Aging_Read(deviceId, (void*)&respBuffer[MST_RESP_OFFSET], SFH_EOLLOOP_BYTE, sizeof(AgNorData_t), pSfDevices) != cEcNoError)
    {
        status = cMFCmd_ReadEOlDataFail;
    }

    pResp->status = status;
    pResp->subStatus = 0;
    pResp->length    = sizeof(tMF_RES_Hdr) + sizeof(tMF_EOL_Hdr);
    return respBuffer;
}

static uint8_t* MfCmdReadAgingOneTimeInitStep(uint8_t *buffer, uint32_t length)
{
    MfCmdSts_t status = cMFCmd_Sucess;
    tMF_RES_Hdr *pResp = (tMF_RES_Hdr*)respBuffer;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    AgNorData_t gAgNorData = {0};

    if(HalSflash_Aging_Read(deviceId, (void*)&respBuffer[MST_RESP_OFFSET], SFH_EOLLOOP_BYTE, sizeof(AgNorData_t), pSfDevices) != cEcNoError)
    {
        status = cMFCmd_ReadAgOTIStepFail;
    } 
    pResp->status = status;
    pResp->subStatus = 0;
    pResp->length    = sizeof(tMF_RES_Hdr) + sizeof(AgNorData_t);
    return respBuffer;
}