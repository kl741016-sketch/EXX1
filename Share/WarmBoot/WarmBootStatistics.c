/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/*******************************************************************************//**
*
*  @file        WarmBootStatistics.c
*
*  Main module of the in circuit emulator loader
*
***********************************************************************************/
#include "SysTypes.h"
#include "MemorySection.h"
#include "WarmBootStatistics.h"
#include "Debug.h"
#include "HalCpu.h"
#include "MemoryMapShared.h"
#include "SharedVarsSoc.h"
#include "MemAlloc.h"
#include "FirmwareConfig.h"
#include "HalTimer.h"
#include "MemIo.h"

#if _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN
#include "BufferMain.h"
#elif _CPU_FUNC_ == CPU_FUNC_LUT_MAIN
#include "LutMain.h"
#endif
// #if _CLUSTER_ == 2
// MODULE_SECTION_IDS
// #endif
MODULE_SECTION_CODE_DRAM

const WarmBootFuncTbl_t*  gLoadFuncTbl  = NULL;
const WarmBootFuncTbl_t*  gStoreFuncTbl = NULL;
const WarmBootStsTable_t* gStatusTbl    = NULL;
static uint32_t gEntryCount   = 0;
static uint32_t gEntryAttr    = 0;

void WarmBoot_OneTimeInit(const WarmBootFuncTbl_t* loadTbl, const WarmBootFuncTbl_t* storeTbl, const WarmBootStsTable_t* statusTbl, uint32_t entryNum, uint32_t bootMode)
{
    gLoadFuncTbl  = loadTbl;
    gStoreFuncTbl = storeTbl;
    gStatusTbl    = statusTbl;
    gEntryCount   = entryNum;
    Debug_Log(cLogSystem, cLogInfo, ("[WarmBoot] L.S|%x.%x SS|%x C|%d\n",
        (uint32_t)gLoadFuncTbl, (uint32_t)gStoreFuncTbl, (uint32_t)gStatusTbl, gEntryCount));
    if (bootMode == cInitBootFwUpdated) gEntryAttr |= WARM_BOOT_ATTR_OTF;
    if (bootMode == cInitBootRecovery)  gEntryAttr |= WARM_BOOT_ATTR_RECOVERY;
}

void WarmBoot_StoreStaticArea(uint32_t cpuFunc, uint8_t bootMode)
{
    WarmBootStatistics_t* pWarmBootCfg = (HalCpu_GetClusterId() != 2) ? (WarmBootStatistics_t*)HW_DDR_R8OTFDATA_ADDR : (WarmBootStatistics_t*)DDR_AXI_R82M7(HW_DDR_R8OTFDATA_ADDR);
    WarmBootBackUpCount_t bootSect     = pWarmBootCfg->section[cpuFunc];
    uint32_t entry;
    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();

    entry = 0;

    ASSERT(gStoreFuncTbl);
    ASSERT(gStatusTbl);

    bootSect.entryCount = gEntryCount;
    if (bootMode == cInitBootFwUpdated) gEntryAttr = WARM_BOOT_ATTR_OTF;
    if (bootMode == cInitBootRecovery)  gEntryAttr = WARM_BOOT_ATTR_RECOVERY;

    while(entry < gEntryCount)
    {
        WarmBootBackUpEntry_t bootEntry = pWarmBootCfg->entry[cpuFunc][entry];
        TimerTick_t tick1 = HalTimer_ReadGlobalTimerTick();

        bootEntry.validTag = gStatusTbl[entry].tag;
        bootEntry.addr     = (uint32_t)OTF_AllocBuffer(gStatusTbl[entry].size, 0x20);
        bootEntry.size     = gStatusTbl[entry].size;

        #if _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN
        Buffer_ProcMemSet((U64)bootEntry.addr, (U64)ALIGN_CEIL(bootEntry.size, 8), 0);
        while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
        #elif _CPU_FUNC_ == CPU_FUNC_LUT_MAIN
        Lut_ProcMemSet((U64)bootEntry.addr, (U64)ALIGN_CEIL(bootEntry.size, 8), 0);
        while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
        #else
        MEM_CLR((void*)bootEntry.addr, bootEntry.size);
        #endif

        /// Check if need backup or not
        if(gStoreFuncTbl[entry].attr & gEntryAttr)
        {
            gStoreFuncTbl[entry].fptr((void*)bootEntry.addr);
        }
        bootEntry.crc32 = CalcCrc32((void*)bootEntry.addr, bootEntry.size);

        uint8_t* pTag = (uint8_t*)&bootEntry.validTag;
        Debug_Log(cLogSystem, cLogInfo, ("[WarmBoot] Store[%d](%c%c%c%c) 0x%x...0x%x Crc 0x%x T|%d ms\n", \
                entry, *(pTag), *(pTag+1), *(pTag+2), *(pTag+3),
                bootEntry.addr, bootEntry.addr + bootEntry.size, bootEntry.crc32, (uint32_t)HalTimer_GetElapsedTimeMsec(tick1)));

        pWarmBootCfg->entry[cpuFunc][entry] = bootEntry;
        HalCpu_InsertDataMemoryBarrier();
        entry++;
    }
    pWarmBootCfg->section[cpuFunc] = bootSect;
    Debug_Log(cLogSystem, cLogInfo, ("[WarmBoot] BackUp %d Done T|%d ms\n", gEntryCount, (uint32_t)HalTimer_GetElapsedTimeMsec(lastTick)));
    HalCpu_InsertDataMemoryBarrier();
}

DRAM_CODE void WarmBoot_LoadFromStaticArea(uint32_t cpuFunc)
{
    WarmBootStatistics_t* pWarmBootCfg = (HalCpu_GetClusterId() != 2) ? (WarmBootStatistics_t*)HW_DDR_R8OTFDATA_ADDR : (WarmBootStatistics_t*)DDR_AXI_R82M7(HW_DDR_R8OTFDATA_ADDR);
    WarmBootBackUpCount_t bootSect     = pWarmBootCfg->section[cpuFunc];
    uint32_t crc32, entry, count;
    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();

    ASSERT(gLoadFuncTbl);
    ASSERT(gStatusTbl);

    if(bootSect.entryCount != gEntryCount)
    {
        D_PRINTF("[WarmBoot] Error %d != %d\n", bootSect.entryCount, gEntryCount);
        ASSERT(0);
    }

    entry = 0;
    count = bootSect.entryCount;
    while(entry < count)
    {
        WarmBootBackUpEntry_t bootEntry = pWarmBootCfg->entry[cpuFunc][entry];
        TimerTick_t tick1 = HalTimer_ReadGlobalTimerTick();

        if(bootEntry.validTag == gStatusTbl[entry].tag)
        {
            crc32 = CalcCrc32((void*)bootEntry.addr, bootEntry.size);
            if(bootEntry.crc32 == crc32)
            {
                /// Check if need backup or not
                if(gLoadFuncTbl[entry].attr & gEntryAttr)
                {
                    gLoadFuncTbl[entry].fptr((void*)bootEntry.addr);
                    uint8_t* pTag = (uint8_t*)&bootEntry.validTag;
                    Debug_Log(cLogSystem, cLogInfo, ("[WarmBoot] Load[%d](%c%c%c%c) 0x%x...0x%x Crc 0x%x T|%d ms\n", \
                            entry, *(pTag), *(pTag+1), *(pTag+2), *(pTag+3),
                            bootEntry.addr, bootEntry.addr + bootEntry.size, bootEntry.crc32, (uint32_t)HalTimer_GetElapsedTimeMsec(tick1)));
                }
            }
            else
            {
                uint8_t* pTag = (uint8_t*)&bootEntry.validTag;
                Debug_Log(cLogSystem, cLogError, ("[WarmBoot] Load Static Area %d(%c%c%c%c) Crc Error 0x%x != 0x%x\n", \
                        entry, *(pTag), *(pTag+1), *(pTag+2), *(pTag+3), bootEntry.validTag, crc32, bootEntry.crc32));
                ASSERT(0); // DebugDumpNote??
            }
        }
        entry++;
    }
    bootSect.serviceCount = count;
    pWarmBootCfg->section[cpuFunc] = bootSect;

    if(pWarmBootCfg->Hdr.statusTag != WARM_BOOT_DONE)
    {
        bool checkTO = TRUE;

        for(uint8_t idx = 0; idx < MAX_CORE_COUNT; idx++)
        {
            WarmBootBackUpCount_t bootSect = pWarmBootCfg->section[idx];
            if(bootSect.serviceCount != bootSect.entryCount)
            {
                checkTO = FALSE;
                break;
            }
        }
        if(checkTO)
        {
            // FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
            // pFwCfg->bootMode = 0;
            // pFwCfg->bootState = 0;
            // pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);

            pWarmBootCfg->Hdr.statusTag = WARM_BOOT_DONE;
            Debug_Log(cLogSystem, cLogError, ("[WarmBoot] Done statusTag|%x\n", pWarmBootCfg->Hdr.statusTag));
        }
    }
    else
    {
        Debug_Log(cLogSystem, cLogError, ("[WarmBoot] Warming statusTag|%x\n", pWarmBootCfg->Hdr.statusTag));
    }
    Debug_Log(cLogSystem, cLogInfo, ("[WarmBoot] Done|%d ms\n",  (uint32_t)HalTimer_GetElapsedTimeMsec(lastTick)));

}

DRAM_CODE void WarmBoot_ResetBootMode(uint32_t bootMode, uint32_t bootState)
{
    FirmwareConfig_t *pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    pFwCfg->bootMode = bootMode;
    pFwCfg->bootState = bootState;
    pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t *)pFwCfg, sizeof(FirmwareConfig_t) - 1);
    Debug_Log(cLogSystem, cLogError, ("[WarmBoot] Rst BootMode|%x\n", bootMode, bootState));
}