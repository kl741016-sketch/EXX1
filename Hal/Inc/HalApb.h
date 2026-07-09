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
* @file HalApb.h
*
* The Advanced Peripheral Bus module APIs header file.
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
#include "HalCpu.h"
#include "ErrorCodes.h"
/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
typedef enum
{
    cPIO = 0,                  ///< VDDPIO
    cSIO = 10,                 ///< VDDSIO
    cGIO = 20                  ///< VDDGIO
} PadMode_t;

typedef enum
{
    cJT0Clk = 0,               ///< JTAG0 CLK
    cJT0TMS,                   ///< JTAG0 TMS
    cJT0DO,                    ///< JTAG0 DO
    cJT0DI,                    ///< JTAG0 DI
    cJT0RSTN,                  ///< JTAG0 RSTN
    cFCS0,                     ///< Flash CS0
    cFCS1,                     ///< Flash CS1
    cFCLK,                     ///< Flash CLK
    cFD,                       ///< Flash D
    cFQ,                       ///< Flash Q
    cSMBSUS                    ///< SMBSUS
} MiscPin_t;

typedef enum
{
    cOSC = 0,                  ///< OSC clock
    cRefresh,                  ///< Refresh clock
    cMCU = 4,                  ///< MCU clock
    cCpuJT = 6,                ///< CPU JTAG clock
    cPDbg,                     ///< Processor debug clock
    cTrace,                    ///< Trace clock
    cFlash = 10,               ///< flash clock
    cSysAxi,                   ///< Sys Axi clock
    cPciAxi,                   ///< Pci Axi clock
    cEcc,                      ///< Ecc clock
    cTimer = 16,               ///< Timer clock
    cUart,                     ///< Uart clock
    cDsm,                      ///< DSM clock
    cXor,                      ///< XOR clock
    cDMAC,                     ///< DMAC clock
    cPcie0,                    ///< PCIE0 clock
    cPcie1,                    ///< PCIE1 clock
    cFct,                      ///< FCT clock
    cNvme,                     ///< Nvme clock
    cDdr                       ///< DDR clock
} RestMode_t;

typedef enum
{
    cIDSRTC = 20,              ///< Internal Data SRAM Read Timing Control Port
    cIDSWTC = 22,              ///< Internal Data SRAM Write Timing Control Port
    cSPIMTSEL = 26,            ///< SPI SRAM MTSEL Timing Control
    cSPIRTC = 28,              ///< SPI SRAM Read Timing Control Port
    cSPIWTC = 30               ///< SPI SRAM Write Timing Control Port
} SramCtrlMode_t;

typedef enum
{
    cMcMtx = 0,                ///< mc_mtx_xm QOS
    cCpu0 = 2,                 ///< cpu0_xm QOS
    cCpu1 = 4,                 ///< cpu1_xm QOS
    cNvmeM0 = 6,               ///< nvme_m0_xm QOS
    cNvmeM3 = 8,               ///< nvme_m3_xm QOS
    cSeq = 10,                 ///< seq_xm QOS
    cDmac = 12,                ///< dmac_xm QOS
    cNvmeM2 = 14,              ///< nvme_m2_xm QOS
    cBcm = 18,                 ///< bcm_xm QOS
    cEcuHwll = 20,             ///< ecu_hwll_xm QOS
    cIpccC0 = 22,              ///< IPCC_C0_TCM_xm QOS
    cIpccC1 = 24,              ///< IPCC_C1_TCM_xm QOS
    cIpccDdr = 26,             ///< IPCC_DDR_xm QOS
    cTaaDdr = 28,              ///< TAA_DDR_xm QOS
    cTaaTcm = 30,              ///< TAA_TCM_xm QOS
} QosMode_t;

typedef enum
{
    cPin0 = 0,              ///< GPIO Pin0
    cPin1,                  ///< GPIO Pin1
    cPin2,                  ///< GPIO Pin2
    cPin3,                  ///< GPIO Pin3
    cPin4,                  ///< GPIO Pin4
    cPin5,                  ///< GPIO Pin5
    cPin6,                  ///< GPIO Pin6
    cPin7,                  ///< GPIO Pin7
    cPin8,                  ///< GPIO Pin8
    cPin9,                  ///< GPIO Pin9
    cPin10,                 ///< GPIO Pin10
    cPin11,                 ///< GPIO Pin11
    cPin12,                 ///< GPIO Pin12
    cPin13,                 ///< GPIO Pin13
    cNumberOfPin
} GpioPinSel_t;

typedef enum
{
    cBootStrapCS0 = 0,      ///< BootStrap0 CS0
    cBootStrapCS1,          ///< BootStrap1 CS1
    cBootStrapFClk,         ///< BootStrap2 Flash CLK
    cBootStrapFD,           ///< BootStrap3 Flash D
    cBootStrapFQ,           ///< BootStrap4 Flash Q
    cBootStrapGpio12 = 17,  ///< BootStrap5 GPIO 12
    cBootStrapGpio13,       ///< BootStrap6 GPIO 13
    cBootStrapTx,           ///< BootStrap7 Tx
    cBootStrapJT0DO         ///< BootStrap8 JTAG0 DO
} BootStrapPin_t;

typedef enum
{
    cInput = 0,             ///< Input
    cOutput                 ///< Output
} InputOutput_t;

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
/// @brief SOC Version
#define SOC_REV_A0                                       0x00000100       /// SOC A0
#define SOC_REV_A1                                       0x00000101       /// SOC A1
#define SOC_REV_B0                                       0x00000200       /// SOC B0

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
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
uint32_t HalApb_GetMemRepairStatus(void);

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
Error_t HalApb_SetPad(PadMode_t mode, bool isZN, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Configure GPIO pins' pull-up and pull-dwon

    @param[in]  pinNo           pin number
    @param[in]  pullUp          true: pull-Up, false: pull-down

    @return     Error_t         cEcError: Invalid input parameter
                                cEcNoError: No Error
**/
//-----------------------------------------------------------------------------
Error_t HalApb_ConfigGpioPullUpAndPullDown(GpioPinSel_t pinNo, bool pullUp);

//-----------------------------------------------------------------------------
/**
    @brief Configure miscellaneous pins' pull-up and pull-down

    @param[in]  pinNo           pin number
    @param[in]  pullUp          true: pull-Up, false: pull-down

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_ConfigMiscPinPullUpAndPullDown(MiscPin_t pinNo, bool pullUp);

//-----------------------------------------------------------------------------
/**
    @brief Configure reset control register

    @param[in]  mode            reset mode
    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_ConfigRestCtrl(RestMode_t mode, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Set WDT the maximum number of reboot cycles until reset

    @param[in]  value           the maximum number (12 bits) of reboot cycles until reset

    @return     Error_t         cEcError: Invalid input parameter
                                cEcNoError: No Error
**/
//-----------------------------------------------------------------------------
Error_t HalApb_SetWdtReootTimerMaxVal(uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Enable WDT reset SoC when timeout

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_WdtResetSoCEnable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Set warm reset width
           The default warm reset width is 256 osc clks. The user can configure to make it longer, the formula is :
           OSCCLK period*count value on the width register.

    @param[in]  value          width value (8 bits)

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_SetWarmResetWidth(uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Set warm reset value

    @param[in]  value          warm reset value (16 bits)

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_SetWarmResetValue(uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Enable Pcie reset when warm reset

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_WarmResetPcieEnable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Set Sram contrl

    @param[in]  mode            Sram control mode
    @param[in]  value           value (2 bits) to be set

    @return     Error_t         cEcOutOfRange: Parameter out of range
                                cEcNoError: No Error
**/
//-----------------------------------------------------------------------------
Error_t HalApb_SetSramCtrl(SramCtrlMode_t mode, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Enalbe SPI SRAM Power Down Mode

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_SpiSramPowerDownEnable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Set main matrix QoS

    @param[in]  mode            Qos mode
    @param[in]  value           value (2 bits) to be set

    @return     Error_t         cEcOutOfRange: Parameter out of range
                                cEcNoError: No Error
**/
//-----------------------------------------------------------------------------
Error_t HalApb_SetQoS(QosMode_t mode, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Enable SPI

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_SpiEnable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable Function3 PMIC0_SLP_OUT and PMIC1_SLP_OUT

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_PmicEnable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable Function4 PETM.

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_PetmEnable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Configure GPIO pins

    @param[in]  pinNo           GPIO pin number
    @param[in]  mode            input/output mode
    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_ConfigGpio(GpioPinSel_t pinNo, InputOutput_t mode, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Set GPIO pins' output value to high or low

    @param[in]  pinNo           GPIO pin number
    @param[in]  value           output value

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_SetGpioOutputValue(GpioPinSel_t pinNo, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Get GPIO pins' input value

    @param[in]  pinNo           GPIO pin number

    @return     uint32_t        Current GPIO pins status
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetGpioInputValue(GpioPinSel_t pinNo);

//-----------------------------------------------------------------------------
/**
    @brief Get GPIO pins' latch input value

    @param[in]  pinNo           GPIO pin number (can only get GPIO0 ~ GPIO11)

    @return     uint32_t        Current GPIO pins' latch input status
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetGpioLatchInputValue(GpioPinSel_t pinNo);

//-----------------------------------------------------------------------------
/**
    @brief Configure Miscellaneous pins' input/output

    @param[in]  pinNo           Miscellaneous pin number
    @param[in]  enable          true: output mode, false: input mode

    @return     Error_t         cEcError: Invalid input parameter
                                cEcNoError: No Error
**/
//-----------------------------------------------------------------------------
Error_t HalApb_MiscPinOutputEnable(MiscPin_t pinNo, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Set Miscellaneous pins' output value to high or low

    @param[in]  pinNo           Miscellaneous pin number
    @param[in]  value           output value

    @return     Error_t         cEcError: Invalid input parameter
                                cEcNoError: No Error
**/
//-----------------------------------------------------------------------------
Error_t HalApb_SetMiscPinOutputValue(MiscPin_t pinNo, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Get Miscellaneous pins' input value

    @param[in]  pinNo           Miscellaneous pin number (can only get cFCLK, cFCS0, cFCS1, cFD, cFQ, cJT0D0)

    @return     uint32_t        Current Miscellaneous pins' input status
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetMiscPinInputValue(MiscPin_t pinNo);

//-----------------------------------------------------------------------------
/**
    @brief Get bootstrap pins' latch input value

    @param[in]  pinNo           Miscellaneous pin number

    @return     uint32_t        Current bootstrap pins' latch input status
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetBootStrapPinLatchInputValue(BootStrapPin_t pinNo);

//-----------------------------------------------------------------------------
/**
    @brief Enable Uart1 Tx

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_Uart1TxEnable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable Uart1 Rx

    @param[in]  enable          true: enable, false: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalApb_Uart1RxEnable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Get current Uart1 Tx value

    @param[in]  None

    @return     uint32_t           current value of the UART1 TX.
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetUart1TxValue(void);

//-----------------------------------------------------------------------------
/**
    @brief Get current Uart1 Rx value

    @param[in]  None

    @return     uint32_t           current value of the UART1 RX.
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetUart1RxValue(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the SoC revision number

    @param[in]  None

    @return     uint32_t        revision number
**/
//-----------------------------------------------------------------------------
uint32_t HalApb_GetRevision(void);

#ifdef __cplusplus
}
#endif
