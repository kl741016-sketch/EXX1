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
* @file HalNvmeCreg.h
*
* <HAL API definition for NVMe Controller>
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
#include "SysTypes.h"
#include "ErrorCodes.h"
/***********************************************************************************
* *                                                                                *
* Macros Definitions *                                                             *
* *                                                                                *
***********************************************************************************/
#define INVALID_CAM_INDEX   (0xFFFF)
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
/// @brief NVMe Control Register module internal Sram memory zeroize mode
typedef enum
{
    cRegularZeroize = 0,        ///< hardware writes zero data to the entire SRAM
    cSkipZeroize    = 1,        ///< hardware writes zero data to the entire SRAM, except the following area
                                ///<    NVMe Controller Capabilities (CAP)
                                ///<    NVMe Version (VS)
                                ///<    NVMe Admin Queue Attributes (AQA)
                                ///<    NVMe Admin Submission Queue Base Address (ASQ)
                                ///<    NVMe Admin Completion Queue Base Address (ACQ)
                                ///<    PCIe MSI-X table
                                ///<    Function ID Mapping table
    cNumOfZeroizeMode           ///< Threshold value
} MemoryZeroizeMode_t;

/// @brief NVMe Control Register module function region size mode
typedef enum
{
    cFuncRegionSize64KB      = 0,     ///< Function region size = 16 bits, 64K
    cFuncRegionSize128KB     = 1,     ///< Function region size = 17 bits, 128K
    cFuncRegionSize256KB     = 2,     ///< Function region size = 18 bits, 256K
    cFuncRegionSize512KB     = 3,     ///< Function region size = 19 bits, 512K
    cNumOfRegionSizeType              ///< Threshold value
} FuncRegionSize_t;

/// @brief NVMe Control Register module MSIX table size mode
typedef enum
{
    cUniformSize     = 0,     ///< Use the uniform msix size set by APB register for every function
    cPerFuncSize     = 1,     ///< Use the per-function msix size read from NVMe register table in CREG SRAM
    cNumOfTblSizeMode         ///< Threshold value
} MsixTblSizeMode_t;

/// @brief NVMe Control Register module Error Message
typedef union
{
    uint64_t all;       ///< All 64 bits
    uint32_t dw[2];     ///< Access to each dwords
    struct
    {
        uint32_t VALUE       :32;                   ///<BIT [31:0]  depends on error code
        uint32_t QID         :11;                   ///<BIT [42:32] Queue ID
        uint32_t RSVD43      : 1;                   ///<BIT [43] Reserved
        uint32_t FID         : 6;                   ///<BIT [49:44] Function ID
        uint32_t RSVD_50_55  : 6;                   ///<BIT [55:50] Reserved
        uint32_t ERROR_CODE  : 8;                   ///<BIT [63:56] ErrorCode
    } b;
} CtrlRegErrMsg_t;
COMPILE_ASSERT(sizeof(CtrlRegErrMsg_t) == (8), "The size of CtrlRegErrMsg_t shall be 8");

/// @brief NVMe Control Register module storage mode
typedef enum
{
    cSramRegCombMode  = 0,     ///< SRAM and Register Combination mode.
    cSramMode         = 1,     ///< SRAM mode. All the addresses are mapped to the SRAM
    cNumOfRegMemMode           ///< Threshold value
} CtrlRegMemMode_t;

/// @brief NVMe Control Register module error status
typedef enum
{
    cNoErr   = 0,       ///< No error
    c1BitErr = 1,       ///< 1-bit error has occurred before
    c2BitErr = 2,       ///< 2-bit error has occurred before
    c1Bit2BitErr = 3,   ///< Both 1-bit and 2-bit has occurred before
    cNumOfErrSts        ///< Threshold value
} CtrlRegErrStsMsg_t;

/// @brief NVMe Control Register module CAM type
typedef enum
{
    cQueueCam  = 0,     ///< Queue(SQ/CQ) CAM
    cVectorCam = 1,     ///< Vector CAM
    cNumOfCamTypes
} CamType_t;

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
Error_t HalNvme_CtrlRegConfigureMemoryZeroize(MemoryZeroizeMode_t memZeroizeMode, bool zeroizeStart);

//-----------------------------------------------------------------------------
/**
    @brief Set the Control Register module start restores the NVMe configurations to its internal registers

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CtrlRegContextRestore(void);

//-----------------------------------------------------------------------------
/**
    @brief Set the Control Register module start save the NVMe configurations to its internal registers

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CtrlRegContextSave(void);

//-----------------------------------------------------------------------------
/**
    @brief Set shutdown the AHB slave module

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CtrlRegAhbShutdown(void);

//-----------------------------------------------------------------------------
/**
    @brief Set Throughput Manager NextRound Start.
         Set this bit to process Data Unit Entry in Function Info table for next round arbitration . This bit is cleared automatically after it is set.

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CtrlRegThnxStart(void);

//-----------------------------------------------------------------------------
/**
    @brief Check if zeroize the Control Register module internal SRAM is done

    @param[in]  None

    @return     bool   true  The memory zeroize is done
                       false The memory zeroize is not done
**/
//-----------------------------------------------------------------------------
bool HalNvme_CtrlRegIsMemoryZeroizeDone(void);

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
Error_t HalNvme_CtrlRegGetContextRestoreSaveStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Check if shutdown the AHB slave module is done

    @param[in]  None

    @return     true    The AHB shutdown is done
                false   The AHB shutdown is not done
**/
//-----------------------------------------------------------------------------
bool HalNvme_CtrlRegIsAhbShutdownDone(void);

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
Error_t HalNvme_CtrlRegConfigureFuncRegionSize(FuncRegionSize_t funcRegSize);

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
Error_t HalNvme_CtrlRegConfigureMsixTable(uint32_t ivSize, MsixTblSizeMode_t mode);

//-----------------------------------------------------------------------------
/**
    @brief Get the Control Register Module Error FIFO Count

    @param[in]  None

    @return     The number of error messages available in the error FIFO
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CtrlRegGetErrorFifoCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the Control Register Module Error FIFO message

    @param[in]  None

    @return     The error message from fifo
**/
//-----------------------------------------------------------------------------
CtrlRegErrMsg_t HalNvme_CtrlRegGetErrorFifoMessage(void);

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
Error_t HalNvme_CtrlRegSetQueueAllocteInfo(uint32_t funcId, uint32_t queueNum);

//-----------------------------------------------------------------------------
/**
    @brief Configure the Control Register storage module memory access lock
           When the memory access is locked. Only the CPU is able to access the memory

    @param[in]  enable    true : enable
                          false: disable

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CtrlRegLockMemoryAccess(bool enable);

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
Error_t HalNvme_CtrlRegConfigureMemoryMode(CtrlRegMemMode_t memMode);

//-----------------------------------------------------------------------------
/**
    @brief Get the Control Register module error address which has a parity error
           When any Error Status bit is set in the CREG_ACC_STATUS1 (bits[1:0]), get the error address from this API.
           To capture another error address, the Error Status bits in CREG_ACC_STATUS1 must be cleared

    @param[in]  None

    @return     The Control Register module parity error address
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CtrlRegGetParityErrorAddress(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the Control Register module parity error status
           The error is the previously performed memory read operations error

    @param[in]  None

    @return     The Control Register parity error status
**/
//-----------------------------------------------------------------------------
CtrlRegErrStsMsg_t HalNvme_CtrlRegGetParityErrorStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Clear the Control Register module error status
           The error is the previously performed memory read operations error

    @param[in]  errSts      The specified error status to clear

    @return     Error_t  cEcOutOfRange: Input out of range.
                            cEcNoError:    Configuration success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CtrlRegClearErrorStatus(CtrlRegErrStsMsg_t errSts);

//-----------------------------------------------------------------------------
/**
    @brief Search the specified CAM to allocate an available CAM entry

    @param[in]  camType            The CAM type, Queue(include SQ and CQ) CAM or the vector CAM

    @return     CAM entry:         Allocate success
                INVALID_CAM_INDEX: Allocate failed or input out of range.
**/
//-----------------------------------------------------------------------------
uint16_t HalNvme_CtrlRegCamSearchAlloc(CamType_t camType);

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
uint16_t HalNvme_CtrlRegCamSearchExist(CamType_t camType, uint32_t fid, uint32_t fQid);

#ifdef __cplusplus
}
#endif

