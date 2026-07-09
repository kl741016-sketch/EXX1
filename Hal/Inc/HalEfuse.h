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
* @file HalTimer.h
*
* The Timer module APIs header file.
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

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief The Direct control signal type
typedef enum
{
    cCsb         = BIT(0),      ///< Directly controls the CSB signal of the fuse.
    cStrobe      = BIT(1),      ///< Directly controls the STROBE signal of the fuse.
    cLoad        = BIT(2),      ///< Directly controls the LOAD signal of the fuse.
    cPgenb       = BIT(3),      ///< Directly controls the PGENB signal of the fuse.
    cPs          = BIT(4),      ///< Directly controls the PS signal of the fuse.
    cPd          = BIT(5),      ///< Directly controls the PD signal of the fuse.
    cMr          = BIT(6),      ///< Directly controls the MR signal of the fuse.
    cTrcs        = BIT(7),      ///< Directly controls the TRCS signal of the fuse.
    cAt0         = BIT(8),      ///< Directly controls the AT0 signal of the fuse.
    cAt1         = BIT(9),      ///< Directly controls the AT1 signal of the fuse.
    cA0          = BIT(16),     ///< Directly controls the A0 signal of the fuse.
    cA1          = BIT(17),     ///< Directly controls the A1 signal of the fuse.
    cA2          = BIT(18),     ///< Directly controls the A2 signal of the fuse.
    cA3          = BIT(19),     ///< Directly controls the A3 signal of the fuse.
    cA4          = BIT(20),     ///< Directly controls the A4 signal of the fuse.
    cA5          = BIT(21),     ///< Directly controls the A5 signal of the fuse.
    cA6          = BIT(22),     ///< Directly controls the A6 signal of the fuse.
    cA7          = BIT(23),     ///< Directly controls the A7 signal of the fuse.
    cA8          = BIT(24),     ///< Directly controls the A8 signal of the fuse.
    cA9          = BIT(25)      ///< Directly controls the A9 signal of the fuse.
} EfuseDirectCtrlTyoe_t;

/// @brief The SMBus Type(only used for B0)
typedef enum
{
    cDefaultSlaveAddr    = 0,   ///< Default Slave Address
    cPersistentSlaveAddr        ///< Persistent Slave Address
} EfuseSmbusType_t;

/// @brief The row address define
typedef enum
{
    cSvcLow              = 6,   ///< svc low addres SVC[31:0]
    cSvcHigh,                   ///< svc high addres SVC[63:32]
    cCustomerUse0,              ///< customer use dw 0
    cCustomerUse1,              ///< customer use dw 0
    cCustomerUse2,              ///< customer use dw 0
    cCustomerUse3,              ///< customer use dw 0
    cCustomerUse4,              ///< customer use dw 0
    cCustomerUse5,              ///< customer use dw 0
    cCustomerUse6,              ///< customer use dw 0
    cCustomerUse7,              ///< customer use dw 0
    cBgTrim                     ///< BG_TRIM
} EfuseRowAddrType_t;

/// @brief The SMBus addr select(only used for B0)
typedef enum
{
    cSmbusAddr1    = 0,        ///< Slave Address 1
    cSmbusAddr2,               ///< Slave Address 2
    cSmbusAddr3,               ///< Slave Address 3
    cSmbusAddr4                ///< Slave Address 4
} EfuseSmbusAddrSel_t;

/// @brief efuse bandgap trim value
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t TSEN_BG_TRIM                             :4;  ///< [ 3: 0] used to store the bandgap trim value from the internal temperature measurement.
        uint32_t RSVD0_DW0                                :28; ///< [31: 4] Reserved
    }field;
}EfuseTsenBgTrimInfo_t;

/// @brief slave address infomation(only for B0)
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t ADDR0                                    :3; ///< [ 2: 0] slave addr 0
        uint32_t ADDR1                                    :3; ///< [ 5: 3] slave addr 1
        uint32_t ADDR2                                    :3; ///< [ 8: 6] slave addr 2
        uint32_t ADDR3                                    :3; ///< [11: 9] slave addr 3
        uint32_t ADDR4                                    :3; ///< [14:12] slave addr 4
        uint32_t ADDR5                                    :3; ///< [17:15] slave addr 5
        uint32_t ADDR6                                    :3; ///< [20:18] slave addr 6
        uint32_t RSVD0_DW0                                :6; ///< [26:21] Reserved
        uint32_t ADDR_VALID                               :3; ///< [29:27] Reserved
        uint32_t RSVD1_DW0                                :2; ///< [31: 30] Reserved
    }field;
}EfuseSlaveAddrInfo_t;

/// @brief  ID eFuse Row Information
typedef union
{
    uint32_t dw[32];

    struct
    {
        // dw 0-5
        uint32_t RSVD0[6];

        // dw 6-7
        uint32_t SVC[2];                                       ///< Static Voltage Compensation (SVC) records manufacturing data such as voltage settings for different process corners

        // dw 8-15
        uint32_t CUSTOMER_USE[8];                              ///< For Customers use

        // dw 16
        EfuseTsenBgTrimInfo_t tsenBgTrimData;

        // dw 17 -20
        EfuseSlaveAddrInfo_t defaultSlaveAddr[4];             ///< default Slave Address(only for B0)

        // dw 21 -24
        EfuseSlaveAddrInfo_t persistentSlaveAddr[4];          ///< Persistent slave address(only for B0)

        uint32_t RSVD1[7];
    } field;
}EfuseRowInfo_t;
COMPILE_ASSERT((32*4) == sizeof(EfuseRowInfo_t), "sizeof(DsmDescEntryBase_t) shall be (10 * 4) bytes!");

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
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
Error_t HalEfuse_WriteOperation(uint32_t rowAddrSel, uint32_t data);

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
Error_t HalEfuse_ReadOperation(uint32_t rowAddrSel, uint32_t *pData);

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
Error_t HalEfuse_ReadBackOperation(void);

//-----------------------------------------------------------------------------
/**
    @brief Enables the interrupt of the efuse

    @param[in]  enable        false:disable interrupt
                              true:enable interrupt

    @return     void
**/
//----------------------------------------------------------------------------
void HalEfuse_InterruptOperationDoneEnable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Get the efuse interrupt Done status

    @param[in]  void

    @return     status          0:interrupt not done
                                1:interrupt done
**/
//----------------------------------------------------------------------------
uint32_t HalEfuse_GetInterruptOperationDoneStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief clear efuse interrupt Done status

    @param[in]  void

    @return     void
**/
//----------------------------------------------------------------------------
void HalEfuse_ClearInterruptOperationDoneStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief configure the amount of time that the programming voltage is applied to the fuses.
    @param[in]  enable        false:use the default value as the clk
                              true:use the write time as clk
    @param[in]  time          write time(WRITE_TIME = 5 (decimal) × OTP Frequency (in MHz))

    @return     void
**/
//----------------------------------------------------------------------------
void HalEfuse_ConfigureOtpProgramTime(bool enable, uint32_t time);

//-----------------------------------------------------------------------------
/**
    @brief Get the OTP SCLK
    @param[in]  void

    @return     Program time        BIT[0] = 0 means BIT[15:1] is the default value
                                    BIT[0] = 1 means BIT[15:1] is the configuration write time
**/
//----------------------------------------------------------------------------
uint32_t HalEfuse_GetOtpProgramTime(void);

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
void HalEfuse_ConfigureDirectControlSignal(bool enable, EfuseDirectCtrlTyoe_t type);

//-----------------------------------------------------------------------------
/**
    @brief Get the direct control data

    @param[in]  void

    @return     Direct control data
**/
//----------------------------------------------------------------------------
uint32_t HalEfuse_GetDirectControlData(void);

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
uint32_t HalEfuse_GetSmbusSlaveAddr(EfuseSmbusType_t smbusAddrType, EfuseSmbusAddrSel_t smBusAddrSel);

#ifdef __cplusplus
}
#endif

