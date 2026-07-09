// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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

#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "UncTable.h"

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Macros:
//-----------------------------------------------------------------------------
#define UNC_TBL_GET_IDX(T, P)      (P - &T->node[0])
#define UNC_TBL_GET_NODE(T, I)     (&T->node[I])
#define UNC_TBL_GET_INS(P, I)      (P->node[I])

//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
static  void            UncTbl_Node_Insert(uint32_t pool, tUNCTblNode* pNode, uint16_t prevIdx, uint16_t nextIdx, uint16_t nsId);
static  tUNCTblNode*    UncTbl_Node_Delete(uint32_t pool, tUNCTblNode* pNode, uint16_t prevIdx, uint16_t nsId);
static  tUNCTblNode*    UncTbl_Node_Search(uint32_t laa, uint16_t* prevIdx, uint16_t nsId);
static  void            UncTbl_Node_Location(uint32_t laa, uint16_t *prevIdx, uint16_t* nextIdx, uint16_t nsId);

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
//#define WORD_MASK    (0xFFFF)


//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
const uint32_t gSLaaMask[32] = {0xFFFFFFFF & CACHE_BMP_ALL_VALID, 0xFFFFFFFE & CACHE_BMP_ALL_VALID,
                                   0xFFFFFFFC & CACHE_BMP_ALL_VALID, 0xFFFFFFF8 & CACHE_BMP_ALL_VALID,
                                   0xFFFFFFF0 & CACHE_BMP_ALL_VALID, 0xFFFFFFE0 & CACHE_BMP_ALL_VALID,
                                   0xFFFFFFC0 & CACHE_BMP_ALL_VALID, 0xFFFFFF80 & CACHE_BMP_ALL_VALID,
                                   0xFFFFFF00 & CACHE_BMP_ALL_VALID, 0xFFFFFE00 & CACHE_BMP_ALL_VALID,
                                   0xFFFFFC00 & CACHE_BMP_ALL_VALID, 0xFFFFF800 & CACHE_BMP_ALL_VALID,
                                   0xFFFFF000 & CACHE_BMP_ALL_VALID, 0xFFFFE000 & CACHE_BMP_ALL_VALID,
                                   0xFFFFC000 & CACHE_BMP_ALL_VALID, 0xFFFF8000 & CACHE_BMP_ALL_VALID,
                                   0xFFFF0000 & CACHE_BMP_ALL_VALID, 0xFFFE0000 & CACHE_BMP_ALL_VALID,
                                   0xFFFC0000 & CACHE_BMP_ALL_VALID, 0xFFF80000 & CACHE_BMP_ALL_VALID,
                                   0xFFF00000 & CACHE_BMP_ALL_VALID, 0xFFE00000 & CACHE_BMP_ALL_VALID,
                                   0xFFC00000 & CACHE_BMP_ALL_VALID, 0xFF800000 & CACHE_BMP_ALL_VALID,
                                   0xFF000000 & CACHE_BMP_ALL_VALID, 0xFE000000 & CACHE_BMP_ALL_VALID,
                                   0xFC000000 & CACHE_BMP_ALL_VALID, 0xF8000000 & CACHE_BMP_ALL_VALID,
                                   0xF0000000 & CACHE_BMP_ALL_VALID, 0xE0000000 & CACHE_BMP_ALL_VALID,
                                   0xC0000000 & CACHE_BMP_ALL_VALID, 0x80000000 & CACHE_BMP_ALL_VALID};

const uint32_t gELaaMask[32] = {0x00000001 & CACHE_BMP_ALL_VALID, 0x00000003 & CACHE_BMP_ALL_VALID,
                                   0x00000007 & CACHE_BMP_ALL_VALID, 0x0000000F & CACHE_BMP_ALL_VALID,
                                   0x0000001F & CACHE_BMP_ALL_VALID, 0x0000003F & CACHE_BMP_ALL_VALID,
                                   0x0000007F & CACHE_BMP_ALL_VALID, 0x000000FF & CACHE_BMP_ALL_VALID,
                                   0x000001FF & CACHE_BMP_ALL_VALID, 0x000003FF & CACHE_BMP_ALL_VALID,
                                   0x000007FF & CACHE_BMP_ALL_VALID, 0x00000FFF & CACHE_BMP_ALL_VALID,
                                   0x00001FFF & CACHE_BMP_ALL_VALID, 0x00003FFF & CACHE_BMP_ALL_VALID,
                                   0x00007FFF & CACHE_BMP_ALL_VALID, 0x0000FFFF & CACHE_BMP_ALL_VALID,
                                   0x0001FFFF & CACHE_BMP_ALL_VALID, 0x0003FFFF & CACHE_BMP_ALL_VALID,
                                   0x0007FFFF & CACHE_BMP_ALL_VALID, 0x000FFFFF & CACHE_BMP_ALL_VALID,
                                   0x001FFFFF & CACHE_BMP_ALL_VALID, 0x003FFFFF & CACHE_BMP_ALL_VALID,
                                   0x007FFFFF & CACHE_BMP_ALL_VALID, 0x00FFFFFF & CACHE_BMP_ALL_VALID,
                                   0x01FFFFFF & CACHE_BMP_ALL_VALID, 0x03FFFFFF & CACHE_BMP_ALL_VALID,
                                   0x07FFFFFF & CACHE_BMP_ALL_VALID, 0x0FFFFFFF & CACHE_BMP_ALL_VALID,
                                   0x1FFFFFFF & CACHE_BMP_ALL_VALID, 0x3FFFFFFF & CACHE_BMP_ALL_VALID,
                                   0x7FFFFFFF & CACHE_BMP_ALL_VALID, 0xFFFFFFFF & CACHE_BMP_ALL_VALID};
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
//#define HBU_PER_MBU                     8 //(MBU_SIZE / HLBU_DATA_SIZE)     ///< number of HBUs per MBU
#define HBU_PER_MBU_MASK                (HBU_PER_MBU - 1)               ///< msak of HBU_PER_MBU number



//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
//tSI_PAYLOAD_UNCTBL*    gUncTblInfo;
DTCM_DATA uint32_t     gUnctSyncFlag[SUP_NUM_OF_NAMESPACES];
//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------



#if UNC_TABLE_ENABLE
//-----------------------------------------------------------------------------
/**
    ECCTable one time initializtion code

    @param[in]  initMode
**/
//-----------------------------------------------------------------------------
uint32_t UNCT_OneTimeInit(void)
{
    smUnctSyncFlag             = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&gUnctSyncFlag[0]);
    tUNCTblNode*    pUnctNode  = NULL;
    tUNCTblInfo*    pUnctTable = NULL;
    uint32_t        validTag   = FALSE;
    uint32_t        ret        = UNCT_NO_ERROR;
    uint16_t        nsId       = 0;
    uint16_t        currIdx;

    D_PRINTF("[UNCT] Unc Table one time init\n");
    gUncTblInfo  = (FullUncTable_t*) MEM_AllocSids(FULL_UNC_TBL_SIZE, 4);
    
    if (gUncTblInfo == NULL)
    {
        D_PRINTF("[UNCT] IDS ram not enough\n");
        ret = UNCT_ERR_NO_FREE_IDS;
        return ret;
    }
    else
    {
        D_PRINTF("[UNCT] addr|0x%08x \n", (uint32_t)gUncTblInfo);
        MEM_CLR(gUncTblInfo, sizeof(FullUncTable_t));
        validTag  = SYSINFO->d.UncTable.d.validTag;
    }
    
    if (validTag == SI_TAG_UNCTBL)
    {
        D_PRINTF("[UNCT] UncTable Valid\n");
        MEM_COPY(gUncTblInfo, &SYSINFO->d.UncTable, FULL_UNC_TBL_SIZE);

        for (nsId= 0; nsId < SUP_NUM_OF_NAMESPACES; nsId++)
        {
            pUnctTable = (tUNCTblInfo*)(&gUncTblInfo->d.uncTbl[nsId]);
            if (pUnctTable->brief.count[UNC_TBL_POOL_USED])
            {
                D_PRINTF("[UNCT] NSID[%d]", nsId);
                smUncTblFlag[nsId]          = TRUE;
                gUnctSyncFlag[nsId]         = TRUE;
                ret = UNCT_SYNC_ENABLE;
            }

            if (pUnctTable->brief.tail[UNC_TBL_POOL_FREE] != WORD_MASK)
            {
                if (pUnctTable->node[pUnctTable->brief.tail[UNC_TBL_POOL_FREE]].next  != UNCT_INDX_MASK)
                {
                    UNCT_Reset(pUnctTable);
                    ret = UNCT_SYNC_ENABLE;
                }
            }

            if (pUnctTable->brief.tail[UNC_TBL_POOL_USED] != WORD_MASK)
            {
                if (pUnctTable->node[pUnctTable->brief.tail[UNC_TBL_POOL_USED]].next  != UNCT_INDX_MASK)
                {
                    UNCT_Reset(pUnctTable);
                    ret = UNCT_SYNC_ENABLE;
                }
            }
        }
    }
    else
    {
        gUncTblInfo->d.validTag = SI_TAG_UNCTBL;
        //SYSINFO->d.UncTable.d.validTag = SI_TAG_UNCTBL;
        D_PRINTF("[UNCT] NO validTag %x\n",validTag);
        for (nsId= 0; nsId < SUP_NUM_OF_NAMESPACES; nsId++)
        {
            pUnctTable = (tUNCTblInfo*)(&gUncTblInfo->d.uncTbl[nsId]);
            UNCT_Reset(pUnctTable);
            smUncTblFlag[nsId]      = FALSE;
            gUnctSyncFlag[nsId]     = FALSE;    
        }
        
    }

    return ret;
}

void UNCT_Backend_Init(uint32_t nsId)
{
    tUNCTblInfo*    pUnctTable = NULL;
    uint8_t         idx        = 0;

    if (nsId == SUP_NUM_OF_NAMESPACES)
    {
        for (idx = 0; idx < SUP_NUM_OF_NAMESPACES; idx++)
        {
            pUnctTable = (tUNCTblInfo*)(&gUncTblInfo->d.uncTbl[idx]);
            UNCT_Reset(pUnctTable);
            smUncTblFlag[idx]      = FALSE;
            gUnctSyncFlag[idx]     = FALSE; 
        }
    }
    else
    {
        pUnctTable = (tUNCTblInfo*)(&gUncTblInfo->d.uncTbl[nsId]);
        UNCT_Reset(pUnctTable);
        smUncTblFlag[nsId]      = FALSE;
        gUnctSyncFlag[nsId]     = FALSE; 
    }
}


//-----------------------------------------------------------------------------
/**
    Reset ECCTable
**/
//-----------------------------------------------------------------------------
void UNCT_Reset(tUNCTblInfo* pUnctTable)
{
    uint32_t idx;
    MEM_CLR(pUnctTable, sizeof(tUNCTblInfo));

    for (idx = 0; idx < UNC_TBL_ENTRY_NUM - 1; idx++)
    {
        pUnctTable->node[idx].next = idx + 1;
    }

    pUnctTable->node[UNC_TBL_ENTRY_NUM - 1].next = UNCT_INDX_MASK; //WORD_MASK;

    pUnctTable->brief.count[UNC_TBL_POOL_FREE]   = UNC_TBL_ENTRY_NUM;
    pUnctTable->brief.count[UNC_TBL_POOL_USED]   = 0;
    pUnctTable->brief.head[UNC_TBL_POOL_FREE]    = 0;
    pUnctTable->brief.tail[UNC_TBL_POOL_FREE]    = UNC_TBL_ENTRY_NUM - 1;
    pUnctTable->brief.head[UNC_TBL_POOL_USED]    = pUnctTable->brief.tail[UNC_TBL_POOL_USED] = WORD_MASK;
    pUnctTable->brief.Media_Cnt=0;

    /*D_PRINTF(" Reset:H/T[%04x|%04x] NUM:%x\n",
              pUnctTable->brief.head[UNC_TBL_POOL_FREE],
              pUnctTable->brief.tail[UNC_TBL_POOL_FREE],
              UNC_TBL_ENTRY_NUM);*/
}

//-----------------------------------------------------------------------------
/**
    Insert ECCTable when uncorreatable error occurred

    @param[in]  lba
    @param[in]  len
    @param[in]  update flag

    @return     UNCT_NO_ERROR if no error
**/
//-----------------------------------------------------------------------------
uint32_t UNCT_Delete(uint64_t lba, uint32_t len, uint64_t nsLaaS, uint16_t nsId, uint16_t lbaf)
{
    
    tUNCTblInfo* pUnctTable = (tUNCTblInfo*)(&gUncTblInfo->d.uncTbl[nsId]);
    tUNCTblNode* pNode;
    uint32_t laa_start;
    uint32_t laa_end;
    uint32_t ret            = UNCT_NO_ERROR;
    uint16_t currIdx        = 0;
    uint16_t prevIdx        = 0;
    uint16_t bmp            = 0;
    uint8_t  laaMask        = _deviceDataFormatList[lbaf].cau_mask;
    uint8_t  laaShift       = _deviceDataFormatList[lbaf].cau_shift;

    if (pUnctTable->brief.count[UNC_TBL_POOL_USED] == 0)
    {
        ret = UNCT_ERR_NO_USED_ENTRY;
    }

    /*if (pUnctTable->brief.head[UNC_TBL_POOL_USED] > UNC_TBL_ENTRY_NUM)
    {
        ret = UNCT_ERR_INVALID_FIELD;
        //return ret;
    }*/

    laa_start = (lba >> laaShift)              + nsLaaS;
    laa_end   = ((lba + len - 1) >> laaShift)  + nsLaaS;

    pNode = UNC_TBL_GET_NODE(pUnctTable, pUnctTable->brief.head[UNC_TBL_POOL_USED]);

    if(pNode == NULL)
    {
        ret = UNCT_ERR_NULL;
        return ret;
    }


    if (pNode->laa > laa_end)
    {
        ret = UNCT_E_OUT_OF_RANGE;
    }

    pNode = UNC_TBL_GET_NODE(pUnctTable, pUnctTable->brief.tail[UNC_TBL_POOL_USED]);
    
    if (pNode->laa < laa_start)
    {
        ret = UNCT_S_OUT_OF_RANGE;
    }

    if (laa_start <  UNC_TBL_GET_NODE(pUnctTable, pUnctTable->brief.head[UNC_TBL_POOL_USED])->laa &&
        laa_end   >  UNC_TBL_GET_NODE(pUnctTable, pUnctTable->brief.tail[UNC_TBL_POOL_USED])->laa)
    {
        UNCT_Reset(pUnctTable);
        ret = UNCT_TOTAL_RESET;
    }

    if(ret)
    {
        return ret;
    }

    currIdx = pUnctTable->brief.head[UNC_TBL_POOL_USED];
    prevIdx = WORD_MASK;


    while (UNCT_WMASK_CHECK(currIdx))
    {
        pNode = UNC_TBL_GET_NODE(pUnctTable, currIdx);

        if (pNode->laa >= laa_start && pNode->laa <= laa_end)
        {

            if(lbaf > cDeviceDataFormatHost512BMeta8B)
            {
                bmp = BYTE_MASK;
            }
            else
            {
            if (pNode->laa == laa_start)
            {
                if (laa_start == laa_end)   bmp = gSLaaMask[lba & HBU_PER_MBU_MASK] & gELaaMask[(lba + len - 1) & HBU_PER_MBU_MASK];
                else                        bmp = gSLaaMask[lba & HBU_PER_MBU_MASK];
            }
            else if (pNode->laa == laa_end) bmp = gELaaMask[(lba + len - 1) & HBU_PER_MBU_MASK];
            else                            bmp = BYTE_MASK;
            }

            pNode->bmp &= ~bmp;

            if (pNode->bmp == 0)
            {
                currIdx = pNode->next;

                if((pNode->type == UNCT_NDTP_HOST) || (pNode->type == UNCT_NDTP_RMW))
                {
                    pUnctTable->brief.Media_Cnt--;
                }
                UncTbl_Node_Delete(UNC_TBL_POOL_USED, pNode, prevIdx, nsId);
                UncTbl_Node_Insert(UNC_TBL_POOL_FREE, pNode, pUnctTable->brief.tail[UNC_TBL_POOL_FREE], WORD_MASK, nsId);
                TraceLogWuncBmpInfo_t tLogWuncBmpInfo = {0};
                tLogWuncBmpInfo.lbaH          = U64_TO_U32_H(lba);
                tLogWuncBmpInfo.lbaL          = U64_TO_U32_L(lba);
                tLogWuncBmpInfo.bmp           = bmp;
                tLogWuncBmpInfo.action        = UNCT_DELETE;
                tLogWuncBmpInfo.nodeInfo.bmp  = pNode->bmp;
                tLogWuncBmpInfo.nodeInfo.laa  = pNode->laa;
                tLogWuncBmpInfo.nodeInfo.type = pNode->type;
                TRACELOG_RECORD_INFO(cTrHostWuncBmpInfo, &tLogWuncBmpInfo, sizeof(TraceLogWuncBmpInfo_t));
            }
            else
            {
                prevIdx = currIdx;
                currIdx = pNode->next;
            }
        }
        else
        {
            prevIdx = currIdx;
            currIdx = pNode->next;
        }
    }

    if (pUnctTable->brief.count[UNC_TBL_POOL_USED] == 0)
    { 
        smUncTblFlag[nsId]          = FALSE;
        gUnctSyncFlag[nsId]         = FALSE;
    }

    return ret;
}

//-----------------------------------------------------------------------------
/**
    Search ECCTable for host read command

    @param[in]  lba
    @param[in]  len

    @return     TRUE if hit ECCTable
                FALSE if no hit ECCTable
**/
//-----------------------------------------------------------------------------
uint32_t UNCT_Search(uint64_t lba, uint32_t len, uint64_t nsLaaS, uint32_t sLaa, uint16_t nsId, uint16_t lbaf, uint8_t type)
{
    tUNCTblInfo* pUnctTable = (tUNCTblInfo*)(&gUncTblInfo->d.uncTbl[nsId]);
    tUNCTblNode* pNode      = NULL;
    uint32_t laa;
    uint32_t laa_start;
    uint32_t laa_end;
    uint16_t prevIdx;
    uint16_t bmp;
    uint8_t  laaMask        = _deviceDataFormatList[lbaf].cau_mask;
    uint8_t  laaShift       = _deviceDataFormatList[lbaf].cau_shift;

    if (pUnctTable->brief.count[UNC_TBL_POOL_USED] == 0) return FALSE;

    if (type == UNCT_NDTP_RMW)
    {
        laa_start = sLaa + nsLaaS;
        laa_end   = (sLaa + len - 1) + nsLaaS;
    }
    else
    {
        laa_start = (lba >> laaShift)                 + nsLaaS;
        laa_end   = ((lba + len - 1) >> laaShift)     + nsLaaS;
    }

    pNode = UNC_TBL_GET_NODE(pUnctTable, pUnctTable->brief.head[UNC_TBL_POOL_USED]);

    if (pNode->laa > laa_end)
    {
        return FALSE;
    }

    pNode = UNC_TBL_GET_NODE(pUnctTable, pUnctTable->brief.tail[UNC_TBL_POOL_USED]);
    
    if (pNode->laa < laa_start)
    {
        return FALSE;
    }

    for (laa = laa_start; laa <= laa_end; laa++)
    {
        pNode = UncTbl_Node_Search(laa, &prevIdx, nsId);

        if (pNode != NULL)
        {
            if (type == UNCT_NDTP_RMW)
            {
                if (pNode->laa == sLaa) return TRUE;   
            }
            else
            { 
                if (pNode->laa == laa_start)
                {
                    if (laa_start == laa_end)   bmp = gSLaaMask[lba & HBU_PER_MBU_MASK] & gELaaMask[(lba + len - 1) & HBU_PER_MBU_MASK];
                    else                        bmp = gSLaaMask[lba & HBU_PER_MBU_MASK];
                }
                else if (pNode->laa == laa_end) bmp = gELaaMask[(lba + len - 1) & HBU_PER_MBU_MASK];
                else                            bmp = BYTE_MASK;
            }
            
            if (pNode->bmp & bmp)
            {
                TraceLogWuncBmpInfo_t tLogWuncBmpInfo = {0};
                tLogWuncBmpInfo.lbaH          = U64_TO_U32_H(lba);
                tLogWuncBmpInfo.lbaL          = U64_TO_U32_L(lba);
                tLogWuncBmpInfo.bmp           = bmp;
                tLogWuncBmpInfo.action        = UNCT_SEARCH;
                tLogWuncBmpInfo.nodeInfo.bmp  = pNode->bmp;
                tLogWuncBmpInfo.nodeInfo.laa  = pNode->laa;
                tLogWuncBmpInfo.nodeInfo.type = pNode->type;
                TRACELOG_RECORD_INFO(cTrHostWuncBmpInfo, &tLogWuncBmpInfo, sizeof(TraceLogWuncBmpInfo_t));
                return TRUE;
            }
        }
    }

    return FALSE;
}

//-----------------------------------------------------------------------------
/**
    Insert ECCTable when uncorreatable error occurred

    @param[in]  lba
    @param[in]  len

    @return     UNCT_NO_ERROR if no error
                UNCT_ERR_NO_FREE_ENTRY if ECCTable is full
                UNCT_ERR_LBA_OVERFLOW if LBA range overflow
**/
//-----------------------------------------------------------------------------
uint32_t UNCT_Insert(uint64_t lba, uint32_t laa, uint32_t len, uint64_t nsLaaS, uint16_t nsId, uint16_t lbaf, uint8_t type)
{
    tUNCTblInfo* pUnctTable = (tUNCTblInfo*)(&gUncTblInfo->d.uncTbl[nsId]);
    tUNCTblNode* pNode;
    uint32_t ret      = UNCT_NO_ERROR;
    uint64_t curlaa;
    uint64_t laa_start;
    uint64_t laa_end;
    uint16_t prevIdx;
    uint16_t nextIdx;
    uint16_t bmp      = 0;
    uint8_t  laaMask  = _deviceDataFormatList[lbaf].cau_mask;
    uint8_t  laaShift = _deviceDataFormatList[lbaf].cau_shift;
    uint8_t  sLaaIdx  = 0;
    uint8_t  eLaaIdx  = 0;
    D_PRINTF("[UNC] insert start | %d %d nsId|%d Addr|%8X\n" , laa ,len , nsId , &gUncTblInfo->d.uncTbl[nsId]);
    if (pUnctTable->brief.count[UNC_TBL_POOL_USED] == UNC_TBL_ENTRY_NUM)
    {
        //D_PRINTF("[UNCT] No Free Entry\n");
        D_PRINTF("[UNCT] No Free Entry %d %d\n" , pUnctTable->brief.count[UNC_TBL_POOL_USED] , pUnctTable->brief.count[UNC_TBL_POOL_FREE]);
        ret = UNCT_ERR_NO_FREE_ENTRY;
        return ret;
    }


    if (len == 0)
    {
        D_PRINTF("[UNCT] Free Entry:%d %d\n", pUnctTable->brief.count[UNC_TBL_POOL_USED] , pUnctTable->brief.count[UNC_TBL_POOL_FREE]);
        //D_PRINTF("ERR INSERT lba:0x%8x %8x len:%d laaMask:%x  nsLaas:0x%8x_%8x\n", U64_TO_U32_H(lba), U64_TO_U32_L(lba), len, laaMask, U64_TO_U32_H(nsLaaS), U64_TO_U32_L(nsLaaS));
        ret = UNCT_ERR_INVALID_FIELD;
        return ret;
    }
   
    if ((type == UNCT_NDTP_HOST) || (type == UNCT_NDTP_RMW))
    {
        laa_start = laa + nsLaaS;
        laa_end   = (laa + len - 1) + nsLaaS;
        lbaf      = cDeviceDataFormatHost4K;
    }
    else if (type == UNCT_NDTP_GC)
    {
        laa_start = laa + nsLaaS;
        laa_end   = laa_start;
    }
    else
    {
        laa_start = (lba >> laaShift)              + nsLaaS;
        laa_end   = ((lba + len - 1) >> laaShift)  + nsLaaS;
        sLaaIdx   = lba & HBU_PER_MBU_MASK;
        eLaaIdx   = (lba + len - 1) & HBU_PER_MBU_MASK;
    }

    for (curlaa = laa_start; curlaa <= laa_end; curlaa++)
    {
        pNode = UncTbl_Node_Search(curlaa, &prevIdx, nsId);

        if(lbaf > cDeviceDataFormatHost512BMeta8B)
        {
            bmp = BYTE_MASK;
        }
        else
        {
            if (curlaa == laa_start)
            {
                if (laa_start == laa_end)   bmp = gSLaaMask[sLaaIdx] & gELaaMask[eLaaIdx];
                else                        bmp = gSLaaMask[sLaaIdx];
            }
            else if (curlaa == laa_end)     bmp = gELaaMask[eLaaIdx];
            else                            bmp = BYTE_MASK;
        }

        if (pNode == NULL)
        {
            if (pUnctTable->brief.count[UNC_TBL_POOL_FREE])
            {
                pNode = UncTbl_Node_Delete(UNC_TBL_POOL_FREE, UNC_TBL_GET_NODE(pUnctTable, pUnctTable->brief.head[UNC_TBL_POOL_FREE]), WORD_MASK, nsId);
            }
            else
            {
                if ((type == UNCT_NDTP_HOST) || (type == UNCT_NDTP_RMW))    ret = UNCT_ERR_NO_FREE_ENTRY;
                else                                                        ret = UNCT_NO_ERROR;
                break;
            }

            pNode->type |= type;
            pNode->bmp  |= bmp;
            pNode->laa  =  curlaa;
            UncTbl_Node_Location(curlaa, &prevIdx, &nextIdx, nsId);
            UncTbl_Node_Insert(UNC_TBL_POOL_USED, pNode, prevIdx, nextIdx, nsId);
            
            if((type == UNCT_NDTP_HOST) || (type == UNCT_NDTP_RMW))
            {
                pUnctTable->brief.Media_Cnt++;
            }
            
            TraceLogWuncBmpInfo_t tLogWuncBmpInfo = {0};
            tLogWuncBmpInfo.lbaH          = U64_TO_U32_H(lba);
            tLogWuncBmpInfo.lbaL          = U64_TO_U32_L(lba);
            tLogWuncBmpInfo.bmp           = bmp;
            tLogWuncBmpInfo.action        = UNCT_INSERT;
            tLogWuncBmpInfo.nodeInfo.bmp  = pNode->bmp;
            tLogWuncBmpInfo.nodeInfo.laa  = pNode->laa;
            tLogWuncBmpInfo.nodeInfo.type = pNode->type;
            TRACELOG_RECORD_INFO(cTrHostWuncBmpInfo, &tLogWuncBmpInfo, sizeof(TraceLogWuncBmpInfo_t));
            if (pUnctTable->brief.count[UNC_TBL_POOL_USED] == UNC_TBL_ENTRY_NUM)
            {
                //D_PRINTF("[UNCT] No Free Entry\n");
                ret = UNCT_ERR_NO_FREE_ENTRY;
                break;
            }
        }
        else
        {
            pNode->bmp |= bmp;
        }

    }

    if (pUnctTable->brief.count[UNC_TBL_POOL_USED])
    { 
        smUncTblFlag[nsId]                 = TRUE;
        gUnctSyncFlag[nsId]                = TRUE;
    }

    return ret;

}
//-----------------------------------------------------------------------------
/**
    Dump ECCTable information
    @param[in]  type       Uncorrectable Read Type
**/
//-----------------------------------------------------------------------------
void UNCT_Dump(uint32_t type)
{
    tUNCTblNode* pNode;
    uint32_t nsId,idx;

    //uartPrintf("\n");
    for (nsId=0; nsId < SUP_NUM_OF_NAMESPACES; nsId++)
    {
        tUNCTblInfo* pUnctTable = (tUNCTblInfo*)(&gUncTblInfo->d.uncTbl[nsId]);
        if (smUncTblFlag[nsId])
        {
            D_PRINTF("\n[UNCT] Dump NS|%d UncTableFlag|%d", nsId, smUncTblFlag[nsId]);
            D_PRINTF("\n[UNCT] Head|0x%4x Tail|0x%4x UsedCount|0x%4x",
                    pUnctTable->brief.head[UNC_TBL_POOL_USED],
                    pUnctTable->brief.tail[UNC_TBL_POOL_USED],
                    pUnctTable->brief.count[UNC_TBL_POOL_USED]);
            D_PRINTF("\n[UNCT] Head|0x%4x Tail|0x%4x FreeCount|0x%4x",
                    pUnctTable->brief.head[UNC_TBL_POOL_FREE],
                    pUnctTable->brief.tail[UNC_TBL_POOL_FREE],
                    pUnctTable->brief.count[UNC_TBL_POOL_FREE]);
        }
    }

    for (nsId=0; nsId < SUP_NUM_OF_NAMESPACES; nsId++)
    {
        tUNCTblInfo* pUnctTable = (tUNCTblInfo*)(&gUncTblInfo->d.uncTbl[nsId]);
        pNode = UNC_TBL_GET_NODE(pUnctTable, pUnctTable->brief.head[UNC_TBL_POOL_USED]);

        for (idx = 0; idx < pUnctTable->brief.count[UNC_TBL_POOL_USED]; idx++)
        {
            D_PRINTF("\n[UNCT] NSID|%d -%u Type|%d LAA|0x%08x BMP|0x%08x", nsId, idx, pNode->type, pNode->laa, pNode->bmp);
            pNode = UNC_TBL_GET_NODE(pUnctTable, pNode->next);
        }
    }

}

//-----------------------------------------------------------------------------
/**
    ECCTable node operation for insertion

    @param[in]  pool
    @param[in]  pNode       current node
    @param[in]  prevIdx     previous node index
    @param[in]  nextIdx     next node index
    @param[in]  nsId        namespace Id
**/
//-----------------------------------------------------------------------------
static void UncTbl_Node_Insert(uint32_t pool, tUNCTblNode* pNode, uint16_t prevIdx, uint16_t nextIdx, uint16_t nsId)
{
    tUNCTblInfo* pUnctTable = (tUNCTblInfo*)(&gUncTblInfo->d.uncTbl[nsId]);
    if (!UNCT_WMASK_CHECK(prevIdx))   pUnctTable->brief.head[pool] = UNC_TBL_GET_IDX(pUnctTable, pNode);
    else                              UNC_TBL_GET_INS(pUnctTable, prevIdx).next = UNC_TBL_GET_IDX(pUnctTable, pNode);

    if (!UNCT_WMASK_CHECK(nextIdx))   pUnctTable->brief.tail[pool] = UNC_TBL_GET_IDX(pUnctTable, pNode);
    else                              pNode->next                   = nextIdx;

    pUnctTable->brief.count[pool]++;
}

//-----------------------------------------------------------------------------
/**
    ECCTable node operation for deletion

    @param[in]  pool
    @param[in]  pNode       current node
    @param[in]  prevIdx     previous node index
    @param[in]  nsId        namespace Id

    @return     pNode       current node
**/
//-----------------------------------------------------------------------------
static tUNCTblNode* UncTbl_Node_Delete(uint32_t pool, tUNCTblNode* pNode, uint16_t prevIdx, uint16_t nsId)
{
    tUNCTblInfo* pUnctTable = (tUNCTblInfo*)(&gUncTblInfo->d.uncTbl[nsId]);
    if (!UNCT_WMASK_CHECK(prevIdx))       pUnctTable->brief.head[pool] = pNode->next;
    else                                  UNC_TBL_GET_INS(pUnctTable, prevIdx).next = pNode->next;

    if (!UNCT_WMASK_CHECK(pNode->next))   pUnctTable->brief.tail[pool] = prevIdx;

    pNode->type = UNCT_NDTP_INIT;
    pNode->next = UNCT_INDX_MASK; //WORD_MASK;
    pNode->laa  = DWORD_MASK;
    pNode->bmp  = 0;
    pUnctTable->brief.count[pool]--;

    return pNode;
}

//-----------------------------------------------------------------------------
/**
    ECCTable node operation for searching

    @param[in]  laa
    @param[in]  prevIdx     previous node index
    @param[in]  nsId        namespace Id

    @return     pNode       current node
**/
//-----------------------------------------------------------------------------
static tUNCTblNode* UncTbl_Node_Search(uint32_t laa, uint16_t* prevIdx, uint16_t nsId)
{
    tUNCTblInfo* pUnctTable = (tUNCTblInfo*)(&gUncTblInfo->d.uncTbl[nsId]);
    tUNCTblNode* pNode = NULL;
    uint16_t index;

    *prevIdx = WORD_MASK;
    index    = pUnctTable->brief.head[UNC_TBL_POOL_USED];

    while (UNCT_WMASK_CHECK(index))
    {
        pNode = UNC_TBL_GET_NODE(pUnctTable, index);
        if (pNode->laa == laa) return pNode;
        *prevIdx = index;
        index    = pNode->next;
    }
    return NULL;
}

//-----------------------------------------------------------------------------
/**
    ECCTable node operation for finding previous index

    @param[in]  laa
    @param[in]  prevIdx     pointer of previous node index
    @param[in]  nextIdx     next node index
    @param[in]  nsId        namespace Id
**/
//-----------------------------------------------------------------------------
static void UncTbl_Node_Location(uint32_t laa, uint16_t *prevIdx, uint16_t* nextIdx, uint16_t nsId)
{
    tUNCTblInfo* pUnctTable = (tUNCTblInfo*)(&gUncTblInfo->d.uncTbl[nsId]);
    tUNCTblNode* pNode = NULL;
    uint16_t curr = 0;
    uint16_t prev = 0;

    prev = WORD_MASK;
    curr = pUnctTable->brief.head[UNC_TBL_POOL_USED];

    while (UNCT_WMASK_CHECK(curr))
    {
        pNode = UNC_TBL_GET_NODE(pUnctTable, curr);
        if (pNode->laa > laa)
        {
            break;
        }

        prev = curr;
        curr = pNode->next;
    }

    *prevIdx = prev;
    *nextIdx = curr;
}

//-----------------------------------------------------------------------------
/**
    Store 512 bytes UNC Table

    @param[in]  void
**/
//-----------------------------------------------------------------------------
void UncTbl_Sysinfo_store()
{
    D_PRINTF("[UNCT] Store Unctable\n");
    MEM_COPY(&SYSINFO->d.UncTable, gUncTblInfo, FULL_UNC_TBL_SIZE);
    SyIn_Synchronize(SI_AREA_UNCTBL, SYSINFO_WRITE, SI_SYNC_BY_UNCT, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
}
#endif