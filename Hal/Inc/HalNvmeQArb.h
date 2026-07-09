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
* @file HalNvmeQArb.h
*
* The Nvme Queue Arbiter module APIs header file.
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
/// @brief Error Code 0x00: CREG Queue status SRAM parity error(Queue arbiter Read Queue status table SRAM parity error)
typedef union
{
    uint64_t all;
    struct
    {
        uint32_t RSVD_00_29        :30;   ///<BIT [29:00] Reserved
        uint32_t QT                : 1;   ///<BIT [30] Queue Type
        uint32_t CI                : 1;   ///<BIT [31] Correction InformationS: 0: Correctable 1: Uncorrectable
        uint32_t QID               :11;   ///<BIT [42:32] Function Queue Identifier
        uint32_t RSVD43            : 1;   ///<BIT [43]    Reserved
        uint32_t FID               : 6;   ///<BIT [49:44] Function ID
        uint32_t RSVD_50_55        : 6;   ///<BIT [55:50] Reserved
        uint32_t ERROR_CODE        : 8;   ///<BIT [63:56] ErrorCode
    }b;
}NvmeQArbCregQStsSramParityError_t;
COMPILE_ASSERT(sizeof(NvmeQArbCregQStsSramParityError_t) == (8), "The size of NvmeQArbCregQStsSramParityError_t shall be 8");

/// @brief Error Code 0x01: Queue arbiter SRAM parity error
typedef union
{
    uint64_t all;
    struct
    {
        uint32_t QSRAM_ADDR        : 7;   ///<BIT [06:00] Queue SRAM address
        uint32_t RSVD_07_29        :23;   ///<BIT [29:07] Reserved
        uint32_t QT                : 1;   ///<BIT [30] Queue Type
        uint32_t CI                : 1;   ///<BIT [31] Correction Information: 0: Correctable 1: Uncorrectable
        uint32_t RSVD_32_45        :14;   ///<BIT [45:32] Reserved
        uint32_t FID               : 6;   ///<BIT [51:46] Function ID
        uint32_t RSVD_52_55        : 4;   ///<BIT [55:52] Reserved
        uint32_t ERROR_CODE        : 8;   ///<BIT [63:56] ErrorCode
    }b;
}NvmeQArbSramParityError_t;
COMPILE_ASSERT(sizeof(NvmeQArbSramParityError_t) == (8), "The size of NvmeQArbSramParityError_t shall be 8");

/// @brief Error Code 0x1B: Last Doorbell Time Table Parity Error, only available for 1333 B0
typedef union
{
    uint64_t all;
    struct
    {
        uint32_t DQID              :11;   ///<BIT [10:0] Device(global) Queue Identifier
        uint32_t RSVD_11_29        :19;   ///<BIT [29:11] Reserved
        uint32_t QT                : 1;   ///<BIT [30] Queue Type
        uint32_t CI                : 1;   ///<BIT [31] Correction Information: 0: Uncorrectable 1: Correctable
        uint32_t FQID              :11;   ///<BIT [42:32] Function Queue Identifier
        uint32_t RSVD_43_45        : 3;   ///<BIT [45:43] Reserved
        uint32_t FID               : 6;   ///<BIT [51:46] Functio ID
        uint32_t RSVD_52_55        : 4;   ///<BIT [55:52] Reserved
        uint32_t ERROR_CODE        : 8;   ///<BIT [63:56] ErrorCode
    }b;
}NvmeQArbLastDbTimeTableParityError_t;
COMPILE_ASSERT(sizeof(NvmeQArbLastDbTimeTableParityError_t) == (8), "The size of NvmeQArbLastDbTimeTableParityError_t shall be 8");

/// @brief Nvme Error Message structure for Queue Arbiter
typedef union
{
    uint64_t all;   ///< All 64 bits
    uint32_t dw[2]; ///< Access to each dwords
    NvmeQArbCregQStsSramParityError_t CregQStsSramParityErr;      ///< 0x0: CREG Queue status SRAM parity error
    NvmeQArbSramParityError_t qArbSramParityErr;                  ///< 0x1: Queue arbiter SRAM parity error
} NvmeQArbErrorMsg_t;
COMPILE_ASSERT(sizeof(NvmeQArbErrorMsg_t) == (8), "The size of NvmeQArbErrorMsg_t shall be 8");

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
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
Error_t HalNvme_QArbSetupQueueArbitrationMechanism(uint16_t fid, uint32_t burst, uint32_t lpw, uint32_t mpw, uint32_t hpw);

//-----------------------------------------------------------------------------
/**
    @brief Nvme Queue Arbitration Queue SRAM Initialization

    @param[in]  None

    @return     none
**/
//-----------------------------------------------------------------------------
void HalNvme_QArbQueueSramInit(void);

//-----------------------------------------------------------------------------
/**
    @brief Get Nvme Queue Arbitration Queue SRAM Initialization done status

    @param[in]  None

    @return     true: init done
                false: init not done
**/
//-----------------------------------------------------------------------------
bool HalNvme_QArbGetQueueInitDoneStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Get Queue Arbiter error count when Queue Arbiter error occur.

    @param[in]  none

    @return     Queue Arbiter error count
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_QArbGetErrorCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Retrieve a 64-bit Queue Arbiter error FIFO message

    @param[in]  None

    @return     NvmeQArbErrorMsg_t  nvme Queue Arbiter error message read from register
**/
//-----------------------------------------------------------------------------
NvmeQArbErrorMsg_t HalNvme_QArbGetErrorInfo(void);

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
Error_t HalNvme_QArbClrFuncIdError(uint16_t fid);

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable VF throughput in Qarbiter module

    @param[in] enable  TRUE: enable FALSE: disable

    @return None
**/
//-----------------------------------------------------------------------------
void HalNvme_QArbEnableThruputArb(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable the Command Fetcher by enabling the Queue Arbiter

    @param[in]     enable   true : enable the Queue arbiter
                            false: disable the Queue arbiter
    @return     Error_t   cEcNoError: no error
                          cEcError  : timed out
 */
//-----------------------------------------------------------------------------
Error_t HalNvme_QArbEnable(bool enable);

#ifdef __cplusplus
}
#endif

