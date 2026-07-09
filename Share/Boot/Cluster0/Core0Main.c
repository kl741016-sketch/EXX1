/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//
//! @file Main.c
//! @brief C main() routine for CPU.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "AutoInit.h"
#include "TargetRef.h"
#include "FirmwareConfig.h"
#include "Cpu.h"
#include "Mpu.h"
#include "Debug.h"
#include "KernelUser.h"
#include "MemAlloc.h"
#include "MemoryMapR8.h"
#include "MemoryMapShared.h"
#include "HalIrqGic.h"
#include "Uart.h"
#include "FirmwareRevision.h"
#include "MemIo.h"
#include "HalIpcc.h"
#include "Dram.h"
#include "FirmwareInformation.h"
#include "HalApb.h"
#include "Timer.h"
#include "SharedVarsSoc.h"
#include "Monitor.h"
#include "Tsensor.h"
#include "PciePhy.h"
#include "SharedVarsApi.h"
#include "HostProtocol.h"
#include "Cache.h"

#include "HostMain.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif

#include "HalPmu.h"
#include "FtlCommon.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "WarmBootStatistics.h"
#include "SysInfo.h"
#include "MemoryEccR8.h"
#include "FtlSpor.h"

#if ((AGING_MST_UART_ENABLE == TRUE) && CHK_FW_TYPE(FW_AGING))
#include "MstTool.h"
#endif
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDumpRecord.h"
#endif
#include "DeviceProperty.h"
#include "TraceLogRecord.h"
#include "TraceLogPub.h"
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
ATTR_ALIGNED(16) uint8_t HostTaskStack[3072];     ///< Stack and TCB for Host task

/*
const init_ep_t ATTR_USED ATTR_SECTION(.sysinit) _init_start = 0;
const init_ep_t ATTR_USED ATTR_SECTION(.sysinit.z) _init_end = 0;
*/

uint8_t IdleTaskStack[192]  ATTR_ALIGNED(16);  ///< Stack and TCB for idle task

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief  Clear all IDS bit map.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void ClearIdsBitmap(void)
{
    if (HalCpu_GetClusterId() == cCluster0 && HalCpu_GetCoreId() == cCore0)
    {
        extern unsigned int Image$$IPCCQ_INIT_DONE_BITMAP$$Base;
        extern unsigned int Image$$NVMEQ_INIT_DONE$$Base;
        extern unsigned int Image$$NVME_INIT_DONE$$Base;
        extern unsigned int Image$$PLP_INIT_DONE$$Base;

        uint32_t* pBitmap = &Image$$IPCCQ_INIT_DONE_BITMAP$$Base;
        MEM_CLR((uint32_t*)pBitmap, HW_IDS_BMP_SIZE);
        uint32_t* pNvmeFwiaSig = &Image$$NVMEQ_INIT_DONE$$Base;
        *pNvmeFwiaSig = 0;
        uint32_t* pNvmeInitSig = &Image$$NVME_INIT_DONE$$Base;
        *pNvmeInitSig = 0;

        HalIpcc_Enable(FALSE);
        HalIpcc_Reset();
        while (!HalIpcc_IsResetCompleted());
/*
        uint32_t cluster;
        uint32_t core;
        uint32_t idx;

        for (cluster = 0; cluster < cNumberOfClusters; cluster++)
        {
            for (core = 0; core < cNumberOfCores; core++)
            {
                if ((cluster == cCluster2) && (core > cCore1))
                {
                    break;
                }

                HalIpcc_ClearEngineAssignment(cluster, core);

                for (idx = 0; idx < 2; idx++)
                {
                    HalIpcc_AssignEngine(cluster, core, idx);
                }

                //HalIpcc_AssignEngine(cluster, core, cluster * core);
            }
        }
*/
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Enable other cores free running.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void FreeOtherCores(void)
{
    #if (_BE_CLUSTER_ == 0) // For FPGA Model (BE in Cluster 0)
    if (_BE_CORES_)
    {
        HalCpu_RemoveCoreHalt(MASK(_BE_CORES_) | (MASK(_FE_CORES_) << 4) | (MASK(0x2) << 8));
    }
    else
    #endif
    {
        HalCpu_RemoveCoreHalt(CPU_ENABLE_MASK);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  One time initialization for core modules.\n

        - Serial Flash module\n
        - IRQ(Interrupt Request) modue\n
        - IPC(Inter Process Comuniation) module\n
        - Kernel and Kernel Synchronization objects\n
        - Create tasks\n

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
/*
static void OneTimeInit(void)
{
    unsigned int *p = ((unsigned int *) &_init_start) + 1;

    *
    * Please search DEFINE_INIT_ENTRY in all source files for all
    * initialization code being called below.
    *
    while (p != (unsigned int *) &_init_end)
    {
        Debug_Log(cLogCommon, cLogInfo,("R8 Cluster-%d Core-%d One-time initializing @ 0x%X\n", HalCpu_GetClusterId(),HalCpu_GetCoreId(), p));
        ((init_ep_t)(*p))();
        p++;
    }
}
*/

//-----------------------------------------------------------------------------
/**
    @brief  One time initialization for free memory buffer for dynamic allocator.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void MemAllocator_OneTimeInit(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    ASSERT(pFwCfg!= NULL);
    /// R8 ITCM
    extern unsigned int Image$$ITCM_USED_LAST$$ZI$$Limit;
    /// R8 DTCM
    extern unsigned int Image$$DTCM_USED_LAST$$ZI$$Limit;
    extern unsigned int Image$$DTCM_LAST$$Base;
    /// R8 STCM
    extern unsigned int Image$$STCM0_USED_LAST$$ZI$$Limit;
    extern unsigned int Image$$STCM0_LAST$$Base;

    extern unsigned int Image$$STCM1_USED_LAST$$ZI$$Limit;
    extern unsigned int Image$$STCM1_LAST$$Base;
    /// R8 IDS
    extern unsigned int Image$$IDS_USED_LAST$$ZI$$Limit;
    extern unsigned int Image$$IDS_FREE_LAST$$Base;

    /// R8 DRAM OTF
    extern unsigned int Image$$DRAM_OTF_DATA_USED_LAST$$ZI$$Limit;
    extern unsigned int Image$$DRAM_OTF_DATA_LAST$$Base;

    /// R8 DRAM
    extern unsigned int Image$$DRAM_SHARED_USED_LAST$$ZI$$Limit;
    extern unsigned int Image$$DRAM_SHARED_LAST$$Base;

    /// R8 DRAM Cacheable
    extern unsigned int Image$$DRAM_C0SH_DATA_LAST$$Base;
    extern unsigned int Image$$DRAM_C1SH_DATA_USED_LAST$$ZI$$Limit;
    extern unsigned int Image$$DRAM_C1SH_DATA_LAST$$Base;


    /// R8 ITCM memory dynamic alloctor setup.
    InitAllocatorAo(&itcmAllocatorAo, &Image$$ITCM_USED_LAST$$ZI$$Limit, (void*)(ITCM_C0C0_ADDR + ITCM_C0C0_SIZE));
    /// R8 DTCM memory dynamic alloctor setup.
    InitAllocatorAo(&dtcmAllocatorAo, &Image$$DTCM_USED_LAST$$ZI$$Limit, &Image$$DTCM_LAST$$Base);

    if (HalCpu_GetClusterId() == cCluster0 && HalCpu_GetCoreId() == cCore0)
    {
        Debug_Log(cLogCommon, cLogInfo, ("DDR is initialized %s!\n", pFwCfg->ddrInfo.status == DRAM_INIT_INDICATOR_GOOD ? "ok":"failed"));
    }

    Debug_Log(cLogCommon, cLogInfo, ("DRAM 0x%X\n", pFwCfg->ddrInfo.status));

    if (pFwCfg->ddrInfo.status == DRAM_INIT_INDICATOR_GOOD)
    {
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)

        /// R8 IDS memory dynamic allocator setup.
        InitAllocatorAo(&IDS_ALLOCATOR, ((void*)HW_R8_IDS_FREE_TO_USE), &Image$$IDS_FREE_LAST$$Base);

        /// DDR memory
        uint64_t freeSize, free3GSize, alocSize;
        uint32_t overlimit, tableSize, msbSize, linkSize, fragCnt;
        Mem_AllocInit();
        #if TCG_ENABLE
        fragCnt = (FTL_MIN_FRAG_COUNT * pFwCfg->gNfInfo.numDie / DIE_NUM_4T) + FTL_TCG_FRAG_CNT;
        #else
        fragCnt = FTL_MIN_FRAG_COUNT * pFwCfg->gNfInfo.numDie / DIE_NUM_4T;
        #endif
        if (pFwCfg->gNfInfo.numDie > 128)
        {
            msbSize = ALIGN_CEIL(sizeof(uint32_t)      * fragCnt * (FTL_ENTRY_COUNT >> 5)                  , FTL_ALIGN_16K);
        }
        else
        {
            msbSize = 0;
        }
        tableSize   = ALIGN_CEIL(sizeof(uint32_t)      * fragCnt * (FTL_NS_ROOT_ALOC + FTL_ROOT_TABLE_POOL), FTL_ALIGN_16K);
        linkSize    = ALIGN_CEIL(sizeof(FtlFragLink_t) * fragCnt                                           , FTL_ALIGN_16K);
        overlimit   = pFwCfg->gNfInfo.numPlane * pFwCfg->gNfInfo.numFrag * 4 * KBYTE;

        alocSize    = ((uint64_t)fragCnt * FTL_ENTRY_COUNT * sizeof(uint32_t)) + overlimit;

        free3GSize  = (3 * GBYTE);
        freeSize    = ((uint64_t)pFwCfg->ddrInfo.size * MBYTE) - alocSize;
        freeSize    = (freeSize < (3 * GBYTE)) ? freeSize : free3GSize;
        freeSize   -= (tableSize + msbSize + linkSize + overlimit);

        InitAllocatorAo(&DDR_ALLOCATOR, ((void*)HW_DDR_R8SHALLOC_ADDR), (void*)(HW_DDR_R8_ADDR + freeSize));
        InitAllocatorAo(&smR8OtfAllocatorAo, (void*)HW_DDR_R8OTFDATA_ADDR + sizeof(WarmBootStatistics_t), (void*)HW_DDR_R8OTFDATA_ADDR + HW_DDR_R8OTFDATA_SIZE);

        Debug_Log(cLogCommon, cLogInfo, ("DDR size|%02x_%08x FTL_FRAG_COUNT|%d FTL_ENTRY_COUNT|%d freeSize|%02x_%08x\n", \
            U64_TO_U32_H((uint64_t)pFwCfg->ddrInfo.size * MBYTE), U64_TO_U32_L((uint64_t)pFwCfg->ddrInfo.size * MBYTE), \
            fragCnt, FTL_ENTRY_COUNT, U64_TO_U32_H(freeSize), U64_TO_U32_L(freeSize)));

#endif

    }
    else
    {
        // /// Define 16KB for dynamic alloctor
        // uint32_t sizeForVs = 16384;
        // /// R8 IDS memory dynamic alloctor setup.
        // InitAllocatorAo(&IDS_ALLOCATOR, &Image$$IDS_USED_LAST$$ZI$$Limit, (void*)((uint32_t)&Image$$IDS_LAST$$Base - sizeForVs - 1));
        // /// IDS memory
        // InitAllocatorVs(&smSlowMemAllocatorVs, ((void*)HW_DDR_SHARED_DATA_ADDR), ((void*)((HW_DDR_R8_ADDR + HW_DDR_R8_SIZE) - sizeForVs)), 4);
        ASSERT(FALSE);
    }

}

#include "RegPmu.h"
int main(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    InitBootMode_t initBootMode = pFwCfg->bootMode;


    // volatile uint32_t* otfStatus = (uint32_t*)&(pFwCfg->otfStatus);
    volatile uint32_t* otfStatus = &rPmu.socRomSafemodeSetting[0];
#if (HW_CACHE_ENABLE)
    {
        __asm volatile(
            "DSB                           \n"
            "MRC   p15, 0, r1, c1, c0, 0   \n" //@ Read Control Register configuration data
            "BIC   r1, r1, #0x1            \n" //@ Disable MPU
            "BIC   r1, r1, #(0x1 << 12)    \n" //@ Disable I Cache
            "BIC   r1, r1, #(0x1 << 2)     \n" //@ Disable D Cache
            "MCR   p15, 0, r1, c1, c0, 0   \n" //@ Write Control Register configuration data

            //@ Invalidate BTAC
            "MCR  p15, 0, r0, c7, c5, 6    \n"

            //@ Program Flow Prediction Enable
            "MOV   r1, #0                  \n"
            "MRC   p15, 0, r1, c1, c0, 0   \n" //@ Read Control Register configuration data
            "ORR   r1, r1, #(0x1 << 11)    \n" //@ Branch Prediction Enable bit
            "MCR   p15, 0, r1, c1, c0, 0   \n" //@ Write Control Register configuration data

            //@ Invalidate L1 Caches
            //@ Invalidate Instruction cache
            "MOV   r1, #0                  \n"
            "MCR   p15, 0, r1, c7, c5, 0   \n"

            //@ Instruction cache Enable prior to Data Cache Invalidation
            "DSB                           \n"
            "MRC   p15, 0, r1, c1, c0, 0   \n" //@ Read Control Register configuration data
            "ORR   r1, r1, #(0x1 << 12)    \n" //@ Enable I Cache
            "MCR   p15, 0, r1, c1, c0, 0   \n" //@ Write Control Register configuration data

            //@ Invalidate Data cache
            //@ to make the code general purpose, we calculate the
            //@ cache size first and loop through each set + way
            "MRC   p15, 1, r0, c0, c0, 0  \n" //@ Read Cache Size ID
            "MOV   r3, #0x1ff             \n"
            "AND   r0, r3, r0, LSR #13    \n" //@ r0 = no. of sets - 1
            "MOV   r1, #0                 \n" //@ r1 = way counter way_loop

        "way_loop:                        \n"
            "MOV   r3, #0                 \n" //@ r3 = set counter set_loop

        "set_loop:                        \n"
            "MOV   r2, r1, LSL #30        \n" //@
            "ORR   r2, r3, LSL #5         \n" //@ r2 = set/way cache operation format

        "format:                          \n"
            "MCR   p15, 0, r2, c7, c6, 2  \n" //@ Invalidate line described by r2
            "ADD   r3, r3, #1             \n" //@ Increment set counter
            "CMP   r0, r3                 \n" //@ Last set reached yet?
            "BGT   set_loop               \n" //@ if not, iterate set_loop
            "ADD   r1, r1, #1             \n" //@ else, next
            "CMP   r1, #4                 \n" //@ Last way reached yet?
            "BNE   way_loop               \n" //@ if not, iterate way_loop
        );
    }
#endif

    ///  1. Setup Mpu regions for every R8 processor.
    Mpu_OneTimeInit();
    #if (UART_LOG_ENABLE == DISABLE)
    Debug_BufferOutCtrl(DISABLE);
    #endif

#if (HW_CACHE_ENABLE)
    {
        __asm volatile(

            //@ Enable MPU and Data Cache
            "DSB                            \n"
            "MRC   p15, 0, r1, c1, c0, 0    \n" //@ Read Control Register configuration data
            "ORR   r1, r1, #(0x1 << 0)      \n" //@ Enable MPU
            "ORR   r1, r1, #(0x1 << 2)      \n" //@ Enable D Cache
            "MCR   p15, 0, r1, c1, c0, 0    \n" //@ Write Control Register configuration data
            "ISB                            \n"

            "MRC     p15, 0, r0, c1, c0, 1  \n" //@ Read ACTLR
            "ORR     r0, r0, #0x040         \n" //@ Set bit[6] SMP (coherency)
            "MCR     p15, 0, r0, c1, c0, 1  \n" //@ Write ACTLR
            "DSB                            \n"
            "ISB                            \n"
        );

        rArmR8Cluster0.scuCtrlRegister.b.SCU_ENABLE = TRUE;
    }
#endif

    ///  2. CPU one time initialization (Spin lock, CPU cycle counter, etc.).
    Cpu_OneTimeInit(DDR_NOT_AVAILABLE ? GLOBAL_MONITOR_BAR : SPIN_LOCK_R8_ADDR);

    Uart_OneTimeInit(UART_BAUDRATE_MAIN); // @SDK5.2 Need to Sync Later

    #if (HW_CACHE_ENABLE)
        rArmR8Cluster0.scuCtrlRegister.b.SCU_ENABLE = TRUE; // work around, Re-Enable SCU enable
    #endif

    #if (CO_SUPPORT_FEATURE_TIMESTAMP == TRUE)
        smTimeStampMs = HalTimer_ReadGlobalTimerTick();
    #endif

    ///  3. Clear IPCC bitmap
    ClearIdsBitmap();

    ///  4. Uart log initialization
    Debug_OneTimeInit(NULL, 0);
    Debug_DumpFirmwareVersion();

    if (HalCpu_GetClusterId() == cCluster0 && HalCpu_GetCoreId() == cCore0)
    {
        if(Dram_GetCaTrainingStatus() == cDDRTrainingCaDoing) HalCpu_Reboot();
        Debug_Log(cLogCommon, cLogInfo, ("DDR is initialized %s!\n", pFwCfg->ddrInfo.status == DRAM_INIT_INDICATOR_GOOD ? "ok":"failed"));
    }

    ///  5. Setup the memory dynamic allocator.
    MemAllocator_OneTimeInit();

    // Setup Global Timer
    HalTimer_SetGlobalTimerFreq(GLOBAL_TIMER_FREQ_HZ);

    MEM_CLR(smCoreInitBMP, sizeof(uint32_t) * 8);

    /* Tracelog */
    TraceLogRecord_OneTimeInit();
    TraceLogRecord_WindowAddrInitialSet(initBootMode);
    TraceLogPub_OneTimeInit();
    smDebugFeature.bootFinishBitMap = 0;
    smTrCloseIpcFlag                = true;
    SET_INIT_BMP(cInitBmpHostPowerOn);

    if (initBootMode == cInitBootCold || initBootMode == cInitBootColdFAMode)
    {
        MemEcc_OneTimeInit();
        HalCpu_RemoveCoreHalt(BIT(0) | BIT(8) | BIT(9));
        Pcie_PhyOneTimeInit();
    }

    // need check if it works in this early time

    // HalPmu_OTF_Reboot(DISABLE);
#if (FORCE_UPDATE_RANDOM_SN == TRUE)
    if (initBootMode == cInitBootFwUpdated)
    {
        D_PRINTF("Update SN\n");
        devProp_UpdateRandSN();
    }
#endif
    D_PRINTF("FreeOtherCores\n");
    ///  6. Remove the Core from HALT state
    if (initBootMode == cInitBootCold || initBootMode == cInitBootColdFAMode)
    {
        bool bTimeout = FALSE;
        HalCpu_RemoveCoreHalt(BIT(0) | BIT(8) | BIT(9));

        // DMA CLR R8
        Mrvl_WaitUntil((Dram_PatternFill(CONVERT_DRAM_ADDR_R8_TO_PHYSICAL_ADDR(HW_DDR_R8SHALLOC_ADDR), DRAM_PHYSICAL_ADDRESS + DIRECT_DRAM_MAX_SIZE, 0, 65536) == cEcNoError), 10000000, &bTimeout);

        // FREE all
        HalCpu_RemoveCoreHalt(CPU_ENABLE_MASK);

        // Pcie_PhyOneTimeInit();
    }

    if (initBootMode == cInitBootFwUpdated || initBootMode == cInitBootRecovery)
    {
        WarmBootStatistics_t *pWarmBootCfg = (HalCpu_GetClusterId() != 2) ? (WarmBootStatistics_t *)HW_DDR_R8OTFDATA_ADDR : (WarmBootStatistics_t *)(HW_DDR_M7OTFDATA_ADDR + HW_DDR_R8OTFDATA_SIZE);
        TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();
        TimerTick_t lastTick2 = HalTimer_ReadGlobalTimerTick();
        uint32_t timer, crc32;
        uint32_t cpuId;

        cpuId = CPU_FUNC_ADMIN_MAIN;
        BIT_CLR(REG_U32(otfStatus), BIT(cpuId));
        while ((REG_U32(otfStatus) & BIT(cpuId + 16)) == BIT(cpuId + 16))
        {
            // BIT_CLR(rPmu.socRomSafemodeSetting[0], BIT(cpuId));
            if (REG_U32(otfStatus) & BIT((cpuId)))
            {
                BIT_CLR(REG_U32(otfStatus), BIT(cpuId));
            }
            timer = HalTimer_GetElapsedTimeMsec(lastTick2);
            if (timer > 1000)
            {
                D_PRINTF("timeout cpuId|%d T|%d OTF|%x ms\n", cpuId, timer, otfStatus);
                ASSERT(0);
            }
            HalCpu_DelayUsec(1);
            // D_PRINTF("Wait Cpu unLock|%x\n", REG_U32(otfStatus));
        }

        // Check Statistics data crc
        crc32 = CalcCrc32((void*)&pWarmBootCfg->Hdr.all[sizeof(WarmBootStsHdr)], sizeof(WarmBootStatistics_t)-sizeof(WarmBootStsHdr));
        if ((pWarmBootCfg->Hdr.validTag == WARM_BOOT_TAG) && (crc32 == pWarmBootCfg->Hdr.crc32))
        {
            // Check Each Entry Crc
            uint32_t idx;

            // for(idx = 0; idx < cBeBackUp_NumberOfTypes; idx++)
            // {
            //
            // }

            // for(idx = 0; idx < cLutBackUp_NumberOfTypes; idx++)
            // {
            //     crc32 = CalcCrc32((void*)pWarmBootCfg->Lut[idx].addr, pWarmBootCfg->Lut[idx].size);
            //     if(crc32 != pWarmBootCfg->Lut[idx].crc32)
            //     {
            //         Debug_Log(cLogCommon, cLogError, ("[HOST] Check Lut Entry %d(%x) Crc Error 0x%x != 0x%x\n", \
            //                   idx, pWarmBootCfg->Lut[idx].validTag, crc32, pWarmBootCfg->Lut[idx].crc32));
            //         ASSERT(0);
            //     }
            // }
        }
        else
        {
            Debug_Log(cLogCommon, cLogError, ("[HOST] Check Statistic Data Crc Error Hdr:%x, 0x%x != 0x%x\n", pWarmBootCfg->Hdr.validTag, crc32, pWarmBootCfg->Hdr.crc32));
            ASSERT(0); // DebugDumpNote
        }

        // volatile uint32_t* otfStatus = (uint32_t*)&rPmu.socRomSafemodeSetting[0];

        for(cpuId = 1; cpuId < 10; cpuId++)
        {
            lastTick2 = HalTimer_ReadGlobalTimerTick();
            // BIT_CLR(rPmu.socRomSafemodeSetting[0], BIT(cpuId));
            // while((rPmu.socRomSafemodeSetting[0] & BIT(cpuId+16)) == BIT(cpuId+16))
            BIT_CLR(REG_U32(otfStatus), BIT(cpuId));
            while((REG_U32(otfStatus) & BIT(cpuId+16)) == BIT(cpuId+16))
            {
                // BIT_CLR(rPmu.socRomSafemodeSetting[0], BIT(cpuId));
                if (REG_U32(otfStatus) & BIT((cpuId)))
                {
                    BIT_CLR(REG_U32(otfStatus), BIT(cpuId));
                }
                timer = HalTimer_GetElapsedTimeMsec(lastTick2);
                if(timer > 1000)
                {
                    D_PRINTF("timeout cpuId|%d T|%d ms\n", cpuId, timer);
                    ASSERT(0);
                }
                HalCpu_DelayUsec(1);
                // D_PRINTF("Wait Cpu unLock|%x\n", REG_U32(otfStatus));
            }
            // D_PRINTF("UnLock CPU|%2d T|%d ms\n", cpuId, timer);
        }
        timer = HalTimer_GetElapsedTimeMsec(lastTick);
        D_PRINTF("FW Update CPL T|%d ms\n", timer);
    }

    D_PRINTF("HalIrq_OneTimeInit\n");
    ///  7. Initialize generic interrupt controller.
    HalIrqGic_OneTimeInit();
    SET_INIT_BMP(cInitBmpHostGIC);

    ///  9. Ecc irq register and enable.
    MemEcc_EnableIrq();
    SET_INIT_BMP(cInitBmpHostEccIRQ);

    Debug_Log(cLogCommon, cLogInfo, ("[HOST] Core0Main PreOneTimeInit  %x, %x\n", CPU_ENABLE_MASK, rPmu.cpuWakeupCfg2.all));
    Debug_Log(cLogCommon, cLogInfo, ("[HOST] REG_U32(otfStatus) = %x\n", REG_U32(otfStatus)));


    // Debug_Log(cLogCommon, cLogInfo, ("[HOST] HalPmu_Get_OTF_Reboot %x\n", HalPmu_Get_OTF_Reboot()));

    ///  8. Firmware one time initialization.
    // OneTimeInit();

    //   |  |
    //   |  |
    //  \|  |/
    //   \  /
    //    \/

    Kernel_OneTimeInit();
    SET_INIT_BMP(cInitBmpHostKernal);

    #if ((AGING_MST_UART_ENABLE == TRUE) && CHK_FW_TYPE(FW_AGING))
    Debug_BufferOutCtrl(DISABLE);
    #else
    Monitor_OneTimeInit();
    SET_INIT_BMP(cInitBmpHostMonitor);
    #endif
    Timer_OneTimeInit();
    SET_INIT_BMP(cInitBmpHostTimer);

    /*if (initBootMode == cInitBootCold)
    {
        Pcie_PhyOneTimeInit();
    }*/
    SET_INIT_BMP(cInitBmpHostPciePhy);

    SharedVarsApi_OneTimeInit();
    #if (DEBUGDUMP_ENABLE == ENABLE)
        DebugDumpRecord_OneTimeInit();
    #endif
    HostProtocol_OneTimeInit(); // TraceLog independent enum?
    SET_INIT_BMP(cInitBmpHostPortocol);

    Cache_OneTimeInit(); // TraceLog independent enum?
    SET_INIT_BMP(cInitBmpHostCache);

#if (_PLP_ != PLP_NONE)
    Plp_OneTimeInit(0);
    SET_INIT_BMP(cInitBmpHostPLP);
#endif

    // Timer_SetTimer2Clk(1);

    ///  9. Create Host task.
    #if ((AGING_MST_UART_ENABLE == TRUE) && CHK_FW_TYPE(FW_AGING))
    Debug_Log(cLogMonitor, cLogInfo, ("Enter MF UART\n"));
    BEGIN_MULTI_CS(cSpinLockFwDramMemory)
    MEM_CLR((void *)HW_DDR_R8DWFW_ADDR, HW_DDR_DWFW_SIZE);
    Kernel_CreateTask(MST_ServiceLoop,  HostTaskStack, sizeof(HostTaskStack), 1, "Mst");
    END_MULTI_CS(cSpinLockFwDramMemory)
    #else
    Kernel_CreateTask(Host_StartTask,  HostTaskStack, sizeof(HostTaskStack), 1, "Host");
    #endif
    /// 10. Creat a idle task for WFI.
    Kernel_CreateTask(Kernel_IdleTask, IdleTaskStack, sizeof(IdleTaskStack), 10, "Idle");
    Kernel_Start();

    return 0;
}
