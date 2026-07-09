// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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
#pragma once

//=============================================================================
//
//! @file
//! @brief NVMe Command codes
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "Host.h"
#include "HalNvmeFwia.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#define cNvme_Flush                  0x00
#define cNvme_Write                  0x01
#define cNvme_Read                   0x02
#define cNvme_WriteUncorrectable     0x04
#define cNvme_Compare                0x05
#define cNvme_WriteZeroes            0x08
#define cNvme_DataSetManagement      0x09
#define cNvme_Verify                 0x0C
#define cNvme_ReservationRegister    0x0D
#define cNvme_ReservationReport      0x0E
#define cNvme_ReservationAcquire     0x11
#define cNvme_ReservationRelease     0x15

#define DEBUG_DSM_TIMING       DISABLE
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define FDBM                (BIT(0) | BIT(1) | BIT(6) | BIT(7) | BIT(8) | BIT(9) | BIT(12) | BIT(13) | BIT(14) | BIT(15))       //CMDF fetch DW bitmap in Mixed Format Mode


//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------


/// Dataset Management Range Definition
typedef struct NvmeIoDsmRangeDefinition_t
{
    struct
    {
        uint32_t af                     : 4;     ///< Access Frequency  (Bit[03:00])
        uint32_t al                     : 2;     ///< Access Latency    (Bit[05:04])
        uint32_t reserved6              : 2;     ///< Reserved          (Bit[07:06])
        uint32_t sr                     : 1;     ///< Sequential Read Range (Bit[08])
        uint32_t sw                     : 1;     ///< Sequential Write Range (Bit[09])
        uint32_t wp                     : 1;     ///< Write Prepare (Bit[10])
        uint32_t reserved11             : 13;    ///< Reserved (Bit[23:11])
        uint32_t CommandAccessSize      : 8;     ///< Command Access Size in single Read/Write command (Bit[31:24])

    } contextAttributes;

    uint32_t lengthInLogicalBlocks;
    uint64_t startingLba;
} NvmeIoDsmRangeDefinition_t;

COMPILE_ASSERT(sizeof(NvmeIoDsmRangeDefinition_t) == 16, "Dataset Management Range size shall be 16");

/// Dataset Management Metadata Definition
typedef struct NvmeIoDsmMetadata_t
{
    uint16_t                    currentIndex;                       ///< current index
    uint16_t                    numberOfRanges;                     ///< number of ranges
    NvmeIoDsmRangeDefinition_t  rangeDefinitions[];                 ///< range definitions
} NvmeIoDsmMetadata_t;


/// Rewrite Range Definition
typedef struct NvmeIoReWriteRangeDefinition_t
{
    uint32_t rsvd;
    uint32_t lengthInLogicalBlocks;
    uint64_t startingLba;
} NvmeIoReWriteRangeDefinition_t;
COMPILE_ASSERT(sizeof(NvmeIoReWriteRangeDefinition_t) == 16, "ReWrite Range size shall be 16");

typedef enum
{
    cNvmeFwiaTrimCmdSq,
    cNvmeFwiaNumberOfPpSq
}NvmeFwiaSqId_t;

typedef enum
{
    cNvmeFwiaIoCmdCq,                ///< map to cIoCmdCq, CQ to pop IO Command to TCM
    cNvmeFwiaTrimCmdCq,
    cNvmeFwiaNumberOfPpCq
} NvmeFwiaCqId_t;

typedef struct
{
    NvmeFifoFwIoCmdMode0Dw1_t DW1;
    ///<    DW2 & DW3
    uint32_t SLBA_LO_CDW10;             ///<    SLBA Low DW or CDW10
    uint32_t SLBA_HI_CDW11;             ///<    SLBA High DW or CDW11
    NvmeFifoFwIoCmdMode0Dw4_t DW4;
    uint32_t CDW0;
    uint32_t NSID;                      ///<    NSID, trnasferred from original NVMe CBD DW1 by mixed mode
    uint32_t PRP1_LOW;
    uint32_t PRP1_HIGH;
    uint32_t PRP2_LOW;
    uint32_t PRP2_HIGH;
    NvmeFifoFwIoCmdMode1Dw12_t DW12;    ///<    DW12 For Directive Type
    NvmeFifoFwIoCmdMode1Dw13_t DW13;    ///<    DW13 For stream ID
    uint32_t ILBRT;                     ///<    ILBRT, trasferred from original NVMe CBD DW14 by mixed mode
    NvmeFifoFwIoCmdMode1Dw15_t DW15;    ///<    DW15 For Logical block application tag
    NvmeCqFwIoCmdMode0Dw0_t   DW0;
} NvmeFwIoCmdFmtExt_t;

/// @brief NVMe FWIA command buffer pending list info
typedef struct FwiaCmdBufferEntry_t
{
    DlinkEntry_t              entry;              ///< entry for link
    NvmeFwIoCmdFmtExt_t       cmdEntry;       ///< command entry which is fetched from NVMe FWIA command buffer.
} FwiaCmdBufferEntry_t;

#if (HOST_TRACELOG_ENABLE)
typedef struct TraceLogIoErrInfo_t
{
    uint32_t  cmdId;
    uint32_t  errCode;
    uint32_t  opCode;
}TraceLogIoErrInfo_t;
#endif
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------



//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    @brief Dispatch the parsed command to appropriate command queue

    @param[out]  pEntry     parsed command entry

    @return                         true: dispatch success
                                          false: dispatch failed

**/
//-----------------------------------------------------------------------------
//bool NvmeCmd_DispatchCommand(SlinkEntry_t *pEntry);

//-----------------------------------------------------------------------------
/**
    @brief Register NVMe I/O commands - setup supported commands and attributes

    @param[in]  None

    @return        None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_RegisterIo(void);

//-----------------------------------------------------------------------------
/**
    @brief Get NVMe NS Management clear all namespace LBA Format

    @param[in]	None

    @return 	None

**/
//-----------------------------------------------------------------------------
void NvmeCmd_ClrNsLbaf(void);

//-----------------------------------------------------------------------------
/**
    @brief Init NVMe NS LBAF Information

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_InitNsLbaf(void);

//-----------------------------------------------------------------------------
/**
    @brief Init NVMe NS related information

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_InitNsInfo(void);


//-----------------------------------------------------------------------------
/**
    @brief Init NVMe I/O Cmd in use bitmap

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------

void NvmeCmd_InitIoInUseBmp(void);


//-----------------------------------------------------------------------------
/**
    @brief Init NVMe I/O Cmd Manager

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_InitIoMgr(void);


//-----------------------------------------------------------------------------
/**
    @brief Update NVMe NS related information

    @param[in]  Admin cmd entry pointer

    @return     None
**/
//-----------------------------------------------------------------------------

void NvmeCmd_UpdateNsInfo(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);

//-----------------------------------------------------------------------------
/**
    @brief Update NVMe NS Attributes

    @param[in]  Admin cmd entry pointer

    @return     None
**/
//-----------------------------------------------------------------------------

void NvmeCmd_UpdateNsAttr(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);


//-----------------------------------------------------------------------------
/**
    @ brief Increase or decrease available PRP count

    @param[in]  pCmd        host command number of block
    @param[in]  dataFormat  host command data format
    @param[in]  bIncrease   increase or descrease

    @return        None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_IncreaseAvailablePrpCount(uint32_t cmdNumBlock, uint32_t dataFormat, bool bIncrease);
//-----------------------------------------------------------------------------
/**
    @ brief Process one Fwia command
            parse the command and dispatch it to the appropriate command queue,
            If dispatch failed, the command will add to command dispatch pending queue waiting for the further process.

    @param[in]  None

    @return        None
**/
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
/**
    @ brief update Namespace Format information

    @param[in] pIpcAdminCmdEntry Admin Cmd Request

    @return        None
**/
//-----------------------------------------------------------------------------

void NvmeUpdateNsFormat(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);


//-----------------------------------------------------------------------------
/**
    @ brief Clear Host Protocol Format bitmap

    @param[in] pIpcAdminCmdEntry Admin Cmd Request

    @return        None
**/
//-----------------------------------------------------------------------------
void NvmeClrFmtBmp(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);
void NvmeSetFmtBmp(IpcAdminCmdEntry_t* pIpcAdminCmdEntry); 

//-----------------------------------------------------------------------------
/**
    @ brief Update sanitize status

    @param[in] pIpcAdminCmdEntry Admin Cmd Request

    @return        None
**/
//-----------------------------------------------------------------------------
void NvmeUpdateSanitizeSts(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);