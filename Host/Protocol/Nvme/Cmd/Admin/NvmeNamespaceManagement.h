//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

#pragma once

//=============================================================================
//
//! @file
//! @brief NVMe Namespace Management header
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
typedef enum
{
    cNamespaceCreate = 0,
    cNamespaceDelete
} NvmeNamespaceManagementSel_t;

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define LBAF_START (DEFAULT_DEVICEDATA_FORMAT)
#define GET_LBA_SIZE(flba) (DeviceDataFormat_GetLbaDataSize((DeviceDataFormatId_t)flba))

#define CONVERT_TO_BLOCK_CNT_DIF(bytesize, flba)    ((bytesize) / (DeviceDataFormat_GetLbaDataSize((DeviceDataFormatId_t)flba) + DeviceDataFormat_GetLbaMetaDataSize((DeviceDataFormatId_t)flba)))
#define CONVERT_TO_BLOCK_CNT_DIX(bytesize, flba)    ((bytesize) / (DeviceDataFormat_GetLbaDataSize((DeviceDataFormatId_t)flba)))

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe Admin Command structure - Namespace Management
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    NvmeNamespaceManagementSel_t SEL:4;///< Select (DW10 bits[3:0])
    uint32_t reserved10:28;   ///< Reserved (DW10 bits[31:04])

    uint32_t reserved11:24;
    uint32_t csi:8;

    uint32_t reserved12[4];   ///< DW15..12
} NvmeAdminNamespaceManagementCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminNamespaceManagementCommand_t)==64, "NVMe command size shall be 64");

/// @brief
typedef struct
{
    uint64_t NSZE;                ///< Namespace Size (NSZE) (bytes 7..0)
    uint64_t NCAP;                ///< Namespace Capacity (NCAP)  (bytes 15..8)
    uint8_t  Reserved16[10];      ///< Reserved (bytes 25..16)
    uint8_t  FLBAS;               ///< Formatted LBA Size (FLBAS)  (bytes 26)
    uint8_t  Reserved27[2];       ///< Reserved (bytes 28..27)
    uint8_t  DPS;                 ///< End-to-end Data Protection Type Settings (DPS) (bytes 29)
    uint8_t  NMIC;                ///< Namespace Multi-path I/O and Namespace Sharing Capabilities (NMIC) (bytes 30)
    uint8_t  reserved31[353];     ///< Reserved (bytes 384..31)
    uint32_t reserved384[160];    ///< Reserved (bytes 1023..384)
    uint32_t Vendor[768];         ///< Vendor specific (bytes 4095..1024)
} NamespaceManaageCreate_t;
COMPILE_ASSERT(sizeof(NamespaceManaageCreate_t) == 4096, " NamespaceManaageCreate_t size shall be 4096");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    Namespace Management - Admin 0Dh

    @param[in]  pHostCmd   Host command queue pointer
**/
//-----------------------------------------------------------------------------
//void NvmeCmd_NamespaceManagement(HostCmd_t* pHostCmd);

//-----------------------------------------------------------------------------
/**
   @Brief Save NS info

   @param[in ]  nsId        NS ID
   @param[in ]  lbaf        LBA Format

   @return      None
 */
//-----------------------------------------------------------------------------
void NsManagement_SaveNsInfo(uint32_t nsId, uint32_t lbaf);

//-----------------------------------------------------------------------------
/**
   @Brief Send NS info to protocal core

   @param[in ]  nsId        NS ID

   @return      error info
 */
//-----------------------------------------------------------------------------
Error_t NsManagement_SendNsInfo(uint8_t ReqOpc, uint8_t ReqSubOpc, uint32_t nsId0);

//-----------------------------------------------------------------------------
/**
   @Brief Calculate the Blba of Namespace after update NS table info

   @param[in ]  nsId        NS ID
   @param[in ]  nsze        NS size
   @param[in ]  flab        Format Lba

   @return      uint32_t    The value of BLBA
 */
//-----------------------------------------------------------------------------
uint32_t NsManagement_CalcNsBlba(uint32_t nsid, uint32_t nsze, uint32_t flba);

//-----------------------------------------------------------------------------
/**
   @Brief Get the specified NS LBA Format ID

   @param[in ]  nsId        NS ID

   @return      LBA Format ID
 */
//-----------------------------------------------------------------------------
uint8_t Nvme_getLbafId(uint32_t nsid);

//-----------------------------------------------------------------------------
/**
    NamespaceManage - Init

   @param[in ]  void

   @return      void
**/
//--------------------------------------------------------------------------

void NvmeCmd_NvmespaceInit(uint64_t deviceCapacityInByte);


//-----------------------------------------------------------------------------
/**
    NamespaceManage - Init Namespace Settings

   @param[in ]  Nsid

   @return      void
**/
//--------------------------------------------------------------------------

void NsMgrInitNs(uint32_t nsId0, uint64_t nsze);

//-----------------------------------------------------------------------------
/**
    NamespaceManage - Callback function

   @param[in ]  pIpcEntry

   @return      void
**/
//--------------------------------------------------------------------------

void NvmeCmd_NsManagementCallBack(void* pIpcEntry);

