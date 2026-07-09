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
//!
//! @file   HalCpuM7.c
//! @brief  The CPU module APIs source file.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_IDS

#include "ArmIntrinsics.h"
#include "MemoryMapM7.h"
#include "RegMcif.h"
#include "RegClockPll.h"
#include "RegPmu.h"
#include "ArmIntrinsics.h"
#include "MemoryMapM7.h"
#include "HalClock.h"
#include "HalCpu.h"
#include "HalIpcc.h"
#include "HalApb.h"
#include "Debug.h"
#include "RegMcif.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------
#define CLOCK_PER_LOOP          (1)

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------
typedef void    (*pVoidFuncVoid)(void);

///RAM control
typedef enum
{
    cMcRamSDEnable              = BIT(21),        ///< TCM shut down(When bit15 SLEEP_EN is on).
    cMcRamSLPEnable             = BIT(22),        ///< TCM sleep mode(When bit15 SLEEP_EN is on).
    cMcRamDSLPEnable            = BIT(23),        ///< TCM deep sleep mode(When bit15 SLEEP_EN is on).
    cMcRamECCEnable             = BIT(28)         ///< Turn on/off ECC checking.
} RamCtl_t;
//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------
volatile CortexM7PPB_t  rCortexM7PPB  ATTR_AT(0xE000E008);   //0xE000E008-0xE000EFBF

DTCM_DATA static uint32_t sSpinlockBase = NULL;

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------
Error_t HalCpu_OneTimeInit(uint32_t spinlockBase)
{
    /// Init the Spinlock base address.
    if (spinlockBase != NULL)
    {
        sSpinlockBase = spinlockBase;
    }
    else
    {
        return cEcInvalidParameter;
    }

    /// Enable CPU perfomance counter.
    HalCpu_EnablePerformanceCounter(TRUE);

    /// Enable Divide by zero trapping.
    HalCpu_EnableDivideByZeroTrap(TRUE);

    return cEcNoError;
}

#if(LOADER == DISABLE)
IDS_MINI_CODE void HalCpu_WaitForFwUpdated(uint32_t cpuId)
{
    volatile pVoidFuncVoid pExecutionAddr;

    /* Wait Till Unlock*/
    while (rPmu.socRomSafemodeSetting[0] & BIT(cpuId))
    {
        if((rPmu.socRomSafemodeSetting[0] & BIT((cpuId + 16))) == 0)
        {
            rPmu.socRomSafemodeSetting[0] |= BIT((cpuId + 16));
        }
        __nop();
    };
    /* Unlock */
    while (rPmu.socRomSafemodeSetting[0] & BIT((cpuId + 16)))
    {
        BIT_CLR(rPmu.socRomSafemodeSetting[0], BIT((cpuId + 16)));
        __nop();
    }

    pExecutionAddr = (pVoidFuncVoid)(MEM_U32(0x4));
    pExecutionAddr();
    // __asm("LDR  pc,=Reset_Handler");       // Null pointer access
}
#endif

ITCM_CODE
ClusterId_t HalCpu_GetClusterId(void)
{
    return cCluster2;
}

ITCM_CODE
CoreId_t HalCpu_GetCoreId(void)
{
    return (CoreId_t)(REG_U32(0xE000E280) & 0x1);
}

void HalCpu_RemoveCoreHalt(uint32_t core)
{

}

void HalCpu_Reboot(void)
{
    HalCpu_DisableIrq();
    HalApb_SetWarmResetValue(0x1D1E);
}

void HalCpu_DelayLoop(uint32_t loopCount)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1       \n"
        ".balign 4                                          \n"

    "0:                         \n"
        "SUBS    r0, r0, #1     \n"
        "BCS     0b             \n"

        "BX      lr             \n"
    );
}

void HalCpu_DelayUsec(uint32_t uSec)
{
    uint32_t cpuClockMhz;
    uint32_t loopCount;

    /// Get CPU M7 clock in MHz unit.
    cpuClockMhz = HalClock_GetSysClock();

    /// Calculate the loop counter.
    loopCount = (uSec * cpuClockMhz) / CLOCK_PER_LOOP;

    /// Delay loop.
    HalCpu_DelayLoop(loopCount);
}

void HalCpu_DelayMsec(uint32_t mSec)
{
    uint32_t cpuClockMhz;
    uint32_t loopCount;

    /// Get CPU M7 clock in MHz unit.
    cpuClockMhz = HalClock_GetSysClock();

    /// Calculate the loop counter.
    loopCount = (mSec * 1000 * cpuClockMhz) / CLOCK_PER_LOOP;

    /// Delay loop.
    HalCpu_DelayLoop(loopCount);
}

void HalCpu_WaitForInterrupt(void)
{
    __wfi();
}

void HalCpu_FlushCache(void)
{
}

void HalCpu_InvalidateCache(void)
{
}

ITCM_CODE
void HalCpu_SpinLock(uint8_t id)
{
    uint32_t spinlock = sSpinlockBase + (id << GLOBAL_MONITOR_REGION_SIZE);

    __asm volatile(
        "MOV     r0, %[spinlock]                        \n"     ///< load spinlock address
        "MOV     r1, #1                                 \n"
    "1:                                                 \n"
        "LDREX   r2, [r0]                               \n"     ///< load the lock value
        "CMP     r2, #0                                 \n"     ///< already locked ?
        "ITT     EQ                                     \n"
        "STREXEQ r2, r1, [r0]                           \n"     ///< not locked, attemp to lock
        "CMPEQ   r2, #0                                 \n"     ///< locked ?
        "BNE     1b                                     \n"     ///< retry

        "DMB                                            \n"
        "BX      lr                                     \n"

        :
        : [spinlock] "r" (spinlock)
        : "r0", "r1", "r2"
    );
}

ITCM_CODE
void HalCpu_SpinUnlock(uint8_t id)
{
    uint32_t spinlock = sSpinlockBase + (id << GLOBAL_MONITOR_REGION_SIZE);

    __asm volatile(
        "MOV     r0, %[spinlock]                        \n"     ///< load spinlock address
        "MOV     r1, #0                                 \n"
        "DMB                                            \n"
        "STR     r1, [r0]                               \n"     ///< unlock

        "BX      lr                                     \n"

        :
        : [spinlock] "r" (spinlock)
        : "r0", "r1"
    );
}

void HalCpu_AtomicAdd(int* pVariable, int value)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"

        "PUSH    {r4}               \n"     ///< R4 gets clobbered
    "addloop:                       \n"
        "LDREX   r2, [r0]           \n"     ///< Load value
        "ADD     r3, r2, r1         \n"     ///< Add
        "STREX   r4, r3, [r0]       \n"     ///< Attempt store
        "CMP     r4, #0             \n"     ///< Check result
        "BNE     addloop            \n"     ///< If not atomic, repeat
        "POP     {r4}               \n"     ///< Restore R4
    );
}

void HalCpu_AtomicSubtract(int* pVariable, int value)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"

        "PUSH    {r4}               \n"     ///< R4 gets clobbered
    "subloop:                       \n"
        "LDREX   r2, [r0]           \n"     ///< Load value
        "SUB     r3, r2, r1         \n"     ///< Subtract
        "STREX   r4, r3, [r0]       \n"     ///< Attempt store
        "CMP     r4, #0             \n"     ///< Check result
        "BNE     subloop            \n"     ///< If not atomic, repeat
        "POP     {r4}               \n"     ///< Restore R4
    );
}

uint32_t HalCpu_GetMode(void)
{
    uint32_t mode;

    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"

        "MRS     %[mode], APSR          \n"

        : [mode] "=&r" (mode)
    );

    return mode;
}

uint32_t HalCpu_GetStackPointer(uint32_t mode)
{
    uint32_t stackPointer;

    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"

        "MOV     %[stackPointer], SP           \n" ///< get stack pointer
        "BX      LR                            \n"

        : [stackPointer] "=r" (stackPointer)
    );

    return stackPointer;
}

uint32_t HalCpu_GetSpsr(void)
{
   /// Only implement on Cortex-R8.
   return 0;
}

uint32_t HalCpu_SetJump(void* pBuffAddr)
{
   /// Only implement on Cortex-R8.
   return 0;
}

void HalCpu_LongJump(void* pBuffAddr, uint32_t status)
{
}

void HalCpu_EnablePerformanceCounter(bool enable)
{
    /// Only implement on Cortex-R8.
}

uint32_t HalCpu_ReadPerformanceCounter(void)
{
    /// Only implement on Cortex-R8.
    return 0;
}

void HalCpu_ResetPerformanceCounter(void)
{
    /// Only implement on Cortex-R8.
}

DRAM_CODE
uint64_t HalCpu_GetAxiAddr(uint64_t addr)
{
    CoreId_t coreId = HalCpu_GetCoreId();

    // DTCM->AXI.
    if ((DTCM_M7C0_ADDR <= addr) && (addr < (DTCM_M7C0_ADDR + DTCM_M7C0_SIZE)))
    {
        return (addr + (DTCM_M7C0_AXI_ADDR - DTCM_M7C0_ADDR) + (coreId * 0x00020000));
    }

    // IDS->AXI
    if ((addr >= HW_IDS_ADDR) && (addr <= (HW_IDS_ADDR + HW_IDS_SIZE)))
    {
        return ((addr - HW_IDS_ADDR) + HW_IDS_AXI_ADDR);
    }

    // DDR->AXI
    if ((addr >= DIRECT_DRAM_ADDR) && (addr <= ((uint32_t)(DIRECT_DRAM_ADDR) + DIRECT_DRAM_SIZE - 1)))
    {
        return (addr - DIRECT_DRAM_ADDR + DIRECT_DRAM_AXI_ADDR);
    }

    // FCT SRAM -> AXI

    return addr;
}

DRAM_CODE
uint64_t HalCpu_GetCoreAddr(uint64_t addr)
{
    // AXI->DTCM.
    if((DTCM_M7C0_AXI_ADDR <= addr) && (addr <= (DTCM_M7C0_AXI_ADDR + DTCM_M7C0_SIZE)))
    {
        return (addr - DTCM_M7C0_AXI_ADDR + DTCM_M7C0_ADDR);
    }

    // AXI->DTCM.
    if((DTCM_M7C1_AXI_ADDR <= addr) && (addr <= (DTCM_M7C1_AXI_ADDR + DTCM_M7C0_SIZE)))
    {
        return (addr - DTCM_M7C1_AXI_ADDR + DTCM_M7C1_ADDR);
    }

    // AXI->IDS
    if ((addr >= HW_IDS_AXI_ADDR) && (addr <= (HW_IDS_AXI_ADDR + HW_IDS_SIZE)))
    {
        return (addr - HW_IDS_AXI_ADDR + HW_IDS_ADDR);
    }

    // AXI->DDR
    if ((addr >= DIRECT_DRAM_AXI_ADDR) && (addr <= ((uint32_t)(DIRECT_DRAM_AXI_ADDR) + DIRECT_DRAM_SIZE)))
    {
        return (addr - DIRECT_DRAM_AXI_ADDR + DIRECT_DRAM_ADDR);
    }

    return addr;
}

void HalCpu_EnableDivideByZeroTrap(bool enable)
{
    rCortexM7PPB.sysCtrl.ccr.b.DIV_0_TRP = (enable == true) ? 1 : 0;
}

bool HalCpu_IsEnabledDivideByZeroTrap(void)
{
    return rCortexM7PPB.sysCtrl.ccr.b.DIV_0_TRP;
}
void HalCpu_CacheRamEnable(bool enable, TcmType_t tcmtype)
{
    // Vail M7 not support I$ D$
}

void HalCpu_EccErrorCheckingEnable(bool enable, TcmType_t tcmtype)
{
    switch (tcmtype)
    {
        case cInstructionTcm:
        case cDataTcm:
            if (!HalCpu_GetCoreId())
            { // core 0
                if (enable)
                {
                    BIT_SET(rMcif.cortexm7ControlCore0.all, cMcRamECCEnable);
                }
                else
                {
                    BIT_CLR(rMcif.cortexm7ControlCore0.all, cMcRamECCEnable);
                }
            }
            else
            { // core 1
                if (enable)
                {
                    BIT_SET(rMcif.cortexm7ControlCore1.all, cMcRamECCEnable);
                }
                else
                {
                    BIT_CLR(rMcif.cortexm7ControlCore1.all, cMcRamECCEnable);
                }
            }
            break;
        #if 0
        case cInstructionCacheRam: // CACR: L1 Cache ECC
        case cDataCacheRam:
            rCortexM7PPB.accessCtrl.cacr.b.ECCDIS = (enable == true) ? 1 : 0;
            break;
        #endif
        default:
            break;
    }
}

uint32_t HalCpu_GetEccErrorAddress(TcmType_t tcmtype, BankOfCacheEntryType_t entry)
{
    uint32_t   temp = 0;

    if (tcmtype == cInstructionCacheRam)
    {
        if (entry == cBankOfEntry0)
        {
            temp = rCortexM7PPB.accessCtrl.cfgItcmErrorBank0.b.RAMLOCATION;
        }
        else if (entry == cBankOfEntry1)
        {
            temp = rCortexM7PPB.accessCtrl.cfgItcmErrorBank1.b.RAMLOCATION;
        }
    }
    else if (tcmtype == cDataCacheRam)
    {
        if (entry == cBankOfEntry0)
        {
            temp = rCortexM7PPB.accessCtrl.cfgDtcmErrorBank0.b.RAMLOCATION;
        }
        else if (entry == cBankOfEntry1)
        {
            temp = rCortexM7PPB.accessCtrl.cfgDtcmErrorBank1.b.RAMLOCATION;
        }
    }
    return temp;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
