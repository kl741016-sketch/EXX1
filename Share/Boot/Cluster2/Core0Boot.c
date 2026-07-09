//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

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
#include "SysTypes.h"
#include "MemorySection.h"
#include "PcieIrq.h"
#include "NvmeIrq.h"
#include "Debug.h"
#include "MemoryEccM7.h"
#include "MemIo.h"

MODULE_SECTION_DRAM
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
#define MAX_EXCEPTIION      256     ///< Maximum exception number

#define STACK_MARGIN        4       ///< Stack align margin

#define STACK_PROC_SIZE     128     ///< Define the process stack size
#define STACK_MAIN_SIZE     512     ///< Define the main stack size

#define STACK_PROC_SIG      0x11    ///< Stack signature for process stack
#define STACK_MAIN_SIG      0x22    ///< Stack signature for main stack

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
void Reset_Handler(void);
static void Nmi_Handler(void);
static void HardFault_Handler(void);
static void MemManage_Handler(void);
static void BusFault_Handler(void);
static void UsageFault_Handler(void);
static void Svc_Handler(void);
static void DebugMon_Handler(void);
static void PendSV_Handler(void);
static void SysTick_Handler(void);
static void Reserved_Handler(void);

void MemEcc_TcmIrqHandler(void);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
///< Cortex-M7 stack
uint8_t ProcStack[STACK_PROC_SIZE] ATTR_ALIGNED(16);
uint8_t MainStack[STACK_MAIN_SIZE] ATTR_ALIGNED(16);

///< Cortex-M7 vector table, the minimum alignment is 32 words, enough for up to 16 interrupts.
const uint32_t VectorTable[MAX_EXCEPTIION] VECTOR_CODE =
{
    /// Stack point                              Exception number
    (uint32_t)&MainStack[STACK_MAIN_SIZE],  ///< 0  Initial SP value

    /// System handlers
    (uint32_t)Reset_Handler,                ///< 1  Reset
    (uint32_t)Nmi_Handler,                  ///< 2  NMI
    (uint32_t)HardFault_Handler,            ///< 3  Hard fault
    (uint32_t)MemManage_Handler,            ///< 4  Management fault
    (uint32_t)BusFault_Handler,             ///< 5  Bus fault
    (uint32_t)UsageFault_Handler,           ///< 6  Usage fault
    (uint32_t)Reserved_Handler,             ///< 7  Reserved
    (uint32_t)Reserved_Handler,             ///< 8  Reserved
    (uint32_t)Reserved_Handler,             ///< 9  Reserved
    (uint32_t)Reserved_Handler,             ///< 10 Reserved
    (uint32_t)Svc_Handler,                  ///< 11 SVCall
    (uint32_t)DebugMon_Handler,             ///< 12 Reserved for debug
    (uint32_t)Reserved_Handler,             ///< 13 Reserved
    (uint32_t)PendSV_Handler,               ///< 14 PendSv
    (uint32_t)SysTick_Handler,              ///< 15 SysTick
    (uint32_t)Reserved_Handler,             ///< 16 Reserved
    (uint32_t)Reserved_Handler,             ///< 17 Reserved
    (uint32_t)Reserved_Handler,             ///< 18 Reserved
    (uint32_t)Reserved_Handler,             ///< 19 Reserved
    (uint32_t)Reserved_Handler,             ///< 20 Reserved
    (uint32_t)Reserved_Handler,             ///< 21 Reserved
    (uint32_t)Reserved_Handler,             ///< 22 Reserved
    (uint32_t)Reserved_Handler,             ///< 23 Reserved
    (uint32_t)Pcie_IrqPort0PcieIrqHandler,  ///< 24 Reserved
    (uint32_t)Pcie_IrqPort1PcieIrqHandler,  ///< 25 Reserved
    (uint32_t)Reserved_Handler,             ///< 26 Reserved
    (uint32_t)Reserved_Handler,             ///< 27 Reserved
    (uint32_t)Pcie_IrqPerstIrqHandler,      ///< 28 Reserved
    (uint32_t)Pcie_IrqPerstIrqHandler,      ///< 29 Reserved
    (uint32_t)Pcie_IrqPerstIrqHandler,      ///< 30 Reserved
    (uint32_t)Reserved_Handler,             ///< 31 Reserved
    (uint32_t)Reserved_Handler,             ///< 32 Reserved
    (uint32_t)Reserved_Handler,             ///< 33 Reserved
    (uint32_t)Reserved_Handler,             ///< 34 Reserved
    (uint32_t)Reserved_Handler,             ///< 35 Reserved
    (uint32_t)Reserved_Handler,             ///< 36 Reserved
    (uint32_t)Nvme_Isr,                     ///< 37 Nvme interrupt 0 (w_combo_intp: combined all NVME interrupts from below)
    (uint32_t)Reserved_Handler,             ///< 38 Reserved
    (uint32_t)Reserved_Handler,             ///< 39 Reserved
    (uint32_t)Reserved_Handler,             ///< 40 Reserved
    (uint32_t)Reserved_Handler,             ///< 41 Reserved
    (uint32_t)Reserved_Handler,             ///< 42 Reserved
    (uint32_t)Reserved_Handler,             ///< 43 Reserved
    (uint32_t)Reserved_Handler,             ///< 44 Reserved
    (uint32_t)Reserved_Handler,             ///< 45 Reserved
    (uint32_t)Reserved_Handler,             ///< 46 Reserved
    (uint32_t)Reserved_Handler,             ///< 47 Reserved
    (uint32_t)Reserved_Handler,             ///< 48 Reserved
    (uint32_t)Reserved_Handler,             ///< 49 Reserved
    (uint32_t)Reserved_Handler,             ///< 50 Reserved
    (uint32_t)Reserved_Handler,             ///< 51 Reserved
    (uint32_t)Reserved_Handler,             ///< 52 Reserved
    (uint32_t)Reserved_Handler,             ///< 53 Reserved
    (uint32_t)Reserved_Handler,             ///< 54 Reserved
    (uint32_t)Reserved_Handler,             ///< 55 Reserved
    (uint32_t)Reserved_Handler,             ///< 56 Reserved
    (uint32_t)Reserved_Handler,             ///< 57 Reserved
    (uint32_t)Reserved_Handler,             ///< 58 Reserved
    (uint32_t)Reserved_Handler,             ///< 59 Reserved
    (uint32_t)Reserved_Handler,             ///< 60 Reserved
    (uint32_t)Reserved_Handler,             ///< 61 Reserved
    (uint32_t)Reserved_Handler,             ///< 62 Reserved
    (uint32_t)Reserved_Handler,             ///< 63 Reserved
    (uint32_t)Reserved_Handler,             ///< 64 Reserved
    (uint32_t)Reserved_Handler,             ///< 65 Reserved
    (uint32_t)Reserved_Handler,             ///< 66 Reserved
    (uint32_t)Reserved_Handler,             ///< 67 Reserved
    (uint32_t)Reserved_Handler,             ///< 68 Reserved
    (uint32_t)Reserved_Handler,             ///< 69 Reserved
    (uint32_t)Reserved_Handler,             ///< 70 Reserved
    (uint32_t)Reserved_Handler,             ///< 71 Reserved
    (uint32_t)Reserved_Handler,             ///< 72 Reserved
    (uint32_t)Reserved_Handler,             ///< 73 Reserved
    (uint32_t)Reserved_Handler,             ///< 74 Reserved
    (uint32_t)Reserved_Handler,             ///< 75 Reserved
    (uint32_t)Reserved_Handler,             ///< 76 Reserved
    (uint32_t)Reserved_Handler,             ///< 77 Reserved
    (uint32_t)Reserved_Handler,             ///< 78 Reserved
    (uint32_t)Reserved_Handler,             ///< 79 Reserved
    (uint32_t)Reserved_Handler,             ///< 80 Reserved
    (uint32_t)Reserved_Handler,             ///< 81 Reserved
    (uint32_t)Reserved_Handler,             ///< 82 Reserved
    (uint32_t)Reserved_Handler,             ///< 83 Reserved
    (uint32_t)Reserved_Handler,             ///< 84 Reserved
    (uint32_t)Reserved_Handler,             ///< 85 Reserved
    (uint32_t)Reserved_Handler,             ///< 86 Reserved
    (uint32_t)Reserved_Handler,             ///< 87 Reserved
    (uint32_t)Reserved_Handler,             ///< 88 Reserved
    (uint32_t)Reserved_Handler,             ///< 89 Reserved
    (uint32_t)Reserved_Handler,             ///< 90 Reserved
    (uint32_t)Reserved_Handler,             ///< 91 Reserved
    (uint32_t)Reserved_Handler,             ///< 92 Reserved
    (uint32_t)Reserved_Handler,             ///< 93 Reserved
    (uint32_t)Reserved_Handler,             ///< 94 Reserved
    (uint32_t)Reserved_Handler,             ///< 95 Reserved
    (uint32_t)Reserved_Handler,             ///< 96 Reserved
    (uint32_t)Reserved_Handler,             ///< 97 Reserved
    (uint32_t)Reserved_Handler,             ///< 98 Reserved
    (uint32_t)Reserved_Handler,             ///< 99 Reserved
    (uint32_t)Reserved_Handler,             ///< 100 Reserved
    (uint32_t)Reserved_Handler,             ///< 101 Reserved
    (uint32_t)Reserved_Handler,             ///< 102 Reserved
    (uint32_t)Reserved_Handler,             ///< 103 Reserved
    (uint32_t)Reserved_Handler,             ///< 104 Reserved
    (uint32_t)Reserved_Handler,             ///< 105 Reserved
    (uint32_t)Reserved_Handler,             ///< 106 Reserved
    (uint32_t)Reserved_Handler,             ///< 107 Reserved
    (uint32_t)Reserved_Handler,             ///< 108 Reserved
    (uint32_t)Reserved_Handler,             ///< 109 Reserved
    (uint32_t)Reserved_Handler,             ///< 110 Reserved
    (uint32_t)Reserved_Handler,             ///< 111 Reserved
    (uint32_t)Reserved_Handler,             ///< 112 Reserved
    (uint32_t)Reserved_Handler, //(uint32_t)Smbus_IrqHandler,             ///< 113 Reserved
    (uint32_t)Reserved_Handler,             ///< 114 Reserved
    (uint32_t)Reserved_Handler,             ///< 115 Reserved
    (uint32_t)Reserved_Handler,             ///< 116 Reserved
    (uint32_t)Reserved_Handler,             ///< 117 Reserved
    (uint32_t)Reserved_Handler,             ///< 118 Reserved
    (uint32_t)Reserved_Handler,             ///< 119 Reserved
    (uint32_t)Reserved_Handler,             ///< 120 Reserved
    (uint32_t)Reserved_Handler,             ///< 121 Reserved
    (uint32_t)Reserved_Handler,             ///< 122 Reserved
    (uint32_t)Reserved_Handler,             ///< 123 Reserved
    (uint32_t)Reserved_Handler,             ///< 124 Reserved
    (uint32_t)Reserved_Handler,             ///< 125 Reserved
    (uint32_t)Reserved_Handler, //(uint32_t)Ipc_IpccIntrHandle,           ///< 126 Reserved
    (uint32_t)Reserved_Handler,             ///< 127 Reserved
    (uint32_t)MemEcc_TcmIrqHandler,         ///< 128 Reserved
};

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

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
// void FillStack(void)
// {
//     MemFillU32(MainStack, STACK_MAIN_SIG, sizeof(MainStack) - 128);
//     MemFillU32(ProcStack, STACK_PROC_SIG, sizeof(ProcStack));
// }

//-----------------------------------------------------------------------------
/**
    @brief  Power on reset entry.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Reset_Handler(void)
{
    __asm volatile(
        /// Initial MSP PSP
        "LDR     R0, =MainStack + %c0 - %c2 \n"
        "MSR     msp, R0              \n"
        "LDR     R0, =ProcStack + %c1 - %c2 \n"
        "MSR     psp, R0              \n"

        /// Initial LR
        "MOVS    R0, #0xFFFFFFFF    \n"
        "MOV     LR, R0             \n"

        /// Enter Privileged mode and set MSP as the current stack.
        "MRS     R0, CONTROL        \n"
        "BIC     R0, R0, 0x3        \n"
        "MSR     CONTROL, R0        \n"

        /// Get initial MSP value
        // "MOVS    R0, #0             \n"
        // "LDR     R1, [R0]           \n"
        // "MOV     SP, R1             \n"

        // Fill pattern data to stack for easy debugging
        // ".global FillStack          \n"
        // "BL      FillStack          \n"

        /// Jump to main
        ".global  __main            \n"
        "BL       __main            \n"

        :
        : "i" (STACK_MAIN_SIZE), "i" (STACK_PROC_SIZE), "i" (STACK_MARGIN)
    );
}

//-----------------------------------------------------------------------------
/**
    @brief Non-maskable interrupt handler. This is the highest priority \
           exception other than reset.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void Nmi_Handler(void)
{
    Debug_Log(cLogCommon, cLogInfo, ("Nmi_Handler\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief HardFault exception handler.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void HardFault_Handler(void)
{
    // Please don't add code before this line in case the stack pointer value be impacted
    __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1       \n"
        ".balign 4                                          \n"

        "TST    lr, #0x04                                   \n" // AND bit_2 in LR, Result in Z
        "ITE    EQ                                          \n" // if Z=1(bit_2 in LR is zero)
        "MRSEQ  r0, msp                                     \n" // then, use MSP.
        "MRSNE  r0, psp                                     \n" // else, use PSP.

        "STMFD  r0!, {r4 - r11}                             \n" // push r4 - r11 register and exception return value
        "STMFD  r0!, {lr}                                   \n"

        "TST    lr, #0x04                                   \n" // AND bit_2 in LR, Result in Z
        "ITE    EQ                                          \n" // if Z=1(bit_2 in LR is zero)
        "MSREQ  msp, r0                                     \n" // then, update from r0 to MSP
        "MSRNE  psp, r0                                     \n" // else, update from r0 to PSP

        "PUSH   {lr}                                        \n"
        ".global Debug_HardFault                            \n"
        "BL     Debug_HardFault                             \n"
        "POP    {lr}                                        \n"

        "ORR    lr, lr, #0x04                               \n"
        "BX     lr                                          \n"
    );
}

//-----------------------------------------------------------------------------
/**
    @brief Memory Managment exception handler. A MemManage fault is an exception \
          that occurs because of a memory protection related fault.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void MemManage_Handler(void)
{
    // Do not enable memmanage fault. It will be escalated and handled by HardFault_Handler.
    Debug_Log(cLogCommon, cLogInfo, ("MemManage_Handler\n"));

    HALT();
}

//-----------------------------------------------------------------------------
/**
    @brief BusFault exception handler. A BusFault is an exception that occurs \
           because of a memory related fault for an instruction or data memory transaction.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void BusFault_Handler(void)
{
    // Do not enable bus fault. It will be escalated and handled by HardFault_Handler.
    Debug_Log(cLogCommon, cLogInfo, ("BusFault_Handler\n"));

    HALT();
}

//-----------------------------------------------------------------------------
/**
    @brief  UsageFault exception handler. A UsageFault is an exception that \
            occurs because of a fault related to instruction execution.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void UsageFault_Handler(void)
{
    // Do not enable usage fault. It will be escalated and handled by HardFault_Handler.
    Debug_Log(cLogCommon, cLogInfo, ("UsageFault_Handler\n"));

    HALT();
}

//-----------------------------------------------------------------------------
/**
    @brief  SVC exception hanlder. A supervisor call (SVC) is an exception \
            triggered by the SVC instruction.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void Svc_Handler(void)
{
    Debug_Log(cLogCommon, cLogInfo, ("Svc_Handler\n"));

}

//-----------------------------------------------------------------------------
/**
    @brief Debug Monitor exception handler.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void DebugMon_Handler(void)
{
    Debug_Log(cLogCommon, cLogInfo, ("DebugMon_Handler\n"));

}

//-----------------------------------------------------------------------------
/**
    @brief  PendSV exception handler. PendSV is an interrupt-driven request \
            for system-level service.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void PendSV_Handler(void)
{
    Debug_Log(cLogCommon, cLogInfo, ("PendSV_Handler\n"));

}

//-----------------------------------------------------------------------------
/**
    @brief System timer exception handler. A SysTick exception is an exception \
           the system timer generates when it reaches zero.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void SysTick_Handler(void)
{
    Debug_Log(cLogCommon, cLogInfo, ("SysTick_Handler\n"));

}

//-----------------------------------------------------------------------------
/**
    @brief Default function for Reserved interrupt handler

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void Reserved_Handler(void)
{
    Debug_Log(cLogSystem, cLogError, ("Do Not Enable Reserved Interrupt.\n"));
    HALT();
}
