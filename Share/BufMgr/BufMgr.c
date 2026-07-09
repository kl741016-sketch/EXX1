/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file
//! @brief cache code - simple
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "FwConfig.h"
#include "AutoInit.h"
#include "MrvlGen.h"
#include "DeviceTypes.h"
#include "DeviceDataFormat.h"
#include "SysTypes.h"
#include "MemoryMapShared.h"
#include "MemoryMapR8.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "SharedVarsSoc.h"
#include "Ipc.h"
#include "HalFwQueueMgr.h"
#include "HalTimer.h"
#include "Debug.h"
#include "Ftl.h"

#include "BufMgr.h"
#include "Fio.h"
#include "Xor.h"
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#include "reclainUnitManager.h"
#include "PlacementCtrl.h"
#include "BufferMain.h"
#if (ENABLE_GC == TRUE)
#include "Gc.h"
#endif
#endif

#if _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN
#include "DataMain.h"
#include "DataMsgProc.h"
#include "DataProcessorIpc.h"
#endif
//-----------------------------------------------------------------------------
//  Compile options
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
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) BuffEntry_t* smBuffEntry;
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) BuffHash_t*  smBuffHashTable;

BuffEntry_t*        gBuffEntry;

uint32_t*           gBuffLaaTable;
BuffHash_t*         gBuffHashTable;
uint8_t*            gWBufferStartAddr;
uint32_t gLaaTbl[CACHE_FLUSH_ONE_DIE_CNT] = {0};

#if (VPINFO_ENABLE == TRUE)
VPINFO_t*           gBufVpInfo;
#endif

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
WrBufManager_t      gWBufMgr = {0};
uint16_t*           gCurWrBuffIdx;
PlmtBufMgr_t*       gPlmtBufMgr;
WrBufNode_t*        gWrBufNodeAddr;
WrBufMgr_t          gWrBufMgr;
BuffInfo_t*         gWrBufInfo;
uint32_t            gWrBuffCnt;
uint16_t            gWrBufCnt;


#if(RMW_ENABLE)
uint8_t*            gDmaProcCnt;
#endif
uint8_t*            gWFastBufferStartAddr;
uint8_t*            gGCBuffer;
uint8_t*            gGCAuxBuffer;
GcBufMgr_t          gGcBufMgr;
GcBufInfo_t*        gGcBufInfo;
uint32_t            gFastWriteBufBmp = 0;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
void Buffer_Delete(uint16_t buffIdx);
void Buffer_Insert(uint16_t buffIdx, uint16_t puId, uint32_t paaL);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
extern PlacementMgr_t     *gPlmtMgr;
//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Interface functions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    BufMgr_OneTimeInit

    @param[in]
**/
//-----------------------------------------------------------------------------
DRAM_CODE void BufMgr_VarAlloc(void)
{
    //-----------------------------------------------  DTCM  -----------------------------------------------
    gPlmtBufMgr       = (PlmtBufMgr_t*) MEM_AllocDtcm(sizeof(PlmtBufMgr_t)  * MAX_PLACEMENT_ID_CNT                                               ,  4);
    gWrBufInfo        = (BuffInfo_t*)   MEM_AllocDtcm(sizeof(BuffInfo_t)    * WBUFFER_ENTRY_COUNT                                                ,  4);
    gBuffLaaTable     = (uint32_t*)     MEM_AllocDtcm(sizeof(uint32_t)      * (WBUFFER_AU_COUNT)                                                 ,  4);
#if (RMW_ENABLE)
    gDmaProcCnt       = (uint8_t*)      MEM_AllocDtcm(sizeof(uint8_t)       * WBUFFER_ENTRY_COUNT                                                ,  4);
#endif
    gGcBufInfo        = (GcBufInfo_t*)  MEM_AllocDtcm(sizeof(GcBufInfo_t)   * (GC_BUF_MAX_IDX + W_FAST_BUF_CNT)                                  , 32);
    gWrBufNodeAddr    = (WrBufNode_t*)  MEM_AllocDtcm(sizeof(WrBufNode_t)   * WBUFFER_DRAM_ENTRY_SIZE                                            ,  4);

    #if (VPINFO_ENABLE == TRUE)
    gBufVpInfo        = (VPINFO_t*)     MEM_AllocDtcm(sizeof(VPINFO_t)      * WBUFFER_ENTRY_COUNT                                                ,  4);
    #endif

   //-----------------------------  GC Init Buffer  -----------------------------
    gGcBufMgr.freeBmp = (uint32_t*)     MEM_AllocDtcm(sizeof(uint32_t)      * GC_IDX_GROUP_NUM                                                   ,  4);
    //-----------------------------------------------  DRAM  -----------------------------------------------
    smWBufferStartAddr= (uint8_t*)      DDR_AllocBuffer("smWBuffer"         , WBUFFER_DRAM_SIZE                                                 , 64);
    for (uint32_t bufcnt = 0; bufcnt < (SUP_NUM_OF_NAMESPACES + 1); bufcnt++)
    {
        smZeroBufAddr[bufcnt] = (uint8_t *) DDR_AllocBuffer("smZeroBuffer", CACHE_MAXIMUM_SIZE, 64);

        // DLFEAT = 0x01 (deallocate as 0), current setting
        MEM_CLR(smZeroBufAddr[bufcnt], CACHE_MAXIMUM_SIZE);

        // DLFEAT = 0x02 (deallocate as F)
        // MEM_SET(smZeroBufAddr[bufcnt], DWORD_MASK, CACHE_MAXIMUM_SIZE);

        // D_PRINTF("ZZZZbuf alloc smZeroBufAddr[%d]=%X\n", bufcnt, smZeroBufAddr[bufcnt]);
    }

    smParityBuffer    = (uint8_t *)     DDR_AllocBuffer("smParityBuffer"    , WBUFFER_ENTRY_SIZE                                                 , 64);
    gWBufferStartAddr = smWBufferStartAddr;
    #if CO_SUPPORT_SANITIZE
    smSanitizeBuffer  = (uint8_t *)     DDR_AllocBuffer("Sanitize Buffer"   , WBUFFER_ENTRY_SIZE                                                 , 64);
    #endif
    //-----------------------------  GC Init Buffer  -----------------------------
    gGCBuffer         = (uint8_t*)      DDR_AllocBuffer("GC R/W Buffer"     , GCBUFFER_TOTAL_SIZE                                                , 64);
    //-----------------------------------------------  IDS  ------------------------------------------------
    gWFastBufferStartAddr   = (uint8_t*)MEM_AllocSids(W_FAST_BUF_AU_CNT * CACHE_MAXIMUM_SIZE                                                     , 64);
    smBuffEntry       = (BuffEntry_t *) MEM_AllocSids(sizeof(BuffEntry_t)   * WBUFFER_ENTRY_COUNT                                                ,  4);
    smBuffHashTable   = (BuffHash_t *)    MEM_AllocSids(sizeof(BuffHash_t)  * BUFFER_HASH_COUNT                                                  ,  4);
    gBuffEntry        = smBuffEntry;
    gBuffHashTable    = smBuffHashTable;
    smBuffLaaTable    = (uint32_t)HalCpu_GetAxiAddr((uint32_t)gBuffLaaTable);   //AXI address
    #if (VPINFO_ENABLE == TRUE)
    smBuffVpInfo      = (uint32_t)HalCpu_GetAxiAddr((uint32_t)gBufVpInfo);      //AXI address
    #endif
    //-----------------------------  GC Init Buffer  -----------------------------
    gGCAuxBuffer      = (uint8_t*)      MEM_AllocSids(                        (GCAUXBUF_TOTAL_SIZE + (W_FAST_BUF_AU_CNT * sizeof(Aux_t)))        , 64);
    //------------------------------------------------------------------------------------------------------

    smWBufferFastStartAddr = (uint32_t) gWFastBufferStartAddr;
}

DRAM_CODE void BufMgr_VarInit(InitBootMode_t initMode)
{
    uint16_t idx;
    uint32_t plmtID;
    uint64_t addr, size;
    //-----------------------------------------------  DTCM  -----------------------------------------------
    MEM_CLR(gPlmtBufMgr                         , sizeof(PlmtBufMgr_t)  * MAX_PLACEMENT_ID_CNT);
    MEM_CLR(gWrBufInfo                          , sizeof(BuffInfo_t)    * WBUFFER_ENTRY_COUNT);
    MEM_CLR(&gWrBufCnt                          , sizeof(uint16_t));
#if (RMW_ENABLE)
    MEM_CLR(gDmaProcCnt                         , sizeof(uint8_t)       * WBUFFER_ENTRY_COUNT);
#endif
    MEM_CLR(gWFastBufferStartAddr               , W_FAST_BUF_AU_CNT     * CACHE_MAXIMUM_SIZE);
    //-----------------------------  GC Init Buffer  -----------------------------
    MEM_CLR(gGcBufInfo                          , sizeof(GcBufInfo_t)   * (GC_BUF_MAX_IDX + W_FAST_BUF_CNT));
    MEM_CLR(&gGcBufMgr.freeBmp[0]               , sizeof(uint32_t)      * GC_IDX_GROUP_NUM);
    MEM_SET(&gGcBufMgr.freeBmp[0] , DWORD_MASK  , sizeof(uint32_t)      * GC_IDX_GROUP_NUM);

    //-----------------------------------------------  DRAM  -----------------------------------------------
    #if CO_SUPPORT_SANITIZE
    MEM_SET(smSanitizeBuffer, 0xFF, ALIGN_CEIL(WBUFFER_ENTRY_SIZE , 64));
    #endif

    addr = (uint64_t)smWBufferStartAddr;
    size =                      ALIGN_CEIL(                           WBUFFER_DRAM_SIZE         , 64);
    Buffer_ProcMemSet(addr, size, 0);
    //-----------------------------  GC Init Buffer  -----------------------------
    if(initMode == cInitBootFwUpdated || initMode == cInitBootRecovery)
    {
        addr = (uint32_t)gGCBuffer;
        size =                          ALIGN_CEIL(                           GCBUFFER_TOTAL_SIZE       , 64);
        Buffer_ProcMemSet(addr, size, 0);
    }

    //-----------------------------------------------  IDS  ------------------------------------------------
    MEM_CLR(gBuffEntry                          , sizeof(BuffEntry_t)   * WBUFFER_ENTRY_COUNT);
    MEM_CLR(gBuffLaaTable                       , sizeof(uint32_t)      * WBUFFER_AU_COUNT);
    MEM_SET(gBuffLaaTable, 0xFF                 , sizeof(uint32_t)      * WBUFFER_AU_COUNT);
    MEM_CLR(gBuffHashTable                      , sizeof(BuffHash_t)    * BUFFER_HASH_COUNT);
    MEM_CLR(gWrBufNodeAddr                      , sizeof(WrBufNode_t)   * WBUFFER_DRAM_ENTRY_SIZE);
    #if (VPINFO_ENABLE == TRUE)
    MEM_CLR(gBufVpInfo                          , sizeof(VPINFO_t)      * WBUFFER_ENTRY_COUNT);
    #endif

    //-----------------------------  GC Init Buffer  -----------------------------
    MEM_CLR(gGCAuxBuffer      , ALIGN_CEIL(                           (GCAUXBUF_TOTAL_SIZE + (W_FAST_BUF_AU_CNT * sizeof(Aux_t)))  , 64));

    //------------------------------------------------------------------------------------------------------

    for (plmtID = 0; plmtID < MAX_PLACEMENT_ID_CNT; plmtID++)
    {
        gPlmtBufMgr[plmtID].alocIdx = BUF_NULL_START;
    }

    for(idx = BUF_WR_START;idx < WBUFFER_DRAM_ENTRY_SIZE;idx++)
    {
        gWrBufNodeAddr[idx].nextIdx = idx + 1;
    }

    gWrBufMgr.head      = &gWrBufNodeAddr[BUF_WR_START];
    gWrBufMgr.tail      = &gWrBufNodeAddr[WBUFFER_DRAM_ENTRY_SIZE - 1];
    gWrBufMgr.maxAlocCnt = gWrBuffCnt = (WBUFFER_DRAM_ENTRY_SIZE - BUF_WR_START);

    gWrBufNodeAddr[WBUFFER_DRAM_ENTRY_SIZE - 1].nextIdx = BUF_NULL_START;

    gWrBufCnt = WBUFFER_DRAM_ENTRY_SIZE - 1;//(WBUFFER_ENTRY_COUNT / NORMAL_STREAM_COUNT) - BUF_WR_START;

    gGcBufMgr.totalCnt = 0;

    for (idx = 0; idx < GC_BUF_MAX_IDX; idx++)
    {
        // gGcBufInfo[idx].startBufIdx = idx * CACHE_FLUSH_ONE_DIE_CNT;
        gGcBufMgr.totalCnt++;
    }

    for (idx = 0; idx < W_FAST_BUF_CNT; idx++)
    {
        gFastWriteBufBmp |= BIT(idx);
    }

    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);

    #if (CO_SUPPORT_AES == TRUE)
    uint64_t copySrc, copyDest;
    uint32_t Xorcnt = 0, nsId = 0, XorSrc = SUP_NUM_OF_NAMESPACES, runCount = 0;
    uint32_t create, lbaf, pi, pil;
    bool     bTimeout = FALSE;

    Mrvl_WaitUntil((CHK_INIT_BMP((CPU_FUNC_EXTRA_MAIN), cInitBmpExtraAes)), 160000 * 1000, &bTimeout);
    while (nsId < SUP_NUM_OF_NAMESPACES)
    {
        create = (SYSINFO->d.NVMeData.d.Namespace.TAG == SI_TAG_NAMESPACE) ? SYSINFO->d.NVMeData.d.Namespace.ns[nsId].Create : FALSE;

        lbaf   = (create) ? SYSINFO->d.NVMeData.d.Namespace.ns[nsId].LBAF : DEFAULT_DEVICEDATA_FORMAT;
        pi     = (create) ? SYSINFO->d.NVMeData.d.Namespace.ns[nsId].PI   : 0;
        pil    = (create) ? SYSINFO->d.NVMeData.d.Namespace.ns[nsId].PIL  : FALSE;

        if (XOR_CQ_FREE_FASTPEEK() && HalXor_GetAvailableQueueEntry(pXorQueueMgr))
        {
            // DLFEAT = 0x01 (deallocate as 0), current setting
            MEM_CLR(smZeroBufAddr[XorSrc], CACHE_MAXIMUM_SIZE);
            if (pi)
            {
                if (pil == 0) // cNvmeDpcLastEightBytes
                {
                    MEM_SET(smZeroBufAddr[XorSrc] + DeviceDataFormat_GetHlbuTotalSize(lbaf) - 8, DWORD_MASK, 8);
                }
                else          // cNvmeDpcFirstEightBytes
                {
                    MEM_SET(smZeroBufAddr[XorSrc] + DeviceDataFormat_GetLbaDataSize(lbaf), DWORD_MASK, 8);
                }
            }

            // DLFEAT = 0x02 (deallocate as F)
            // Deallocate has nothing to do with the value of PI & PIL, still all F.

            Xorcnt   = DeviceDataFormat_GetHlbuTotalSize(lbaf);
            copySrc  = HalCpu_GetAxiAddr((uint64_t)(smZeroBufAddr[XorSrc]));
            copyDest = HalCpu_GetAxiAddr((uint64_t)(smZeroBufAddr[nsId]));
            Error_t error = HalXor_ProcCopyCmd(pXorQueueMgr, copySrc, copyDest, Xorcnt, 1, 0, 0, 0, 0, cXorLinearAddressMode, (uint64_t) smSSDTable.pHostSsd, 0, 0, XOR_AES_ENCRYPT, (nsId + 1));
        }
        else
        {
            continue;
            Mrvl_WaitUntil((runCount), 160000 * 1000, &bTimeout);
            if (bTimeout)
            {
                Debug_Log(cLogCommon, cLogError,("Zero Buffer Init TIMEOUT    nsId|%d\n", nsId));
                ASSERT(FALSE);
            }
        }
        HalXor_UpdateJobStatus(pXorQueueMgr);
        nsId++;
    }
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
    #endif
}

DRAM_CODE void BufMgr_OneTimeInit(InitBootMode_t initMode)
{
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    BufMgr_VarAlloc();
    BufMgr_VarInit(initMode);
#endif
}

DRAM_CODE void BuffMgr_StoreToStatic(WarmBootBackUpBufMgr_t* ptr)
{
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    #if (CHK_FW_TYPE(FW_NORMAL))
    // -------------------------- PLMT DTCM -------------------
    MEM_COPY((void*)&ptr->plmtBufMgr[0]     , gPlmtBufMgr             , sizeof(PlmtBufMgr_t)  * MAX_PLACEMENT_ID_CNT);
    #if (RMW_ENABLE)
    // MEM_COPY((void*)&ptr->rMWrcnt[0]        , gDmaProcCnt                , sizeof(uint8_t)      * WBUFFER_ENTRY_COUNT);
    #endif
    #endif
#endif
    // Debug_Log(cLogSysInfo, cLogInfo, ("[BMGR] Mgr backup Done\n"));
}

DRAM_CODE void BuffMgr_LoadFromStatic(WarmBootBackUpBufMgr_t* ptr)
{
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    #if (CHK_FW_TYPE(FW_NORMAL))
    // -------------------------- PLMT DTCM -------------------
    MEM_COPY(gPlmtBufMgr             , (void*)&ptr->plmtBufMgr[0]     ,  sizeof(PlmtBufMgr_t)  * MAX_PLACEMENT_ID_CNT);
    #if (RMW_ENABLE)
    // MEM_COPY(gDmaProcCnt                , (void*)&ptr->rMWrcnt[0]        ,  sizeof(uint16_t)      * WBUFFER_ENTRY_COUNT);
    #endif
    #endif
    Debug_Log(cLogSysInfo, cLogInfo, ("[BMGR] Mgr Restore Pass\n"));
#endif
}

//-----------------------------------------------------------------------------
/**
    Buffer pushIdx: Write

    @param[in]  buffIdx
**/
//-----------------------------------------------------------------------------

inline void BuffMgr_Release(uint32_t buffIdx)
{
    WrBufNode_t* pBuffNode = &gWrBufNodeAddr[buffIdx];
    if (gWrBufMgr.tail == NULL)
    {
        gWrBufMgr.head = gWrBufMgr.tail = pBuffNode;
    }
    else
    {
        gWrBufMgr.tail->nextIdx = buffIdx;
        gWrBufMgr.tail          = pBuffNode;
    }
}
//-----------------------------------------------------------------------------
/**
    Buffer popIdx: Write

    @param[out]  buffIdx
**/
//-----------------------------------------------------------------------------
#if 0
inline uint16_t BuffMgr_Aloc(uint16_t plmtID, uint32_t paaL, uint32_t puId)
{
    WrBufNode_t* pBuffNode;
    uint16_t     buffIdx;
    if (gWrBufMgr.buffCnt)
    {
        pBuffNode = gWrBufMgr.head;

        if (pBuffNode == gWrBufMgr.tail)
        {
            gWrBufMgr.head = gWrBufMgr.tail = NULL;
        }
        else
        {
            gWrBufMgr.head = &gWrBufNodeAddr[pBuffNode->nextIdx];
        }

        pBuffNode->nextIdx = BUF_NULL_START;
        buffIdx = GET_WRBUFIDX_FROM_PTR(pBuffNode);
        Buffer_Insert(buffIdx, puId, paaL);

        BUFIDX_OF_PLID(plmtID) = buffIdx;
        gWrBufMgr.buffCnt--;
        return buffIdx;
    }
    else
    {
        return BUF_NULL_START;
    }
}
#endif
//-----------------------------------------------------------------------------
/**
    Buffer Insert Idx: Write

    @param[in]  buffIdx, Placement ID
**/
//-----------------------------------------------------------------------------
#if 0
ATTR_ALWAYS_INLINE void Buffer_Insert(uint16_t buffIdx, uint16_t puId, uint32_t paaL)
{
    uint16_t hashCode, i;
    BuffEntry_t entry = {0};

    // MEM_COPY((void*)&entry, (void*)&gBuffEntry[buffIdx], sizeof(BuffEntry_t));
    entry = gBuffEntry[buffIdx];
    entry.paaL      = paaL;
    entry.puIdx     = puId;
    entry.sts       = BUF_STS_USE;
    entry.rcnt0     = 0;
    entry.rcnt1     = 0;
    RMW_RCNT_INIT(buffIdx);
    hashCode = gBuffHashTable[puId];
    if (hashCode)
    {
        gBuffEntry[hashCode].prev  = buffIdx;
        entry.next  = hashCode;
    }
    gBuffHashTable[puId] = buffIdx;
    gBuffEntry[buffIdx]  = entry;
    // MEM_COPY((void*)&gBuffEntry[buffIdx], (void*)&entry, sizeof(BuffEntry_t));

    // if(XOR_CQ_FREE_FASTPEEK())
    // {
    //     HalXor_ProcReq(cXorPatternFillCmd, 0, 0, (U64)&gBuffLaaTable[buffIdx * CACHE_FLUSH_ONE_DIE_CNT], sizeof(uint32_t) * CACHE_FLUSH_ONE_DIE_CNT, 1, 0xFF, 0, 0, 0, cXorLinearAddressMode, 0, 0);
    // }
    // else
    // {
    //     D_PRINTF("No Xor\n");
        MEM_SET((void*)&gBuffLaaTable[buffIdx * CACHE_FLUSH_ONE_DIE_CNT], 0xFF, sizeof(uint32_t) * CACHE_FLUSH_ONE_DIE_CNT);
    // }
}
#endif
//-----------------------------------------------------------------------------
/**
    Buffer Delete Idx: Write

    @param[in]  buffIdx
**/
//-----------------------------------------------------------------------------

ATTR_ALWAYS_INLINE void Buffer_Delete(uint16_t buffIdx)
{
    uint32_t bufOfst;
    uint32_t nextIdx;
    uint32_t prevIdx;
    uint32_t hashcode, puId;
    BuffEntry_t entry;

    // MEM_COPY((void*)&entry, (void*)&gBuffEntry[buffIdx], sizeof(BuffEntry_t));
    gBuffEntry[buffIdx].sts = BUF_STS_DELETE;
    entry = gBuffEntry[buffIdx];
    entry.sts = BUF_STS_FREE;
    nextIdx  = entry.next;
    prevIdx  = entry.prev;
    hashcode = entry.puIdx;

    if (prevIdx == 0 && nextIdx == 0)
    {
        gBuffHashTable[hashcode].buffIdx = 0;
    }
    else if (prevIdx == 0)
    {
        gBuffHashTable[hashcode].buffIdx = nextIdx;
        gBuffEntry[nextIdx].prev  = 0;
        // smBuffEntry[buffIdx].next = 0;
        entry.next = 0;
    }
    else if (nextIdx == 0)
    {
        // gBuffEntry[prevIdx].nextfix = 0;
        gBuffEntry[prevIdx].next  = 0;
        // smBuffEntry[buffIdx].prev = 0;
        entry.prev = 0;
    }
    else
    {
        // gBuffEntry[prevIdx].nextfix = nextIdx;
        gBuffEntry[prevIdx].next = nextIdx;
        gBuffEntry[nextIdx].prev = prevIdx;
        // smBuffEntry[buffIdx].prev = 0;
        // smBuffEntry[buffIdx].next = 0;
        entry.prev = 0;
        entry.next = 0;
    }
    gBuffEntry[buffIdx] = entry;
    gBuffHashTable[hashcode].hashcnt--;

    if (buffIdx >= W_FAST_BUF_START_IDX)
    {
        buffIdx -= W_FAST_BUF_START_IDX;
        gFastWriteBufBmp |= BIT(buffIdx);
    }
    else
    {
        gWrBufCnt++;
        BuffMgr_Release(buffIdx);
    }
}
#if 0
inline void Buffer_InsertLaa(uint32_t bufIdx, uint32_t ofst, uint32_t laa, uint32_t cnt)
{
    uint32_t i;
    for(i = 0; i < cnt; i++)
    {
        gBuffLaaTable[bufIdx * CACHE_FLUSH_ONE_DIE_CNT + ofst + i] = laa+i;//overmax laa??
        //D_PRINTF("[W] Laa|%X bufidx|%2d Ofst|%2d   gBuffLaaTable[%6d]=%X \n", laa+i, bufIdx, ofst+i, (bufIdx * CACHE_FLUSH_ONE_DIE_CNT + ofst + i), gBuffLaaTable[bufIdx * CACHE_FLUSH_ONE_DIE_CNT + ofst + i]);
    }
    //D_PRINTF("[W] Insert end Buffidx|%6d Ofst|%3d\n", bufIdx, ofst + cnt -1);
}
#endif
//-----------------------------------------------------------------------------
/**
    Buffer Search Idx: Read

    @param[in]  paaL, PuId
**/
//-----------------------------------------------------------------------------

DRAM_CODE void BufMgr_DumpInfo(uint8_t level, uint32_t param1)
{
    uint8_t  err = 0;
    uint16_t idx, buffCnt = WBUFFER_ENTRY_COUNT;
    uint16_t nextIdx, prevIdx, buffIdx;
    #define BUFF_ERR_STATUS            B_0
    #define BUFF_ERR_COUNT             B_1
    #define BUFF_ERR_TAIL_MISMATCH     B_2
    #define BUFF_ERR_SEQ_XFER_BUSY     B_3

    #define BUFF_DUMP_DTCM_NODE        0xA
    #define BUFF_DUMP_HASHTBL          0xB
    #define BUFF_DUMP_ENTRY            0xC
    #define BUFF_DUMP_LAATBL           0xD
    #define BUFF_DUMP_FLUSH_ORDER      0xE
    #define BUFF_DUMP_FREE_BMP         0xF
    #define BUFF_DUMP_FAST_BUFF        0x10
    #define BUFF_DUMP_WBUF             0x11

    // Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFMGR] Dump Info\n"));
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("\n"));

    if(level == BUFF_DUMP_DTCM_NODE)
    {
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFMGR] Dump Dtcm Node\n"));
        WrBufNode_t* pBuffNode, *nextNode;
        nextNode = gWrBufMgr.head;
        do
        {
            pBuffNode = nextNode;

            if((GET_WRBUFIDX_FROM_PTR(pBuffNode) >= WBUFFER_ENTRY_COUNT) || (pBuffNode->nextIdx >= WBUFFER_ENTRY_COUNT))
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("Err Idx[%4d]-->Next[%4d]\n" , GET_WRBUFIDX_FROM_PTR(pBuffNode), pBuffNode->nextIdx));

                Debug_Log(cLogMediaFtlLut, cLogInfo, ("\nStart Dump All Node\n"));
                for(uint32_t index = 0; index < WBUFFER_ENTRY_COUNT; index++)
                {
                    Debug_Log(cLogMediaFtlLut, cLogInfo, ("  Idx[%4d]-->Next[%4d]\n", index, gWrBufNodeAddr[index].nextIdx));
                }
                break;
            }
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("Idx[%4d]-->Next[%4d]\n"
            , GET_WRBUFIDX_FROM_PTR(pBuffNode), pBuffNode->nextIdx));
            nextNode = &gWrBufNodeAddr[pBuffNode->nextIdx];
        }while(pBuffNode->nextIdx);

        // for(buffIdx = 0;buffIdx < buffCnt;buffIdx++)
        // {
        //     pBuffNode = &gWrBufNodeAddr[buffIdx];
        //     Debug_Log(cLogMediaFtlLut, cLogInfo, ("Idx:%4d Node[%x]-->[%4d]\n"
        //     , buffIdx, pBuffNode, pBuffNode->nextIdx));
        // }
        if(gWrBufMgr.tail != pBuffNode)
        {
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("Buffer Dtcm Node Err Tail N[%x] T[%x]\n", pBuffNode, gWrBufMgr.tail));
        }
    }
    else if(level == BUFF_DUMP_ENTRY)
    {
        uint32_t holdcnt = 0;
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFMGR]Dump Ids Entry\n"));
        for (buffIdx = BUF_WR_START; buffIdx < buffCnt; buffIdx++)
        {
            nextIdx  = gBuffEntry[buffIdx].next;
            prevIdx  = gBuffEntry[buffIdx].prev;
            if (gBuffEntry[buffIdx].sts != BUF_STS_FREE)
            {
                holdcnt++;
            }
            #if (RMW_ENABLE)
            Debug_Log(cLogMediaFtlLut, cLogInfo,
            ("[%4d] <-- [%4d] --> [%4d][%4d] : S[%1x] PU[%3d] RU.WL[0x%4X.0x%4X] PAA|%x Rcnt[%d][%d][%d] InfRWCnt|%2d\n",
            prevIdx, buffIdx, nextIdx, gBuffEntry[buffIdx].nextfix, gBuffEntry[buffIdx].sts, gBuffEntry[buffIdx].puIdx, gBuffEntry[buffIdx].paaL & (BIT(RU_BITS) - 1), (gBuffEntry[buffIdx].paaL >> RU_BITS) / (gNfInfo.numProgUnit), gBuffEntry[buffIdx].paaL, gBuffEntry[buffIdx].rcnt0, gBuffEntry[buffIdx].rcnt1, gDmaProcCnt[buffIdx], gWrBufInfo[buffIdx].infRCnt));
            #else
            Debug_Log(cLogMediaFtlLut, cLogInfo,
            ("[%4d] <-- [%4d] --> [%4d][%4d] : S[%1x] PU[%3d] RU.WL[0x%4X.0x%4X] PAA|%x Rcnt[%d][%d]"  " InfRWCnt|%2d\n",
            prevIdx, buffIdx, nextIdx, gBuffEntry[buffIdx].nextfix, gBuffEntry[buffIdx].sts, gBuffEntry[buffIdx].puIdx, gBuffEntry[buffIdx].paaL & (BIT(RU_BITS) - 1), (gBuffEntry[buffIdx].paaL >> RU_BITS) / (gNfInfo.numProgUnit), gBuffEntry[buffIdx].paaL, gBuffEntry[buffIdx].rcnt0, gBuffEntry[buffIdx].rcnt1,                    gWrBufInfo[buffIdx].infRCnt));
            #endif
        }
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF]============================================ Hold:%d\n", holdcnt));
    }
    else if(level == BUFF_DUMP_HASHTBL)
    {
        uint16_t hashCode;
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFMGR]Dump Ids Hash Table\n"));
        for(hashCode = 0; hashCode < BUFFER_HASH_COUNT; hashCode++)
        {
            if (gBuffHashTable[hashCode].buffIdx)
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF]HASH CODE:%4d HEAD:%4x cnt:%d\n", hashCode, gBuffHashTable[hashCode].buffIdx, gBuffHashTable[hashCode].hashcnt));
                buffIdx = gBuffHashTable[hashCode].buffIdx;
                idx = 0;
                do
                {
                    nextIdx  = gBuffEntry[buffIdx].next;
                    prevIdx  = gBuffEntry[buffIdx].prev;
                    Debug_Log(cLogMediaFtlLut, cLogInfo,
                    ("   %4d: [%4d] <-- [%4d] --> [%4d] : S[%04X] PU[%2d] PAA|%X\n",
                    idx,
                    prevIdx, buffIdx, nextIdx, gBuffEntry[buffIdx].sts, gBuffEntry[buffIdx].puIdx, gBuffEntry[buffIdx].paaL
                    ));
                    if (hashCode == param1)
                    {
                        for(uint16_t i = 0; i < CACHE_FLUSH_ONE_DIE_CNT; i++)
                        {
                            D_PRINTF("[%2d] gBuffLaaTable[%8d] = %X\n", i, buffIdx * CACHE_FLUSH_ONE_DIE_CNT + i, gBuffLaaTable[buffIdx * CACHE_FLUSH_ONE_DIE_CNT + i]);
                        }
                    }
                    idx++;
                    buffIdx = gBuffEntry[buffIdx].next;
                } while (buffIdx);
            }
        }
    }
    else if(level == BUFF_DUMP_LAATBL)
    {
        for (buffIdx = BUF_WR_START; buffIdx < WBUFFER_ENTRY_COUNT; buffIdx++)
        {
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFMGR]Dump Laa Table Buffidx[%d]\n", buffIdx));
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFMGR]gBuffEntry PU[%d] PAA|%X\n", gBuffEntry[buffIdx].puIdx, gBuffEntry[buffIdx].paaL));
            for(idx = 0; idx < CACHE_FLUSH_ONE_DIE_CNT; idx++)
            {
                D_PRINTF("[%2d] gBuffLaaTable[%8d] = %X\n", idx, buffIdx * CACHE_FLUSH_ONE_DIE_CNT + idx, gBuffLaaTable[buffIdx * CACHE_FLUSH_ONE_DIE_CNT + idx]);
            }
        }
    }
    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    else if(level == BUFF_DUMP_FLUSH_ORDER) //dbinfo 7 e
    {
        uint16_t pu, orderOfst;

        for(idx = 0; idx < MAX_STREAM_NUM; idx++)
        {
            for (pu = 0; pu < MAX_DIE_NUM; pu++)
            {
                orderOfst = pu + idx * MAX_DIE_NUM;
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF ] ST|%2d PU|%3x Page|%3x\n", idx, pu, gFlushOrder[orderOfst]));
            }
        }
    }
    else if (level == BUFF_DUMP_FREE_BMP)
    {
        uint16_t pu;

        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF ] Fast BufBMP|%8x\n", gFastWriteBufBmp));
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF ] total normal buf count|%4x\n", gWrBufCnt));
    }
    else if (level == BUFF_DUMP_FAST_BUFF)
    {
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF ] FAST BMP CNT|%d start idx|%d\n", CountNumberOfOnes(gFastWriteBufBmp), W_FAST_BUF_START_IDX));

        for (uint32_t idx = 0; idx < W_FAST_BUF_CNT; idx++)
        {
            if (gFastWriteBufBmp & BIT(idx))
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF ] Idx|%d Free\n", idx));
            }
            else
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF ] Idx|%d Busy\n", idx));
            }
        }
    }
    else if (level == BUFF_DUMP_WBUF)
    {
        uint32_t  buffidx      = param1 / CACHE_FLUSH_ONE_DIE_CNT;
        uint32_t  buffofst     = param1 % CACHE_FLUSH_ONE_DIE_CNT;
        uint64_t  wBfStartAddr = (buffidx < W_FAST_BUF_START_IDX)? (uint64_t)smWBufferStartAddr : smWBufferFastStartAddr;
        uint32_t  addrBufIdx   = (buffidx < W_FAST_BUF_START_IDX)? buffidx : (buffidx - W_FAST_BUF_START_IDX);
        uint64_t  wbuff        = (uint64_t)(wBfStartAddr + addrBufIdx * WBUFFER_ENTRY_SIZE + buffofst * 4096);
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF ] Dump Write buff|%4d ofst|%d\n", buffidx, buffofst));
        Debug_DumpMemU32((uint32_t)wbuff, 4096); // dump mda all data
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF ] ===========================\n"));
    }
    #endif
    /*
    else if (level == 6)
    {
        uint64_t *pBUF = (uint64_t *)(gWBuffer + (4096) * param1);
        uint64_t *pEND = (uint64_t *)(gWBuffer + (4096) * param1 + 4096);
        uint32_t  line = 0;
        do
        {
            D_PRINTF("%03d(%x): %x %x %x %x %x %x %x %x\n", line++, pBUF, *pBUF, *(pBUF+1), *(pBUF+2), *(pBUF+3), *(pBUF+4), *(pBUF+5), *(pBUF+6), *(pBUF+7));
            pBUF += 8;
        } while (pBUF < pEND);
        D_PRINTF("BUF_IDX(%d) OFST(%d)\n", ((4096 * param1) / WBUFFER_ENTRY_SIZE), param1 % CACHE_FLUSH_ONE_DIE_CNT);
    }
    */
}

//-----------------------------------------------------------------------------
/**
    Allocate gc buffer

    @param[in]  au count
    @param[out] buffer index
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint16_t BuffMgr_AlocGcBuf(uint32_t auCount)
{
    uint32_t gcBufIdx = WORD_MASK, group, actBit;

    if (gFastWriteBufBmp)
    {
        actBit   = GET_FIRST_ACT_BIT_FROM_BMP(gFastWriteBufBmp);
        gcBufIdx = actBit + GC_BUF_MAX_IDX;
        gFastWriteBufBmp &= ~BIT(actBit);
    }
    else
    {
        for(group = 0; group < GC_IDX_GROUP_NUM; group++)
        {
            if (gGcBufMgr.freeBmp[group])
            {
                actBit   = GET_FIRST_ACT_BIT_FROM_BMP(gGcBufMgr.freeBmp[group]);
                gcBufIdx = actBit + group * 32;
                CLR_GC_ACT_BUF_IDX(group, actBit);
                gGcBufMgr.totalCnt--;
                break;
            }
        }
    }

    ASSERT(gcBufIdx != WORD_MASK);

    gGcBufInfo[gcBufIdx].readDoneCnt    = 0;
    gGcBufInfo[gcBufIdx].minWriteCnt    = auCount;

    return gcBufIdx;
}

//-----------------------------------------------------------------------------
/**
    Release gc buffer

    @param[in]  buffer index
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void BuffMgr_FreeGcBuf(uint32_t bufIdx)
{
    uint32_t currIdx, group, actBit;

    if (bufIdx >= GC_BUF_MAX_IDX)
    {
        bufIdx -= GC_BUF_MAX_IDX;
        gFastWriteBufBmp |= BIT(bufIdx);
    }
    else
    {
        group  = bufIdx >> 5;
        actBit = bufIdx & 31;

        SET_GC_ACT_BUF_IDX(group, actBit);
        gGcBufMgr.totalCnt++;
    }
}
#endif

ATTR_ALWAYS_INLINE uint32_t Buffer_Getofst(uint32_t buffIdx, uint32_t laa, FtlFragPba4B_t* pba4B)
{
    uint32_t ofst = BUFF_LAA_OFST(pba4B->b.clst, pba4B->b.plane, pba4B->b.pageType);

    // Debug_Printf("LAA|%x FG PL PG|%d %d %d\n",laa, pba4B->b.clst, pba4B->b.plane, pba4B->b.pageType);
    #if (VPINFO_ENABLE == TRUE)
    uint32_t vpInfo = gBufVpInfo[buffIdx].all8, planeCnt = VPINFO_TO_PL_CNT(vpInfo);

    if ((planeCnt == gNfInfo.numPlane) && (gBuffLaaTable[buffIdx * CACHE_FLUSH_ONE_DIE_CNT + ofst] == laa))
    {
        return ofst;
    }
    else    // 3 plane case
    {
        uint32_t planeOfst, vpBmp = VPINFO_TO_PL_BMP(vpInfo);

        Debug_Log(cLogFtl, cLogDebug, ("Buffer_Getofst re search~~ Laa|%X Buffidx|%d Sts|%d Ofst|%2d Plane|%d Bmp|%1x\n", laa, buffIdx, gBuffEntry[buffIdx].sts, ofst, pba4B->b.plane, vpBmp));

        planeOfst = BUFF_VPINFO_OFST(vpBmp, pba4B->b.plane);
        ofst      = BUFF_VPINFO_LAA_OFST(pba4B->b.clst, planeOfst, pba4B->b.pageType, planeCnt);

        if (gBuffLaaTable[buffIdx * CACHE_FLUSH_ONE_DIE_CNT + ofst] == laa)
        {
            Debug_Log(cLogFtl, cLogDebug, ("Buffer_Getofst re search success~~ Laa|%X Buffidx|%d Sts|%d Ofst|%2d Plane|%d\n", laa, buffIdx, gBuffEntry[buffIdx].sts, ofst, planeOfst));
            Debug_Log(cLogFtl, cLogDebug, ("CL|%d PT|%d\n", pba4B->b.clst, pba4B->b.pageType));
            return ofst;
        }
        else
        {
            uint32_t sts = gBuffEntry[buffIdx].sts;

            if (sts < BUF_STS_FLUSHDONE)
            {
                Debug_Log(cLogFtl, cLogDebug, ("Buffer_Getofst re search fail   ~~ Laa|%X Buffidx|%d Sts|%d Ofst|%2d Plane|%d\n", laa, buffIdx, gBuffEntry[buffIdx].sts, ofst, planeOfst));
                Debug_Log(cLogFtl, cLogDebug, ("CL|%d PT|%d\n", pba4B->b.clst, pba4B->b.pageType));
            }
        }
    }
    #else
    if (gBuffLaaTable[buffIdx * CACHE_FLUSH_ONE_DIE_CNT + ofst] == laa) return ofst;
    #endif

    bool ipccSend = FALSE;

    #if _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN
    if (gBuffEntry[buffIdx].rcnt0)
    {
        if (--gBuffEntry[buffIdx].rcnt0 == 0)
        {
            ipccSend = TRUE;
        }
    }
    else
    #elif _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN
    if (gBuffEntry[buffIdx].rcnt1)
    {
        if (--gBuffEntry[buffIdx].rcnt1 == 0)
        {
            ipccSend = TRUE;
        }
    }
    else
    #endif
    {
        Debug_Log(cLogFtl, cLogDebug, ("Buffer_Getofst rcnt already clear!! Laa|%X Buffidx|%d Sts|%d\n", laa, buffIdx, gBuffEntry[buffIdx].sts));
    }

    #if _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN
    if (ipccSend)
    {
        uint32_t *pEntry = NULL;
        BuffEntry_t tEntry = gBuffEntry[buffIdx];
        if(BUF_CHK_RCNT(tEntry, buffIdx) && ((pEntry = (uint32_t*)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2BUFF_IOSQ], sizeof(uint32_t))) != NULL))
        {
            *pEntry = DATA2BUFF_RELBUFF(buffIdx);
            HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2BUFF_IOSQ], sizeof(uint32_t));
        }
    }
    #endif

    return DWORD_MASK;
}

ATTR_ALWAYS_INLINE uint16_t Buffer_Search(uint32_t ru, uint32_t pg, uint32_t puIdx)
{
    // TimerTick_t timetick = HalTimer_ReadGlobalTimerTick();
    // uint32_t timer;
    // uint32_t loopcnt = 0;
    uint32_t paaL = ru | (pg << RU_BITS);
    uint32_t search  = FALSE;
    uint32_t hashcnt = gBuffHashTable[puIdx].hashcnt;
    uint32_t buffIdx = gBuffHashTable[puIdx].buffIdx;

    while ((buffIdx) && (hashcnt == 0))
    {
        hashcnt = gBuffHashTable[puIdx].hashcnt;
        buffIdx = gBuffHashTable[puIdx].buffIdx;
        // timer = HalTimer_GetElapsedTimeMsec(timetick);
        // if (timer > 1000)
        // {
        //     D_PRINTF("Search sts free re search pu|%d hashcnt.buf|%d.%4d XXXXX\n", puIdx, hashcnt, buffIdx);
        //     if (timer > 3000) break;
        // }
    }
    while ((hashcnt) && (buffIdx))
    {
        // D_PRINTF("chk buf Id|%x cPaa|%x Paa|%x c|%d\n", buffIdx, (paaL & RU_PAGE_MASK),smBuffEntry[buffIdx].paaL, hashcnt);
        BuffEntry_t tEntry = gBuffEntry[buffIdx];
        hashcnt--;

        if (tEntry.puIdx != puIdx)
        {
            hashcnt = gBuffHashTable[puIdx].hashcnt;
            buffIdx = gBuffHashTable[puIdx].buffIdx;
            // if (loopcnt > 5) D_PRINTF("Search not same pu|%d buf.pu|%4d.%d re search hashcnt.buf|%d.%4d\n", puIdx, buffIdx, tEntry.puIdx, hashcnt, buffIdx);
            // loopcnt++;
            search = TRUE;
        }
        else if (((tEntry.paaL & (BIT(RU_BITS) - 1)) == ru) && ((tEntry.paaL >> RU_BITS) < pg))
        {
            // D_PRINTF("Buffer_Search pg was deleted return 0\n");
            return BUF_DBG_1;
        }
        else if (tEntry.paaL == (paaL & RU_PAGE_MASK))
        {
            if ((gBuffEntry[buffIdx].sts == BUF_STS_FREE) || (gBuffEntry[buffIdx].sts >= BUF_STS_FLUSHDONE))
            {
                //D_PRINTF("Search hit sts|%d buf|%4d Ru|%x\n", smBuffEntry[buffIdx].sts, buffIdx, paaL & RU_MASK);
                return BUF_DBG_2;
            }
            #if _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN
                gBuffEntry[buffIdx].rcnt0++;
            #elif _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN
                gBuffEntry[buffIdx].rcnt1++;
            #endif

            return buffIdx;
        }

        if (search == FALSE)
        {
            if (hashcnt)
            {
                if (tEntry.next)
                {
                    buffIdx = tEntry.next;
                    // D_PRINTF("next s|%x c|%d\n", buffIdx, hashcnt);
                }
                else//next = 0
                {
                    if (tEntry.sts == BUF_STS_FREE)
                    {
                        hashcnt = gBuffHashTable[puIdx].hashcnt;
                        buffIdx = gBuffHashTable[puIdx].buffIdx;
                        // if (loopcnt > 5) D_PRINTF("Search sts free re search pu|%d hashcnt.buf|%d.%4d\n", puIdx, hashcnt, buffIdx);
                        // loopcnt++;
                    }
                    else
                    {
                        return BUF_DBG_3;
                    }
                }
            }
            else
            {
                if (tEntry.next)//check one more
                {
                    buffIdx = tEntry.next;
                    tEntry = gBuffEntry[buffIdx];
                    if (tEntry.puIdx != puIdx)
                    {
                        return BUF_DBG_4;
                    }
                    else if (tEntry.paaL == (paaL & RU_PAGE_MASK))
                    {
                        if ((gBuffEntry[buffIdx].sts == BUF_STS_FREE) || (gBuffEntry[buffIdx].sts >= BUF_STS_FLUSHDONE))
                        {
                            //D_PRINTF("Search hit sts|%d buf|%4d Ru|%x\n", smBuffEntry[buffIdx].sts, buffIdx, paaL & RU_MASK);
                            return BUF_DBG_5;
                        }
                        #if _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN
                            gBuffEntry[buffIdx].rcnt0++;
                        #elif _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN
                            gBuffEntry[buffIdx].rcnt1++;
                        #endif

                        return buffIdx;
                    }
                    else
                    {
                        return BUF_DBG_6;
                    }
                }
                else
                {
                    return BUF_DBG_7;
                }
            }
        }
        else
        {
            search = FALSE;
        }
    }
    return BUF_DBG_8;
}
