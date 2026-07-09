// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file HalI2C.h
*
* The Generic I2C module APIs header file.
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
#include "ErrorCodes.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
#define I2C_TIMEOUT_US    (10 * 1000)   ///< 10ms
#define I2C_BUF_THRESHOLD (128)
#define SDA_TX_HOLD_TIME  (0xB0)

#define I2C_ADDRESS_BASIC                    0x6A

#define I2C_SPINLOCK_WORKAROUND                 (TRUE)
/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
extern uint32_t cSpeed1000kMinLowPeroidTime;
extern uint32_t cSpeed1000kMinHighPeroidTime;

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief I2c Port definition
typedef enum I2cPort_t
{
    cI2cPort0 = 0,
    cI2cPort1,
    cI2cNumberOfPorts
} I2cPort_t;

/// @brief I2C Speed Setting
typedef enum
{
    cI2cPortSpeed100k = 1,       // Transmission speed is 100K
    cI2cPortSpeed400k,       // Transmission speed is 400K
    cI2cPortSpeed1000k,      // Transmission speed is 1000K
    cI2cPortSpeed3400k,      // Transmission speed is 3400K
} I2cPortSpeed_t;

/// @brief I2C Speed Setting
typedef enum
{
    cI2cPortSpeedMode100k = 1,       // Transmission speed is 100K
    cI2cPortSpeedMode400k,       // Transmission speed is 400K
    cI2cPortSpeedMode1000k = cI2cPortSpeedMode400k,      // Transmission speed is 1000K
    cI2cPortSpeedMode3400k,      // Transmission speed is 3400K
} I2cPortSpeedMode_t;

/// @brief I2C Mode definition
typedef enum I2cMode_t
{
    cI2cSlave,
    cI2cMaster
} I2cMode_t;

/// @brief I2C Address Type definition
typedef enum I2cAddressWidth_t
{
    cI2cAddr7Bits,
    cI2cAddr10Bits
} I2cAddrWidth_t;

/// @brief I2C transfer wait complete
typedef enum I2cWaitTransferMode_t
{
    cI2cTransferBlocking,
    cI2cTransferNonBlocking
} I2cWaitTransferMode_t;

/// @brief I2C Status port (Hardware dependent)
/// @note  The order of these I2C port status are important as these represent
///        the actual bit position in the I2C status register
typedef enum I2cPortStatus_t
{
    cI2cActive                        = 0,    ///< port is active
    cI2cTxFifoNotFull                 = 1,    ///< transmit FIFO is not full
    cI2cTxFifoEmpty                   = 2,    ///< transmit FIFO is empty
    cI2cRxFifoNotEmpty                = 3,    ///< receive FIFO is not empty
    cI2cRxFifoFull                    = 4,    ///< receive FIFO is full
    cI2cControllerActive              = 5,    ///< controller FSM (Finite State Machine) is active
    cI2cTargetActive                  = 6,    ///< target FSM is active
    cI2cControllerHoldsBusTxFifoEmpty = 7,    ///< controller holds I2C bus, when Tx FIFO is empty and wishes to continue transmission
    cI2cControllerHoldsBusRxFifoFull  = 8,    ///< controller holds I2C bus, when Rx FIFO is full and additional byte is received
    cI2cTargetHoldsBusTxFifoEmpty     = 9,    ///< target holds I2C bus, due to read request when Tx FIFO is empty
    cI2cTargetHoldsBusRxFifoFull      = 10,   ///< target holds I2C bus, due to Rx FIFO is full and and additional byte is received
    cI2cSdaStuckAndRecovered          = 11,   ///< Data line stuck at low is recovered
    cI2cNonSmbusPortStatusLast        = cI2cSdaStuckAndRecovered,    ///< Last supported status of non SMBus enabled I2C port
    cI2cSmbusQuickCmdRead             = 16,   ///< SMBus quick command read-write bit, applicable only for I2C port supporting SMBus
    cI2cSmbusTargetAddrValid          = 17,   ///< SMBus target address is valid, applicable only for I2C port supporting SMBus
    cI2cSmbusTargetAddrResolved       = 18,   ///< SMBus target address is resolved, applicable only for I2C port supporting SMBus
    cI2cSmbusSuspended                = 19,   ///< SMBus SUSPEND input signal is asserted, applicable only for I2C port supporting SMBus
    cI2cSmbusAlerted                  = 20,   ///< SMBus ALERT input signal is asserted, applicable only for I2C port supporting SMBus
    cI2cSmbusPortStatusLast           = cI2cSmbusAlerted    ///< Last supported status of SMBus enabled I2C port
} I2cPortStatus_t;

/// @brief I2C IRQ type
typedef enum
{
    cI2cIrqRxUnder = 0,
    cI2cIrqRxOver,
    cI2cIrqRxFull,
    cI2cIrqTxOver,
    cI2cIrqTxEmpty,
    cI2cIrqRdReq,
    cI2cIrqTxAbrt,
    cI2cIrqRxDone,
    cI2cIrqActivity,
    cI2cIrqStopDet,
    cI2cIrqStartDet,
    cI2cIrqGenCall,
    cI2cIrqRestartDet,
    cI2cIrqMstOnHold,
    cI2cIrqSclStuckAtLow,
    cI2cIrqWrReq,
    cI2cIrqSlvAddr1Tag,
    cI2cIrqSlvAddr2Tag, // Used for VPD irq handler
    cI2cIrqSlvAddr3Tag, // Used for BM irq handler
    cI2cIrqSlvAddr4Tag,
    cNumberOfI2cIrq
} I2cIrq_t;

/// @brief SMBus Tx abort source
typedef enum
{
    ABRT_7B_ADDR_NOACK = 0,
    ABRT_10ADDR1_NOACK,
    ABRT_10ADDR2_NOACK,
    ABRT_TXDATA_NOACK,
    ABRT_GCALL_NOACK,
    ABRT_GCALL_READ,
    ABRT_HS_ACKDET,
    ABRT_SBYTE_ACKDET,
    ABRT_HS_NORSTRT,
    ABRT_SBYTE_NORSTRT,
    ABRT_10B_RD_NORSTRT,
    ABRT_MASTER_DIS,
    ARB_LOST,
    ABRT_SLVFLUSH_TXFIFO,
    ABRT_SLV_ARBLOST,
    ABRT_SLVRD_INTX,
    ABRT_USER_ABRT,
    ABRT_SDA_STUCK_AT_LOW,
} SmbTxAbrtSource;

/// @brief I2C Raw Interrupt Status (Hardware dependent)
/// @note  The order of these interrupts are important as these represent
///        the actual bit position in the I2C raw interrupt status register
typedef enum I2cRawIrqStatus_t
{
    cI2cRawIrqRxUnder          = 0,    ///< raw receive under
    cI2cRawIrqRxOver           = 1,    ///< raw receive over
    cI2cRawIrqRxFull           = 2,    ///< raw receive full
    cI2cRawIrqTxOver           = 3,    ///< raw transmit over
    cI2cRawIrqTxEmpty          = 4,    ///< raw transmit empty
    cI2cRawIrqReadRequest      = 5,    ///< raw read request
    cI2cRawIrqTxAbort          = 6,    ///< raw transmit abort, more information in transmit abort register
    cI2cRawIrqRxDone           = 7,    ///< raw receive done
    cI2cRawIrqActivityCapture  = 8,    ///< raw I2c activity capture
    cI2cRawIrqStopDetect       = 9,    ///< raw stop condition indicator
    cI2cRawIrqStartDetect      = 10,   ///< raw start or restart indicator, regardless of controller or target mode
    cI2cRawIrqGeneralCall      = 11,   ///< general call received and acknowledged
    cI2cRawIrqRestartDetect    = 12,   ///< restart detected, target mode only
    cI2cRawIrqControllerOnHold = 13,   ///< controller on hold
    cI2cRawIrqSclStuckAtLow    = 14,   ///< SCL stuck at low
    cI2cRawIrqWrReq            = 15,
    cI2cRawSlvAddrTag1         = 16,
    cI2cRawSlvAddrTag2         = 17,
    cI2cRawSlvAddrTag3         = 18,
    cI2cRawSlvAddrTag4         = 19,
    cNumberOfI2cRawIrq
} I2cRawIrqStatus_t;

/// @brief I2C SMBus Interrupt Status (Hardware dependent)
/// @note  The order of these interrupts are important as these represent
///        the actual bit position in the interrupt status register of SMBus port
typedef enum SmbusIrqStatus_t
{
    cI2cSmbusIrqTargetClkExtendTimeout     = 0,    ///< SMBus target clock extend timeout occurred
    cI2cSmbusIrqControllerClkExtendTimeout = 1,    ///< SMBus controller clock extend timeout occurred
    cI2cSmbusIrqQuickCmd                   = 2,    ///< SMBus quick command has been received
    cI2cSmbusIrqHostNotify                 = 3,    ///< SMBus host notify command interrupt
    cI2cSmbusIrqArpPrepareCmd              = 4,    ///< SMBus ARP prepare command interrupt
    cI2cSmbusIrqArpResetCmd                = 5,    ///< SMBus ARP reset command interrupt
    cI2cSmbusIrqGetUdidCmd                 = 6,    ///< SMBus Get UDID command interrupt
    cI2cSmbusIrqArpAssignCmd               = 7,    ///< SMBus ARP assign command interrupt
    cI2cSmbusIrqTargetRxPECNack            = 8,    ///< SMBus target PEC Nack
    cI2cSmbusIrqSuspend                    = 9,    ///< SMBus suspend interrupt
    cI2cSmbusIrqAlert                      = 10,   ///< SMBus alert interrupt
    cNumberOfSmbusIrq
} SmbusIrqStatus_t;

/// @brief I2C SMBus Raw Interrupt Status (Hardware dependent)
/// @note  The order of these interrupts are important as these represent
///        the actual bit position in the raw interrupt status register of SMBus port
typedef enum SmbusRawIrqStatus_t
{
    cI2cSmbusRawIrqTargetClkExtendTimeout     = 0,    ///< SMBus target clock extend timeout status
    cI2cSmbusRawIrqControllerClkExtendTimeout = 1,    ///< SMBus controller clock extend timeout status
    cI2cSmbusRawIrqQuickCmd                   = 2,    ///< SMBus quick command detect status
    cI2cSmbusRawIrqHostNotify                 = 3,    ///< SMBus host notify command interrupt status
    cI2cSmbusRawIrqArpPrepareCmd              = 4,    ///< SMBus ARP prepare command interrupt status
    cI2cSmbusRawIrqArpResetCmd                = 5,    ///< SMBus ARP reset command interrupt status
    cI2cSmbusRawIrqGetUdidCmd                 = 6,    ///< SMBus Get UDID command interrupt status
    cI2cSmbusRawIrqArpAssignCmd               = 7,    ///< SMBus ARP assign command interrupt status
    cI2cSmbusRawIrqTargetRxPECNack            = 8,    ///< SMBus target PEC Nack status
    cI2cSmbusRawIrqSuspend                    = 9,    ///< SMBus suspend interrupt status
    cI2cSmbusRawIrqAlert                      = 10,   ///< SMBus alert interrupt status
    cNumberOfSmbusRawIrq
} SmbusRawIrqStatus_t;
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
/// @brief I2C configuration
typedef struct I2cConfig_t
{
    I2cMode_t mode;

    union
    {
        struct
        {
            I2cPortSpeed_t speed;
        } controller;

        struct
        {
            uint16_t targetAddress;
            I2cAddrWidth_t addressWidth;
        } target;
    } config;
} I2cConfig_t;


//-----------------------------------------------------------------------------
/**
 * @brief Enable/Disable I2C for configuration and transmission.
 *
 * @param[in]  i2cPort             I2c port.
 * @param[in]  enable              Enable/Disable.
 *
 * @retval     cEcNoError          Enable/Disable i2c port successfully.
 * @retval     cEcInvalidParameter Input parameter is invalid.
 * @retval     cEcTimeOut          Time out.
 */
 //-----------------------------------------------------------------------------
Error_t HalI2c_Enable(I2cPort_t i2cPort, bool enable);
//-----------------------------------------------------------------------------
/**
 * @brief Get I2C raw interrupt status.
 *
 * @param[in]   i2cPort             I2c port.
 * @param[out]  pRawIrqStatus       Bitmap of raw interrupt status, refer I2cRawIrqStatus_t:
 *                                  BIT(0):cI2cRawIrqRxUnder
 *                                  BIT(1):cI2cRawIrqRxOver
 *                                  BIT(2):cI2cRawIrqRxFull
 *                                  BIT(3):cI2cRawIrqTxOver
 *                                  BIT(4):cI2cRawIrqTxEmpty
 *                                  BIT(5):cI2cRawIrqReadRequest
 *                                  BIT(6):cI2cRawIrqTxAbort
 *                                  BIT(7):cI2cRawIrqRxDone
 *                                  BIT(8):cI2cRawIrqActivityCapture
 *                                  BIT(9):cI2cRawIrqStopDetect
 *                                  BIT(10):cI2cRawIrqStartDetect
 *                                  BIT(11):cI2cRawIrqGeneralCall
 *                                  BIT(12):cI2cRawIrqRestartDetect
 *                                  BIT(13):cI2cRawIrqControllerOnHold
 *                                  BIT(14):cI2cRawIrqSclStuckAtLow
 *
 * @retval      cEcNoError          Get raw interrupt status successfully.
 * @retval      cEcInvalidParameter Input parameter is invalid.
 */
 //-----------------------------------------------------------------------------
Error_t HalI2c_GetI2cRawInterruptStatus(I2cPort_t i2cPort, uint32_t* pRawIrqStatus);
//-----------------------------------------------------------------------------
/**
    @brief I2C port initialization

    @param[in]  i2cPort          I2c Port select
    @param[in]  i2cMode          I2C mode.
    @param[in]  i2cAddrWidth     Address width, 7 bits or 10 bits
    @param[in]  slaveAddr        Slave address
    @param[in]  speed            cI2cPort0Speed100k:
                                 cI2cPort0Speed400k:
                                 cI2cPort0Speed3400k: Only I2C port 0 could use this mode

    @return     Error_t          cEcNoError   : Configure successful
                                 cEcError     : Configure time out
                                 cEcOutOfRange: Parameters out of range
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_PortInit(I2cPort_t i2cPort, I2cMode_t i2cMode, I2cAddrWidth_t i2cAddrWidth, uint16_t slaveAddr, I2cPortSpeed_t speed);

//-----------------------------------------------------------------------------
/**
    @brief Write data to I2C slave.

    @param[in]  i2cPort     I2c port select
    @param[in]  slaveAddr   Address width should be 7 bits or 10 bits (Except R/W bit), need to align with HalI2c_PortInit setting.
    @param[in]  pData       Pointer to data to be sent
    @param[in]  length      Bytes to be sent
    @param[in]  wait        Write wait status

    @return     Error_t     cEcInvalidParameter: Input parameter is valid
                            cEcTimeOut         : Write time out
                            cEcNoError         : Write successful
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_MasterWrite(I2cPort_t i2cPort, uint16_t slaveAddr, uint8_t* pData, uint32_t length, bool wait);

//-----------------------------------------------------------------------------
/**
    @brief Read data from I2C device without sending any command.

    @param[in]  i2cPort     I2c port select
    @param[in]  slaveAddr   The address width should be 7 bits or 10 bits (Except R/W bit), need to align with HalI2c_PortInit setting.
    @param[in]  pData       Pointer to store the data which is read
    @param[in]  length      Bytes to read
    @param[in]  wait        Read wait status

    @return     Error_t     cEcInvalidParameter : Input parameter is valid
                            cEcTimeOut          : Read time out
                            cEcNoError          : Read successful
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_MasterRead(I2cPort_t i2cPort, uint16_t slaveAddr, uint8_t* pData, uint32_t length, bool wait);

//-----------------------------------------------------------------------------
/**
    @brief Get I2C Port access right.

    @param[in]  i2cPort    I2C port select

    @return     Error_t    cEcNoError: Get I2C access right.
                           cEcTimeOut: Can't get I2C access right.
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_GetPortAccessRight(I2cPort_t i2cPort);

//-----------------------------------------------------------------------------
/**
    @brief Configures Speed for port.

    This configuration should be done before configuring port to be master or
    slave to provide proper I/O timing.

    @param[in]  i2cPort  I2C port select
    @param[in]  speed    I2C operation speed.

    @return     Error_t  cEcNoError   : Configure successful
                         cEcError     : Configure time out
                         cEcOutOfRange: Parameters out of range
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_ConfigureSpeed(I2cPort_t i2cPort, I2cPortSpeed_t speed);

//-----------------------------------------------------------------------------
/**
    @brief Set I2C work mode as master or as slave.

    @param[in]  i2cPort    I2C port select
    @param[in]  i2cMode    cI2cMaster: set master mode
                           cI2cSlave:  set slave  mode

    @return     Error_t    cEcNoError   : Configure successful
                           cEcTimeOut   : Can't get I2C access right.
                           cEcOutOfRange: Parameters out of range
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_SetWorkMode(I2cPort_t i2cPort, I2cMode_t i2cMode, I2cPortSpeed_t speed);

//-----------------------------------------------------------------------------
/**
    @brief Disable I2C interrpt.

    @param[in]  i2cPort     I2C port select
    @param[in]  intrStatus  I2C sub-interrupt ID

    @return
**/
//-----------------------------------------------------------------------------
void HalI2c_DisableIntr(I2cPort_t i2cPort, I2cIrq_t intrStatus);

//-----------------------------------------------------------------------------
/**
    @brief Enable I2C interrpt.

    @param[in]  i2cPort     I2C port select
    @param[in]  intrStatus  I2C sub-interrupt ID

    @return
**/
//-----------------------------------------------------------------------------
void HalI2c_EnableIntr(I2cPort_t i2cPort, I2cIrq_t intrStatus);

//-----------------------------------------------------------------------------
/**
    @brief Get I2C interrupt status.

    @param[in]  i2cPort    I2C port select

    @return     uint32_t   Irq status
**/
//-----------------------------------------------------------------------------
uint32_t HalI2c_GetIrqStatus(I2cPort_t i2cPort);

//-----------------------------------------------------------------------------
/**
    @brief Clear I2C interrupt.

    @param[in]  i2cPort    I2C port select
    @param[in]  intr       I2C sub-interrupt ID

    @return     Error_t    cEcNoError:Clear Irq success
                           cEcOutOfRange: Parameters out of range
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_ClrIrqStatus(I2cPort_t i2cPort, I2cIrq_t intr);

//-----------------------------------------------------------------------------
/**
    @brief Check if the receive FIFO is empty.

    @param[in]  i2cPort     I2c port select

    @return     bool        returns TRUE if receive FIFO is not empty.
**/
//-----------------------------------------------------------------------------
bool HalI2c_IsRecvFifoNotEmpty(I2cPort_t i2cPort);

//-----------------------------------------------------------------------------
/**
    @brief Receive i2c data.

    @param[in]  i2cPort     I2c port select

    @return     uint8_t     Rx read data
**/
//-----------------------------------------------------------------------------
uint8_t HalI2c_ReadData(I2cPort_t i2cPort);

//-----------------------------------------------------------------------------
/**
    @brief Get ssd slave address.

    @param[in]  i2cPort    I2C port select

    @return     uint8_t    SSD Slave Address
**/
//-----------------------------------------------------------------------------
uint8_t HalI2c_GetSlaveAddr(I2cPort_t i2cPort);

//-----------------------------------------------------------------------------
/**
    @brief Get i2c port speed.

    @param[in]  i2cPort  I2C port select

    @return  I2cPortSpeed_t  0x1:cI2cPortSpeed100k,Transmission speed is 100K
                             0x2:cI2cPortSpeed400k,Transmission speed is 400K
                             0x3:cI2cPortSpeed3400k,Transmission speed is 3400K
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_GetPortSpeed(I2cPort_t i2cPort, I2cPortSpeed_t* pI2cSpeed);

//-----------------------------------------------------------------------------
/**
    @brief SMBus slave Read data from I2C device by polling mode.

    @param[in]  pData       Pointer to store the data which is read
    @param[in]  length      Bytes to read

    @return     Error_t     cEcInvalidParameter : Input parameter is valid
                            cEcTimeOut          : Read time out
                            cEcNoError          : Read successful
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_SmbusSlaveReceivePolling(uint8_t* pData, uint32_t length);

//-----------------------------------------------------------------------------
/**
    @brief Check whether i2c support persist slave address.

    @param[in]

    @return     bool       true: support PSA
                           false: not support PSA
**/
//-----------------------------------------------------------------------------
bool HalI2c_IsSmbusPsaEnabled(void);

//-----------------------------------------------------------------------------
/**
    @brief Set i2c support persist slave address.

    @param[in]  i2cPort      I2C port select
    @param[in]  enable       true: support PSA
                             false: not support PSA

    @return
**/
//-----------------------------------------------------------------------------
void HalI2c_SmbusPsaEnable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Check whether i2c support address resolution.

    @param[in]

    @return     bool       true: support ARP
                           false: not support ARP
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_IsSmbusArpEnabled(I2cPort_t i2cPort, bool* pEnabled);

//-----------------------------------------------------------------------------
/**
    @brief Set i2c support address resolution.

    @param[in]  enable     true: support PSA
                           false: not support PSA

    @return
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_SmbusArpEnable(I2cPort_t i2cPort, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Mask SMBus interrupt.

    @param[in]  SMBus intterrupt.

    @return
**/
//-----------------------------------------------------------------------------
void HalI2c_SmbusMaskIntr(SmbusIrqStatus_t irq);

//-----------------------------------------------------------------------------
/**
    @brief Unmask SMBus interrupt.

    @param[in]  SMBus intterrupt.

    @return
**/
//-----------------------------------------------------------------------------
void HalI2c_SmbusUnmaskIntr(SmbusIrqStatus_t irq);

//-----------------------------------------------------------------------------
/**
    @brief Return SMBus interrupt status.

    @param[in]

    @return     uint32_t    returns SMBus interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalI2c_SmbusIntrStatus(void);

uint32_t HalI2c_SmbusReg70(void);

//-----------------------------------------------------------------------------
/**
    @brief Clear Smbus interrupt.

    @param[in]

    @return    error
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_SmbusClearInterrupt(SmbusIrqStatus_t irqId);

//-----------------------------------------------------------------------------
/**
 * @brief Enable/disable SMBus optional target address.
 *
 * @param[in]  i2cPort             I2C port supporting SMBus functionality.
 * @param[in]  enable              Enable or disable optional target address.
 *
 * @return     cEcNoError          Enable/Disable SMBus Optional target address successfully.
 * @return     cEcInvalidParameter Input parameter is invalid.
 * @return     cEcUnsupported      Not SMBus port.
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_SmbusOptionalSlaveAddressEnable(I2cPort_t i2cPort, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Setup SMBus optional slave addrress.

    @param[in]  i2cPort         I2C port supporting SMBus functionality..
    @param[in]  optSlaveAddr    Slave address
    @param[in]  index           Index of optional address

    @return
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_SmbusSetOptionalSlaveAddress(I2cPort_t i2cPort, uint8_t optSlaveAddr, uint8_t index);

//-----------------------------------------------------------------------------
/**
    @brief Get SMBus optional slave addrress.

    @param[in]  index           Index of optional address
    @param[in]

    @return   uint8_t     i2c1 optional slave address
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_SmbusGetOptSlaveAddr(uint8_t index);

//-----------------------------------------------------------------------------
/**
    @brief Set SMBus clock reset mini time.

    @param[in]
    @param[in]

    @return   error
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_SetSmbusClkResetMinTime(I2cPort_t i2cPort, uint32_t minTime);

//-----------------------------------------------------------------------------
/**
    @brief Enable SMBus clock control mode.

    @param[in]
    @param[in]

    @return   error
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_EnableSmbusClkResetControlMode(I2cPort_t i2cPort, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Is Smbus clock reset.

    @param[in]
    @param[in]

    @return   bool
**/
//-----------------------------------------------------------------------------
bool HalI2c_IsSmbusClkReset(I2cPort_t i2cPort);

//-----------------------------------------------------------------------------
/**
    @brief Clear SMBus clock reset interrupt

    @param[in]
    @param[in]

    @return   error
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_ClearSmbusClkResetInterrupt(I2cPort_t i2cPort);

//-----------------------------------------------------------------------------
/**
    @brief Set Rx FIFO threshold level.

    @param[in]   port
    @param[in]   level

    @return   none
**/
//-----------------------------------------------------------------------------
void HalI2c_SetRxFifoThreshold(I2cPort_t i2cPort, uint8_t threshold);

//-----------------------------------------------------------------------------
/**
    @brief Get Rx FIFO threshold level.

    @param[in]   port
    @param[in]   level

    @return   none
**/
//-----------------------------------------------------------------------------
uint8_t HalI2c_GetNumberOfValidDataEntries(I2cPort_t i2cPort);

//-----------------------------------------------------------------------------
/**
    @brief Slave Tx.

    @param[in]   port
    @param[in]   data

    @return   none
**/
//-----------------------------------------------------------------------------
void HalI2c_SlaveTx(I2cPort_t i2cPort, uint8_t* pData);

//-----------------------------------------------------------------------------
/**
    @brief Generate NACK.

    @param[in]   port
    @param[in]   enable

    @return   none
**/
//-----------------------------------------------------------------------------
void HalI2c_GenSlvDataNACK (I2cPort_t i2cPort, bool enable);

uint32_t HalI2c_GetI2cPortAddress(I2cPort_t i2cPort);

//-----------------------------------------------------------------------------
/**
    @brief Return SMBus Tx abort source.

    @param[in]

    @return     uint32_t    returns SMBus Tx abort source
**/
//-----------------------------------------------------------------------------
uint32_t GetSmbTxAbrtSource(void);

//-----------------------------------------------------------------------------
/**
    @brief Set SMBus elements UDID.

    @param[in]  smbElement      01h : MI endpoint.
                                02h : FRU Information Device.
                                03h : Basic management.
    @param[in]  pUdid           Address of UDID.

    @return
**/
//-----------------------------------------------------------------------------
void HalI2c_SmbusSetUdid(uint32_t udid);

//-----------------------------------------------------------------------------
/**
    @brief Get I2C Raw interrupt status.

    @param[in]  i2cPort    I2C port select

    @return     uint32_t   Irq status
**/
//-----------------------------------------------------------------------------
uint32_t HalI2c_GetRawIrqStatus(I2cPort_t i2cPort);
//-----------------------------------------------------------------------------
/**
    @brief Get I2C Tx status.

    @param[in]  i2cPort    I2C port select

    @return     uint32_t   Irq status
**/
//-----------------------------------------------------------------------------
uint32_t HalI2c_GetTxAbortSource(I2cPort_t i2cPort);

// uint32_t I2cMst();
// void I2cDebugSet();
// uint32_t I2cDebugGet();
// uint32_t I2cDebugGetSpeed();
#ifdef __cplusplus
}
#endif
