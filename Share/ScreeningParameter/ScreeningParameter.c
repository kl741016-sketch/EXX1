#include <string.h>

#include "EVB_REF.h"
#include "BuildCommon.h"

#include "HalSflash.h"
#include "HalTimer.h"
#include "RegSpi.h"
#include "MemoryMapR8.h"
#include "Debug.h"
#include "SysInfoTypes.h"
#include "MemAlloc.h"
#include "MemIo.h"

#include "SharedVarsSoc.h"
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "Aging.h"//kevin
#endif
#include "ScreeningParameter.h"
#include "DeviceProperty.h"

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define SPI_BASE_ADDRESS                    (HW_SPI_ADDR)
#define NAME_EXECUTION_PARAMETER_SET    "DEFAULT PARAMETER SET"

ScreeningParameter_t*       gScreeningParameter;
Log_Format_t*               gLog_Format;

//-----------------------------------------------------------------------------
void ScreeningProp_OnetimeInit(void)
{
    gScreeningParameter = (ScreeningParameter_t *)DDR_AllocBuffer("Screen Param", sizeof(ScreeningParameter_t), 4);
    MEM_CLR(gScreeningParameter, ALIGN_CEIL(sizeof(ScreeningParameter_t), 4));
}
void ScreeningProp_AgingInit(void)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t addr = SFH_SP_BYTE;
    Error_t error = cEcNoError;

    gLog_Format = (Log_Format_t*) DDR_AllocBuffer("LogFormat", sizeof(Log_Format_t), 8);
    if (gLog_Format == NULL)
    {
        Debug_Log(cScreeningParameter, cLogError, ("Failed to allocate memory!!!\n"));
        return;
    }
    else
    {
        MEM_CLR(gLog_Format ,ALIGN_CEIL(sizeof(Log_Format_t) , 8));
    }
    gScreeningParameter = (ScreeningParameter_t*) DDR_AllocBuffer("ScreeningParameter", sizeof(ScreeningParameter_t), 8);
    if (gScreeningParameter == NULL)
    {
        Debug_Log(cScreeningParameter, cLogError, ("Failed to allocate memory!!!\n"));
        return;
    }
    else
    {
        MEM_CLR(gScreeningParameter ,ALIGN_CEIL(sizeof(ScreeningParameter_t) , 8));
    }

    HalSflash_Read(deviceId, (void*)gScreeningParameter, addr, sizeof(ScreeningParameter_t), pSfDevices);

    return;
}

#if (CHK_FW_TYPE(FW_MAF) || CHK_FW_TYPE(FW_AGING))
int SP_Write(uint8_t* pBuffer)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t addr = SFH_SP_BYTE;
    Error_t error = cEcNoError;
    // uint32_t size = sizeof(ScreeningParameter_t);
    uint32_t size = SFH_SP_COUNT * SFLASH_SIZE_SECTOR;
    MfCmdSts_t status = cMFCmd_Sucess;

    error = HalSflash_Program(deviceId, (void*)pBuffer, addr, size, pSfDevices);

    if(error != cEcNoError)
    {
        status = cMFCmd_SflashWrFail;
        return status;
    }
    HalSflash_Read(deviceId, (void*)gScreeningParameter, addr, 4, pSfDevices);
    if(gScreeningParameter->Signature != 0x50524353)
    {
        status = cMFCmd_SpSignInvalid;
        return status;
    }
    error = HalSflash_Compare(deviceId, (void*)pBuffer, addr, size, pSfDevices);
    if(error != cEcNoError)
    {
        status = cMFCmd_SflashCmpFail;
        return status;
    }
    return status;
}
Error_t SP_erase(void)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    uint32_t addr        = SFH_SP_BYTE;
    uint16_t retryCount       = 3;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t  error = cEcNoError;

    error = HalSflash_EraseSector(deviceId, addr, SFH_SP_COUNT, retryCount, pSfDevices);

    return error;
}
Error_t LF_erase(void)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    uint32_t addr        = SFH_LF_BYTE;
    uint16_t retryCount       = 3;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t  error = cEcNoError;

    error = HalSflash_AutoEraseBlock(deviceId, addr, SFH_LF_COUNT, retryCount, cWaitForCompletion, pSfDevices);

    return error;
}
#endif
#if CHK_FW_TYPE(FW_AGING)
int LF_Read(uint8_t* pBuffer,uint32_t TlcErrorNum)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t addr = SFH_LF_BYTE;
    Error_t error = cEcNoError;
    uint32_t size = sizeof(Log_Format_t) - (sizeof(NAND_Error_Log_t) * (NAND_SCREEN_TLC_ERRORLOGNUM - TlcErrorNum)) ;
    MfCmdSts_t status = cMFCmd_Sucess;

    error = HalSflash_Read(deviceId, (void*)(pBuffer+MST_RESP_OFFSET), addr, size, pSfDevices);

    if(error != cEcNoError)
    {
        status = cMFCmd_SflashRdFail;
        return status;
    }
    return status;
}
DRAM_CODE void Log_Write(void)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t addr = SFH_LF_BYTE;
    Error_t error;
    uint32_t size = sizeof(Log_Format_t);
    uint32_t retryCount = 3;

    gLog_Format->Signature = 0x4C524353;                 //Fixed Value: 0x4C524353 (Shown as "SCRL" by ASCII code)
    gLog_Format->Log_Format_Version = 0x00000002;        //Fixed Value: 0x00000002

    //gLog_Format->Screening_FW_Revision_Information.Firmware_ID = FW_REVISION;

    //gLog_Format->HW_Specific_Information.PCB_SN[0] = (uint32_t)gDeviceproperty->productInfo.serialNumber.serialNumber;
    //gLog_Format->HW_Specific_Information.WWN = gDeviceproperty->productInfo.boardVariation;
    //gLog_Format->HW_Specific_Information.OEM_ID = gDeviceproperty->productInfo.boardVariation;
    //gLog_Format->HW_Specific_Information.Device_Nominal_Form_Factor = gDeviceproperty->productInfo.boardVariation;
    gLog_Format->HW_Specific_Information.Controller_Model_Number[0] = (uint32_t)gDeviceproperty->productInfo.controlModelNumber.controlModelNumber;
    gLog_Format->HW_Specific_Information.Serial_Number[0] = (uint32_t)gDeviceproperty->productInfo.serialNumber.serialNumber;
    gLog_Format->HW_Specific_Information.Board_Variation = gDeviceproperty->productInfo.boardVariation;
    gLog_Format->HW_Specific_Information.ASIC_revision = 0x00; 

    //MEM_COPY(&gLog_Format->Screening_FW_Revision_Information.Firmware_ID[0],  (void*)&pImageHdr->firmwareInformation.firmwareRevision[0], 14);

    gLog_Format->Capacity_Information.SSD_Nominal_Capacity = gDeviceproperty->capacityInfo.nandCapacity;
    gLog_Format->Capacity_Information.DRAM_Capacity = gDeviceproperty->capacityInfo.dramCapacity;

    Debug_Log(cLogSerialFlash, cLogInfo, ("SFH_LF_BYTE Addr|%8X\n", addr));

    // while (retryCount--)
    // {
        if(HalSflash_Aging_AutoEraseBlock(deviceId, addr, SFH_LF_COUNT, retryCount, cWaitForCompletion, pSfDevices) == cEcNoError)
        {
            if(HalSflash_Aging_Program(deviceId, (void*)gLog_Format, addr, size, pSfDevices) == cEcNoError)
            {
                if(HalSflash_Aging_Compare(deviceId, (void*)gLog_Format, addr, size, pSfDevices) == cEcNoError)
                {
                    Debug_Log(cLogSerialFlash, cLogInfo, ("LF Write To NOR\n"));
                    error = cEcNoError;
                    // break;
                }
            }
        }
    // }

    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    if(error != cEcNoError) //kevin
    {
        gAgingLedMgr.Mode = AGING_LED_UPDSCREENLOGFAIL;
        #if (AGING_LED_CHAMBER == TRUE)
        gKIC_SelftestLEDRUN = FALSE;
        #else
        gKIC_SelftestLEDRUN = TRUE;
        #endif
    }
    #endif
    return;
}
#endif