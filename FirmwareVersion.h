//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2019 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------
//
// FirmwareVersion.h
//
//-----------------------------------------------------------------------------
// Release_Type Options:
//      - GE                    // Generic - Marvell Board Design (BD)
//      - TE                    // Test    - Marvell/Customer BD
//      - OC                    // OCSSD   - OC Host
//
// Customer
//      - Standard              // FTE validation
//      - <External Customer>   // no FTE validation
//
// Firmware Version (8 Byte Char Code)
//      SoC                     - 1 cBytes i.e. 'K'
//      Major Rev(isions)       - 2 cBytes i.e. "01"
//      Minor Rev(isions)       - 2 cBytes i.e. "00"
//      Version Qual            - 1 cBytes i.e. 'C'ustomer or 'S'tandard
//-----------------------------------------------------------------------------
#pragma once

//External FW Revision   "PCCCSMmm"
#define EX_PRODUCT_CODE             "1R"

//Internal FW Revision   "X.Y.Z"
#define IN_MAJOR_CODE               "0."
#define IN_MINOR_CODE               "1."
#define IN_MINIMUM_CODE             "2"

//Firmware ID  "0xZZZZ_VVVV_HHHH_MMMM_mmmm_0000_0000_0000"
#define FW_DATA_INFO                0x0000
#define FW_CUSTOMIZE_INFO           0xF04D
#define FW_HW_INFO                  0x0038
#define FW_MAJOR                    0x0001
#define FW_MINOR_MAJOR              0x0001
#define FW_RESERVED                 "0000_0000_0000"

//FW Control Version
#define FW_CTRL_VER_MAJOR           0x0005
#define FW_CTRL_VER_MINOR           0x0000
#define FW_CTRL_VER_SUB             0x0002

//Loader version
// 0x + "R" for Release:2 + Capacity:2 + Loader revision:4 = 8 digits Loader Version
#define LOADER_ICE_VER_4TB          0x52040025
#define LOADER_SBL_VER_4TB          0x5204003B

#define LOADER_ICE_VER_8TB          0x52080024
#define LOADER_SBL_VER_8TB          0x5208003B

#define LOADER_ICE_VER_16TB         0x52100024
#define LOADER_SBL_VER_16TB         0x5210003B

// 0x + "A" for Aging:2 + Capacity:2 + Loader Version:4 = 8 digits Loader Version
#define LOADER_ICE_VER_AG_4TB       0x4104001A
#define LOADER_SBL_VER_AG_4TB       0x41040023

#define LOADER_ICE_VER_AG_8TB       0x41080019
#define LOADER_SBL_VER_AG_8TB       0x41080022

#define LOADER_ICE_VER_AG_16TB      0x41100019
#define LOADER_SBL_VER_AG_16TB      0x41100022

// 0x + "M" for Manufacture:2 + Capacity:2 + Loader Version:4 = 8 digits Loader Version
#define LOADER_ICE_VER_MF_4TB       0x4D040019
#define LOADER_SBL_VER_MF_4TB       0x4D04002A

#define LOADER_ICE_VER_MF_8TB       0x4D080018
#define LOADER_SBL_VER_MF_8TB       0x4D080028

#define LOADER_ICE_VER_MF_16TB      0x4D100018
#define LOADER_SBL_VER_MF_16TB      0x4D100028
