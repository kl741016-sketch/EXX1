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
//
//! @file
//! @brief Exception handlers and debug functions\n
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "Debug.h"
#include "HalCpu.h"
#include "ArmIntrinsics.h"
#include "FwConfig.h"
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDump.h"
#endif
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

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

/**
 * Called when a null pointer is accessed.
 */
void Debug_NullPointerAccess(void)
{
    uint32_t currentStackPointer = __current_sp();
    uint32_t returnAddress;

    __asm volatile(
        "MOV %[result], lr          \n"
        :[result] "=&r" (returnAddress)
    );
    Debug_Log(cLogCommon, cLogInfo, ("[SP=%X, LR=%X]\n", currentStackPointer, returnAddress));
    #if (DEBUGDUMP_ENABLE == TRUE)
        DebugDump_Trigger(MAIN_STOP_HW_ERROR, returnAddress, currentStackPointer, __FILE__, __LINE__);
    #endif
    HALT();
}

//-----------------------------------------------------------------------------
/**
    Software Interrupt exception hanlder.\n
      - Print exception message and looping forever.\n

    @param[in]  exceptionAddress    exception address
    @param[in]  stackPointer        current stack pointer
    @param[in]  swiNumber           SWI number

**/
//-----------------------------------------------------------------------------
void Debug_Swi(uint32_t exceptionAddress, uint32_t stackPointer, uint32_t swiNumber)
{
    Debug_Log(cLogCommon, cLogError, ("<ERROR:0x%X> SWI @0x%X sp=0x%X swi#=0x%X\n", cEcHalCpuSwi, exceptionAddress,stackPointer,swiNumber));
    #if (DEBUGDUMP_ENABLE == TRUE)
        DebugDump_Trigger(MAIN_STOP_HW_ERROR, exceptionAddress, stackPointer, __FILE__, __LINE__);
    #endif
    HALT();
}

//-----------------------------------------------------------------------------
/**
    Prefetch abort exception hanlder.\n
      - Print exception message and looping forever.\n

    @param[in]  exceptionAddress    exception address
    @param[in]  stackPointer        current stack pointer
    @param[in]  reserved            reserved

**/
//-----------------------------------------------------------------------------
void Debug_PrefetchAbort(uint32_t exceptionAddress, uint32_t stackPointer, uint32_t reserved)
{
    uint32_t dfar;

    __asm volatile(
        "MRC p15, 0, %[result], c6, c0          \n"
        :[result] "=&r" (dfar)
    );

    Debug_Log(cLogCommon, cLogError, ("<ERROR:0x%X> P-ABORT @0x%X sp=0x%X dfar=0x%X\n", cEcHalCpuPrefetchAbort,exceptionAddress, stackPointer, dfar));
    #if (DEBUGDUMP_ENABLE == TRUE)
        DebugDump_Trigger(MAIN_STOP_HW_ERROR, exceptionAddress, stackPointer, __FILE__, __LINE__);
    #endif
    HALT();
}

//-----------------------------------------------------------------------------
/**
    Data abort exception hanlder.\n
      - Print exception message and looping forever.\n

    @param[in]  exceptionAddress    exception address
    @param[in]  stackPointer        current stack pointer
    @param[in]  faultStatus         data fault status

**/
//-----------------------------------------------------------------------------
void Debug_DataAbort(uint32_t exceptionAddress, uint32_t stackPointer, uint32_t faultStatus)
{
    uint32_t dfar;

    __asm volatile(
        "MRC p15, 0, %[result], c6, c0          \n"
        :[result] "=&r" (dfar)
    );
    Debug_Log(cLogCommon, cLogError, ("<ERROR:0x%X> D-ABORT @0x%X sp=0x%X df=0x%X dfar=0x%X\n", cEcHalCpuDataAbort, exceptionAddress, stackPointer, faultStatus, dfar));
    #if (DEBUGDUMP_ENABLE == TRUE)
        DebugDump_Trigger(MAIN_STOP_HW_ERROR, exceptionAddress, stackPointer, __FILE__, __LINE__);
    #endif
    HALT();
}

//-----------------------------------------------------------------------------
/**
    Undefined Instruction exception hanlder.\n
      - Print exception message and looping forever.\n

    @param[in]  exceptionAddress    exception address
    @param[in]  stackPointer        current stack pointer
    @param[in]  reserved            reserved (shall be 0)

**/
//-----------------------------------------------------------------------------
void Debug_UndefInst(uint32_t exceptionAddress, uint32_t stackPointer, uint32_t reserved)
{
    Debug_Log(cLogCommon, cLogError, ("<ERROR:0x%X> UNDEF INST @0x%X sp=0x%X\n", cEcHalCpuUndefInst, exceptionAddress,stackPointer));
    #if (DEBUGDUMP_ENABLE == TRUE)
        DebugDump_Trigger(MAIN_STOP_HW_ERROR, exceptionAddress, stackPointer, __FILE__, __LINE__);
    #endif
    HALT();
}

/**
 * This function is called whenever there is a divide/modulo by zero executed by the arm libraries.
 *
 * @return Nothing, because this functions asserts.
 */
/*void __aeabi_idiv0(void)
{
    // Get the address which invoked the divide/modulo from the stack.
    uint32_t* stackPointer  = (uint32_t*)__current_sp();
    uint32_t  returnAddress = (stackPointer[3] & 0xFFFFFFFE); // Remove the last bit of the address which indicates if it's Arm or Thumb code.

    Debug_Log(cLogCommon, cLogError|cLogHistoryError, ("Divide by zero @0x%08X\n", returnAddress));
    HALT();
}
*/
