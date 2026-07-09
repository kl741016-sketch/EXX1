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
* @file HalIrqNvic.c
*
* The IRQ module APIs source file, Only for M7
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_IDS

#include "HalIrqNvic.h"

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
    @brief Irq enable. Writing 1 to a Set-enable bit enables forwarding of the
           corresponding interrupt to the CPU interfaces.

    @param[in]  irqId       Interrupt source Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqNvic_Enable(IrqId_t irqId)
{
    volatile uint32_t* regEnable;

   /// Get the interrupt set-enable register start address.
    regEnable = &rCortexM7PPB.nVic.SET_ENABLE_BITS[0];

    /// Calculate the irqId set-enable register.
    regEnable += irqId / 32;

    /// Set the register to 1.
    *regEnable = BIT(irqId % 32);
}

//-----------------------------------------------------------------------------
/**
    @brief Irq disable. Writing 1 to a Clear-enable bit.

    @param[in]  irqId       Interrupt source Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqNvic_Disable(IrqId_t irqId)
{
    volatile uint32_t* regDisable;

    /// Get the interrupt cIrqICER register start address.
    regDisable = &rCortexM7PPB.nVic.CLR_ENABLE_BITS[0];

    /// Calculate the irqId cIrqICER register.
    regDisable += irqId / 32;

    /// Set the clear register to 1.
    *regDisable = BIT(irqId % 32);
}

//-----------------------------------------------------------------------------
/**
    @brief set Irq pending status. Writing 1 to pend this irq.

    @param[in]  irqId       Interrupt source Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqNvic_SetPending(IrqId_t irqId)
{
    volatile uint32_t* regEnable;

   /// Get the interrupt cIrqISPR register start address.
    regEnable = &rCortexM7PPB.nVic.SET_PENDING_BITS[0];

    /// Calculate the irqId cIrqISPR register.
    regEnable += irqId / 32;

    /// Set the register to 1.
    *regEnable = BIT(irqId % 32);
}

//-----------------------------------------------------------------------------
/**
    @brief clear Irq pending. Writing 1 to Removes pending state an interrupt.

    @param[in]  irqId       Interrupt source Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqNvic_ClearPending(IrqId_t irqId)
{
    volatile uint32_t* regEnable;

   /// Get the interrupt cIrqICPR register start address.
    regEnable = &rCortexM7PPB.nVic.CLR_PENDING_BITS[0];

    /// Calculate the irqId cIrqICPR register.
    regEnable += irqId / 32;

    /// Set the register to 1.
    *regEnable = BIT(irqId % 32);
}

//-----------------------------------------------------------------------------
/**
    @brief get Irq active status.

    @param[in]  irqId       Interrupt source Id

    @return     true:       irq active.
                false:      irq not active.
**/
//-----------------------------------------------------------------------------
bool HalIrqNvic_GetActiveStatus(IrqId_t irqId)
{
    volatile uint32_t* regEnable;

   /// Get the cIrqIABR register start address.
    regEnable = &rCortexM7PPB.nVic.GET_ACTIVE_BITS[0];

    /// Calculate the interrupt cIrqIABR register.
    regEnable += irqId / 32;

    /// check irq register status.
    if (*(regEnable + irqId % 32))
    {
        return true;
    }
    else
    {
        return false;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief get Irq pending status.

    @param[in]  irqId       Interrupt source Id

    @return     true (IRQ-Number) if IRQn is pending
                false:    irq pending.
**/
//-----------------------------------------------------------------------------
bool HalIrqNvic_IsIrqPending(IrqId_t irqId)
{
    volatile uint32_t* regEnable;

   /// Get the cIrqICPR register start address.
    regEnable = &rCortexM7PPB.nVic.SET_PENDING_BITS[0];

    /// Calculate the irqId cIrqICPR register address.
    regEnable += irqId / 32;

    /// check irq register status.
    if (*(regEnable +irqId % 32))
    {
        return true;
    }
    else
    {
        return false;
    }
}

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
void HalIrqNvic_SetPriority(IrqId_t irqId, IrqPriorityLevel_t priority)
{
    volatile IntrPriorityRegister_t* regPriority;

    /// Get the priority register start address.
    regPriority = (IntrPriorityRegister_t *)&rCortexM7PPB.nVic.PRIORITY_BITS[0];

    /// Calculate the irqId's priority register address
    regPriority += irqId / 4;

    /// Set Priority
    switch (irqId % 4)
    {
        case 0:
            regPriority->b.PRIORITY_BYTE_OFFSET_0 = priority << 4;
            break;

        case 1:
            regPriority->b.PRIORITY_BYTE_OFFSET_1 = priority << 4;
            break;

        case 2:
            regPriority->b.PRIORITY_BYTE_OFFSET_2 = priority << 4;
            break;

        case 3:
            regPriority->b.PRIORITY_BYTE_OFFSET_3 = priority << 4;
            break;

        default:
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  get Irq Priority.

    @param[in]  irqId       Interrupt source Id

    @return     priority: Priority value, the lower the value have the greater the priority
**/
//-----------------------------------------------------------------------------
uint32_t HalIrqNvic_GetPriority(IrqId_t irqId)
{
    volatile IntrPriorityRegister_t* regPriority;
    uint32_t irqPriority = 0;

    /// Get the priority register start address.
    regPriority = (IntrPriorityRegister_t *)&rCortexM7PPB.nVic.PRIORITY_BITS[0];

    /// Calculate the priority register address
    regPriority += irqId / 4;

    /// Set the CPU targets register
    switch (irqId % 4)
    {
        case 0:
            irqPriority = regPriority->b.PRIORITY_BYTE_OFFSET_0;
            break;

        case 1:
            irqPriority = regPriority->b.PRIORITY_BYTE_OFFSET_1;
            break;

        case 2:
            irqPriority = regPriority->b.PRIORITY_BYTE_OFFSET_2;
            break;

        case 3:
            irqPriority = regPriority->b.PRIORITY_BYTE_OFFSET_3;
            break;

        default:
            break;
    }

    return irqPriority;
}

//-----------------------------------------------------------------------------
/**
    @brief Controls the generation of SGIs. When filter = 0b00, targets defines
           the CPU interfaces the Distributor must send the interrupt to.

    @param[in]  irqId       SGI interrupt Id

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIrqNvic_SoftGenerateIrq(uint32_t irqId, uint32_t targets, uint32_t filter)
{
    rCortexM7PPB.stir.all = irqId;
}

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
void HalIrqNvic_RegisterIrqHandler(IrqId_t irqId, IrqHandler_t nvicIrqHandler, uint32_t state)
{
    volatile uint32_t *vecTable = (uint32_t *)(NVIC_SYS_EXCEPTION_CNT * sizeof(uint32_t));

    if (cIrqPcie0ClkRxRdy > irqId || cIrqIdEnd <= irqId)
    {
        return;
    }

    if (NULL != nvicIrqHandler)
    {
        /// 0~15: System Exception
        vecTable[irqId] = (uint32_t)nvicIrqHandler;
    }

    if (TRUE == state)
    {
        HalIrqNvic_Enable(irqId);
    }
    else
    {
        HalIrqNvic_Disable(irqId);
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/

