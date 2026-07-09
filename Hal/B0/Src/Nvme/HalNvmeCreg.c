//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/*******************************************************************************//**
*
* @file HalNvmeCreg.c
*
* <NVMe Controller Register code>
*
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "HalNvmeCreg.h"
#include "RegNvmeCreg.h"
#include "NvmeSramData.h"
#include "MrvlGen.h"
/***********************************************************************************
* *                                                                                *
* Constant Definitions *                                                           *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Macros Definitions *                                                             *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Private Data Type Definitions *                                                  *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Private Function Proto-type Definitions *                                        *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Data declaration: Private or Public *                                            *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Imported Data Proto-type Without Header Include *                                *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Imported Function Proto-type Without Header Include *                            *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Public Function Definitions *                                                    *
* *                                                                                *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Set Control Register module internal Sram memory zeroize mode and start zeroize

    @param[in]  memZeroizeMode    cRegularZeroize  hardware writes zero data to the entire SRAM
                                  cSkipZeroize     hardware writes zero data to the entire SRAM, except the following area
                                                       NVMe Controller Capabilities (CAP)
                                                       NVMe Version (VS)
                                                       NVMe Admin Queue Attributes (AQA)
                                                       NVMe Admin Submission Queue Base Address (ASQ)
                                                       NVMe Admin Completion Queue Base Address (ACQ)
                                                       PCIe MSI-X table
                                                       Function ID Mapping table
    @param[in]  zeroizeStart      true : start zerorize ; false: not start zerorize

    @return     Error_t           cEcOutOfRange: Input out of range.
                                  cEcNoError: Configuration success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CtrlRegConfigureMemoryZeroize(MemoryZeroizeMode_t memZeroizeMode, bool zeroizeStart)
{
    if(memZeroizeMode > cSkipZeroize)
    {
        return cEcOutOfRange;
    }

    rNvmeCreg.cregCfg.b.ZERORIZEMODE = memZeroizeMode;
    rNvmeCreg.cregCmd.b.ZERORIZESTART = zeroizeStart;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the Control Register module start restores the NVMe configurations to its internal registers

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CtrlRegContextRestore(void)
{
    rNvmeCreg.cregCmd.b.CXTRESTORESTART = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the Control Register module start save the NVMe configurations to its internal registers

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CtrlRegContextSave(void)
{
    rNvmeCreg.cregCmd.b.CXTSAVESTART = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Set shutdown the AHB slave module

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CtrlRegAhbShutdown(void)
{
    rNvmeCreg.cregCmd.b.AHBSHNSTART = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Throughput Manager NextRound Start.
         Set this bit to process Data Unit Entry in Function Info table for next round arbitration . This bit is cleared automatically after it is set.

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CtrlRegThnxStart(void)
{
    rNvmeCreg.cregCmd.b.THNXTRNDSTART = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if zeroize the Control Register module internal SRAM is done

    @param[in]  None

    @return     bool   true  The memory zeroize is done
                       false The memory zeroize is not done
**/
//-----------------------------------------------------------------------------
bool HalNvme_CtrlRegIsMemoryZeroizeDone(void)
{
    return rNvmeCreg.cregEngStatus.b.ZERORIZEDONE;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the status of the Control Register module restore or save the NVMe
           configurations to its internal registers based on the operation

    @param[in]  None

    @return     Error_t  cEcNoError: Context Save/Restore is completed without errors or correctable errors
                            cEcHalNvmeUncorrectableError: Context Save/Restore is completed with uncorrectable errors
                            cEcHalNvmeNotComplete: Context Save/Restore is not completed yet
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CtrlRegGetContextRestoreSaveStatus(void)
{
    Error_t errCode;

    switch (rNvmeCreg.cregEngStatus.b.CXTSTATUS)
    {
        case 1:
        case 3:
            errCode = cEcNoError; //Context Save/Restore is completed without errors or correctable errors
            break;
        case 5:
        case 7:
            errCode = cEcError; //5h or 7h: Context Save/Restore is completed with uncorrectable errors
            break;
        default:
            errCode = cEcInProgress; //Other values: Context Save/Restore is not completed yet
            break;
    }

    return errCode;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if shutdown the AHB slave module is done

    @param[in]  None

    @return     true    The AHB shutdown is done
                false   The AHB shutdown is not done
**/
//-----------------------------------------------------------------------------
bool HalNvme_CtrlRegIsAhbShutdownDone(void)
{
    return rNvmeCreg.cregEngStatus.b.AHBSHNDONE;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the Control Register Module Function Region Size

    @param[in]  funcRegSize     Function region size.
                                0h Function region size = 16 bits, 64K
                                1h Function region size = 17 bits, 128K
                                2h Function region size = 18 bits, 256K
                                3h Function region size = 19 bits, 512K

    @return     Error_t         cEcOutOfRange: input out of range.
                                cEcNoError: Configuration success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CtrlRegConfigureFuncRegionSize(FuncRegionSize_t funcRegSize)
{
    if (funcRegSize > cFuncRegionSize512KB)
    {
        return cEcOutOfRange;
    }

    rNvmeCreg.cregFuncRgnSize.b.SIZE = funcRegSize;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the Control Register Module MSIX table size and mode
           This field indicates the number of IV assigned to each function.
           It is 1's based. The valid range will be 1~1156.
           Firmware needs to follow constraint that Number of Function * MSIX table size <=1156.

    @param[in]  size        The number of IV assigned to each function
                mode        There are two size mode:
                            0: Use the uniform msix size set by APB register for every function
                            1: Use the per-function msix size read from NVMe register table in CREG SRAM

    @return     Error_t  cEcOutOfRange: input out of range.
                            cEcNoError: Configuration success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CtrlRegConfigureMsixTable(uint32_t ivSize, MsixTblSizeMode_t mode)
{
    if (mode > cPerFuncSize)
    {
        return cEcOutOfRange;
    }

    if (ivSize > NUMBER_OF_HW_IV)
    {
        return cEcOutOfRange;
    }

    rNvmeCreg.cregMsixTs.b.SIZE = ivSize;
    rNvmeCreg.cregMsixTs.b.MODE = mode;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the Control Register Module Error FIFO Count

    @param[in]  None

    @return     The number of error messages available in the error FIFO
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CtrlRegGetErrorFifoCount(void)
{
    return rNvmeCreg.cregErrFifoCnt.b.COUNTER;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the Control Register Module Error FIFO message
           1.Use HalNvme_CtrlRegGetErrorFifoCount to get error fifo count(errCnt)
           2.Call this API errCnt times to get all the error messages

    @param[in]  None

    @return     The error message from fifo
**/
//-----------------------------------------------------------------------------
CtrlRegErrMsg_t HalNvme_CtrlRegGetErrorFifoMessage(void)
{
    uint32_t errMsgl, errMsgh;
    errMsgh = rNvmeCreg.cregErrFifoDw[1];
    errMsgl = rNvmeCreg.cregErrFifoDw[0];
    return (CtrlRegErrMsg_t)(MAKE_U64(errMsgh, errMsgl));
}

//-----------------------------------------------------------------------------
/**
    @brief Set the number of queue allocated to the specified function ID
           The maximum value of FTS shall not exceed the maximum number queue supported by current hardware.
           Before programming the CQ/SQ CAM, FW should increase the FTS first.

    @param[in]  funcId      Function ID
                queueNum    The number of queue allocated to the specified function ID

    @return     Error_t  cEcOutOfRange: input value out of range.
                            cEcNoError: Configuration success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CtrlRegSetQueueAllocteInfo(uint32_t funcId, uint32_t queueNum)
{
    CHECK_FID_RANGE(funcId, cEcOutOfRange);
    CHECK_FQID_RANGE(queueNum, cEcOutOfRange);

    volatile CregQal_t* pCregQal = (volatile CregQal_t*)((uint32_t*)&rNvmeCreg.cregQal[funcId].all);
    pCregQal->b.FTS = queueNum;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the Control Register storage module memory access lock
           When the memory access is locked. Only the CPU is able to access the memory

    @param[in]  enable    true : enable
                          false: disable

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CtrlRegLockMemoryAccess(bool enable)
{
    if (enable)
    {
        rNvmeCreg.cregAccCtrl.b.MEMLOCK = 1;
    }
    else
    {
        rNvmeCreg.cregAccCtrl.b.MEMLOCK = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the Control Register module memory address mapping mode
           The Control Register module uses both SRAM and registers to store NVMe configurations and internal status.
           This API controls the address mapping in the Control Register storage module.

    @param[in]  memMode     cSramRegCombMode : SRAM and Register Combination mode
                            cSramMode : SRAM mode. All the addresses are mapped to the SRAM

    @return     Error_t  cEcOutOfRange: Input out of range.
                            cEcNoError:    Configuration success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CtrlRegConfigureMemoryMode(CtrlRegMemMode_t memMode)
{
    if (memMode > cSramMode)
    {
        return cEcOutOfRange;
    }

    rNvmeCreg.cregAccCtrl.b.MEMMODE = memMode;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the Control Register module error address which has a parity error
           When any Error Status bit is set in the CREG_ACC_STATUS1 (bits[1:0]), get the error address from this API.
           To capture another error address, the Error Status bits in CREG_ACC_STATUS1 must be cleared

    @param[in]  None

    @return     The Control Register module error address
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CtrlRegGetParityErrorAddress(void)
{
    return rNvmeCreg.cregAccStatus0Erraddr;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the Control Register module parity error status
           The error is the previously performed memory read operations error

    @param[in]  None

    @return     The Control Register parity error status
**/
//-----------------------------------------------------------------------------
CtrlRegErrStsMsg_t HalNvme_CtrlRegGetParityErrorStatus(void)
{
    return rNvmeCreg.cregAccStatus1.b.ERRSTATUS;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear the Control Register module error status
           The error is the previously performed memory read operations error

    @param[in]  errSts      The specified error status to clear

    @return     Error_t  cEcOutOfRange: Input out of range.
                            cEcNoError:    Configuration success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CtrlRegClearErrorStatus(CtrlRegErrStsMsg_t errSts)
{
    if (errSts > c1Bit2BitErr)
    {
        return cEcOutOfRange;
    }

    rNvmeCreg.cregAccStatus1.b.ERRSTATUS = errSts;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Search the specified CAM to allocate an available CAM entry

    @param[in]  camType            The CAM type, Queue(include SQ and CQ) CAM or the vector CAM

    @return     CAM entry:         Allocate success
                INVALID_CAM_INDEX: Allocate failed or input out of range.
**/
//-----------------------------------------------------------------------------
uint16_t HalNvme_CtrlRegCamSearchAlloc(CamType_t camType)
{
    CregCamSearch_t camSearch;

    if (camType >= cNumOfCamTypes)
    {
        return INVALID_CAM_INDEX;
    }

    camSearch.all = 0;
    camSearch.b.CAMSEL = camType;
    camSearch.b.QIDMSK = 1;
    camSearch.b.FIDMSK = 1;

    rNvmeCreg.cregCamSearch.all = camSearch.all;

    if (Mrvl_WaitValueU32((uint32_t)&rNvmeCreg.cregCamResult.all, BIT(31), BIT(31), 100) == cEcNoError)
    {
        return rNvmeCreg.cregCamResult.b.ADDR;
    }

    return INVALID_CAM_INDEX;
}

//-----------------------------------------------------------------------------
/**
    @brief Search whether the CAM entry is existed based on the function id and function queue id

    @param[in]  camType            The CAM type, Queue(include SQ and CQ) CAM or the vector CAM
                fid                Function id the CAM is based on
                fQid               Function queue id the CAM is based on

    @return     CAM entry:         The entry is existed,search success
                INVALID_CAM_INDEX: The entry is not existed, search failed. Or input out of range.
**/
//-----------------------------------------------------------------------------
uint16_t HalNvme_CtrlRegCamSearchExist(CamType_t camType, uint32_t fid, uint32_t fQid)
{
    CregCamSearch_t camSearch;

    if (camType >= cNumOfCamTypes)
    {
        return INVALID_CAM_INDEX;
    }
    CHECK_FID_RANGE(fid, INVALID_CAM_INDEX);
    CHECK_FQID_RANGE(fQid, INVALID_CAM_INDEX);

    camSearch.all = 0;
    camSearch.b.CAMSEL = camType;
    camSearch.b.VLDBIT = 1;
    camSearch.b.FID = fid;
    camSearch.b.FQID = fQid;

    rNvmeCreg.cregCamSearch.all = camSearch.all;

    if (Mrvl_WaitValueU32((uint32_t)&rNvmeCreg.cregCamResult.all, BIT(31), BIT(31), 5) != cEcNoError)
    {
        if (rNvmeCreg.cregAccStatus1.b.ERRSTATUS != cNoErr)
        {
            rNvmeCreg.cregAccStatus1.b.ERRSTATUS = c1Bit2BitErr; //clear err status
        }

        return INVALID_CAM_INDEX;
    }

    return rNvmeCreg.cregCamResult.b.ADDR;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the mode of starting a new session of VF throughput managemen

    @param[in] mode  0: Use CREG_CMD_ThNxtRndStart to start new throughput management session.
                     1: Use timer to start new throughput management session.

    @return     cEcOutOfRange  : invalid mode value
                cEcNoError:  success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CtrlRegSetThRoundMode(uint8_t mode)
{
    if(mode != 0 && mode != 1)
    {
        return cEcOutOfRange;
    }

    rNvmeCreg.cregCfg.b.THROUNDMODE = mode;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief The time threshold is used by internal timer to start new round of throughput management session, when
          CREG_CMD_ThRoundMode = 1.

    @param[in] time  time value in us

    @return None
**/
//-----------------------------------------------------------------------------
void HalNvme_CtrlRegSetMgrTimer(uint32_t time)
{
    rNvmeCreg.contextManagerTimerValue = time;
}
