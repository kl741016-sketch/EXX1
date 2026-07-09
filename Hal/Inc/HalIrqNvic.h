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
* @file HalIrqNvic.h
*
* The IRQ module APIs header file, Only for M7
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "HalIrq.h"
#include "HalCpu.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define NVIC_SYS_EXCEPTION_CNT  (0x10)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief  IRQ Source Id Definition
typedef enum
{
    /// Timer interrupt
    cIrqAxResvB0TimerC2C0       = 0x1,  ///< Ax:reserved, B0:Timer interrupt for M7 core 0(only for B0)
    cIrqAxResvB0TimerC2C1       = 0x2,  ///< Ax:reserved, B0:Timer interrupt for M7 core 1(only for B0)
    cIrqAxResvB0R8Pmu2M7TaaInt8   = 0x3,  ///< Ax: reserved, B0: for R8, PMU interrupt 2. for M7, TAA interrupt for M7 core 0
    cIrqAxResvB0R8Pmu3M7TaaInt9   = 0x4,  ///< Ax: reserved, B0: for R8, PMU interrupt 3. for M7, TAA interrupt for M7 core 1
    /// PCIe interrupt
    cIrqPcie0ClkRxRdy           = 0x5,

    cIrqPcie1ClkRxRdy           = 0x6,

    /// Watchdog interrupt
    cIrqWatchDog                = 0x7,

    /// PCIe interrupt
    cIrqPciePort0               = 0x8,  ///< PCIe Port 0 (x4)
    cIrqPciePort1               = 0x9,  ///< PCIe Port 1 (X2)
    cIrqPciePhy                 = 0xA,  ///< PCIe Phy interrupt

    /// GPIO interrupt
    cIrqGpio                    = 0xB,  ///< GPIO interrupt

    cIrqPerstRising             = 0xC,  ///< PCIe PERST rising edge interrupt (Port #0 and Port #1)
    cIrqPerstFalling0           = 0xD,  ///< PCIe PERST falling edge interrupt (Port #0)
    cIrqPerstFalling1           = 0xE,  ///< PCIe PERST falling edge interrupt (Port #1)
    cIrqPcieClkReq              = 0xF,  ///< PCIe CLKREQ interrupt

    cIrqAvs                     = 0x10,  ///< AVS interrupt
    cIrqPae0                    = 0x11,  ///< PAE 0 (R8 Cluster 0)
    cIrqPae1                    = 0x12,  ///< PAE 1 (R8 Cluster 1)
    cIrqPae2                    = 0x13,  ///< PAE 2 (M7 core 0)
    cIrqPae3                    = 0x14,  ///< PAE 3 (M7 core 1)

    /// NVMe Group interrupt
    cIrqNvmeInt0                = 0x15,  ///< Nvme interrupt 0 (w_combo_intp: combined all NVME interrupts from below)
    cIrqNvmeInt1                = 0x16,  ///< Nvme interrupt 1 (CENT_INTP_EN: Good status interrupt, combined 8 status)
    cIrqNvmeInt2                = 0x17,  ///< Nvme interrupt 2 (CENT_INTP Error Status, combined 8 status)
    cIrqNvmeInt3                = 0x18,  ///< Nvme interrupt 3 (CENT_INTP_SqDB)
    cIrqNvmeInt4                = 0x19,  ///< Nvme interrupt 4 (CENT_INTP_CcenClear)
    cIrqNvmeInt5                = 0x1A,  ///< Nvme interrupt 5 (CENT_INTP_CcenSet)
    cIrqNvmeInt6                = 0x1B,  ///< Nvme interrupt 6 (CENT_INTP_CcshnSet)
    cIrqNvmeInt7                = 0x1C,  ///< Nvme interrupt 7 (CENT_INTP_Subsystem)
    cIrqNvmeInt8                = 0x1D,  ///< Nvme interrupt 8 (CENT_INTP_BprSel)
    cIrqNvmeInt9                = 0x1E,  ///< Nvme interrupt 9 (CENT_INTP_PmrEn)
    cIrqNvmeInt10               = 0x1F,  ///< Nvme interrupt 10 (CENT_INTP_CsDmaAdmGsp)
    cIrqNvmeInt11               = 0x20,  ///< Nvme interrupt 11 (CENT_INTP_CsDmaIOGsp)
    cIrqNvmeInt12               = 0x21,  ///< Nvme interrupt 12 (CENT_INTP_FW_FIFO_CQ0)
    cIrqNvmeInt13               = 0x22,  ///< Nvme interrupt 13 (CENT_INTP_FW_FIFO_CQ1)
    cIrqNvmeInt14               = 0x23,  ///< Nvme interrupt 14 (CENT_INTP_FW_FIFO_CQ2)
    cIrqNvmeInt15               = 0x24,  ///< Nvme interrupt 15 (CENT_INTP_FW_FIFO_CQ3)

    /// Xor Group interrupt
    cIrqXorDone                 = 0x28,  ///< Xor done
    cIrqXorCmd0                 = 0x29,  ///< Xor command 0
    cIrqXorCmd1                 = 0x2A,  ///< Xor command 1
    cIrqXorCmd2                 = 0x2B,  ///< Xor command 2
    cIrqXorCmd3                 = 0x2C,  ///< Xor command 3
    cIrqXorCmd4                 = 0x2D,  ///< Xor command 4

    cIrqAxTimer4B0TimerC0C0     = 0x2E,  ///< Ax:Timer 4 interrupt, B0:Timer interrupt For Cluster 0 core 0

    /// TAA Group interrupt
    cIrqTaaInt0                 = 0x2F,  ///< TAA interrupt 0
    cIrqTaaInt1                 = 0x30,  ///< TAA interrupt 1
    cIrqTaaInt2                 = 0x31,  ///< TAA interrupt 2
    cIrqTaaInt3                 = 0x32,  ///< TAA interrupt 3
    cIrqTaaInt4                 = 0x33,  ///< TAA interrupt 4
    cIrqTaaInt5                 = 0x34,  ///< TAA interrupt 5
    cIrqTaaInt6                 = 0x35,  ///< TAA interrupt 6
    cIrqTaaInt7                 = 0x36,  ///< TAA interrupt 7

    /// AXI Watchdog Timer Group interrupt
    cIrqAwdt0                   = 0x37,

    cIrqAxTimer3B0TimerC0C1     = 0x38,  ///< Ax:Timer 3 interrupt, B0:Timer interrupt For Cluster 0 core 1

    cIrqAwdt2                   = 0x39,
    cIrqAwdt3                   = 0x3A,
    cIrqAwdt4                   = 0x3B,
    cIrqAwdt5                   = 0x3C,
    cIrqAwdt6                   = 0x3D,

    cIrqAxTimer2B0TimerC0C2     = 0x3E,  ///< Ax:Timer 2 interrupt, B0:Timer interrupt For Cluster 0 core 2

    cIrqAwdt8                   = 0x3F,
    cIrqAwdt9                   = 0x40,
    cIrqAwdt10                  = 0x41,
    cIrqAwdt11                  = 0x42,

    cIrqAxTimer1B0TimerC0C3     = 0x43,  ///< Ax:Timer 1 interrupt 0, B0:Timer interrupt For Cluster 0 core 3
    cIrqAxTimer1B0TimerC1C0     = 0x44,  ///< Ax:Timer 1 interrupt 1, B0:Timer interrupt For Cluster 1 core 0
    cIrqAxTimer1B0TimerC1C1     = 0x45,  ///< Ax:Timer 1 interrupt 2, B0:Timer interrupt For Cluster 1 core 1

    /// FCT Group interrupt
    cFctEcuIntN                 = 0x46,  ///< FCT ECU
    cFctNfidIntN                = 0x47,  ///< FCT NFID
    cIrqFctCq0                  = 0x48,  ///< FCT CQ 0
    cIrqFctCq1                  = 0x49,  ///< FCT CQ 1
    cIrqFctCq2                  = 0x4A,  ///< FCT CQ 2
    cIrqFctCq3                  = 0x4B,  ///< FCT CQ 3
    cIrqFctCq4                  = 0x4C,  ///< FCT CQ 4
    cIrqFctCq5                  = 0x4D,  ///< FCT CQ 5
    cIrqFctCq6                  = 0x4E,  ///< FCT CQ 6
    cIrqFctCq7                  = 0x4F,  ///< FCT CQ 7
    cIrqFctCq8                  = 0x50,  ///< FCT CQ 8
    cIrqFctCq9                  = 0x51,  ///< FCT CQ 9
    cIrqFctCq10                 = 0x52,  ///< FCT CQ 10
    cIrqFctCq11                 = 0x53,  ///< FCT CQ 11
    cIrqFCTArq0                 = 0x54,  ///< FCT ACQ 0
    cIrqFCTArq1                 = 0x55,  ///< FCT ACQ 1
    cIrqFCTArq2                 = 0x56,  ///< FCT ACQ 2
    cIrqFCTArq3                 = 0x57,  ///< FCT ACQ 3

    /// System Group interrupt
    cIrqIdfuse                  = 0x58,  ///< IDFUSE
    cIrqTsen                    = 0x59,  ///< Temperature sensor
    cIrqAxTimer1B0TimerC1C2     = 0x5A,  ///< Ax:Timer 1 interrupt 3, B0:Timer interrupt For Cluster 1 core 2
    cIrqAxResvB0TimerC1C3     = 0x5B,  ///< Ax:reserved, B0:Timer interrupt For Cluster 1 core 3
    cIrqSpi                     = 0x5C,  ///< SPI
    cIrqUartTx                  = 0x5D,  ///< Transmission FIFO has space available
    cIrqUartRx                  = 0x5E,  ///< Character Received or Error
    cIrqBcm                     = 0x5F,  ///< BCM
    cIrqDdr                     = 0x60,  ///< DDR controller
    cIrqI2c1                    = 0x61,  ///< I2C 1
    cIrqI2c0                    = 0x62,  ///< I2C 0

    cIrqRamErrCl0               = 0x63,
    cIrqFatalErrCl0             = 0x64,
    cIrqFatalRamErr0Cl0         = 0x65,

    cIrqNvmeBridge0             = 0x66,
    cIrqNvmeBridge1             = 0x67,

    cIrqFatalRamErr1Cl0         = 0x68,
    cIrqFatalRamErr2Cl0         = 0x69,
    cIrqFatalRamErr3Cl0         = 0x6A,

    cIrqRamErrCl1               = 0x6B,
    cIrqFatalErrCl1             = 0x6C,

    cIrqIds                     = 0x6D,

    /// IPCC GROUP interrupt
    cIrqIpccInt0                = 0x6E, ///< IPCC interrupt 0 (M7 core 0)
    cIrqIpccInt1                = 0x6F, ///< IPCC interrupt 1 (M7 core 1)
    cIrqAxIpccInt2B0OneBitECC     = 0x70, ///< Ax: IPCC interrupt 2, B0: M7 TCM 1 bit ECC interrupt
    cIrqAxIpccInt3B0Awdt12        = 0x71, ///< Ax: IPCC interrupt 3, B0: AWDT interrupt 12
    cIrqIpccInt4                = 0x72, ///< IPCC interrupt 4 (R8 Cluster 0 core 0)
    cIrqIpccInt5                = 0x73, ///< IPCC interrupt 5 (R8 Cluster 0 core 1)
    cIrqIpccInt6                = 0x74, ///< IPCC interrupt 6 (R8 Cluster 0 core 2)
    cIrqIpccInt7                = 0x75, ///< IPCC interrupt 7 (R8 Cluster 0 core 3)
    cIrqIpccInt8                = 0x76, ///< IPCC interrupt 8 (R8 Cluster 1 core 0)
    cIrqIpccInt9                = 0x77, ///< IPCC interrupt 9 (R8 Cluster 1 core 1)
    cIrqIpccInt10               = 0x78, ///< IPCC interrupt 10 (R8 Cluster 1 core 2)
    cIrqIpccInt11               = 0x79, ///< IPCC interrupt 11 (R8 Cluster 1 core 3)

    cIrqFatalRamErr0Cl1           = 0x7A, ///< Fatal ECC error on any RAM for Cluster 1 core 0
    cIrqFatalRamErr1Cl1           = 0x7B, ///< Fatal ECC error on any RAM for Cluster 1 core 1
    cIrqFatalRamErr2Cl1           = 0x7C, ///< Fatal ECC error on any RAM for Cluster 1 core 2

    /// ELA interrupt
    cIrqElaInt0                 = 0x7D,
    cIrqElaInt1                 = 0x7E,

    cIrqFatalRamErr3Cl1           = 0x7F, ///< Fatal ECC error on any RAM for Cluster 1 core 3

    /// End of Irq
    cIrqIdEnd
} IrqId_t;

///  @brief 0x14201400 : Interrupt Priority Registers
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRIORITY_BYTE_OFFSET_0 : 8;         ///<BIT [7:0] Priority byte offset 0.
        uint32_t PRIORITY_BYTE_OFFSET_1 : 8;         ///<BIT [15:8] Priority byte offset 1.
        uint32_t PRIORITY_BYTE_OFFSET_2 : 8;         ///<BIT [23:16] Priority byte offset 2.
        uint32_t PRIORITY_BYTE_OFFSET_3 : 8;         ///<BIT [31:24] Priority byte offset 3.
    } b;
} IntrPriorityRegister_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Irq enable. Writing 1 to a Set-enable bit enables forwarding of the
           corresponding interrupt to the CPU interfaces.

    @param[in]  irqId       Interrupt source Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqNvic_Enable(IrqId_t irqId);

//-----------------------------------------------------------------------------
/**
    @brief Irq disable. Writing 1 to a Clear-enable bit disables forwarding of
           the corresponding interrupt to the CPU interfaces.

    @param[in]  irqId       Interrupt source Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqNvic_Disable(IrqId_t irqId);

//-----------------------------------------------------------------------------
/**
    @brief set Irq pending status. Writing 1 to pend this irq.

    @param[in]  irqId       Interrupt source Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqNvic_SetPending(IrqId_t irqId);

//-----------------------------------------------------------------------------
/**
    @brief clear Irq pending status. Writing 1 to Removes pending state an interrupt.

    @param[in]  irqId       Interrupt source Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqNvic_ClearPending(IrqId_t irqId);

//-----------------------------------------------------------------------------
/**
    @brief get Irq active status.

    @param[in]  irqId       Interrupt source Id

    @return     true:       irq active.
                false:      irq not active.
**/
//-----------------------------------------------------------------------------
bool HalIrqNvic_GetActiveStatus(IrqId_t irqId);

//-----------------------------------------------------------------------------
/**
    @brief get Irq pending status.

    @param[in]  irqId       Interrupt source Id

    @return     true (IRQ-Number) if IRQn is pending
                false:    irq pending.
**/
//-----------------------------------------------------------------------------
bool HalIrqNvic_IsIrqPending(IrqId_t irqId);

//-----------------------------------------------------------------------------
/**
    @brief  Sets the ICDIPTRs that provides an 8-bit CPU targets field for each
            interrupt supported by the GIC. This field stores the list of
            processors that the interrupt is sent to if it is asserted.
            Sets the ICDIPRs that provides an 8-bit Priority field for each
            interupt supported by the GIC.

    @param[in]  irqId       Interrupt source Id
    @param[in]  priority    Priority value, the lower the value have the greater the priority.

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqNvic_SetPriority(IrqId_t irqId, IrqPriorityLevel_t priority);

//-----------------------------------------------------------------------------
/**
    @brief  get Irq Priority.

    @param[in]  irqId       Interrupt source Id

    @return     priority:   Priority value, the lower the value have the greater the priority
**/
//-----------------------------------------------------------------------------
uint32_t HalIrqNvic_GetPriority(IrqId_t irqId);

//-----------------------------------------------------------------------------
/**
    @brief Controls the generation of SGIs. When filter = 0b00, targets defines
           the CPU interfaces the Distributor must send the interrupt to.

    @param[in]  irqId       SGI interrupt Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqNvic_SoftGenerateIrq(uint32_t irqId, uint32_t targets, uint32_t filter);

//-----------------------------------------------------------------------------
/**
    @brief register nvic private peripheral vector table and interrupt handler

    @param[in]  irqId                 NVIC peripheral interrupt Id
    @param[in]  nvicIrqHandler        NVIC peripheral interrupt Handler
    @param[in]  VectorTable           VectorTable
    @param[in]  state                 Enable/Disable  irqId

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqNvic_RegisterIrqHandler(IrqId_t irqId, IrqHandler_t nvicIrqHandler, uint32_t state);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
