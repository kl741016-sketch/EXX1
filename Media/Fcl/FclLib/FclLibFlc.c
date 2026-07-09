// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file FclLibFlc.c
*
* <MdlFLC(Middle Flash Linked List Contoller) control API codes>
*
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalCpu.h"
#include "MemIo.h"
//#include "FclLibFlc.h"
#include "Media.h"
#include "MediaSsdMgr.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Function Proto-type Without Header Include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief One-time initialization of Flash Link Controller.\n

    @param[in]  ssdStartAddr      ssd start address
    @param[in]  ssdTotalCount     ssd total count
    @param[in]  wrSsdNumPerCore   Set write SSD number per core or per segment.
    @param[in]  rdSsdNumPerCore   Set read SSD number per core or per segment.

    @return                       error code
**/
//-----------------------------------------------------------------------------
void FclLib_FlcOneTimeInit(uint64_t ssdStartAddr, uint32_t ssdTotalNum, uint32_t wrSsdNumPerCore, uint32_t rdSsdNumPerCore)
{
    MEM_CLR(&gFcl.flcTopInfo, sizeof(FclLibFlcInfo_t));
    gFcl.flcTopInfo.ssdTableStartAddr   = ssdStartAddr;
    gFcl.flcTopInfo.ssdTotalNum         = ssdTotalNum;
    gFcl.flcTopInfo.ssdTableEndAddr     = gFcl.flcTopInfo.ssdTableStartAddr + (sizeof(FlcSsdEntry_t) * gFcl.flcTopInfo.ssdTotalNum);
    gFcl.flcTopInfo.writeSsdNumPerCore  = wrSsdNumPerCore;
    gFcl.flcTopInfo.readSsdNumPerCore   = rdSsdNumPerCore;
    gFcl.flcTopInfo.hwllRdSsdNumPerCore = rdSsdNumPerCore;
    HalFlc_Reset(ENABLE);
    HalFlc_Reset(DISABLE);

    FlcSsdTblConfig_t configParam;
    configParam.fields.rdSsdTableAddr   = ssdStartAddr;
    configParam.fields.wrSsdTableAddr   = ssdStartAddr;
    configParam.fields.entrySizeMode    = ((SSD_FETCHER_4_DW_MODE) ? cFlcSsdEntrySize4Dw : cFlcSsdEntrySize3Dw);
    configParam.fields.addrModeEnh      = cFlcSsdAddrMode32bits;
    configParam.fields.endAddrMode      = 1;
    configParam.fields.lenMode          = 0;
    configParam.fields.rdCounter        = 0;
    configParam.fields.wrCounter        = 0;
    HalFlc_InitSsdTable(&configParam);
}

//-----------------------------------------------------------------------------
/**
    @brief Set FLC SSD.

    @param[in]  segType             segment type
    @param[in]  pbuffList           Addr buffer list
    @param[in]  entryCount          usage of ssd entry

    @return                         None
**/
//-----------------------------------------------------------------------------
uint32_t FclLib_FlcSetSsd(FclLibFlcSegType_t segType, uint32_t* pbuffList)
{
    SparseBufferList_t* pSparseBufferList;
    FclLibFlcSegInfo_t* pSegInfo;
    FlcSsdEntry_t*      pSsd;
    uint32_t            ssdIndex;

    pSparseBufferList = (SparseBufferList_t*) pbuffList;
    pSegInfo          = (segType == cFlcSegWriteMode) ? (&gFcl.flcTopInfo.wrSeg) : (&gFcl.flcTopInfo.rdSeg);
    ssdIndex          = pSegInfo->curSsdIndex;

    // D_PRINTF("-- SSD info start\n");
    pSsd = (FlcSsdEntry_t*)(gFcl.flcTopInfo.ssdTableStartAddr + (sizeof(FlcSsdEntry_t) * (pSegInfo->curSsdIndex)));
    // pSsd->SUBSEG_STARTADDR0 = (uint32_t)(pSparseBufferList->startAddrBufferList >> 2);
    // pSsd->SUBSEG_ENDADDR0   = (uint32_t)(pSparseBufferList->endAddrBufferList   >> 2); //HW always works in Word(4 bytes) mode

    MediaSsdMgr_SetSsd(pSsd, (uint64_t)(pSparseBufferList->startAddrBufferList), (uint64_t)(pSparseBufferList->endAddrBufferList));
    // D_PRINTF("HW CachIdx|%X addrS|%X data|%X addrE|%X NIdx|%d\n", pSegInfo->curSsdIndex, pSsd->SUBSEG_STARTADDR0, *(uint32_t*)(pSsd->SUBSEG_STARTADDR0 << 2), pSsd->SUBSEG_ENDADDR0, pSsd->NEXTSSD_INDEX);

    if (++pSegInfo->curSsdIndex > pSegInfo->endSsdIndex)
    {
         pSegInfo->curSsdIndex = pSegInfo->startSsdIndex;
    }

    // D_PRINTF("--SSD info end\n");

    return ssdIndex;
}

//-----------------------------------------------------------------------------
/**
    @brief Set FLC SSD BY Au.

    @param[in]  segType             segment type
    @param[in]  pbuffList           Addr buffer list
    @param[in]  entryCount          usage of ssd entry

    @return                         None
**/
//-----------------------------------------------------------------------------
uint32_t FclLib_FlcSetSsdAu(FclLibFlcSegType_t segType, uint32_t* pbuffList, uint8_t AuIdx, uint8_t AuOffset, uint16_t AuSize)
{
    SparseBufferList_t  *pSparseBufferList,pSparseBufferListAu;
    FclLibFlcSegInfo_t  *pSegInfo;
    FlcSsdEntry_t       *pSsd;
    uint32_t            ssdIndex;

    pSparseBufferList = (SparseBufferList_t*) pbuffList;
    pSegInfo          = (segType == cFlcSegWriteMode) ? (&gFcl.flcTopInfo.wrSeg) : (&gFcl.flcTopInfo.rdSeg);
    ssdIndex          = pSegInfo->curSsdIndex;

    pSparseBufferListAu.startAddrBufferList = pSparseBufferList->startAddrBufferList + AuIdx * AuSize;
    pSparseBufferListAu.endAddrBufferList   = pSparseBufferListAu.startAddrBufferList + AuOffset * AuSize;

    // D_PRINTF("-- SSD info start\n");
    pSsd = (FlcSsdEntry_t*)(gFcl.flcTopInfo.ssdTableStartAddr + (sizeof(FlcSsdEntry_t) * (pSegInfo->curSsdIndex)));

    MediaSsdMgr_SetSsd(pSsd, (uint64_t)(pSparseBufferListAu.startAddrBufferList), (uint64_t)(pSparseBufferListAu.endAddrBufferList));
    // D_PRINTF("HW AUSIZE|%d CachIdx|%X addrS|%X data|%X addrE|%X NIdx|%d\n", AuSize, pSegInfo->curSsdIndex, pSsd->SUBSEG_STARTADDR0, *(uint32_t*)(pSsd->SUBSEG_STARTADDR0 << 2), pSsd->SUBSEG_ENDADDR0, pSsd->NEXTSSD_INDEX);
    if (++pSegInfo->curSsdIndex > pSegInfo->endSsdIndex)
    {
        pSegInfo->curSsdIndex = pSegInfo->startSsdIndex;
    }


    // D_PRINTF("--SSD info end\n");

    return ssdIndex;
}

//-----------------------------------------------------------------------------
/**
    @brief Setup FLC SSD Table.

    @param[in]  wrSsdNumPerCore       ssd write count Per Core
    @param[in]  rdSsdNumPerCore       ssd read count Per Core

    @return                        None
**/
//-----------------------------------------------------------------------------
void FclLib_SetupFlcSsdTable(uint16_t wrSsdNumPerCore,uint16_t rdSsdNumPerCore)
{
    uint16_t idx;
    FlcSsdEntry_t* pSsd;
    uint16_t coreId = HalCpu_GetCoreId();
    uint16_t coreOfst = (coreId == 3) ? 2 : coreId; // Media core 0, 1 ,3

    gFcl.flcTopInfo.wrSeg.startSsdIndex = wrSsdNumPerCore * coreOfst;
    gFcl.flcTopInfo.wrSeg.curSsdIndex = gFcl.flcTopInfo.wrSeg.startSsdIndex;
    gFcl.flcTopInfo.wrSeg.endSsdIndex = gFcl.flcTopInfo.wrSeg.startSsdIndex + (wrSsdNumPerCore - 1);
    HalFlc_SetCurSsdPtrPerSeg(coreId, gFcl.flcTopInfo.wrSeg.startSsdIndex);
    HalFlc_SetXferOffsetPerSeg(coreId, 0);

    gFcl.flcTopInfo.rdSeg.startSsdIndex = ((rdSsdNumPerCore * coreOfst) + (wrSsdNumPerCore * _MEDI_CORES_));
    gFcl.flcTopInfo.rdSeg.curSsdIndex = gFcl.flcTopInfo.rdSeg.startSsdIndex;
    gFcl.flcTopInfo.rdSeg.endSsdIndex = gFcl.flcTopInfo.rdSeg.startSsdIndex + (rdSsdNumPerCore - 1);
    HalFlc_SetCurSsdPtrPerSeg((coreId + NUM_OF_WR_SEG), gFcl.flcTopInfo.rdSeg.startSsdIndex);
    HalFlc_SetXferOffsetPerSeg((coreId + NUM_OF_WR_SEG), 0);

    // For HWLL SSD configuration from segment12 to segment15
    // gFcl.flcTopInfo.hwllRdSeg.startSsdIndex = ((rdSsdNumPerCore * coreId) + (rdSsdNumPerCore * cFlcSegmentNum12));
    // gFcl.flcTopInfo.hwllRdSeg.curSsdIndex = gFcl.flcTopInfo.hwllRdSeg.startSsdIndex;
    // gFcl.flcTopInfo.hwllRdSeg.endSsdIndex = gFcl.flcTopInfo.hwllRdSeg.startSsdIndex + (rdSsdNumPerCore - 1);
    // HalFlc_SetCurSsdPtrPerSeg((coreId + cFlcSegmentNum12), gFcl.flcTopInfo.hwllRdSeg.startSsdIndex);
    // HalFlc_SetXferOffsetPerSeg((coreId + cFlcSegmentNum12), 0);

    // Set Write Ssd Per Core
    pSsd = (FlcSsdEntry_t*)(gFcl.flcTopInfo.ssdTableStartAddr + (sizeof(FlcSsdEntry_t) * (gFcl.flcTopInfo.wrSeg.startSsdIndex)));
    MediaSsdMgr_InitSsd(pSsd, wrSsdNumPerCore);

    // Set Read Ssd Per Core
    pSsd = (FlcSsdEntry_t*)(gFcl.flcTopInfo.ssdTableStartAddr + (sizeof(FlcSsdEntry_t) * (gFcl.flcTopInfo.rdSeg.startSsdIndex)));
    MediaSsdMgr_InitSsd(pSsd, rdSsdNumPerCore);

    // for (idx = 0; idx < wrSsdNumPerCore; ++idx)
    // {
    //     pSsd = (FlcSsdEntry_t*)(gFcl.flcTopInfo.ssdTableStartAddr + (sizeof(FlcSsdEntry_t) * (gFcl.flcTopInfo.wrSeg.startSsdIndex + idx)));

    //     if (idx == (wrSsdNumPerCore - 1))
    //     {
    //         pSsd->NEXTSSD_INDEX = gFcl.flcTopInfo.wrSeg.startSsdIndex;
    //     }
    //     else
    //     {
    //         pSsd->NEXTSSD_INDEX = gFcl.flcTopInfo.wrSeg.startSsdIndex + (idx + 1);
    //     }
    // }

    // for (idx = 0; idx < rdSsdNumPerCore; ++idx)
    // {
    //     pSsd = (FlcSsdEntry_t*)(gFcl.flcTopInfo.ssdTableStartAddr + (sizeof(FlcSsdEntry_t) * (gFcl.flcTopInfo.rdSeg.startSsdIndex + idx)));

    //     if (idx == (rdSsdNumPerCore - 1))
    //     {
    //         pSsd->NEXTSSD_INDEX = gFcl.flcTopInfo.rdSeg.startSsdIndex;
    //     }
    //     else
    //     {
    //         pSsd->NEXTSSD_INDEX = gFcl.flcTopInfo.rdSeg.startSsdIndex + (idx + 1);
    //     }
    // }

    // // Workaroud for HWLL zero read to aviod the track error on program descriptor when program mixed with zero read descriptor, but this will cause the wrong data programmed into NAND.
    // uint32_t buffer = (uint32_t)MEM_AllocBuffer(AU_SIZE, sizeof(uint32_t));

    // if (buffer == 0)
    // {
    //     Debug_Log(cLogMedia, cLogInfo, ("HWLL read SSD allocate memory fail!!\n"));
    //     ASSERT(FALSE);
    // }

    // pSsd = (FlcSsdEntry_t*)(gFcl.flcTopInfo.ssdTableStartAddr + (sizeof(FlcSsdEntry_t) * gFcl.flcTopInfo.hwllRdSeg.startSsdIndex));
    // pSsd->SUBSEG_STARTADDR0 = buffer >> 2;
    // pSsd->SUBSEG_ENDADDR0   = ((buffer + AU_SIZE) >> 2);
    // pSsd->NEXTSSD_INDEX     = gFcl.flcTopInfo.hwllRdSeg.startSsdIndex;
}

//-----------------------------------------------------------------------------
/**
    @brief Dump FLC information.

    @param[in]                  None

    @return                     None
**/
//-----------------------------------------------------------------------------
void FclLib_FlcDumpInfo(void)
{
    uint16_t coreId;
    coreId = (uint16_t)HalCpu_GetCoreId();
    Debug_Log(cLogMedia, cLogInfo, ("##:: [FLC INFO] ::##\n"));
    Debug_Log(cLogMedia, cLogInfo, ("SsdTableStartAddr: %X\n", (uint32_t)(gFcl.flcTopInfo.ssdTableStartAddr)));
    Debug_Log(cLogMedia, cLogInfo, ("SsdTableEndAddr:   %X\n", (uint32_t)(gFcl.flcTopInfo.ssdTableEndAddr)));
    Debug_Log(cLogMedia, cLogInfo, ("Total segment:     %X\n", gFcl.flcTopInfo.ssdTotalNum));
    FlcSsdEntry_t* pSsd;
    uint32_t ssdIndex;
    uint32_t segIdx;
    uint32_t subSegIdx;

    // for (segIdx = cFlcSegmentNum00; segIdx < cFlcSegmentNum04; segIdx++)
    // {
    //     Debug_Log(cLogMedia, cLogInfo, ("Write Segment:%X\n", segIdx));
    //
    //     for (subSegIdx = 0; subSegIdx < WRITE_SSD_NUM_PER_CORE; subSegIdx++)
    //     {
    //         ssdIndex = segIdx * WRITE_SSD_NUM_PER_CORE + subSegIdx;
    //         pSsd = (FlcSsdEntry_t*)(gFcl.flcTopInfo.ssdTableStartAddr + (sizeof(FlcSsdEntry_t) * (ssdIndex)));
    //         Debug_Log(cLogMedia, cLogInfo, ("SubSegment:%X,start:%X,end:%X,next:%X\n", ssdIndex,pSsd->SUBSEG_STARTADDR0,pSsd->SUBSEG_ENDADDR0,pSsd->NEXTSSD_INDEX));
    //     }
    // }
    //
    // for (segIdx = cFlcSegmentNum04; segIdx < cFlcSegmentNum08; segIdx++)
    // {
    //     Debug_Log(cLogMedia, cLogInfo, ("Read Segment:%X\n", segIdx));
    //
    //     for (subSegIdx = 0; subSegIdx < READ_SSD_NUM_PER_CORE; subSegIdx++)
    //     {
    //         ssdIndex = segIdx * WRITE_SSD_NUM_PER_CORE + subSegIdx;
    //         pSsd = (FlcSsdEntry_t*)(gFcl.flcTopInfo.ssdTableStartAddr + (sizeof(FlcSsdEntry_t) * (ssdIndex)));
    //         Debug_Log(cLogMedia, cLogInfo, ("SubSegment:%X,start:%X,end:%X,next:%X\n", ssdIndex,pSsd->SUBSEG_STARTADDR0,pSsd->SUBSEG_ENDADDR0,pSsd->NEXTSSD_INDEX));
    //     }
    // }
    //
    // for (segIdx = cFlcSegmentNum08; segIdx < cFlcSegmentNum12; segIdx++)
    // {
    //     Debug_Log(cLogMedia, cLogInfo, ("No use Segment:%X\n", segIdx));
    //
    //     for (subSegIdx = 0; subSegIdx < READ_SSD_NUM_PER_CORE; subSegIdx++)
    //     {
    //         ssdIndex = segIdx * READ_SSD_NUM_PER_CORE + subSegIdx;
    //         pSsd = (FlcSsdEntry_t*)(gFcl.flcTopInfo.ssdTableStartAddr + (sizeof(FlcSsdEntry_t) * (ssdIndex)));
    //         Debug_Log(cLogMedia, cLogInfo, ("SubSegment:%X,start:%X,end:%X,next:%X\n", ssdIndex,pSsd->SUBSEG_STARTADDR0,pSsd->SUBSEG_ENDADDR0,pSsd->NEXTSSD_INDEX));
    //     }
    // }
    //
    // for (segIdx = cFlcSegmentNum12; segIdx < cFlcSegmentNumEnd; segIdx++)
    // {
    //     Debug_Log(cLogMedia, cLogInfo, ("HWLL Read Segment:%X\n", segIdx));
    //
    //     for (subSegIdx = 0; subSegIdx < READ_SSD_NUM_PER_CORE; subSegIdx++)
    //     {
    //         ssdIndex = segIdx * READ_SSD_NUM_PER_CORE + subSegIdx;
    //         pSsd = (FlcSsdEntry_t*)(gFcl.flcTopInfo.ssdTableStartAddr + (sizeof(FlcSsdEntry_t) * (ssdIndex)));
    //         Debug_Log(cLogMedia, cLogInfo, ("SubSegment:%X,start:%X,end:%X,next:%X\n", ssdIndex,pSsd->SUBSEG_STARTADDR0,pSsd->SUBSEG_ENDADDR0,pSsd->NEXTSSD_INDEX));
    //     }
    // }
}
