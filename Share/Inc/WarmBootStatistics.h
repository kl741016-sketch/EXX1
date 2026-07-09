// ====================================================================================
//
// == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
/*
    This computer program contains confidential and proprietary information, and may
    NOT be reproduced or transmitted, in whole or in part, in any form, or by any means
    electronic, mechanical, photo-optical, or otherwise, and may NOT be translated
    into another language without the express written permission from Solid State
    Storage Technology Corporation, SSSTC.
*/
// == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
//
//=====================================================================================

//=============================================================================
//
/*
//! @file
//! @brief Shared variables declaration
//!
    FILE:   MemoryMapShared.h

    BRIEF:  SSSTC MODIFIED dedicated version for VAIL
            Shared Memory Addressing Define

    STRUCTURE

*/
//
//=============================================================================
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/

#include "FwConfig.h"
/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
#define WARM_BOOT_TAG                 (0x4D524157) ///'WARM'
#define WARM_BOOT_DONE                (0x44444257) ///'WBDD'
#define WarmBoot_AllDone()            (((WarmBootStatistics_t*)((_CLUSTER_ != 2) ? HW_DDR_R8OTFDATA_ADDR : DDR_AXI_R82M7(HW_DDR_R8OTFDATA_ADDR)))->Hdr.statusTag == WARM_BOOT_DONE)

/// Tag Front End

/// Tag Back End

/// Tag Lut 4DW ASCII LSB to MSB
#define WARM_BOOT_TAG_HOST            (0x54534F48) ///'HOST'
#define WARM_BOOT_TAG_SYSINFO         (0x4E495953) ///'SYIN'
#define WARM_BOOT_TAG_FTL             (0x4C544620) ///' FTL'
#define WARM_BOOT_TAG_SSLOG           (0x474F4C53) ///'SLOG'
#define WARM_BOOT_TAG_ADMIN           (0x4E4D4441) ///'ADMN'
#define WARM_BOOT_TAG_PLACECTRL       (0x4C544350) ///'PCTL'
#define WARM_BOOT_TAG_RUMI            (0x494D5552) ///'RUMI'
#define WARM_BOOT_TAG_P2L             (0x4C325020) ///' P2L'
#define WARM_BOOT_TAG_BUFMGR          (0x52474D42) ///'BMGR'
#define WARM_BOOT_TAG_EXTRA           (0x41525458) ///'XTRA'

/// Warm Boot Statistics backup Size definition
#define WARM_BOOT_STS_SIZE_HOST       (  12 * KBYTE)
#define WARM_BOOT_STS_SIZE_SYSINFO    (512)
#define WARM_BOOT_STS_SIZE_FTL        (   8 * KBYTE) // 16K
#define WARM_BOOT_STS_SIZE_SSLOG      ( 576 * KBYTE)
#define WARM_BOOT_STS_SIZE_ADMIN      (  20 * KBYTE)
#define WARM_BOOT_STS_SIZE_PLACECTRL  (   4 * KBYTE)
#define WARM_BOOT_STS_SIZE_RUMI       (512)
#define WARM_BOOT_STS_SIZE_P2L        ( 800 * KBYTE)
#define WARM_BOOT_STS_SIZE_BUFMGR     (512)
#define WARM_BOOT_STS_SIZE_EXTRA      (  20 * KBYTE)

/// Warm Boot Attribute
#define WARM_BOOT_ATTR_RESET          (B_0)
#define WARM_BOOT_ATTR_OTF            (B_1)
#define WARM_BOOT_ATTR_RECOVERY       (B_2)


/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

typedef void (*WarmBootHandler_t)(void*);
typedef struct
{
    WarmBootHandler_t fptr;
    uint32_t          attr;
} WarmBootFuncTbl_t;

typedef struct
{
    uint32_t tag;
    uint32_t size;
} WarmBootStsTable_t;

#define MAX_CORE_COUNT         (10)
#define MAX_BACKUP_COUNT       (32)

typedef enum AdminBackUpType_t
{
    cAdminBackUp_InfoPage = 0,
    cAdminBackUp_NumberOfTypes,
} AdminBackUpType_t;
COMPILE_ASSERT(cAdminBackUp_NumberOfTypes < MAX_BACKUP_COUNT, "Check the size of structure!");

typedef enum FeBackUpType_t
{
    cFeBackUp_InfoPage = 0,
    cFeBackUp_NvmeHba,
    cFeBackUp_FwCommitCommand,
    cFeBackUp_NumberOfTypes,
} FeBackUpType_t;
COMPILE_ASSERT(cFeBackUp_NumberOfTypes < MAX_BACKUP_COUNT, "Check the size of structure!");

typedef enum HostBackUpType_t
{
    cHostBackUp_FQMap = 0,
    cHostBackUp_NumberOfTypes,
} HostBackUpType_t;
COMPILE_ASSERT(cHostBackUp_NumberOfTypes < MAX_BACKUP_COUNT, "Check the size of structure!");

typedef enum BeBackUpType_t
{
    cBeBackUp_Unknown = 0,
    cBeBackUp_NumberOfTypes,
} BeBackUpType_t;
COMPILE_ASSERT(cBeBackUp_NumberOfTypes < MAX_BACKUP_COUNT, "Check the size of structure!");

typedef enum LutBackUpType_t
{
    cLutBackUp_SysInfo = 0,
    cLutBackUp_Ftl,
    cLutBackUp_SsLog,
    cLutBackUp_NumberOfTypes,
} LutBackUpType_t;
COMPILE_ASSERT(cLutBackUp_NumberOfTypes < MAX_BACKUP_COUNT, "Check the size of structure!");

typedef enum BufferBackUpType_t
{
    cBufferBackUp_BufMgr = 0,
    cBufferBackUp_ReclainUnitMgr,
    cBufferBackUp_PlmCtrl,
    cBufferBackUp_P2L,
    cBufferBackUp_NumberOfTypes,

} BufferBackUpType_t;
COMPILE_ASSERT(cBufferBackUp_NumberOfTypes < MAX_BACKUP_COUNT, "Check the size of structure!");

typedef enum ExtraBackUpType_t
{
    cExtraBackUp_MI = 0,
    cExtraBackUp_NumberOfTypes,
} ExtraBackUpType_t;
COMPILE_ASSERT(cExtraBackUp_NumberOfTypes < MAX_BACKUP_COUNT, "Check the size of structure!");

typedef union
{
    uint8_t all[8];
    struct{
        uint32_t entryCount;
        uint32_t serviceCount;
    };
} WarmBootBackUpCount_t;
COMPILE_ASSERT(sizeof(WarmBootBackUpCount_t) == 8, "Check the size of structure!");

typedef union
{
    uint8_t all[32];
    struct{
        uint32_t validTag;
        uint32_t crc32;
        uint32_t statusTag;
    };
} WarmBootStsHdr;
COMPILE_ASSERT(sizeof(WarmBootStsHdr) == 32, "Check the size of structure!");

typedef union
{
    uint8_t all[16];
    struct{
        uint32_t validTag;
        uint32_t addr;
        uint32_t size;
        uint32_t crc32;
    };
} WarmBootBackUpEntry_t;
COMPILE_ASSERT(sizeof(WarmBootBackUpEntry_t) == 16, "Check the size of structure!");

typedef union
{
    uint8_t all[6144];
    struct{
        WarmBootStsHdr        Hdr;
        WarmBootBackUpCount_t section[MAX_CORE_COUNT];
        WarmBootBackUpEntry_t entry[MAX_CORE_COUNT][MAX_BACKUP_COUNT];
    };
} WarmBootStatistics_t;
COMPILE_ASSERT(sizeof(WarmBootStatistics_t) == 6144, "Check the size of structure!");

void WarmBoot_OneTimeInit(const WarmBootFuncTbl_t* loadTbl, const WarmBootFuncTbl_t* storeTbl, const WarmBootStsTable_t* statusTbl, uint32_t entryNum, uint32_t bootMode);
void WarmBoot_StoreStaticArea(uint32_t cpuFunc, uint8_t bootMode);
void WarmBoot_LoadFromStaticArea(uint32_t cpuFunc);
void WarmBoot_ResetBootMode(uint32_t bootMode, uint32_t bootState);
