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
#include "BufferMain.h"
#include "BufferProcessorIpc.h"
#include "Taa.h"
#include "MemoryEccR8.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDumpRecord.h"
#endif
#include "TraceLogRecord.h"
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
#define BufferTaskStackSize (4096)
ATTR_ALIGNED(16) uint8_t  BufferTaskStack[BufferTaskStackSize];  ///< Stack and TCB for Buffer task
ATTR_ALIGNED(16) uint8_t  BufferMonTaskStack[1024];             ///< Stack and TCB for Engine Mon Task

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

    // if (HalCpu_GetClusterId() == cCluster0 && HalCpu_GetCoreId() == cCore0)
    // {
    //     Debug_Log(cLogCommon, cLogInfo, ("DDR is initialized %s!\n", pFwCfg->ddrInfo.status == DRAM_INIT_INDICATOR_GOOD ? "ok":"failed"));
    // }

    // Debug_Log(cLogCommon, cLogInfo, ("DRAM 0x%X\n", pFwCfg->ddrInfo.status));

    if (pFwCfg->ddrInfo.status != DRAM_INIT_INDICATOR_GOOD)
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

int main(void)
{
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

    #if (UART_LOG_ENABLE == DISABLE)
    Debug_BufferOutCtrl(DISABLE);
    #endif
    
    ///  1. Setup Mpu regions for every R8 processor.
    Mpu_OneTimeInit();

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

    ///  3. Clear IPCC bitmap
    ClearIdsBitmap();

    ///  4. Uart log initialization
    Debug_OneTimeInit(NULL, 0);
    // Debug_DumpFirmwareVersion();

    // Setup Global Timer
    HalTimer_SetGlobalTimerFreq(GLOBAL_TIMER_FREQ_HZ);

    ///  5. Setup the memory dynamic allocator.
    MemAllocator_OneTimeInit();
    MemEcc_OneTimeInit();

    TraceLogRecord_OneTimeInit();
    SET_INIT_BMP(cInitBmpBuffPowerOn);

    ///  6. Remove the Core from HALT state
    FreeOtherCores();

    ///  7. Initialize generic interrupt controller.
    HalIrqGic_OneTimeInit();
    SET_INIT_BMP(cInitBmpBuffGIC);

    ///  9. Ecc irq register and enable.
    MemEcc_EnableIrq();

    Debug_Log(cLogCommon, cLogInfo, ("[BUFF] PreOneTimeInit\n"));

    #if (((AGING_MST_UART_ENABLE == TRUE) && CHK_FW_TYPE(FW_AGING)) || (UART_LOG_ENABLE == DISABLE))
    Debug_BufferOutCtrl(DISABLE);
    #endif

    ///  8. Firmware one time initialization.
    // OneTimeInit();

    //   |  |
    //   |  |
    //  \|  |/
    //   \  /
    //    \/

    ///  8. Firmware one time initialization.
    Kernel_OneTimeInit();
    SET_INIT_BMP(cInitBmpBuffKernal);

    Timer_OneTimeInit();
    SET_INIT_BMP(cInitBmpBuffTimer);

    BufferCore_IpcInitQueue();
    SET_INIT_BMP(cInitBmpBuffIpc);

    Taa_InitQueueAndCounter();
    SET_INIT_BMP(cInitBmpBuffTaa);

#if (_PLP_ != PLP_NONE)
    Plp_OneTimeInit(0);
    MEM_CLR((void*)HW_DDR_R8PLPEXDUMP_ADDR, HW_DDR_PLPEXDUMP_SIZE);
    SET_INIT_BMP(cInitBmpBuffPLP);
#endif
    // bool bTimeout = false;
    // do
    // {
    //     Mrvl_WaitUntil((HalIpcc_IsEnabled()), 5000 * 1000, &bTimeout);
    //     if (bTimeout)
    //     {
    //         Debug_Log(cLogCommon, cLogError, ("IPCC init Timeout\n"));
    //     }
    // } while (bTimeout);

    #if (DEBUGDUMP_ENABLE == ENABLE)
        DebugDumpRecord_OneTimeInit();
    #endif

    ///  9. Create BufferMon/Buffer task.
    Kernel_CreateTask(BufferMon_StartTask, BufferMonTaskStack, sizeof(BufferMonTaskStack), 0, "BufferMon");

    MEM_CLR(BufferTaskStack, sizeof(BufferTaskStackSize));
    Kernel_CreateTask(Buffer_StartTask        , BufferTaskStack, sizeof(BufferTaskStack), 1, "Buffer");

    /// 10. Creat a idle task for WFI.
    Kernel_CreateTask(Kernel_IdleTask, IdleTaskStack, sizeof(IdleTaskStack), 10, "Idle");
    Kernel_Start();

    return 0;
}
