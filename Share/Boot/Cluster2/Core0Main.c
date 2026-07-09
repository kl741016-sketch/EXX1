//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file Main.c
//! @brief C main() routine for CLUSTER-2 CORE-0.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "TargetRef.h"
#include "MemoryMapShared.h"
#include "MemoryMapM7.h"
#include "FirmwareConfig.h"
#include "AutoInit.h"
#include "MemAlloc.h"
#include "Debug.h"
#include "Cpu.h"
#include "Mpu.h"
#include "HalTimer.h"
#include "Dram.h"
#include "MemoryMapShared.h"
#include "SharedVarsSoc.h"

#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "WarmBootStatistics.h"
#include "SysInfo.h"
#include "MemoryEccM7.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#include "TraceLogRecord.h"
#include "Pcie.h"
MODULE_SECTION_DRAM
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
const init_ep_t ATTR_USED ATTR_SECTION(.sysinit) _init_start = 0;
const init_ep_t ATTR_USED ATTR_SECTION(.sysinit.z) _init_end = 0;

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
    @brief  One time initialization for core modules.\n

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void OneTimeInit(void)
{
    unsigned int *p = ((unsigned int *) &_init_start) + 1;

    /*
     * Please search DEFINE_INIT_ENTRY in all source files for all
     * initialization code being called below.
     */
    while (p != (unsigned int *) &_init_end)
    {
        Debug_Log(cLogCommon, cLogInfo,("M7 Core0 one-time initializing @ 0x%X\n", p));
        ((init_ep_t)(*p))();
        p++;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  One time initialization for free memory buffer for dynamic allocator.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void MemAllocator_OneTimeInit(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    ASSERT(pFwCfg!= NULL);

    /// M7 ITCM
    extern unsigned int Image$$ITCM_USED_LAST$$ZI$$Limit;
    /// M7 DTCM
    extern unsigned int Image$$DTCM_USED_LAST$$ZI$$Limit;
    extern unsigned int Image$$DTCM_LAST$$Base;
    /// M7 IDS
    extern unsigned int Image$$IDS_USED_LAST$$ZI$$Limit;
    extern unsigned int Image$$IDS_LAST$$Base;

    /// M7 ITCM memory dynamic alloctor setup.
    InitAllocatorAo(&itcmAllocatorAo, &Image$$ITCM_USED_LAST$$ZI$$Limit, (void*)(ITCM_M7C0_ADDR + ITCM_M7C0_SIZE));
    /// M7 DTCM memory dynamic alloctor setup.
    InitAllocatorAo(&dtcmAllocatorAo, &Image$$DTCM_USED_LAST$$ZI$$Limit, &Image$$DTCM_LAST$$Base);

    #if (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
    if (pFwCfg->ddrInfo.status == DRAM_INIT_INDICATOR_GOOD)
    {
        /// R8 IDS memory dynamic allocator setup.
        InitAllocatorAo(&IDS_ALLOCATOR, (void*)HW_M7_IDS_FREE_TO_USE, (void*)(HW_M7_IDS_FREE_TO_USE + HW_IDS_M7SH_ALLOC_SIZE));
        /// DDR memory
        InitAllocatorAo(&DDR_ALLOCATOR, (void*)HW_DDR_M7SHALLOC_ADDR, (void*)((uint32_t)HW_DDR_M7SHALLOC_ADDR + HW_DDR_M7SH_ALLOC_SIZE));
        InitAllocatorAo(&smM7OtfAllocatorAo, (void *)(HW_DDR_M7OTFDATA_ADDR + HW_DDR_R8OTFDATA_SIZE) + sizeof(WarmBootStatistics_t), (void *)(HW_DDR_M7OTFDATA_ADDR + HW_DDR_R8OTFDATA_SIZE) + HW_DDR_M7OTFDATA_SIZE);

        Debug_Log(cLogCommon, cLogInfo, ("DDR allocater |0x%08x...0x%08x Size|0x%08x\n", \
                  ((uint32_t)HW_DDR_M7SHALLOC_ADDR), ((uint32_t)HW_DDR_M7SHALLOC_ADDR + HW_DDR_M7SH_ALLOC_SIZE), HW_DDR_M7SH_ALLOC_SIZE));
        smM7MemeryAllocateInitDone = 1;
        Debug_Log(cLogHost, cLogDebug, ("M7 Memory Allocator Init Done\n"));
    }
    else
    {
        ASSERT(FALSE);
    }
    #endif
}

int main(void)
{
    uint32_t* pSysLog = NULL;
    TimerTick_t Tick;
    // FirmwareConfig_t *pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    // InitBootMode_t initBootMode = pFwCfg->bootMode;

#if (UART_LOG_ENABLE == DISABLE)
    Debug_BufferOutCtrl(DISABLE);
    #endif

    /// 1. MPU initialization
    Mpu_OneTimeInit();

    /// 2. CPU one time initialization (Spin lock, CPU cycle counter, etc.).
    Cpu_OneTimeInit(DDR_NOT_AVAILABLE ? GLOBAL_MONITOR_BAR:SPIN_LOCK_M7_ADDR);

    /// 3. Uart log initialization
    Debug_OneTimeInit(NULL, 0);

    /// 4. Timer initialization, M7 only needs to setup the delay timer.
    HalTimer_SetGlobalTimerFreq(GLOBAL_TIMER_FREQ_HZ);

    /// 5. Setup the memory dynamic allocator.
    MemAllocator_OneTimeInit();

    TraceLogRecord_OneTimeInit();
    SET_INIT_BMP(cInitBmpAdmPowerOn);
    
    Tick = HalTimer_ReadGlobalTimerTick();

    while (smM7MemeryAllocateInitDone == 0)
    {
        if (HalTimer_GetElapsedTimeMsec(Tick) >= 1000)
        {
            Debug_Log(cLogCommon, cLogError, ("Error: Wait Memory Allocator Initial timeout!\n"));
            ASSERT(FALSE);
        }
    }

    /// 5. Enable Ecc for TCM
    #if (HW_SRAM_ECC_ENABLE == TRUE)
    if (HalApb_GetRevision() >= SOC_REV_B0)
        MemEcc_OneTimeInit();
    #endif

    /// 6. Firmware one time initialization.
    Debug_Log(cLogCommon, cLogInfo, ("Cortex-M7 Core-0 One-time init start...\n"));
    #if (_PLP_ != PLP_NONE)
    Plp_OneTimeInit(0);
    #endif
    #if (((AGING_MST_UART_ENABLE == TRUE) && CHK_FW_TYPE(FW_AGING)) || (UART_LOG_ENABLE == DISABLE))
    Debug_BufferOutCtrl(DISABLE);
    #endif
    OneTimeInit();

    return 0;
}
