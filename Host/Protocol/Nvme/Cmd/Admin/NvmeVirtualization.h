/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/


#pragma once
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
/// @brief Virtualization Management – Command Dword 10 - Resource Type (RT)
typedef enum
{
    cVQResources = 0,
    cVIResources
} VirtualizationCmdDword10ResourceType_t;

/// @brief Virtualization Management – Command Dword 10 - Action (ACT)
typedef enum
{
    cPrimaryControllerFlexibleAllocation = 0x01,
    cSecondaryControllerOffline          = 0x07,
    cSecondaryControllerAssign           = 0x08,
    cSecondaryControllerOnline           = 0x09
} VirtualizationCmdDword10Action_t;

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define VM_TAG   0x564D5400

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
void NvmeVirtualizationInit(void);

