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
* @file Boot.c
*
* Power on boot interrupt and exception handler for Cluster0 core0
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "DeviceTypes.h"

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
#define MODE_USER               0x10        ///< ARM USER
#define MODE_FIQ                0x11        ///< ARM FIQ
#define MODE_IRQ                0x12        ///< ARM IRQ
#define MODE_SVC                0x13        ///< ARM SUPERVISOR
#define MODE_ABT                0x17        ///< ARM ABORT
#define MODE_UDF                0x1B        ///< ARM UNDEFINED
#define MODE_SYS                0x1F        ///< ARM SYSTEM
#define MODE_MASK               0x1F        ///< ARM mode mask

#define MODE_THUMB              0x20        ///< THUMB Instruction mode

#define I_BIT                   0x80        ///< ARM IRQ BIT (set means disable)
#define F_BIT                   0x40        ///< ARM FIQ BIT (set means disable)

#define STACK_SVC_SIZE          16384       ///< Shall be multiple of 4
#define STACK_MARGIN            4           ///< Stack align margin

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

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
uint8_t SVC_Stack0[STACK_SVC_SIZE] ATTR_ALIGNED(16);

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
    @brief Power on reset entry point.

    @details
          - Disable all interrupt and setup stack pointer.
          - Setup the base address for ITCM and DTCM
          - Pre one time initialization for core components.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_NAKED void PowerOnResetEntry(void)
{
    __asm volatile(
        ".balign 4                              \n"

        // --- Initialize stack pointer registers
        // Enter IRQ mode and set up the stack pointer
        "MSR     CPSR_c, %4 | %c6 | %c7         \n"
        "LDR     sp,=SVC_Stack0 + %c8 - %c9     \n"

        // Program the DTCM base address
        "MRC p15, 0, r3, c9, c1, 0              \n"
        "LDR r3, =0x00800025                    \n"
        "MCR p15, 0, r3, c9, c1, 0              \n"

        // Program the ITCM base address
        "MRC p15, 0, r3, c9, c1, 1              \n"
        "LDR r3, =0x00000025                    \n"
        "MCR p15, 0, r3, c9, c1, 1              \n"

        // Setup system configuration register
        "MRC     p15, 0, r0, c1, c0, 0          \n"
        "AND     r0, r0, #0xFFFFDFFF            \n"     ///< Use RAM vector
        "ORR     r0, r0, #0xC00                 \n"     ///< Enable SWP instruction
        "MCR     p15, 0, r0, c1, c0, 0          \n"

        ".global  __main    \n"
        "BL       __main    \n"

        :
        :"J" (MODE_FIQ), "J" (MODE_IRQ), "J" (MODE_ABT),
         "J" (MODE_UDF), "J" (MODE_SVC), "J" (MODE_SYS),
         "J" (I_BIT), "J" (F_BIT),
         "i" (STACK_SVC_SIZE), "i" (STACK_MARGIN)
    );
}

