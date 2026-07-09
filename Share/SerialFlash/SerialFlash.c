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
//=============================================================================
//!
//! @file   SerialFlash.c
//! @brief  Manages serial flash memory
//!
//=============================================================================

#include "MemorySection.h"
#if _CLUSTER_ == 2
    MODULE_SECTION_DRAM
#endif
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "HalSflash.h"
#include "SerialFlash.h"
#include "Debug.h"
#include "MemIo.h"
#include "MemoryMapR8.h"
#include "MemorySection.h"
#include "Mathematics.h"
#include "MemAlloc.h"

static const SfDeviceCmdAndAttrTable_t gSfDevices =
{
    // 0,    1,    2,    3,    4,    5,    6,    7,    8,    9,   10,   11,   12,   13,   14,   15,     16,     17      18,     19,
    0x03, 0x05, 0x01, 0x07, 0x10, 0x06, 0x04, 0x02, 0x0B, 0x08, 0x20, 0x52, 0xD8, 0xC7, 0x9F, 0xC2, 0x2817, 0x4000, 0x1000,  false,      ///<  MX 25R6435F : 64Mb
};

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
SfDeviceCmdAndAttrTable_t *SerailFlash_GetDeviceTable(void)
{
    SfDeviceCmdAndAttrTable_t *pDevicePtr;
    pDevicePtr = (SfDeviceCmdAndAttrTable_t *)&gSfDevices;
    return (pDevicePtr);
}

uint32_t SerialFlash_Copy(uint32_t srcAddr, uint32_t dstAddr, uint32_t size)
{
    SfDeviceIndex_t              deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t count, retry = 3, sizeTmp;
    Error_t error = cEcNoError;
    uint8_t pBuffer[SFLASH_SIZE_PAGE];

    // erase destination
    if(((dstAddr % BLOCK_SIZE_64K) == 0) && ((size % BLOCK_SIZE_64K) == 0) && (size >= BLOCK_SIZE_64K))
    {
        count = size / BLOCK_SIZE_64K;
        error = HalSflash_Erase64KBlock(deviceId, dstAddr, count, retry, cWaitForCompletion, pSfDevices);
    }
    else if(((dstAddr % BLOCK_SIZE_32K) == 0) && ((size % BLOCK_SIZE_32K) == 0) && (size >= BLOCK_SIZE_32K))
    {
        count = size / BLOCK_SIZE_32K;
        error = HalSflash_Erase32KBlock(deviceId, dstAddr, count, retry, cWaitForCompletion, pSfDevices);
    }
    else
    {
        count = size / SFLASH_SIZE_SECTOR;
        error = HalSflash_EraseSector(deviceId, dstAddr, count, retry, pSfDevices);
    }

    if(error == cEcNoError)
    {
        // Copy src to dst
        while(size && retry)
        {
            sizeTmp = (size > SFLASH_SIZE_PAGE) ? SFLASH_SIZE_PAGE : size;
            if ((error = HalSflash_Read(deviceId, pBuffer, srcAddr, sizeTmp, pSfDevices)) == cEcNoError)
            {
                if ((error = HalSflash_Program(deviceId, (void*)pBuffer, dstAddr, sizeTmp, pSfDevices)) == cEcNoError)
                {
                    if ((error = HalSflash_Compare(deviceId, (void*)pBuffer, dstAddr, sizeTmp, pSfDevices)) == cEcNoError)
                    {
                        retry    = 3;
                        size    -= sizeTmp;
                        srcAddr += sizeTmp;
                        dstAddr += sizeTmp;
                        continue;
                    }
                }
            }
            retry--;
            continue;
        }
    }

    if(error != cEcNoError)
    {
        // Debug Dump log // DebugDumpNote
    }
    return error;
}