// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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
/***********************************************************************************
*
* @file MemorySection.h
*
* Memory section macro definitions for code and data.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "Attr.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
/// @brief  Data attribute has to be in either ZI or RW. Since RW is default, the define is empty.
///         __XX__DATA macros below are private and shall not be used outside this header file.
#if defined(__clang__) || defined(__GNUC__) || defined(__GNUG__)
    #define __ZI_DATA                           ".bss."
    #define __RW_DATA
    #define __RO_DATA
#else
    #define __ZI_DATA                           zero_init
    #define __RW_DATA
    #define __RO_DATA
#endif

/// @brief  Shared code placement macros
#define __ATTR_SHARED_CODE(sec)                 ATTR_SECTION(sec) ATTR_USED

/// @brief  Shared data placement macros
#define __ATTR_SHARED_DATA(sec, param)          ATTR_SECTION_EX(sec, param) ATTR_USED

/// @brief  Macors for Arm interrupt vector table
#define VECTOR_CODE                             ATTR_SECTION(vector_code)

/// @brief  Memory section for fastest memory
#define ITCM_CODE                               ATTR_SECTION(itcm_code)

#define ITCM_DATA                               ATTR_SECTION(itcm_data)
#define ITCM_DATA_RO                            ATTR_SECTION_EX(itcm_data_ro, __RO_DATA)
#define ITCM_DATA_UI                            ATTR_SECTION_EX(itcm_data_ui, __ZI_DATA)
#define ITCM_DATA_ZI                            ATTR_SECTION_EX(itcm_data, __ZI_DATA)

/// @brief  Memory section for fast memory
#define DTCM_CODE                               ATTR_SECTION(dtcm_code)

#define DTCM_DATA                               ATTR_SECTION(dtcm_data)
#define DTCM_DATA_RO                            ATTR_SECTION_EX(dtcm_data_ro, __RO_DATA)
#define DTCM_DATA_UI                            ATTR_SECTION_EX(dtcm_data_ui, __ZI_DATA)
#define DTCM_DATA_ZI                            ATTR_SECTION_EX(dtcm_data, __ZI_DATA)

///R8===============================================================================================

#define IDS_MINI_CODE                           ATTR_SECTION(code_mini_sh)
/// @brief  Memory section for IDS shared data
#define IDS_CODE                                __ATTR_SHARED_CODE(ids_code) ATTR_NO_INLINE

#define IDS_DATA_RO                             __ATTR_SHARED_DATA(ids_data_ro, __RO_DATA)
#define IDS_DATA                                __ATTR_SHARED_DATA(ids_data   , __RW_DATA)
#define IDS_DATA_UI                             __ATTR_SHARED_DATA(ids_data_ui, __ZI_DATA)
#define IDS_DATA_ZI                             __ATTR_SHARED_DATA(ids_data   , __ZI_DATA)

#define IDS_CLU_SHARED_DATA                     __ATTR_SHARED_DATA(ids_cluster_share_data, __RW_DATA)
#define IDS_SOC_SHARED_DATA                     __ATTR_SHARED_DATA(ids_share_data, __RW_DATA)

/// @brief  Memory section for Dram shared data
#if (LOADER == DISABLE)
#define DRAM_CODE                               __ATTR_SHARED_CODE(dram_code)
#define DRAM_DATA_RO                            __ATTR_SHARED_DATA(dram_data_ro, __RO_DATA)
#define DRAM_DATA                               __ATTR_SHARED_DATA(dram_data   , __RW_DATA)
#define DRAM_DATA_UI                            __ATTR_SHARED_DATA(dram_data_ui, __ZI_DATA)
#define DRAM_DATA_ZI                            __ATTR_SHARED_DATA(dram_data   , __ZI_DATA)
#else
#define DRAM_CODE
#define DRAM_DATA_RO
#define DRAM_DATA
#define DRAM_DATA_UI
#define DRAM_DATA_ZI
#endif


#define DRAM_OTF_DATA                           __ATTR_SHARED_DATA(dram_otf_share_data, __RW_DATA)
#define DRAM_SOC_SHARED_DATA                    __ATTR_SHARED_DATA(dram_share_data, __RW_DATA)
// Cluster share data, please check .sf file definition
// #define DRAM_CLU0_SHARED_DATA                   __ATTR_SHARED_DATA(dram_cluster0_share_data, __RW_DATA)
// #define DRAM_CLU1_SHARED_DATA                   __ATTR_SHARED_DATA(dram_cluster1_share_data, __RW_DATA)

/// @brief  Initialization code & data
// #define INIT_CODE                               ATTR_SECTION(init_code) ATTR_NO_INLINE
// #define INIT_DATA                               ATTR_SECTION(init_data)

/// @brief  Firmware info data
#define DATA_SECTION_FW_INFO                    ATTR_SECTION(fw_info_data)


/// @brief  Specifies a section to be used for all subsequent functions or objects in a file
#define MODULE_SECTION_CODE_ITCM                PRAGMA_SECTION(SECTION_TYPE_CODE  , itcm_code)
#define MODULE_SECTION_CODE_DTCM                PRAGMA_SECTION(SECTION_TYPE_CODE  , dtcm_code)
#define MODULE_SECTION_CODE_IDS                 PRAGMA_SECTION(SECTION_TYPE_CODE  , ids_code)
#define MODULE_SECTION_CODE_DRAM                PRAGMA_SECTION(SECTION_TYPE_CODE  , dram_code)

#define MODULE_SECTION_RODATA_ITCM              PRAGMA_SECTION(SECTION_TYPE_RODATA, itcm_data_ro)
#define MODULE_SECTION_RODATA_DTCM              PRAGMA_SECTION(SECTION_TYPE_RODATA, dtcm_data_ro)
#define MODULE_SECTION_RODATA_IDS               PRAGMA_SECTION(SECTION_TYPE_RODATA, ids_data_ro)
#define MODULE_SECTION_RODATA_DRAM              PRAGMA_SECTION(SECTION_TYPE_RODATA, dram_data_ro)

#define MODULE_SECTION_RWDATA_ITCM              PRAGMA_SECTION(SECTION_TYPE_DATA  , itcm_data)
#define MODULE_SECTION_RWDATA_DTCM              PRAGMA_SECTION(SECTION_TYPE_DATA  , dtcm_data)
#define MODULE_SECTION_RWDATA_IDS               PRAGMA_SECTION(SECTION_TYPE_DATA  , ids_data)
#define MODULE_SECTION_RWDATA_DRAM              PRAGMA_SECTION(SECTION_TYPE_DATA  , dram_data)

#define MODULE_SECTION_ZIDATA_ITCM              PRAGMA_SECTION(SECTION_TYPE_ZIDATA, .bss.itcm_data)
#define MODULE_SECTION_ZIDATA_DTCM              PRAGMA_SECTION(SECTION_TYPE_ZIDATA, .bss.dtcm_data)
#define MODULE_SECTION_ZIDATA_IDS               PRAGMA_SECTION(SECTION_TYPE_ZIDATA, .bss.ids_data)
#define MODULE_SECTION_ZIDATA_DRAM              PRAGMA_SECTION(SECTION_TYPE_ZIDATA, .bss.dram_data)

#define MODULE_OPTIMIZE_FOR_MAX_SPEED           PRAGMA(Omax)

/// Memory section directive for fast code and fast data
#define MODULE_SECTION_ITCM                     MODULE_SECTION_CODE_ITCM                \
                                                MODULE_SECTION_RWDATA_DTCM              \
                                                MODULE_SECTION_ZIDATA_DTCM              \
                                                MODULE_SECTION_RODATA_DTCM

/// Memory section directive for fast code and fast data
#define MODULE_SECTION_DTCM                     MODULE_SECTION_CODE_DTCM                \
                                                MODULE_SECTION_RWDATA_DTCM              \
                                                MODULE_SECTION_ZIDATA_DTCM              \
                                                MODULE_SECTION_RODATA_DTCM

/// Memory section directive for normal code and data
#define MODULE_SECTION_IDS                      MODULE_SECTION_CODE_IDS                 \
                                                MODULE_SECTION_RWDATA_IDS               \
                                                MODULE_SECTION_ZIDATA_IDS               \
                                                MODULE_SECTION_RODATA_IDS

/// Memory section directive for slowest code and data
#define MODULE_SECTION_DRAM                     MODULE_SECTION_CODE_DRAM                \
                                                MODULE_SECTION_RWDATA_DRAM              \
                                                MODULE_SECTION_ZIDATA_DRAM              \
                                                MODULE_SECTION_RODATA_DRAM

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
