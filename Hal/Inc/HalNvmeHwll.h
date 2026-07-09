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
* @file HalHwll.h
*
* Pure HAL API definition for HWLL(Hardware Link List).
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
#include "RegNvmeHwll.h"
#include "ErrorCodes.h"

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

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

typedef enum
{
    cByteAddressMode = 0,             ///< Byte address mode, All controlled addresses are byte addresses.
    cDwordAddressMode,                ///< DWord address mode, All controlled addresses are Dword addresses.
    cNumofAddressMode
} NvmeHwllAddrMode_t;

typedef enum
{
    cLinkSearchMode1 = 0,             ///< The hardware link list manager searches all entries along the link entry
    cLinkSearchMode2,                 ///< The requester provide specific AU index and Command index as a base for searching the entries along the linklist.
    cNumOfSearchMode
} NvmeHwllLinkSearchMode_t;

/// @brief Nvme Error Message structure for NVMe Hwll
typedef union
{
    uint64_t all;                                     ///< All 64 bits
    uint32_t dw[2];                                   ///< Access to each dwords
    struct
    {
        uint32_t CMD_INDEX     :16;                  ///<BIT [15:0]  Command Index
        uint32_t CUR_LINK_PTR  :7;                   ///<BIT [22:16] Current Link Pointer
        uint32_t RSVD_23_30    :8;                   ///<BIT [30:23] resvd
        uint32_t CI            :1;                   ///<BIT [31] Correction Information
        uint32_t AU_INDEX      :16;                  ///<BIT [47:32] AU index
        uint32_t RSVD_48_55    :8;                   ///<BIT [55:48] resvd
        uint32_t ERROR_CODE    :8;                   ///<BIT [63:56] ErrorCode
    } b;
} NvmeHwllErrorMsg_t;
COMPILE_ASSERT(sizeof(NvmeHwllErrorMsg_t) == (8), "The size of NvmeHwllErrorMsg_t shall be 8");

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief Intialize the Base Address of Hardware Link List primary/secondary memory, and   \n
           Set AU Memory Block Size and the number of AUs which can be stored in the memory.

    @param[in]  addrMode        Buffer Address Mode, this value are defined by NvmeHwllBaseAdrMode_t.
    @param[in]  priMemBaseAddr  Primary memory Address in IDS
    @param[in]  priMemSize      Primary memory size
    @param[in]  extMemBaseAddr  Hardware Linked List external Memory.(unit in Bytes)
    @param[in]  extMemSize      Hardware Link List External Memory Size(unit in Bytes).
    @param[in]  auSize          The AU memory block size for a single link entry(unit in Bytes).

    @return     Error_t         cEcNoError     Configuration successfully
                                cEcOutOfRange  AddrMode is invalid
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllSetMemAddress(NvmeHwllAddrMode_t addrMode, uint32_t priMemBaseAddr, uint32_t priMemSize, uint32_t extMemBaseAddr, uint32_t extMemSize, uint32_t auSize);

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable Firmware Head/Tail Table Initialization Request.

    @param[in]  enable  TRUE:  Send a head/tail pointer initialization request to the hardware link list.
                        FALSE: Disable the request.

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_HwllEnableHTinitRequest(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the Firmware Head/Tail Initialization is completed.

    @param[in]  None

    @return     bool  TRUE:  Head/tail initialization is complete.
                      FALSE: Head/tail initialization is not complete.
**/
//-----------------------------------------------------------------------------
bool HalNvme_HwllIsHTinitDone(void);

//-----------------------------------------------------------------------------
/**
    @brief Intialize the link search mode of Hardware Linklist.

    @param[in]  linkMode        Hardware Link List Link Search Mode, This value are defined byNvmeHwllLinkSearchMode_t.

    @return     Error_t         cEcNoError     Configuration successfully
                                cEcOutOfRange  AddrMode is invalid
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllSelectLinkSearchMode(NvmeHwllLinkSearchMode_t linkMode);

//-----------------------------------------------------------------------------
/**
    @brief Set Hardware Link List AU Memory Block Size and the number of AUs which can be stored in the memory.

    @param[in]  auSize      The AU memory block size for a single link entry(unit in Dwords).
    @param[in]  extMemSize  Hardware Link List External Memory Size(unit in Bytes).

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_HwllSetMemSize(uint32_t auSize, uint32_t extMemSize);

//-----------------------------------------------------------------------------
/**
    @brief Clean Hardware Link List Hardware Command by Command Index.

    @param[in]  cmdIndex  Command index of hardware command.

    @return     Error_t      cEcNoError            Clean Hardware Link List Hardware Command successfully
                             cEcTimeOut            Clean Hardware Link List Hardware Command time out
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllClearHwCommand(uint16_t cmdIndex);

//-----------------------------------------------------------------------------
/**
    @brief Intialize and Setup HWLL Link for Firmware Allocation usage

    @param[in]  slotNum    the nubmer of link list slot entry which will be reserved for Firmware usage

    @return     Error_t    cEcInvalidParameter: slotNum is out of the range
                           cEcNoError: successful
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllConfigSlotEntryNumForFw(uint32_t slotNum);

//-----------------------------------------------------------------------------
/**
    @brief assign an available link list slot entry for Firmware Allocation usage

    @param[in]  None

    @return     uint32    0~127: the index of link list entry
                          0xFFFF: if there is no availabe entry in link list array.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_HwllAssignHwllSlotEntryForFw(void);

//-----------------------------------------------------------------------------
/**
    @brief builder request to Hwll manager by Firmware

    @param[in]  slotIndx    the slot entry accroding to the slotIndx will be used to builder request operations.

    @return     Error_t     cEcNoError: successful
                            cEcError: failed
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllBuilderRequestByFw(uint32_t slotIndx);

//-----------------------------------------------------------------------------
/**
    @brief get buffer address according the link list entry index starting from the address in HWLL_SEC_MEM_BASE_ADDR

    @param[in]  slotIndx    the slot entry index which will be used to acquired the buffer address in memory space.

    @return     uint32_t    the buffer address accroding to the slot entry index
                            U32_MAX: the slot index is out of range.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_HwllAcquireBufferAddr(uint32_t slotIndx);

//-----------------------------------------------------------------------------
/**
    @brief builder write transfer done request to Hwll manager by Firmware

    @param[in]  slotIndx    the slot entry accroding to the slotIndx will be used to builder request operations.
    @param[in]  cmdIndx     the command index within the builder write transfer done request
    @param[in]  auIndx      the AU index within the builder write transfer done request
    @param[in]  zeroAu      flag for enabling/disabling HWLL_ZERO_AU feature of HWLL module,
                            if enabled indicates that the current AU is zero
                            and HW will automatically return zero-filled buffer for this AU.

    @return     Error_t     cEcNoError: successful
                            cEcError: failed
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllBuilderWriteXferDoneRequestByFw(uint32_t cmdIndx, uint32_t auIndx, uint32_t slotIndx, bool zeroAu);

//-----------------------------------------------------------------------------
/**
    @brief Looks up the HWLL HT table entry for command index.

    @param[in]  cmdIndex  Command index

    @return     uint32_t  HWLL HT table entry
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_HwllGetHtTableEntry(uint32_t cmdIndex);

//-----------------------------------------------------------------------------
/**
 *  @brief Get HWLL error count when HWLL error occur.
 *
 *  @return     uint32_t           data manager error count
 */
//-----------------------------------------------------------------------------
uint32_t HalNvme_HwllGetErrorCount(void);

//-----------------------------------------------------------------------------
/**
 *  @brief Get HWLL error info when error occur
 *
 *  @param[out] nvmeHwllErrorMsg NVMe HWLL error messgae information
 *  @return     Error_t          cEcNoError: successful
 *                               cEcInvalidParameter: nvmeHwllErrorMsg is invalid
 */
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllGetErrorInfo(NvmeHwllErrorMsg_t* nvmeHwllErrorMsg);

uint32_t HalNvme_HwllInuseCnt(void);

#ifdef __cplusplus
}
#endif

