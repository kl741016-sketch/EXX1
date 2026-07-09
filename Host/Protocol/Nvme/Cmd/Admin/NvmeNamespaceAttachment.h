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
//! @brief NVMe Namespace Attachment header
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
    cAttach = 0,
    cDetach
} NvmeAttachmentSelect_t;

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe Admin Command structure - Namespace Attachment
typedef struct
{
    AdminCommandCommon_t DW9_0; ///< DW9..0

    NvmeAttachmentSelect_t SEL:4;///< Attach or Detach (DW10 bits[3:0])
    uint32_t reserved10:28;     ///< Reserved (DW10 bits[31:4])

    uint32_t reserved11[5];     ///< DW15..11

} NvmeAdminNamespaceAttachmentCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminNamespaceAttachmentCommand_t) == 64, "NVMe command size shall be 64");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    Namespace Attachment - Admin 15h

    @param[in]  pHostCmd   Host command queue pointer
**/
//-----------------------------------------------------------------------------
//void NvmeCmd_NamespaceAttachment(HostAdminCmdCtx_t* pHostCmd);

//-----------------------------------------------------------------------------
/**
    Check whether the specified controller is attached.

    @param[in ] owner           the owner of the ns
    @param[in ] cntId           controller ID

    @return true : the specified controller is attached;
            false: the specified controller is not attached
**/
//-----------------------------------------------------------------------------
SECTION_NSMGR_INFO bool Nvme_IsAttached(uint64_t owner, uint32_t cntId);


//-----------------------------------------------------------------------------
/**
    NamespaceAttach - Callback function

   @param[in ]  pIpcEntry

   @return      void
**/
//--------------------------------------------------------------------------

void NvmeCmd_NsAttachmentCallBack(void* pIpcEntry);


