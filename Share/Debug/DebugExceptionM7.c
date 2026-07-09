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
//! @file
//! @brief Exception handlers and debug functions\n
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_CODE_DRAM
#include "Debug.h"
#include "HalCpu.h"
#include "ArmIntrinsics.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct ATTR_PACKED
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r12;
    uint32_t lr;
    uint32_t pc;
    uint32_t psr;
} ExceptionStackFrame_t;

typedef struct ATTR_PACKED
{
    /* r4 ~ r11 register */
    uint32_t r4;
    uint32_t r5;
    uint32_t r6;
    uint32_t r7;
    uint32_t r8;
    uint32_t r9;
    uint32_t r10;
    uint32_t r11;

    ExceptionStackFrame_t exceptionStackFrame;
} StackFrame_t;

typedef struct ATTR_PACKED
{
    uint32_t excReturn;
    StackFrame_t stackFrame;
}  ExceptionInfo_t;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static uint32_t GetMsp(void);
static uint32_t GetPsp(void);
static void DumpStack(uint32_t stackPointer);
static void DumpCode(uint32_t pc);
static void DebugUsageFault(StackFrame_t* stackFrame);
static void DebugBusFault(StackFrame_t* stackFrame);
static void DebugMemManageFault(StackFrame_t* stackFrame);
static void DebugFaults(StackFrame_t* stackFrame);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//
//  VARIABLE DECLARATION WITH INITIAL VALUE DOESN'T WORK !!!
//  UNINTIALIZED VARIABLE DECLARATION ONLY !!!
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    @brief  HardFault handler.

    @param[in]  ExceptionInfo_t Exception information.

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_HardFault(ExceptionInfo_t *exceptionInfo)
{
    StackFrame_t *stackFrame = &exceptionInfo->stackFrame;
    uint32_t stackPointer = 0;

    if (GET_BIT(exceptionInfo->excReturn, 3u) == 0)
    {
        Debug_Log(cLogCommon, cLogError, ("HardFault on Handler mode\r\n"));
    }
    else
    {
        Debug_Log(cLogCommon, cLogError, ("HardFault on Thread mode\r\n"));
    }

    Debug_Log(cLogCommon, cLogError, ("ExcReturn: 0x%08x\r\n", exceptionInfo->excReturn));

    if (GET_BIT(exceptionInfo->excReturn, 2u) == 0)
    {
        stackPointer = GetMsp();

        Debug_Log(cLogCommon, cLogError, ("Use MSP:Current 0x%08x\r\n", stackPointer));
        Debug_Log(cLogCommon, cLogError, ("Use MSP:Valid 0x%08x\r\n", stackPointer + (uint32_t)(sizeof(uint32_t) * 18u)));
    }
    else
    {
        stackPointer = GetPsp();

        Debug_Log(cLogCommon, cLogError, ("Use PSP:Current 0x%08x\r\n", stackPointer));
        Debug_Log(cLogCommon, cLogError, ("Use PSP:Valid 0x%08x\r\n", stackPointer + (uint32_t)(sizeof(uint32_t) * 18u)));
    }

    Debug_Log(cLogCommon, cLogError, ("r00: 0x%08x\n", stackFrame->exceptionStackFrame.r0));
    Debug_Log(cLogCommon, cLogError, ("r01: 0x%08x\n", stackFrame->exceptionStackFrame.r1));
    Debug_Log(cLogCommon, cLogError, ("r02: 0x%08x\n", stackFrame->exceptionStackFrame.r2));
    Debug_Log(cLogCommon, cLogError, ("r03: 0x%08x\n", stackFrame->exceptionStackFrame.r3));
    Debug_Log(cLogCommon, cLogError, ("r04: 0x%08x\n", stackFrame->r4));
    Debug_Log(cLogCommon, cLogError, ("r05: 0x%08x\n", stackFrame->r5));
    Debug_Log(cLogCommon, cLogError, ("r06: 0x%08x\n", stackFrame->r6));
    Debug_Log(cLogCommon, cLogError, ("r07: 0x%08x\n", stackFrame->r7));
    Debug_Log(cLogCommon, cLogError, ("r08: 0x%08x\n", stackFrame->r8));
    Debug_Log(cLogCommon, cLogError, ("r09: 0x%08x\n", stackFrame->r9));
    Debug_Log(cLogCommon, cLogError, ("r10: 0x%08x\n", stackFrame->r10));
    Debug_Log(cLogCommon, cLogError, ("r11: 0x%08x\n", stackFrame->r11));
    Debug_Log(cLogCommon, cLogError, ("r12: 0x%08x\n", stackFrame->exceptionStackFrame.r12));
    Debug_Log(cLogCommon, cLogError, (" lr: 0x%08x\n", stackFrame->exceptionStackFrame.lr));
    Debug_Log(cLogCommon, cLogError, (" pc: 0x%08x\n", stackFrame->exceptionStackFrame.pc));
    Debug_Log(cLogCommon, cLogError, ("psr: 0x%08x\r\n", stackFrame->exceptionStackFrame.psr));

    DebugFaults(stackFrame);
    DumpStack(stackPointer + (uint32_t)(sizeof(uint32_t) * 18u));

    if (GET_BIT(exceptionInfo->excReturn, 4u) == 0)
    {
        Debug_Log(cLogCommon, cLogError, ("FPU active! Need implement it!!!\r\n"));
    }

    HALT();
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief  Get main stack pointer.

    @param[in]  void

    @return     uint32_t    Return the main stack pointer
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint32_t GetMsp(void)
{
    uint32_t result;
    __asm volatile (
        "MRS    %0, MSP                                 \n"

        : "=r" (result)
    );
    return (result);
}

//-----------------------------------------------------------------------------
/**
    @brief  Get process stack pointer.

    @param[in]  void

    @return     uint32_t    Return the process stack pointer
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint32_t GetPsp(void)
{
    uint32_t result;
    __asm volatile (
        "MRS    %0, PSP                                 \n"

        : "=r" (result)
    );
    return (result);
}

//-----------------------------------------------------------------------------
/**
    @brief  Dump stack.

    @param[in]  uint32_t    Stack pointer

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DumpStack(uint32_t stackPointer)
{
    Debug_Log(cLogCommon, cLogError, ("Stack Top:\n"));

    Debug_DumpMemU32(stackPointer, 512u);

    Debug_Log(cLogCommon, cLogError, ("Stack Bottom:\r\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief  Dump code.

    @param[in]  uint32_t    Program counter

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DumpCode(uint32_t pc)
{
    Debug_Log(cLogCommon, cLogError, ("Code Start:\n"));

    Debug_DumpMemU32(pc - (uint32_t)(sizeof(uint32_t) * 16u), 256u);

    Debug_Log(cLogCommon, cLogError, ("Code End:\r\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief  Debug Usage Fault.

    @param[in]  StackFrame_t*   The pointer of Stack Frame

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DebugUsageFault(StackFrame_t* stackFrame)
{
    Debug_Log(cLogCommon, cLogError, ("UsageFault:0x%08x\r\n", rCortexM7PPB.sysCtrl.cfsr.b.ufsr.value));

    if (rCortexM7PPB.sysCtrl.cfsr.b.ufsr.b1.UNDEFINSTR)
    {
        Debug_Log(cLogCommon, cLogError, ("UsageFault:UNDEFINSTR\n"));
        Debug_Log(cLogCommon, cLogError, ("Compare code in address 0x%08x between assemly file and your runtime memory\r\n",
                                          stackFrame->exceptionStackFrame.pc));
        DumpCode(stackFrame->exceptionStackFrame.pc);
    }

    if (rCortexM7PPB.sysCtrl.cfsr.b.ufsr.b1.INVSTATE)
    {
        Debug_Log(cLogCommon, cLogError, ("UsageFault:INVSTATE\n"));
        uint32_t result0 = 0, result1 = 0, result2 = 0, result3 = 0;
        uint32_t result4 = 0, result5 = 0, result6 = 0;


        __asm volatile(

            "MRS     %[APSR],      APSR         \n"
            "MRS     %[EPSR],      EPSR         \n"
            "MRS     %[IPSR],      IPSR         \n"
            "MRS     %[PRIMASK],   PRIMASK      \n"
            "MRS     %[FAULTMASK], FAULTMASK    \n"
            "MRS     %[BASEPRI],   BASEPRI      \n"
            "MRS     %[CONTROL],   CONTROL      \n"

            :[APSR]       "=&r" (result0),
             [EPSR]       "=&r" (result1),
             [IPSR]       "=&r" (result2),
             [PRIMASK]    "=&r" (result3),
             [FAULTMASK]  "=&r" (result4),
             [BASEPRI]    "=&r" (result5),
             [CONTROL]    "=&r" (result6)
        );
        Debug_Log(cLogCommon, cLogError, ("APSR|%x EPSR|%x IPSR|%x PRIMASK|%x FAULTMASK|%x BASEPRI|%x CONTROL|%x\r\n",
                                          result0, result1, result2, result3, result4, result5, result6));

    }

    if (rCortexM7PPB.sysCtrl.cfsr.b.ufsr.b1.DIVBYZERO0)
    {
        Debug_Log(cLogCommon, cLogError, ("UsageFault:DIVBYZERO0\n"));
        Debug_Log(cLogCommon, cLogError, ("Check code in address 0x%08x. Divide by zero error has occurred\r\n",
                                          stackFrame->exceptionStackFrame.pc, rCortexM7PPB.sysCtrl.mmfar));
        DumpCode(stackFrame->exceptionStackFrame.pc);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Debug Bus Fault.

    @param[in]  StackFrame_t*   The pointer of Stack Frame

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DebugBusFault(StackFrame_t* stackFrame)
{
    Debug_Log(cLogCommon, cLogError, ("BusFault:0x%08x\r\n", rCortexM7PPB.sysCtrl.cfsr.b.ufsr.value));
}

//-----------------------------------------------------------------------------
/**
    @brief  Debug Memory Management Fault.

    @param[in]  StackFrame_t*   The pointer of Stack Frame

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DebugMemManageFault(StackFrame_t* stackFrame)
{
    Debug_Log(cLogCommon, cLogError, ("MemManageFault:0x%08x\r\n", rCortexM7PPB.sysCtrl.cfsr.b.mfsr.value));

    if (rCortexM7PPB.sysCtrl.cfsr.b.mfsr.b1.DACCVIOL)
    {
        Debug_Log(cLogCommon, cLogError, ("MemManageFault:DACCVIOL\n"));
        Debug_Log(cLogCommon, cLogError, ("Check code in address 0x%08x. It violate the data access rule at address:0x%08x\r\n",
                                          stackFrame->exceptionStackFrame.pc, rCortexM7PPB.sysCtrl.mmfar));
    }

    if (rCortexM7PPB.sysCtrl.cfsr.b.mfsr.b1.IACCVIOL)
    {
        Debug_Log(cLogCommon, cLogError, ("MemManageFault:IACCVIOL\n"));
        Debug_Log(cLogCommon, cLogError, ("Check the previous BL or BLX instruction of LR.\n"));
        Debug_Log(cLogCommon, cLogError, ("LR instruction is in address 0x%08x. It violate the instruction fetch rule\r\n",
                                          stackFrame->exceptionStackFrame.lr - 1u));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Debug Faults.

    @param[in]  StackFrame_t*   The pointer of Stack Frame

    @return     void
**/
//-----------------------------------------------------------------------------
static void DebugFaults(StackFrame_t* stackFrame)
{
    Debug_Log(cLogCommon, cLogError, ("Fault Status:\r\n"));

    Debug_Log(cLogCommon, cLogError, ("Exception Fault status (CFSR)= 0x%08X (UndefInstruction= %1d, InvalidState= %1d, ZeroDivision= %1d, InstructionFetchError= %1d, DataAccessError= %1d )\n",
        rCortexM7PPB.sysCtrl.cfsr.all,
        rCortexM7PPB.sysCtrl.cfsr.b.ufsr.b1.UNDEFINSTR,
        rCortexM7PPB.sysCtrl.cfsr.b.ufsr.b1.INVSTATE,
        rCortexM7PPB.sysCtrl.cfsr.b.ufsr.b1.DIVBYZERO0,
        rCortexM7PPB.sysCtrl.cfsr.b.mfsr.b1.IACCVIOL,
        rCortexM7PPB.sysCtrl.cfsr.b.mfsr.b1.DACCVIOL));


    if (rCortexM7PPB.sysCtrl.hfsr.b.VECTTBL)
    {
        Debug_Log(cLogCommon, cLogError, ("Vector table read fault\r\n"));
    }

    if (rCortexM7PPB.sysCtrl.cfsr.b.ufsr.value)
    {
        DebugUsageFault(stackFrame);
    }

    if (rCortexM7PPB.sysCtrl.hfsr.b.FORCED)
    {
        Debug_Log(cLogCommon, cLogError, ("Processor has escalated a configurable-priority exception to HardFault\r\n"));

        if (rCortexM7PPB.sysCtrl.cfsr.b.ufsr.value)
        {
            DebugUsageFault(stackFrame);
        }

        if (rCortexM7PPB.sysCtrl.cfsr.b.bfsr.value)
        {
            DebugBusFault(stackFrame);
        }

        if (rCortexM7PPB.sysCtrl.cfsr.b.mfsr.value)
        {
            DebugMemManageFault(stackFrame);
        }
    }

    if (rCortexM7PPB.sysCtrl.hfsr.b.DEBUGEVT)
    {
        Debug_Log(cLogCommon, cLogError, ("Debug event has occurred\r\n"));
    }

}
