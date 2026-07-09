// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to writtenF
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file FclLibFlc.h
*
* <MdlFLC(Middle Flash Linked List Contoller)>
*
***********************************************************************************/

#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#if (_CLUSTER_ != CLUSTER_ID2)
#include "MemoryMapR8.h"
#endif
#include "HalFlc.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define NUM_OF_WR_SEG      (CORE_NUM_PER_CPU)                ///< number of write segment (To Flash)
#define NUM_OF_RD_SEG      (CORE_NUM_PER_CPU)                ///< number of read segment (From Flash)

//#define GET_FLC_SEG(type)                               ((NUM_OF_WR_SEG*type)+_CORE_ + HalCpu_GetClusterId() * CORE_NUM_PER_CPU)
#define GET_FLC_SEG(type)                               ((NUM_OF_WR_SEG*type)+_CORE_)
#define HWLL_SEG_INDEX                                  (cFlcSegmentNum12 + _CORE_)

#if LOADER == DISABLE
    #define SSD_TOTAL_NUM                                   0x00006000 //0x00010000//0x00008000
    #define READ_SSD_NUM_PER_CORE                           0x00001000 //0x00002000//0x00001000
    #define WRITE_SSD_NUM_PER_CORE                          0x00001000 //0x00002000//0x00001000
#else
    #define SSD_TOTAL_NUM                                   0x00001000 //0x00008000
    #define READ_SSD_NUM_PER_CORE                           0x00000200 //0x00001000
    #define WRITE_SSD_NUM_PER_CORE                          0x00000200 //0x00001000
#endif
#define SSD_MEMORY_SIZE                                 (SSD_TOTAL_NUM * sizeof(FlcSsdEntry_t))

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/// @brief FLC segment information
typedef struct
{
    uint32_t startSsdIndex;     ///< Start SSD index
    uint32_t endSsdIndex;       ///< End SSD index
    uint32_t curSsdIndex;       ///< Current SSD index
} FclLibFlcSegInfo_t;

/// @brief FLC top information
typedef struct
{
    uint64_t        ssdTableStartAddr;         ///< SSD table start address
} FlcTopInfo_t;

/// @brief FLC information
typedef struct
{
    uint64_t        ssdTableStartAddr;           ///< SSD table start address
    uint64_t        ssdTableEndAddr;             ///< SSD table end address
    uint32_t        ssdTotalNum;                 ///< ssd total count
    uint32_t        hwllRdSsdNumPerCore;          ///< ssd write count
    uint32_t        readSsdNumPerCore;           ///< ssd read count
    uint32_t        writeSsdNumPerCore;          ///< ssd write count
    FclLibFlcSegInfo_t    wrSeg;                 ///< Write segment information
    FclLibFlcSegInfo_t    rdSeg;                 ///< SSD Read segment information
    FclLibFlcSegInfo_t    hwllRdSeg;             ///< HWLL Read segment information
} FclLibFlcInfo_t;

/// @brief segment mode
typedef enum
{
    cFlcSegWriteMode = 0,       ///< Write to Flash
    cFlcSegReadMode,            ///< Read from Flash
    cFlcSegOperateEnd           ///< operate End
} FclLibFlcSegType_t;
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    @brief One-time initialization of Flash Link Controller.\n

    @param[in]  ssdStartAddr      ssd start address.
    @param[in]  ssdTotalCount     ssd total count.
    @param[in]  wrSsdNumPerCore   Set write SSD number per core or per segment.
    @param[in]  rdSsdNumPerCore   Set read SSD number per core or per segment.

    @return                       none
**/
//-----------------------------------------------------------------------------
void FclLib_FlcOneTimeInit(uint64_t ssdStartAddr, uint32_t ssdTotalNum, uint32_t wrSsdNumPerCore, uint32_t rdSsdNumPerCore);

//-----------------------------------------------------------------------------
/**
    @brief Set FLC SSD.

    @param[in]  segType             segment type
    @param[in]  pbuffList           Addr buffer list
    @param[in]  entryCount          usage of ssd entry

    @return                         ssdIndex
**/
//-----------------------------------------------------------------------------
uint32_t FclLib_FlcSetSsd(FclLibFlcSegType_t segType, uint32_t* pbuffList);

//-----------------------------------------------------------------------------
/**
    @brief Set FLC SSD by Au.

    @param[in]  segType             segment type
    @param[in]  pbuffList           Addr buffer list
    @param[in]  entryCount          usage of ssd entry

    @return                         ssdIndex
**/
//-----------------------------------------------------------------------------
uint32_t FclLib_FlcSetSsdAu(FclLibFlcSegType_t segType, uint32_t* pbuffList, uint8_t AuIdx, uint8_t AuOffset, uint16_t AuSize);

//-----------------------------------------------------------------------------
/**
    @brief Setup FLC SSD Table.

    @param[in]  wrSsdNumPerCore       ssd write count Per Core
    @param[in]  rdSsdNumPerCore       ssd read count Per Core

    @return                        None
**/
//-----------------------------------------------------------------------------
void FclLib_SetupFlcSsdTable(uint16_t wrSsdNumPerCore,uint16_t rdSsdNumPerCore);

//-----------------------------------------------------------------------------
/**
    @brief Dump FLC information.

    @param[in]                  None

    @return                     None
**/
//-----------------------------------------------------------------------------
void FclLib_FlcDumpInfo(void);
