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
//! @file   HalAxiWdt.h
//! @brief  The Axi Watchdog Timer module APIs header file.
//!
//=============================================================================

#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "ErrorCodes.h"
#include "RegWdtX32.h"
#include "RegWdtX8.h"
#include "HalCpu.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
#define DEFAULT_AWDT_TIMEOUT_CNT    (0x0FFF)        //Time-out counter,default value
#define MAXIMUM_AWDT_TIMEOUT_CNT    (0xFFFF)        //Time-out counter,maximum value

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
/// @brief Awdt port ID
typedef enum
{
    cAwdtPortC0M0 = 0,          //Port 1:C0 Master Port M0
    cAwdtPortC1M0,              //Port 2:C1 Master Port M0
    cAwdtPortC0FPP0,            //Port 3:C0 Fast peripheral port (FPP) 0
    cAwdtPortC0FPP1,            //Port 4:C0 Fast peripheral port (FPP) 1
    cAwdtPortC0FPP2,            //Port 5:C0 Fast peripheral port (FPP) 2
    cAwdtPortC0FPP3,            //Port 6:C0 Fast peripheral port (FPP) 3
    cAwdtPortC1FPP0,            //Port 7:C1 Fast peripheral port (FPP) 0
    cAwdtPortC1FPP1,            //Port 8:C1 Fast peripheral port (FPP) 1
    cAwdtPortC1FPP2,            //Port 9:C1 Fast peripheral port (FPP) 2
    cAwdtPortC1FPP3,            //Port 10:C1 Fast peripheral port (FPP) 3
    cAwdtInvalidPort,
}AwdtPortId_t;

/// @brief Awdt read intr number
typedef enum
{
    cAwdtR0Intr = 0,        //R0_INTR
    cAwdtR1Intr,            //R1_INTR
    cAwdtR2Intr,            //R2_INTR
    cAwdtR3Intr,            //R3_INTR
    cAwdtR4Intr,            //R4_INTR
    cAwdtR5Intr,            //R5_INTR
    cAwdtR6Intr,            //R6_INTR
    cAwdtR7Intr,            //R7_INTR
    cAwdtR8Intr,            //R8_INTR
    cAwdtR9Intr,            //R9_INTR
    cAwdtR10Intr,           //R10_INTR
    cAwdtR11Intr,           //R11_INTR
    cAwdtR12Intr,           //R12_INTR
    cAwdtR13Intr,           //R13_INTR
    cAwdtR14Intr,           //R14_INTR
    cAwdtR15Intr,           //R15_INTR
    cAwdtR16Intr,           //R16_INTR
    cAwdtR17Intr,           //R17_INTR
    cAwdtR18Intr,           //R18_INTR
    cAwdtR19Intr,           //R19_INTR
    cAwdtR20Intr,           //R20_INTR
    cAwdtR21Intr,           //R21_INTR
    cAwdtR22Intr,           //R22_INTR
    cAwdtR23Intr,           //R23_INTR
    cAwdtR24Intr,           //R24_INTR
    cAwdtR25Intr,           //R25_INTR
    cAwdtR26Intr,           //R26_INTR
    cAwdtR27Intr,           //R27_INTR
    cAwdtR28Intr,           //R28_INTR
    cAwdtR29Intr,           //R29_INTR
    cAwdtR30Intr,           //R30_INTR
    cAwdtR31Intr,           //R31_INTR
    cAwdtInvalidRdIntr,
}AwdtRdIntrIndex_t;

/// @brief Awdt write intr number
typedef enum
{
    cAwdtW0Intr = 0,        //W0_INTR
    cAwdtW1Intr,            //W1_INTR
    cAwdtW2Intr,            //W2_INTR
    cAwdtW3Intr,            //W3_INTR
    cAwdtW4Intr,            //W4_INTR
    cAwdtW5Intr,            //W5_INTR
    cAwdtW6Intr,            //W6_INTR
    cAwdtW7Intr,            //W7_INTR
    cAwdtW8Intr,            //W8_INTR
    cAwdtW9Intr,            //W9_INTR
    cAwdtW10Intr,           //W10_INTR
    cAwdtW11Intr,           //W11_INTR
    cAwdtW12Intr,           //W12_INTR
    cAwdtW13Intr,           //W13_INTR
    cAwdtW14Intr,           //W14_INTR
    cAwdtW15Intr,           //W15_INTR
    cAwdtW16Intr,           //W16_INTR
    cAwdtW17Intr,           //W17_INTR
    cAwdtW18Intr,           //W18_INTR
    cAwdtW19Intr,           //W19_INTR
    cAwdtW20Intr,           //W20_INTR
    cAwdtW21Intr,           //W21_INTR
    cAwdtW22Intr,           //W22_INTR
    cAwdtW23Intr,           //W23_INTR
    cAwdtW24Intr,           //W24_INTR
    cAwdtW25Intr,           //W25_INTR
    cAwdtW26Intr,           //W26_INTR
    cAwdtW27Intr,           //W27_INTR
    cAwdtW28Intr,           //W28_INTR
    cAwdtW29Intr,           //W29_INTR
    cAwdtW30Intr,           //W30_INTR
    cAwdtW31Intr,           //W31_INTR
    cAwdtInvalidWrIntr,
}AwdtWrIntrIndex_t;

/// @brief Awdt write intr type
typedef enum
{
    cAwdtSlaveIntr = 0,     //WDT interrupt output
    cAwdtFatalIntr,         //WDT fatal interrupt output
    cAwdtTimeoutResetIntr,  //WDT timeout reset output
    cAwdtInvalidIntr,       //Invalid Intr
}AwdtWrIntrType_t;

//-----------------------------------------------------------------------------
//  Public Function Declarations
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
Error_t HalAxiWdt_Enable(ClusterId_t clusterId, bool enable);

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
Error_t HalAxiWdt_EnableTimeoutTest(AwdtPortId_t portId, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief      FW_INT_RST clears all the status registers and clears the AWDT mimicking/hold.

    @param[in]  portId          AXI ports ID

    @return     cEcNoError:     No error
                cEcOutOfRange:  invalid portId
**/
//-----------------------------------------------------------------------------
Error_t HalAxiWdt_FwIntrReset(AwdtPortId_t portId);

//-----------------------------------------------------------------------------
/**
    @brief      AWDT to reset the internal states.
                The register value or interrupt does not reset.

    @param[in]  portId          AXI ports ID

    @return     cEcNoError:     No error
                cEcOutOfRange:  invalid portId
**/
//-----------------------------------------------------------------------------
Error_t HalAxiWdt_SoftReset(AwdtPortId_t portId);

//-----------------------------------------------------------------------------
/**
    @brief      Interrupt status clear control.

    @param[in]  portId      AXI ports ID

    @return     cEcNoError: No error
                cEcOutOfRange:invalid portId
**/
//-----------------------------------------------------------------------------
Error_t HalAxiWdt_ClearIntrStatus(AwdtPortId_t portId);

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
Error_t HalAxiWdt_HoldWdtTransanction(AwdtPortId_t portId, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief      Time-out counter, defining time-out counter up limit.

    @param[in]  portId          AXI ports ID
    @param[in]  timeoutCnt      max 0x0FFF

    @return     cEcNoError:     No error
                cEcOutOfRange:  invalid time-out counter or invalid portId
**/
//-----------------------------------------------------------------------------
Error_t HalAxiWdt_SetTimeoutCnt(AwdtPortId_t portId, uint16_t timeoutCnt);

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT interrupts type.

    @param[in]  portId              AXI ports ID

    @return     AwdtWrIntrType_t    return the interrupts type.
**/
//-----------------------------------------------------------------------------
AwdtWrIntrType_t HalAxiWdt_GetInterruptsType(AwdtPortId_t portId);

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT Interrupt bits for pending read transaction.
    //

    @param[in]  portId      AXI ports ID

    @return     uint32_t    return the bit of interrupts,The bit position is the pending read transaction number.
**/
//-----------------------------------------------------------------------------
uint32_t HalAxiWdt_GetIntrStatusRd(AwdtPortId_t portId);

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT Interrupt bits for pending write transaction.

    @param[in]  portId      AXI ports ID

    @return     uint32_t    return the bit of interrupts,The bit position is the pending write transaction number.
**/
//-----------------------------------------------------------------------------
uint32_t HalAxiWdt_GetIntrStatusWr(AwdtPortId_t portId);

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT pending write transaction ID.

    @param[in]  portId      AXI ports ID
    @param[in]  intrIndex   Awdt write intr index

    @return     uint32_t    return the write transaction ID.
**/
//-----------------------------------------------------------------------------
uint8_t HalAxiWdt_GetPendingWriteTransactionId(AwdtPortId_t portId , AwdtWrIntrIndex_t intrIndex);

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT pending read transaction ID.

    @param[in]  portId      AXI ports ID
    @param[in]  intrIndex   Awdt write intr index

    @return     uint32_t    return the read Transaction ID.
**/
//-----------------------------------------------------------------------------
uint8_t HalAxiWdt_GetPendingReadTransactionId(AwdtPortId_t portId , AwdtRdIntrIndex_t intrIndex);

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT pending write transaction address.

    @param[in]  portId      AXI ports ID
    @param[in]  intrIndex   AXI intr index

    @return     uint32_t    return the write transaction address.
**/
//-----------------------------------------------------------------------------
uint32_t HalAxiWdt_GetPendingWriteTransactionAddr(AwdtPortId_t portId , AwdtWrIntrIndex_t intrIndex);

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT pending read transaction address.

    @param[in]  portId      AXI ports ID
    @param[in]  intrIndex   AXI intr index

    @return     uint32_t    return the read transaction address.
**/
//-----------------------------------------------------------------------------
uint32_t HalAxiWdt_GetPendingReadTransactionAddr(AwdtPortId_t portId , AwdtRdIntrIndex_t intrIndex);

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT User bit for pending write transaction.

    @param[in]  portId      AXI ports ID
    @param[in]  intrIndex   AXI intr index

    @return     uint32_t    return the write transaction User bit.
**/
//-----------------------------------------------------------------------------
uint8_t HalAxiWdt_GetPendingWriteTransactionUser(AwdtPortId_t portId , AwdtWrIntrIndex_t intrIndex);

//-----------------------------------------------------------------------------
/**
    @brief      Gets the AWDT User bit for pending Read transaction.

    @param[in]  portId      AXI ports ID
    @param[in]  intrIndex   AXI intr index

    @return     uint32_t    return the read transaction User bit.
**/
//-----------------------------------------------------------------------------
uint8_t HalAxiWdt_GetPendingReadTransactionUser(AwdtPortId_t portId , AwdtRdIntrIndex_t intrIndex);

//-----------------------------------------------------------------------------
//  Public Inline Function Definitions
//-----------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

