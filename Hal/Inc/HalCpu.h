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
//! @file   HalCpu.h
//! @brief  The CPU module APIs header file.
//!
//=============================================================================
#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "ArmIntrinsics.h"
#include "HalCpuM7Peripherals.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
/// @brief  Arm mode definations
#define MODE_USER               (0x10)        ///< ARM USER
#define MODE_FIQ                (0x11)        ///< ARM FIQ
#define MODE_IRQ                (0x12)        ///< ARM IRQ
#define MODE_SVC                (0x13)        ///< ARM SUPERVISOR
#define MODE_ABT                (0x17)        ///< ARM ABORT
#define MODE_UDF                (0x1B)        ///< ARM UNDEFINED
#define MODE_SYS                (0x1F)        ///< ARM SYSTEM
#define MODE_MASK               (0x1F)        ///< ARM mode mask

#define MODE_THUMB              (0x20)        ///< THUMB Instruction mode

#define F_BIT                   (0x40)        ///< ARM FIQ BIT (set means disable)
#define I_BIT                   (0x80)        ///< ARM IRQ BIT (set means disable)

/// @brief  Critical section for single CPU access region
#define BEGIN_CS bool _isIrqEnabled = HalCpu_DisableIrq();

#define END_CS              \
    if (_isIrqEnabled)      \
    {                       \
        HalCpu_EnableIrq(); \
    }

/// @brief  Critical section for multi-CPU access region
#define BEGIN_MULTI_CS(_spinLockId)             \
    bool _isIrqEnabled = HalCpu_DisableIrq();   \
    HalCpu_SpinLock((_spinLockId));

#define END_MULTI_CS(_spinLockId)               \
    HalCpu_SpinUnlock((_spinLockId));           \
    if (_isIrqEnabled)                          \
    {                                           \
        HalCpu_EnableIrq();                     \
    }

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
/// @brief  Cluster ID types
typedef enum ClusterId_t
{
    cCluster0 = 0,                  ///< R8 cluster#0
    cCluster1,                      ///< R8 cluster#1
    cCluster2,                      ///< M7 core0 & core1
    cNumberOfClusters               ///< Number of clusters
} ClusterId_t;

/// @brief  Core ID types
typedef enum CoreId_t
{
    cCore0 = 0,                     ///< Core 0
    cCore1,                         ///< Core 1
    cCore2,                         ///< Core 2
    cCore3,                         ///< Core 3
    cNumberOfCores                  ///< Number of cores
} CoreId_t;

/// @brief  Set or Long Jump Parameter;
typedef enum JumpParam_t
{
    cFromSetJump = 0,               ///< Set Jump return value
    cFromLongJmp                    ///< Long Jump return value
} JumpParam_t;

/// @brief  TCM Type;
typedef enum TcmType_t
{
    cInstructionTcm = 0,            ///< Instruction TCM (cR8/cM7)
    cDataTcm,                       ///< Data TCM (cR8/cM7)
    cM7DataTcm0,                    ///< Data TCM 0 (cM7)
    cM7DataTcm1,                    ///< Data TCM 1 (cM7)
    cShareSram,                     ///< Share SRAM (cR8)
    cInstructionCacheRam,           ///< Instruction Cache RAM (cR8/cM7)
    cDataCacheRam,                  ///< Data Cache RAM (cR8/cM7)
    cSnoopControlUnitRam            ///< Snoop Control Unit (SCU) RAM (cR8)
} TcmType_t;

/// @brief  Banks of Cache Entry;
typedef enum BankOfCacheEntryType_t
{
    cBankOfEntry0 = 0,              ///< Bank Of cache entry 0
    cBankOfEntry1,                  ///< Bank Of cache entry 1
    cBankOfEntry2,                  ///< Bank Of cache entry 2
    cBankOfEntryNone
} BankOfCacheEntryType_t;

/// @brief  Spinlock identifier used by HAL
typedef enum HalSpinLockId_t
{
    cSpinLockSerialFlash,           ///< Serial flash
    cSpinLockEhsm,                  ///< Ehsm
    cNumberOfHalSpinLocks,          ///< Number of spinlocks, do not put any spinlock ids below this line
} HalSpinLockId_t;

//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
 *  @brief  One-time initialization of CPU core HW.
 *
 *  @details
 *        - Each core have to call this API to initialize the spinlock with
            the same base address.
          - Enables performance monitor counter for Cortex-R8 core.
 *
 *  @param[in]   spinlockBase   Spin lock base address.
 *
 *  @return      Error_t        return the error code.
**/
//-----------------------------------------------------------------------------
Error_t HalCpu_OneTimeInit(uint32_t spinlockBase);

void HalCpu_WaitForFwUpdated(uint32_t cpuId, volatile uint32_t* otfStatus);

//-----------------------------------------------------------------------------
/**
 *  @brief  Returns the current Cluster ID.
 *
 *  @param[in]  void
 *
 *  @return     ClusterId_t     returns the current Cluster ID
**/
//-----------------------------------------------------------------------------
ClusterId_t HalCpu_GetClusterId(void);

//-----------------------------------------------------------------------------
/**
 *  @brief  Returns the current core ID.
 *
 *  @param[in]  void
 *
 *  @return     CoreId_t    returns the current core ID
**/
//-----------------------------------------------------------------------------
CoreId_t HalCpu_GetCoreId(void);

//-----------------------------------------------------------------------------
/**
 *  @brief  Remove the CPU from HALT state.
 *
 *  @param[in]  core    Bit0-3 - Cluster0, Bit4-7 - Cluster1 , Bit8-11 - Cortex-M7
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
void HalCpu_RemoveCoreHalt(uint32_t core);

//-----------------------------------------------------------------------------
/**
 *  @brief  Reboot SoC.
 *
 *  @param[in]  void
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
void HalCpu_Reboot(void);

//-----------------------------------------------------------------------------
/**
 *  @brief Delay for the given number of loop count.
 *
 *  @param[in]  loopCount   loop count to delay
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
void HalCpu_DelayLoop(uint32_t loopCount) ATTR_NAKED;

//-----------------------------------------------------------------------------
/**
 *  @brief  Delay for the given number of micro-seconds by CPU looping.
 *
 *  @param[in]  uSec    delay time in us
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
void HalCpu_DelayUsec(uint32_t uSec);

//-----------------------------------------------------------------------------
/**
 *  @brief  Delay for the given number of milli-seconds by CPU looping.
 *
 *  @param[in]  mSec    delay time in ms
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
void HalCpu_DelayMsec(uint32_t mSec);

//-----------------------------------------------------------------------------
/**
 *  @brief  Wait for interrupt (CPU stopped and wake up for new interrupt).
 *
 *  @param[in]  void
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
void HalCpu_WaitForInterrupt(void);

//-----------------------------------------------------------------------------
/**
 *  @brief  Enable interrupt request.
 *
 *  @param[in]  void
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void HalCpu_EnableIrq(void);

//-----------------------------------------------------------------------------
/**
 *  @brief  Disable interrupt request.
 *
 *  @param[in]  void
 *
 *  @return     ture if previous IRQ status was enabled, false otherwise.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static bool HalCpu_DisableIrq(void);

//-----------------------------------------------------------------------------
/**
 *  @brief  Fluash all CPU cache.
 *
 *  @param[in]  void
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
void HalCpu_FlushCache(void) ATTR_NAKED;

//-----------------------------------------------------------------------------
/**
 *  @brief Invalidate all CPU cache.
 *
 *  @param[in]  void
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
void HalCpu_InvalidateCache(void) ATTR_NAKED;

//-----------------------------------------------------------------------------
/**
    @brief  Spin unlock by using LDREX/STREX instruction.

    @param[in]  id      Spin lock id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalCpu_SpinLock(uint8_t id);

//-----------------------------------------------------------------------------
/**
 *  @brief  Spin unlock by using LDR/STR instruction.
 *
 *  @param[in]  id      Spin lock id
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
void HalCpu_SpinUnlock(uint8_t id);

//-----------------------------------------------------------------------------
/**
 *  @brief  Performs an atomic addition to a variable.
 *
 *  @param[in|out]  pVariable    target variable
 *  @param[in]      value        the value to be added to the target variable
 *
 *  @return         void
**/
//-----------------------------------------------------------------------------
void HalCpu_AtomicAdd(int* pVariable, int value) ATTR_NAKED;

//-----------------------------------------------------------------------------
/**
 *  @brief  Performs an atomic subtraction from a variable.
 *
 *  @param[in|out]  pVariable    target variable
 *  @param[in]      value        the value to be subtraction from the target variable
 *
 *  @return         void
**/
//-----------------------------------------------------------------------------
void HalCpu_AtomicSubtract(int* pVariable, int value) ATTR_NAKED;

//-----------------------------------------------------------------------------
/**
 *  @brief  Get current CPU's mode.
 *
 *  @param[in]  void
 *
 *  @return     uint32_t    returns the current CPU mode
**/
//-----------------------------------------------------------------------------
uint32_t HalCpu_GetMode(void);

//-----------------------------------------------------------------------------
/**
 *  @brief  Get a current stack pointer
 *
 *  @param[in]  mode        CPU mode to get stack pointer
 *
 *  @return     uint32_t    returns the stack pointer.
**/
//-----------------------------------------------------------------------------
uint32_t HalCpu_GetStackPointer(uint32_t mode);

//-----------------------------------------------------------------------------
/**
 *  @brief  Get the current Saved Program Status Registers (SPSR)
 *
 *  @param[in]  void
 *
 *  @return     uint32_t    returns the SPSR.
**/
//-----------------------------------------------------------------------------
uint32_t HalCpu_GetSpsr(void);

//-----------------------------------------------------------------------------
/**
 *  @brief  Save CPU context (Set Jump).
 *
 *  @param[in]  pBuffAddr   buffer address for save the CPU context
 *
 *  @return     uint32_t    always return '0'
**/
//-----------------------------------------------------------------------------
uint32_t HalCpu_SetJump(void* pBuffAddr);

//-----------------------------------------------------------------------------
/**
 *  @brief  Restore CPU context (Long Jump).
 *
 *  @param[in]  pBuffAddr   buffer address for the CPU context to restore
 *  @param[in]  status      the return value for restore from set jump.
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
void HalCpu_LongJump(void* pBuffAddr, uint32_t status) ATTR_NAKED;

//-----------------------------------------------------------------------------
/**
 *  @brief  Enable performance monitor counter.
 *
 *  @param[in]  enable  true or false
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
void HalCpu_EnablePerformanceCounter(bool enable);

//-----------------------------------------------------------------------------
/**
 *  @brief  Reads the CPU performance monitor cycle counter.
 *
 *  @param[in]  void
 *
 *  @return     uint32_t    the performance monitor cycle counter
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalCpu_ReadPerformanceCounter(void);

//-----------------------------------------------------------------------------
/**
 *  @brief  Reset the CPU performance monitor cycle counter.
 *
 *  @param[in]  void
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalCpu_ResetPerformanceCounter(void);

//-----------------------------------------------------------------------------
/**
 *  @brief  This API is used to convert address from CPU address space to
 *          AXI address space for other AXI master accessible.
 *
 *  @param[in]  addr        address in CPU address space
 *
 *  @return     uint64_t    return AXI address
**/
//-----------------------------------------------------------------------------
uint64_t HalCpu_GetAxiAddr(uint64_t addr);

//-----------------------------------------------------------------------------
/**
 *  @brief  This API is used to convert address from AXI address space to
 *          CPU address space.
 *
 *  @param[in]  addr        address in AXI address space
 *
 *  @return     uint64_t    return CPU address
**/
//-----------------------------------------------------------------------------
uint64_t HalCpu_GetCoreAddr(uint64_t addr);

//-----------------------------------------------------------------------------
/**
 *  @brief  Enable DZ(R8) or DIV_0_TRP(M7) bit to trap the division by zero.
 *
 *  @param[in]  enable  true or false
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
void HalCpu_EnableDivideByZeroTrap(bool enable);

//-----------------------------------------------------------------------------
/**
 *  @brief  Is Enabled DZ(R8) or DIV_0_TRP(M7) bit to trap the division by zero.
 *
 *  @param[in]  void
 *
 *  @return     true or false
**/
//-----------------------------------------------------------------------------

bool HalCpu_IsEnabledDivideByZeroTrap(void);

//-----------------------------------------------------------------------------
//  Public Inline Function Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
 *  @brief  Insert a data memory barrier (DMB) instruction.
 *
 *  @param[in]  void
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void HalCpu_InsertDataMemoryBarrier(void)
{
#ifdef __arm__
    __asm volatile(
        "DMB        \n"
    );
#endif
}

//-----------------------------------------------------------------------------
/**
 *  @brief  Insert a data synchronization barrier (DSB) instruction.
 *
 *  @param[in]  void
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void HalCpu_InsertDataSynchronizationBarrier(void)
{
#ifdef __arm__
    __asm volatile(
        "DSB        \n"
    );
#endif
}

//-----------------------------------------------------------------------------
/**
 *  @brief  Flush the CPU pipeline
 *
 *  @param[in]  void
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void HalCpu_FlushPipeline(void)
{
#ifdef __arm__
    __asm volatile(
        "ISB        \n"
    );
#endif
}

//-----------------------------------------------------------------------------
/**
 *  @brief L1 Cache Enable/Disable
 *
 *  @param[in]  enable    Turn off or on Cache Function
 *                        - FALSE: Turn off Cache Function
 *                        - TRUE : Turn  on Cache Function
 *  @param[in]  tcmtype   Select tcmtype
**/
//-----------------------------------------------------------------------------
void HalCpu_CacheRamEnable(bool enable, TcmType_t tcmtype);

//-----------------------------------------------------------------------------
/**
 *  @brief ITCM/DTCM/Share SRAM ECC error Enable/Disable
 *
 *  @param[in]  enable    Turn on or off ECC Function
 *                        - FALSE: Turn  on ECC Function
 *                        - TRUE : Turn off ECC Function
 *  @param[in]  tcmtype   Select tcmtype
**/
//-----------------------------------------------------------------------------
void HalCpu_EccErrorEnable(bool enable, TcmType_t tcmtype);

//-----------------------------------------------------------------------------
/**
 *  @brief ITCM/DTCM/Share SRAM ECC error checking Enable/Disable
 *
 *  @param[in]  enable    Turn on or off ECC Function
 *                        - FALSE: Turn  on ECC Function
 *                        - TRUE : Turn off ECC Function
 *  @param[in]  tcmtype   Select tcmtype
**/
//-----------------------------------------------------------------------------
void HalCpu_EccErrorCheckingEnable(bool enable, TcmType_t tcmtype);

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

void HalCpu_ShareSramEccEnable(bool enable, ClusterId_t clusterId);

//-----------------------------------------------------------------------------
/**
 *  @brief ECC value
 *
 *  @param[in]  tcmtype
 *
 *  @return     The RAM ECC error data value
**/
//-----------------------------------------------------------------------------
uint32_t HalCpu_GetEccErrorValue(TcmType_t tcmtype);

//-----------------------------------------------------------------------------
/**
 *  @brief Cortex R8 chapter 4.3.19 ECC Error Register, Table 4-41 DTCMERR/ITCMERR address bit [19:2]
 *
 *  @param[in]  tcmtype
 *  @param[in]  entry
 *
 *  @return     The RAM module(DTCM/ITCM) ECC error data address
**/
//-----------------------------------------------------------------------------
uint32_t HalCpu_GetEccErrorAddress(TcmType_t tcmtype, BankOfCacheEntryType_t entry);

//-----------------------------------------------------------------------------
/**
 *  @brief Get ECC Error Data register High Double Word
 *
 *  @param[in]  tcmtype
 *
 *  @return     TCM/SSRAM ECC error data High Double Word [63:32]
**/
//-----------------------------------------------------------------------------
uint32_t HalCpu_GetEccErrorDataHighEcc(TcmType_t tcmtype);

//-----------------------------------------------------------------------------
/**
 *  @brief Get ECC Error Data register Low Double Word
 *
 *  @param[in]  tcmtype
 *
 *  @return     TCM/SSRAM ECC error data Low Double Word [31:00]
**/
//-----------------------------------------------------------------------------
uint32_t HalCpu_GetEccErrorDataLowEcc(TcmType_t tcmtype);

//-----------------------------------------------------------------------------
/**
 *  @brief  Enable interrupt request.
 *
 *  @param[in]  void
 *
 *  @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void HalCpu_EnableIrq(void)
{
    __enable_irq();
}

//-----------------------------------------------------------------------------
/**
 *  @brief  Disable interrupt request.
 *
 *  @param[in]  void
 *
 *  @return     ture if previous IRQ status was enabled, false otherwise.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static bool HalCpu_DisableIrq(void)
{
    return (__disable_irq() == 0);
}

//-----------------------------------------------------------------------------
/**
 *  @brief Enable/Disable Shared SRAM RMW function
 *
 *  @param[in]  switchBit   1: Enable, 0: Disable
 *
 *  @return     None
**/
//-----------------------------------------------------------------------------
void HalCpu_SsramRmwEnable(bool switchBit);

void HalCpu_MemEccTest(uint32_t type, uint32_t para1, uint32_t para2);

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif
