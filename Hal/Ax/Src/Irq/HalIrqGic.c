// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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
* @file HalIrqGic.c
*
* The IRQ module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
//MODULE_SECTION_IDS

#include "HalIrqGic.h"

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

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
static IrqHandler_t IrqHandler[cIrqIdEnd] = {NULL};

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
static uint32_t latestIrqId = 0;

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
    @brief One-timie initialization of Interrupt HW.
           - Disable all interrupts.
           - Clear all interrupt pendings.
           - Disable priority preemption.
           - Enable all the interrupt priority.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_OneTimeInit(void)
{
    if (HalCpu_GetCoreId() == cCore0)
    {
        /// Disable GIC interrupt distributor.
        HalIrqGic_DistributorControl(DISABLE);
    }
    /// Disable GIC CPU interface.
    HalIrqGic_CpuInterfaceControl(DISABLE);

    /// Set priority group to 0 bits, disable priority preemption.
    HalIrqGic_SetPriorityGroup(0x7);
    /// Set interrupt priority mask to 0xFF.
    HalIrqGic_PriorityMask(0xFF);

    /// Enable CPU interface.
    HalIrqGic_CpuInterfaceControl(ENABLE);
    if (HalCpu_GetCoreId() == cCore0)
    {
        /// Enable interrupt distributor.
        HalIrqGic_DistributorControl(ENABLE);
    }

    /// Enable CPU interrupt.
    HalCpu_EnableIrq();
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    @brief Interrupt Request handler for vectored interrupt.
           This code decodes interrupt and calls registered handler.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_Handler(void)
{
    uint32_t irqId;

    /// Get the irq Id from interrupt regiter
    irqId = HalIrqGic_ReadAckIrqId();
    /// Check if the Irq ID is valid
    if (irqId >= cIrqIdEnd)
    {
        HalIrqGic_WriteIrqEnd(irqId);
        return;
    }

    latestIrqId = irqId;

    /// Execute interrupt service routine
    if(IrqHandler[irqId] != NULL)
    {
        IrqHandler[irqId](irqId);
    }

    /// End of the interrrupt
    if (irqId > cIrqSgiId15)
    { // Private Peripheral Interrupt (PPI), SOC interrupt
        HalIrqGic_WriteIrqEnd(irqId);
    }
    else
    { // Software Generated Interrupts (SGI), need Cord ID to rlease
        HalIrqGic_WriteIrqEnd(irqId | (HalCpu_GetCoreId() << 10));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Interrupt Request hanlder to emulate vectored interrupt.
           This code decodes interrupt and calls registered handler.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalFiq_Handler(void)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Irq ISR register, call this function to register a corresponding ISR.

    @param[in]  irqId       Interrupt source Id
    @param[in]  irqHandler  Irq handler address
    @param[in]  state       Irq states enable or disable

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_RegisterHandler(IrqId_t irqId, IrqHandler_t irqHandler, uint32_t state)
{
    if(irqHandler != NULL)
    {
        IrqHandler[irqId] = irqHandler;
    }

    if(state == ENABLE)
    {
        HalIrqGic_Enable(irqId);
    }
    else
    {
        HalIrqGic_Disable(irqId);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Irq ISR handler register

    @param[in]  irqId       Interrupt source Id
    @param[in]  irqHandler  Irq handler address

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_RegisterIrqHandler(IrqId_t irqId, IrqHandler_t irqHandler)
{
    if(irqHandler != NULL)
    {
        IrqHandler[irqId] = irqHandler;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Global enable for monitoring peripheral interrupt signals and
           forwarding pending interrupts to the CPU interfaces.

    @param[in]  uint32_t    0 - disable, 1 - enable

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_DistributorControl(uint32_t state)
{
    rArmR8Cluster0.distribuCtrlRegister.b.R14201000_0_ENABLE = state;
}

//-----------------------------------------------------------------------------
/**
    @brief  Gets the number of implemented CPU interfaces. The number of
            implemented CPU interfaces is one more than the value of this field,
            for example if this field is 0b011, there are four CPU interfaces.

    @param[in]  void

    @return     uint32_t    return the number of implemented CPU interfaces.
**/
//-----------------------------------------------------------------------------
uint32_t HalIrqGic_GetCoreNumber(void)
{
    return rArmR8Cluster0.intrControllTypeRegister.b.CORE_NUMBER;
}

//-----------------------------------------------------------------------------
/**
    @brief  Gets the maximum number of interrupts that the GIC supports.
            The interrupt ID range is from 0 to one less than the number of IDs.

    @param[in]  void

    @return     uint32_t    return the number of interrupts that the GIC supports.
**/
//-----------------------------------------------------------------------------
uint32_t HalIrqGic_GetIntrNumber(void)
{
    return (rArmR8Cluster0.intrControllTypeRegister.b.IT_LINES_NUMBER + 1) * 32;
}

//-----------------------------------------------------------------------------
/**
    @brief Irq enable. Writing 1 to a Set-enable bit enables forwarding of the
           corresponding interrupt to the CPU interfaces.

    @param[in]  irqId       Interrupt source Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_Enable(IrqId_t irqId)
{
    volatile uint32_t* regEnable;

    /// Get the interrupt set-enable register start address.
    regEnable = &rArmR8Cluster0.SET_ENABLE_BITS;

    /// Calculate the interrupt set-enable register.
    regEnable += irqId / 32;

    /// Set the register to 1.
    *regEnable = BIT(irqId % 32);
}

//-----------------------------------------------------------------------------
/**
    @brief Irq disable. Writing 1 to a Clear-enable bit disables forwarding of
           the corresponding interrupt to the CPU interfaces.

    @param[in]  irqId       Interrupt source Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_Disable(IrqId_t irqId)
{
    volatile uint32_t* regDisable;

    /// Get the interrupt clear-enable register start address.
    regDisable = &rArmR8Cluster0.CLEAR_ENABLE_BITS;

    /// Calculate the interrupt clear-enable register.
    regDisable += irqId / 32;

    /// Set the clear register to 1.
    *regDisable = BIT(irqId % 32);
}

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
void HalIrqGic_SetTargetsAndPriority(IrqId_t irqId, uint32_t targets, IrqPriorityLevel_t priority)
{
    volatile IntrCoreTargetsRegister_t* regTargets;
    volatile IntrPriorityRegister_t* regPriority;

    /// Get the CPU targets register start address.
    regTargets = &rArmR8Cluster0.intrCoreTargetsRegister;
    /// Get the priority register start address.
    regPriority = &rArmR8Cluster0.intrPriorityRegister;

    /// Calculate the CPU targets register address
    regTargets += irqId / 4;
    /// Calculate the priority register address
    regPriority += irqId / 4;

    /// Set the CPU targets register
    switch (irqId % 4)
    {
        case 0:
            regPriority->b.PRIORITY_BYTE_OFFSET_0 = priority << 4;
            regTargets->b.CPU_TARGETS_BYTE_OFFSET0 = targets;
            break;

        case 1:
            regPriority->b.PRIORITY_BYTE_OFFSET_1 = priority << 4;
            regTargets->b.CPU_TARGETS_BYTE_OFFSET1 = targets;
            break;

        case 2:
            regPriority->b.PRIORITY_BYTE_OFFSET_2 = priority << 4;
            regTargets->b.CPU_TARGETS_BYTE_OFFSET2 = targets;
            break;

        case 3:
            regPriority->b.PRIORITY_BYTE_OFFSET_3 = priority << 4;
            regTargets->b.CPU_TARGETS_BYTE_OFFSET3 = targets;
            break;

        default:
            break;
    }
}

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
void HalIrqGic_SetTriggerMode(IrqId_t irqId, IrqTriggerMode_t mode)
{
    volatile SharedPeripherIntrCfgRegister_t* regIntrCfg;

    /// Get the interrupt configure register start address.
    regIntrCfg = (volatile SharedPeripherIntrCfgRegister_t*)(&rArmR8Cluster0.swGenerateInterrupCfgRegister);

    /// Calculate the interrupt configure register address
    regIntrCfg += irqId / 16;

    /// Set the interrupt configure register
    switch (irqId % 16)
    {
        case 0:
            regIntrCfg->b.F0 = mode;
            break;

        case 1:
            regIntrCfg->b.F1 = mode;
            break;

        case 2:
            regIntrCfg->b.F2 = mode;
            break;

        case 3:
            regIntrCfg->b.F3 = mode;
            break;

        case 4:
            regIntrCfg->b.F4 = mode;
            break;

        case 5:
            regIntrCfg->b.F5 = mode;
            break;

        case 6:
            regIntrCfg->b.F6 = mode;
            break;

        case 7:
            regIntrCfg->b.F7 = mode;
            break;

        case 8:
            regIntrCfg->b.F8 = mode;
            break;

        case 9:
            regIntrCfg->b.F9 = mode;
            break;

        case 10:
            regIntrCfg->b.F10 = mode;
            break;

        case 11:
            regIntrCfg->b.F11 = mode;
            break;

        case 12:
            regIntrCfg->b.F12 = mode;
            break;

        case 13:
            regIntrCfg->b.F13 = mode;
            break;

        case 14:
            regIntrCfg->b.F14 = mode;
            break;

        case 15:
            regIntrCfg->b.F15 = mode;
            break;

        default:
            break;
    }
}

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
void HalIrqGic_SoftGenerateIrq(uint32_t irqId, uint32_t targets, uint32_t filter)
{
    SwGenerateIntrRegister_t swGenerateIntrRegister = {0};

    swGenerateIntrRegister.b.TARGETLISTFILTER = filter;
    swGenerateIntrRegister.b.CPUTARGETLIST = targets;
    swGenerateIntrRegister.b.SGIINTID = irqId;
    rArmR8Cluster0.swGenerateIntrRegister = swGenerateIntrRegister;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable the signalling of interrupts from CPU interface to the target processors.

    @param[in]  uint32_t    0 - disable, 1 - enable

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_CpuInterfaceControl(uint32_t state)
{
    rArmR8Cluster0.cpuInterfacCtrlRegister.b.R14200100_0_ENABLE = state;
}

//-----------------------------------------------------------------------------
/**
    @brief Provides an interrupt priority filter. Only interrupts with
           higher priority than the value in this register can be signalled to the processor.

    @param[in]  threshold    priority threshold.

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_PriorityMask(uint32_t threshold)
{
    rArmR8Cluster0.intrPriorityMskRegister.b.PRIORITY = threshold;
}

//-----------------------------------------------------------------------------
/**
    @brief  Controls how the 8-bit interrupt priority field is split into a group priority
            field and a subpriority field.

    @param[in]  point    priority group point.

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_SetPriorityGroup(uint32_t point)
{
    rArmR8Cluster0.binaryPntRegister.b.BINARY_POINT = point;
}

//-----------------------------------------------------------------------------
/**
    @brief  Informs the CPU interface that it has completed its interrupt service routine.
            It reads the ICCIAR in its CPU interface to acknowledge the interrupt.
            Note: The register is read clear.

    @param[in]  void

    @return     uint32_t    Returns an Interrupt ID that the processor uses to select the correct interrupt handler
**/
//-----------------------------------------------------------------------------
uint32_t HalIrqGic_ReadAckIrqId(void)
{
    return rArmR8Cluster0.intrAcknowleRegister.b.ACKINTID;
}

//-----------------------------------------------------------------------------
/**
    @brief  Informs the CPU interface that it has completed its interrupt service routine.
            It reads the ICCIAR in its CPU interface to acknowledge the interrupt /CPU ID
            Note: The register is read clear.

    @param[in]  void

    @return     IntrAcknowleRegister_t    Returns an Interrupt/CPU ID that the processor uses to select the correct interrupt handler
**/
//-----------------------------------------------------------------------------
IntrAcknowleRegister_t HalIrqGic_ReadIntrAcknowleRegister(void)
{
    return rArmR8Cluster0.intrAcknowleRegister;
}

//-----------------------------------------------------------------------------
/**
    @brief   Informs the CPU interface that it has completed
             its interrupt service routine for the specified interrupt

    @param[in]  irq       IRQ interrupt Id, the ACKINTID value from the corresponding ICCIAR access.

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqGic_WriteIrqEnd(uint32_t irq)
{
    rArmR8Cluster0.endOfIntrRegister.b.EOIINTID = irq;
}

//-----------------------------------------------------------------------------
/**
    @brief Indicates the priority of the highest priority interrupt that is active on the CPU interface.

    @param[in]  void

    @return     uint32_t    return the highest active priority on the CPU interface.
**/
//-----------------------------------------------------------------------------
uint32_t HalIrqGic_GetHighestActiveInt(void)
{
    return rArmR8Cluster0.runningPriorityRegister.b.PRIORITY;
}

//-----------------------------------------------------------------------------
/**
    @brief Indicates the pending interrupt with the highest priority on the CPU interface.
           Never returns the Interrupt ID of an interrupt that is Active and Pending.

    @param[in]  void

    @return     uint32_t    return the highest priority on the CPU interface.
**/
//-----------------------------------------------------------------------------
uint32_t HalIrqGic_GetHighestPendigInt(void)
{
    return rArmR8Cluster0.highestPriorityPendingIntrRegister.b.PENDINTID;
}

/**
    @brief Get the latest served IRQ ID.

    @param[in]  void

    @return     uint32_t: Irq ID.
**/
//-----------------------------------------------------------------------------
/*uint32_t HalIrqGic_GetLatestServedIrq(void)
{
    return latestIrqId;
}*/

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/

