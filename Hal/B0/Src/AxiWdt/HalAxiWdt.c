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
//! @file   HalAxiWdt.c
//! @brief  The Axi Watchdog Timer module APIs source file.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "RegWdtX32.h"
#include "RegWdtX8.h"
#include "RegApb.h"
#include "HalAxiWdt.h"
#include "HalCpu.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------
volatile WdtX32_t*   sAxiX32PortRegArray[2] = {&rUAxiWdtC0M0, &rUAxiWdtC1M0};
volatile WdtX8_t*    sAxiX8PortRegArray[8] = {&rUAxiWdtC0Fpp0, &rUAxiWdtC0Fpp1, &rUAxiWdtC0Fpp2, &rUAxiWdtC0Fpp3, &rUAxiWdtC1Fpp0, &rUAxiWdtC1Fpp1, &rUAxiWdtC1Fpp2, &rUAxiWdtC1Fpp3};

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief      Enable Axi Watchdog timer.
                WDT_INT_DIS register control Axi Watchdog timer enable or disable, when WDT_INT_DIS value is 1 AWDT disable , value is 0 AWDT enable.
                when disabled, no interrupt, AXI transaction would be transparent.
                WDT_INT_DIS default Value 1, so AWDT default is disable.

    @param[in]  clusterId   C0/C1
    @param[in]  enable      true: enable
                            false:disable

    @return     cEcNoError:     No error
                cEcOutOfRange:  invalid clusterId
**/
//-----------------------------------------------------------------------------
Error_t HalAxiWdt_Enable(ClusterId_t clusterId, bool enable)
{
    Error_t result = cEcNoError;

    if (cCluster0 == clusterId)
    {
        rUAxiWdtC0M0.wdtX32WdtControl.b.WDT_INT_DIS = enable? 0 : 1;
        rUAxiWdtC0Fpp0.wdtX8WdtControl.b.WDT_INT_DIS = enable? 0 : 1;
        rUAxiWdtC0Fpp1.wdtX8WdtControl.b.WDT_INT_DIS = enable? 0 : 1;
        rUAxiWdtC0Fpp2.wdtX8WdtControl.b.WDT_INT_DIS = enable? 0 : 1;
        rUAxiWdtC0Fpp3.wdtX8WdtControl.b.WDT_INT_DIS = enable? 0 : 1;
    }
    else if (cCluster1 == clusterId)
    {
        rUAxiWdtC1M0.wdtX32WdtControl.b.WDT_INT_DIS = enable? 0 : 1;
        rUAxiWdtC1Fpp0.wdtX8WdtControl.b.WDT_INT_DIS = enable? 0 : 1;
        rUAxiWdtC1Fpp1.wdtX8WdtControl.b.WDT_INT_DIS = enable? 0 : 1;
        rUAxiWdtC1Fpp2.wdtX8WdtControl.b.WDT_INT_DIS = enable? 0 : 1;
        rUAxiWdtC1Fpp3.wdtX8WdtControl.b.WDT_INT_DIS = enable? 0 : 1;
    }
    else
    {
        result = cEcOutOfRange;
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief      Firmware time-out test control.

    @param[in]  portId          AXI ports ID
    @param[in]  enable          true: enable firmware time-out test control.
                                false: disable firmware time-out test control.

    @return     cEcNoError:     No error
                cEcOutOfRange:  invalid portId
**/
//-----------------------------------------------------------------------------
Error_t HalAxiWdt_EnableTimeoutTest(AwdtPortId_t portId, bool enable)
{
    Error_t result = cEcNoError;

    if (cAwdtPortC0FPP0 > portId)
    {
        /// Firmware issue time-out test to a AWDT port
        sAxiX32PortRegArray[portId]->wdtX32WdtControl.b.FW_TMO_TEST = enable? 1 : 0;
    }
    else if(cAwdtInvalidPort > portId)
    {
        sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8WdtControl.b.FW_TMO_TEST = enable? 1 : 0;
    }
    else
    {
        result = cEcOutOfRange;
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief      FW_INT_RST clears all the status registers and clears the AWDT mimicking/hold.

    @param[in]  portId          AXI ports ID

    @return     cEcNoError:     No error
                cEcOutOfRange:  invalid portId
**/
//-----------------------------------------------------------------------------
Error_t HalAxiWdt_FwIntrReset(AwdtPortId_t portId)
{
    Error_t result = cEcNoError;

    if (cAwdtPortC0FPP0 > portId)
    {
        /// FW_INT_RST clears all the status registers and clears the AWDT mimicking/hold.
        sAxiX32PortRegArray[portId]->wdtX32WdtControl.b.FW_INT_RST = 1;

        /// FW needs to manually clear it after complete the operation.
        sAxiX32PortRegArray[portId]->wdtX32WdtControl.b.FW_INT_RST = 0;
    }
    else if(cAwdtInvalidPort > portId)
    {
        sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8WdtControl.b.FW_INT_RST = 1;
        sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8WdtControl.b.FW_INT_RST = 0;
    }
    else
    {
        result = cEcOutOfRange;
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief      AWDT to reset the internal states.
                The register value or interrupt does not reset.

    @param[in]  portId          AXI ports ID

    @return     cEcNoError:     No error
                cEcOutOfRange:  invalid portId
**/
//-----------------------------------------------------------------------------
Error_t HalAxiWdt_SoftReset(AwdtPortId_t portId)
{
    Error_t result = cEcNoError;

    if (cAwdtPortC0FPP0 > portId)
    {
        /// WDT_SRST to reset the AWDT internal states.
        sAxiX32PortRegArray[portId]->wdtX32WdtControl.b.WDT_SRST = 1;

        /// FW needs to manually clear it after complete the operation.
        sAxiX32PortRegArray[portId]->wdtX32WdtControl.b.WDT_SRST = 0;
    }
    else if(cAwdtInvalidPort > portId)
    {
        sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8WdtControl.b.WDT_SRST = 1;
        sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8WdtControl.b.WDT_SRST = 0;
    }
    else
    {
        result = cEcOutOfRange;
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief      Interrupt status clear control.

    @param[in]  portId      AXI ports ID

    @return     cEcNoError: No error
                cEcOutOfRange:invalid portId
**/
//-----------------------------------------------------------------------------
Error_t HalAxiWdt_ClearIntrStatus(AwdtPortId_t portId)
{
    Error_t result = cEcNoError;

    if (cAwdtPortC0FPP0 > portId)
    {
        /// Interrupt status clear,for example WDT_FINT/WDT_INT .
        sAxiX32PortRegArray[portId]->wdtX32WdtControl.b.INTR_STATUS_CLR = 1;

        /// FW needs to manually clear it after complete the operation.
        sAxiX32PortRegArray[portId]->wdtX32WdtControl.b.INTR_STATUS_CLR = 0;
    }
    else if(cAwdtInvalidPort > portId)
    {
        sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8WdtControl.b.INTR_STATUS_CLR = 1;
        sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8WdtControl.b.INTR_STATUS_CLR = 0;
    }
    else
    {
        result = cEcOutOfRange;
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief      Set AWDT hold the transaction until reset.

    @param[in]  portId          AXI ports ID
    @param[in]  enable          true: hold the transaction until reset
                                false: keep generating mimic signals for the transaction

    @return     cEcNoError:     No error
                cEcOutOfRange:  invalid portId
**/
//-----------------------------------------------------------------------------
Error_t HalAxiWdt_HoldWdtTransanction(AwdtPortId_t portId, bool enable)
{
    Error_t result = cEcNoError;

    if (cAwdtPortC0FPP0 > portId)
    {
        sAxiX32PortRegArray[portId]->wdtX32WdtControl.b.WDT_HOLD_DIS = enable? 0 : 1;
    }
    else if(cAwdtInvalidPort > portId)
    {
        sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8WdtControl.b.WDT_HOLD_DIS = enable? 0 : 1;
    }
    else
    {
        result = cEcOutOfRange;
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief      Time-out counter, defining time-out counter up limit.

    @param[in]  portId          AXI ports ID
    @param[in]  timeoutCnt      max 0x0FFF

    @return     cEcNoError:     No error
                cEcOutOfRange:  invalid time-out counter or invalid portId
**/
//-----------------------------------------------------------------------------
Error_t HalAxiWdt_SetTimeoutCnt(AwdtPortId_t portId, uint16_t timeoutCnt)
{
    Error_t result = cEcNoError;

    if ((MAXIMUM_AWDT_TIMEOUT_CNT < timeoutCnt) || (cAwdtPortC1FPP3 < portId))
    {
        result = cEcOutOfRange;
    }
    else
    {
        if (cAwdtPortC0FPP0 > portId)
        {
            sAxiX32PortRegArray[portId]->wdtX32WdtTimeoutCnt.b.TIMEOUT_CNT = timeoutCnt;
        }
        else
        {
            sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8WdtTimeoutCnt.b.TIMEOUT_CNT = timeoutCnt;
        }
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT interrupts type.

    @param[in]  portId              AXI ports ID

    @return     AwdtWrIntrType_t    return the interrupts type.
**/
//-----------------------------------------------------------------------------
AwdtWrIntrType_t HalAxiWdt_GetInterruptsType(AwdtPortId_t portId)
{
    uint32_t intrs = 0;
    AwdtWrIntrType_t intrsType;

    if (cAwdtPortC0FPP0 > portId)
    {
        intrs = sAxiX32PortRegArray[portId]->wdtX32Intrs.all;
    }
    else if (cAwdtInvalidPort > portId)
    {
        intrs = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8Intrs.all;
    }

    if (B_0 == (intrs & B_0))
    {
        intrsType = cAwdtSlaveIntr;
    }
    else if (B_1 == (intrs & B_1))
    {
        intrsType = cAwdtFatalIntr;
    }
    else if (B_2 == (intrs & B_2))
    {
        intrsType = cAwdtTimeoutResetIntr;
    }
    else
    {
        intrsType = cAwdtInvalidIntr;
    }

    return intrsType;
}

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT Interrupt bits for pending read transaction.
    //

    @param[in]  portId      AXI ports ID

    @return     uint32_t    return the bit of interrupts,The bit position is the pending read transaction number.
**/
//-----------------------------------------------------------------------------
uint32_t HalAxiWdt_GetIntrStatusRd(AwdtPortId_t portId)
{
    uint32_t statusRd = 0;

    if (cAwdtPortC0FPP0 > portId)
    {
        statusRd = sAxiX32PortRegArray[portId]->wdtX32IntrStatusRd.all;
    }
    else if (cAwdtInvalidPort > portId)
    {
        statusRd = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrStatusRd.all;
    }

    return statusRd;
}

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT Interrupt bits for pending write transaction.

    @param[in]  portId      AXI ports ID

    @return     uint32_t    return the bit of interrupts,The bit position is the pending write transaction number.
**/
//-----------------------------------------------------------------------------
uint32_t HalAxiWdt_GetIntrStatusWr(AwdtPortId_t portId)
{
    uint32_t statusWr = 0;

    if (cAwdtPortC0FPP0 > portId)
    {
        statusWr = sAxiX32PortRegArray[portId]->wdtX32IntrStatusWr.all;
    }
    else if (cAwdtInvalidPort > portId)
    {
        statusWr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrStatusWr.all;
    }

    return statusWr;
}

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT pending write transaction ID.

    @param[in]  portId      AXI ports ID
    @param[in]  intrIndex   Awdt write intr index

    @return     uint32_t    return the write transaction ID.
**/
//-----------------------------------------------------------------------------
uint8_t HalAxiWdt_GetPendingWriteTransactionId(AwdtPortId_t portId , AwdtWrIntrIndex_t intrIndex)
{
    uint8_t wrId = 0;

    if (cAwdtPortC0FPP0 > portId)
    {
        switch (intrIndex)
        {
            case cAwdtW0Intr:
                wrId = GET_B07_00(sAxiX32PortRegArray[portId]->wdtX32IntrW7w4Id[1].all);
                break;
            case cAwdtW1Intr:
                wrId = GET_B15_08(sAxiX32PortRegArray[portId]->wdtX32IntrW7w4Id[1].all);
                break;
            case cAwdtW2Intr:
                wrId = GET_B23_16(sAxiX32PortRegArray[portId]->wdtX32IntrW7w4Id[1].all);
                break;
            case cAwdtW3Intr:
                wrId = GET_B31_24(sAxiX32PortRegArray[portId]->wdtX32IntrW7w4Id[1].all);
                break;
            case cAwdtW4Intr:
                wrId = GET_B07_00(sAxiX32PortRegArray[portId]->wdtX32IntrW7w4Id[0].all);
                break;
            case cAwdtW5Intr:
                wrId = GET_B15_08(sAxiX32PortRegArray[portId]->wdtX32IntrW7w4Id[0].all);
                break;
            case cAwdtW6Intr:
                wrId = GET_B23_16(sAxiX32PortRegArray[portId]->wdtX32IntrW7w4Id[0].all);
                break;
            case cAwdtW7Intr:
                wrId = GET_B31_24(sAxiX32PortRegArray[portId]->wdtX32IntrW7w4Id[0].all);
                break;
            case cAwdtW8Intr:
                wrId = GET_B07_00(sAxiX32PortRegArray[portId]->intrW15w12Id[1].all);
                break;
            case cAwdtW9Intr:
                wrId = GET_B15_08(sAxiX32PortRegArray[portId]->intrW15w12Id[1].all);
                break;
            case cAwdtW10Intr:
                wrId = GET_B23_16(sAxiX32PortRegArray[portId]->intrW15w12Id[1].all);
                break;
            case cAwdtW11Intr:
                wrId = GET_B31_24(sAxiX32PortRegArray[portId]->intrW15w12Id[1].all);
                break;
            case cAwdtW12Intr:
                wrId = GET_B07_00(sAxiX32PortRegArray[portId]->intrW15w12Id[0].all);
                break;
            case cAwdtW13Intr:
                wrId = GET_B15_08(sAxiX32PortRegArray[portId]->intrW15w12Id[0].all);
                break;
            case cAwdtW14Intr:
                wrId = GET_B23_16(sAxiX32PortRegArray[portId]->intrW15w12Id[0].all);
                break;
            case cAwdtW15Intr:
                wrId = GET_B31_24(sAxiX32PortRegArray[portId]->intrW15w12Id[0].all);
                break;
            case cAwdtW16Intr:
                wrId = GET_B07_00(sAxiX32PortRegArray[portId]->intrW31w28Id[3].all);
                break;
            case cAwdtW17Intr:
                wrId = GET_B15_08(sAxiX32PortRegArray[portId]->intrW31w28Id[3].all);
                break;
            case cAwdtW18Intr:
                wrId = GET_B23_16(sAxiX32PortRegArray[portId]->intrW31w28Id[3].all);
                break;
            case cAwdtW19Intr:
                wrId = GET_B31_24(sAxiX32PortRegArray[portId]->intrW31w28Id[3].all);
                break;
            case cAwdtW20Intr:
                wrId = GET_B07_00(sAxiX32PortRegArray[portId]->intrW31w28Id[2].all);
                break;
            case cAwdtW21Intr:
                wrId = GET_B15_08(sAxiX32PortRegArray[portId]->intrW31w28Id[2].all);
                break;
            case cAwdtW22Intr:
                wrId = GET_B23_16(sAxiX32PortRegArray[portId]->intrW31w28Id[2].all);
                break;
            case cAwdtW23Intr:
                wrId = GET_B31_24(sAxiX32PortRegArray[portId]->intrW31w28Id[2].all);
                break;
            case cAwdtW24Intr:
                wrId = GET_B07_00(sAxiX32PortRegArray[portId]->intrW31w28Id[1].all);
                break;
            case cAwdtW25Intr:
                wrId = GET_B15_08(sAxiX32PortRegArray[portId]->intrW31w28Id[1].all);
                break;
            case cAwdtW26Intr:
                wrId = GET_B23_16(sAxiX32PortRegArray[portId]->intrW31w28Id[1].all);
                break;
            case cAwdtW27Intr:
                wrId = GET_B31_24(sAxiX32PortRegArray[portId]->intrW31w28Id[1].all);
                break;
            case cAwdtW28Intr:
                wrId = GET_B07_00(sAxiX32PortRegArray[portId]->intrW31w28Id[0].all);
                break;
            case cAwdtW29Intr:
                wrId = GET_B15_08(sAxiX32PortRegArray[portId]->intrW31w28Id[0].all);
                break;
            case cAwdtW30Intr:
                wrId = GET_B23_16(sAxiX32PortRegArray[portId]->intrW31w28Id[0].all);
                break;
            case cAwdtW31Intr:
                wrId = GET_B31_24(sAxiX32PortRegArray[portId]->intrW31w28Id[0].all);
                break;
            default:
                break;
        }
    }
    else if (cAwdtInvalidPort > portId)
    {
        switch (intrIndex)
        {
            case cAwdtW0Intr:
                wrId = GET_B07_00(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w4Id[1].all);
                break;
            case cAwdtW1Intr:
                wrId = GET_B15_08(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w4Id[1].all);
                break;
            case cAwdtW2Intr:
                wrId = GET_B23_16(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w4Id[1].all);
                break;
            case cAwdtW3Intr:
                wrId = GET_B31_24(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w4Id[1].all);
                break;
            case cAwdtW4Intr:
                wrId = GET_B07_00(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w4Id[0].all);
                break;
            case cAwdtW5Intr:
                wrId = GET_B15_08(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w4Id[0].all);
                break;
            case cAwdtW6Intr:
                wrId = GET_B23_16(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w4Id[0].all);
                break;
            case cAwdtW7Intr:
                wrId = GET_B31_24(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w4Id[0].all);
                break;
            default:
                break;
        }
    }

    return wrId;
}

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT pending read transaction ID.

    @param[in]  portId      AXI ports ID
    @param[in]  intrIndex   Awdt write intr index

    @return     uint32_t    return the read Transaction ID.
**/
//-----------------------------------------------------------------------------
uint8_t HalAxiWdt_GetPendingReadTransactionId(AwdtPortId_t portId , AwdtRdIntrIndex_t intrIndex)
{
    uint8_t rdId = 0;

    if (cAwdtPortC0FPP0 > portId)
    {
        switch (intrIndex)
        {
            case cAwdtR0Intr:
                rdId = GET_B07_00(sAxiX32PortRegArray[portId]->wdtX32IntrR7r4Id[1].all);
                break;
            case cAwdtR1Intr:
                rdId = GET_B15_08(sAxiX32PortRegArray[portId]->wdtX32IntrR7r4Id[1].all);
                break;
            case cAwdtR2Intr:
                rdId = GET_B23_16(sAxiX32PortRegArray[portId]->wdtX32IntrR7r4Id[1].all);
                break;
            case cAwdtR3Intr:
                rdId = GET_B31_24(sAxiX32PortRegArray[portId]->wdtX32IntrR7r4Id[1].all);
                break;
            case cAwdtR4Intr:
                rdId = GET_B07_00(sAxiX32PortRegArray[portId]->wdtX32IntrR7r4Id[0].all);
                break;
            case cAwdtR5Intr:
                rdId = GET_B15_08(sAxiX32PortRegArray[portId]->wdtX32IntrR7r4Id[0].all);
                break;
            case cAwdtR6Intr:
                rdId = GET_B23_16(sAxiX32PortRegArray[portId]->wdtX32IntrR7r4Id[0].all);
                break;
            case cAwdtR7Intr:
                rdId = GET_B31_24(sAxiX32PortRegArray[portId]->wdtX32IntrR7r4Id[0].all);
                break;
            case cAwdtR8Intr:
                rdId = GET_B07_00(sAxiX32PortRegArray[portId]->intrR15r12Id[1].all);
                break;
            case cAwdtR9Intr:
                rdId = GET_B15_08(sAxiX32PortRegArray[portId]->intrR15r12Id[1].all);
                break;
            case cAwdtR10Intr:
                rdId = GET_B23_16(sAxiX32PortRegArray[portId]->intrR15r12Id[1].all);
                break;
            case cAwdtR11Intr:
                rdId = GET_B31_24(sAxiX32PortRegArray[portId]->intrR15r12Id[1].all);
                break;
            case cAwdtR12Intr:
                rdId = GET_B07_00(sAxiX32PortRegArray[portId]->intrR15r12Id[0].all);
                break;
            case cAwdtR13Intr:
                rdId = GET_B15_08(sAxiX32PortRegArray[portId]->intrR15r12Id[0].all);
                break;
            case cAwdtR14Intr:
                rdId = GET_B23_16(sAxiX32PortRegArray[portId]->intrR15r12Id[0].all);
                break;
            case cAwdtR15Intr:
                rdId = GET_B31_24(sAxiX32PortRegArray[portId]->intrR15r12Id[0].all);
                break;
            case cAwdtR16Intr:
                rdId = GET_B07_00(sAxiX32PortRegArray[portId]->intrR31r28Id[3].all);
                break;
            case cAwdtW17Intr:
                rdId = GET_B15_08(sAxiX32PortRegArray[portId]->intrR31r28Id[3].all);
                break;
            case cAwdtR18Intr:
                rdId = GET_B23_16(sAxiX32PortRegArray[portId]->intrR31r28Id[3].all);
                break;
            case cAwdtR19Intr:
                rdId = GET_B31_24(sAxiX32PortRegArray[portId]->intrR31r28Id[3].all);
                break;
            case cAwdtR20Intr:
                rdId = GET_B07_00(sAxiX32PortRegArray[portId]->intrR31r28Id[2].all);
                break;
            case cAwdtR21Intr:
                rdId = GET_B15_08(sAxiX32PortRegArray[portId]->intrR31r28Id[2].all);
                break;
            case cAwdtR22Intr:
                rdId = GET_B23_16(sAxiX32PortRegArray[portId]->intrR31r28Id[2].all);
                break;
            case cAwdtR23Intr:
                rdId = GET_B31_24(sAxiX32PortRegArray[portId]->intrR31r28Id[2].all);
                break;
            case cAwdtR24Intr:
                rdId = GET_B07_00(sAxiX32PortRegArray[portId]->intrR31r28Id[1].all);
                break;
            case cAwdtR25Intr:
                rdId = GET_B15_08(sAxiX32PortRegArray[portId]->intrR31r28Id[1].all);
                break;
            case cAwdtR26Intr:
                rdId = GET_B23_16(sAxiX32PortRegArray[portId]->intrR31r28Id[1].all);
                break;
            case cAwdtR27Intr:
                rdId = GET_B31_24(sAxiX32PortRegArray[portId]->intrR31r28Id[1].all);
                break;
            case cAwdtR28Intr:
                rdId = GET_B07_00(sAxiX32PortRegArray[portId]->intrR31r28Id[0].all);
                break;
            case cAwdtR29Intr:
                rdId = GET_B15_08(sAxiX32PortRegArray[portId]->intrR31r28Id[0].all);
                break;
            case cAwdtR30Intr:
                rdId = GET_B23_16(sAxiX32PortRegArray[portId]->intrR31r28Id[0].all);
                break;
            case cAwdtR31Intr:
                rdId = GET_B31_24(sAxiX32PortRegArray[portId]->intrR31r28Id[0].all);
                break;
            default:
                break;
        }
    }
    else if (cAwdtInvalidPort > portId)
    {
        switch (intrIndex)
        {
            case cAwdtR0Intr:
                rdId = GET_B07_00(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r4Id[1].all);
                break;
            case cAwdtR1Intr:
                rdId = GET_B15_08(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r4Id[1].all);
                break;
            case cAwdtR2Intr:
                rdId = GET_B23_16(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r4Id[1].all);
                break;
            case cAwdtR3Intr:
                rdId = GET_B31_24(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r4Id[1].all);
                break;
            case cAwdtR4Intr:
                rdId = GET_B07_00(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r4Id[0].all);
                break;
            case cAwdtR5Intr:
                rdId = GET_B15_08(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r4Id[0].all);
                break;
            case cAwdtR6Intr:
                rdId = GET_B23_16(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r4Id[0].all);
                break;
            case cAwdtR7Intr:
                rdId = GET_B31_24(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r4Id[0].all);
                break;
            default:
                break;
        }
    }

    return rdId;
}

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT pending write transaction address.

    @param[in]  portId      AXI ports ID
    @param[in]  intrIndex   AXI intr index

    @return     uint32_t    return the write transaction address.
**/
//-----------------------------------------------------------------------------
uint32_t HalAxiWdt_GetPendingWriteTransactionAddr(AwdtPortId_t portId , AwdtWrIntrIndex_t intrIndex)
{
    uint32_t wrAddr = 0;

    if (cAwdtPortC0FPP0 > portId)
    {
        switch (intrIndex)
        {
            case cAwdtW0Intr:
                wrAddr = sAxiX32PortRegArray[portId]->wdtX32IntrW0AddrW0IntrAddr;
                break;
            case cAwdtW1Intr:
                wrAddr = sAxiX32PortRegArray[portId]->wdtX32IntrW1AddrW1IntrAddr;
                break;
            case cAwdtW2Intr:
                wrAddr = sAxiX32PortRegArray[portId]->wdtX32IntrW2AddrW2IntrAddr;
                break;
            case cAwdtW3Intr:;
                wrAddr = sAxiX32PortRegArray[portId]->wdtX32IntrW3AddrW3IntrAddr;
                break;
            case cAwdtW4Intr:
                wrAddr = sAxiX32PortRegArray[portId]->wdtX32IntrW4AddrW4IntrAddr;
                break;
            case cAwdtW5Intr:
                wrAddr = sAxiX32PortRegArray[portId]->wdtX32IntrW5AddrW5IntrAddr;
                break;
            case cAwdtW6Intr:
                wrAddr = sAxiX32PortRegArray[portId]->wdtX32IntrW6AddrW6IntrAddr;
                break;
            case cAwdtW7Intr:
                wrAddr = sAxiX32PortRegArray[portId]->wdtX32IntrW7AddrW7IntrAddr;
                break;
            case cAwdtW8Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW8AddrW8IntrAddr;
                break;
            case cAwdtW9Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW9AddrW9IntrAddr;
                break;
            case cAwdtW10Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW10AddrW10IntrAddr;
                break;
            case cAwdtW11Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW11AddrW11IntrAddr;
                break;
            case cAwdtW12Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW12AddrW12IntrAddr;
                break;
            case cAwdtW13Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW13AddrW13IntrAddr;
                break;
            case cAwdtW14Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW14AddrW14IntrAddr;
                break;
            case cAwdtW15Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW15AddrW15IntrAddr;
                break;
            case cAwdtW16Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW16AddrW16IntrAddr;
                break;
            case cAwdtW17Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW17AddrW17IntrAddr;
                break;
            case cAwdtW18Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW18AddrW18IntrAddr;
                break;
            case cAwdtW19Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW19AddrW19IntrAddr;
                break;
            case cAwdtW20Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW20AddrW20IntrAddr;
                break;
            case cAwdtW21Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW21AddrW21IntrAddr;
                break;
            case cAwdtW22Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW22AddrW22IntrAddr;
                break;
            case cAwdtW23Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW23AddrW23IntrAddr;
                break;
            case cAwdtW24Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW24AddrW24IntrAddr;
                break;
            case cAwdtW25Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW25AddrW25IntrAddr;
                break;
            case cAwdtW26Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW26AddrW26IntrAddr;
                break;
            case cAwdtW27Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW27AddrW27IntrAddr;
                break;
            case cAwdtW28Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW28AddrW28IntrAddr;
                break;
            case cAwdtW29Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW29AddrW29IntrAddr;
                break;
            case cAwdtW30Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW30AddrW30IntrAddr;
                break;
            case cAwdtW31Intr:
                wrAddr = sAxiX32PortRegArray[portId]->intrW31AddrW31IntrAddr;
                break;
            default:
                break;
        }
    }
    else if (cAwdtInvalidPort > portId)
    {
        switch (intrIndex)
        {
            case cAwdtW0Intr:
                wrAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW0AddrW0IntrAddr;
                break;
            case cAwdtW1Intr:
                wrAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW1AddrW1IntrAddr;
                break;
            case cAwdtW2Intr:
                wrAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW2AddrW2IntrAddr;
                break;
            case cAwdtW3Intr:
                wrAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW3AddrW3IntrAddr;
                break;
            case cAwdtW4Intr:
                wrAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW4AddrW4IntrAddr;
                break;
            case cAwdtW5Intr:
                wrAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW5AddrW5IntrAddr;
                break;
            case cAwdtW6Intr:
                wrAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW6AddrW6IntrAddr;
                break;
            case cAwdtW7Intr:
                wrAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7AddrW7IntrAddr;
                break;
            default:
                break;
        }
    }

    return wrAddr;
}

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT pending read transaction address.

    @param[in]  portId      AXI ports ID
    @param[in]  intrIndex   AXI intr index

    @return     uint32_t    return the read transaction address.
**/
//-----------------------------------------------------------------------------
uint32_t HalAxiWdt_GetPendingReadTransactionAddr(AwdtPortId_t portId , AwdtRdIntrIndex_t intrIndex)
{
    uint32_t rdAddr = 0;

    if (cAwdtPortC0FPP0 > portId)
    {
        switch (intrIndex)
        {
            case cAwdtR0Intr:
                rdAddr = sAxiX32PortRegArray[portId]->wdtX32IntrR0AddrR0IntrAddr;
                break;
            case cAwdtR1Intr:
                rdAddr = sAxiX32PortRegArray[portId]->wdtX32IntrR1AddrR1IntrAddr;
                break;
            case cAwdtR2Intr:
                rdAddr = sAxiX32PortRegArray[portId]->wdtX32IntrR2AddrR2IntrAddr;
                break;
            case cAwdtR3Intr:;
                rdAddr = sAxiX32PortRegArray[portId]->wdtX32IntrR3AddrR3IntrAddr;
                break;
            case cAwdtR4Intr:
                rdAddr = sAxiX32PortRegArray[portId]->wdtX32IntrR4AddrR4IntrAddr;
                break;
            case cAwdtR5Intr:
                rdAddr = sAxiX32PortRegArray[portId]->wdtX32IntrR5AddrR5IntrAddr;
                break;
            case cAwdtR6Intr:
                rdAddr = sAxiX32PortRegArray[portId]->wdtX32IntrR6AddrR6IntrAddr;
                break;
            case cAwdtR7Intr:
                rdAddr = sAxiX32PortRegArray[portId]->wdtX32IntrR7AddrR7IntrAddr;
                break;
            case cAwdtR8Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR8AddrR8IntrAddr;
                break;
            case cAwdtR9Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR9AddrR9IntrAddr;
                break;
            case cAwdtR10Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR10AddrR10IntrAddr;
                break;
            case cAwdtR11Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR11AddrR11IntrAddr;
                break;
            case cAwdtR12Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR12AddrR12IntrAddr;
                break;
            case cAwdtR13Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR13AddrR13IntrAddr;
                break;
            case cAwdtR14Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR14AddrR14IntrAddr;
                break;
            case cAwdtR15Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR15AddrR15IntrAddr;
                break;
            case cAwdtR16Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR16AddrR16IntrAddr;
                break;
            case cAwdtR17Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR17AddrR17IntrAddr;
                break;
            case cAwdtR18Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR18AddrR18IntrAddr;
                break;
            case cAwdtR19Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR19AddrR19IntrAddr;
                break;
            case cAwdtR20Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR20AddrR20IntrAddr;
                break;
            case cAwdtR21Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR21AddrR21IntrAddr;
                break;
            case cAwdtR22Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR22AddrR22IntrAddr;
                break;
            case cAwdtR23Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR23AddrR23IntrAddr;
                break;
            case cAwdtR24Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR24AddrR24IntrAddr;
                break;
            case cAwdtR25Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR25AddrR25IntrAddr;
                break;
            case cAwdtR26Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR26AddrR26IntrAddr;
                break;
            case cAwdtR27Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR27AddrR27IntrAddr;
                break;
            case cAwdtR28Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR28AddrR28IntrAddr;
                break;
            case cAwdtR29Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR29AddrR29IntrAddr;
                break;
            case cAwdtR30Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR30AddrR30IntrAddr;
                break;
            case cAwdtR31Intr:
                rdAddr = sAxiX32PortRegArray[portId]->intrR31AddrR31IntrAddr;
                break;
            default:
                break;
        }
    }
    else if (cAwdtInvalidPort > portId)
    {
        switch (intrIndex)
        {
            case cAwdtR0Intr:
                rdAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR0AddrR0IntrAddr;
                break;
            case cAwdtR1Intr:
                rdAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR1AddrR1IntrAddr;
                break;
            case cAwdtR2Intr:
                rdAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR2AddrR2IntrAddr;
                break;
            case cAwdtR3Intr:
                rdAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR3AddrR3IntrAddr;
                break;
            case cAwdtR4Intr:
                rdAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR4AddrR4IntrAddr;
                break;
            case cAwdtR5Intr:
                rdAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR5AddrR5IntrAddr;
                break;
            case cAwdtR6Intr:
                rdAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR6AddrR6IntrAddr;
                break;
            case cAwdtR7Intr:
                rdAddr = sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7AddrR7IntrAddr;
                break;
            default:
                break;
        }
    }

    return rdAddr;
}

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT User bit for pending write transaction.

    @param[in]  portId      AXI ports ID
    @param[in]  intrIndex   AXI intr index

    @return     uint32_t    return the write transaction User bit.
**/
//-----------------------------------------------------------------------------
uint8_t HalAxiWdt_GetPendingWriteTransactionUser(AwdtPortId_t portId , AwdtWrIntrIndex_t intrIndex)
{
    uint8_t wrUser = 0;

    if (cAwdtPortC0FPP0 > portId)
    {
        switch (intrIndex)
        {
            case cAwdtW0Intr:
                wrUser = GET_B03_B00(sAxiX32PortRegArray[portId]->wdtX32IntrW7w0User.all);
                break;
            case cAwdtW1Intr:
                wrUser = GET_B07_B04(sAxiX32PortRegArray[portId]->wdtX32IntrW7w0User.all);
                break;
            case cAwdtW2Intr:
                wrUser = GET_B11_B08(sAxiX32PortRegArray[portId]->wdtX32IntrW7w0User.all);
                break;
            case cAwdtW3Intr:
                wrUser = GET_B15_B12(sAxiX32PortRegArray[portId]->wdtX32IntrW7w0User.all);
                break;
            case cAwdtW4Intr:
                wrUser = GET_B19_B16(sAxiX32PortRegArray[portId]->wdtX32IntrW7w0User.all);
                break;
            case cAwdtW5Intr:
                wrUser = GET_B23_B20(sAxiX32PortRegArray[portId]->wdtX32IntrW7w0User.all);
                break;
            case cAwdtW6Intr:
                wrUser = GET_B27_B24(sAxiX32PortRegArray[portId]->wdtX32IntrW7w0User.all);
                break;
            case cAwdtW7Intr:
                wrUser = GET_B31_B28(sAxiX32PortRegArray[portId]->wdtX32IntrW7w0User.all);
                break;
            case cAwdtW8Intr:
                wrUser = GET_B03_B00(sAxiX32PortRegArray[portId]->intrW15w8User.all);
                break;
            case cAwdtW9Intr:
                wrUser = GET_B07_B04(sAxiX32PortRegArray[portId]->intrW15w8User.all);
                break;
            case cAwdtW10Intr:
                wrUser = GET_B11_B08(sAxiX32PortRegArray[portId]->intrW15w8User.all);
                break;
            case cAwdtW11Intr:
                wrUser = GET_B15_B12(sAxiX32PortRegArray[portId]->intrW15w8User.all);
                break;
            case cAwdtW12Intr:
                wrUser = GET_B19_B16(sAxiX32PortRegArray[portId]->intrW15w8User.all);
                break;
            case cAwdtW13Intr:
                wrUser = GET_B23_B20(sAxiX32PortRegArray[portId]->intrW15w8User.all);
                break;
            case cAwdtW14Intr:
                wrUser = GET_B27_B24(sAxiX32PortRegArray[portId]->intrW15w8User.all);
                break;
            case cAwdtW15Intr:
                wrUser = GET_B31_B28(sAxiX32PortRegArray[portId]->intrW15w8User.all);
                break;
            case cAwdtW16Intr:
                wrUser = GET_B03_B00(sAxiX32PortRegArray[portId]->intrW31w24User[1].all);
                break;
            case cAwdtW17Intr:
                wrUser = GET_B07_B04(sAxiX32PortRegArray[portId]->intrW31w24User[1].all);
                break;
            case cAwdtW18Intr:
                wrUser = GET_B11_B08(sAxiX32PortRegArray[portId]->intrW31w24User[1].all);
                break;
            case cAwdtW19Intr:
                wrUser = GET_B15_B12(sAxiX32PortRegArray[portId]->intrW31w24User[1].all);
                break;
            case cAwdtW20Intr:
                wrUser = GET_B19_B16(sAxiX32PortRegArray[portId]->intrW31w24User[1].all);
                break;
            case cAwdtW21Intr:
                wrUser = GET_B23_B20(sAxiX32PortRegArray[portId]->intrW31w24User[1].all);
                break;
            case cAwdtW22Intr:
                wrUser = GET_B27_B24(sAxiX32PortRegArray[portId]->intrW31w24User[1].all);
                break;
            case cAwdtW23Intr:
                wrUser = GET_B31_B28(sAxiX32PortRegArray[portId]->intrW31w24User[1].all);
                break;
            case cAwdtW24Intr:
                wrUser = GET_B03_B00(sAxiX32PortRegArray[portId]->intrW31w24User[0].all);
                break;
            case cAwdtW25Intr:
                wrUser = GET_B07_B04(sAxiX32PortRegArray[portId]->intrW31w24User[0].all);
                break;
            case cAwdtW26Intr:
                wrUser = GET_B11_B08(sAxiX32PortRegArray[portId]->intrW31w24User[0].all);
                break;
            case cAwdtW27Intr:
                wrUser = GET_B15_B12(sAxiX32PortRegArray[portId]->intrW31w24User[0].all);
                break;
            case cAwdtW28Intr:
                wrUser = GET_B19_B16(sAxiX32PortRegArray[portId]->intrW31w24User[0].all);
                break;
            case cAwdtW29Intr:
                wrUser = GET_B23_B20(sAxiX32PortRegArray[portId]->intrW31w24User[0].all);
                break;
            case cAwdtW30Intr:
                wrUser = GET_B27_B24(sAxiX32PortRegArray[portId]->intrW31w24User[0].all);
                break;
            case cAwdtW31Intr:
                wrUser = GET_B31_B28(sAxiX32PortRegArray[portId]->intrW31w24User[0].all);
                break;
            default:
                break;
        }
    }
    else if (cAwdtInvalidPort > portId)
    {
        switch (intrIndex)
        {
            case cAwdtW0Intr:
                wrUser = GET_B03_B00(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w0User.all);
                break;
            case cAwdtW1Intr:
                wrUser = GET_B07_B04(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w0User.all);
                break;
            case cAwdtW2Intr:
                wrUser = GET_B11_B08(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w0User.all);
                break;
            case cAwdtW3Intr:
                wrUser = GET_B15_B12(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w0User.all);
                break;
            case cAwdtW4Intr:
                wrUser = GET_B19_B16(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w0User.all);
                break;
            case cAwdtW5Intr:
                wrUser = GET_B23_B20(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w0User.all);
                break;
            case cAwdtW6Intr:
                wrUser = GET_B27_B24(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w0User.all);
                break;
            case cAwdtW7Intr:
                wrUser = GET_B31_B28(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrW7w0User.all);
                break;
            default:
                break;
        }
    }

    return wrUser;
}

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT User bit for pending Read transaction.

    @param[in]  portId      AXI ports ID
    @param[in]  intrIndex   AXI intr index

    @return     uint32_t    return the read transaction User bit.
**/
//-----------------------------------------------------------------------------
uint8_t HalAxiWdt_GetPendingReadTransactionUser(AwdtPortId_t portId , AwdtRdIntrIndex_t intrIndex)
{
    uint8_t rdUser = 0;

    if (cAwdtPortC0FPP0 > portId)
    {
        switch (intrIndex)
        {
            case cAwdtR0Intr:
                rdUser = GET_B03_B00(sAxiX32PortRegArray[portId]->wdtX32IntrR7r0User.all);
                break;
            case cAwdtR1Intr:
                rdUser = GET_B07_B04(sAxiX32PortRegArray[portId]->wdtX32IntrR7r0User.all);
                break;
            case cAwdtR2Intr:
                rdUser = GET_B11_B08(sAxiX32PortRegArray[portId]->wdtX32IntrR7r0User.all);
                break;
            case cAwdtR3Intr:
                rdUser = GET_B15_B12(sAxiX32PortRegArray[portId]->wdtX32IntrR7r0User.all);
                break;
            case cAwdtR4Intr:
                rdUser = GET_B19_B16(sAxiX32PortRegArray[portId]->wdtX32IntrR7r0User.all);
                break;
            case cAwdtR5Intr:
                rdUser = GET_B23_B20(sAxiX32PortRegArray[portId]->wdtX32IntrR7r0User.all);
                break;
            case cAwdtR6Intr:
                rdUser = GET_B27_B24(sAxiX32PortRegArray[portId]->wdtX32IntrR7r0User.all);
                break;
            case cAwdtR7Intr:
                rdUser = GET_B31_B28(sAxiX32PortRegArray[portId]->wdtX32IntrR7r0User.all);
                break;
            case cAwdtR8Intr:
                rdUser = GET_B03_B00(sAxiX32PortRegArray[portId]->intrR15r8User.all);
                break;
            case cAwdtR9Intr:
                rdUser = GET_B07_B04(sAxiX32PortRegArray[portId]->intrR15r8User.all);
                break;
            case cAwdtR10Intr:
                rdUser = GET_B11_B08(sAxiX32PortRegArray[portId]->intrR15r8User.all);
                break;
            case cAwdtR11Intr:
                rdUser = GET_B15_B12(sAxiX32PortRegArray[portId]->intrR15r8User.all);
                break;
            case cAwdtR12Intr:
                rdUser = GET_B19_B16(sAxiX32PortRegArray[portId]->intrR15r8User.all);
                break;
            case cAwdtR13Intr:
                rdUser = GET_B23_B20(sAxiX32PortRegArray[portId]->intrR15r8User.all);
                break;
            case cAwdtR14Intr:
                rdUser = GET_B27_B24(sAxiX32PortRegArray[portId]->intrR15r8User.all);
                break;
            case cAwdtR15Intr:
                rdUser = GET_B31_B28(sAxiX32PortRegArray[portId]->intrR15r8User.all);
                break;
            case cAwdtR16Intr:
                rdUser = GET_B03_B00(sAxiX32PortRegArray[portId]->intrR31r24User[1].all);
                break;
            case cAwdtR17Intr:
                rdUser = GET_B07_B04(sAxiX32PortRegArray[portId]->intrR31r24User[1].all);
                break;
            case cAwdtR18Intr:
                rdUser = GET_B11_B08(sAxiX32PortRegArray[portId]->intrR31r24User[1].all);
                break;
            case cAwdtR19Intr:
                rdUser = GET_B15_B12(sAxiX32PortRegArray[portId]->intrR31r24User[1].all);
                break;
            case cAwdtR20Intr:
                rdUser = GET_B19_B16(sAxiX32PortRegArray[portId]->intrR31r24User[1].all);
                break;
            case cAwdtR21Intr:
                rdUser = GET_B23_B20(sAxiX32PortRegArray[portId]->intrR31r24User[1].all);
                break;
            case cAwdtR22Intr:
                rdUser = GET_B27_B24(sAxiX32PortRegArray[portId]->intrR31r24User[1].all);
                break;
            case cAwdtR23Intr:
                rdUser = GET_B31_B28(sAxiX32PortRegArray[portId]->intrR31r24User[1].all);
                break;
            case cAwdtR24Intr:
                rdUser = GET_B03_B00(sAxiX32PortRegArray[portId]->intrR31r24User[0].all);
                break;
            case cAwdtR25Intr:
                rdUser = GET_B07_B04(sAxiX32PortRegArray[portId]->intrR31r24User[0].all);
                break;
            case cAwdtR26Intr:
                rdUser = GET_B11_B08(sAxiX32PortRegArray[portId]->intrR31r24User[0].all);
                break;
            case cAwdtR27Intr:
                rdUser = GET_B15_B12(sAxiX32PortRegArray[portId]->intrR31r24User[0].all);
                break;
            case cAwdtR28Intr:
                rdUser = GET_B19_B16(sAxiX32PortRegArray[portId]->intrR31r24User[0].all);
                break;
            case cAwdtR29Intr:
                rdUser = GET_B23_B20(sAxiX32PortRegArray[portId]->intrR31r24User[0].all);
                break;
            case cAwdtR30Intr:
                rdUser = GET_B27_B24(sAxiX32PortRegArray[portId]->intrR31r24User[0].all);
                break;
            case cAwdtR31Intr:
                rdUser = GET_B31_B28(sAxiX32PortRegArray[portId]->intrR31r24User[0].all);
                break;
            default:
                break;
        }
    }
    else if (cAwdtInvalidPort > portId)
    {
        switch (intrIndex)
        {
            case cAwdtR0Intr:
                rdUser = GET_B03_B00(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r0User.all);
                break;
            case cAwdtR1Intr:
                rdUser = GET_B07_B04(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r0User.all);
                break;
            case cAwdtR2Intr:
                rdUser = GET_B11_B08(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r0User.all);
                break;
            case cAwdtR3Intr:
                rdUser = GET_B15_B12(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r0User.all);
                break;
            case cAwdtR4Intr:
                rdUser = GET_B19_B16(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r0User.all);
                break;
            case cAwdtR5Intr:
                rdUser = GET_B23_B20(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r0User.all);
                break;
            case cAwdtR6Intr:
                rdUser = GET_B27_B24(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r0User.all);
                break;
            case cAwdtR7Intr:
                rdUser = GET_B31_B28(sAxiX8PortRegArray[portId - cAwdtPortC0FPP0]->wdtX8IntrR7r0User.all);
                break;
            default:
                break;
        }
    }

    return rdUser;
}

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------
