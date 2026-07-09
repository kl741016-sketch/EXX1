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

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe Admin Command structure - Get Lba Status
typedef  struct
{
    AdminCommandCommon_t DW9_0;  ///< DW9..0
    uint64_t sLba;               ///< Starting LBA (DW11..DW10)
    uint32_t maxNum;             ///< Maximun Number of Dwords (DW12)
    uint32_t rangeLength :16;    ///< Range Length (DW13 bits[15:00])
    uint32_t rsvd23_16   : 8;    ///< Reserved (DW13 bits[23:16])
    uint32_t actionType  : 8;    ///< Action Type (DW13 bits[31:24])
    uint32_t reserved14[2];      ///< DW15..14
} NvmeAdminGetLbaStatus_t;
COMPILE_ASSERT(sizeof(NvmeAdminGetLbaStatus_t)==64, "NVMe command size shall be 64");


typedef struct LbaRangeDescript_t{
    uint64_t RSLBAL;                  /// Range Starting LBA (RSLBA):
    uint32_t RNLB;                    /// Range Number of Logical Blocks (RNLB)
    uint32_t rsvd15_12;
}LbaRangeDescript_t;

/// @brief NVMe Admin Get Log Page - Lba Status Information (Log Identifier 0Eh)
typedef struct
{
    uint32_t lbaStatusLength;          /// LBA Status Log Page Length (LSLPLEN)
    uint32_t NLSLNE;                   /// Number of LBA Status Log Namespace Elements (NLSLNE):
    uint32_t ESTULB;                   /// Estimate of Unrecoverable Logical Blocks (ESTULB)
    uint16_t rsvd13_12;
    uint16_t LSGC;                     /// LBA Status Generation Counter (LSGC)
                                       /// LBA Status Log Namespace Element List
    uint32_t NEID;                     /// Namespace Element Identifier (NEID)
    uint32_t NLRD;                     /// Number of LBA Range Descriptors (NLRD)
    uint8_t  RATYPE;                   /// Recommended Action Type (RATYPE)
    uint8_t  rsvd_15_9[7];
    LbaRangeDescript_t LbaRange[100];  /// LBA Range Descriptor

} LogPageLbaStatusInfo_t;
COMPILE_ASSERT(sizeof(LogPageLbaStatusInfo_t) < (128*1024), " Lba Status Information Log Entry size shall be 128k");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------



//-----------------------------------------------------------------------------
/**
    @brief Get log page - Lba Status Information
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t GetLogPageLbaStatusInfo(HostAdminCmdCtx_t* pHostCmd, LogPageLbaStatusInfo_t* pLogPage, uint64_t transferSize);
