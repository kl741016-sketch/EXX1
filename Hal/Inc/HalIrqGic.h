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
* @file HalIrqGic.h
*
* The IRQ module APIs header file.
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
#include "HalIrq.h"
#include "HalCpu.h"
#include "RegArmR8Cluster0.h"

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
#define R8_IRQ_NUM      (128)   ///< The number of interrupt of R8
#define IRQ_SPI_ID      (32)    ///< Shared peripheral interrupt start ID

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief  IRQ Source Id Definition
typedef enum
{
    /// Software generate interrupt
    cIrqSgiId0      = 0,                    /// Software generate interrupt ID 0
    cIrqSgiId1      = 1,                    /// Software generate interrupt ID 1
    cIrqSgiId2      = 2,                    /// Software generate interrupt ID 2
    cIrqSgiId3      = 3,                    /// Software generate interrupt ID 3
    cIrqSgiId4      = 4,                    /// Software generate interrupt ID 4
    cIrqSgiId5      = 5,                    /// Software generate interrupt ID 5
    cIrqSgiId6      = 6,                    /// Software generate interrupt ID 6
    cIrqSgiId7      = 7,                    /// Software generate interrupt ID 7
    cIrqSgiId8      = 8,                    /// Software generate interrupt ID 8
    cIrqSgiId9      = 9,                    /// Software generate interrupt ID 9
    cIrqSgiId10     = 10,                   /// Software generate interrupt ID 10
    cIrqSgiId11     = 11,                   /// Software generate interrupt ID 11
    cIrqSgiId12     = 12,                   /// Software generate interrupt ID 12
    cIrqSgiId13     = 13,                   /// Software generate interrupt ID 13
    cIrqSgiId14     = 14,                   /// Software generate interrupt ID 14
    cIrqSgiId15     = 15,                   /// Software generate interrupt ID 15

    /// Private peripheral interrupt
    cIrqPpiId0          = 16,               /// Private peripheral interrupt ID 0
    cIrqPpiId15         = 31,               /// Private peripheral interrupt ID 15

    cIrqAxResvB0FatalRamErrM7       = IRQ_SPI_ID + 0,   ///< Ax: reserved, B0: M7 fatal ram error interrupt
    cIrqAxResvB0TimerC2C0    = IRQ_SPI_ID + 1,   ///< Ax:reserved, B0:Timer interrupt for M7 core 0(only for B0)
    cIrqAxResvB0TimerC2C1    = IRQ_SPI_ID + 2,   ///< Ax:reserved, B0:Timer interrupt for M7 core 1(only for B0)
    cIrqAxResvB0R8Pmu2M7TaaInt8     = IRQ_SPI_ID + 3,   ///< Ax: reserved, B0: for R8, PMU interrupt 2. for M7, TAA interrupt for M7 core 0
    cIrqAxResvB0R8Pmu3M7TaaInt9     = IRQ_SPI_ID + 4,   ///< Ax: reserved, B0: for R8, PMU interrupt 3. for M7, TAA interrupt for M7 core 1
    /// Shared peripheral interrupt: PCIe
    cIrqPcie0ClkRxRdy   = IRQ_SPI_ID + 5,
    cIrqPcie1ClkRxRdy   = IRQ_SPI_ID + 6,

    /// Shared peripheral interrupt: Watch dog
    cIrqWatchDog        = IRQ_SPI_ID + 7,

    /// Shared peripheral interrupt: PCIe
    cIrqPciePort0       = IRQ_SPI_ID + 8,   ///< PCIe Port 0 (x4)
    cIrqPciePort1       = IRQ_SPI_ID + 9,   ///< PCIe Port 1 (X2)
    cIrqPciePhy         = IRQ_SPI_ID + 10,  ///< PCIe Phy interrupt

    /// Shared peripheral interrupt: GPIO
    cIrqGpio            = IRQ_SPI_ID + 11,  ///< GPIO interrupt

    cIrqPerstRising     = IRQ_SPI_ID + 12,  ///< PCIe PERST rising edge interrupt (Port #0 and Port #1)
    cIrqPerstFalling0   = IRQ_SPI_ID + 13,  ///< PCIe PERST falling edge interrupt (Port #0)
    cIrqPerstFalling1   = IRQ_SPI_ID + 14,  ///< PCIe PERST falling edge interrupt (Port #1)
    cIrqPcieClkReq      = IRQ_SPI_ID + 15,  ///< PCIe CLKREQ interrupt

    cIrqAvs             = IRQ_SPI_ID + 16,  ///< AVS interrupt
    cIrqPae0            = IRQ_SPI_ID + 17,  ///< PAE 0 (R8 Cluster 0)
    cIrqPae1            = IRQ_SPI_ID + 18,  ///< PAE 1 (R8 Cluster 1)
    cIrqPae2            = IRQ_SPI_ID + 19,  ///< PAE 2 (M7 core 0)
    cIrqPae3            = IRQ_SPI_ID + 20,  ///< PAE 3 (M7 core 1)

    /// Shared peripheral interrupt: NVMe Group
    cIrqNvmeInt0        = IRQ_SPI_ID + 21,  ///< Nvme interrupt 0 (w_combo_intp: combined all NVME interrupts from below)
    cIrqNvmeInt1        = IRQ_SPI_ID + 22,  ///< Nvme interrupt 1 (CENT_INTP_EN: Good status interrupt, combined 8 status)
    cIrqNvmeInt2        = IRQ_SPI_ID + 23,  ///< Nvme interrupt 2 (CENT_INTP Error Status, combined 8 status)
    cIrqNvmeInt3        = IRQ_SPI_ID + 24,  ///< Nvme interrupt 3 (CENT_INTP_SqDB)
    cIrqNvmeInt4        = IRQ_SPI_ID + 25,  ///< Nvme interrupt 4 (CENT_INTP_CcenClear)
    cIrqNvmeInt5        = IRQ_SPI_ID + 26,  ///< Nvme interrupt 5 (CENT_INTP_CcenSet)
    cIrqNvmeInt6        = IRQ_SPI_ID + 27,  ///< Nvme interrupt 6 (CENT_INTP_CcshnSet)
    cIrqNvmeInt7        = IRQ_SPI_ID + 28,  ///< Nvme interrupt 7 (CENT_INTP_Subsystem)
    cIrqNvmeInt8        = IRQ_SPI_ID + 29,  ///< Nvme interrupt 8 (CENT_INTP_BprSel)
    cIrqNvmeInt9        = IRQ_SPI_ID + 30,  ///< Nvme interrupt 9 (CENT_INTP_PmrEn)
    cIrqNvmeInt10       = IRQ_SPI_ID + 31,  ///< Nvme interrupt 10 (CENT_INTP_CsDmaAdmGsp)
    cIrqNvmeInt11       = IRQ_SPI_ID + 32,  ///< Nvme interrupt 11 (CENT_INTP_CsDmaIOGsp)
    cIrqNvmeInt12       = IRQ_SPI_ID + 33,  ///< Nvme interrupt 12 (CENT_INTP_FW_FIFO_CQ0)
    cIrqNvmeInt13       = IRQ_SPI_ID + 34,  ///< Nvme interrupt 13 (CENT_INTP_FW_FIFO_CQ1)
    cIrqNvmeInt14       = IRQ_SPI_ID + 35,  ///< Nvme interrupt 14 (CENT_INTP_FW_FIFO_CQ2)
    cIrqNvmeInt15       = IRQ_SPI_ID + 36,  ///< Nvme interrupt 15 (CENT_INTP_FW_FIFO_CQ3)

    /// Shared peripheral interrupt: Xor Group
    cIrqXorDone         = IRQ_SPI_ID + 40,  ///< Xor done
    cIrqXorCmd0         = IRQ_SPI_ID + 41,  ///< Xor command 0
    cIrqXorCmd1         = IRQ_SPI_ID + 42,  ///< Xor command 1
    cIrqXorCmd2         = IRQ_SPI_ID + 43,  ///< Xor command 2
    cIrqXorCmd3         = IRQ_SPI_ID + 44,  ///< Xor command 3
    cIrqXorCmd4         = IRQ_SPI_ID + 45,  ///< Xor command 4

    //cIrqAxTimer4B0TimerC0C0  = IRQ_SPI_ID + 46,  ///< Ax:Timer 4 interrupt, B0:Timer interrupt For Cluster 0 core 0
    cIrqTimer4          = IRQ_SPI_ID + 46,  ///< Ax:Timer 4 interrupt, B0:Timer interrupt For Cluster 0 core 0
	
    /// Shared peripheral interrupt: TAA Group
    cIrqTaaInt0         = IRQ_SPI_ID + 47,  ///< TAA interrupt 0
    cIrqTaaInt1         = IRQ_SPI_ID + 48,  ///< TAA interrupt 1
    cIrqTaaInt2         = IRQ_SPI_ID + 49,  ///< TAA interrupt 2
    cIrqTaaInt3         = IRQ_SPI_ID + 50,  ///< TAA interrupt 3
    cIrqTaaInt4         = IRQ_SPI_ID + 51,  ///< TAA interrupt 4
    cIrqTaaInt5         = IRQ_SPI_ID + 52,  ///< TAA interrupt 5
    cIrqTaaInt6         = IRQ_SPI_ID + 53,  ///< TAA interrupt 6
    cIrqTaaInt7         = IRQ_SPI_ID + 54,  ///< TAA interrupt 7

    /// Shared peripheral interrupt: AXI Watchdog Timer Group
    cIrqAwdt0           = IRQ_SPI_ID + 55,

    //cIrqAxTimer3B0TimerC0C1  = IRQ_SPI_ID + 56,  ///< Ax:Timer 3 interrupt, B0:Timer interrupt For Cluster 0 core 1
    cIrqTimer3          = IRQ_SPI_ID + 56,  ///< Ax:Timer 3 interrupt, B0:Timer interrupt For Cluster 0 core 1
	
    cIrqAwdt2           = IRQ_SPI_ID + 57,
    cIrqAwdt3           = IRQ_SPI_ID + 58,
    cIrqAwdt4           = IRQ_SPI_ID + 59,
    cIrqAwdt5           = IRQ_SPI_ID + 60,
    cIrqAwdt6           = IRQ_SPI_ID + 61,

    cIrqTimer2          = IRQ_SPI_ID + 62,  ///< Ax:Timer 2 interrupt, B0:Timer interrupt For Cluster 0 core 2

    cIrqAwdt8           = IRQ_SPI_ID + 63,
    cIrqAwdt9           = IRQ_SPI_ID + 64,
    cIrqAwdt10          = IRQ_SPI_ID + 65,
    cIrqAwdt11          = IRQ_SPI_ID + 66,

    cIrqTimer1Int0      = IRQ_SPI_ID + 67,  ///< Ax:Timer 1 interrupt, B0:Timer interrupt For Cluster 0 core 3
    cIrqTimer1Int1      = IRQ_SPI_ID + 68,  ///< Ax:Timer 1 interrupt, B0:Timer interrupt For Cluster 1 core 0
    cIrqTimer1Int2      = IRQ_SPI_ID + 69,  ///< Ax:Timer 1 interrupt, B0:Timer interrupt For Cluster 1 core 1

    /// Shared peripheral interrupt: FCT Group
    cFctEcuIntN         = IRQ_SPI_ID + 70,  ///< FCT ECU
    cFctNfidIntN        = IRQ_SPI_ID + 71,  ///< FCT NFID
    cIrqFctCq0          = IRQ_SPI_ID + 72,  ///< FCT CQ 0
    cIrqFctCq1          = IRQ_SPI_ID + 73,  ///< FCT CQ 1
    cIrqFctCq2          = IRQ_SPI_ID + 74,  ///< FCT CQ 2
    cIrqFctCq3          = IRQ_SPI_ID + 75,  ///< FCT CQ 3
    cIrqFctCq4          = IRQ_SPI_ID + 76,  ///< FCT CQ 4
    cIrqFctCq5          = IRQ_SPI_ID + 77,  ///< FCT CQ 5
    cIrqFctCq6          = IRQ_SPI_ID + 78,  ///< FCT CQ 6
    cIrqFctCq7          = IRQ_SPI_ID + 79,  ///< FCT CQ 7
    cIrqFctCq8          = IRQ_SPI_ID + 80,  ///< FCT CQ 8
    cIrqFctCq9          = IRQ_SPI_ID + 81,  ///< FCT CQ 9
    cIrqFctCq10         = IRQ_SPI_ID + 82,  ///< FCT CQ 10
    cIrqFctCq11         = IRQ_SPI_ID + 83,  ///< FCT CQ 11
    cIrqFCTArq0         = IRQ_SPI_ID + 84,  ///< FCT ACQ 0
    cIrqFCTArq1         = IRQ_SPI_ID + 85,  ///< FCT ACQ 1
    cIrqFCTArq2         = IRQ_SPI_ID + 86,  ///< FCT ACQ 2
    cIrqFCTArq3         = IRQ_SPI_ID + 87,  ///< FCT ACQ 3

    /// Shared peripheral interrupt: System Group
    cIrqIdfuse          = IRQ_SPI_ID + 88,  ///< IDFUSE
    cIrqTsen            = IRQ_SPI_ID + 89,  ///< Temperature sensor
    cIrqB0TimerC1C2     = IRQ_SPI_ID + 90,  ///< Ax:reserved, B0:Timer interrupt For Cluster 1 core 2
    cIrqTimer1Int3      = IRQ_SPI_ID + 91,  ///< Ax:Timer 1 interrupt 3, B0:Timer interrupt For Cluster 1 core 3
    cIrqSpi             = IRQ_SPI_ID + 92,  ///< SPI
    cIrqUartTx          = IRQ_SPI_ID + 93,  ///< Transmission FIFO has space available
    cIrqUartRx          = IRQ_SPI_ID + 94,  ///< Character Received or Error
    cIrqBcm             = IRQ_SPI_ID + 95,  ///< BCM
    cIrqDdr             = IRQ_SPI_ID + 96,  ///< DDR controller
    cIrqI2c1            = IRQ_SPI_ID + 97,  ///< I2C 1
    cIrqI2c0            = IRQ_SPI_ID + 98,  ///< I2C 0

    cIrqRamErrCl0                   = IRQ_SPI_ID + 99,  ///< Any ECC error on any RAM for Cluster 0
    cIrqFatalErrCl0                 = IRQ_SPI_ID + 100, ///< Fatal ECC error on any RAM for Cluster 0
    cIrqFatalRamErr0Cl0             = IRQ_SPI_ID + 101, ///< Fatal ECC error on any RAM for Cluster 0 core 0

    cIrqNvmeBridge0     = IRQ_SPI_ID + 102,
    cIrqNvmeBridge1     = IRQ_SPI_ID + 103,

    cIrqFatalRamErr1Cl0             = IRQ_SPI_ID + 104, ///< Fatal ECC error on any RAM for Cluster 0 core 1
    cIrqFatalRamErr2Cl0             = IRQ_SPI_ID + 105, ///< Fatal ECC error on any RAM for Cluster 0 core 2
    cIrqFatalRamErr3Cl0             = IRQ_SPI_ID + 106, ///< Fatal ECC error on any RAM for Cluster 0 core 3

    cIrqRamErrCl1                   = IRQ_SPI_ID + 107, ///< Any ECC error on any RAM for Cluster 1
    cIrqFatalErrCl1                 = IRQ_SPI_ID + 108, ///< Fatal ECC error on any RAM for Cluster 1

    cIrqIds             = IRQ_SPI_ID + 109,

    /// Shared peripheral interrupt: IPCC GROUP
    cIrqIpccInt0        = IRQ_SPI_ID + 110, ///< IPCC interrupt 0 (M7 core 0)
    cIrqIpccInt1        = IRQ_SPI_ID + 111, ///< IPCC interrupt 1 (M7 core 1)
    cIrqIpccInt2        = IRQ_SPI_ID + 112, ///< IPCC interrupt 2
    cIrqIpccInt3        = IRQ_SPI_ID + 113, ///< IPCC interrupt 3
    cIrqIpccInt4        = IRQ_SPI_ID + 114, ///< IPCC interrupt 4 (R8 Cluster 0 core 0)
    cIrqIpccInt5        = IRQ_SPI_ID + 115, ///< IPCC interrupt 5 (R8 Cluster 0 core 1)
    cIrqIpccInt6        = IRQ_SPI_ID + 116, ///< IPCC interrupt 6 (R8 Cluster 0 core 2)
    cIrqIpccInt7        = IRQ_SPI_ID + 117, ///< IPCC interrupt 7 (R8 Cluster 0 core 3)
    cIrqIpccInt8        = IRQ_SPI_ID + 118, ///< IPCC interrupt 8 (R8 Cluster 1 core 0)
    cIrqIpccInt9        = IRQ_SPI_ID + 119, ///< IPCC interrupt 9 (R8 Cluster 1 core 1)
    cIrqIpccInt10       = IRQ_SPI_ID + 120, ///< IPCC interrupt 10 (R8 Cluster 1 core 2)
    cIrqIpccInt11       = IRQ_SPI_ID + 121, ///< IPCC interrupt 11 (R8 Cluster 1 core 3)

    cIrqFatalRamErr0Cl1             = IRQ_SPI_ID + 122, ///< Fatal ECC error on any RAM for Cluster 1 core 0
    cIrqFatalRamErr1Cl1             = IRQ_SPI_ID + 123, ///< Fatal ECC error on any RAM for Cluster 1 core 1
    cIrqFatalRamErr2Cl1             = IRQ_SPI_ID + 124, ///< Fatal ECC error on any RAM for Cluster 1 core 2

    /// Shared peripheral interrupt: ELA
    cIrqElaInt0         = IRQ_SPI_ID + 125,
    cIrqElaInt1         = IRQ_SPI_ID + 126,

    cIrqFatalRamErr3Cl1             = IRQ_SPI_ID + 127, ///< Fatal ECC error on any RAM for Cluster 1 core 3

    /// End of Irq
    cIrqIdEnd
} IrqId_t;

/// @brief  IRQ Trigger mode
typedef enum
{
    cIrqTriggerLevel = 0,
    cIrqTriggerEdge  = 1,
} IrqTriggerMode_t;

/// @brief  IRQ interrupt target
typedef enum
{
    cIrqTargetCore0 = BIT(cCore0),
    cIrqTargetCore1 = BIT(cCore1),
    cIrqTargetCore2 = BIT(cCore2),
    cIrqTargetCore3 = BIT(cCore3),
    cIrqTargetAll   = BIT(cCore0) | BIT(cCore1) | BIT(cCore2) | BIT(cCore3),
} IrqIntrTarget_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief One-timie initialization of Interrupt HW.
           - Disable all interrupts.
           - Clear all interrupt pendings.
           - Disable priority preemption.
           - Enable all the interrupt priority.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_OneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    @brief Interrupt Request handler for vectored interrupt.
           This code decodes interrupt and calls registered handler.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_Handler(void);

//-----------------------------------------------------------------------------
/**
    @brief Interrupt Request hanlder to emulate vectored interrupt.
           This code decodes interrupt and calls registered handler.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_Handler(void);

//-----------------------------------------------------------------------------
/**
    @brief Irq ISR register, call this function to register a corresponding ISR.

    @param[in]  irqId       Interrupt source Id
    @param[in]  irqHandler  Irq handler address
    @param[in]  state       Irq states enable or disable

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_RegisterHandler(IrqId_t irqId, IrqHandler_t irqHandler, uint32_t state);

//-----------------------------------------------------------------------------
/**
    @brief Irq ISR handler register

    @param[in]  irqId       Interrupt source Id
    @param[in]  irqHandler  Irq handler address

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_RegisterIrqHandler(IrqId_t irqId, IrqHandler_t irqHandler);

//-----------------------------------------------------------------------------
/**
    @brief Global enable for monitoring peripheral interrupt signals and
           forwarding pending interrupts to the CPU interfaces.

    @param[in]  uint32_t    0 - disable, 1 - enable

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalIrqGic_DistributorControl(uint32_t state);

//-----------------------------------------------------------------------------
/**
    @brief  Gets the number of implemented CPU interfaces. The number of
            implemented CPU interfaces is one more than the value of this field,
            for example if this field is 0b011, there are four CPU interfaces.

    @param[in]  void

    @return     uint32_t    return the number of implemented CPU interfaces.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalIrqGic_GetCoreNumber(void);

//-----------------------------------------------------------------------------
/**
    @brief  Gets the maximum number of interrupts that the GIC supports.
            The interrupt ID range is from 0 to one less than the number of IDs.

    @param[in]  void

    @return     uint32_t    return the number of interrupts that the GIC supports.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalIrqGic_GetIntrNumber(void);

//-----------------------------------------------------------------------------
/**
    @brief Irq enable. Writing 1 to a Set-enable bit enables forwarding of the
           corresponding interrupt to the CPU interfaces.

    @param[in]  irqId       Interrupt source Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_Enable(IrqId_t irqId);

//-----------------------------------------------------------------------------
/**
    @brief Irq disable. Writing 1 to a Clear-enable bit disables forwarding of
           the corresponding interrupt to the CPU interfaces.

    @param[in]  irqId       Interrupt source Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_Disable(IrqId_t irqId);

//-----------------------------------------------------------------------------
/**
    @brief  Sets the ICDIPTRs that provides an 8-bit CPU targets field for each
            interrupt supported by the GIC. This field stores the list of
            processors that the interrupt is sent to if it is asserted.
            Sets the ICDIPRs that provides an 8-bit Priority field for each
            interupt supported by the GIC.

    @param[in]  irqId       Interrupt source Id
    @param[in]  targets     Interrupt processor targets, each bit in a CPU
                            targets field refers to the corresponding processor.
    @param[in]  priority    Priority value, the lower the value have the greater the priority.

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_SetTargetsAndPriority(IrqId_t irqId, uint32_t targets, IrqPriorityLevel_t priority);

//-----------------------------------------------------------------------------
/**
    @brief The ICDICFRs provide a 2-bit Int_config field for each interupt supported by the GIC.
           Call this function to set interrupt mode edge-triggered or level-sensitive.

    @param[in]  irqId       Interrupt source Id
    @param[in]  mode        0 - Corresponding interrupt is level-sensitive,
                            1 - Corresponding interupt is edge-triggered.

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_SetTriggerMode(IrqId_t irqId, IrqTriggerMode_t mode);

//-----------------------------------------------------------------------------
/**
    @brief Controls the generation of SGIs. When filter = 0b00, targets defines
           the CPU interfaces the Distributor must send the interrupt to.

    @param[in]  irqId       SGI interrupt Id
    @param[in]  targets     SGI targets, example targets bit0 corresponds to CPU interface 0.
    @param[in]  filter      Target list filter
                            0 - Send interrupt to the CPU interfaces specified in the targets.
                            1 - Send interrupt to all CPU except the CPU that requested.
                            2 - Send interrupt only to the CPU that requested the interrupt.

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_SoftGenerateIrq(uint32_t irqId, uint32_t targets, uint32_t filter);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable the signalling of interrupts from CPU interface to the target processors.

    @param[in]  uint32_t    0 - disable, 1 - enable

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalIrqGic_CpuInterfaceControl(uint32_t state);

//-----------------------------------------------------------------------------
/**
    @brief Provides an interrupt priority filter. Only interrupts with
           higher priority than the value in this register can be signalled to the processor.

    @param[in]  threshold    priority threshold.

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalIrqGic_PriorityMask(uint32_t threshold);

//-----------------------------------------------------------------------------
/**
    @brief  Controls how the 8-bit interrupt priority field is split into a group priority
            field and a subpriority field.

    @param[in]  point    priority group point.

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void HalIrqGic_SetPriorityGroup(uint32_t point);

//-----------------------------------------------------------------------------
/**
    @brief  Informs the CPU interface that it has completed its interrupt service routine.
            It reads the ICCIAR in its CPU interface to acknowledge the interrupt.
            Note: The register is read clear.

    @param[in]  void

    @return     uint32_t    Returns an Interrupt ID that the processor uses to select the correct interrupt handler
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalIrqGic_ReadAckIrqId(void);

//-----------------------------------------------------------------------------
/**
    @brief  Informs the CPU interface that it has completed its interrupt service routine.
            It reads the ICCIAR in its CPU interface to acknowledge the interrupt ID and CPU ID
            Note: The register is read clear.

    @param[in]  void

    @return     IntrAcknowleRegister_t    Returns an Interrupt/CPU ID that the processor uses to select the correct interrupt handler
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE IntrAcknowleRegister_t HalIrqGic_ReadIntrAcknowleRegister(void);

//-----------------------------------------------------------------------------
/**
    @brief   Informs the CPU interface that it has completed
             its interrupt service routine for the specified interrupt

    @param[in]  irq       IRQ interrupt Id, the ACKINTID value from the corresponding ICCIAR access.

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_WriteIrqEnd(uint32_t irq);

//-----------------------------------------------------------------------------
/**
    @brief Indicates the priority of the highest priority interrupt that is active on the CPU interface.

    @param[in]  void

    @return     uint32_t    return the highest active priority on the CPU interface.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalIrqGic_GetHighestActiveInt(void);

//-----------------------------------------------------------------------------
/**
    @brief Indicates the pending interrupt with the highest priority on the CPU interface.
           Never returns the Interrupt ID of an interrupt that is Active and Pending.

    @param[in]  void

    @return     uint32_t    return the highest priority on the CPU interface.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalIrqGic_GetHighestPendigInt(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the latest served IRQ ID.

    @param[in]  void

    @return     uint32_t: Irq ID.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalIrqGic_GetLatestServedIrq(void);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
