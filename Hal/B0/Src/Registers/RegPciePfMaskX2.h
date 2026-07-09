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
//! @brief pcie_registers_pf_mask_x2 Registers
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

typedef struct
{
    uint8_t rsvd12004000[16];                                               // 0x0 :  / 
    PciePfMaskX2Bar0Mask_t pciePfMaskX2Bar0Mask[6];                         // 0x10 : BAR0_MASK_REG / BAR0_MASK_REG
    uint8_t rsvd28[8];                                                      // 0x28 : rsvd_28 / rsvd_28
    PciePfMaskX2ExpRomBarMask_t pciePfMaskX2ExpRomBarMask;                  // 0x30 : EXP_ROM_BAR_MASK_REG / EXP_ROM_BAR_MASK_REG
    uint8_t rsvd34[72];                                                     // 0x34 : rsvd_34 / rsvd_34
    PciePfMaskX2ShadowLinkCapabilities_t pciePfMaskX2ShadowLinkCapabilities;// 0x7C : SHADOW_LINK_CAPABILITIES_REG / SHADOW_LINK_CAPABILITIES_REG
    uint8_t rsvd80[48];                                                     // 0x80 : rsvd_80 / rsvd_80
    PciePfMaskX2ShadowPciMsixCapIdNextCtrl_t pciePfMaskX2ShadowPciMsixCapIdNextCtrl;// 0xB0 : SHADOW_PCI_MSIX_CAP_ID_NEXT_CTRL_REG / SHADOW_PCI_MSIX_CAP_ID_NEXT_CTRL_REG
    PciePfMaskX2ShadowMsixTableOffset_t pciePfMaskX2ShadowMsixTableOffset;  // 0xB4 : SHADOW_MSIX_TABLE_OFFSET_REG / SHADOW_MSIX_TABLE_OFFSET_REG
    PciePfMaskX2ShadowMsixPbaOffset_t pciePfMaskX2ShadowMsixPbaOffset;      // 0xB8 : SHADOW_MSIX_PBA_OFFSET_REG / SHADOW_MSIX_PBA_OFFSET_REG
    uint8_t rsvdBc[280];                                                    // 0xBC : rsvd_bc / rsvd_bc
    PciePfMaskX2ShadowTphReqCap_t pciePfMaskX2ShadowTphReqCap;              // 0x1D4 : SHADOW_TPH_REQ_CAP_REG_REG / SHADOW_TPH_REQ_CAP_REG_REG
} PciePfMaskX2_t;

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile PciePfMaskX2_t rPciePfMaskX2; ///< 0x12004000
