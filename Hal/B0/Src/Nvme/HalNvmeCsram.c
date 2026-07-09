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
* @file HalNvmeCsram.c
*
* <NVME CMD SRAM API codes>
*
***********************************************************************************/
/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_ITCM

#include "NvmeSramData.h"
#include "HalNvmeCsrm.h"
#include "HalNvmeFwia.h"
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
#define NVME_FW_ADMIN_CMD_LEN    17
#define IO_CMD_MODE0_PRIM_SIZE   5
#define IO_CMD_MODE0_EXT1_SIZE   6
#define IO_CMD_MODE0_EXT2_SIZE   7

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
    @brief Get hardware admin command SRAM entry according to admin command index

    @param[in]  adminCmdIndex     an associated command index

    @return     NvmeHwAdmCmd_t*   the physical location pointer of the entry in the memory.
                                  NULL:adminCmdIndex is out of range. Fw need to check the adminCmdIndex.
**/
//-----------------------------------------------------------------------------
IDS_CODE
ATTR_ALWAYS_INLINE volatile NvmeHwAdmCmd_t* HalNvme_CsrmGetHwAdminCmdEntry(uint16_t adminCmdIndex)
{
    CHECK_HW_ADMIN_CMD_RANGE(adminCmdIndex, NULL);

    return (NvmeHwAdmCmd_t*)(&rNvmeHwAdmCmd[adminCmdIndex]);
}

//-----------------------------------------------------------------------------
/**
    @brief Get hardware I/O command SRAM entry according to I/O command index

    @param[in]  adminCmdIndex     an associated command index

    @return     NvmeHwIoCmd_t*    the physical location pointer of the entry in the memory.
                                  NULL:ioCmdIndex is out of range. Fw need to check the ioCmdIndex.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile NvmeHwIoCmd_t* HalNvme_CsrmGetHwIoCmdEntry(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, NULL);

    return (NvmeHwIoCmd_t*)(&rNvmeHwIoCmd[ioCmdIndex]);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Sram Rca Fifo Count

    @param[in]  none

    @return     uint16_t          Rca Fifo Count
 */
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint16_t HalNvme_CsrmGetRcaFifoCount(void)
{
    return rNvmeCsrm.rcaFifo0Status.b.COUNT;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Sram Wca Fifo Count

    @param[in]  none

    @return     uint16_t          Wca Fifo Count
 */
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint16_t HalNvme_CsrmGetWcaFifoCount(void)
{
    return rNvmeCsrm.wcaFifo0Status.b.COUNT;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the Read Command In-Order Activation FIFO with IO index to active Command

    @param[in]  ioCmdIndex     IO command index

    @return     Error_t        cEcNoError: successful active the io command.
                               cEcOutOfRange: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalNvme_CsrmActivateReadCmdInOrder(uint32_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    rNvmeCsrm.rcaFifo0WriteData = ioCmdIndex;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the Write Command In-Order Activation FIFO with IO index to active Command

    @param[in]  ioCmdIndex     IO command index

    @return     Error_t        cEcNoError: successful active the io command.
                               cEcOutOfRange: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalNvme_CsrmActivateWriteCmdInOrder(uint32_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cEcOutOfRange);

    rNvmeCsrm.wcaFifo0WriteData = ioCmdIndex;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the Command deactivation FIFO with IO index to deactivate Command

    @param[in]  ioCmdIndex     command index

    @return     Error_t        cEcNoError: successful active the io command.
                               cEcOutOfRange: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t HalNvme_CsrmDeactivateCmd(uint32_t cmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(cmdIndex, cEcOutOfRange);

    rNvmeCsrm.cdaFifo0WriteData = cmdIndex;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check Read Command In-Order Activation FIFO full status

    @param[in]  None

    @return     bool              true: full
                                  false: not full
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE bool HalNvme_CsrmIsRcaFifoFull(void)
{
    return rNvmeCsrm.rcaFifo0Status.b.FULL;
}

//-----------------------------------------------------------------------------
/**
    @brief Check Write Command In-Order Activation FIFO full status

    @param[in]  None

    @return     bool              true: full
                                  false: not full
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE bool HalNvme_CsrmIsWcaFifoFull(void)
{
    return rNvmeCsrm.wcaFifo0Status.b.FULL;
}

//-----------------------------------------------------------------------------
/**
    @brief Check Command deactivation FIFO full status

    @param[in]  None

    @return     bool              true: full
                                  false: not full
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE bool HalNvme_CsrmIsCdaFifoFull(void)
{
    return rNvmeCsrm.cdaFifo0Status.b.FULL;
}

//-----------------------------------------------------------------------------
/**
    @brief Pop the manual request done index from MRD FIFO

    @param[in]  None

    @return     uint32_t       The manual request done command index
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalNvme_CsrmPopCmdIndexFromMrdFifo(void)
{
    return rNvmeCsrm.mrdFifo0ReadData;
}

//-----------------------------------------------------------------------------
/**
    @brief Pop the Command Completion index from CC FIFO.

    @param[in]  None

    @return     uint32_t       The command completion command index
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalNvme_CsrmPopCmdIndexFromCcFifo(void)
{
    return rNvmeCsrm.ccFifo0ReadData;
}

//-----------------------------------------------------------------------------
/**
    @brief Pop the Data Transfer Done index from DTD FIFO.

    @param[in]  None

    @return     uint32_t       The data transfer done command index
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalNvme_CsrmPopCmdIndexFromDtdFifo(void)
{
    return rNvmeCsrm.dtdFifo0ReadData;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the manual request done FIFO count

    @param[in]  None

    @return     uint32_t       MRD FIFO count
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalNvme_CsrmGetMrdFifoCount(void)
{
    return rNvmeCsrm.mrdFifo0Status.b.COUNT;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the command completion FIFO count

    @param[in]  None

    @return     uint32_t       the command completion FIFO count
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalNvme_CsrmGetCcFifoCount(void)
{
    return rNvmeCsrm.ccFifo0Status.b.COUNT;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the data transfer done FIFO count

    @param[in]  None

    @return     uint32_t       the data transfer done FIFO count
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalNvme_CsrmGetDtdFifoCount(void)
{
    return rNvmeCsrm.dtdFifo0Status.b.COUNT;
}

//-----------------------------------------------------------------------------
/**
    @brief Check the manual request done FIFO empty status

    @param[in]  None

    @return     bool              true: empty
                                  false: not empty
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE bool HalNvme_CsrmIsMrdFifoEmpty(void)
{
    return rNvmeCsrm.mrdFifo0Status.b.EMPTY;
}

//-----------------------------------------------------------------------------
/**
    @brief Check the CC FIFO empty status

    @param[in]  None

    @return     bool              true: empty
                                  false: not empty
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE bool HalNvme_CsrmIsCcFifoEmpty(void)
{
    return rNvmeCsrm.ccFifo0Status.b.EMPTY;
}

//-----------------------------------------------------------------------------
/**
    @brief Check the DTD FIFO empty status

    @param[in]  None

    @return     bool              true: empty
                                  false: not empty
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE bool HalNvme_CsrmIsDtdFifoEmpty(void)
{
    return rNvmeCsrm.dtdFifo0Status.b.EMPTY;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the number of entry in the MR SRAM FIFO
           FW must manually post the CQ entry to the host if it's an admin command
           or Error or abort occurs during the command processing
           or Cmd's Manual CQ Posting is enabled.
           Call this API to get the number of manual request commands currently in use

    @param[in]  None

    @return     uint32_t       the number of entry in the MR SRAM FIFO
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalNvme_CsrmGetMrFifoCount(void)
{
    return rNvmeCsrm.csrmFifoEntryCount.b.MR0_ECOUNTER;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the number of entry available in the MR SRAM FIFO
           FW must manually post the CQ entry to the host if it's an admin command
           or Error or abort occurs during the command processing
           or Cmd's Manual CQ Posting is enabled.
           Call this API to get the number of available manual request entries that can use to make manual request

    @param[in]  None

    @return     uint32_t       the number of entry available in the MR SRAM FIFO
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalNvme_CsrmGetAvailableMrFifoCount(void)
{
    return rNvmeCsrm.csrmFifoSpaceCount.b.MR0_SCOUNTER;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the number of valid admin command entries that can provide command information to FW in the FW Admin Command SRAM FIFO

    @param[in]  None

    @return     uint32_t       the number of valid admin command entries in the FW Admin Command SRAM FIFO
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalNvme_CsrmGetAdminFifoCount(void)
{
    return rNvmeCsrm.csrmFifoEntryCount.b.ACMD0_ECOUNTER;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the number of valid IO command entries that can provide command information to FW in the FW IO Command SRAM FIFO

    @param[in]  None

    @return     uint32_t       the number of valid IO command entries in the FW IO Command SRAM FIFO
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalNvme_CsrmGetIoFifoCount(void)
{
    return rNvmeCsrm.csrmFifoEntryCount.b.IOCMD0_ECOUNTER;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the command Identifier of the HW IO CMD Entry

    @param[in]  cmdIndex       the command index of the HW IO CMD Entry

    @return     uint32_t       the command identifier according to the HW IO CMD Entry
                               0xFFFFFFFF: cmdIndex is out of range, FW shall check the input cmdIndex.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalNvme_CsrmGetIoCmdCid(uint32_t cmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(cmdIndex, U32_MAX);
    return (uint32_t)(rNvmeHwIoSupp[cmdIndex].b.CID);
}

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
ATTR_ALWAYS_INLINE uint32_t HalNvme_CsrmGetIoCmdNsid(uint32_t cmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(cmdIndex, U32_MAX);
    return (uint32_t)(rNvmeHwIoSupp[cmdIndex].b.NSID);
}

//-----------------------------------------------------------------------------
/**
    @brief the time stamp beyond which STSM can send out CQ. This is calculated and written by the firmware.

    @param[in]  cmdIndex       the command index of the HW IO CMD Entry

    @return     uint32_t       the minimum time point that STSM could send CQE.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalNvme_CsrmGetIoCmdMinTimeToCqe(uint32_t cmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(cmdIndex, U32_MAX);
    return rNvmeHwIoSupp[cmdIndex].b.MIN_TIME_TO_CQE;
}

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
Error_t HalNvme_CsrmPopAdminCmdFromFwFifo(uint32_t* pFwAdminCmd)
{
    CHECK_POINTER_VALUE(pFwAdminCmd, cEcInvalidParameter);
    if (NULL != pFwAdminCmd)
    {
        pFwAdminCmd[NVME_FW_ADMIN_CMD_LEN - 1] = *REINTERPRET_CAST(uint32_t*, rNvmeFwAdmCmd);
        Mrvl_MemCopyU32(pFwAdminCmd, (uint32_t*)rNvmeFwAdmCmd, (NVME_FW_ADMIN_CMD_LEN - 1));
    }
    return cEcNoError;
}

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
Error_t HalNvme_CsrmPopIoCmdFromFwFifo(uint32_t* pFwIoCmd, uint32_t dwCnt)
{
    CHECK_POINTER_VALUE(pFwIoCmd, cEcInvalidParameter);

    pFwIoCmd[dwCnt - 1] = *REINTERPRET_CAST(uint32_t*, rNvmeFwIoCmd);
    Mrvl_MemCopyU32(pFwIoCmd, REINTERPRET_CAST(uint32_t*, rNvmeFwIoCmd), dwCnt - 1);   // Burst mode copy for  DWs

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if the command or CC/DTD obtained from TCM is valid

    @param[in]  dw0            dword 0 of the IO or admin command or CC/DTD entry

    @return     bool           true: valid; false: invalid
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE bool HalNvme_CsrmIsCmdValid(uint32_t dw0)
{
    return dw0 & BIT(28);
}

//-----------------------------------------------------------------------------
/**
    @brief Start zeroize the specified command sram memory.

    @param[in]  memType    The specified memory id(use '|' connect multiple memTypes)

    @return     Error_t        cEcNoError: successful zeroize.
                               cEcInvalidParameter: memType is a invalid value.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CsrmZeroizeMemory(CsrmMemoryType_t memType)
{
    if((memType != cHwCmdSram) && (memType != cFwCmdSram) && (memType != cFifo))
    {
        return cEcInvalidParameter;
    }

    rNvmeCsrm.csrmCmd.all |= memType;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the zeroize progress of the secified command sram memory is done.

    @param[in]  memType    The secified sram memory

    @return     bool        The Zeroize result, the value includes:
                            TRUE:  the zeroize is done,
                            FALSE: not done or memType is out of range.
**/
//-----------------------------------------------------------------------------
bool HalNvme_CsrmIsMemoryZeroized(CsrmMemoryType_t memType)
{
    if((memType != cHwCmdSram) && (memType != cFwCmdSram) && (memType != cFifo))
    {
        return FALSE;
    }

    return (rNvmeCsrm.csrmEngStatus.all & memType);
}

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
Error_t HalNvme_CsrmConfigureArbitrationMode(CsrmArbMode_t mode)
{
    if(mode >= cCsrmArbModeNum)
    {
        return cEcInvalidParameter;
    }

    rNvmeCsrm.csrmCfg.b.ARBMODE = mode;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Lock or Unlock the Hardware Command SRAM Memory Lock

    @param[in] lock          true:enable
                             false:disable

    @return                  None
**/
//-----------------------------------------------------------------------------
void HalNvme_CsrmLockHwCmdSramMem(bool lock)
{
    rNvmeCsrm.csrmAccCtrl.b.HM_LOCK = lock ? 1 : 0;
}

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
NvmeCommandType_t HalNvme_CsrmGetCurrentCommandType(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, cNvmeCommandTypeNum);

    return (NvmeCommandType_t)rNvmeHwIoCmd[ioCmdIndex].dw11.b.CT;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Current I/O command submission queue id

    @param[in]  ioCmdIndex       Io command index

    @return     uint16_t         the submission queue Id according to the ioCmdIndex.
                                 U16_MAX: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
uint16_t HalNvme_CsrmGetCurrentCommandFqid(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, U16_MAX);

    return rNvmeHwIoCmd[ioCmdIndex].FQID;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Current I/O command function id

    @param[in]  ioCmdIndex       Io command index

    @return     uint16_t         the function Id according to the ioCmdIndex.
                                 U16_MAX: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
uint16_t HalNvme_CsrmGetCurrentCommandFid(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, U16_MAX);

    return rNvmeHwIoCmd[ioCmdIndex].FID;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Current I/O command port id

    @param[in]  ioCmdIndex       Io command index

    @return     uint16_t         the function Id according to the ioCmdIndex.
                                 U16_MAX: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
uint16_t HalNvme_CsrmGetCurrentCommandPid(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, U16_MAX);

    return rNvmeHwIoCmd[ioCmdIndex].PID;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Current I/O command Expected ILBRT

    @param[in]  ioCmdIndex       Io command index

    @return     uint16_t         the Expected ILBRT according to the ioCmdIndex.
                                 U16_MAX: ioCmdIndex is out of range.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CsrmGetCurrentCommandIlbrt(uint16_t ioCmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, U32_MAX);

    return rNvmeHwIoCmd[ioCmdIndex].EXPECTED_ILBRT;
}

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
uint32_t HalNvme_CsrmGetHwIoCmdDw(uint16_t ioCmdIndex, uint8_t dwIndex)
{
    CHECK_HW_IO_CMD_RANGE(ioCmdIndex, U32_MAX);
    CHECK_HW_IO_CMD_DW_RANGE(dwIndex, U32_MAX);

    return *(REINTERPRET_CAST(volatile uint32_t*, &rNvmeHwIoCmd[ioCmdIndex]) + dwIndex);
}

