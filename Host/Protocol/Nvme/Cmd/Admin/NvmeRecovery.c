/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "DebugDump.h"
#include "FirmwareImage.h"
#include "SysInfo.h"
#include "MemoryMapShared.h"
#include "HostAdminVar.h"
#include "SerialFlash.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data prototype
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
#if (NVME_RECOVERY_ENABLE == ENABLE)
DRAM_CODE void NvmeCmd_Recovery(HostAdminCmdCtx_t* pHostCmd)
{
    BootRomHeader_t *BootRomHeader;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    U32     address, numberOfBytes;
    U16     sectorQIStart = SFH_SECTOR(QUICK_IDX);
    U16     sectorQICnt   = SFH_SECTOR_CNT(QUICK_IDX);
    U16     sectorFWStart = SFH_SECTOR(FW);
    U16     sectorFWCnt   = SFH_SECTOR_CNT(FW);
    U8      fwSlot, retry = sectorQICnt;
    U8*     pFwBuffer = NULL;
    bool    success = false;
    Error_t error = cEcNoError;

    if (SYSINFO->d.Header.d.MainHeader.d.dwTag == SI_TAG_SYSINFO)
    {
        Debug_Log(cLogNvme, cLogInfo,("Check latest FW in SyIn...\n"));

        fwSlot = SYSINFO->d.MiscData.d.FwSlot.activeFwSlot - 1;
        pFwBuffer    = (uint8_t*)&SYSINFO->d.Firmware.all[SI_FW_SIZE * fwSlot];
        address = sectorFWStart * SFLASH_SIZE_SECTOR;
        success = FirmwareImage_CheckFwCrc(pFwBuffer);
        if (success == true)
        {
            // program Main
            BootRomHeader = (BootRomHeader_t*)pFwBuffer;
            numberOfBytes = BootRomHeader->blockSize + BootRomHeader->sourceAddress;
            numberOfBytes = numberOfBytes + 4; // Program crc32
            Debug_Log(cLogNvme, cLogError,("numberOfBytes|%x\n", numberOfBytes));
            Debug_Log(cLogFwImage, cLogError,("Address|%x FwBuffer|%x\n", address, pFwBuffer));
            error = FirmwareImage_SaveToNor(address, (uint8_t*)pFwBuffer, numberOfBytes);
            if(error!=cEcNoError)
            {
                Debug_Log(cLogNvme, cLogError, ("Program lastest FW to NOR Fail|0x%X\n", error));
                // Debug_Log(cLogNvme, cLogInfo,("Root Pointer Clear Fail\n"));
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInternalDeviceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
                }
        }
        else
        {
            Debug_Log(cLogNvme, cLogError,("FwImage[%d] Crc32 check fail...\n", fwSlot + 1));
            // Debug_Log(cLogNvme, cLogInfo,("Root Pointer Clear Fail\n"));
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInternalDeviceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }

    }

    // Clear all Quick Idx
    while (retry > 0)
    {
        error = HalSflash_EraseSector(deviceId, (sectorQIStart) * SFLASH_SIZE_SECTOR, sectorQICnt, SYSINFO_NOR_PROG_RETRYCNT, pSfDevices);
        if (error == cEcNoError)
        {
            smSrsVucInfo.operationMode = RW_MODE;
            Debug_Log(cLogNvme, cLogInfo,("Erase All QI Sectors Success\n"));
            break;
        }
        else
        {
            Debug_Log(cLogNvme, cLogInfo,("Erase All QI Sectors Fail, Retry\n"));
            retry--;
        }
    }
    // error Erasehandling
    if(error!=cEcNoError)
    {
        Debug_Log(cLogNvme, cLogInfo,("Erase All QI Sectors Fail\n"));
        // Debug_Log(cLogNvme, cLogInfo,("Root Pointer Clear Fail\n"));
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInternalDeviceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    DebugDump_Recovery(true);
    // DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);
    // smDebugDumpInfo.killSysInfo = true;
    // DebugDump_MiniDumpNorWrite((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 1, 0);
    Debug_Log(cLogNvme, cLogInfo,("Change to R/W mode\n"));

    if ((pHostCmd->miFlag) && (pHostCmd->ctx.error == cEcNoError))
    {
        TransferMiResp(pHostCmd, NULL, 0x0);
    }
}
#endif