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

/***********************************************************************************
*
* @file Core0Boot.c
*
* Power on boot interrupt and exception handler for CLUSTER0 core0
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include "MemorySection.h"
#include "HalIrqGic.h"
#include "HalCpu.h"
#include "MemIo.h"
#include "BuildCommon.h"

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
#define STACK_MARGIN        4       ///< Stack align margin

#define STACK_FIQ_SIZE      16      ///< Shall be multiple of 4
#define STACK_IRQ_SIZE      512     ///< Shall be multiple of 4
#define STACK_ABT_SIZE      128     ///< Shall be multiple of 4
#define STACK_UDF_SIZE      16      ///< Shall be multiple of 4
#define STACK_SVC_SIZE      16      ///< Shall be multiple of 4
#define STACK_SYS_SIZE      1024    ///< Shall be multiple of 4

#define STACK_FIQ_SIG       0x11    ///< Stack signature for FIQ
#define STACK_IRQ_SIG       0x22    ///< Stack signature for IRQ
#define STACK_ABT_SIG       0x33    ///< Stack signature for SUPERVISOR
#define STACK_UDF_SIG       0x44    ///< Stack signature for ABORT
#define STACK_SVC_SIG       0x55    ///< Stack signature for UNDEFINED
#define STACK_SYS_SIG       0x66    ///< Stack signature for SYSTEM
#define STACK_WUP_SIG       0x77    ///< Stack signature for WAKEUP

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
void VectorTable0(void) VECTOR_CODE;

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
uint8_t FIQ_Stack0[STACK_FIQ_SIZE] ATTR_ALIGNED(16);
uint8_t IRQ_Stack0[STACK_IRQ_SIZE] ATTR_ALIGNED(16);
uint8_t ABT_Stack0[STACK_ABT_SIZE] ATTR_ALIGNED(16);
uint8_t UDF_Stack0[STACK_UDF_SIZE] ATTR_ALIGNED(16);
uint8_t SVC_Stack0[STACK_SVC_SIZE] ATTR_ALIGNED(16);
uint8_t SYS_Stack0[STACK_SYS_SIZE] ATTR_ALIGNED(16);

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief ARM vector table (Power on reset, Undefined instruction and so on)

    @details
          - This code must be located at address 0.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_NAKED void VectorTable0(void)
{
    __asm(".eabi_attribute Tag_ABI_align_preserved, 1");
    __asm(".balign 8");
    __asm(".arm");

    __asm(".global  Debug_NullPointerAccess");  // Kernel IRQ
    __asm("LDR  pc,=Debug_NullPointerAccess");  // Null pointer access
    __asm("LDR  pc,=UndefInstEntry0");          // undefined instruction
    __asm("LDR  pc,=SwiEntry0");                // software interrupt
    __asm("LDR  pc,=PrefetchAbortEntry0");      // prefetch abort
    __asm("LDR  pc,=DataAbortEntry0");          // data abort
    __asm("NOP");

#if _SHARE_==SHARE_RTOS
    __asm(".global  Kernel_IrqEntry");          // Kernel IRQ
    __asm("LDR  pc,=Kernel_IrqEntry");
    __asm(".global  Kernel_FiqEntry");          // Kernel FIQ
    __asm("LDR  pc,=Kernel_FiqEntry");
#else
    __asm("LDR  pc,=IrqEntry0");                // IRQ
    __asm("LDR  pc,=FiqEntry0");                // FIQ
#endif
}

//-----------------------------------------------------------------------------
/**
    @brief Power on reset entry point.

    @details
          - Disable all interrupt and setup stack pointer.
          - Pre one time initialization for core components.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_NAKED void PowerOnResetEntry0(void)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1       \n"
        ".balign 8                                          \n"
        ".arm                                               \n"

        // --- Initialize stack pointer registers
        // Enter FIQ mode and set up the stack pointer
        "MSR     CPSR_c, %0 | %c6 | %c7             \n"
        "LDR     sp,=FIQ_Stack0 + %c8 - %c14        \n"

        // Enter IRQ mode and set up the stack pointer
        "MSR     CPSR_c, %1 | %c6 | %c7             \n"
        "LDR     sp,=IRQ_Stack0 + %c9 - %c14        \n"

        // Enter prefetch and data Abort mode and set up the stack pointer
        "MSR     CPSR_c, %2 | %c6 | %c7             \n"
        "LDR     sp,=ABT_Stack0 + %c10 - %c14       \n"

        // Enter Undefined mode and set up the stack pointer
        "MSR     CPSR_c, %3 | %c6 | %c7             \n"
        "LDR     sp,=UDF_Stack0 + %c11 - %c14       \n"

        // Enter IRQ mode and set up the stack pointer
        "MSR     CPSR_c, %4 | %c6 | %c7             \n"
        "LDR     sp,=SVC_Stack0 + %c12 - %c14       \n"

        // Enter System mode and set up the stack pointer
        "MSR     CPSR_c, %5 | %c6 | %c7             \n"
        "LDR     sp,=SYS_Stack0 + %c13 - %c14       \n"

        // Program the DTCM base address
        "MRC p15, 0, r3, c9, c1, 0                  \n"
        "LDR r3, =0x00800025                        \n"
        "MCR p15, 0, r3, c9, c1, 0                  \n"

        // Program the ITCM base address
        "MRC p15, 0, r3, c9, c1, 1                  \n"
        "LDR r3, =0x00000025                        \n"
        "MCR p15, 0, r3, c9, c1, 1                  \n"

        // Setup system configuration register
        "MRC     p15, 0, r0, c1, c0, 0              \n"
        "AND     r0, r0, #0xFFFFDFFF                 \n"     ///< Use RAM vector
        "ORR     r0, r0, #0xC00                     \n"     ///< Enable SWP instruction
        "MCR     p15, 0, r0, c1, c0, 0              \n"

        // Fill pattern data to stack for easy debugging
        ".global FillStack0       \n"
        "BL      FillStack0       \n"

        ".global  __main    \n"
        "BL       __main    \n"

        :
        :"J" (MODE_FIQ), "J" (MODE_IRQ), "J" (MODE_ABT),
         "J" (MODE_UDF), "J" (MODE_SVC), "J" (MODE_SYS),
         "J" (I_BIT), "J" (F_BIT),
         "i" (STACK_FIQ_SIZE), "i" (STACK_IRQ_SIZE), "i" (STACK_ABT_SIZE),
         "i" (STACK_UDF_SIZE), "i" (STACK_SVC_SIZE), "i" (STACK_SYS_SIZE),
         "i" (STACK_MARGIN)
    );
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Undefined instruction excpetion handler

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_INT("UNDEF") void UndefInstEntry0(void)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1       \n"
        ".balign 8                                          \n"
        ".arm                                               \n"

        "SUBS    lr, lr, #4                                 \n"
        "PUSH    {r0-r3,r12,lr}                             \n"

        "MOV     r0,lr                                      \n"      // r0 = exception address
        "MOV     r1,sp                                      \n"     // r1 = stack pointer
        "MOV     r2,#0                                      \n"     // r2 = not used

        ".global Debug_UndefInst                            \n"
        "BLX     Debug_UndefInst                            \n"

        "POP     {r0-r3,r12,pc}                             \n"
        );
}
//-----------------------------------------------------------------------------
/**
    @brief Software interrupt(SWI) handler

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_INT("SWI") void SwiEntry0(void)
{
//    PUSH    {r0-r3,r12,lr}

//    MOV     r0,lr                           ; r0 = exception address
//    MOV     r1,sp                           ; r1 = stack pointer

//    MRS     r2,spsr                         ; test mode
//    AND     r2,r2,#MODE_THUMB               ;
//    CMP     r2,#0
//    BEQ     %F0

//    LDR     r2,[r0,#-2]                     ; r2 = SWI # for thumb mode
//    BIC     r2,r2,#0xFFFFFF00               ;
//    B       %F1
//0
//    LDR     r2,[r2,#-4]                     ; r2 = SWI # for arm mode
//    BIC     r2,r2,#0xFF000000
//1

//    IMPORT  Debug_Swi
//    BLX     Debug_Swi

//    POP     {r0-r3,r12,pc}^
}

//-----------------------------------------------------------------------------
/**
    @brief Prefetch abort exception handler

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_INT("ABORT") void PrefetchAbortEntry0(void)
{
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1       \n"
        ".balign 8                                          \n"
        ".arm                                               \n"

        "SUBS    lr, lr, #4                                 \n"
        "PUSH    {r0-r3,r12,lr}                             \n"

        "MOV     r0,lr                                      \n"      // r0 = exception address
        "MOV     r1,sp                                      \n"     // r1 = stack pointer
        "MOV     r2,#0                                      \n"     // r2 = not used

        ".global Debug_PrefetchAbort                        \n"
        "BLX     Debug_PrefetchAbort                        \n"

        "POP     {r0-r3,r12,pc}                             \n"
        );
}

//-----------------------------------------------------------------------------
/**
    @brief Data abort exception handler

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_INT("ABORT") void DataAbortEntry0(void)
{
    #if 0
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1       \n"
        ".balign 8                                          \n"
        ".arm                                               \n"

        "SUBS    lr, lr, #8                                 \n"
        "PUSH    {r0-r3,r12,lr}                             \n"

        "MOV     r0,lr                                      \n" // r0 = exception address
        "MOV     r1,sp                                      \n" // r1 = stack pointer
        "MRC     p15,0,r2,c5,c0,0                           \n" // r2 = data fault status

        ".global   Debug_DataAbort                          \n"
        "BLX     Debug_DataAbort                            \n"

        "POP     {r0-r3,r12,pc}                             \n"
        );
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Interrupt request(IRQ) handler

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_INT("IRQ") void IrqEntry0(void)
{
   HalIrqGic_Handler();
}

//-----------------------------------------------------------------------------
/**
    @brief Fast Interrupt request(FIQ) handler (NOT USED)

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_INT("FIQ") void FiqEntry0(void)
{
//#if _SHARE_==SHARE_IRQ
//    HalFiq_Handler();
//#endif
}

void FillStack0(void)
{
    MemFillU32(FIQ_Stack0, STACK_FIQ_SIG, sizeof(FIQ_Stack0));
    MemFillU32(IRQ_Stack0, STACK_IRQ_SIG, sizeof(IRQ_Stack0));
    MemFillU32(ABT_Stack0, STACK_ABT_SIG, sizeof(ABT_Stack0));
    MemFillU32(UDF_Stack0, STACK_UDF_SIG, sizeof(UDF_Stack0));
    MemFillU32(SVC_Stack0, STACK_SVC_SIG, sizeof(SVC_Stack0));
    MemFillU32(SYS_Stack0, STACK_SYS_SIG, sizeof(SYS_Stack0)-128);
}
