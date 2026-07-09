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
* @file HalFct.h
*
* Pure HAL API definition for Fct HW control.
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
#include "HalFctDump.h"
/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
/// @brief HW Error Codes
// FCT Error Codes
#define FCT_ERC_NAND_STT_FAIL                       4           ///< NAND Status Failure when MID=4(NFID)
#define FCT_ERC_DECODE_FAIL                         4           ///< Decoding Failure when MID=Ch(ECU – Decoder)
#define FCT_ERC_MEMORY_ERROR                        5           ///< Memory Error
#define FCT_ERC_DATA_PATH_ERROR                     6           ///< Data Path Error
#define FCT_ERC_ASYN_ERROR                          7           ///< Asynchronous Error
#define FCT_ERC_ABORT_ERROR                         8           ///< Aborted

//Data Path Error Code Appendix
#define DATA_PATH_ERCA_MEDIA_CRC_ERR                0x4         ///< Media CRC Error
#define DATA_PATH_ERCA_ADMIN_DATA_QUEUE_ERR         0xb         ///< FCT CQ Pack - Admin Data Queue

//Decode Fail Error Code Appendix
#define DECODE_FAIL_ERC_IDEC_ERROR                  0x2         ///< Decode In-Line Decoder Result Fail
#define DECODE_FAIL_ERC_RDEC_ERROR                  0x20        ///< Decode Retry Decoder Result Fail
#define DECODE_FAIL_ERROR                           (DECODE_FAIL_ERC_IDEC_ERROR | DECODE_FAIL_ERC_RDEC_ERROR)

//DSM Error Code Appendix
#define DSM_ASYNC_ERCA_SKIP_DESC_MEM_ERR            4           ///< Skipped Descriptor Memory Error
#define DSM_ASYNC_ERCA_DESC_FETCH_FAIL              7           ///< Descriptor Fetch Error

//ECU Error Code Appendix
#define ECU_ASYNC_ERCA_RAID_SO_AXI_WR_ERR           8           ///< RAID Swap Out – AXI Write Error
#define ECU_ASYNC_ERCA_RAID_SO_PARITY_CRC_ERR       9           ///< RAID Swap Out – RAID Parity CRC Error

//NFID Asynchronous Status Message Code shift and mask
#define NFID_ASYNC_ORIGINAL_STC_SHIFT               0           ///< No shift
#define NFID_ASYNC_ORIGINAL_STC_MASK                0xF         ///< Bit 3:0 = Original Status Code
#define NFID_ASYNC_ORIGINAL_STCA_SHIFT              4           ///< Right shift 4 bits
#define NFID_ASYNC_ORIGINAL_STCA_MASK               0xF         ///< Bit 7:4 = Original Status Code Appendix field

//NFID Error Code Appendix
#define NFID_ASYNC_ERCA_JOB_MEM_ERR                 4           ///< Job Memory Error – DCMD ID

/// @brief HW Nodification Codes
#define FCT_NOTI_CODE_ECU_AU_DEC_STT                0           ///< ECU – AU Decoding Status
#define FCT_NOTI_CODE_ECU_DATA_XFER_DONE            1           ///< ECU – Data Transfer Done
#define FCT_NOTI_CODE_NFID_JOB_EXE_STT              4           ///< NIFD – Job Execution Status
#define FCT_NOTI_CODE_NFID_MS_STT                   6           ///< NFID – Micro Sequence Notification
#define FCT_NOTI_CODE_DSM_SKIP_FIFO                 8           ///< DSM – Skipped FIFO Statistic Notification
#define FCT_NOTI_CODE_DSM_AIM_DEALLOC               9           ///< DSM – AIM Deallocation Notification

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief NAND Flash Controller Interrupt enable

    @param[in]  enable           NAND Flash Interface Interrupt Enable
                                 - TRUE: Enable
                                 - FALSE: Disable

    @return                      None
**/
//-----------------------------------------------------------------------------
void HalFct_FctNandFlashIntEnable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief get NAND Flash Controller Interrupt status

    @param[in]                   none

    @return uint32_t             NAND Flash Interface Interrupt status  0h: no interrupt. 1h: interrupt happened.
**/
//-----------------------------------------------------------------------------
uint32_t HalFct_GetInterruptStatus(void);

//----------------------------------------------------------------------------------
/**
    @brief NAND Flash Controller DSM Interrupt for SoC CPU enable
           (need to confirm whether is intterrupt enable or interrupt threshold)
    @param[in]  dsmTrackIntThr            DSM Track Interrupt Thrshold.
                                          - BIT[11:0] DSM RAW interrupt.

    @return                               none
**/
//----------------------------------------------------------------------------------
void HalFct_DsmTrkIntThr(uint32_t dsmTrackIntThr);

//----------------------------------------------------------------------------------
/**
    @brief get NAND Flash Controller Revision ID

    @param[in]                            none

    @return                               Revision ID
**/
//----------------------------------------------------------------------------------
uint32_t HalFct_GetRevisionId(void);

//----------------------------------------------------------------------------------
/**
    @brief NAND Flash Controller DSM Test Bus Select

    @param[in]  selectBus                 test bus select
                                          - BIT(0):select test bus 0
                                          - BIT(1):select test bus 1
                                          - BIT(2):select test bus 2

    @return                               none
**/
//----------------------------------------------------------------------------------
void HalFct_SelectTestBus(uint32_t selectBus);
//----------------------------------------------------------------------------------
/**
    @brief NAND PHY VDAC PIN TEST SELECT

    @param[in]  selectPin                 test pin select
                                          - BIT(0):select test pin 0
                                          - BIT(1):select test pin 1
                                          - BIT(2):select test pin 2
                                          - BIT(3):select test pin 3

    @return                               none
**/
//----------------------------------------------------------------------------------
void HalFct_SelectTestPin(uint32_t selectPin);

//----------------------------------------------------------------------------------
/**
    @brief FCT Top READ Re-Try Decode Config

    @param[in]  DecType                 READ RE-TRY DECODE CONFIG
                                        - 1 - type 1
                                        - 2 - type 2

    @return                             none
**/
//----------------------------------------------------------------------------------
void HalFct_SetReadRetryDecType(uint32_t decType);

//----------------------------------------------------------------------------------
/**
    @brief FCT Top READ Re-Try Decode Auto EID Generation enable

    @param[in]  enable                 Re-Try Decode Auto EID Generation enable
                                       - TRUE: Enable
                                       - FALSE: Disable

    @return                             none
**/
//----------------------------------------------------------------------------------
void HalFct_ReadRetryDecAutoEidEnable(bool enable);

//----------------------------------------------------------------------------------
/**
    @brief FCT Clocks enable

    @param[in]  enable                 enable the FCT clocks
                                       - TRUE: Enable
                                       - FALSE: Disable

    @return                             none
**/
//----------------------------------------------------------------------------------
void HalFct_ClockEnable(bool enable);

//----------------------------------------------------------------------------------
/**
    @brief FCT Logic reset

    @param[in]  reset                  reset the logic on FCT top level
                                       - TRUE: reset the logic
                                       - FALSE: not reset the logic

    @return                             none
**/
//----------------------------------------------------------------------------------
void HalFct_LogicReset(bool reset);

//----------------------------------------------------------------------------------
/**
    @brief FCT_RAID_SWAP_CNT reset for 1333B0

    @param[in]  reset                   none

    @return                             none
**/
//----------------------------------------------------------------------------------
void HalFct_RaidSwapCntReset(void);

//----------------------------------------------------------------------------------
/**
    @brief Get FCT_RAID_SWAP_CNT Value for 1333B0

    @param[in]  None

    @return     uint32_t              FCT_RAID_SWAP_CNT Value
**/
//----------------------------------------------------------------------------------
uint32_t HalFct_GetRaidSwapCnt(void);

//----------------------------------------------------------------------------------
/**
    @brief FCT AHB Interface Error Enable

    @param[in]  enable                 enable the FCT AHB interface error reporting
                                       - TRUE: Enable
                                       - FALSE: Disable

    @return                             none
**/
//----------------------------------------------------------------------------------
void HalFct_AhbInterfaceErrReportEnable(bool enable);

//----------------------------------------------------------------------------------
/**
    @brief FCT AXI Slave Interface Error Enable

    @param[in]  enable                 FCT AXI Slave Interface Error Report Enable
                                       - TRUE: Enable
                                       - FALSE: Disable

    @return                             none
**/
//----------------------------------------------------------------------------------
void HalFct_AxiSlaveInterfaceErrReportEnable(bool enable);

//----------------------------------------------------------------------------------
/**
    @brief FCT Internal AXI Matrix Reset

    @param[in]  reset                   reset the FCT internal AXI Matrix
                                       - TRUE: reset the FCT internal AXI Matrix
                                       - FALSE: not reset the FCT internal AXI Matrix

    @return                             none
**/
//----------------------------------------------------------------------------------
void HalFct_AxiMatrixReset(bool reset);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the FLC inforamtion.

    @param[in] printf          stand for that the 'printf' function will be input as an input parameter
    @return None.
**/
//-----------------------------------------------------------------------------
void HalFct_DumpInfo(FctPrintf_t printf);
#ifdef __cplusplus
}
#endif
