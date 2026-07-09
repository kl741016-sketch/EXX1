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

#include "Debug.h"
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

static const uint32_t cI2cCmdReadFlag  = 1;
static const uint32_t cI2cCmdWriteFlag = 0;

static const uint32_t cSpeed100kMinLowPeroidTime   = 5450;
static const uint32_t cSpeed100kMinHighPeroidTime  = 4550;
static const uint32_t cSpeed400kMinLowPeroidTime   = 1280;
static const uint32_t cSpeed400kMinHighPeroidTime  = 1113;
static const uint32_t cSpeed3400kMinLowPeroidTime  = 320;
static const uint32_t cSpeed3400kMinHighPeroidTime = 160;

static const uint8_t cMax7bitAddress = 0x7F;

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
typedef I2cPort0Interface_t I2cPortInterface_t;        ///< I2c Port Common Struct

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
ATTR_ALWAYS_INLINE static volatile I2cPortInterface_t* GetI2cPortAddress(I2cPort_t i2cPort);
static Error_t CheckI2cTxFifoFlag(I2cPort_t i2cPort);
static Error_t GetI2cPortAccessRight(I2cPort_t i2cPort);
static Error_t WaitForTransferCompleteInWrite(I2cPort_t i2cPort);
static Error_t UpdateI2cTargetAddress(I2cPort_t i2cPort, uint16_t targetAddr);
static uint8_t GetNumberOfValidDataEntries(I2cPort_t i2cPort);
static void UpdateI2cAddressWidth(I2cPort_t i2cPort, uint16_t targetAddr);

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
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

    if ((i2cPort >= cI2cNumberOfPorts) || (speed > cI2cPortSpeed1000k) || (i2cMode > cI2cMaster))
    {
        return cEcOutOfRange;
    }
    pI2c = GetI2cPortAddress(i2cPort);

    /// Disable I2C before configure I2C registers.
    error = HalI2c_Enable(i2cPort, FALSE);
    if (cEcNoError != error)
    {
        return error;
    }
    pI2c->i2cSdaHoldTimeLengthPort0.b.I2C0_SDA_TX_HOLD = SDA_TX_HOLD_TIME;

    if (i2cMode == cI2cMaster)
    {
        /// I2C speed.
        HalI2c_ConfigureSpeed(i2cPort, speed);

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
    else                    // I2C Slave set up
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
    pI2c->i2cReceiveFifoThrPort0.b.I2C0_RX_TL = I2C_BUF_THRESHOLD;
    pI2c->i2cTransmitFifoThrPort0.b.I2C0_TX_TL = I2C_BUF_THRESHOLD;

    /// Clear both bit[7] of raw int32_t and int32_t by reading R10108058 RX_DONE
    dummy = pI2c->clearRxDoneIntrPort0.b.I2C0_CLR_RX_DONE;
    dummy = pI2c->clearTxAbrtIntrPort0.b.I2C0_CLR_TX_ABRT;

    /// Enable the DW_apb_i2c by writing a 1h in bit 0.
    error = HalI2c_Enable(i2cPort, TRUE);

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

    HalI2c_Enable(i2cPort, FALSE);
    pI2c->i2cTargetAddressPort0.b.I2C0_TAR = slaveAddr;
    HalI2c_Enable(i2cPort, TRUE);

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

    HalI2c_Enable(i2cPort, FALSE);
    pI2c->i2cTargetAddressPort0.b.I2C0_TAR = slaveAddr;
    HalI2c_Enable(i2cPort, TRUE);

    for (idx = 0; idx < length; idx++)
    {
        pI2c->i2cRxtxDataBufferAndCommandPort0.all = (cI2cCmdReadFlag << 8);
    }

    if (wait)
    {
        Mrvl_WaitUntil(pI2c->i2cStatusPort0.b.I2C0_RFNE && (pI2c->i2cStatusPort0.b.I2C0_ACT_STAT == 0), I2C_TIMEOUT_US, &bTimeout);
        if (pI2c->i2cReceiveFifoLevelPort0.b.I2C0_RX_F_LR == length)
        {
            for (idx = 0; idx < length; idx++)
            {
                pData[idx] = (uint8_t)pI2c->i2cRxtxDataBufferAndCommandPort0.b.I2C0_DAT;
            }
        }
        else
        {
            error = cEcError;    // Error I2C rx FIFO received less bytes than expected RX_F_LR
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
                pI2c->i2cHighSpeedClockSclHighCountPort0.b.I2C0_HS_SCL_HCNT = (cSpeed3400kMinHighPeroidTime * clockI2c) / 1000;
                pI2c->i2cHighSpeedClockSclLowCountPort0.b.I2C0_HS_SCL_LCNT  = (cSpeed3400kMinLowPeroidTime  * clockI2c) / 1000;
                pI2c->i2cControlPort0.b.I2C0_SPEED_IC = cI2cPortSpeed3400k;
            }
            break;

        case cI2cPortSpeed400k:
            pI2c->i2cFastSpeedClockSclHighCountPort0.b.I2C0_FS_SCL_HCNT = (cSpeed400kMinHighPeroidTime * clockI2c) / 1000;
            pI2c->i2cFastSpeedClockSclLowCountPort0.b.I2C0_FS_SCL_LCNT  = (cSpeed400kMinLowPeroidTime  * clockI2c) / 1000;
            pI2c->i2cControlPort0.b.I2C0_SPEED_IC = cI2cPortSpeed400k;
            break;

        case cI2cPortSpeed100k:
        default:
            pI2c->i2cStandardSpeedClockSclHighCountPort0.b.I2C0_SS_SCL_HCNT = (cSpeed100kMinHighPeroidTime * clockI2c) / 1000;
            pI2c->i2cStandardSpeedClockSclLowCountPort0.b.I2C0_SS_SCL_LCNT  = (cSpeed100kMinLowPeroidTime  * clockI2c) / 1000;
            pI2c->i2cControlPort0.b.I2C0_SPEED_IC = cI2cPortSpeed100k;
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
    volatile uint32_t dummy;
    volatile I2cPortInterface_t* pI2c = NULL;

    if (i2cPort >= cI2cNumberOfPorts)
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

    error = HalI2c_Enable(i2cPort, FALSE);
    if (cEcNoError != error)
    {
        return error;
    }

    if (cI2cMaster == i2cMode)
    {
        pI2c->i2cControlPort0.b.I2C0_10B_ADDR_MSTR = 0;
        pI2c->i2cTargetAddressPort0.b.I2C0_10BITADDR_MASTER = 0;

        /// Set I2C Work as Master Mode.
        pI2c->i2cControlPort0.b.I2C0_MSTR_MODE  = 1;
        pI2c->i2cControlPort0.b.I2C0_SLAVE_DIS  = 1;
        pI2c->i2cControlPort0.b.I2C0_RESTART_EN = 1;


    }
    else
    {
        /// Set I2C Work as Slave Mode.
        pI2c->i2cControlPort0.b.I2C0_10B_ADDR_SLAVE = 0;
        pI2c->i2cControlPort0.b.I2C0_SLAVE_DIS  = 0;
        pI2c->i2cControlPort0.b.I2C0_RESTART_EN = 0;
        pI2c->i2cControlPort0.b.I2C0_MSTR_MODE  = 0;
    }

    error = HalI2c_Enable(i2cPort, TRUE);
    if (cEcNoError != error)
    {
        return error;
    }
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
        pI2c->i2cIntrMaskPort0.all &= ~0x7FFF;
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
        pI2c->i2cIntrMaskPort0.all |= 0x7FFF;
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
DRAM_CODE Error_t HalI2c_ClrIrqStatus(I2cPort_t i2cPort, I2cIrq_t intr)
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
            D_PRINTF("TxAbort3 %x\n", pI2c->i2cTransmitAbortSourcePort0.all);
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
                             0x3:cI2cPortSpeed3400k,Transmission speed is 3400K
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

    *pI2cSpeed = (I2cPortSpeed_t)pI2c->i2cControlPort0.b.I2C0_SPEED_IC;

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
    rI2cPort1Interface.i2cControlPort1.b.I2C1_SMBUS_PERSISTANT_SLV_ADDR_EN = enable;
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

    @param[in]  enable      TRUE: support PSA
                            FALSE: not support PSA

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
    pI2c->i2cControlPort1.b.I2C1_SMBUS_ARP_EN = enable;
    HalI2c_Enable(i2cPort, ENABLE);

    return cEcNoError;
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
    if (irq >= 11)
    {
        rI2cPort1Interface.i2cSmbusIntrMask.all &= ~0x7FF;
    }
    else
    {
        rI2cPort1Interface.i2cSmbusIntrMask.all &= ~BIT(irq);
    }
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
    if (irq >= 11)
    {
        rI2cPort1Interface.i2cSmbusIntrMask.all |= 0x7FF;
    }
    else
    {
        rI2cPort1Interface.i2cSmbusIntrMask.all |= BIT(irq);
    }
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
    @brief Setup SMBus optional slave addrress.

    @param[in]  bool  Enable or disable optional slave addr.
    @param[in]  addr  slave address

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalI2c_SmbusSetOptionalSlaveAddress(I2cPort_t i2cPort, uint8_t optSlaveAddr, uint8_t index)
{
    HalI2c_Enable(cI2cPort1, FALSE);
    rI2cPort1Interface.i2cSmbusOptionalSlaveAddress.b.I2C1_OPTIONAL_SAR = optSlaveAddr;
    rI2cPort1Interface.i2cControlPort1.b.I2C1_OPTIONAL_SAR_CTRL = ENABLE;
    HalI2c_Enable(cI2cPort1, TRUE);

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
DRAM_CODE uint8_t HalI2c_SmbusGetOptSlaveAddr(void)
{
    return rI2cPort1Interface.i2cSmbusOptionalSlaveAddress.b.I2C1_OPTIONAL_SAR;
}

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

    error = HalI2c_GetPortAccessRight(i2cPort);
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
    @brief Slave Tx.

    @param[in]   port
    @param[in]   data

    @return   none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalI2c_SlaveTx(I2cPort_t i2cPort, uint8_t* pData)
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

DRAM_CODE uint32_t HalI2c_GetRxFifoThreshold(I2cPort_t i2cPort)
{
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);

    return pI2c->i2cReceiveFifoThrPort0.b.I2C0_RX_TL;
}

DRAM_CODE uint32_t HalI2c_GetRxFifoVaildData(I2cPort_t i2cPort)
{
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);
    
    return pI2c->i2cReceiveFifoLevelPort0.b.I2C0_RX_F_LR;

}

// DRAM_CODE void HalI2c_SlaveTx(I2cPort_t i2cPort, uint8_t* pData)
// {
//     volatile I2cPortInterface_t* pI2c = NULL;

//     pI2c = GetI2cPortAddress(i2cPort);

//     pI2c->i2cRxtxDataBufferAndCommandPort0.all = (cI2cCmdWriteFlag << 8) | pData[0];
// }

// DRAM_CODE void HalI2c_GenSlvDataNACK (I2cPort_t i2cPort, bool enable)
// {
//     volatile I2cPortInterface_t* pI2c = NULL;

//     pI2c = GetI2cPortAddress(i2cPort);

//     pI2c->i2cGenerateSlvDataNackPort0.b.I2C0_NACK = enable;
// }

DRAM_CODE void HalI2c_SmbusClrIrqStatus (void)
{
    rI2cPort1Interface.i2cSmbusClearIntr.all |= 0x7FF;
}
/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Get I2C port address.

    @param[in]  i2cPort  I2C port select

    @return     I2cPort0Interface_t*    Register base address
**/
//-----------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------
/**
    @brief Wait here until I2C Tx FIFO flag shows empty and no Activity.

    @param[in]  i2cPort  I2C port select.

    @return     Error_t  cEcError   : Write Abort Error
                         cEcNoError : Write complete
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t CheckI2cTxFifoFlag(I2cPort_t i2cPort)
{
    volatile uint32_t dummy = 0;
    Error_t error = cEcNoError;
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);

    if ((pI2c->i2cStatusPort0.b.I2C0_TFE == 0) || (pI2c->i2cStatusPort0.b.I2C0_ACT_STAT))
    {
        if (pI2c->i2cRawIntrStatusPort0.b.I2C0_TX_ABRT)
        {
            dummy = pI2c->clearTxAbrtIntrPort0.b.I2C0_CLR_TX_ABRT; // clear the abort by reading the register
            error = cEcError;        // Write Abort Error
        }
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Wait for the transfer completion in Write.

    @param[in]  i2cPort  I2C port select.

    @return     Error_t  cEcTimeOut : Write Time out
                         cEcNoError : Write complete
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t WaitForTransferCompleteInWrite(I2cPort_t i2cPort)
{
    Error_t error = cEcNoError;
    volatile I2cPortInterface_t* pI2c = GetI2cPortAddress(i2cPort);
    bool bTimeout = false;

    Mrvl_WaitUntil(((error = CheckI2cTxFifoFlag(i2cPort)) == cEcNoError), I2C_TIMEOUT_US, &bTimeout);
    if (bTimeout)
    {
        error = cEcTimeOut;
        return error;
    }

    if (pI2c->i2cRawIntrStatusPort0.b.I2C0_TX_ABRT)
    {
        volatile uint32_t dummy = pI2c->clearTxAbrtIntrPort0.b.I2C0_CLR_TX_ABRT; // clear the abort by reading the register
        error = cEcError;       // Write Abort Error
    }

    return error;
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
static Error_t GetI2cPortAccessRight(I2cPort_t i2cPort)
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