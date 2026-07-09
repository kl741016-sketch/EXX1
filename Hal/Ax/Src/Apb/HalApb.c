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
* @file HalApb.c
*
* The  Advanced Peripheral Bus module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegApb.h"
#include "HalApb.h"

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
    @brief Get Memory repair status.
           Bravera SC5 supports mem repair for:
           (1) R8 clusters(cluster0, cluster1) DTCM, ITCM and shared DTCM
           (2) IDS mem

    @param[in]  None

    @return     uint32_t        Memory repair status (2 bits)
                                0x0: repair complete and successful
                                0x1: repair complete, but failed
                                0x2: repair incomplete, timeout
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetMemRepairStatus(void)
{
    return rApb.memoryRepair.b.REPAIR_STAT;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Pad. There are VDDPIO/VDDSIO/VDDGIO for IO Pad supplies.

    @param[in]  mode            pad mode (VDDPIO/VDDSIO/VDDGIO)
    @param[in]  isZN            true: ZN, false: ZP
    @param[in]  value           The value (5 bits) sets for corresponding mode

    @return     Error_t         cEcError: Invalid input parameter
                                cEcNoError: No Error
**/
//-----------------------------------------------------------------------------
Error_t HalApb_SetPad(PadMode_t mode, bool isZN, uint32_t value)
{
    if (value > 0x1F)
    {
        return cEcError;
    }

    if (isZN)
    {
        BIT_FW(rApb.padCfg.all, (value << mode), (0x1F << mode));
    }
    else
    {
        BIT_FW(rApb.padCfg.all, (value << (mode + 5)), (0x1F << mode));
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure GPIO pins' pull-up and pull-dwon

    @param[in]  pinNo           pin number
    @param[in]  pullUp          true: pull-Up, false: pull-down

    @return     Error_t         cEcError: Invalid input parameter
                                cEcNoError: No Error
**/
//-----------------------------------------------------------------------------
Error_t HalApb_ConfigGpioPullUpAndPullDown(GpioPinSel_t pinNo, bool pullUp)
{
    //if ((pinNo < cPin4) || (pinNo == cPin7) || (pinNo == cPin11))
    if ((pinNo < cPin4) || (pinNo == cPin7))   //kevin gpio11 testing
    {
        return cEcError;
    }

    if (pullUp)
    {
        BIT_SET(rApb.testpinPullupAndPulldownEnable.all, BIT(pinNo));
        BIT_CLR(rApb.testpinPullupAndPulldownEnable.all, BIT((pinNo + 16)));
    }
    else
    {
        BIT_CLR(rApb.testpinPullupAndPulldownEnable.all, BIT(pinNo));
        BIT_SET(rApb.testpinPullupAndPulldownEnable.all, BIT((pinNo + 16)));
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure miscellaneous pins' pull-up and pull-down

    @param[in]  pinNo           pin number
    @param[in]  pullUp          true: pull-Up, false: pull-down

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_ConfigMiscPinPullUpAndPullDown(MiscPin_t pinNo, bool pullUp)
{
    if (pullUp)
    {
        BIT_SET(rApb.miscellaneousPinPullupAndPulldownEnable.all, BIT(pinNo));
        BIT_CLR(rApb.miscellaneousPinPullupAndPulldownEnable.all, BIT((pinNo + 16)));
    }
    else
    {
        BIT_CLR(rApb.miscellaneousPinPullupAndPulldownEnable.all, BIT(pinNo));
        BIT_SET(rApb.miscellaneousPinPullupAndPulldownEnable.all, BIT((pinNo + 16)));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Configure reset control register

    @param[in]  mode            reset mode
    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_ConfigRestCtrl(RestMode_t mode, bool enable)
{
    if (mode < 16)
    {
        if (enable)
        {
            BIT_SET(rApb.resetControl.all, BIT(mode));
        }
        else
        {
            BIT_CLR(rApb.resetControl.all, BIT(mode));
        }
    }
    else
    {
        if (enable)
        {
            BIT_SET(rApb.resetControl2.all, BIT((mode - 16)));
        }
        else
        {
            BIT_CLR(rApb.resetControl2.all, BIT((mode - 16)));
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set WDT the maximum number of reboot cycles until reset

    @param[in]  value           the maximum number (12 bits) of reboot cycles until reset

    @return     Error_t         cEcError: Invalid input parameter
                                cEcNoError: No Error
**/
//-----------------------------------------------------------------------------
Error_t HalApb_SetWdtReootTimerMaxVal(uint32_t value)
{
    if (value == 0)
    {
        return cEcError;
    }

    rApb.resetControl.b.WDT_RBOOT_TMR_MAX_VAL = value;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable WDT reset SoC when timeout

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_WdtResetSoCEnable(bool enable)
{
    if (enable)
    {
        rApb.apbWarmResetControl1.b.WDT_RST_SEL = 1;
    }
    else
    {
        rApb.apbWarmResetControl1.b.WDT_RST_SEL = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set warm reset width
           The default warm reset width is 256 osc clks. The user can configure to make it longer, the formula is :
           OSCCLK period*count value on the width register.

    @param[in]  value          width value (8 bits)

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_SetWarmResetWidth(uint32_t value)
{
    rApb.apbWarmResetControl1.b.WARM_RST_WIDTH = value;
}

//-----------------------------------------------------------------------------
/**
    @brief Set warm reset value

    @param[in]  value          warm reset value (16 bits)

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_SetWarmResetValue(uint32_t value)
{
    rApb.apbWarmResetControl1.b.WARM_RESET_VAL = value;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Pcie reset when warm reset

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_WarmResetPcieEnable(bool enable)
{
    if (enable)
    {
        rApb.apbWarmResetControl2.b.WARM_RESET_PCIE_EXCLUDE = 0;
    }
    else
    {
        rApb.apbWarmResetControl2.b.WARM_RESET_PCIE_EXCLUDE = 1;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set Sram contrl

    @param[in]  mode            Sram control mode
    @param[in]  value           value (2 bits) to be set

    @return     Error_t         cEcOutOfRange: Parameter out of range
                                cEcNoError: No Error
**/
//-----------------------------------------------------------------------------
Error_t HalApb_SetSramCtrl(SramCtrlMode_t mode, uint32_t value)
{
    if (value > 3)
    {
        return cEcOutOfRange;
    }
    else
    {
        BIT_FW(rApb.sramControl1.all, (value << mode), (0x3 << mode));
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enalbe SPI SRAM Power Down Mode

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_SpiSramPowerDownEnable(bool enable)
{
    if (enable)
    {
        rApb.sramControl1.b.SPI_SRAM_PWDN = 1;
    }
    else
    {
        rApb.sramControl1.b.SPI_SRAM_PWDN = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set main matrix QoS

    @param[in]  mode            Qos mode
    @param[in]  value           value (2 bits) to be set

    @return     Error_t         cEcOutOfRange: Parameter out of range
                                cEcNoError: No Error
**/
//-----------------------------------------------------------------------------
Error_t HalApb_SetQoS(QosMode_t mode, uint32_t value)
{
    if (value > 3)
    {
        return cEcOutOfRange;
    }
    else
    {
        BIT_FW(rApb.mainMatrixQos.all, (value << mode), (0x3 << mode));
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable SPI

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_SpiEnable(bool enable)
{
    if (enable)
    {
        rApb.gpioSel.b.SPI_EN = 1;
    }
    else
    {
        rApb.gpioSel.b.SPI_EN = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Function3 PMIC0_SLP_OUT and PMIC1_SLP_OUT

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_PmicEnable(bool enable)
{
    if (enable)
    {
        rApb.gpioSel.b.FUNC3_PMIC_EN = 1;
    }
    else
    {
        rApb.gpioSel.b.FUNC3_PMIC_EN = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Function4 PETM.

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_PetmEnable(bool enable)
{
    if (enable)
    {
        rApb.gpioSel.b.FUNC4_PETM_EN = 1;
    }
    else
    {
        rApb.gpioSel.b.FUNC4_PETM_EN = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Configure GPIO pins

    @param[in]  pinNo           GPIO pin number
    @param[in]  mode            input/output mode
    @param[in]  enable          true: enable GPIO, false: disable GPIO

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_ConfigGpio(GpioPinSel_t pinNo, InputOutput_t mode, bool enable)
{
    if (enable)
    {
        BIT_SET(rApb.gpioSel.b.PIN_GPIO_EN, BIT(pinNo));   //BIT [13:0] PIN_GPIO_EN

        if (mode == cInput)
        {
            BIT_CLR(rApb.testpinOutputEnable.b.PIN_GPIO_OE, BIT(pinNo));   //BIT [13:0] PIN_GPIO_OE
        }
        else
        {
            BIT_SET(rApb.testpinOutputEnable.b.PIN_GPIO_OE, BIT(pinNo));   //BIT [13:0] PIN_GPIO_OE
        }
    }
    else
    {
        BIT_CLR(rApb.gpioSel.b.PIN_GPIO_EN, BIT(pinNo));   //BIT [13:0] PIN_GPIO_EN
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set GPIO pins' output value to high or low

    @param[in]  pinNo           GPIO pin number
    @param[in]  value           output value

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_SetGpioOutputValue(GpioPinSel_t pinNo, uint32_t value)
{
    if (value != 0)
    {
        BIT_SET(rApb.testpinOutput.b.PIN_GPIO_OUTPUT, BIT(pinNo));    //BIT [13:0] PIN_GPIO_OUTPUT
    }
    else
    {
        BIT_CLR(rApb.testpinOutput.b.PIN_GPIO_OUTPUT, BIT(pinNo));    //BIT [13:0] PIN_GPIO_OUTPUT
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get GPIO pins' input value

    @param[in]  pinNo           GPIO pin number

    @return     uint32_t        Current GPIO pins' input status
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetGpioInputValue(GpioPinSel_t pinNo)
{
    if (rApb.testpinInput.b.PIN_GPIO_INPUT & (1 << pinNo))  //BIT [13:0] PIN_GPIO_INPUT
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get GPIO pins' latch input value

    @param[in]  pinNo           GPIO pin number (can only get GPIO0 ~ GPIO11)

    @return     uint32_t        Current GPIO pins' latch input status
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetGpioLatchInputValue(GpioPinSel_t pinNo)
{
    if (rApb.testpinLatchedInput.all & (1 << (pinNo + 5)))  //BIT [16:5] PIN_GPIO_Latched_Input
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Miscellaneous pins' input/output

    @param[in]  pinNo           Miscellaneous pin number
    @param[in]  enable          true: output mode, false: input mode

    @return     Error_t         cEcError: Invalid input parameter
                                cEcNoError: No Error
**/
//-----------------------------------------------------------------------------
Error_t HalApb_MiscPinOutputEnable(MiscPin_t pinNo, bool enable)
{
    uint32_t value = 0;

    if (enable)
    {
        value = 1;
    }

    switch (pinNo)
    {
        case cFCLK:
            rApb.testpinOutputEnable.b.PIN_F_CLK_OE = value;
            break;

        case cFCS0:
            rApb.testpinOutputEnable.b.PIN_CS0_N_OE = value;
            break;

        case cFCS1:
            rApb.testpinOutputEnable.b.PIN_CS1_N_OE = value;
            break;

        case cFD:
            rApb.testpinOutputEnable.b.PIN_F_D_OE = value;
            break;

        case cFQ:
            rApb.testpinOutputEnable.b.PIN_F_Q_OE = value;
            break;

        case cSMBSUS:
            rApb.testpinOutputEnable.b.PIN_SMBSUS_OE = value;
            break;

        default:
            return cEcError;
            break;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Miscellaneous pins' output value to high or low

    @param[in]  pinNo           Miscellaneous pin number
    @param[in]  value           output value

    @return     Error_t         cEcError: Invalid input parameter
                                cEcNoError: No Error
**/
//-----------------------------------------------------------------------------
Error_t HalApb_SetMiscPinOutputValue(MiscPin_t pinNo, uint32_t value)
{
    if (value != 0)
    {
        value = 1;
    }

    switch (pinNo)
    {
        case cFCLK:
            rApb.testpinOutput.b.PIN_F_CLK_OUTPUT = value;
            break;

        case cFCS0:
            rApb.testpinOutput.b.PIN_CS0_N_OUTPUT = value;
            break;

        case cFCS1:
            rApb.testpinOutput.b.PIN_CS1_N_OUTPUT = value;
            break;

        case cFD:
            rApb.testpinOutput.b.PIN_F_D_OUTPUT = value;
            break;

        case cFQ:
            rApb.testpinOutput.b.PIN_F_Q_OUTPUT = value;
            break;

        default:
            return cEcError;
            break;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Miscellaneous pins' input value

    @param[in]  pinNo           Miscellaneous pin number (can only get cFCLK, cFCS0, cFCS1, cFD, cFQ, cJT0D0)

    @return     uint32_t        Current Miscellaneous pins' input status
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetMiscPinInputValue(MiscPin_t pinNo)
{
    switch (pinNo)
    {
        case cFCLK:
            return rApb.testpinInput.b.PIN_F_CLK_INPUT;
            break;
        case cFCS0:
            return rApb.testpinInput.b.PIN_CS0_N_INPUT;
            break;
        case cFCS1:
            return rApb.testpinInput.b.PIN_CS1_N_INPUT;
            break;
        case cFD:
            return rApb.testpinInput.b.PIN_F_D_INPUT;
            break;
        case cFQ:
            return rApb.testpinInput.b.PIN_F_Q_INPUT;
            break;
        case cJT0DO:
            return rApb.testpinInput.b.PIN_JT0_DO_INPUT;
            break;
        default:
            return 0;
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get bootstrap pins' latch input value

    @param[in]  pinNo           Miscellaneous pin number

    @return     uint32_t        Current bootstrap pins' latch input status
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetBootStrapPinLatchInputValue(BootStrapPin_t pinNo)
{
    if (rApb.testpinLatchedInput.all & (1 << pinNo))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Uart1 Tx

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_Uart1TxEnable(bool enable)
{
    if (enable)
    {
        rApb.uartPinControl.b.UART_CTRL_FW_TX1 = 1;
        rApb.uartPinControl.b.UART1_TX_OE = 1;
        rApb.uartPinControl.b.UART1_TX_OUT = 1;
    }
    else
    {
        rApb.uartPinControl.b.UART_CTRL_FW_TX1 = 0;
        rApb.uartPinControl.b.UART1_TX_OE = 0;
        rApb.uartPinControl.b.UART1_TX_OUT = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Uart1 Rx

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_Uart1RxEnable(bool enable)
{
    if (enable)
    {
        rApb.uartPinControl.b.UART_CTRL_FW_RX1 = 1;
        rApb.uartPinControl.b.UART1_RX_OE = 1;
        rApb.uartPinControl.b.UART1_RX_OUT = 1;
    }
    else
    {
        rApb.uartPinControl.b.UART_CTRL_FW_RX1 = 0;
        rApb.uartPinControl.b.UART1_RX_OE = 0;
        rApb.uartPinControl.b.UART1_RX_OUT = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get current Uart1 Tx value

    @param[in]  None

    @return     uint32_t           current value of the UART1 TX.
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetUart1TxValue(void)
{
    return rApb.uartPinControl.b.UART1_TX_FR_PAD;
}

//-----------------------------------------------------------------------------
/**
    @brief Get current Uart1 Rx value

    @param[in]  None

    @return     uint32_t           current value of the UART1 RX.
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetUart1RxValue(void)
{
    return rApb.uartPinControl.b.UART1_RX_FR_PAD;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the SoC revision number

    @param[in]  None

    @return     uint32_t        revision number
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetRevision(void)
{
    return rApb.debugControl1.b.C_REV;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
