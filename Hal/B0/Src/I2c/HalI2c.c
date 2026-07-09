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
//! @file   HalI2c.c
//! @brief  The I2C module hardware control APIs source file.
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------

#include "HalI2c.h"
#include "HalClock.h"
#include "HalTimer.h"
#include "MrvlGen.h"
#include "MemorySection.h"
#include "RegI2cPort0Interface.h"
#include "RegI2cPort1Interface.h"
#include "RegI2c1SaAck.h"
#include "FwConfig.h"

//-----------------------------------------------------------------------------
//  Private Constant Definitions
//-----------------------------------------------------------------------------

static const uint32_t cI2cCmdReadFlag  = 1;
static const uint32_t cI2cCmdWriteFlag = 0;

static const uint32_t cSpeed100kMinLowPeroidTime   = 5450;
static const uint32_t cSpeed100kMinHighPeroidTime  = 4550;
static const uint32_t cSpeed400kMinLowPeroidTime   = 1280;
static const uint32_t cSpeed400kMinHighPeroidTime  = 1113;
uint32_t cSpeed1000kMinLowPeroidTime  = 613;
uint32_t cSpeed1000kMinHighPeroidTime = 300;
static const uint32_t cSpeed3400kMinLowPeroidTime  = 320;
static const uint32_t cSpeed3400kMinHighPeroidTime = 160;

static const uint8_t cMax7bitAddress = 0x7F;

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------

typedef I2cPort0Interface_t I2cPortInterface_t;        ///< I2c Port Common Struct
uint32_t gSMBusFreq = 0;
//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

ATTR_ALWAYS_INLINE static volatile I2cPortInterface_t* GetI2cPortAddress(I2cPort_t i2cPort);
ATTR_ALWAYS_INLINE static bool IsSmbusSupported(I2cPort_t i2cPort);
static Error_t CheckI2cTxFifoFlag(I2cPort_t i2cPort);
static Error_t GetI2cPortAccessRight(I2cPort_t i2cPort);
static Error_t WaitForTransferCompleteInWrite(I2cPort_t i2cPort);
static Error_t UpdateI2cTargetAddress(I2cPort_t i2cPort, uint16_t targetAddr);
static uint8_t GetNumberOfValidDataEntries(I2cPort_t i2cPort);
static void UpdateI2cAddressWidth(I2cPort_t i2cPort, uint16_t targetAddr);

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------
// uint32_t gDebug = 0;

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    @brief I2C port initialization

    @param[in] i2cPort          I2c Port select
    @param[in] i2cMode          I2C mode.
    @param[in] i2cAddrWidth     Address width, 7 bits or 10 bits
    @param[in] slaveAddress     Slave address
    @param[in] speed            cI2cPort0Speed100k:
                                cI2cPort0Speed400k:
                                cI2cPort0Speed3400k: Only I2C port 0 could use this mode

    @return    Error_t          cEcNoError   : Configure successful
                                cEcError     : Configure time out
                                cEcOutOfRange: Parameters out of range
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_PortInit(I2cPort_t i2cPort, I2cMode_t i2cMode, I2cAddrWidth_t i2cAddrWidth, uint16_t slaveAddr, I2cPortSpeed_t speed)
{
    volatile uint32_t dummy;
    Error_t error = cEcNoError;
    volatile I2cPortInterface_t* pI2c = NULL;
    uint32_t clockI2c = 0;

    if ((i2cPort >= cI2cNumberOfPorts) || (speed > cI2cPortSpeed3400k) || (i2cMode > cI2cMaster))
    {
        return cEcOutOfRange;
    }
    pI2c = GetI2cPortAddress(i2cPort);

    /// Get port access right
    error = GetI2cPortAccessRight(i2cPort);
    if (cEcNoError != error)
    {
        return error;
    }

    /// Disable I2C before configure I2C registers.
    error = HalI2c_Enable(i2cPort, DISABLE);
    if (cEcNoError != error)
    {
        return error;
    }

    clockI2c = HalClock_GetSysClock();
    pI2c->i2cHighSpeedClockSclHighCountPort0.b.I2C0_HS_SCL_HCNT = (cSpeed3400kMinHighPeroidTime * clockI2c) / 1000;
    pI2c->i2cHighSpeedClockSclLowCountPort0.b.I2C0_HS_SCL_LCNT  = (cSpeed3400kMinLowPeroidTime  * clockI2c) / 1000;
    pI2c->i2cFastSpeedClockSclHighCountPort0.b.I2C0_FS_SCL_HCNT = (cSpeed400kMinHighPeroidTime * clockI2c) / 1000;
    pI2c->i2cFastSpeedClockSclLowCountPort0.b.I2C0_FS_SCL_LCNT  = (cSpeed400kMinLowPeroidTime  * clockI2c) / 1000;
    pI2c->i2cStandardSpeedClockSclHighCountPort0.b.I2C0_SS_SCL_HCNT = (cSpeed100kMinHighPeroidTime * clockI2c) / 1000;
    pI2c->i2cStandardSpeedClockSclLowCountPort0.b.I2C0_SS_SCL_LCNT  = (cSpeed100kMinLowPeroidTime  * clockI2c) / 1000;

    if (i2cMode == cI2cMaster)
    {
        /// I2C speed.
        pI2c->i2cControlPort0.b.I2C0_SPEED_IC = speed;

        if (cI2cAddr10Bits == i2cAddrWidth)
        {
            pI2c->i2cControlPort0.b.I2C0_10B_ADDR_MSTR = 1;
            pI2c->i2cTargetAddressPort0.b.I2C0_10BITADDR_MASTER = 1;
        }
        else
        {
            pI2c->i2cControlPort0.b.I2C0_10B_ADDR_MSTR = 0;
            pI2c->i2cTargetAddressPort0.b.I2C0_10BITADDR_MASTER = 0;
        }

        /// Write to the I2C Target Address (R10108004h)of the I2C device.
        pI2c->i2cControlPort0.b.I2C0_MSTR_MODE = 1;
        pI2c->i2cControlPort0.b.I2C0_SLAVE_DIS = 1;
        pI2c->i2cControlPort0.b.I2C0_RESTART_EN = 1;

        pI2c->i2cTargetAddressPort0.b.I2C0_TAR = 0x00;
    }
    else // I2C Slave set up
    {
        /// Write to IC_10B_ADDR_SLAVE (R10108000h [3]) to specify 7- or 10-bit address.
        if (cI2cAddr10Bits == i2cAddrWidth)
        {
            pI2c->i2cControlPort0.b.I2C0_10B_ADDR_SLAVE = 1;
        }
        else
        {
            pI2c->i2cControlPort0.b.I2C0_10B_ADDR_SLAVE = 0;
        }

        pI2c->i2cControlPort0.b.I2C0_SLAVE_DIS = 0;
        pI2c->i2cControlPort0.b.I2C0_RESTART_EN = 0;
        pI2c->i2cControlPort0.b.I2C0_MSTR_MODE = 0;

        /// Write to IC_SAR (R10108008h [9:0]) to set the slave address.
        pI2c->i2cSlaveAddressPort0.b.I2C0_SAR = slaveAddr;
    }

    ///Set receiving and transmitting buffer size threshold
    pI2c->i2cReceiveFifoThrPort0.b.I2C0_RX_TL  = I2C_BUF_THRESHOLD;
    pI2c->i2cTransmitFifoThrPort0.b.I2C0_TX_TL = I2C_BUF_THRESHOLD;

    pI2c->i2cSdaHoldTimeLengthPort0.b.I2C0_SDA_TX_HOLD = SDA_TX_HOLD_TIME;

    /// Clear both bit[7] of raw int32_t and int32_t by reading R10108058 RX_DONE
    dummy = pI2c->clearRxDoneIntrPort0.b.I2C0_CLR_RX_DONE;
    dummy = pI2c->clearTxAbrtIntrPort0.b.I2C0_CLR_TX_ABRT;

    /// Enable the DW_apb_i2c by writing a 1h in bit 0.
    error = HalI2c_Enable(i2cPort, ENABLE);

    return error;
}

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
DRAM_CODE Error_t HalI2c_MasterWrite(I2cPort_t i2cPort, uint16_t slaveAddr, uint8_t* pData, uint32_t length, bool wait)
{
    Error_t error = cEcNoError;
    bool bTimeout = false;
    volatile I2cPortInterface_t* pI2c = NULL;

    if ((i2cPort >= cI2cNumberOfPorts) || (pData == NULL) || (length <= 0))
    {
        return cEcInvalidParameter;
    }
    pI2c = GetI2cPortAddress(i2cPort);

    if (wait)
    {
        error = HalI2c_GetPortAccessRight(i2cPort);
        if(error != cEcNoError)
        {
            return error;
        }
    }

    UpdateI2cTargetAddress(i2cPort, slaveAddr);
    // HalI2c_Enable(i2cPort, FALSE);
    // pI2c->i2cTargetAddressPort0.b.I2C0_TAR = slaveAddr;
    // HalI2c_Enable(i2cPort, TRUE);

    for (uint32_t index = 0; index < length; index++)
    {
        if (wait)
        {
            Mrvl_WaitUntil(pI2c->i2cStatusPort0.b.I2C0_TFNF, I2C_TIMEOUT_US, &bTimeout);
            if (bTimeout)
            {
                return cEcTimeOut;
            }
        }

        if(index == length - 1)
        {
            pI2c->i2cRxtxDataBufferAndCommandPort0.all = (B_9 | (cI2cCmdWriteFlag << 8) | pData[index]);
        }
        else
        {
            pI2c->i2cRxtxDataBufferAndCommandPort0.all = ((cI2cCmdWriteFlag << 8) | pData[index]);
        }
    }

    if (wait)
    {
        error = WaitForTransferCompleteInWrite(i2cPort);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Read data from I2C device without sending any command.

    @param[in]  i2cPort     I2c port select
    @param[in]  slaveAddr   The address width should be 7 bits or 10 bits (Except R/W bit), need to align with HalI2c_PortInit setting.
    @param[in]  pData       Pointer to store the data which is read
    @param[in]  length      Bytes to read

    @return     Error_t     cEcInvalidParameter : Input parameter is valid
                            cEcTimeOut          : Read time out
                            cEcNoError          : Read successful
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_MasterRead(I2cPort_t i2cPort, uint16_t slaveAddr, uint8_t* pData, uint32_t length, bool wait)
{
    if ((length <= 0) || (i2cPort >= cI2cNumberOfPorts) || pData == NULL)
    {
        return cEcInvalidParameter;
    }

    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);
    Error_t error = cEcNoError;
    uint32_t idx;
    bool     bTimeout = false;

    if (wait)
    {
        error = HalI2c_GetPortAccessRight(i2cPort);
        if(error != cEcNoError)
        {
            return error;
        }
    }

    UpdateI2cTargetAddress(i2cPort, slaveAddr);
    // HalI2c_Enable(i2cPort, FALSE);
    // pI2c->i2cTargetAddressPort0.b.I2C0_TAR = slaveAddr;
    // HalI2c_Enable(i2cPort, TRUE);

    for (idx = 0; idx < length; idx++)
    {
        if (idx == (length - 1))
        {
            pI2c->i2cRxtxDataBufferAndCommandPort0.all = ((B_9) | (cI2cCmdReadFlag << 8));
        }
        else
        {
            pI2c->i2cRxtxDataBufferAndCommandPort0.all = (cI2cCmdReadFlag << 8);
        }
    }

    if (wait)
    {
        Mrvl_WaitUntil((pI2c->i2cReceiveFifoLevelPort0.b.I2C0_RX_F_LR == length), I2C_TIMEOUT_US, &bTimeout);
        if (bTimeout)
        {
            return cEcTimeOut;
        }

        for (idx = 0; idx < length; idx++)
        {
            pData[idx] = (uint8_t)pI2c->i2cRxtxDataBufferAndCommandPort0.b.I2C0_DAT;
        }
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable I2C for configuration and stop transmission.

    @param[in]  i2cPort    I2C port select
    @param[in]  enable     TRUE: enable I2C Port0
                           FALSE: disable I2C Port0

    @return     Error_t    cEcNoError   : Configure successful
                           cEcError     : Configure time out
                           cEcOutOfRange: Parameters out of range
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_Enable(I2cPort_t i2cPort, bool enable)
{
    Error_t error = cEcNoError;
    volatile I2cPortInterface_t* pI2c = NULL;

    if (i2cPort >= cI2cNumberOfPorts)
    {
        return cEcInvalidParameter;
    }
    pI2c = GetI2cPortAddress(i2cPort);

    if (enable)
    {
        pI2c->i2cEnablePort0.b.I2C0_EN = 1;
        error = Mrvl_WaitValueU32((uint32_t)&(pI2c->i2cEnableStatusPort0.all), BIT(0), BIT(0), I2C_TIMEOUT_US);
    }
    else
    {
        pI2c->i2cEnablePort0.b.I2C0_EN = 0;
        error = Mrvl_WaitValueU32((uint32_t)&(pI2c->i2cEnableStatusPort0.all), 0, BIT(0), I2C_TIMEOUT_US);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Get I2C Port access right.

    @param[in]  i2cPort    I2C port select

    @return     Error_t    cEcNoError: Get I2C access right.
                           cEcTimeOut: Can't get I2C access right.
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_GetPortAccessRight(I2cPort_t i2cPort)
{
    bool bTimeout = false;
    volatile I2cPortInterface_t* pI2c = NULL;

    if (i2cPort >= cI2cNumberOfPorts)
    {
        return cEcOutOfRange;
    }
    pI2c = GetI2cPortAddress(i2cPort);

    Mrvl_WaitUntil(pI2c->i2cStatusPort0.b.I2C0_TFE && (pI2c->i2cStatusPort0.b.I2C0_MST_ACTIVITY == 0), I2C_TIMEOUT_US, &bTimeout);
    if(bTimeout)
    {
        return cEcTimeOut;
    }

    return cEcNoError;
}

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
DRAM_CODE Error_t HalI2c_ConfigureSpeed(I2cPort_t i2cPort, I2cPortSpeed_t speed)
{
    Error_t error = cEcNoError;
    uint32_t clockI2c = 0;
    volatile I2cPortInterface_t* pI2c = NULL;

    if ((i2cPort >= cI2cNumberOfPorts) || (speed > cI2cPortSpeed3400k))
    {
        return cEcOutOfRange;
    }

#if 0
    if (gSMBusFreq == speed && speed == cI2cPortSpeed100k)
    {
        return cEcNoError;
    }
#endif
    pI2c = GetI2cPortAddress(i2cPort);

    error = HalI2c_Enable(i2cPort, FALSE);
    if (error != cEcNoError)
    {
        return error;
    }

    clockI2c = HalClock_GetSysClock();
    switch (speed)
    {
        case cI2cPortSpeed3400k:
            if (i2cPort == cI2cPort0)
            {
                // pI2c->i2cHighSpeedClockSclHighCountPort0.b.I2C0_HS_SCL_HCNT = (cSpeed3400kMinHighPeroidTime * clockI2c) / 1000;
                // pI2c->i2cHighSpeedClockSclLowCountPort0.b.I2C0_HS_SCL_LCNT  = (cSpeed3400kMinLowPeroidTime  * clockI2c) / 1000;
                pI2c->i2cControlPort0.b.I2C0_SPEED_IC = cI2cPortSpeedMode3400k;
                gSMBusFreq = cI2cPortSpeed3400k;

            }
            break;

        case cI2cPortSpeed1000k:
            pI2c->i2cFastSpeedClockSclHighCountPort0.b.I2C0_FS_SCL_HCNT = (cSpeed1000kMinHighPeroidTime * clockI2c) / 1000;
            pI2c->i2cFastSpeedClockSclLowCountPort0.b.I2C0_FS_SCL_LCNT = (cSpeed1000kMinLowPeroidTime * clockI2c) / 1000;
            pI2c->i2cControlPort0.b.I2C0_SPEED_IC = cI2cPortSpeedMode1000k;
            gSMBusFreq = cI2cPortSpeed1000k;
            break;

        case cI2cPortSpeed400k:
            pI2c->i2cFastSpeedClockSclHighCountPort0.b.I2C0_FS_SCL_HCNT = (cSpeed400kMinHighPeroidTime * clockI2c) / 1000;
            pI2c->i2cFastSpeedClockSclLowCountPort0.b.I2C0_FS_SCL_LCNT  = (cSpeed400kMinLowPeroidTime  * clockI2c) / 1000;
            pI2c->i2cControlPort0.b.I2C0_SPEED_IC = cI2cPortSpeedMode400k;
            gSMBusFreq = cI2cPortSpeed400k;
            break;

        case cI2cPortSpeed100k:
        default:
            pI2c->i2cStandardSpeedClockSclHighCountPort0.b.I2C0_SS_SCL_HCNT = (cSpeed100kMinHighPeroidTime * clockI2c) / 1000;
            pI2c->i2cStandardSpeedClockSclLowCountPort0.b.I2C0_SS_SCL_LCNT  = (cSpeed100kMinLowPeroidTime  * clockI2c) / 1000;
            pI2c->i2cControlPort0.b.I2C0_SPEED_IC = cI2cPortSpeed100k;
            gSMBusFreq = cI2cPortSpeed100k;
            break;
    }
    error = HalI2c_Enable(i2cPort, TRUE);
    return error;
}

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
DRAM_CODE Error_t HalI2c_SetWorkMode(I2cPort_t i2cPort, I2cMode_t i2cMode, I2cPortSpeed_t speed)
{
    Error_t error = cEcNoError;
    bool bTimeout = false;
    volatile uint32_t dummy;
    volatile I2cPortInterface_t* pI2c = NULL;

    if ((i2cPort >= cI2cNumberOfPorts) || (i2cMode > cI2cMaster))
    {
        return cEcOutOfRange;
    }
    pI2c = GetI2cPortAddress(i2cPort);

    ///  Get DW_apb_i2c access right.
    error = HalI2c_GetPortAccessRight(i2cPort);
    if (cEcNoError != error)
    {
        return error;
    }

    /// Disable I2C port for configuration
    error = HalI2c_Enable(i2cPort, DISABLE);
    if (cEcNoError != error)
    {
        return error;
    }

    if (cI2cMaster == i2cMode)
    {
        // error = HalI2c_ConfigureSpeed(i2cPort, speed);
        // if (cEcNoError != error)
        // {
        //     HalI2c_Enable(i2cPort, ENABLE);
        //     return error;
        // }

        if (i2cPort == cI2cPort1)
        {   /// It is a workaround for SSDD-21499:SMBus MCTP should ACK slave address
            /// Setup slave ack address and spike limitation
            rI2c1SaAck.i2cSlaveAddressAckSlaveAddress1Port1[0].b.I2C1_SA_ACK_SAR1 = rI2cPort1Interface.i2cSlaveAddressPort1.b.I2C0_SAR;
            rI2c1SaAck.i2cSpikeSuppressionLimitPort1.b.I2C1_SA_ACK_SPKLEN = rI2cPort1Interface.i2cSsAndFsSpikeSuppressionLimitPort1.b.I2C0_FS_SPKLEN;

            /// Enable SMBus MCTP SaAckSar
            rI2c1SaAck.i2cSlaveAddressAckControlPort1.b.I2C1_SA_ACK_SAR1_EN = 0x1;

            /// Wait until slave FSM is IDLE state [25ms]
            Mrvl_WaitUntil((0x0 == rI2cPort1Interface.i2cStatusPort1.b.I2C1_SLV_ACTIVITY), I2C_TIMEOUT_US, &bTimeout);
            if (bTimeout)
            {
                return cEcTimeOut;
            }
        }
        /// Set I2C Work as Master Mode.
        pI2c->i2cControlPort0.b.I2C0_MSTR_MODE = 1;
        pI2c->i2cControlPort0.b.I2C0_SLAVE_DIS = 1;
        pI2c->i2cControlPort0.b.I2C0_RESTART_EN = 1;

        /// I2C target address Initialize
        pI2c->i2cTargetAddressPort0.b.I2C0_TAR = 0x00;
    }
    else
    {
        /// Set I2C Work as Slave Mode.
        pI2c->i2cControlPort0.b.I2C0_SLAVE_DIS  = 0;
        pI2c->i2cControlPort0.b.I2C0_RESTART_EN = 0;
        pI2c->i2cControlPort0.b.I2C0_MSTR_MODE  = 0;

        if (i2cPort == cI2cPort1)
        {   /// It is a workaround for SSDD-21499:SMBus MCTP should ACK slave address
            /// Wait until PHASE == 0
            Mrvl_WaitUntil((0x0 == rI2c1SaAck.i2cSlaveAddressAckStatusPort1.b.I2C1_SA_ACK_ADDR_PHASE), I2C_TIMEOUT_US, &bTimeout);
            if (bTimeout)
            {
                return cEcTimeOut;
            }

            /// Disable SaAckSar
            rI2c1SaAck.i2cSlaveAddressAckControlPort1.b.I2C1_SA_ACK_SAR1_EN = 0x0;

        }

        /// I2C target address Initialize
        pI2c->i2cSlaveAddressPort0.b.I2C0_SAR = rI2c1SaAck.i2cSlaveAddressAckSlaveAddress1Port1[0].b.I2C1_SA_ACK_SAR1;
    }

    error = HalI2c_Enable(i2cPort, ENABLE);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Disable I2C interrpt.

    @param[in]  i2cPort     I2C port select
    @param[in]  intrStatus  I2C sub-interrupt ID

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalI2c_DisableIntr(I2cPort_t i2cPort, I2cIrq_t intrStatus)
{
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);

    if(intrStatus >= cNumberOfI2cIrq)
    {
        pI2c->i2cIntrMaskPort0.all &= ~0xFFFFFFF;
    }
    else
    {
        pI2c->i2cIntrMaskPort0.all &= ~BIT(intrStatus);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable I2C interrpt.

    @param[in]  i2cPort     I2C port select
    @param[in]  intrStatus  I2C sub-interrupt ID

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalI2c_EnableIntr(I2cPort_t i2cPort, I2cIrq_t intrStatus)
{
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);

    if(intrStatus >= cNumberOfI2cIrq)
    {
        pI2c->i2cIntrMaskPort0.all |= 0xFFFF;
    }
    else
    {
        pI2c->i2cIntrMaskPort0.all |= BIT(intrStatus);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get I2C interrupt status.

    @param[in]  i2cPort    I2C port select

    @return     uint32_t   Irq status
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t HalI2c_GetIrqStatus(I2cPort_t i2cPort)
{
    volatile I2cPortInterface_t* pI2c = NULL;

    if (i2cPort >= cI2cNumberOfPorts)
    {
        return cEcOutOfRange;
    }
    pI2c = GetI2cPortAddress(i2cPort);

    return pI2c->i2cIntrStatusPort0.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear I2C interrupt.

    @param[in]  i2cPort    I2C port select
    @param[in]  intr       I2C sub-interrupt ID

    @return     Error_t    cEcNoError:Clear Irq success
                           cEcOutOfRange: Parameters out of range
**/
//-----------------------------------------------------------------------------
Error_t HalI2c_ClrIrqStatus(I2cPort_t i2cPort, I2cIrq_t intr)
{
    Error_t error = cEcNoError;
    volatile I2cPortInterface_t* pI2c = NULL;
    volatile uint32_t dummy;

    if (i2cPort >= cI2cNumberOfPorts)
    {
        return cEcOutOfRange;
    }

    pI2c = GetI2cPortAddress(i2cPort);

    switch(intr)
    {
        case cI2cIrqRxUnder:
            dummy = pI2c->clearRxUnderIntrPort0.b.I2C0_CLR_RX_UNDER;
            break;

        case cI2cIrqRxOver:
            dummy = pI2c->clearRxOverIntrPort0.b.I2C0_CLR_RX_OVER;
            break;

        case cI2cIrqRxFull:
            break;

        case cI2cIrqTxOver:
            dummy = pI2c->clearTxOverIntrPort0.b.I2C0_CLR_TX_OVER;
            break;

        case cI2cIrqTxEmpty:
            break;

        case cI2cIrqRdReq:
            dummy = pI2c->clearRdReqIntrPort0.b.I2C0_CLR_RD_REQ;
            break;

        case cI2cIrqTxAbrt:
            dummy = pI2c->clearTxAbrtIntrPort0.b.I2C0_CLR_TX_ABRT;
            break;

        case cI2cIrqRxDone:
            dummy = pI2c->clearRxDoneIntrPort0.b.I2C0_CLR_RX_DONE;
            break;

        case cI2cIrqActivity:
            dummy = pI2c->clearActivityIntrPort0.b.I2C0_CLR_ACTIVITY;
            break;

        case cI2cIrqStopDet:
            dummy = pI2c->clearStopDetIntrPort0.b.I2C0_CLR_STOP_DET;
            break;

        case cI2cIrqStartDet:
            dummy = pI2c->clearStartDetIntrPort0.b.I2C0_CLR_START_DET;
            break;

        case cI2cIrqGenCall:
            dummy = pI2c->clearGenCallIntrPort0.b.I2C0_CLR_GEN_CALL;
            break;

        case cI2cIrqWrReq:
            dummy = rI2cPort1Interface.clearWrReqIntrPort1.b.I2C1_CLR_WR_REQ;
            break;

        case cI2cIrqSlvAddr1Tag:
        case cI2cIrqSlvAddr2Tag:
        case cI2cIrqSlvAddr3Tag:
        case cI2cIrqSlvAddr4Tag:
            dummy = rI2cPort1Interface.clearSlvAddrTagIntrPort1.b.I2C1_CLR_SLV_ADDR_TAG;
            break;

        default:
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Check RX not empty.

    @param[in]  i2cPort     I2c port select

    @return     bool        returns TRUE if receive FIFO is not empty.
**/
//-----------------------------------------------------------------------------
DRAM_CODE bool HalI2c_IsRecvFifoNotEmpty(I2cPort_t i2cPort)
{
    volatile I2cPortInterface_t* pI2c = NULL;

    if (i2cPort >= cI2cNumberOfPorts)
    {
        return cEcInvalidParameter;
    }
    pI2c = GetI2cPortAddress(i2cPort);

    return pI2c->i2cStatusPort0.b.I2C0_RFNE;
}

//-----------------------------------------------------------------------------
/**
    @brief Read data.

    @param[in]  i2cPort     I2c port select

    @return     uint8_t     Rx read data
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint8_t HalI2c_ReadData(I2cPort_t i2cPort)
{
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);

    //pI2c->i2cRxtxDataBufferAndCommandPort0.all = cI2cCmdReadFlag << 8;

    return pI2c->i2cRxtxDataBufferAndCommandPort0.b.I2C0_DAT;
}

//-----------------------------------------------------------------------------
/**
    @brief Get ssd slave address.

    @param[in]  i2cPort    I2C port select

    @return     uint8_t    SSD Slave Address
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint8_t HalI2c_GetSlaveAddr(I2cPort_t i2cPort)
{
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);

    return pI2c->i2cSlaveAddressPort0.b.I2C0_SAR;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear all i2c interrupt.

    @param[in]  i2cPort     I2c port select

    @return     error
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_ClearAllInterrupts(I2cPort_t i2cPort)
{
    volatile uint32_t dummy;
    volatile I2cPortInterface_t* pI2c = NULL;

    if (i2cPort >= cI2cNumberOfPorts)
    {
        return cEcInvalidParameter;
    }
    pI2c = GetI2cPortAddress(i2cPort);

    dummy = pI2c->clearCombinedAndIndividualIntrPort0.b.I2C0_CLR_INTR;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get i2c port speed.

    @param[in]  i2cPort  I2C port select

    @return  I2cPortSpeed_t  0x1:cI2cPortSpeed100k,Transmission speed is 100K
                             0x2:cI2cPortSpeed400k,Transmission speed is 400K
                             0x3:cI2cPortSpeed1000k,Transmission speed is 1000K
                             0x4:cI2cPortSpeed3400k,Transmission speed is 3400K
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_GetPortSpeed(I2cPort_t i2cPort, I2cPortSpeed_t* pI2cSpeed)
{
    volatile I2cPortInterface_t* pI2c = NULL;

    if ((i2cPort >= cI2cNumberOfPorts) || (NULL == pI2cSpeed))
    {
        return cEcInvalidParameter;
    }
    pI2c = GetI2cPortAddress(i2cPort);
    *pI2cSpeed = gSMBusFreq;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check I2C if support persist slave address.

    @param[in]

    @return     bool       TRUE:support PSA
                           FALSE:not support PSA
**/
//-----------------------------------------------------------------------------
DRAM_CODE bool HalI2c_IsSmbusPsaEnabled(void)
{
    if (rI2cPort1Interface.i2cControlPort1.b.I2C1_SMBUS_PERSISTANT_SLV_ADDR_EN)
    {
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set I2C support persist slave address.

    @param[in]  i2cPort      I2C port select
    @param[in]  enable       true:support PSA
                             false:not support PSA

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalI2c_SmbusPsaEnable(bool enable)
{
    HalI2c_Enable(cI2cPort1, FALSE);
    rI2cPort1Interface.i2cControlPort1.b.I2C1_SMBUS_PERSISTANT_SLV_ADDR_EN  = enable;
    rI2cPort1Interface.i2cControlPort1.b.I2C1_SMBUS_PERSISTENT_SLV_ADDR2_EN = enable;
    rI2cPort1Interface.i2cControlPort1.b.I2C1_SMBUS_PERSISTENT_SLV_ADDR3_EN = enable;
    HalI2c_Enable(cI2cPort1, TRUE);
}

//-----------------------------------------------------------------------------
/**
    @brief Check I2C if support address resolution.

    @param[in]

    @return     bool       TRUE:support ARP
                           FALSE:not support ARP
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_IsSmbusArpEnabled(I2cPort_t i2cPort, bool* pEnabled)
{
    volatile I2cPort1Interface_t* pI2c = NULL;

    if (NULL == pEnabled)
    {
        return cEcInvalidParameter;
    }

    if (i2cPort != cI2cPort1)
    {
        return cEcUnsupported;
    }
    pI2c = (I2cPort1Interface_t*)GetI2cPortAddress(i2cPort);

    *pEnabled = (pI2c->i2cControlPort1.b.I2C1_SMBUS_ARP_EN ? true : false);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set I2C address resolution.

    @param[in]  enable      TRUE:  Enable ARP.
                            FALSE: Disable ARP.

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_SmbusArpEnable(I2cPort_t i2cPort, bool enable)
{
    volatile I2cPort1Interface_t* pI2c = NULL;

    if (i2cPort != cI2cPort1)
    {
        return cEcUnsupported;
    }
    pI2c = (I2cPort1Interface_t*)GetI2cPortAddress(i2cPort);

    HalI2c_Enable(i2cPort, DISABLE);
    pI2c->i2cControlPort1.b.I2C1_SMBUS_ARP_EN      = enable;
    pI2c->i2cControlPort1.b.I2C1_SAR2_SMBUS_ARP_EN = enable;
    pI2c->i2cControlPort1.b.I2C1_SAR3_SMBUS_ARP_EN = enable;
    HalI2c_Enable(i2cPort, ENABLE);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set SMBus UDID.

    @param[in]  udid

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalI2c_SmbusSetUdid(uint32_t udid)
{
    volatile I2cPort1Interface_t* pI2c = (I2cPort1Interface_t*)GetI2cPortAddress(cI2cPort1);

    HalI2c_Enable(cI2cPort1, DISABLE);

    /*
    -- DW3 [127:96] -------------------

        [127:120]  Device Capabilities
                    [0] PEC Supported
                    [7:6] Address Type

        [119:112]  Version / Revision
                    UDID version number, and silicon revision identification.

        [111:96]  Vendor ID
                    The device manufacturer’s ID as assigned by the SBS Implementers’ Forum or the PCI SIG.

    -- DW2 [95:64] -------------------

        [95:80]  Device ID
                    The device ID as assigned by the device manufacturer (identified by the Vendor ID field).

        [79:64]  Interface
                    Identifies the protocol layer interfaces supported over the SMBus connection by the device. For example, ASF and IPMI.

    -- DW1 [63:32] -------------------
        [63:48]  Subsystem Vendor ID
                    This field may hold a value derived from any of several sources:
                     - The device manufacturer’s ID as assigned by the SBS Implementers’ Forum or the PCI SIG.
                     - The device OEM’s ID as assigned by the SBS Implementers’ Forum or the PCI SIG.
                     - A value that, in combination with the Subsystem Device ID,
                       can be used to identify an organization or industry group that
                       has defined a particular common device interface specification.

        [47:32]  Subsystem Device ID
                    - The subsystem ID identifies a specific interface, implementation, or device.
                    - The Subsystem ID is defined by the party identified by the Subsystem Vendor ID field.

    -- DW0 [31:0] -------------------
        [31:0]  Vendor-specific ID
                    [31:30] UDID Type
                            0h: FRU Information Device  (VPD)
                            1h: SMBus/I2C Mux
                            2h: Management Endpoint     (MI)
                            3h: Vendor Specific Devices (BM)
                    [29:00] A unique number per device.
    */

    uint32_t dw3 = (0x8108 << 16) | PCI_VENDOR_ID; // [127:96]
    uint32_t dw2 = (PCI_DEVICE_ID << 16) | ( 0x0035 ); // [95:64]
    uint32_t dw1 = (PCI_SUBSYS_VENDOR_ID << 16); // [63:32]

    // MI
    pI2c->i2cSmbusArpUdidWord0      = (0x2 << 30) | (udid & 0x3FFF);
    pI2c->i2cSmbusArpUdidWord1      = dw1;
    pI2c->i2cSmbusArpUdidWord2      = dw2;
    pI2c->i2cSmbusArpUdidWord3      = dw3;

    // VPD
    pI2c->i2cSar2SmbusArpUdidWord0  = (0x0 << 30) | (udid & 0x3FFF);
    pI2c->i2cSar2SmbusArpUdidWord1  = dw1;
    pI2c->i2cSar2SmbusArpUdidWord2  = dw2;
    pI2c->i2cSar2SmbusArpUdidWord3  = dw3;

    // BM
    pI2c->i2cSar3SmbusArpUdidWord0  = (0x3 << 30) | (udid & 0x3FFF);
    pI2c->i2cSar3SmbusArpUdidWord1  = dw1;
    pI2c->i2cSar3SmbusArpUdidWord2  = dw2;
    pI2c->i2cSar3SmbusArpUdidWord3  = dw3;

    HalI2c_Enable(cI2cPort1, ENABLE);
}

//-----------------------------------------------------------------------------
/**
    @brief Mask SMBus interrupt.

    @param[in]  irq         SMBus intterrupt.

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalI2c_SmbusMaskIntr(SmbusIrqStatus_t irq)
{
    if (irq >= cNumberOfSmbusIrq)
        rI2cPort1Interface.i2cSmbusIntrMask.all &= ~0x7FF;
    else
        rI2cPort1Interface.i2cSmbusIntrMask.all &= ~BIT(irq);
}

//-----------------------------------------------------------------------------
/**
    @brief Unmask SMBus interrupt.

    @param[in]  SMBus intterrupt.

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalI2c_SmbusUnmaskIntr(SmbusIrqStatus_t irq)
{
    rI2cPort1Interface.i2cSmbusIntrMask.all |= BIT(irq);
}

//-----------------------------------------------------------------------------
/**
    @brief Return SMBus interrupt status.

    @param[in]

    @return    uint32_t    returns SMBus interrupt status
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t HalI2c_SmbusIntrStatus(void)
{
    return rI2cPort1Interface.i2cSmbusIntrStatus.all;
}

DRAM_CODE uint32_t HalI2c_SmbusReg70(void)
{
    return rI2cPort1Interface.i2cStatusPort1.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear Smbus interrupt.

    @param[in]

    @return    uint32_t    returns SMBus interrupt status
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_SmbusClearInterrupt(SmbusIrqStatus_t irqId)
{
    volatile uint32_t dummy;
    volatile I2cPort1Interface_t* pI2c = NULL;

    if (irqId >= cNumberOfSmbusIrq)
    {
        return cEcInvalidParameter;
    }

    rI2cPort1Interface.i2cSmbusClearIntr.all |= BIT(irqId);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
 * @brief Enable/disable SMBus optional address.
 *
 * @param[in]  i2cPort             I2C port supporting SMBus functionality.
 * @param[in]  enable              Enable or disable optional address.
 *
 * @return     cEcNoError          Enable/Disable SMBus Optional address successfully.
 * @return     cEcInvalidParameter Input parameter is invalid.
 * @return     cEcUnsupported      Not SMBus port.
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_SmbusOptionalSlaveAddressEnable(I2cPort_t i2cPort, bool enable)
{
    volatile I2cPort1Interface_t* pI2c = NULL;

    if (!IsSmbusSupported(i2cPort))
    {
        return cEcUnsupported;
    }
    pI2c = (I2cPort1Interface_t*)GetI2cPortAddress(i2cPort);

    HalI2c_Enable(i2cPort, DISABLE);
    pI2c->i2cControlPort1.b.I2C1_OPTIONAL_SAR_CTRL = enable;
    HalI2c_Enable(i2cPort, ENABLE);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
 * @brief Set SMBus optional address.
 *
 * @note  Config SMBus optional address enabled before set address.
 *
 * @param[in]  i2cPort             I2C port supporting SMBus functionality.
 * @param[in]  optSlaveAddr        Optional address.
 * @param[in]  index               Index of optional address register.
 *
 * @retval     cEcNoError          Set SMBus optional address successfully.
 * @retval     cEcUnsupported      Not SMBus port or unsupported index
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_SmbusSetOptionalSlaveAddress(I2cPort_t i2cPort, uint8_t optSlaveAddr, uint8_t index)
{
    volatile I2cPort1Interface_t* pI2c = NULL;

    if (!IsSmbusSupported(i2cPort))
    {
        return cEcUnsupported;
    }
    pI2c = (I2cPort1Interface_t*)GetI2cPortAddress(i2cPort);

    switch (index)
    {
        case 0x01:
            // Bug: This register(R101090D8h) cannot be written
            HalI2c_Enable(i2cPort, DISABLE);
            pI2c->i2cSmbusOptionalSlaveAddress.b.I2C1_OPTIONAL_SAR = optSlaveAddr;
            HalI2c_Enable(i2cPort, ENABLE);
            break;
        case 0x02:
            HalI2c_Enable(i2cPort, DISABLE);
            pI2c->i2cEnablePort1.b.I2C1_SAR2_EN = ENABLE;
            pI2c->i2cSlaveAddres2.b.I2C0_SAR = optSlaveAddr;
            HalI2c_Enable(i2cPort, ENABLE);
            break;
        case 0x03:
            HalI2c_Enable(i2cPort, DISABLE);
            pI2c->i2cEnablePort1.b.I2C1_SAR3_EN = ENABLE;
            pI2c->i2cSlaveAddres3.b.I2C0_SAR = optSlaveAddr;
            HalI2c_Enable(i2cPort, ENABLE);
            break;
        case 0x04:
            HalI2c_Enable(i2cPort, DISABLE);
            pI2c->i2cEnablePort1.b.I2C1_SAR4_EN = ENABLE;
            pI2c->i2cSlaveAddres4.b.I2C0_SAR = optSlaveAddr;
            HalI2c_Enable(i2cPort, ENABLE);
            break;

        default:
            return cEcUnsupported;
            break;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get SMBus optional slave addrress.

    @param[in]
    @param[in]

    @return   uint8_t     i2c1 optional slave address
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_SmbusGetOptSlaveAddr(uint8_t index)
{
    switch (index)
    {
        case 0x01:
            return rI2cPort1Interface.i2cSmbusOptionalSlaveAddress.b.I2C1_OPTIONAL_SAR;
            break;
        case 0x02:
            return rI2cPort1Interface.i2cSlaveAddres2.b.I2C0_SAR;
            break;
        case 0x03:
            return rI2cPort1Interface.i2cSlaveAddres3.b.I2C0_SAR;
            break;
        case 0x04:
            return rI2cPort1Interface.i2cSlaveAddres4.b.I2C0_SAR;
            break;

        default:
            return cEcUnsupported;
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set SMBus clock reset mini time.

    @param[in]
    @param[in]

    @return   error
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_SetSmbusClkResetMinTime(I2cPort_t i2cPort, uint32_t minTime)
{
    Error_t error = cEcNoError;
    volatile I2cPort1Interface_t* pI2c = NULL;
    uint32_t clock = HalClock_GetSysClock(); //Mhz
    uint32_t unit = minTime * clock * 1000;

    if (i2cPort != cI2cPort1)
    {
        return cEcUnsupported;
    }
    pI2c = (I2cPort1Interface_t*)GetI2cPortAddress(i2cPort);

    HalI2c_Enable(i2cPort, DISABLE);
    pI2c->i2cSclStuckLowTimeout = unit;  ///< 0x101090AC: Set I2C1_SCL_STUCK_LOW_TIMEOUT value.
    pI2c->i2cControlPort1.b.I2C1_BUS_CLEAR_FEATURE_CTRL = 1;
    HalI2c_Enable(i2cPort, ENABLE);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable SMBus clock control mode.

    @param[in]
    @param[in]

    @return   error
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_EnableSmbusClkResetControlMode(I2cPort_t i2cPort, bool enable)
{
    Error_t error = cEcNoError;
    volatile I2cPort1Interface_t* pI2c = NULL;

    if (i2cPort != cI2cPort1)
    {
        return cEcUnsupported;
    }
    pI2c = (I2cPort1Interface_t*)GetI2cPortAddress(i2cPort);

    error = GetI2cPortAccessRight(i2cPort);
    if(error != cEcNoError)
    {
        return error;
    }

    HalI2c_Enable(i2cPort, DISABLE);
    if (enable)
    {
        pI2c->i2cControlPort1.b.I2C1_BUS_CLEAR_FEATURE_CTRL = 0x1;  ///< 0x10109000:BIT[11], Enable I2C Bus clear.
        pI2c->i2cEnablePort1.b.I2C1_SMBUS_CLK_RESET = 0x1;          ///< 0x1010906C:BIT[16], Enable I2C1_SMBUS_CLK_RESET.
    }
    else
    {
        pI2c->i2cControlPort1.b.I2C1_BUS_CLEAR_FEATURE_CTRL = 0x0;  ///< 0x10109000:BIT[11], Disable I2C Bus clear.
        pI2c->i2cEnablePort1.b.I2C1_SMBUS_CLK_RESET = 0x0;          ///< 0x1010906C:BIT[16], Disable I2C1_SMBUS_CLK_RESET.
    }
    HalI2c_Enable(i2cPort, ENABLE);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Is Smbus clock reset.

    @param[in]
    @param[in]

    @return   bool
**/
//-----------------------------------------------------------------------------
DRAM_CODE bool HalI2c_IsSmbusClkReset(I2cPort_t i2cPort)
{
    volatile I2cPort1Interface_t* pI2c = NULL;

    if (i2cPort != cI2cPort1)
    {
        return false;
    }
    pI2c = (I2cPort1Interface_t*)GetI2cPortAddress(i2cPort);

    return (0x1 == pI2c->i2cRawIntrStatusPort1.b.I2C1_SCL_STUCK_AT_LOW);
}

//-----------------------------------------------------------------------------
/**
    @brief Clear SMBus clock reset interrupt

    @param[in]
    @param[in]

    @return   error
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_ClearSmbusClkResetInterrupt(I2cPort_t i2cPort)
{
    Error_t error = cEcNoError;
    volatile uint32_t dummy;
    volatile I2cPort1Interface_t* pI2c = NULL;

    if (i2cPort != cI2cPort1)
    {
        return cEcUnsupported;
    }
    pI2c = (I2cPort1Interface_t*)GetI2cPortAddress(i2cPort);

    dummy = pI2c->i2cSmbusClearSclStuckAtLowDetectIntr.b.I2C1_CLR_SCL_STUCK;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Rx FIFO threshold level.

    @param[in]   port
    @param[in]   level

    @return   none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalI2c_SetRxFifoThreshold(I2cPort_t i2cPort, uint8_t threshold)
{
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);

    pI2c->i2cReceiveFifoThrPort0.b.I2C0_RX_TL = threshold;

}

//-----------------------------------------------------------------------------
/**
 * @brief Get the number of valid data entries in I2C receive FIFO.
 *
 * @param[in]  i2cPort    I2C port.
 *
 * @retval     uint8_t    Number of valid data entries in I2C receive FIFO.
 */
//-----------------------------------------------------------------------------
DRAM_CODE uint8_t HalI2c_GetNumberOfValidDataEntries(I2cPort_t i2cPort)
{
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);

    return  pI2c->i2cReceiveFifoLevelPort0.b.I2C0_RX_F_LR;
}

//-----------------------------------------------------------------------------
/**
    @brief Slave Tx.

    @param[in]   port
    @param[in]   data

    @return   none
**/
//-----------------------------------------------------------------------------
void HalI2c_SlaveTx(I2cPort_t i2cPort, uint8_t* pData)
{
    volatile I2cPortInterface_t* pI2c = NULL;

    pI2c = GetI2cPortAddress(i2cPort);

    pI2c->i2cRxtxDataBufferAndCommandPort0.all = (cI2cCmdWriteFlag << 8) | pData[0];
}

//-----------------------------------------------------------------------------
/**
    @brief Generate NACK.

    @param[in]   port
    @param[in]   enable

    @return   none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalI2c_GenSlvDataNACK (I2cPort_t i2cPort, bool enable)
{
    volatile I2cPortInterface_t* pI2c = NULL;

    pI2c = GetI2cPortAddress(i2cPort);

    pI2c->i2cGenerateSlvDataNackPort0.b.I2C0_NACK = enable;
}

DRAM_CODE uint32_t  HalI2c_GetI2cPortAddress (I2cPort_t i2cPort)
{
    return (uint32_t)GetI2cPortAddress(i2cPort);
}

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------

/**
 * @brief Get I2C port address.
 *
 * @param[in]  i2cPort    I2C port.
 *
 * @retval     I2cPort0Interface_t*    Register base address
 */
ATTR_ALWAYS_INLINE static volatile I2cPortInterface_t* GetI2cPortAddress(I2cPort_t i2cPort)
{
    volatile I2cPortInterface_t* pI2cPort = NULL;

    if (i2cPort == cI2cPort0)
    {
        pI2cPort = (volatile I2cPortInterface_t*)((uint32_t)(&rI2cPort0Interface));
    }
    else
    {
        pI2cPort = (volatile I2cPortInterface_t*)((uint32_t)(&rI2cPort1Interface));
    }

    return pI2cPort;
}

/**
 * @brief Wait until I2C Tx FIFO flag shows empty and no Activity.
 *
 * @param[in]  i2cPort    I2C port.
 *
 * @retval     cEcNoError             Tx FIFO flag shows empty and no Activity.
 * @retval     cEcInvalidParameter    Input parameter is invalid.
 * @retval     cEcError               Tx FIFO abort.
 */
DRAM_CODE static Error_t CheckI2cTxFifoFlag(I2cPort_t i2cPort)
{
    Error_t error = cEcNoError;
    volatile uint32_t dummy = 0;
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);

    if ((pI2c->i2cStatusPort0.b.I2C0_TFE == 0) || (pI2c->i2cStatusPort0.b.I2C0_ACT_STAT))
    {
        if (pI2c->i2cRawIntrStatusPort0.b.I2C0_TX_ABRT)
        {
            dummy = pI2c->clearTxAbrtIntrPort0.b.I2C0_CLR_TX_ABRT;  ///< clear the abort by reading the register
            error = cEcError;  ///< Write Abort Error
        }
    }

    return error;
}

/**
 * @brief Wait for transfer completion in Write.
 *
 * @param[in]  i2cPort    I2C port.
 *
 * @retval     cEcNoError             Tx FIFO flag shows empty and no Activity.
 * @retval     cEcInvalidParameter    Input parameter is invalid.
 * @retval     cEcError               Write data abort.
 * @retval     cEcTimeOut             Time out.
 */
DRAM_CODE static Error_t WaitForTransferCompleteInWrite(I2cPort_t i2cPort)
{
    Error_t error = cEcNoError;
    bool bTimeout = false;
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);

    Mrvl_WaitUntil(((error = CheckI2cTxFifoFlag(i2cPort)) == cEcNoError), I2C_TIMEOUT_US, &bTimeout);
    if (bTimeout)
    {
        return cEcTimeOut;
    }

    if (pI2c->i2cRawIntrStatusPort0.b.I2C0_TX_ABRT)
    {
        volatile uint32_t dummy = pI2c->clearTxAbrtIntrPort0.b.I2C0_CLR_TX_ABRT;  ///< clear the abort by reading the register
        error = cEcError;  ///< Write Abort Error
    }

    return error;
}

/**
 * @brief Dynamic set I2C Port target address.
 *
 * @param[in]  i2cPort       I2C port.
 * @param[in]  targetAddr    Target Address.
 *
 * @retval     cEcNoError             Set target address successfully.
 * @retval     cEcInvalidParameter    Input parameter is invalid.
 * @retval     cEcTimeOut             Time out.
 */
DRAM_CODE static Error_t UpdateI2cTargetAddress(I2cPort_t i2cPort, uint16_t targetAddr)
{
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);

    if ((0x1 == pI2c->i2cEnablePort0.b.I2C0_EN)             \
        && (0x1  == pI2c->i2cStatusPort0.b.I2C0_TFE)        \
        && (0x0 == pI2c->i2cStatusPort0.b.I2C0_MST_ACTIVITY))
    {
        UpdateI2cAddressWidth(i2cPort, targetAddr);
        pI2c->i2cTargetAddressPort0.b.I2C0_TAR = targetAddr & 0x3FF;
    }
    else
    {
        HalI2c_Enable(i2cPort, DISABLE);
        UpdateI2cAddressWidth(i2cPort, targetAddr);
        pI2c->i2cTargetAddressPort0.b.I2C0_TAR = targetAddr & 0x3FF;
        HalI2c_Enable(i2cPort, ENABLE);
    }

    return cEcNoError;
}

/**
 * @brief Get I2C port access right.
 *
 * @param[in]  i2cPort    I2C port.
 *
 * @retval     cEcNoError             Get i2c access right successfully.
 * @retval     cEcInvalidParameter    Input parameter is invalid.
 * @retval     cEcTimeOut             Get port access right time out.
 */
DRAM_CODE static Error_t GetI2cPortAccessRight(I2cPort_t i2cPort)
{
    bool bTimeout = false;
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);

    Mrvl_WaitUntil(pI2c->i2cStatusPort0.b.I2C0_TFE && (pI2c->i2cStatusPort0.b.I2C0_MST_ACTIVITY == 0), I2C_TIMEOUT_US, &bTimeout);
    if(bTimeout)
    {
        return cEcTimeOut;
    }

    return cEcNoError;
}

DRAM_CODE uint32_t GetSmbTxAbrtSource(void)
{
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(cI2cPort1);

    return pI2c->i2cTransmitAbortSourcePort0.all;
}

// DRAM_CODE uint32_t I2cMst()
// {
//     volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(cI2cPort1);

//     return pI2c->i2cControlPort0.all;
// }

// DRAM_CODE void I2cDebugSet()
// {
//     gDebug = 0;
// }

// DRAM_CODE uint32_t I2cDebugGet()
// {
//     return gDebug;
// }

// DRAM_CODE uint32_t I2cDebugGetSpeed()
// {
//     return gDebugSpeed;
// }

/**
 * @brief Update I2C address width based on target address.
 *
 * @param[in]  i2cPort       I2C port.
 * @param[in]  targetAddr    Target Address.
 */
DRAM_CODE static void UpdateI2cAddressWidth(I2cPort_t i2cPort, uint16_t targetAddr)
{
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);

    if (targetAddr > cMax7bitAddress)
    {
        pI2c->i2cControlPort0.b.I2C0_10B_ADDR_MSTR = 1;
        pI2c->i2cTargetAddressPort0.b.I2C0_10BITADDR_MASTER = 1;
    }
    else
    {
        pI2c->i2cControlPort0.b.I2C0_10B_ADDR_MSTR = 0;
        pI2c->i2cTargetAddressPort0.b.I2C0_10BITADDR_MASTER = 0;
    }
}

/**
 * @brief Check if I2C port supports SMBus functionality.
 *
 * @note Port supporting SMBus functionality, change this based on target platform.
 *
 * @param[in]  i2cPort    I2C port.
 *
 * @retval     true       I2C port supports SMBus functionality.
 * @retval     false      I2C port doest not support SMBus functionality.
 */
ATTR_ALWAYS_INLINE static bool IsSmbusSupported(I2cPort_t i2cPort)
{
    I2cPort_t cSmbusPort = cI2cPort1;

    if (i2cPort >= cI2cNumberOfPorts)
    {
        return false;
    }

    return (i2cPort == cSmbusPort);
}

//-----------------------------------------------------------------------------
/**
    @brief Get I2C interrupt status.

    @param[in]  i2cPort    I2C port select

    @return     uint32_t   Irq status
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t HalI2c_GetRawIrqStatus(I2cPort_t i2cPort)
{
    volatile I2cPortInterface_t* pI2c = NULL;

    if (i2cPort >= cI2cNumberOfPorts)
    {
        return cEcOutOfRange;
    }
    pI2c = GetI2cPortAddress(i2cPort);

    return pI2c->i2cRawIntrStatusPort0.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Get I2C Tx Abort Source status.

    @param[in]  i2cPort    I2C port select

    @return     uint32_t   Abort Source
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t HalI2c_GetTxAbortSource(I2cPort_t i2cPort)
{
    volatile I2cPortInterface_t* pI2c = NULL;

    if (i2cPort >= cI2cNumberOfPorts)
    {
        return cEcOutOfRange;
    }
    pI2c = GetI2cPortAddress(i2cPort);

    return pI2c->i2cTransmitAbortSourcePort0.all;
}
