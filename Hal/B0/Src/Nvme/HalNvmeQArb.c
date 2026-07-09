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
* @file HalNvmeQArb.c
*
* The Nvme Queue Arbiter APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "RegNvmeQarb.h"
#include "MrvlGen.h"
#include "ErrorCodes.h"
#include "HalNvmeQArb.h"
#include "NvmeSramData.h"
#include "RegNvmeCmdf.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
///  @brief Queue Arbiter Arbitration Information
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t QARB_ARB_BST_F1    : 3;         ///<BIT [2:0] Arbitration Burst for Function 1.
        uint32_t R15014034_7_3_RSVD : 5;         ///<BIT [7:3] Reserved.
        uint32_t QARB_LP_WT_F1      : 8;         ///<BIT [15:8] Low Priority Weight for Function 1.
        uint32_t QARB_MP_WT_F1      : 8;         ///<BIT [23:16] Medium Priority Weight for Function 1.
        uint32_t QARB_HP_WT_F1      : 8;         ///<BIT [31:24] High Priority Weight for Function 1.
    } b;
} QueueArbArbInfo_t;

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
    @brief Setup Nvme Queue Arbitration Mechanism

    @param[in]  fid          function identifier
    @param[in]  burst        arbitration burst
    @param[in]  lpw          low priority weight
    @param[in]  mpw          medium priority weight
    @param[in]  hpw          high priority weight

    @return     Error_t      cEcNoError     Queue Arbitration Mechanism successfully setup
                             cEcOutOfRange  Fid value is invalid
                             cEcTimeOut     Queue Arbitration Information set time out
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_QArbSetupQueueArbitrationMechanism(uint16_t fid, uint32_t burst, uint32_t lpw, uint32_t mpw, uint32_t hpw)
{
    QueueArbArbInfo_t queueArbArbInfo = {0};   //Arbiter Arbitration infomation

    CHECK_FID_RANGE(fid, cEcOutOfRange);

    rNvmeQarb.nvmeQarbArbInfoFid.b.FUNCTIONID = fid;

    queueArbArbInfo.b.QARB_ARB_BST_F1 = burst;
    queueArbArbInfo.b.QARB_LP_WT_F1 = lpw;
    queueArbArbInfo.b.QARB_MP_WT_F1 = mpw;
    queueArbArbInfo.b.QARB_HP_WT_F1 = hpw;

    rNvmeQarb.nvmeQarbArbInfo = queueArbArbInfo.all;

    if (Mrvl_WaitValueU32((uint32_t)&rNvmeQarb.nvmeQarbArbInfoDone, 1, 1, 1000*1000) != cEcNoError)
    {
        return cEcTimeOut;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Nvme Queue Arbitration Queue SRAM Initialization

    @param[in]  None

    @return     none
**/
//-----------------------------------------------------------------------------
void HalNvme_QArbQueueSramInit(void)
{
    rNvmeQarb.nvmeQarbQsrmInit.b.INITSTART = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Nvme Queue Arbitration Queue SRAM Initialization done status

    @param[in]  None

    @return     true: init done
                false: init not done
**/
//-----------------------------------------------------------------------------
bool HalNvme_QArbGetQueueInitDoneStatus(void)
{
    return rNvmeQarb.nvmeQarbQsrmInitDone.b.INITDONE;

}

//-----------------------------------------------------------------------------
/**
    @brief Get Queue Arbiter error count when Queue Arbiter error occur.

    @param[in]  none

    @return     Queue Arbiter error count
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_QArbGetErrorCount(void)
{
    return rNvmeQarb.qarbErrFifoCnt.b.COUNTER;
}

//-----------------------------------------------------------------------------
/**
    @brief Retrieve a 64-bit Queue Arbiter error FIFO message

    @param[in]  None

    @return     NvmeQArbErrorMsg_t  nvme Queue Arbiter error message read from register
**/
//-----------------------------------------------------------------------------
NvmeQArbErrorMsg_t HalNvme_QArbGetErrorInfo(void)
{
    uint32_t qarbErrFifoDw1 = rNvmeQarb.qarbErrFifoDw[1];
    uint32_t qarbErrFifoDw0 = rNvmeQarb.qarbErrFifoDw[0];
    return (NvmeQArbErrorMsg_t)MAKE_U64(qarbErrFifoDw1, qarbErrFifoDw0);
}

//-----------------------------------------------------------------------------
/**
    @brief Queue Arbiter Function ID Error Clear
    If QARB encountered a 2-bit QSRAM parity error, it sets the function error
    bitmap to mask the associated function from arbitration. After firmware finishes
    the parity error handling, it sets this register to make the associated function
    enrolled in future arbitration

    @param[in] fid          function identifier

    @return    Error_t      cEcNoError    Function ID Error Clear successfully
                            cEcOutOfRange Fid value is invalid
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_QArbClrFuncIdError(uint16_t fid)
{
    CHECK_FID_RANGE(fid, cEcOutOfRange);

    rNvmeQarb.nvmeQarbFunErrClr.b.FID = fid;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable VF throughput in Qarbiter module

    @param[in] enable  TRUE: enable FALSE: disable

    @return None
**/
//-----------------------------------------------------------------------------
void HalNvme_QArbEnableThruputArb(bool enable)
{
    rNvmeQarb.qarbCfg.b.THRUPUT_ARB_EN = enable;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable the Command Fetcher by enabling the Queue Arbiter

    @param[in]     enable   true : enable the Queue arbiter
                            false: disable the Queue arbiter
    @return     Error_t   cEcNoError: no error
                          cEcError  : timed out
 */
//-----------------------------------------------------------------------------
Error_t HalNvme_QArbEnable(bool enable)
{
    Error_t error = cEcNoError;

    if(enable)
    {
        rNvmeQarb.qarbCfg.b.DISBALE = 0;
    }
    else
    {
        rNvmeQarb.qarbCfg.b.DISBALE = 1;

        //Waiting for QARB_ENG_BSY and CMDF_CTRL_ST register to be 0, timeout 500ms and 5ms
        if (Mrvl_WaitValueU32((uint32_t)&rNvmeQarb.qarbEngStatus, 0, BIT(1), 500000) == cEcNoError)
        {
            error = Mrvl_WaitValueU32((uint32_t)&rNvmeCmdf.cmdfEngStatus, 0, BITS(21,16), 5000);
        }
        else
        {
            error = cEcError;
        }
    }
    return error;
}

