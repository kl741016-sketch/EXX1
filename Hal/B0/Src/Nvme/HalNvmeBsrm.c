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
* @file HalNvmeBsrm.c
*
* The Bitmap sram module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "RegNvmeBsrm.h"
#include "NvmeSramData.h"
#include "ErrorCodes.h"
#include "HalNvmeBsrm.h"
#include "HalCpu.h"
#include "Debug.h"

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
    @brief Zeroize Bitmap Sram
           When reset or init bitmap sram module, need to zeroize bitmap sram.

    @param[in] zeroize    True: Set this field to zeroize the internal bitmap SRAM.
                          This field is automatically cleared after it is set.
                          False: zeroize is cleared by HW or not set

    @return    none
**/
//-----------------------------------------------------------------------------
void HalNvme_BsrmZeroize(bool zeroize)
{
    rNvmeBsrm.bsrmCmd.b.ZERORIZESTART = (zeroize == true)? 1:0;
}

//-----------------------------------------------------------------------------
/**
    @brief check if Bitmap Sram Zeroize is done
           When bitmap sram zeroize is started, use this function to check if bitmap sram
           zeroize is done.

    @param[in] none

    @return    bool    True:  Zeroize Bitmap Sram Done
                       False: Zeroize Bitmap Sram Not Done
**/
//-----------------------------------------------------------------------------
bool HalNvme_BsrmIsZeroizeDone(void)
{
    return rNvmeBsrm.bsrmEngStatus.b.ZERORIZEDONE;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Bitmap Sram Memory access lock

    @param[in] lock    True: When this bit is set, the Bitmap Sram memory access is locked.
                       Only the CPU can access the memory.
                       False: Both CPU and HW can access Bitmap Sram

    @return    none
**/
//-----------------------------------------------------------------------------
void HalNvme_BsrmSetMemoryLock(bool lock)
{
    rNvmeBsrm.bsrmAccCtrl.b.MEMLOCK = (lock == true)? 1:0;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Command index available bitmap count
           Firmware can use this function to get the CIABM count and compare it with
           the count when all command is availabe to check if any command is in use.

    @param[in] none

    @return    uint32_t    Command index available bitmap count
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_BsrmGetCiabmCount(void)
{
    return rNvmeBsrm.bsrmCiabmCnt.b.COUNTER;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if Command Index Available bimap is set

    @param[in] ioCmdIndex    Io command index

    @return    bool          True: Corresponding bit in bitmap is set
                             False: Corresponding bit in bitmap is not set or
                                    Io command index is out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_BsrmIsCiabmSet(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, FALSE);

    return BA_TESTB_U32_L2M(rNvmeBitmap.CIABM, ioCmdIndex);
}

//-----------------------------------------------------------------------------
/**
    @brief Check if Command Index data transfer done bimap is set

    @param[in] ioCmdIndex    Io command index

    @return    bool          True: Corresponding bit in bitmap is set
                             False: Corresponding bit in bitmap is not set or
                                    Io command index is out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_BsrmIsDtdbmSet(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, FALSE);

    return BA_TESTB_U32_L2M(rNvmeBitmap.DTDBM, ioCmdIndex);
}

//-----------------------------------------------------------------------------
/**
    @brief Check if Command Index abort bimap is set

    @param[in] ioCmdIndex    Io command index

    @return    bool          True: Corresponding bit in bitmap is set
                             False: Corresponding bit in bitmap is not set or
                                        Io command index is out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_BsrmIsAbbmSet(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, FALSE);

    return BA_TESTB_U32_L2M(rNvmeBitmap.ABBM, ioCmdIndex);
}

//-----------------------------------------------------------------------------
/**
    @brief Set Command Index Available bimap to indicate command has been occupied
           Firmware use this function to help command to occupy a I/O command index
           CIABM count will decrease 1 in this API function, if this API function is executed successfully.

    @param[in] ioCmdIndex    Io command index

    @return    Error_t       cEcOutOfRange:Io command index is out of range
                             cEcNoError:Ciabm set success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmSetCiabm(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    BA_WR1_U32_L2M(rNvmeBitmapW1s.CIABM, ioCmdIndex);
    rNvmeBsrm.bsrmCiabmCntDec.b.DECNUM = 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear Command Index Available bimap to indicate this command index is available
           If a command is aborted due to all kinds of reason before command activate
           Or if command is completed ,auto CABM clear is enabled and CQ is manually post.
           Use this function and HalNvme_BsrmIncreaseCiabmCount to release this command
           CIABM count will increase 1 in this function if this function could execute success

    @param[in] ioCmdIndex    Io command index

    @return    Error_t       cEcOutOfRange:Io command index is out of range
                             cEcNoError:Ciabm clear success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmClrCiabm(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    BA_WR1_U32_L2M(rNvmeBitmapW1c.CIABM, ioCmdIndex);
    rNvmeBsrm.bsrmCiabmCntInc.b.INCNUM = 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Command index available bitmap value

    @param[in] ciabmGroupIndex    Command Index available bitmap group index(0-15, the max num of group is 16)

    @return    uint32_t          1.The corresponding group index command index available bitmap value
                                 2.The return value is 0 when ciabmGroupIndex equal or over max group num
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_BsrmGetCiabm(uint16_t ciabmGroupIndex)
{
    CHECK_BM_GID_RANGE(ciabmGroupIndex, 0);

    return rNvmeBitmap.CIABM[ciabmGroupIndex];
}

//-----------------------------------------------------------------------------
/**
    @brief Get Command activation bitmap group bitmap value

    @param[in] none

    @return    uint32_t    command activation bitmap group bitmap value
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_BsrmGetCabmGroupBitmap(void)
{
    return rNvmeBsrm.bsrmCabmGbm.b.GBM;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Command read data ready bitmap group bitmap value

    @param[in] none

    @return    uint32_t    command read data ready bitmap group bitmap value
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_BsrmGetRdrbmGroupBitmap(void)
{
    return rNvmeBsrm.bsrmRdrbmGbm.b.GBM;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Command index available bitmap group bitmap value

    @param[in] none

    @return    uint32_t    Command index available bitmap group bitmap value
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_BsrmGetCiabmGroupBitmap(void)
{
    return rNvmeBsrm.bsrmCiabmGbm.b.GBM;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if there is any command activated

    @param[in] none

    @return    bool    True: There is cmd activated
                       False: there is not any cmd activated
**/
//-----------------------------------------------------------------------------
bool HalNvme_BsrmIsAnyCommandActivated(void)
{
    return (rNvmeBsrm.bsrmCabmGbm.b.GBM!=0);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Command activation bitmap value

    @param[in] cabmGroupIndex    Command activation bitmap group index(0-15, the max num of group is 16)

    @return    uint32_t          1.The corresponding group index command activation bitmap value
                                 2.The return value is 0 when cabmGroupIndex equal or over max group num
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_BsrmGetCabm(uint16_t cabmGroupIndex)
{
    CHECK_BM_GID_RANGE(cabmGroupIndex, 0);

    return rNvmeBitmap.CABM0[cabmGroupIndex];
}

//-----------------------------------------------------------------------------
/**
    @brief  Check if Command Active Bitmap is set

    @param[in] ioCmdIndex    Io command index

    @return    bool          True: Corresponding bit in bitmap is set
                             False: Corresponding bit in bitmap is not set or
                                    Io command index is out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_BsrmIsCabmSet(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, FALSE);

    return BA_TESTB_U32_L2M(rNvmeBitmap.CABM0, ioCmdIndex);
}

//-----------------------------------------------------------------------------
/**
    @brief Set Command Active bitmap to start data transfer

    @param[in] ioCmdIndex    Io command index

    @return    Error_t       cEcOutOfRange:Io command index is out of range
                             cEcNoError:Cabm0 set success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmSetCabm0(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    BA_WR1_U32_L2M(rNvmeBitmapW1s.CABM0, ioCmdIndex);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear Command Active Bitmap to deactivate this command data transfer
           If auto cabm clear is not enable and CQ is manually post,firmware need use
           this function to clear CABM after this command complete

    @param[in] ioCmdIndex    Io command index

    @return    Error_t       cEcOutOfRange:Io command index is out of range
                             cEcNoError:Cabm0 clear success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmClrCabm0(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    BA_WR1_U32_L2M(rNvmeBitmapW1c.CABM0, ioCmdIndex);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Read Data Ready Bitmap to indicate data is ready in memory
           When read in Ssd mode,set this bitmap manually to indicate data is ready in buffer,
           after command activate this command, the data transfer will start.

    @param[in] ioCmdIndex    Io command index

    @return    Error_t       cEcOutOfRange:Io command index is out of range
                             cEcNoError:Rdrbm0 set success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmSetRdrbm0(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    BA_WR1_U32_L2M(rNvmeBitmapW1s.RDRBM0, ioCmdIndex);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Clear Read Data Ready Bitmap
            When a read command is in Ssd mode, if abort this command by set ABBM,
            need to clear Rdrbm0 first.

    @param[in] ioCmdIndex    Io command index

    @return    Error_t       cEcOutOfRange:Io command index is out of range
                             cEcNoError:Rdrbm0 clear success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmClrRdrbm0(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    BA_WR1_U32_L2M(rNvmeBitmapW1c.RDRBM0, ioCmdIndex);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get command completion group bitmap value

    @param[in] none

    @return    uint32_t    command completion group bitmap value
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_BsrmGetCcbmGroupBitmap(void)
{
    return rNvmeBsrm.bsrmCcbmGbm.b.GBM;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Command completion bitmap count

    @param[in] none

    @return    uint32_t    command completion bitmap count
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_BsrmGetCcbmCount(void)
{
    return rNvmeBsrm.bsrmCcbmCnt.b.COUNTER;
}

//-----------------------------------------------------------------------------
/**
    @brief Decrease command completion bitmap count
           When HalNvme_BsrmClrCcbm is called to clear the CCBM manually,
           need to call this function to decrease command completion command count

    @param[in] count         CCBM decrease count

    @return    Error_t       cEcOutOfRange:The ccbm decrease count is out of range
                             cEcNoError:ccbm count decrease success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmDecreaseCcbmCount(uint16_t count)
{
    CHECK_BM_COUNT_RANGE(count, cEcOutOfRange);

    rNvmeBsrm.bsrmCcbmCntDec.b.DECNUM = count;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Command completion bitmap value

    @param[in] ccbmGroupIndex    Command activation bitmap group index(0-15, the max num of group is 16)

    @return    uint32_t          1.The corresponding group index command completion bitmap value
                                 2.The return value is 0 when ccbmGroupIndex equal or over max group num
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_BsrmGetCcbm(uint16_t ccbmGroupIndex)
{
    CHECK_BM_GID_RANGE(ccbmGroupIndex, 0);

    return rNvmeBitmap.CCBM[ccbmGroupIndex];
}

//-----------------------------------------------------------------------------
/**
    @brief Clear Command Completion Bitmap
           If auto cabm clear is not enable and CQ is manually post, firmware need
           use this function to clear CCBM after this command complete

    @param[in] ioCmdIndex    Io command index

    @return    Error_t       cEcOutOfRange:Io command index is out of range
                             cEcNoError:Ccbm clear success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmClrCcbm(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    BA_WR1_U32_L2M(rNvmeBitmapW1c.CCBM, ioCmdIndex);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear command data transfer done bitmap

    @param[in] ioCmdIndex    Io command index

    @return    Error_t       cEcOutOfRange:Io command index is out of range
                             cEcNoError:Ccbm clear success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmClrDtdbm(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    BA_WR1_U32_L2M(rNvmeBitmapW1c.DTDBM, ioCmdIndex);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if Command Index Available bimap is set

    @param[in] ioCmdIndex    Io command index

    @return    bool          True: Corresponding bit in bitmap is set
                             False: Corresponding bit in bitmap is not set or
                                    Io command index is out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_BsrmIsCcbmSet(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, FALSE);

    return BA_TESTB_U32_L2M(rNvmeBitmap.CCBM, ioCmdIndex);
}

//-----------------------------------------------------------------------------
/**
    @brief Set Command Index Reservation Bitmap to reserve this command
           In multi-chunk mode, firmware should use this function to reserve this command
           in the first chunk handle.
           CIRBM count will increase 1 in this API function, if this API function is executed successfully.

    @param[in] ioCmdIndex    Io command index

    @return    Error_t       cEcOutOfRange:Io command index is out of range
                             cEcNoError:Cirbm set success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmSetCirbm(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    BA_WR1_U32_L2M(rNvmeBitmapW1s.CIRBM, ioCmdIndex);
    rNvmeBsrm.bsrmCirbmCntInc.b.INCNUM = 1;

    return cEcNoError;
}
//-----------------------------------------------------------------------------
/**
    @brief Set Command Index Reservation Bitmap to reserve this command
           In multi-chunk mode, firmware should use this function to reserve this command
           in the first chunk handle.
           CIRBM count will increase 1 in this API function, if this API function is executed successfully.

    @param[in] ioCmdIndex    Io command index

    @return    Error_t       cEcOutOfRange:Io command index is out of range
                             cEcNoError:Cirbm set success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmResevedSetCirbm(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    // rNvmeBitmapW1s.CIRBM[ioCmdIndex] = BIT(0);
    BA_WR1_U32_L2M(rNvmeBitmapW1s.CIRBM, ioCmdIndex);
    rNvmeBsrm.bsrmCirbmCntInc.b.INCNUM = 1;

    D_PRINTF("SetCirbm %d 0x%8x\n", ioCmdIndex, rNvmeBitmapW1s.CIRBM[(ioCmdIndex>>5)]);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Check if Command Active Mask Bitmap is set

    @param[in] ioCmdIndex    Io command index

    @return    bool          True: Corresponding bit in bitmap is set
                             False: Corresponding bit in bitmap is not set or
                                    Io command index is out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_BsrmIsCabm1MskSet(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, FALSE);

    return BA_TESTB_U32_L2M(rNvmeBitmap.CABM1MSK, ioCmdIndex);
}

//-----------------------------------------------------------------------------
/**
    @brief Check if Command Index Available bimap is set

    @param[in] ioCmdIndex    Io command index

    @return    bool          True: Corresponding bit in bitmap is set
                             False: Corresponding bit in bitmap is not set or
                                    Io command index is out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_BsrmIsCirbmSet(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, FALSE);

    return BA_TESTB_U32_L2M(rNvmeBitmap.CIRBM, ioCmdIndex);
}

//-----------------------------------------------------------------------------
/**
    @brief Clear Command Index Reservation Bitmap
           If CQ is post manually, firmware need use this function to clear CIRBM after
           this command complete
           CIRBM count will decrease 1 in this function if this function could execute success

    @param[in] ioCmdIndex    Io command index

    @return    Error_t       cEcOutOfRange:Io command index is out of range
                             cEcNoError:Cirbm clear success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmClrCirbm(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    BA_WR1_U32_L2M(rNvmeBitmapW1c.CIRBM, ioCmdIndex);
    rNvmeBsrm.bsrmCirbmCntDec.b.DECNUM = 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Abort Bitmap to abort this command by hardware

    @param[in] ioCmdIndex    Io command index

    @return    Error_t       cEcOutOfRange:Io command index is out of range
                             cEcNoError:Abbm set success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmSetAbbm(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    BA_WR1_U32_L2M(rNvmeBitmapW1s.ABBM, ioCmdIndex);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear Abort Bitmap
           When finishing abort a I/O command by set ABBM, use this function to clear
           ABBM and stop aborting

    @param[in] ioCmdIndex    Io command index

    @return    Error_t       cEcOutOfRange:Io command index is out of range
                             cEcNoError:Abbm clear success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_BsrmClrAbbm(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    BA_WR1_U32_L2M(rNvmeBitmapW1c.ABBM, ioCmdIndex);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Bitmap Sram Error status
           When CC.EN is set, it means the host is ready to create queue.In this phase, if
           firmware want to check if host hardware is ready to serve, use this function to
           check bitmap module.

    @param[in] none

    @return    BsrmAccErrSts_t  Bsrm error status
                                0: No error.
                                1: 1-bit error has occurred before.
                                2: 2-bit error has occurred before.
                                3: Both 1-bit and 2-bit errors have occurred before.
**/
//-----------------------------------------------------------------------------
BsrmAccErrSts_t HalNvme_BsrmGetErrorStatus(void)
{
    return (BsrmAccErrSts_t)(rNvmeBsrm.bsrmAccStatus1.b.ERRSTATUS);
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/

