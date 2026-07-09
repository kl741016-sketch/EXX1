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
/*******************************************************************************//**
*
* @file HalNvmeStsm.c
*
* <NVME STSM API codes>
*
***********************************************************************************/
/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "NvmeSramData.h"
#include "RegNvmeStsm.h"
#include "HalNvmeStsm.h"
#include "SysTypes.h"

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
#define HW_MAX_NVME_AGGRE_NUM (92)
#define HW_MAX_INT_GROUP      (36)

#define CHECK_PCIE_PORT_MODE_RANGE(port)    do\
{                                             \
    if ((port) >= cPortInvalid)               \
    {                                         \
        return cEcOutOfRange;                 \
    }                                         \
} while (FALSE)

/***********************************************************************************
* *                                                                                *
* Private Data Type Definitions *                                                  *
* *                                                                                *
***********************************************************************************/
typedef struct
{
    uint32_t ValidBits;             ///IntVectValid0
    uint32_t intvectv_3126;         ///IntVectValid40
    uint32_t CoalescingDisable;     ///CoalescingDisable0
    uint32_t coalesci_3130;         ///CoalescingDisable40
    uint32_t statManagerIntrAggregatThr[HW_MAX_NVME_AGGRE_NUM];
} SaveNvmeStsmReg_t;
COMPILE_ASSERT(sizeof(SaveNvmeStsmReg_t)==(96 * 4), "sizeof(SaveNvmeStsmReg_t) shall be (96*4) byte size");

///  @brief 0x15015240 : Interrupt Aggregation Threshold for Function n and n+1
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t Counter_lo : 8;         ///<BIT [7:0] Counter_lo
        uint32_t Timer_lo   : 8;         ///<BIT [15:8] Timer_lo
        uint32_t Counter_hi : 8;         ///<BIT [23:16] Counter_hi
        uint32_t Timer_hi   : 8;         ///<BIT [31:24] Timer_hi
    } b;
} IntrAggregatThrForFuncs_t;
COMPILE_ASSERT(sizeof(IntrAggregatThrForFuncs_t)==(1 * 4), "sizeof(IntrAggregatThrForFuncs_t) shall be (1*4) byte size");

/***********************************************************************************
* *                                                                                *
* Private Function Proto-type Definitions *                                        *
* *                                                                                *
***********************************************************************************/
//static void StsmSaveContext(SaveNvmeStsmReg_t *pSaveNvmeInfo, uint32_t maxNumOfFunc);
//static void StsmRestoreContext(SaveNvmeStsmReg_t *pSaveNvmeInfo, uint32_t maxNumOfFunc);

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
    @brief Get STSM error FIFO count

    @param[in]  None

    @return     Fifo count
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_StsmGetErrorFifoCount(void)
{
    return rNvmeStsm.statusOfErrorReportFifo.b.VALIDENTRYCNT;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable auto CCBM clear

    @param[in]  enable  control information
                        0: disable
                        1: enable

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableAutoCcbmClear(bool enable)
{
    rNvmeStsm.controlRegister0.b.AUTOCCBMCLREN = enable ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable auto CABM clear

    @param[in]  enable  control information
                        0: disable
                        1: enable

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableAutoCabmClear(bool enable)
{
    rNvmeStsm.controlRegister0.b.AUTOCABMCLRWRDIS = (!enable) ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable STSM write cache

    @param[in]  enable  control information
                        0: disable
                        1: enable

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableWriteCache(bool enable)
{
    rNvmeStsm.controlRegister0.b.CACHEEN = enable ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure PCIE port

    @param[in]  port        control information
                            1h: Only port 0 is enabled.
                            2h: Only port 1 is enabled.
                            3h: Both port 0 and port 1 are enabled.

    @return     Error code  cEcNoError: No Error
                            cEcOutOfRange: port mode out of range
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_StsmConfigurePciePort(NvmeStsmPciePortMode_t port)
{
    CHECK_PCIE_PORT_MODE_RANGE(port);
    rNvmeStsm.controlRegister0.b.PORTEN = port;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Stsm interrupt vector coalescing

    @param[in]  ivIndex     Interrupt vector
    @param[in]  enable      true: enable interrupt vector coalescing, false: disable interrupt vector coalescing

    @return     Error code  cEcNoError: No Error
                            cEcOutOfRange: ivIndex out of range
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_StsmSetInterruptVectorCoalescing(uint32_t ivIndex, bool enable)
{
    CHECK_IV_RANGE(ivIndex, cEcOutOfRange);
    if (enable)
    {
        if ((ivIndex / 32) < 36)
        {
            BA_CLR_U32_L2M(rNvmeStsm.ivCoalescingDisable, ivIndex);
        }
        else
        {
            BIT_CLR(rNvmeStsm.coalscingDisableBitsOfIntrVectorGroup36.all, BIT(ivIndex % 32));
        }
    }
    else
    {
        if ((ivIndex / 32) < 36)
        {
            BA_SET_U32_L2M(rNvmeStsm.ivCoalescingDisable, ivIndex);
        }
        else
        {
            BIT_SET(rNvmeStsm.coalscingDisableBitsOfIntrVectorGroup36.all, BIT(ivIndex % 32));
        }
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Disable all Stsm interrupt vector coalescing

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmDisAllInterruptVectorCoalescing(void)
{
    volatile uint32_t *pCoal = (volatile uint32_t *)&rNvmeStsm.ivCoalescingDisable[0];
    uint32_t idx;

    for (idx = 0; idx < HW_MAX_INT_GROUP; idx++)
    {
        pCoal[idx] = 0; //srs //0xFFFFFFFF;  
    }

    rNvmeStsm.coalscingDisableBitsOfIntrVectorGroup36.b.COALESCINGDISABLE = 0; //srs //0xF;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Stsm interrupt vector valid.

    @param[in]  ivIndex     Interrupt vector
    @param[in]  valid       true: valid, false: invalid

    @return     Error code  cEcNoError: No Error
                            cEcOutOfRange: ivIndex out of range
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_StsmSetInterruptVectorValid(uint32_t ivIndex, bool valid)
{
    CHECK_IV_RANGE(ivIndex, cEcOutOfRange);

    if (valid)
    {
        if ((ivIndex / 32) < 36)
        {
            BA_SET_U32_L2M(rNvmeStsm.ivValidBits, ivIndex);
        }
        else
        {
            BIT_SET(rNvmeStsm.validBitsOfIntrVectorGroup36.all, BIT(ivIndex % 32));
        }
    }
    else
    {
        if ((ivIndex / 32) < 36)
        {
            BA_CLR_U32_L2M(rNvmeStsm.ivValidBits, ivIndex);
        }
        else
        {
            BIT_CLR(rNvmeStsm.validBitsOfIntrVectorGroup36.all, BIT(ivIndex % 32));
        }
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear all Stsm interrupt vector valid.

    @param[in] none

    @return    none
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmClearAllInterruptVectorValid(void)
{
    volatile uint32_t *pValid = (volatile uint32_t *)&rNvmeStsm.ivValidBits[0];
    uint32_t idx;

    for (idx = 0; idx < HW_MAX_INT_GROUP; idx++)
    {
        pValid[idx] = 0;
    }

    rNvmeStsm.validBitsOfIntrVectorGroup36.b.VALIDBITS = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable command completion bitmap

    @param[in]  enable  control information
                        0: disable
                        1: enable
    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableCcbm(bool enable)
{
    rNvmeStsm.controlRegister0.b.CCBMEN = enable ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable command completion FIFO

    @param[in]  enable  control information
                        0: disable
                        1: enable

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableCcFifo(bool enable)
{
    rNvmeStsm.controlRegister0.b.CCFIFOEN = enable ? 1 : 0;
    rNvmeStsm.controlRegister0.b.CCFIFOEN_FW = enable ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable CQ posting interrupt

    @param[in]  enable  control information
                        0: disable
                        1: enable

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableCqPostingInterrupt(bool enable)
{
    rNvmeStsm.controlRegister0.b.STSM_CQ_INTR_MODE = enable ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable auto CQ full report

    @param[in]  enable  control information
                        0: disable
                        1: enable

    @return None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableCqFullReport(bool enable)
{
    rNvmeStsm.controlRegister0.b.AUTOCQFULLREPORTEN = enable ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    Set Interrupt Coalescing

    @param[in]  fid         function ID
    @param[in]  timeUsec    aggregation time (usec)
    @param[in]  threshold   aggregation thresold (0 based value)

    @return     Error code  cEcNoError: No Error
                            cEcOutOfRange: fid out of range
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_StsmSetIntrAggrThr(uint16_t fid, uint8_t timeUsec, uint8_t threshold)
{
    CHECK_FID_RANGE(fid, cEcOutOfRange);
    volatile IntrAggregatThrForFuncs_t *pIntrAggrThr = (volatile IntrAggregatThrForFuncs_t *)&rNvmeStsm.intrAggrThrForFunction0And1[fid / 2];

    if (fid % 2 == 0)
    {
        pIntrAggrThr->b.Timer_lo = timeUsec;
        pIntrAggrThr->b.Counter_lo = threshold;
    }
    else
    {
        pIntrAggrThr->b.Timer_hi = timeUsec;
        pIntrAggrThr->b.Counter_hi = threshold;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get STSM error message

    @param[in]  None

    @return     NvmeStsmErrorMsg_t  error FIFO message
**/
//-----------------------------------------------------------------------------
NvmeStsmErrorMsg_t HalNvme_StsmGetErrorFifo(void)
{
    NvmeStsmErrorMsg_t errMsg = {0};
    errMsg.dw[1] = rNvmeStsm.readPortOfErrorReportFifo;
    errMsg.dw[0] = rNvmeStsm.readPortOfErrorReportFifo;

    return errMsg;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Save the STSM setting register value

    @param[in]  pSaveNvmeInfo
                maxNumOfAggre

    @return     None
**/
//-----------------------------------------------------------------------------
//void StsmSaveContext(SaveNvmeStsmReg_t *pSaveNvmeInfo, uint32_t maxNumOfAggre)
//{
///*
//    uint32_t count;
//    volatile uint32_t *pDestAggreStart = &rNvmeStsm.intaggre10;
//
//    pSaveNvmeInfo->ValidBits = rNvmeStsm.ValidBits;
//    pSaveNvmeInfo->intvectv_3126 = rNvmeStsm.intvectv_3126.all;
//    pSaveNvmeInfo->CoalescingDisable = rNvmeStsm.CoalescingDisable;
//    pSaveNvmeInfo->coalesci_3130 = rNvmeStsm.coalesci_3130;
//
//    for (count = 0; count < maxNumOfAggre; count++)
//    {
//        pSaveNvmeInfo->statManagerIntrAggregatThr[count] = pDestAggreStart[count];
//    }
//*/
//}

//-----------------------------------------------------------------------------
/**
    @brief Restore the Nvme STSM setting register value

    @param[in]  pSaveNvmeInfo
                maxNumOfAggre

    @return     None
**/
//-----------------------------------------------------------------------------
//void StsmRestoreContext(SaveNvmeStsmReg_t *pSaveNvmeInfo, uint32_t maxNumOfAggre)
//{
///*
//    uint32_t count;
//    volatile uint32_t *pDestAggreStart = &rNvmeStsm.intaggre10.all;
//
//    rNvmeStsm.ValidBits = pSaveNvmeInfo->ValidBits;
//    rNvmeStsm.intvectv_3126.all = pSaveNvmeInfo->intvectv_3126;
//    rNvmeStsm.CoalescingDisable = pSaveNvmeInfo->CoalescingDisable;
//    rNvmeStsm.coalesci_3130 = pSaveNvmeInfo->coalesci_3130;
//
//    for (count = 0; count < maxNumOfAggre; count++)
//    {
//        pDestAggreStart[count] = pSaveNvmeInfo->statManagerIntrAggregatThr[count];
//    }
//
//    rNvmeStsm.ctrlRegister.b.CCFIFOEn = 1;
//    rNvmeStsm.ctrlRegister.b.CacheEn  = 1;       //enable manage cache
//*/
//}
