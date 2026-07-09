//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//!
//! @brief pcie_registers_pf_mask_x4 Registers
//!
//=============================================================================

// Generated with Dullahan v1.4.4.62b2c23

#pragma once

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------

#include <stddef.h>
#include <stdint.h>
#include "SharedStruct.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCI_SRIOV_BAR0_ENABLED      :1;      ///<BIT [0] PCI_SRIOV_BAR0_ENABLED
        uint32_t PCI_SRIOV_BAR0_MASK         :31;     ///<BIT [31:1] PCI_SRIOV_BAR0_MASK
    } b;
} SriovBar0Mask_t;

/// @brief 0x20C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SHADOW_SRIOV_VF_OFFSET      :16;     ///<BIT [15:0] SHADOW_SRIOV_VF_OFFSET
        uint32_t SHADOW_SRIOV_VF_STRIDE      :16;     ///<BIT [31:16] SHADOW_SRIOV_VF_STRIDE
    } b;
} ShadowSriovVfOffsetPosition_t;

typedef struct
{
    uint8_t rsvd10004000[16];                                               // 0x0 :  / 
    PciePfMaskX2Bar0Mask_t pciePfMaskX4Bar0Mask[6];                         // 0x10 : BAR0_MASK_REG / BAR0_MASK_REG
    uint8_t rsvd28[8];                                                      // 0x28 : rsvd_28 / rsvd_28
    PciePfMaskX2ExpRomBarMask_t pciePfMaskX4ExpRomBarMask;                  // 0x30 : EXP_ROM_BAR_MASK_REG / EXP_ROM_BAR_MASK_REG
    uint8_t rsvd34[72];                                                     // 0x34 : rsvd_34 / rsvd_34
    PciePfMaskX2ShadowLinkCapabilities_t pciePfMaskX4ShadowLinkCapabilities;// 0x7C : SHADOW_LINK_CAPABILITIES_REG / SHADOW_LINK_CAPABILITIES_REG
    uint8_t rsvd80[48];                                                     // 0x80 : rsvd_80 / rsvd_80
    PciePfMaskX2ShadowPciMsixCapIdNextCtrl_t pciePfMaskX4ShadowPciMsixCapIdNextCtrl;// 0xB0 : SHADOW_PCI_MSIX_CAP_ID_NEXT_CTRL_REG / SHADOW_PCI_MSIX_CAP_ID_NEXT_CTRL_REG
    PciePfMaskX2ShadowMsixTableOffset_t pciePfMaskX4ShadowMsixTableOffset;  // 0xB4 : SHADOW_MSIX_TABLE_OFFSET_REG / SHADOW_MSIX_TABLE_OFFSET_REG
    PciePfMaskX2ShadowMsixPbaOffset_t pciePfMaskX4ShadowMsixPbaOffset;      // 0xB8 : SHADOW_MSIX_PBA_OFFSET_REG / SHADOW_MSIX_PBA_OFFSET_REG
    uint8_t rsvdBc[336];                                                    // 0xBC : rsvd_bc / rsvd_bc
    ShadowSriovVfOffsetPosition_t shadowSriovVfOffsetPosition;              // 0x20C : SHADOW_SRIOV_VF_OFFSET_POSITION / SHADOW_SRIOV_VF_OFFSET_POSITION
    uint8_t rsvd210[12];                                                    // 0x210 : rsvd_210 / rsvd_210
    SriovBar0Mask_t sriovBar0Mask[6];                                       // 0x21C : SRIOV_BAR0_MASK_REG / SRIOV_BAR0_MASK_REG
    uint8_t rsvd234[8];                                                     // 0x234 : rsvd_234 / rsvd_234
    PciePfMaskX2ShadowTphReqCap_t pciePfMaskX4ShadowTphReqCap;              // 0x23C : SHADOW_TPH_REQ_CAP_REG_REG / SHADOW_TPH_REQ_CAP_REG_REG
} PciePfMaskX4_t;

COMPILE_ASSERT(offsetof(PciePfMaskX4_t,shadowSriovVfOffsetPosition)==0x20C,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile PciePfMaskX4_t rPciePfMaskX4; ///< 0x10004000
