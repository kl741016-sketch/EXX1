//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief NVME host I/F protocol service code
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "Host.h"
#include "Ipc.h"
#include "NvmeMrq.h"
#include "NvmeCmds.h"
#include "HalNvmeCsrm.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
 * @Brief Submit host command (I/O command) to the host partition (different core
 * or the same core per compile option) after parse the command.
 *
 * @param[in ]  pHohstCmd   Pointer of host command
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
 * @Brief Submit host command (I/O command) SDB to the host partition (different core
 * or the same core per compile option) after parse the command.
 *
 * @param[in ]  pHohstCmd   Pointer of host command
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------
Error_t Host_CompleteCmd(uint32_t cmdId, Error_t errorCode)
{
    NvmeSdb_t sdb = {0};
    Error_t result;
    // volatile NvmeHwIoCmd_t* pHwIoCmd = (volatile NvmeHwIoCmd_t*)HalNvme_CsrmGetHwIoCmdEntry(cmdId);

    result = NvmeCmd_Complete(cmdId, &sdb, errorCode, TRUE, FALSE);

    return result;
}
//-----------------------------------------------------------------------------
/**
 * @Brief Submit zone management send or receive command Completion to the cc core in ramdrive version
 *
 *
 * @param[in ]  cmdId   Pointer of host command
 * @param[in ]  errorCode   return  of zone management send or receive command
 * @param[in ]  attribute  attribute of zone management send
 * @return      Error_t
 */
//-----------------------------------------------------------------------------
Error_t Host_ManualCompleteCmd(uint32_t cmdId, Error_t errorCode, IoStatusAttribute_t attribute)
{
    NvmeSdb_t sdb = {0};
    Error_t result;

    sdb.DW0 = attribute.all;
    result = NvmeCmd_Complete(cmdId, &sdb, errorCode, true, false);

    return result;
}
