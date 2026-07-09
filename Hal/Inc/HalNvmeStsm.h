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
* @file HalNvmeStsm.h
*
* <HAL NVMe I/F spec and NVMe specific HW control header>
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "RegNvmeStsm.h"
#include "HalNvmeError.h"
#include "ErrorCodes.h"

/***********************************************************************************
* *                                                                                *
* Macros Definitions *                                                             *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Constant Definitions *                                                           *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Public Data Type Definitions                                                     *
* *                                                                                *
***********************************************************************************/
/// @brief Error Code 0x04: CREG, STSM - NVMe Config Register / MSI-X Table Parity Error
typedef struct
{
    uint32_t ENTRY_OFFSEST   :16;   ///<BIT [15:00] Table Entry Offset
    uint32_t TID             : 8;   ///<BIT [23:16] Table ID
    uint32_t reserved21      : 7;   ///<BIT [30:24] reserved
    uint32_t CI              : 1;   ///<BIT [31]    Correction Information (0: Uncorrectable, 1: Correctable)
    uint32_t reserved32      :16;   ///<BIT [47:32] reserved
    uint32_t FID             : 8;   ///<BIT [55:48] Functio ID
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeStsmConfigRegParityError_t;
COMPILE_ASSERT(sizeof(NvmeStsmConfigRegParityError_t)==(2 * 4), "sizeof(NvmeStsmConfigRegParityError_t) shall be (2*4) byte size");

/// @brief Error Code 0x05 : CREG - Doorbell on non-exist Queue
typedef struct
{
    uint32_t reserved00      :30;   ///<BIT [29:00] reserved
    uint32_t QT              : 1;   ///<BIT [30]    Queue Type (1=SQ, 0=CQ)
    uint32_t CI              : 1;   ///<BIT [31]    Correction Information (0: Uncorrectable, 1: Correctable)
    uint32_t QID             :16;   ///<BIT [47:32] Queue ID
    uint32_t FID             : 8;   ///<BIT [55:48] Functio ID
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeCregDbOnNonExistQueue_t;
COMPILE_ASSERT(sizeof(NvmeCregDbOnNonExistQueue_t)==(2 * 4), "sizeof(NvmeCregDbOnNonExistQueue_t) shall be (2*4) byte size");

/// @brief Error Code 0x06: CREG - Invalid Doorbell
typedef struct
{
    uint32_t ASYNC_EVENT_TYPE: 4;   ///<BIT [03:00] Async Evnet Type
                                    ///<            4'b0001: Queue size violation
                                    ///<            4'b0010: Pointer violation
                                    ///<            4'b0100: CQ empty violation
                                    ///<            4'b1000: SQ full violation
    uint32_t reserved04      :26;   ///<BIT [29:04] reserved
    uint32_t QT              : 1;   ///<BIT [30]    Queue Type (1=SQ, 0=CQ)
    uint32_t CI              : 1;   ///<BIT [31]    Correction Information (0: Uncorrectable, 1: Correctable)
    uint32_t QID             :16;   ///<BIT [47:32] Queue ID
    uint32_t FID             : 8;   ///<BIT [55:48] Functio ID
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeCregInvalidDoorbell_t;
COMPILE_ASSERT(sizeof(NvmeCregInvalidDoorbell_t)==(2 * 4), "sizeof(NvmeCregInvalidDoorbell_t) shall be (2*4) byte size");


/// @brief Error Code 0x09: STSM - DTDBM Read Parity Error
typedef struct
{
    uint32_t CMD_INDEX       :16;   ///<BIT [15:00] Command Index
    uint32_t reserved16      :16;   ///<BIT [31:16] reserved
    uint32_t reserved32      :24;   ///<BIT [55:32] reserved
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeStsmDtdbmReadParityError_t;
COMPILE_ASSERT(sizeof(NvmeStsmDtdbmReadParityError_t)==(2 * 4), "sizeof(NvmeStsmDtdbmReadParityError_t) shall be (2*4) byte size");

/// @brief Error Code 0x0A: STSM - DTDBM Read-Modify-Write Parity Error
typedef struct
{
    uint32_t CMD_INDEX       : 8;   ///<BIT [07:00] Command Index
    uint32_t reserved8       :24;   ///<BIT [31:08] reserved
    uint32_t reserved32      :24;   ///<BIT [55:32] reserved
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeStsmDtdbmReadModifyWriteParityError_t;
COMPILE_ASSERT(sizeof(NvmeStsmDtdbmReadModifyWriteParityError_t)==(2 * 4), "sizeof(NvmeStsmDtdbmReadModifyWriteParityError_t) shall be (2*4) byte size");

/// @brief Error Code 0x0B: STSM - CCBM Read-Modify-Write Parity Error
typedef struct
{
    uint32_t CMD_INDEX       : 8;   ///<BIT [07:00] Command Index
    uint32_t reserved8       :24;   ///<BIT [31:08] reserved
    uint32_t reserved32      :24;   ///<BIT [55:32] reserved
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeStsmCcbmReadModifyWriteParityError_t;
COMPILE_ASSERT(sizeof(NvmeStsmCcbmReadModifyWriteParityError_t)==(2 * 4), "sizeof(NvmeStsmCcbmReadModifyWriteParityError_t) shall be (2*4) byte size");

/// @brief Error Code 0x0D: STSM - PCIE Transfer Error
typedef struct
{
    uint32_t QID             :11;   ///<BIT [10:00] Queue ID
    uint32_t RSVD_09_15      : 5;   ///<BIT [15:11] reserved
    uint32_t TID             : 8;   ///<BIT [23:16] Table ID
    uint32_t RSVD_24_31      : 8;   ///<BIT [31:24] reserved
    uint32_t QMODE           : 1;   ///<BIT [32]    Ch2 QMode
    uint32_t RSVD_33_47      :15;   ///<BIT [47:33] reserved
    uint32_t FID             : 8;   ///<BIT [55:48] Function ID
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeStsmPcieTransferError_t;
COMPILE_ASSERT(sizeof(NvmeStsmPcieTransferError_t)==(2 * 4), "sizeof(NvmeStsmPcieTransferError_t) shall be (2*4) byte size");

/// @brief Error Code 0x0F: STSM - CABM Read-Modify-Write Parity Error
typedef struct
{
    uint32_t CMD_INDEX       : 8;   ///<BIT [07:00] Command Index
    uint32_t reserved8       :24;   ///<BIT [31:08] reserved
    uint32_t reserved32      :24;   ///<BIT [55:32] reserved
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeStsmCabmReadModifyWriteParityError_t;
COMPILE_ASSERT(sizeof(NvmeStsmCabmReadModifyWriteParityError_t)==(2 * 4), "sizeof(NvmeStsmCabmReadModifyWriteParityError_t) shall be (2*4) byte size");

/// @brief Error Code 0x10: STSM - Aborted Command
typedef struct
{
    uint32_t CMD_INDEX       : 9;   ///<BIT [08:00] Command Index
    uint32_t RSVD_09_31      :23;   ///<BIT [31:09] Reserved
    uint32_t RSVD_32_55      :24;   ///<BIT [55:32] Reserved
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeStsmAbortedCommand_t;
COMPILE_ASSERT(sizeof(NvmeStsmAbortedCommand_t)==(2 * 4), "sizeof(NvmeStsmAbortedCommand_t) shall be (2*4) byte size");

/// @brief Error Code 0x11: STSM - Command SRAM Parity Error
typedef struct
{
    uint32_t CMD_INDEX       : 9;   ///<BIT [08:00] Command Index
    uint32_t RSVD_09_30      :22;   ///<BIT [30:16] reserved
    uint32_t CI              : 1;   ///<BIT [31]    Correction Information (0: Uncorrectable, 1: Correctable)
    uint32_t CSRM_DW_OFFSET  : 6;   ///<BIT [37:32] CSRM DWord Offset
    uint32_t RSVD_38_55      :18;   ///<BIT [55:38] reserved
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeStsmCommandSramParityError_t;
COMPILE_ASSERT(sizeof(NvmeStsmCommandSramParityError_t)==(2 * 4), "sizeof(NvmeStsmCommandSramParityError_t) shall be (2*4) byte size");

/// @brief Error Code 0x12: STSM - Sequence ID Not Valid
typedef struct
{
    uint32_t SEQ_ID_VALID    : 8;   ///<BIT [07:00] Sequence ID Valid
    uint32_t RSVD_08_15      : 8;   ///<BIT [15:08] Reserved
    uint32_t SEQ_QUE_OFFSET  : 8;   ///<BIT [23:16] Sequence Queue Offset
    uint32_t RSVD_24_31      : 8;   ///<BIT [31:24] reserved
    uint32_t PKT_SEQ_NUM     : 4;   ///<BIT [35:32] CSRM DWord Offset
    uint32_t RSVD_36_55      :20;   ///<BIT [55:36] reserved
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeStsmSeqIdNotValid_t;
COMPILE_ASSERT(sizeof(NvmeStsmSeqIdNotValid_t)==(2 * 4), "sizeof(NvmeStsmSeqIdNotValid_t) shall be (2*4) byte size");

/// @brief Error Code 0x13: STSM - Invalid Queue
typedef struct
{
    uint32_t CMD_INDEX      : 9;    ///<BIT [08:00] Command Index
    uint32_t RSVD_09_15     : 7;    ///<BIT [15:09] reserved
    uint32_t MAN_REQ_ID     : 5;    ///<BIT [20:16] Manual Request ID
    uint32_t RSVD_21_23     : 3;    ///<BIT [23:21] reserved
    uint32_t CQ_ENTRY_SQ    : 5;    ///<BIT [28:24] Submission Queue ID written to Completion Queue
    uint32_t RSVD_29_30     : 2;    ///<BIT [30:29] reserved
    uint32_t MAN_REQ_FLAG   : 1;    ///<BIT [31]    Manual Request Flag
    uint32_t QSTATUS        : 1;    ///<BIT [32]    Queue Status (1: not created, 0:has error)
    uint32_t RSVD_33_54     :22;    ///<BIT [54:33] reserved
    uint32_t QT             : 1;    ///<BIT [55]    Queue Type (1=SQ, 0=CQ)
    uint32_t ERROR_CODE     : 8;    ///<BIT [63:56] ErrorCode
} NvmeStsmInvalidQueue_t;
COMPILE_ASSERT(sizeof(NvmeStsmInvalidQueue_t)==(2 * 4), "sizeof(NvmeStsmInvalidQueue_t) shall be (2*4) byte size");

/// @brief Error Code 0x14: STSM - CQ Full
typedef struct
{
    uint32_t MAN_REQ_ID      : 5;   ///<BIT [04:00] Manual Request ID
    uint32_t RSVD_05_07      : 3;   ///<BIT [07:05] reserved
    uint32_t PAIR_CQ_ID      : 5;   ///<BIT [12:08] Lower 5 bits of the Completion Queue
    uint32_t RSVD_13_30      :18;   ///<BIT [30:13] reserved
    uint32_t MAN_REQ_FLAG    : 1;   ///<BIT [31]    Manual Request Flag
    uint32_t RSVD_32_55      :24;   ///<BIT [32:55] reserved
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeStsmCqFull_t;
COMPILE_ASSERT(sizeof(NvmeStsmCqFull_t)==(2 * 4), "sizeof(NvmeStsmCqFull_t) shall be (2*4) byte size");

/// @brief Error Code 0x15: STSM - PRP Not Ready
typedef struct
{
    uint32_t MAN_REQ_ID      : 5;   ///<BIT [04:00] Manual Request ID
    uint32_t RSVD_05_07      : 3;   ///<BIT [07:05] reserved
    uint32_t PAIR_CQ_ID      : 5;   ///<BIT [12:08] Lower 5 bits of the Completion Queue
    uint32_t RSVD_13_31      :19;   ///<BIT [31:13] reserved
    uint32_t RSVD_32_55      :24;   ///<BIT [32:55] reserved
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeStsmPrpNotReady_t;
COMPILE_ASSERT(sizeof(NvmeStsmPrpNotReady_t)==(2 * 4), "sizeof(NvmeStsmPrpNotReady_t) shall be (2*4) byte size");

/// @brief Error Code 0x16: STSM - PCIE Write Error
typedef struct
{
    uint32_t CMD_INDEX    :10;   ///<BIT [09:00] Command Index
    uint32_t RSVD_10_15   : 6;   ///<BIT [15:10] Reserved
    uint32_t MAN_REQ_ID   : 5;   ///<BIT [20:16] Manual Request ID
    uint32_t RSVD_21_30   :10;   ///<BIT [30:21] reserved
    uint32_t MAN_REQ_FLAG : 1;   ///<BIT [31]    Manual Request Flag
    uint32_t RSVD_32_55   :24;   ///<BIT [55:32] reserved
    uint32_t ERROR_CODE   : 8;   ///<BIT [63:56] ErrorCode
} NvmeStsmPcieWriteError_t;
COMPILE_ASSERT(sizeof(NvmeStsmPcieWriteError_t)==(2 * 4), "sizeof(NvmeStsmPcieWriteError_t) shall be (2*4) byte size");

/// @brief Error Code 0x17: STSM - PCIE Write Interrupt Error, only available for 1333 B0
typedef struct
{
    uint32_t MSG_VECTOR_ID          :11;   ///<BIT[10:00] Message Vector Id
    uint32_t RSVD_11_15             : 5;   ///<BIT[15:11] Reserved
    uint32_t HOST_PF_ID             : 6;   ///<BIT[21:16] Host Physical Function Id
    uint32_t RSVD_22_23             : 2;   ///<BIT[23:22] Reserved
    uint32_t HOST_VF_ID             : 5;   ///<BIT[28:24] Host Virtual Function Id
    uint32_t HOST_VF_VLD_BIT        : 1;   ///<BIT[29]    Host Virtual Valid Bit
    uint32_t RSVD_30_31             : 2;   ///<BIT[31:30] Reserved
    uint32_t PKT_WR_DONE_SEQ_NUM    : 8;   ///<BIT[39:32] Packet Write Done Sequence Number
    uint32_t PKT_WR_ERROR_STS       : 4;   ///<BIT[43:40] Packet Write Error Status
    uint32_t RSVD_44_55             :12;   ///<BIT[55:44] Reserved
    uint32_t ERROR_CODE             : 8;   ///<BIT[63:56] Error Code
} NvmeStsmPcieWriteIntrError_t;
COMPILE_ASSERT(sizeof(NvmeStsmPcieWriteIntrError_t)==(2 * 4), "sizeof(NvmeStsmPcieWriteIntrError_t) shall be (2*4) byte size");

/// @brief Nvme Error Message structure for Status Manager
typedef union
{
    uint64_t all;   ///< All 64 bits
    uint32_t dw[2]; ///< Access to each dwords
    struct
    {
        uint32_t CMD_INDEX    :16;   ///<BIT [15:00] Command Index
        uint32_t MAN_REQ_ID   : 5;   ///<BIT [20:16] Manual Request ID
        uint32_t reserved21   :10;   ///<BIT [21:30] reserved
        uint32_t MAN_REQ_FLAG : 1;   ///<BIT [31]    Manual Request Flag
        uint32_t QSTATUS      : 1;   ///<BIT [32]    Queue Status (1: not created, 0:has error)
        uint32_t reserved     :22;   ///<BIT [54:33] reserved
        uint32_t QT           : 1;   ///<BIT [55]    Queue Type (1=SQ, 0=CQ)
        uint32_t ERROR_CODE   : 8;   ///<BIT [63:56] ErrorCode
    } b;

    NvmeStsmConfigRegParityError_t cfgParity;                 ///< 0x04: CREG, STSM - NVMe Config Register / MSI-X Table Parity Error
    NvmeStsmDtdbmReadParityError_t dtdbmParity;               ///< 0x09: STSM - DTDBM Read Parity Error
    NvmeStsmDtdbmReadModifyWriteParityError_t dtdbmRmwParity; ///< 0x0A: STSM - DTDBM Read-Modify-Write Parity Error
    NvmeStsmCcbmReadModifyWriteParityError_t ccbmRmwParity;   ///< 0x0B: STSM - CCBM Read-Modify-Write Parity Error
    NvmeStsmPcieTransferError_t pcieTransferError;            ///< 0x0D: STSM - PCIE Transfer Error
    NvmeStsmCabmReadModifyWriteParityError_t cabmRmwParity;   ///< 0x0F: STSM - CABM Read-Modify-Write Parity Error
    NvmeStsmAbortedCommand_t abortedCommand;                  ///< 0x10: STSM - Aborted Command
    NvmeStsmCommandSramParityError_t commandSramParity;       ///< 0x11: STSM - Command SRAM Parity Error
    NvmeStsmSeqIdNotValid_t seqIdNotValid;                    ///< 0x12: STSM - Sequence ID Not Valid
    NvmeStsmInvalidQueue_t invalidQueue;                      ///< 0x13: STSM - Invalid Queue
    NvmeStsmCqFull_t cqFull;                                  ///< 0x14: STSM - CQ Full
    NvmeStsmPrpNotReady_t prpNotReady;                        ///< 0x15: STSM - PRP Not Ready
    NvmeStsmPcieWriteError_t pcieWriteError;                  ///< 0x16: STSM - PCIE Write Error
    NvmeStsmPcieWriteIntrError_t pcieWriteIntr;                ///< 0x17 STSM - Pcie Write Interrupt Error, only available for 1333 B0
} NvmeStsmErrorMsg_t;
COMPILE_ASSERT(sizeof(NvmeStsmErrorMsg_t)==(2 * 4), "sizeof(NvmeStsmErrorMsg_t) shall be (2*4) byte size");

/// @brief NVMe STSM PCIe Port Mode
typedef enum
{
    cPort0Enable  = 1,      ///1h: Only port 0 is enabled.
    cPort1Enable  = 2,      ///2h: Only port 1 is enabled.
    cPort01Enable = 3,      ///3h: Both port 0 and port 1 are enabled.
    cPortInvalid
} NvmeStsmPciePortMode_t;

/***********************************************************************************
* *                                                                                *
* Exported variable reference                                                      *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Get STSM error FIFO count

    @param[in]  None

    @return     Fifo count
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_StsmGetErrorFifoCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable auto CCBM clear

    @param[in]  enable  control information
                        0: disable
                        1: enable

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableAutoCcbmClear(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable auto CABM clear

    @param[in]  enable  control information
                        0: disable
                        1: enable

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableAutoCabmClear(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable STSM write cache

    @param[in]  enable  control information
                        0: disable
                        1: enable

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableWriteCache(bool enable);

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
Error_t HalNvme_StsmConfigurePciePort(NvmeStsmPciePortMode_t port);

//-----------------------------------------------------------------------------
/**
    @brief Set Stsm interrupt vector coalescing

    @param[in]  ivIndex     Interrupt vector
    @param[in]  enable      true: enable interrupt vector coalescing, false: disable interrupt vector coalescing

    @return     Error code  cEcNoError: No Error
                            cEcOutOfRange: ivIndex out of range
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_StsmSetInterruptVectorCoalescing(uint32_t ivIndex, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Disable all Stsm interrupt vector coalescing

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmDisAllInterruptVectorCoalescing(void);

//-----------------------------------------------------------------------------
/**
    @brief Set Stsm interrupt vector valid.

    @param[in]  ivIndex     Interrupt vector
    @param[in]  valid       true: valid, false: invalid

    @return     Error code  cEcNoError: No Error
                            cEcOutOfRange: ivIndex out of range
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_StsmSetInterruptVectorValid(uint32_t ivIndex, bool valid);

//-----------------------------------------------------------------------------
/**
    @brief Clear all Stsm interrupt vector valid.

    @param[in] none

    @return    none
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmClearAllInterruptVectorValid(void);

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable command completion bitmap

    @param[in]  enable  control information
                        0: disable
                        1: enable
    @return None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableCcbm(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable command completion FIFO

    @param[in]  enable  control information
                        0: disable
                        1: enable

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableCcFifo(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable CQ posting interrupt

    @param[in]  enable  control information
                        0: disable
                        1: enable

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableCqPostingInterrupt(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Configure Enable/Disable auto CQ full report

    @param[in]  enable  control information
                        0: disable
                        1: enable

    @return None
**/
//-----------------------------------------------------------------------------
void HalNvme_StsmEnableCqFullReport(bool enable);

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
Error_t HalNvme_StsmSetIntrAggrThr(uint16_t fid, uint8_t timeUsec, uint8_t threshold);

//-----------------------------------------------------------------------------
/**
    @brief Get STSM error message

    @param[in]  None

    @return     NvmeStsmErrorMsg_t  error FIFO message
**/
//-----------------------------------------------------------------------------
NvmeStsmErrorMsg_t HalNvme_StsmGetErrorFifo(void);

#ifdef __cplusplus
}
#endif
