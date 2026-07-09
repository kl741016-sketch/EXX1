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
* @file HalEfuse.c
*
* The Efuse module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_ITCM

#include "HalEfuse.h"
#include "RegEfuse.h"
#include "MrvlGen.h"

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
    @brief configure the write operation
    @param[in]  rowAddrSel               row address select,there are 32 rows, 0 means select row 0, 1 means select row 1.etc.
                                         (note: firmware only need to read before write to comfirm whether this field 
                                         has been wrote.)
    @param[in]  data                     data to write.(the data format can refer EfuseRowInfo_t)

    @return     Error Code
                                        cEcNoError: No error
                                        cEcInvalidParameter:input invalid rowAddrSel
                                        cEcTimeOut: timer out
**/
//----------------------------------------------------------------------------
Error_t HalEfuse_WriteOperation(uint32_t rowAddrSel, uint32_t data)
{
    bool bTimeout = false;
    uint32_t timeOutUsec = 10000;

    // 1.clear interrupt status
    rIdEfuse.idEfuseIntr.b.DONE = 1;
    // 2.set row address
    rIdEfuse.idEfuseRowAddress.b.ROW_ADDR = GET_BITS(rowAddrSel,4,0);
    // 3.write data
    rIdEfuse.idEfuseDataOtpData = data;
    // 4.enable write
    rIdEfuse.idEfuseControl.b.READ  = 0;
    rIdEfuse.idEfuseControl.b.WRITE = 1;
    rIdEfuse.idEfuseControl.b.START = 1;
    // 5.polling done status
    Mrvl_WaitUntil(rIdEfuse.idEfuseIntr.b.DONE, timeOutUsec, &bTimeout);
    if (bTimeout)
    {
        return cEcTimeOut;
    }
    // 6.clear status
    rIdEfuse.idEfuseIntr.b.DONE = 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief configure the read operation
    @param[in]  rowAddr                  row address select,there are 32 rows, 0 means select row 0, 1 means select row 1.etc.
    @param[out]  pData                   use to store the read out data

    @return     Error Code
                                         cEcNoError: No error
                                         cEcInvalidParameter:input invalid rowAddrSel
                                         cEcTimeOut: timer out
**/
//----------------------------------------------------------------------------
Error_t HalEfuse_ReadOperation(uint32_t rowAddrSel, uint32_t *pData)
{
    bool bTimeout = false;
    uint32_t timeOutUsec = 10000;

    // 1.clear interrupt status
    rIdEfuse.idEfuseIntr.b.DONE = 1;
    // 2.set row address
    rIdEfuse.idEfuseRowAddress.b.ROW_ADDR = GET_BITS(rowAddrSel,4,0);
    // 3.enable read
    rIdEfuse.idEfuseControl.b.WRITE = 0;
    rIdEfuse.idEfuseControl.b.READ  = 1;
    rIdEfuse.idEfuseControl.b.START = 1;
    // 4.polling the done status
    Mrvl_WaitUntil(rIdEfuse.idEfuseIntr.b.DONE, timeOutUsec, &bTimeout);
    if (bTimeout)
    {
        return cEcTimeOut;
    }
    // 5. read data
    *pData = rIdEfuse.idEfuseDataOtpData;
    // 6.clear status
    rIdEfuse.idEfuseIntr.b.DONE = 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief configure the read back operation
           note:There are some SoC configuration bits such as LOW_FREQ_MODE (R1011525C[9]), which is used by the SoC ROM, that are
                stored in the eFuse.  After reset is de-asserted, the hardware reads these bits from the eFuse and stores in R1011525C
                [9] so the ROM can read from the register and configure the SoC accordingly.  If firmware just programmed the
                configuration bits in the eFuse the register bit will not have the updated values from the eFuse.  A reset is needed
                for hardware to read these bits from the eFuse.  Instead of asserting reset, firmware can initiate the read of the
                configuration bits from the eFuse by using the Read Back operation.  In B0, this Read Back operation will also read
                the SMBus Default Slave addresses and Persistent Slave Addresses from the eFuse (Rows 17 – 24) and stores the
                values in registers (R10110100 – R1011011C).
    @param[in]  void

    @return     Error Code
                                 cEcNoError: No error
                                 cEcTimeOut: timer out
**/
//----------------------------------------------------------------------------
Error_t HalEfuse_ReadBackOperation(void)
{
    bool bTimeout = false;
    uint32_t timeOutUsec = 10000;

    // 1.clear interrupt status
    rIdEfuse.idEfuseIntr.b.DONE = 1;
    // 2..enable read back
    rIdEfuse.idEfuseControl.b.READ_BACK = 1;
    rIdEfuse.idEfuseControl.b.START = 1;
    // 3.polling done status
    Mrvl_WaitUntil(rIdEfuse.idEfuseIntr.b.DONE, timeOutUsec, &bTimeout);
    if (bTimeout)
    {
        return cEcTimeOut;
    }
    // 4.clear status
    rIdEfuse.idEfuseIntr.b.DONE = 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enables the interrupt of the efuse

    @param[in]  enable        false:disable interrupt
                              true:enable interrupt

    @return     void
**/
//----------------------------------------------------------------------------
void HalEfuse_InterruptOperationDoneEnable(bool enable)
{
    rIdEfuse.idEfuseIntrMask.b.DONE_MASK = ((enable) ? 0 : 1);
}

//-----------------------------------------------------------------------------
/**
    @brief Get the efuse interrupt Done status

    @param[in]  void

    @return     status          0:interrupt not done
                                1:interrupt done
**/
//----------------------------------------------------------------------------
uint32_t HalEfuse_GetInterruptOperationDoneStatus(void)
{
    return rIdEfuse.idEfuseIntr.b.DONE;
}

//-----------------------------------------------------------------------------
/**
    @brief clear efuse interrupt Done status

    @param[in]  void

    @return     void
**/
//----------------------------------------------------------------------------
void HalEfuse_ClearInterruptOperationDoneStatus(void)
{
    rIdEfuse.idEfuseIntr.b.DONE = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief configure the amount of time that the programming voltage is applied to the fuses.
    @param[in]  enable        false:use the default value as the clk
                              true:use the write time as clk
    @param[in]  time          write time(WRITE_TIME = 5 (decimal) × OTP Frequency (in MHz))

    @return     void
**/
//----------------------------------------------------------------------------
void HalEfuse_ConfigureOtpProgramTime(bool enable, uint32_t time)
{
    if(enable == FALSE)
    {
        rIdEfuse.idEfuseSclkControl.b.EN = 0;
    }
    else
    {
        rIdEfuse.idEfuseSclkControl.b.EN = 1;
        rIdEfuse.idEfuseSclkControl.b.WRITE_TIME = GET_BITS(time,14,0);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get the OTP SCLK
    @param[in]  void

    @return     Program time        BIT[0] = 0 means BIT[15:1] is the default value
                                    BIT[0] = 1 means BIT[15:1] is the configuration write time
**/
//----------------------------------------------------------------------------
uint32_t HalEfuse_GetOtpProgramTime(void)
{
    return rIdEfuse.idEfuseSclkControl.all;
}

//-----------------------------------------------------------------------------
/**
    @brief configure the Direct Control signal.

    @param[in]  enable                     enable Direct Control
                                           false:disable
                                           true:enable
                type                        Direct Control type
                                            cCsb: BIT(0) Directly controls the CSB signal of the fuse.
                                            cStrobe: BIT(1) Directly controls the STROBE signal of the fuse.
                                            cLoad: BIT(2) Directly controls the LOAD signal of the fuse.
                                            cPgenb: BIT(3) Directly controls the PGENB signal of the fuse.
                                            cPs: BIT(4) Directly controls the PS signal of the fuse.
                                            cPd: BIT(5) Directly controls the PD signal of the fuse.
                                            cMr: BIT(6) Directly controls the MR signal of the fuse.
                                            cTrcs: BIT(7) Directly controls the TRCS signal of the fuse.
                                            cAt0: BIT(8) Directly controls the AT0 signal of the fuse.
                                            cAt1: BIT(9) Directly controls the AT1 signal of the fuse.
                                            cA0: BIT(16) Directly controls the A0 signal of the fuse.
                                            cA1: BIT(17) Directly controls the A1 signal of the fuse.
                                            cA2: BIT(18) Directly controls the A2 signal of the fuse.
                                            cA3: BIT(19) Directly controls the A3 signal of the fuse.
                                            cA4: BIT(20) Directly controls the A4 signal of the fuse.
                                            cA5: BIT(21) Directly controls the A5 signal of the fuse.
                                            cA6: BIT(22) Directly controls the A6 signal of the fuse.
                                            cA7: BIT(23) Directly controls the A7 signal of the fuse.
                                            cA8: BIT(24) Directly controls the A8 signal of the fuse.
                                            cA9: BIT(25) Directly controls the A9 signal of the fuse.

    @return     void
**/
//----------------------------------------------------------------------------
void HalEfuse_ConfigureDirectControlSignal(bool enable, EfuseDirectCtrlTyoe_t type)
{
    if(enable == FALSE)
    {
        rIdEfuse.idEfuseCpuDirectControl.b.CPU_DIR_CTRL_EN = 0;
    }
    else
    {
        rIdEfuse.idEfuseCpuDirectControl.all = (type | BIT(31));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get the direct control data

    @param[in]  void

    @return     Direct control data
**/
//----------------------------------------------------------------------------
uint32_t HalEfuse_GetDirectControlData(void)
{
    return rIdEfuse.idEfuseCpuDirectControlDataFuseData;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the smbus slave addr

    @param[in]  smbusAddrType               smbus slave address Type
                                            cDefaultSlaveAddr:Default Slave Address
                                            cPersistentSlaveAddr:Persistent Slave Address
    @param[in]  smBusAddrSel                smbus slave address select
                                            cSmbusAddr1:Slave Address 1
                                            cSmbusAddr2:Slave Address 2
                                            cSmbusAddr3:Slave Address 3
                                            cSmbusAddr4:Slave Address 4

    @return     uint32_t                    U32_MAX:Read back operation timeout.
                                            others:slave address:BIT[16] means this address is valid or not
                                                                 BIT[6:0] is the slave address.
                                            
**/
//----------------------------------------------------------------------------
uint32_t HalEfuse_GetSmbusSlaveAddr(EfuseSmbusType_t smbusAddrType, EfuseSmbusAddrSel_t smBusAddrSel)
{
    if(HalEfuse_ReadBackOperation() == cEcTimeOut)
    {
        return U32_MAX;
    }
    if(smbusAddrType == cDefaultSlaveAddr)
    {
        return rIdEfuse.idEfuseSmbusDefaultSlaveAddress1[smBusAddrSel].all;
    }
    else
    {
        return rIdEfuse.idEfuseSmbusPersistentSlaveAddress1[smBusAddrSel].all;
    }
}
