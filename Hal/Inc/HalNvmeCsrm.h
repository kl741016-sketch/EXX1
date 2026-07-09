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
/*******************************************************************************//**
*
* @file HalNvmeCsrm.h
*
* <HAL API definition for NVMe Command SRAM>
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
#include "RegNvmeCsrm.h"
#include "ErrorCodes.h"
#include "NvmeSramData.h"
#include "HalNvmeDatm.h"
#include "HalNvmeCmdf.h"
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
/// @brief NVMe CSRM Zeroize Start Mode
typedef enum
{
    cHwCmdSram = BIT(0),      ///Hardware Command SRAM
    cFwCmdSram = BIT(1),      ///Firmware Command SRAM
    cFifo      = BIT(2),      ///FIFO
    cSramTypeNum
} CsrmMemoryType_t;

/// @brief NVMe Command SRAM Arbitration Mode
//         Arbitration mode0, the priority from high to low is
//         1. CPU APB
//         2. CPU AHB
//         3. Command Fetcher
//         4. Status Manager
//         5. Data Manager - PRP Setup Engine
//         6. Data Manager - PRP Fetcher Engine
//         7. Data Manager - Read Engine
//         8. Data Manager - Write Engine
//         9. Hardware Link List
//         Arbitration mode1, the priority from high to low is
//         1. CPU APB
//         2. CPU AHB
//         3. Status Manager
//         4. Data Manager - Read Engine
//         5. Data Manager - PRP Setup Engine
//         6. Data Manager - PRP Fetcher Engine
//         7. Data Manager - Write Engine
//         8. Hardware Link List
//         9. Command Fetcher
typedef enum
{
    cCsrmArbMode0 = 0,      ///Command SRAM Arbitration Mode0
    cCsrmArbMode1 = 1,      ///Command SRAM Arbitration Mode1
    cCsrmArbModeNum
} CsrmArbMode_t;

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
    @brief Get hardware admin command SRAM entry according to admin command index

    @param[in]  adminCmdIndex     an associated command index

    @return     NvmeHwAdmCmd_t*   the physical location pointer of the entry in the memory.
                                 NULL:adminCmdIndex is out of range. Fw need to check the adminCmdIndex.
**/
//-----------------------------------------------------------------------------
volatile NvmeHwAdmCmd_t* HalNvme_CsrmGetHwAdminCmdEntry(uint16_t adminCmdIndex);

//-----------------------------------------------------------------------------
/**
    @brief Get hardware I/O command SRAM entry according to I/O command index

    @param[in]  adminCmdIndex     an associated command index

    @return     NvmeHwIoCmd_t*    the physical location pointer of the entry in the memory.
                                  NULL:ioCmdIndex is out of range. Fw need to check the ioCmdIndex.
**/
//-----------------------------------------------------------------------------
volatile NvmeHwIoCmd_t* HalNvme_CsrmGetHwIoCmdEntry(uint16_t ioCmdIndex);

//-----------------------------------------------------------------------------
/**
    @brief Get Sram Rca Fifo Count

    @param[in]  none

    @return     uint16_t          Rca Fifo Count
 */
//-----------------------------------------------------------------------------
uint16_t HalNvme_CsrmGetRcaFifoCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Get Sram Wca Fifo Count

    @param[in]  none

    @return     uint16_t          Wca Fifo Count
 */
//-----------------------------------------------------------------------------
uint16_t HalNvme_CsrmGetWcaFifoCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Set the Read Command In-Order Activation FIFO with IO index to active Command

    @param[in]  ioCmdIndex     IO command index

    @return     Error_t        cEcNoError: successful active the io command.
                               cEcOutOfRange: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CsrmActivateReadCmdInOrder(uint32_t ioCmdIndex);

//-----------------------------------------------------------------------------
/**
    @brief Set the Write Command In-Order Activation FIFO with IO index to active Command

    @param[in]  ioCmdIndex     IO command index

    @return     Error_t        cEcNoError: successful active the io command.
                               cEcOutOfRange: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CsrmActivateWriteCmdInOrder(uint32_t ioCmdIndex);

//-----------------------------------------------------------------------------
/**
    @brief Set the Command deactivation FIFO with IO index to deactivate Command

    @param[in]  ioCmdIndex     command index

    @return     Error_t        cEcNoError: successful active the io command.
                               cEcOutOfRange: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CsrmDeactivateCmd(uint32_t cmdIndex);

//-----------------------------------------------------------------------------
/**
    @brief Check Read Command In-Order Activation FIFO full status

    @param[in]  None

    @return     bool              true: full
                                  false: not full
**/
//-----------------------------------------------------------------------------
bool HalNvme_CsrmIsRcaFifoFull(void);

//-----------------------------------------------------------------------------
/**
    @brief Check Write Command In-Order Activation FIFO full status

    @param[in]  None

    @return     bool              true: full
                                  false: not full
**/
//-----------------------------------------------------------------------------
bool HalNvme_CsrmIsWcaFifoFull(void);

//-----------------------------------------------------------------------------
/**
    @brief Check Command deactivation FIFO full status

    @param[in]  None

    @return     bool              true: full
                                  false: not full
**/
//-----------------------------------------------------------------------------
bool HalNvme_CsrmIsCdaFifoFull(void);

//-----------------------------------------------------------------------------
/**
    @brief Pop the manual request done index from MRD FIFO

    @param[in]  None

    @return     uint32_t          The manual request done command index
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmPopCmdIndexFromMrdFifo(void);

//-----------------------------------------------------------------------------
/**
    @brief Pop the Command Completion index from CC FIFO.

    @param[in]  None

    @return     uint32_t          The command completion command index
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmPopCmdIndexFromCcFifo(void);

//-----------------------------------------------------------------------------
/**
    @brief Pop the Data Transfer Done index from DTD FIFO.

    @param[in]  None

    @return     uint32_t          The data transfer done command index
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmPopCmdIndexFromDtdFifo(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the manual request done FIFO count

    @param[in]  None

    @return     uint32_t          MRD FIFO count

**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmGetMrdFifoCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the command completion FIFO count

    @param[in]  None

    @return     uint32_t          the command completion FIFO count
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmGetCcFifoCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the data transfer done FIFO count

    @param[in]  None

    @return     uint32_t          the data transfer done FIFO count
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmGetDtdFifoCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Check the manual request done FIFO empty status

    @param[in]  None

    @return     bool              true: empty
                                  false: not empty
**/
//-----------------------------------------------------------------------------
bool HalNvme_CsrmIsMrdFifoEmpty(void);

//-----------------------------------------------------------------------------
/**
    @brief Check the CC FIFO empty status

    @param[in]  None

    @return     bool              true: empty
                                  false: not empty
**/
//-----------------------------------------------------------------------------
bool HalNvme_CsrmIsCcFifoEmpty(void);

//-----------------------------------------------------------------------------
/**
    @brief Check the DTD FIFO empty status

    @param[in]  None

    @return     bool              true: empty
                                  false: not empty
**/
//-----------------------------------------------------------------------------
bool HalNvme_CsrmIsDtdFifoEmpty(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the number of entry in the MR SRAM FIFO
           FW must manually post the CQ entry to the host if it's an admin command
           or Error or abort occurs during the command processing
           or Cmd's Manual CQ Posting is enabled.
           Call this API to get the number of manual request commands currently in use

    @param[in]  None

    @return     uint32_t          the number of entry in the MR SRAM FIFO
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmGetMrFifoCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the number of entry available in the MR SRAM FIFO
           FW must manually post the CQ entry to the host if it's an admin command
           or Error or abort occurs during the command processing
           or Cmd's Manual CQ Posting is enabled.
           Call this API to get the number of available manual request entries that can use to make manual request

    @param[in]  None

    @return     uint32_t          the number of entry available in the MR SRAM FIFO
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmGetAvailableMrFifoCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the number of valid admin command entries that can provide command information to FW in the FW Admin Command SRAM FIFO

    @param[in]  None

    @return     uint32_t          the number of valid admin command entries in the FW Admin Command SRAM FIFO
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmGetAdminFifoCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the number of valid IO command entries that can provide command information to FW in the FW IO Command SRAM FIFO

    @param[in]  None

    @return     uint32_t          the number of valid IO command entries in the FW IO Command SRAM FIFO
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmGetIoFifoCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the command Identifier of the HW IO CMD Entry

    @param[in]  cmdIndex       the command index of the HW IO CMD Entry

    @return     uint32_t       the command identifier according to the HW IO CMD Entry
                               0xFFFFFFFF: cmdIndex is out of range, FW shall check the input cmdIndex.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmGetIoCmdCid(uint32_t cmdIndex);

//-----------------------------------------------------------------------------
/**
    @brief Get the namespace Identifier of the HW IO CMD Entry
           This field specifies the namespace that this command applies to (the least significant 4 bit
           of the NSID from the host command). If the namespace is not used for the command, this field
           is zero. If the command is applied to all namespace, this field is 0xF.

    @param[in]  cmdIndex       the command index of the HW IO CMD Entry

    @return     uint32_t       the namespace identifier according to the HW IO CMD Entry
                               0xFFFFFFFF: cmdIndex is out of range, FW shall check the input cmdIndex.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmGetIoCmdNsid(uint32_t cmdIndex);

//-----------------------------------------------------------------------------
/**
    @brief  fill out an outstanding Admin command from FM Admin CMD FIFO and restruct the buffer to Fwia cmd structure
            DW0 in FW_ACMD FIFO entry is reordered as the last DW (which is DW16) in FW_ACMD_Buf entry
            DW1 – 16 in FW_ACMD FIFO entry is reordered as DW0 – 15 in FW_ACMD_Buf entry  and the content is not changed

    @param[in]  pFwIoCmd       pointer of the base address to store FW Admin command

    @return     Error_t        cEcNoError: successful pop admin commandn from admin FW FIFO
                               cEcInvalidParameter: pFwAdminCmd is NULL.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CsrmPopAdminCmdFromFwFifo(uint32_t* pFwAdminCmd);

//-----------------------------------------------------------------------------
/**
    @brief  fill out an outstanding I/O command from FW I/O CMD FIFO and restruct the buffer to Fwia cmd structure
            For 5DWs mode and mixed mode, DW0 in FW_IO_CMD FIFO entry is reordered as the last DW of retrieved buffer pFwIoCmd
            For NVMe original command format (17DWs), not reorder the sequence.

    @param[in]  pFwIoCmd        pointer of the base address to store FW I/O command
    @param[in]  dwCnt           Dw count of the  FW I/O command

    @return     Error_t        cEcNoError: successful pop io commandn from io FW FIFO
                               cEcInvalidParameter: pFwAdminCmd or cmdFmtMode is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CsrmPopIoCmdFromFwFifo(uint32_t* pFwIoCmd, uint32_t dwCnt);

//-----------------------------------------------------------------------------
/**
    @brief Start zeroize the specified command sram memory.

    @param[in]  memType        The specified memory id(use '|' connect multiple memTypes)

    @return     Error_t        cEcNoError: successful zeroize.
                               cEcInvalidParameter: memType is a invalid value.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CsrmZeroizeMemory(CsrmMemoryType_t memType);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the zeroize progress of the secified command sram memory is done.

    @param[in]  memType     The secified sram memory

    @return     bool        The Zeroize result, the value includes:
                            TRUE:  the zeroize is done,
                            FALSE: not done or memType is out of range.
**/
//-----------------------------------------------------------------------------
bool HalNvme_CsrmIsMemoryZeroized(CsrmMemoryType_t memType);

//-----------------------------------------------------------------------------
/**
    @brief Configure the Command SRAM memory access arbiter for the Hardware Command SRAM

    @param[in]  mode   Command SRAM Arbitration Mode.
                       mode = 0, the priority from high to low is
                               1. CPU APB
                               2. CPU AHB
                               3. Command Fetcher
                               4. Status Manager
                               5. Data Manager - PRP Setup Engine
                               6. Data Manager - PRP Fetcher Engine
                               7. Data Manager - Read Engine
                               8. Data Manager - Write Engine
                               9. Hardware Link List
                       mode = 1, the priority from high to low is
                               1. CPU APB
                               2. CPU AHB
                               3. Status Manager
                               4. Data Manager - Read Engine

                               5. Data Manager - PRP Setup Engine
                               6. Data Manager - PRP Fetcher Engine
                               7. Data Manager - Write Engine
                               8. Hardware Link List
                               9. Command Fetcher

    @return     Error_t        cEcNoError: successful configure the mode.
                               cEcInvalidParameter: mode is a invalid value. FW need to check the mode.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CsrmConfigureArbitrationMode(CsrmArbMode_t mode);

//-----------------------------------------------------------------------------
/**
    @brief Get Current I/O command type
    Before set ABBM to abort command, you need to check the current command type first.
    Accroding to command type, you need to do:
    For command is large command, you need to wait both prp1 and prp2 fetched.
    For small command, you only need to wait prp1 fetched1.
    For extra small command, nothing need to do.

    @param[in]  ioCmdIndex            Io command index

    @return     NvmeCommandType_t     Nvme Command Type.
                                      cNvmeCommandTypeNum: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
NvmeCommandType_t HalNvme_CsrmGetCurrentCommandType(uint16_t ioCmdIndex);

//-----------------------------------------------------------------------------
/**
    @brief Get Current I/O command Function queue id

    @param[in]  ioCmdIndex       Io command index

    @return     uint16_t         the Function queue Id according to the ioCmdIndex.
                                 U16_MAX: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
uint16_t HalNvme_CsrmGetCurrentCommandFqid(uint16_t ioCmdIndex);

//-----------------------------------------------------------------------------
/**
    @brief Get Current I/O command function id

    @param[in]  ioCmdIndex       Io command index

    @return     uint16_t         the function Id according to the ioCmdIndex.
                                 U16_MAX: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
uint16_t HalNvme_CsrmGetCurrentCommandFid(uint16_t ioCmdIndex);

//-----------------------------------------------------------------------------
/**
    @brief Get Current I/O command port id

    @param[in]  ioCmdIndex       Io command index

    @return     uint16_t         the function Id according to the ioCmdIndex.
                                 U16_MAX: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
uint16_t HalNvme_CsrmGetCurrentCommandPid(uint16_t ioCmdIndex);

//-----------------------------------------------------------------------------
/**
    @brief Get Current I/O command Expected ILBRT

    @param[in]  ioCmdIndex       Io command index

    @return     uint16_t         the Expected ILBRT according to the ioCmdIndex.
                                 U16_MAX: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmGetCurrentCommandIlbrt(uint16_t ioCmdIndex);

//-----------------------------------------------------------------------------
/**
    @brief Get the specified HW  IO command DWORD of the specified IO command

    @param[in]  ioCmdIndex       IO command index
    @param[in]  dwIndex          Dword inde

    @return     uint32_t         the specified DW of the IO command.
                                 U32_MAX: maybe ioCmdIndex is out of range. or dwIndex is out of range.
                                          Fw need to check ioCmdIndex and dwIndex.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmGetHwIoCmdDw(uint16_t ioCmdIndex, uint8_t dwIndex);

#ifdef __cplusplus
}
#endif

