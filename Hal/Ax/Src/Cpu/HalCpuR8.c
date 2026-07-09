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
//! @file   HalCpuR8.c
//! @brief  The CPU module APIs source file.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_IDS
#include "RegClockPll.h"
#include "RegPmu.h"
#include "ArmIntrinsics.h"
#include "MemoryMapR8.h"
#include "RegCpuIntf.h"
#include "RegArmR8Cluster0.h"
#include "RegClockPll.h"
#include "RegPmu.h"
#include "HalClock.h"
#include "HalCpu.h"
#include "HalIpcc.h"
#include "HalApb.h"
#include "HalCpuIfR8.h"
#include "RegCpuIntf.h"
#include "RegArmR8Cluster0.h"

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
///  @brief System control register
typedef void    (*pVoidFuncVoid)(void);

typedef union
{
    uint32_t all;                                        ///<All bits.
    struct
    {
        uint32_t M                          : 1;         ///<BIT [0] Enables the MPU.
        uint32_t A                          : 1;         ///<BIT [1] Enables strict alignment of data to detect alignment faults in data accesses.
        uint32_t C                          : 1;         ///<BIT [2] Determines if data can be cached at any available cache level.
        uint32_t RESERVED_6_3_RSVD          : 4;         ///<BIT [6:3] Reserved RAO/SBOP.
        uint32_t RESERVED_9_7_RSVD          : 3;         ///<BIT [9:7] Reserved RAZ/SBZP.
        uint32_t SW                         : 1;         ///<BIT [10] Swap/Swap Byte (SWP/SWPB) enable bit.
        uint32_t Z                          : 1;         ///<BIT [11] Enables program flow prediction.
        uint32_t I                          : 1;         ///<BIT [12] Determines if instructions can be cached at any available cache level.
        uint32_t V                          : 1;         ///<BIT [13] Vectors bit. This bit selects the base address of the exception vectors.
        uint32_t RESERVED_14_14_RSVD        : 1;         ///<BIT [14] Reserved RAZ/WI.
        uint32_t RESERVED_15_15_RSVD        : 1;         ///<BIT [15] Reserved RAZ/SBZP.
        uint32_t RESERVED_16_16_RSVD        : 1;         ///<BIT [16] Reserved RAZ/SBOP.
        uint32_t BR                         : 1;         ///<BIT [17] Background Region bit.
        uint32_t RESERVED_18_18_RSVD        : 1;         ///<BIT [18] Reserved RAO/SBOP.
        uint32_t DZ                         : 1;         ///<BIT [19] Divide by Zero fault enable bit.
        uint32_t RESERVED_20_20_RSVD        : 1;         ///<BIT [20] Reserved RAZ/SBZP.
        uint32_t FI                         : 1;         ///<BIT [21] Fast Interrupts configuration enable bit.
        uint32_t RESERVED_23_22_RSVD        : 2;         ///<BIT [23:22] Reserved RAO/SBOP.
        uint32_t RESERVED_24_24_RSVD        : 1;         ///<BIT [24] Reserved RAZ/WI.
        uint32_t EE                         : 1;         ///<BIT [25] Exception Endianness. This bit determines how the E bit in the CPSR is set on an exception.
        uint32_t RESERVED_26_26_RSVD        : 1;         ///<BIT [26] Reserved RAZ/SBZP.
        uint32_t NMFI                       : 1;         ///<BIT [27] Nonmaskable FIQ support.
        uint32_t RESERVED_29_28_RSVD        : 2;         ///<BIT [29:28] Reserved RAZ/SBZP.
        uint32_t TE                         : 1;         ///<BIT [30] Thumb exception Enable.
        uint32_t RESERVED_31_31_RSVD        : 1;         ///<BIT [31] Reserved RAZ/SBZP.
    } b;
} SysCtrlR8_t;
COMPILE_ASSERT((sizeof(SysCtrlR8_t) == 4), "System control register for corte-R8 shall be 4 bytes size");

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------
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

    pExecutionAddr = (pVoidFuncVoid)0x0;
    pExecutionAddr();
}
#endif

ITCM_CODE
ClusterId_t HalCpu_GetClusterId(void)
{
    unsigned int cluster = 0xFF;

    /// Read the cp15 processor getting the cluster ID
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"
        ".arm                                           \n"

        "MRC    p15, 0, %[cluster], c0, c0, 5           \n"

        : [cluster] "=r" (cluster)
    );

    return (ClusterId_t) ((cluster >> 8) & 0x01);
}

ITCM_CODE
CoreId_t HalCpu_GetCoreId(void)
{
    unsigned int core = 0xFF;

    /// Read the cp15 processor getting the core ID
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"
        ".arm                                           \n"

        "MRC    p15, 0, %[core], c0, c0, 5              \n"

        : [core] "=r" (core)
    );

    return (CoreId_t) (core & 0x03);
}

void HalCpu_RemoveCoreHalt(uint32_t core)
{
    if (HalCpu_GetClusterId() == cCluster0 && HalCpu_GetCoreId() == cCore0)
    {
        rPmu.cpuWakeupCfg2.b.CLUSTER0_NCOREHALT = core;
        rPmu.cpuWakeupCfg2.b.CLUSTER1_NCOREHALT = (core >> 4);
        rPmu.cpuWakeupCfg2.b.CM7_COREWAIT       = ~(core >> 8);
    }
}

void HalCpu_Reboot(void)
{
    uint32_t warmRstValue = 0x1D1E;
    HalCpu_DisableIrq();
    HalApb_WarmResetPcieEnable(0);

    //HalCpu_CoreHaltCtrl(1);

    HalApb_SetWarmResetValue(0x1D1E);
}

ITCM_CODE
void HalCpu_DelayLoop(uint32_t loopCount)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"
        ".arm                                           \n"

    "0:                         \n"
        "SUBS    r0, r0, #1     \n"
        "BCS     0b             \n"

        "BX      lr             \n"
    );
}

ITCM_CODE
void HalCpu_DelayUsec(uint32_t uSec)
{
    uint32_t cpuClockMhz = 0;
    uint32_t loopCount;

    /// Get CPU clock in MHz unit.
    if (HalCpu_GetClusterId() == cCluster0)
    {
        cpuClockMhz = HalClock_GetR8Cluster0Clock();
    }
    if (HalCpu_GetClusterId() == cCluster1)
    {
        cpuClockMhz = HalClock_GetR8Cluster1Clock();
    }

    /// Calculate the loop counter.
    loopCount = (uSec * cpuClockMhz) / CLOCK_PER_LOOP;

    /// Delay loop.
    HalCpu_DelayLoop(loopCount);
}

ITCM_CODE
void HalCpu_DelayMsec(uint32_t mSec)
{
    uint32_t cpuClockMhz = 0;
    uint32_t loopCount;

    /// Get CPU clock in MHz unit.
    if (HalCpu_GetClusterId() == cCluster0)
    {
        cpuClockMhz = HalClock_GetR8Cluster0Clock();
    }
    if (HalCpu_GetClusterId() == cCluster1)
    {
        cpuClockMhz = HalClock_GetR8Cluster1Clock();
    }

    /// Calculate the loop counter.
    loopCount = (mSec * 1000 * cpuClockMhz) / CLOCK_PER_LOOP;

    /// Delay loop.
    HalCpu_DelayLoop(loopCount);
}

void HalCpu_WaitForInterrupt(void)
{
    __wfi();
}

void HalCpu_EnableDataCacheCoherence(bool enable)
{
    uint32_t temp;

    __asm volatile(
        "ISB                                            \n"
        "MRC    p15, #0x0, %[temp], c1, c0, #1          \n" ///< Read ACTLR
        "BFI    %[temp], %[enable], #6, #1              \n"
        "MCR    p15, #0x0, %[temp], c1, c0, #1          \n" ///< Set ACTLR SMP bit[6]
        "ISB                                            \n"

        : [temp] "=&r" (temp)
        : [enable] "r" (enable)
    );
}

void HalCpu_FlushCache(void)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"
        ".arm                                           \n"

        /// Clean Data/Unified Caches
        "MRC     p15, 1, r0, c0, c0, 1              \n"     ///< Read CLIDR
        "ANDS    r3, r0, #0x07000000                \n"     ///< Extract coherency level
        "MOV     r3, r3, LSR #23                    \n"     ///< Total cache levels << 1
        "BXEQ    lr                                 \n"

        "PUSH    {r4-r11}                           \n"

        "MOV     r10, #0                            \n"     ///< R10 holds current cache level << 1
    "Loop1:                                         \n"
        "ADD     r2, r10, r10, LSR #1               \n"     ///< R2 holds cache "Set" position
        "MOV     r1, r0, LSR r2                     \n"     ///< Bottom 3 bits are the Cache-type for this level
        "AND     r1, r1, #7                         \n"     ///< Isolate those lower 3 bits
        "CMP     r1, #2                             \n"
        "BLT     Skip                               \n"     ///< No cache or only instruction cache at this level

        "MCR     p15, 2, r10, c0, c0, 0             \n"     ///< Write the Cache Size selection register
        "ISB                                        \n"     ///< ISB to sync the change to the CacheSizeID reg
        "MRC     p15, 1, r1, c0, c0, 0              \n"     ///< Reads current Cache Size ID register
        "AND     r2, r1, #7                         \n"     ///< Extract the line length field
        "ADD     r2, r2, #4                         \n"     ///< Add 4 for the line length offset (log2 16 bytes)
        "LDR     r4, =0x3FF                         \n"
        "ANDS    r4, r4, r1, LSR #3                 \n"     ///< R4 is the max number on the way size (right aligned)
        "CLZ     r5, r4                             \n"     ///< R5 is the bit position of the way size increment
        "LDR     r7, =0x7FFF                        \n"
        "ANDS    r7, r7, r1, LSR #13                \n"     ///< R7 is the max number of the index size (right aligned)

    "Loop2:                                         \n"
        "MOV     r9, r4                             \n"     ///< R9 working copy of the max way size (right aligned)

    "Loop3:                                         \n"
        "ORR     r11, r10, r9, LSL r5               \n"     ///< Factor in the Way number and cache number into R11
        "ORR     r11, r11, r7, LSL r2               \n"     ///< Factor in the Set number
        "MCR     p15, 0, r11, c7, c10, 2            \n"     ///< Clean by Set/Way
        "SUBS    r9, r9, #1                         \n"     ///< Decrement the Way number
        "BGE     Loop3                              \n"
        "SUBS    r7, r7, #1                         \n"     ///< Decrement the Set number
        "BGE     Loop2                              \n"
    "Skip:                                          \n"
        "ADD     r10, r10, #2                       \n"     ///< Increment the cache number
        "CMP     r3, r10                            \n"
        "BGT     Loop1                              \n"

        "POP     {r4-r11}                           \n"

        "BX    lr                                   \n"
    );
}

void HalCpu_InvalidateCache(void)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"
        ".arm                                           \n"

        "MOV     r0, #0                     \n"
        "DSB                                \n"
        "MCR     p15, 0, r0, c15, c5, 0     \n"     ///< Invalidate entire data cache
        "MCR     p15, 0, r0, c7, c5, 0      \n"     ///< Invalidate Instruction Cache
        "MCR     p15, 0, r0, c7, c5, 6      \n"     ///< Invalidate branch prediction array
        "ISB                                \n"
        "BX      lr                         \n"
    );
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
        ".arm                                           \n"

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
        ".arm                                           \n"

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

ITCM_CODE
uint32_t HalCpu_GetMode(void)
{
    uint32_t mode;

    __asm volatile(
        "MRS     %[mode], CPSR            \n"

        : [mode] "=&r" (mode)
    );

    return mode & MODE_MASK;
}

ITCM_CODE
uint32_t HalCpu_GetStackPointer(uint32_t mode)
{
    uint32_t stackPointer;

    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1       \n"
        ".balign 4                                          \n"
        ".arm                                               \n"

        "MRS     R1, CPSR                \n" ///< save CPSR
        "MSR     CPSR_c, R0              \n" ///< change mode
        "NOP                             \n"
        "MOV     %[stackPointer], SP     \n" ///< get stack pointer
        "MSR     CPSR_c, R1              \n" ///< return to orginal mode

        : [stackPointer] "=&r" (stackPointer)
        :
        : "r1"
    );

    return stackPointer;
}

uint32_t HalCpu_GetSpsr(void)
{
    uint32_t value;

    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"
        ".arm                                           \n"

        "MRS     %[value], SPSR   \n"

        : [value] "=&r" (value)
    );

    return value;
}

uint32_t HalCpu_SetJump(void* pBuffAddr)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1       \n"
        ".balign 4                                          \n"
        ".arm                                               \n"

        /// Enter FIQ mode and back up the stack pointer
        "MSR     CPSR_c, %0 | %c6 | %c7     \n"
        "MOV     r2, sp                     \n"
        "STMIA   r0!, {r2}                  \n"

        /// Enter IRQ mode and back up the stack pointer
        "MSR     CPSR_c, %1 | %c6 | %c7     \n"
        "MOV     r2, sp                     \n"
        "STMIA   r0!, {r2}                  \n"

        /// Enter prefetch and data Abort mode and set up the stack pointer
        "MSR     CPSR_c, %2 | %c6 | %c7     \n"
        "MOV     r2, sp                     \n"
        "STMIA   r0!, {r2}                  \n"

        /// Enter Undefined mode and set up the stack pointer
        "MSR     CPSR_c, %3 | %c6 | %c7     \n"
        "MOV     r2, sp                     \n"
        "STMIA   r0!, {r2}                  \n"

        /// Enter SVC mode and set up the stack pointer
        "MSR     CPSR_c, %4 | %c6 | %c7     \n"
        "MOV     r2, sp                     \n"
        "STMIA   r0!, {r2}                  \n"

        /// Enter System mode and back up all registers
        "MSR     CPSR_c, %5 | %c6 | %c7     \n"
        "MOV     r2, sp                     \n"
        "MRS     r3, CPSR                   \n"
        "STMIA   r0!, {r2-r12, lr}          \n"

        /// Backup system configuration register
        "MRC     p15, 0, r2, c1, c0, 0      \n"
        "STMIA   r0!, {r2}                  \n"

        :
        :"J" (MODE_FIQ), "J" (MODE_IRQ), "J" (MODE_ABT),
         "J" (MODE_UDF), "J" (MODE_SVC), "J" (MODE_SYS),
         "J" (I_BIT), "J" (F_BIT)
    );

    return 0;
}

void HalCpu_LongJump(void* pBuffAddr, uint32_t status)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1       \n"
        ".balign 4                                          \n"
        ".arm                                               \n"

        /// Enter FIQ mode and restore the stack pointer
        "MSR     CPSR_c, %0 | %c6 | %c7         \n"
        "LDMIA   r0!, {r2}                      \n"
        "MOV     sp, r2                         \n"

        /// Enter IRQ mode and restore the stack pointer
        "MSR     CPSR_c, %1 | %c6 | %c7         \n"
        "LDMIA   r0!, {r2}                      \n"
        "MOV     sp, r2                         \n"

        /// Enter prefetch and data Abort mode and set up the stack pointer
        "MSR     CPSR_c, %2 | %c6 | %c7         \n"
        "LDMIA   r0!, {r2}                      \n"
        "MOV     sp, r2                         \n"

        /// Enter Undefined mode and set up the stack pointer
        "MSR     CPSR_c, %3 | %c6 | %c7         \n"
        "LDMIA   r0!, {r2}                      \n"
        "MOV     sp, r2                         \n"

        /// Enter SVC mode and set up the stack pointer
        "MSR     CPSR_c, %4 | %c6 | %c7         \n"
        "LDMIA   r0!, {r2}                      \n"
        "MOV     sp, r2                         \n"

        /// Enter System mode and restore the all registers
        "MSR     CPSR_c, %5 | %c6 | %c7         \n"
        "LDMIA   r0!, {r2-r12, lr}              \n"
        "MOV     sp, r2                         \n"
        "MSR     CPSR_c, r3                     \n"

        /// Restore system configuration register
        "LDMIA   r0!, {r2}                      \n"
        "MCR     p15, 0, r2, c1, c0, 0          \n"

        "MOV     r0, r1                         \n"
        "BX      lr                             \n"

        :
        :"J" (MODE_FIQ), "J" (MODE_IRQ), "J" (MODE_ABT),
         "J" (MODE_UDF), "J" (MODE_SVC), "J" (MODE_SYS),
         "J" (I_BIT), "J" (F_BIT)
     );
}

void HalCpu_EnablePerformanceCounter(bool enable)
{
    uint32_t temp;

    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"
        ".arm                                           \n"

        "MRC    p15, #0x0, %[temp], c9, c12, #0         \n"
        "BFI    %[temp], %[enable], #0, #1              \n"
        "MCR    p15, #0x0, %[temp], c9, c12, #0         \n"

        "MRC    p15, #0x0, %[temp], c9, c12, #1         \n"
        "ORR    %[temp], %[temp], #0x80000000           \n"
        "MCR    p15, #0x0, %[temp], c9, c12, #1         \n"

        : [temp] "=&r" (temp)
        : [enable] "r" (enable)
    );
}

ITCM_CODE
ATTR_ALWAYS_INLINE uint32_t HalCpu_ReadPerformanceCounter(void)
{
    uint32_t cnt;

    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"
        ".arm                                           \n"

        "MRC    p15, 0x0, %[cnt], c9, c13, #0           \n"

        : [cnt] "=r" (cnt)
    );

    return cnt;
}

ITCM_CODE
ATTR_ALWAYS_INLINE void HalCpu_ResetPerformanceCounter(void)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"
        ".arm                                           \n"

        "MRC    p15, #0x0, r0, c9, c12, #0              \n"
        "ORR    r0, r0, #6                              \n"
        "MCR    p15, #0x0, r0, c9, c12, #0              \n"

        :
        :
        : "r0"
    );
}

ITCM_CODE
uint64_t HalCpu_GetAxiAddr(uint64_t addr)
{
    ClusterId_t clusterId = HalCpu_GetClusterId();
    CoreId_t coreId = HalCpu_GetCoreId();

    /// Address range check and convert.
    if((DTCM_C0C0_ADDR <= addr) && (addr < (DTCM_C0C0_ADDR + DTCM_C0C0_SIZE - (clusterId * DTCM_C1C0_SIZE))))
    {
        return (addr + (DTCM_C0C0_AXI_ADDR - DTCM_C0C0_ADDR) + (clusterId * 0x01000000) + (coreId * 0x02000000));
    }

    return addr;
}

uint64_t HalCpu_GetCoreAddr(uint64_t addr)
{
    return addr;
}

void HalCpu_EnableDivideByZeroTrap(bool enable)
{
    uint32_t    temp;
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1  \n"
        ".balign 4                                     \n"
        ".arm                                          \n"

        "MRC    p15, #0x0, %[temp], c1, c0, #0         \n"
        "BFI    %[temp], %[enable], #19, #1            \n"
        "MCR    p15, #0x0, %[temp], c1, c0, #0         \n"

        : [temp] "=&r" (temp)
        : [enable] "r" (enable)
    );
}

bool HalCpu_IsEnabledDivideByZeroTrap(void)
{
    uint32_t registervalue;
    SysCtrlR8_t sysCtlR8;

    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1  \n"
        ".balign 4                                     \n"
        ".arm                                          \n"

        "MRC    p15, #0x0, %[registervalue], c1, c0, #0         \n"

        : [registervalue] "=&r" (registervalue)
    );

    sysCtlR8.all = registervalue;
    return sysCtlR8.b.DZ;
}
ITCM_CODE
void HalCpu_CacheRamEnable(bool enable, TcmType_t tcmtype)
{
    uint32_t temp;

    switch (tcmtype)
    {
        case cInstructionCacheRam:
            // System Control register (CP15, each core)
            __asm volatile(
                ".eabi_attribute   Tag_ABI_align_preserved, 1  \n"
                ".balign 4                                     \n"
                ".arm                                          \n"

                "MRC    p15, #0x0, %[temp], c1, c0, #0         \n"
                "BFI    %[temp], %[enable], #12, #1            \n"
                "MCR    p15, #0x0, %[temp], c1, c0, #0         \n"

                : [temp] "=&r" (temp)
                : [enable] "r" (enable)
            );
            break;
        case cDataCacheRam:
            // System Control register (CP15, each core)
            __asm volatile(
                ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
                ".balign 4                                      \n"
                ".arm                                           \n"

                "MRC    p15, #0x0, %[temp], c1, c0, #0          \n"
                "BFI    %[temp], %[enable], #2, #1              \n"
                "MCR    p15, #0x0, %[temp], c1, c0, #0          \n"

                : [temp] "=&r" (temp)
                : [enable] "r" (enable)
            );
            break;
        default:
            break;
    }
}

void HalCpu_EccErrorCheckingEnable(bool enable, TcmType_t tcmtype)
{
    ClusterId_t clusterId;
    uint32_t temp = 0;

    switch (tcmtype)
    {
        case cInstructionTcm:
            // Auxillary Control register (ECC on ITCM)
            __asm volatile(
                ".eabi_attribute   Tag_ABI_align_preserved, 1  \n"
                ".balign 4                                     \n"
                ".arm                                          \n"

                "MRC    p15, #0x0, %[temp], c1, c0, #1         \n"
                "BFI    %[temp], %[enable], #10, #1            \n"
                "MCR    p15, #0x0, %[temp], c1, c0, #1         \n"

                : [temp] "=&r" (temp)
                : [enable] "r" (enable)
            );
            break;
        case cDataTcm:
        case cInstructionCacheRam:
        case cDataCacheRam:
            // Auxillary Control register (ECC on DTCM / ECC on instruction and data cache)
            __asm volatile(
                ".eabi_attribute   Tag_ABI_align_preserved, 1  \n"
                ".balign 4                                     \n"
                ".arm                                          \n"

                "MRC    p15, #0x0, %[temp], c1, c0, #1         \n"
                "BFI    %[temp], %[enable], #9, #1             \n"
                "MCR    p15, #0x0, %[temp], c1, c0, #1         \n"

                : [temp] "=&r" (temp)
                : [enable] "r" (enable)
            );
            break;
        case cShareSram:
            // Share SRAM ECC Enable register (ECC on Share RAM)
            clusterId = HalCpu_GetClusterId();
            rCpuif[clusterId].eccErrEnable.b.ECC_FUNC = ((enable == true) ? 1 : 0);
            break;
        case cSnoopControlUnitRam:
            // SCU control register (ECC on SCU RAM)
            rArmR8Cluster0.scuCtrlRegister.b.SCU_RAMS_ECC_ENABLE = ((enable == true) ? 1 : 0);
            break;
        default:
            break;
    }
}

//-----------------------------------------------------------------------------
/**
 *  @brief Share SRAM ECC Enable/disable
 *
 *  @param[in]  enable    Turn on or off ECC Function
 *                        - FALSE: Turn  on ECC Function
 *                        - TRUE : Turn off ECC Function
 *  @param[in]  clusterId   Select clusterId
**/
//-----------------------------------------------------------------------------
void HalCpu_ShareSramEccEnable(bool enable, ClusterId_t clusterId)
{
    // Share SRAM ECC Enable register (ECC on Share RAM)
    rCpuif[clusterId].eccErrEnable.b.ECC_FUNC = ((enable == true) ? 1 : 0);
    rCpuif[clusterId].eccErrEnable.b.RMW = ((enable == true) ? 1 : 0);
    rCpuif[clusterId].eccErrEnable.b.RESP = ((enable == true) ? 2 : 0);

    return;
}

uint32_t HalCpu_GetEccErrorValue(TcmType_t tcmtype)
{
    ClusterId_t clusterId;
    uint32_t temp = 0;

    if ((tcmtype == cInstructionTcm) || (tcmtype == cDataTcm))
    {
        // Cortex R8 chapter 4.3.18 Ram Access ECC Register
        // ITCM/DTCM ECC value for debug RAM operation[6:0]
        __asm volatile(
            "MRC     p15, 0, %[temp], c15, c1, 3           \n"
            : [temp] "=r" (temp)
        );
    }
    else if (tcmtype == cShareSram)
    {
        // ECC error syndorm [7:0]
        clusterId = HalCpu_GetClusterId();
        temp = rCpuif[clusterId].eccErrValue.all;
    }

    return temp;
}

uint32_t HalCpu_GetEccErrorAddress(TcmType_t tcmtype, BankOfCacheEntryType_t entry)
{
    ClusterId_t clusterId;
    uint32_t temp = 0;
    uint32_t registervalue = 0;

    switch (tcmtype)
    {
        case cInstructionTcm:
            __asm volatile(
                "MRC p15, 0, %[registervalue], c15, c5, 0      \n"
                : [registervalue] "=r" (registervalue)
            );

            // [19:2] Faulty address where error has occurred
            temp = ((registervalue >> 2) & 0x3FFFF) + ITCM_C0C0_ADDR;
            break;
        case cDataTcm:
            __asm volatile(
                "MRC p15, 0, %[registervalue], c15, c4, 0      \n"
                : [registervalue] "=r" (registervalue)
            );

            // [19:2] Faulty address where error has occurred
            temp = ((registervalue >> 2) & 0x3FFFF) + DTCM_C0C0_ADDR;
            break;
        case cInstructionCacheRam:
            if (entry == cBankOfEntry0)
            {
                __asm volatile(
                    "MRC p15, 0, %[registervalue], c15, c3, 0      \n"
                    : [registervalue] "=r" (registervalue)
                );
            }
            else if (entry == cBankOfEntry1)
            {
                __asm volatile(
                    "MRC p15, 0, %[registervalue], c15, c3, 1      \n"
                    : [registervalue] "=r" (registervalue)
                );
            }
            else if (entry == cBankOfEntry2)
            {
                __asm volatile(
                    "MRC p15, 0, %[registervalue], c15, c3, 2      \n"
                    : [registervalue] "=r" (registervalue)
                );
            }
            temp = ((registervalue >> 5) & 0x1FF);   // [13:5] Faulty address where error has occurred
            break;
        case cDataCacheRam:
            if (entry == cBankOfEntry0)
            {
                __asm volatile(
                    "MRC p15, 0, %[registervalue], c15, c2, 0      \n"
                    : [registervalue] "=r" (registervalue)
                );
            }
            else if (entry == cBankOfEntry1)
            {
                __asm volatile(
                    "MRC p15, 0, %[registervalue], c15, c2, 1      \n"
                    : [registervalue] "=r" (registervalue)
                );
            }
            else if (entry == cBankOfEntry2)
            {
                __asm volatile(
                    "MRC p15, 0, %[registervalue], c15, c2, 2      \n"
                    : [registervalue] "=r" (registervalue)
                );
            }
            temp = ((registervalue >> 5) & 0x1FF);   // [13:5] Faulty address where error has occurred
            break;
        case cShareSram:
            clusterId = HalCpu_GetClusterId();
            temp = rCpuif[clusterId].eccErrAddr.all;
            break;
        default:
            break;
    }
    return temp;
}

uint32_t HalCpu_GetEccErrorDataHighEcc(TcmType_t tcmtype)
{
    ClusterId_t clusterId;
    uint32_t temp = 0;
    uint32_t registervalue;

    if ((tcmtype == cInstructionTcm) || (tcmtype == cDataTcm))
    {
        // Cortex R8 RADRHI
        __asm volatile(
            "MRC p15, 0, %[registervalue], c15, c1, 2   \n"
            : [registervalue] "=r" (registervalue)
        );
        temp = registervalue;
    }
    else if (tcmtype == cShareSram)
    {
        // Share SRAM
        clusterId = HalCpu_GetClusterId();

        temp = rCpuif[clusterId].eccErrData6332;
    }

    return temp;
}

uint32_t HalCpu_GetEccErrorDataLowEcc(TcmType_t tcmtype)
{
    ClusterId_t clusterId;
    uint32_t temp = 0;
    uint32_t registervalue;

    if ((tcmtype == cInstructionTcm) || (tcmtype == cDataTcm))
    {
        // Cortex R8 RADRLO
        __asm volatile(
            "MRC p15, 0, %[registervalue], c15, c1, 1   \n"
            : [registervalue] "=r" (registervalue)
        );
        temp = registervalue;
    }
    else if (tcmtype == cShareSram)
    {
        // Share SRAM
        clusterId = HalCpu_GetClusterId();
        temp = rCpuif[clusterId].eccErrData310;
    }

    return temp;
}

void HalCpu_SsramRmwEnable(bool switchBit)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();
    rCpuif[clusterId].eccErrEnable.b.RMW = switchBit;
}

void HalCpu_MemEccTest(uint32_t type, uint32_t para1, uint32_t para2)
{
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
