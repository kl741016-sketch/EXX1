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

#include "HalDsm.h"
#include "SharedVarsSoc.h"
#include "FirmwareInformation.h"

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
static uint8_t* MfCmdReboot(uint8_t *buffer, uint32_t length);
static uint8_t* MfCmdDownloadFW(uint8_t *buffer, uint32_t length);
static uint8_t* MfCmdVersionInformation(uint8_t *buffer, uint32_t length);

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
    { 0xB5,       MfCmdVersionInformation,              0x08,       0x00},       // B5
    { 0xB8,       MfCmdReboot,                          0x08,       0x08},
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
extern uint8_t respBuffer[MST_RESP_BUFFER_SIZE];
extern NfInfo_t gNfInfo;
uint32_t *MFGWriteBuffAddr = NULL;
uint16_t WiringFailIdx;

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

    // cMFCmd_FwSignatureChkErr
    // cMFCmd_FwUpdtErr
    // cMFCmd_FwDecryptionErr
    pResp->status    = status;
    pResp->subStatus = 0;
    pResp->length    = 0x10;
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

    // Version information – 48 bytes long string
    // pVersion += 48;
    // Internal version number
    MEM_COPY((void*)pVersion, (void*)pFwInfo->firmwareRevision, 14);
    pVersion += 14;
    // External version number
    pVersion += 20;
    // SVN path
    // pVersion += 20;
    // SVN revision
    MEM_COPY((void*)pVersion, (void*)pFwInfo->svnRevision, 6);
    pVersion += 6;

    pResp->status    = cMFCmd_Sucess;
    pResp->subStatus = 0;
    pResp->length    = (uint32_t)(pVersion - respBuffer);

    return respBuffer;
}
