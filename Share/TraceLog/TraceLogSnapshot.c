/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file  TraceLogSnapshot.c
//! @brief TraceLog module feature code
//!
//=============================================================================

/***********************************************************************************
 *                                                                                  *
 * Dependencies                                                                     *
 *                                                                                  *
 ***********************************************************************************/
#include "Debug.h"
#include "Cpu.h"
#include "MemIo.h"
#include "MemorySection.h"
#include "HalSflash.h"
#include "SerialFlash.h"
#include "TraceLogBlock.h"
#include "TraceLogSnapshot.h"
#include "TraceLogPub.h"
#include "TraceLogRecord.h"
#include "DebugDump.h"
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
#define TRACELOG_NOR_RETRYCNT   (3)
#define TRACELOG_INIT_CNT_SIZE  (4)
/***********************************************************************************
 *                                                                                  *
 * Private Function Declarations                                                    *
 *                                                                                  *
 ***********************************************************************************/

/***********************************************************************************
 *                                                                                  *
 * Private Variable Definitions                                                     *
 *                                                                                  *
 ***********************************************************************************/

/***********************************************************************************
 *                                                                                  *
 * Imported data proto-type without header include                                  *
 *                                                                                  *
 ***********************************************************************************/
extern TraceLogMngInfo_t    smTraceLogMngInfo;
extern TracelogSnapshot_t*  pTracelogSnapshot;

/***********************************************************************************
 *                                                                                  *
 * Imported function proto-type without header include                              *
 *                                                                                  *
 ***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Definitions                                                          *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
 *                                                                                  *
 * Public Function Definitions                                                      *
 *                                                                                  *
 ***********************************************************************************/

/**
    @brief Tracelog Snapshot write to Nor.

    @param[in] void

    @return     Error_t : 0:Success other:Error
**/
DRAM_CODE
Error_t TracelogSnapshot_NorWrite(void)
{
    Error_t                     err = cEcNoError;
    SfDeviceCmdAndAttrTable_t*  pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t                    offset     = 0;
    
    pTracelogSnapshot->info.serialNumber = smTraceLogMngInfo.serialNumber;
    pTracelogSnapshot->crc = CalcCrc32((uint8_t*)pTracelogSnapshot, sizeof(TracelogInfo_t));

    if (pTracelogSnapshot->adminMode) 
    {
        offset = SFLASH_SIZE_PAGE;
    }
    
    
    err |= HalSflash_Program(cSfDeviceIndex0, (void *)pTracelogSnapshot, (SFH_TRACE_BYTE + offset), (SFLASH_SIZE_PAGE - TRACELOG_INIT_CNT_SIZE), pSfDevices);
    err |= HalSflash_Compare(cSfDeviceIndex0, (void *)pTracelogSnapshot, (SFH_TRACE_BYTE + offset), (SFLASH_SIZE_PAGE - TRACELOG_INIT_CNT_SIZE), pSfDevices);
    HalSflash_Program(cSfDeviceIndex0, (void *)HW_DDR_M7WORKLOADLOG_ADDR, SFH_WORKLOADLOG_BYTE, HW_DDR_WORKLOADLOG_SIZE, pSfDevices);

    smTrCloseIpcFlag = false;
    pTracelogSnapshot->adminMode = false;

    Debug_Log(cLogTraceLog, cLogInfo, ("[TR] Nor Write|SN %d|Err %d|CRC %x|AdmminMode %d\n", pTracelogSnapshot->info.serialNumber, err, pTracelogSnapshot->crc, offset));
    Debug_Log(cLogTraceLog, cLogInfo, ("[TR] Slot0 Blk %x|Page %x\n", pTracelogSnapshot->info.wrProgBlkIdx[0], pTracelogSnapshot->info.wrBlkPageidx[0])                );
    Debug_Log(cLogTraceLog, cLogInfo, ("[TR] Slot1 Blk %x|Page %x\n", pTracelogSnapshot->info.wrProgBlkIdx[1], pTracelogSnapshot->info.wrBlkPageidx[1])                );
    
    return err;
}

/**
    @brief Tracelog Snapshot read from Nor.

    @param[in] void

    @return     Error_t : 0:Success other:Error
**/
DRAM_CODE
Error_t TracelogSnapshot_NorRead(void)
{
    Error_t                     res;
    SfDeviceCmdAndAttrTable_t*  pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t                    crc        = 0;
    uint32_t                    retry      = TRACELOG_NOR_RETRYCNT;
    uint32_t                    offset     = 0;

    MEM_CLR(pTracelogSnapshot, (sizeof(TracelogSnapshot_t) - TRACELOG_INIT_CNT_SIZE));
    
    //Check Admin Mode
    DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);
    if ((smDebugDumpInfo.adminMode == true) && (smDebugDumpInfo.symbol == MAIN_STOP_MEDIA_UNEXPECTED_ERROR))
    {
        offset = sizeof(TracelogSnapshot_t);
    }

    while (retry--)
    {
        if ((res = HalSflash_Read(cSfDeviceIndex0, (void *)pTracelogSnapshot, (SFH_TRACE_BYTE + offset), (SFLASH_SIZE_PAGE - TRACELOG_INIT_CNT_SIZE), pSfDevices)) == cEcNoError)
        {
            crc = CalcCrc32((uint8_t*)pTracelogSnapshot, sizeof(TracelogInfo_t));
            if (crc != pTracelogSnapshot->crc)
            {
                // Maybe first time startup.
                MEM_CLR(pTracelogSnapshot, (sizeof(TracelogSnapshot_t) - TRACELOG_INIT_CNT_SIZE));
                res = cEcError;
            }
            else
            {
                break;
            }
        }
    }

    HalSflash_EraseSector(cSfDeviceIndex0, SFH_TRACE_BYTE, SFH_TRACE_COUNT, TRACELOG_NOR_RETRYCNT, pSfDevices);
    #if 0
    if (res != cEcNoError)
    {
        MEM_CLR(pTracelogSnapshot, (sizeof(TracelogSnapshot_t) - 4));
    }
    #endif
    smTraceLogMngInfo.serialNumber = pTracelogSnapshot->info.serialNumber;

    Debug_Log(cLogTraceLog, cLogInfo, ("[TR] Nor Read|SN %d|Err %d|CRC %x\n", pTracelogSnapshot->info.serialNumber, res, crc)                          );
    Debug_Log(cLogTraceLog, cLogInfo, ("[TR] Slot0 Blk %x|Page %x\n", pTracelogSnapshot->info.wrProgBlkIdx[0], pTracelogSnapshot->info.wrBlkPageidx[0]));
    Debug_Log(cLogTraceLog, cLogInfo, ("[TR] Slot1 Blk %x|Page %x\n", pTracelogSnapshot->info.wrProgBlkIdx[1], pTracelogSnapshot->info.wrBlkPageidx[1]));

    return res;
}
