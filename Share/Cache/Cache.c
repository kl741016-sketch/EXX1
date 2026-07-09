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

#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"


#include "SharedVarsSoc.h"
#include "Ipc.h"

#include "HalFwQueueMgr.h"

#include "HalTimer.h"
#include "Debug.h"

#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN) && (LOADER  == DISABLE)
#include "Host.h"
#include "HostProtocol.h"
#include "NvmeFwia.h"
#include "HalNvmeDatm.h"
#include "HostMain.h"

#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
#include "Fio.h"
#include "Taa.h"
#include "HalTaa.h"
#include "DataProcessorIpc.h"
#include "DataMsg.h"
#include "DataMsgProc.h"
#include "BufMgr.h"
#include "Multichunk.h"
#include "reclainUnitManager.h"
#include "Raid.h"
#elif (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
#include "DataProcessorIpc.h"
#include "DataMsg.h"
#include "DataMsgProc.h"
#include "BufMgr.h"
#include "Multichunk.h"
#include "reclainUnitManager.h"
#include "Raid.h"
#endif

#include "Multichunk.h"
#include "DataMain.h"

#include "CacheInc.h"
#include "Cache.h"
#if (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
uint16_t gCurrentDieNum;
#include "Ftl.h"
#endif

#include "Debug.h"
#include "SerialFlash.h"

#if (LOADER == DISABLE)
#if (DATA_TRACELOG_ENABLE)
#include "TraceLogRecord.h"
#endif
#endif
//-----------------------------------------------------------------------------
//  Compile options
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
static const uint32_t cSubSegBlockCount = 32768;             ///< Sub-segment block size,
#endif

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
BufManager_t*       gBufMgr;
uint32_t*           readBufBMP;  // 1:Alloc 0:Free
CacheManager_t*     gCacheMgr;

#if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
uint8_t*            gR0XORBuffer;
uint8_t*            gR0Buffer;
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
uint8_t*            gR1XORBuffer;
uint8_t*            gR1Buffer;
#endif
//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
#if (LOADER  != DISABLE)
static void   Cache_Reset(void);
static Error_t  Cache_SsdMgr_init(void* pSsdBase, uint32_t numberOfSsd);

#elif (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
static Error_t  Cache_SsdMgr_init(void* pSsdBase, uint32_t numberOfSsd);
static void     InitIoSqCqPair(void);

#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
static void   Cache_Reset(void);
ATTR_ALWAYS_INLINE Error_t Cache_Alloc_BufferBmp(MsgRW_t* pRWMsg);
ATTR_ALWAYS_INLINE void Cache_Release_BufferBmp(MsgRW_t* pRWMsg);

void Cache_Alloc_ReadFullHitBlank(MsgData_t* pHcmdMsg);
void Cache_Alloc_ReadNoHit(MsgData_t* pHcmdMsg);
void Cache_Alloc_ReadNoHit_4K(MsgData_t* pHcmdMsg);
void Cache_Alloc_ReadPartialHit(MsgData_t* pHcmdMsg);
void Cache_Alloc_ReadFullHit(MsgData_t* pHcmdMsg);
ATTR_ALWAYS_INLINE void Cache_Alloc_ReadHWLL(MsgData_t* pHcmdMsg);
ATTR_ALWAYS_INLINE void Cache_Alloc_ReadHWLL_4K(MsgData_t* pHcmdMsg);
ATTR_ALWAYS_INLINE void Cache_ReqDone_ReadHWLL_ZL(FioReq_t* pReq);
#if TCG_ENABLE
void Cache_Alloc_ReadTCG(MsgData_t* pHcmdMsg);
#endif
void Cache_Alloc_Exception(MsgData_t* pHcmdMsg);

void Cache_ReqDone_ReadNoHit(FioReq_t* pReq);
void Cache_ReqDone_ReadNoHit_4K(FioReq_t* pReq);
void Cache_ReqDone_ReadPartialHit(FioReq_t* pReq);
void Cache_ReqDone_ReadFullHit(FioReq_t* pReq);
#if TCG_ENABLE
void Cache_ReqDone_ReadTCG(FioReq_t* pReq);
#endif
ATTR_ALWAYS_INLINE void Cache_ReqDone_ReadHWLL(FioReq_t* pReq);
ATTR_ALWAYS_INLINE void Cache_ReqDone_ReadHWLL_4K(FioReq_t* pReq);
ATTR_ALWAYS_INLINE void Cache_Alloc_ReadZC(MsgData_t* pHcmdMsg);
void Cache_ReqDone_Exception(FioReq_t* pReq);
#if(CO_SUPPORT_VERIFY)
void Cache_ReqDone_Verify(FioReq_t* pReq);
#endif
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
bool Cache_Raid_Recovery(FioReq_t* pReq, MsgRW_t* pRWMsg);
void Cache_ReqDone_RaidDataOut(FioReq_t* pReq);
void Cache_ReqDone_RaidXOR(FioReq_t* pReq);
#endif


void Cache_Error_Release(FioReq_t* pReq);
#if (TCG_ENABLE)
void Cache_Bufferhold_Release(MsgRW_t* pHcmdMsg, uint32_t tcg);
#else
void Cache_Bufferhold_Release(MsgRW_t* pHcmdMsg);
#endif
void Cache_FioJobFill(MsgRW_t* pRWMsg, FtlFragPba4B_t* pba4B, uint32_t cnt, uint32_t ofst, uint32_t clst, uint32_t auIdx, uint32_t msbPba, uint32_t msbEn);
void Cache_FioJobFill_Dmac(MsgRW_t* pRWMsg, uint32_t buffidx, uint32_t buffofst, uint32_t cnt, uint32_t ofst);
void Cache_FioJobFill_Zero(MsgRW_t* pRWMsg, uint32_t cnt, uint32_t ofst);
#endif
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
extern void ReadLatencyMonitor(uint16_t msgIdx);
#endif


ITCM_CODE
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
static uint32_t cCacheTotalSize = (CACHE_IF_SIZE * CACHE_IF_COUNT + CACHE_ZERO_SIZE * CACHE_ZERO_COUNT);

#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN) && (LOADER  == DISABLE)

#elif  (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) ||  (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)

    #define Cache_Alloc_Verify   Cache_Alloc_ReadPartialHit
    void (*gCbfCacheAlloc[CACHE_STATUS_COUNT])(MsgData_t* pHcmdMsg) =
    {
        Cache_Alloc_ReadNoHit,              // CACHE_R_NO_HIT
        Cache_Alloc_ReadNoHit_4K,           // CACHE_R_NO_HIT_4K
        Cache_Alloc_ReadPartialHit,         // CACHE_R_PARTIAL_HIT
        Cache_Alloc_ReadFullHit,            // CACHE_R_FULL_HIT
        Cache_Alloc_ReadZC,                 // CACHE_R_ZC
        Cache_Alloc_ReadHWLL,               // CACHE_R_HWLL
        Cache_Alloc_ReadHWLL_4K,            // CACHE_R_HWLL_4K
        Cache_Alloc_ReadHWLL,               // CACHE_R_HWLL_ZL
    #if (TCG_ENABLE)
        Cache_Alloc_ReadTCG,                // CACHE_R_TCG
    #endif
    #if(CO_SUPPORT_VERIFY)
        Cache_Alloc_Verify,                 // CACHE_V_PARTIAL_HIT,
    #endif
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        Cache_Alloc_Exception,              // CACHE_R_RAID_XOR
        Cache_Alloc_Exception,              // CACHE_R_RAID_DATAOUT
    #endif
    };
    COMPILE_ASSERT(sizeof(gCbfCacheAlloc) == (sizeof(uint32_t) * CACHE_STATUS_COUNT), "gCbfCacheAlloc size ERROR");

    void (*gCbfCacheReqDone[CACHE_STATUS_COUNT])(FioReq_t* pReq) =
    {
        Cache_ReqDone_ReadNoHit,            // CACHE_R_NO_HIT
        Cache_ReqDone_ReadNoHit_4K,         // CACHE_R_NO_HIT_4K
        Cache_ReqDone_ReadPartialHit,       // CACHE_R_PARTIAL_HIT
        Cache_ReqDone_ReadFullHit,          // CACHE_R_FULL_HIT
        Cache_ReqDone_Exception,            // CACHE_R_ZC
        Cache_ReqDone_ReadHWLL,             // CACHE_R_HWLL
        Cache_ReqDone_ReadHWLL_4K,          // CACHE_R_HWLL_4K
        Cache_ReqDone_ReadHWLL_ZL,          // CACHE_R_HWLL_ZL
    #if (TCG_ENABLE)
        Cache_ReqDone_ReadTCG,              // CACHE_R_TCG
    #endif
    #if(CO_SUPPORT_VERIFY)
        Cache_ReqDone_Verify,               // CACHE_V_PARTIAL_HIT,
    #endif
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        Cache_ReqDone_RaidXOR,              // CACHE_R_RAID_XOR
        Cache_ReqDone_RaidDataOut,          // CACHE_R_RAID_DATAOUT
    #endif
    };
    COMPILE_ASSERT(sizeof(gCbfCacheReqDone) == (sizeof(uint32_t) * CACHE_STATUS_COUNT), "gCbfCacheReqDone size ERROR");

#endif
//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Interface functions:
//-----------------------------------------------------------------------------
/**
 * One-time initialization of the Cache module.
 *
 * @param[in ]      N/A
 * @return          N/A
 */
DRAM_CODE void Cache_OneTimeInit(void)
{
#if (LOADER != DISABLE)
    uint32_t timeout = 0;
    uint32_t cacheEntryNum = 1;//CACHE_RW_TOTAL_COUNT;
    uint32_t numberOfSsd = 500; //NUM_OF_SSD;
    void*    pSsdBase    = NULL;

    gCacheMgr             = (CacheManager_t*)MEM_AllocDtcm(sizeof(CacheManager_t), 8);
    MEM_CLR(gCacheMgr, sizeof(CacheManager_t));

    gCacheMgr->cacheEntry = (void*)MEM_AllocDtcm(cacheEntryNum * sizeof(CacheEntry_t), 8);
    MEM_CLR(gCacheMgr->cacheEntry, cacheEntryNum * sizeof(CacheEntry_t));

    Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] Core init Entry State Addr|%X\n", gCacheMgr->cacheEntry));

    // Cache need waiting Host init done

    // Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] Waiting Host init done\n"));

    pSsdBase = (void*)MEM_AllocSids(numberOfSsd * sizeof(NvmeSsd_t), 16);
    Cache_SsdMgr_init(pSsdBase, numberOfSsd);

    Cache_Reset();

    Debug_Log(cLogCache, cLogAllLevels, ("[SBL] [CACHE] init Done\n"));
#else
    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)

        void*    pSsdBase    = NULL;
        uint32_t numberOfSsd = NUM_OF_SSD;

        Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] Init|C%dC%d\n", _CLUSTER_, _CORE_));

        smCache = (uint8_t*)DDR_AllocBuffer("smCache", cCacheTotalSize, 64);
        MEM_CLR(smCache ,ALIGN_CEIL(cCacheTotalSize , 64));
        Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] Cache=%X, size=%X\n", (uint32_t)smCache, cCacheTotalSize));

        //smZeroBuffer  = (uint8_t*)DDR_AllocBuffer("smZeroBuffer", 4 * CACHE_DEFAULT_SIZE, 64);
        //MEM_CLR(smZeroBuffer, WBUFFER_TOTAL_SIZE * sizeof(uint8_t)); // Need to Clear by another method, otherwise timeout.
        //Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] ZeroBuffer=%X, size=%X\n",  (uint32_t)smZeroBuffer, 4 * CACHE_DEFAULT_SIZE));

        smR0Buffer = (uint8_t*)DDR_AllocBuffer("smR0Buffer", RBUFFER_TOTAL_SIZE, 64);
        MEM_CLR(smR0Buffer ,ALIGN_CEIL(RBUFFER_TOTAL_SIZE , 64));
        //MEM_CLR(smR0Buffer, RBUFFER_TOTAL_SIZE * sizeof(uint8_t)); // Need to Clear by another method, otherwise timeout.
        Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] R0Buffer=%X, size=%X\n", (uint32_t)smR0Buffer, RBUFFER_TOTAL_SIZE));

        smR1Buffer = (uint8_t*)DDR_AllocBuffer("smR1Buffer", RBUFFER_TOTAL_SIZE, 64);
        MEM_CLR(smR1Buffer ,ALIGN_CEIL(RBUFFER_TOTAL_SIZE , 64));
        //MEM_CLR(smR1Buffer, RBUFFER_TOTAL_SIZE * sizeof(uint8_t)); // Need to Clear by another method, otherwise timeout.
        Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] R1Buffer=%X, size=%X\n", (uint32_t)smR1Buffer, RBUFFER_TOTAL_SIZE));

        // Setup SSD MGR
        Debug_Log(cLogCache, cLogInfo, ("R8 [SSD Table] Init\n"));
        pSsdBase = (void*)MEM_AllocSids(numberOfSsd * sizeof(NvmeSsd_t), 16);
        ASSERT(pSsdBase != NULL);

        Cache_SsdMgr_init(pSsdBase, numberOfSsd);

        smFlagInitCache = true;

        #if (FWIA_EN == true)
        Debug_Log(cLogCache, cLogAllLevels, ("[HOST] Init FWIA FWLL\n"));
        InitIoSqCqPair();   //Init cmd queue
        #endif

        #if (BOOT_TRACELOG_ENABLE == TRUE)
        TraceLogHostCacheInitInfo_t traceLogHostCacheInitInfo = {0};
        traceLogHostCacheInitInfo.smCacheAddr = (uint32_t)smCache;
        traceLogHostCacheInitInfo.smCacheSize = cCacheTotalSize;
        traceLogHostCacheInitInfo.smR0BufAddr = (uint32_t)smR0Buffer;
        traceLogHostCacheInitInfo.smR0BufSize = RBUFFER_TOTAL_SIZE;
        traceLogHostCacheInitInfo.smR1BufAddr = (uint32_t)smR1Buffer;
        traceLogHostCacheInitInfo.smR1BufSize = RBUFFER_TOTAL_SIZE;
        TRACELOG_RECORD_INFO(cTrHostCacheInitInfo, &traceLogHostCacheInitInfo, sizeof(TraceLogHostCacheInitInfo_t));
        #endif

    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)

        uint32_t timeout = 0;

        gCacheMgr   = (CacheManager_t*)MEM_AllocDtcm(sizeof(CacheManager_t), 8);
        MEM_CLR(gCacheMgr, sizeof(CacheManager_t));
        gBufMgr     = (BufManager_t*)MEM_AllocDtcm(sizeof(BufManager_t), 4);
        MEM_CLR(gBufMgr, sizeof(BufManager_t));

        readBufBMP  = (uint32_t*)MEM_AllocDtcm((RBUFFER_ENTRY_COUNT >> 5) * sizeof(uint32_t), 4);
        MEM_CLR(readBufBMP, (RBUFFER_ENTRY_COUNT >> 5) * sizeof(uint32_t));

        // Cache need waiting Host init done

        Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] Waiting Host init done\n"));

        while (smFlagInitCache != true) // Wait Host alloc Cache
        {
            HalTimer_DelayUsec(10);
            timeout++;
            ASSERT(timeout < (300 * 1000 * 1000 / 10));
        }

        gR1Buffer = smR1Buffer;
        Cache_Reset();

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        smR1XORBuffer = (uint8_t*)DDR_AllocBuffer("smR1XORBuffer", RXORBUFFER_TOTAL_SIZE, 64);
        MEM_CLR(smR1XORBuffer ,ALIGN_CEIL(RXORBUFFER_TOTAL_SIZE , 64));
        Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] R1XOR=%X, size=%X\n", (uint32_t)smR1XORBuffer, RXORBUFFER_TOTAL_SIZE));
        gR1XORBuffer = smR1XORBuffer;
        #endif

        gBufMgr->freeCnt = RBUFFER_ENTRY_COUNT;

        Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] init Done\n"));
        gCurrentDieNum = 0;

        //smFirstWIdx    = 0;

    #elif (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)

        uint32_t timeout = 0;

        gCacheMgr  = (CacheManager_t*)MEM_AllocDtcm(sizeof(CacheManager_t), 8);
        MEM_CLR(gCacheMgr, sizeof(CacheManager_t));
        gBufMgr    = (BufManager_t*)MEM_AllocDtcm(sizeof(BufManager_t), 4);
        MEM_CLR(gBufMgr, sizeof(BufManager_t));

        readBufBMP = (uint32_t*)MEM_AllocDtcm((RBUFFER_ENTRY_COUNT >> 5) * sizeof(uint32_t), 4);
        MEM_CLR(readBufBMP, (RBUFFER_ENTRY_COUNT >> 5) * sizeof(uint32_t));

        // Cache need waiting Host init done

        Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] Waiting Host init done\n"));

        while (smFlagInitCache != true) // Wait Host alloc Cache
        {
            HalTimer_DelayUsec(10);
            timeout++;
            ASSERT(timeout < (300 * 1000 * 1000 / 10));
        }

        gR0Buffer = smR0Buffer;

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        smR0XORBuffer = (uint8_t*)DDR_AllocBuffer("smR0XORBuffer", RXORBUFFER_TOTAL_SIZE, 64);
        MEM_CLR(smR0XORBuffer ,ALIGN_CEIL(RXORBUFFER_TOTAL_SIZE , 64));
        Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] R0XOR=%X, size=%X\n", (uint32_t)smR0XORBuffer, RXORBUFFER_TOTAL_SIZE));
        gR0XORBuffer = smR0XORBuffer;
        #endif
        gBufMgr->freeCnt  = RBUFFER_ENTRY_COUNT;

        Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] init Done\n"));
        gCurrentDieNum = 0;

    #elif (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)

    // Alloc RamDrive (this shared memory is diff cluster)
    // smRamDrive = (void*)MEM_AllocBuffer(RAMDISK_CAP, 4);
    // ASSERT(smRamDrive != NULL);
    // MEM_CLR(smRamDrive, RAMDISK_CAP * sizeof(uint8_t));
    // Debug_Log(cLogCache, cLogAllLevels, ("R8 [CACHE] Ramdrive=%X, size=%X\n", (uint32_t)smRamDrive, RAMDISK_CAP));

    #endif
#endif
}

#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN) || (LOADER  != DISABLE)
//-----------------------------------------------------------------------------
/**
    @brief  Configure the Host SSD table.

    @param[in]  pSsdBase            SSD Table base address
    @param[in]  numberOfSsd         number of SSD entries

    @return    Error code           cEcNoError: No Error
                                    cEcError: pSsdBase is NULL
 **/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t Cache_SsdMgr_init(void* pSsdBase, uint32_t numberOfSsd)
{
    MEM_CLR(&smSSDTable, sizeof(SsdTableMgr_t));

    smSSDTable.pHostSsd = (NvmeSsd_t*)pSsdBase;

    Debug_Log(cLogCache, cLogAllLevels, ("[HOST_SSD] alloc Base=0x%X\n", pSsdBase));

    if (smSSDTable.pHostSsd == NULL)
    {
        Debug_Log(cLogNvme, cLogError, ("The HostSsdTable address is not set.\n"));
        return cEcError;
    }

    MEM_CLR(pSsdBase, numberOfSsd * sizeof(NvmeSsd_t));

    // Setup DTAM Address mode
    #if (LOADER  == DISABLE)
    HalNvme_DatmSetAddressMode(SSD_ADDRESS_MODE);
    HalNvme_DatmSetHostSsdTable(numberOfSsd, numberOfSsd, DATM_ADDRESS_FW2HW((uint32_t)pSsdBase), DATM_ADDRESS_FW2HW((uint32_t)pSsdBase), cSubSegBlockCount, DEFAULT_SSD_FETCHER_DW_MODE);
    #endif
    Debug_Log(cLogCache, cLogAllLevels, ("[HOST_SSD] Base=0x%X, Count=0x%X\n", smSSDTable.pHostSsd, numberOfSsd));

    return cEcNoError;
}
#endif

#if (LOADER != DISABLE)
void Cache_Reset(void)
{
    #if (_CACHE_ == CACHE_SIMPLE)
    uint32_t numberOfSsd = 500; //NUM_OF_SSD;
    uint32_t idx = 0;

    // Reset SSD setup
    MEM_CLR(smSSDTable.pHostSsd, (uint32_t)numberOfSsd * sizeof(NvmeSsd_t));
    // Init NULL Cache
    // smSSDTable.pHostSsd[SSD_NULL_START].prevIndex = smSSDTable.pHostSsd[SSD_NULL_START].nextIndex =  SSD_NULL_START;
    smSSDTable.pHostSsd[SSD_NULL_START].nextIndex = SSD_NULL_START;
    gCacheMgr->cacheEntry[SSD_NULL_START].laa  = DWORD_MASK;

    smSSDTable.pHostSsd[SSD_NULL_START].startAddress =  ((uint32_t)smCache +  CACHE_NULL_START                     * CACHE_NULL_SIZE) >> 2;
    smSSDTable.pHostSsd[SSD_NULL_START].endAddress   = (((uint32_t)smCache + (CACHE_NULL_START + CACHE_NULL_COUNT) * CACHE_NULL_SIZE) >> 2) - 1;


    // smSSDTable.pHostSsd[SSD_RW_START].prevIndex = SSD_NULL_START;
    smSSDTable.pHostSsd[SSD_RW_END].nextIndex   = SSD_NULL_START;

    // Init Admin Cache
    smSSDTable.pHostSsd[SSD_IF_START].startAddress = smSSDTable.pHostSsd[SSD_DUMMY_END].endAddress + 1;
    smSSDTable.pHostSsd[SSD_IF_START].endAddress   = ((smSSDTable.pHostSsd[SSD_IF_START].startAddress + (CACHE_IF_SIZE >> 2)) - 1);
    // Init Others SSD
    for (idx = 1; idx < numberOfSsd; idx++)
    {
        // smSSDTable.pHostSsd[idx].prevIndex = idx - 1;
        smSSDTable.pHostSsd[idx].nextIndex = idx + 1;
    }

    // smSSDTable.pHostSsd[SSD_OTHER_START].prevIndex  = SSD_NULL_START;
    smSSDTable.pHostSsd[SSD_OTHER_END].nextIndex    = SSD_NULL_START;

    // Init Cache Manager
    // W_Cache
    gCacheMgr->head[SSD_POOL_FREE]   = &smSSDTable.pHostSsd[SSD_RW_START];
    gCacheMgr->tail[SSD_POOL_FREE]   = &smSSDTable.pHostSsd[SSD_RW_END];
    gCacheMgr->ssdCnt[SSD_POOL_FREE] = 0;

    // WO_Cache
    gCacheMgr->head[SSD_POOL_OTHER]   = &smSSDTable.pHostSsd[1];
    gCacheMgr->tail[SSD_POOL_OTHER]   = &smSSDTable.pHostSsd[numberOfSsd-1];
    gCacheMgr->ssdCnt[SSD_POOL_OTHER] = numberOfSsd-1;
    #endif
    // Cache_DumpInfo(0xa);
}
#endif

#if ((_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (LOADER != DISABLE))
//-----------------------------------------------------------------------------
/**
    Pop other SSD from other pool

    @param[in]  SSD pool
    @param[in]  head pointer of SSD
    @param[in]  tail pointer of SSD
    @param[in]  SSD count
**/
//-----------------------------------------------------------------------------
void Cache_PopSSD_Other(uint16_t pool, NvmeSsd_t* pHead, NvmeSsd_t* pTail, uint16_t Count)
{
    #if (_CACHE_ == CACHE_SIMPLE)
    if (gCacheMgr->ssdCnt[pool] < Count)
    {
        D_PRINTF("P|%X C|%X Count|%X\n", pool, gCacheMgr->ssdCnt[pool], Count);
    }
    ASSERT(gCacheMgr->ssdCnt[pool] >= Count);

    if (gCacheMgr->tail[pool] == pTail)
    {
        gCacheMgr->head[pool] = gCacheMgr->tail[pool] = NULL;
    }
    else
    {
        gCacheMgr->head[pool] = &smSSDTable.pHostSsd[pTail->nextIndex];
    }

    pTail->nextIndex = SSD_NULL_START;
    gCacheMgr->ssdCnt[pool] -= Count;
    #endif
}
#endif

#if ((_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN) && (LOADER == DISABLE))
void Cache_Reset(void)
{
    uint32_t numberOfSsd = NUM_OF_SSD;
    uint32_t idx = 0;

    // Reset SSD setup
    MEM_CLR(smSSDTable.pHostSsd, (uint32_t)numberOfSsd * sizeof(NvmeSsd_t));


    // Init Zero Cache
    smSSDTable.pHostSsd[SSD_ZERO_START].startAddress = ((uint32_t)(smCache) >> 2);
    smSSDTable.pHostSsd[SSD_ZERO_START].endAddress   = ((smSSDTable.pHostSsd[SSD_ZERO_START].startAddress + (CACHE_ZERO_SIZE >> 2)) - 1);

    // Init Admin Cache
    smSSDTable.pHostSsd[SSD_IF_START].startAddress = smSSDTable.pHostSsd[SSD_ZERO_START].endAddress + 1;
    smSSDTable.pHostSsd[SSD_IF_START].endAddress   = ((smSSDTable.pHostSsd[SSD_IF_START].startAddress + (CACHE_IF_SIZE >> 2)) - 1);

    // Init Others SSD
    for (idx = SSD_OTHER_START; idx < SSD_OTHER_END; idx++)
    {
        smSSDTable.pHostSsd[idx].nextIndex = idx + 1;
    }

    for (idx = SSD_RW_START; idx < SSD_RW_END; idx++)
    {
        smSSDTable.pHostSsd[idx].nextIndex = idx + 1;
    }
    smSSDTable.pHostSsd[SSD_OTHER_END].nextIndex    = SSD_NULL_START;

    // Init Cache Manager
    // W_Cache
    gCacheMgr->head[SSD_POOL_FREE]   = &smSSDTable.pHostSsd[SSD_RW_START];
    gCacheMgr->tail[SSD_POOL_FREE]   = &smSSDTable.pHostSsd[SSD_RW_END];
    gCacheMgr->ssdCnt[SSD_POOL_FREE] = SSD_RW_COUNT;

    // WO_Cache
    gCacheMgr->head[SSD_POOL_OTHER]   = &smSSDTable.pHostSsd[SSD_OTHER_START];
    gCacheMgr->tail[SSD_POOL_OTHER]   = &smSSDTable.pHostSsd[SSD_OTHER_END];
    gCacheMgr->ssdCnt[SSD_POOL_OTHER] = SSD_OTHER_COUNT;
}
//-----------------------------------------------------------------------------
/**
    Cache Req Done: SysInfo

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
// void Cache_ReqDone_SysInfo(FioReq_t* pReq)
// {
//     FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
// }

//-----------------------------------------------------------------------------
/**
    Cache Track Error: SysInfo

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
// void Cache_TrkError_SysInfo(FioReq_t* pReq)
// {
//     FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
// }
#endif


#if ((_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) && (LOADER == DISABLE))

// void Cache_Alloc_ReadFullHitBlank(MsgData_t* pHcmdMsg)
// {
//     MsgRW_t* pRWMsg = (MsgRW_t*)pHcmdMsg;

//     pRWMsg->ssdIndex = SSD_ZERO_START;
// }
//-----------------------------------------------------------------------------
/**
    Cache allocation: Read cmd without cache hit

    @param[in]  pHcmdMsg
**/
//-----------------------------------------------------------------------------
void Cache_Alloc_ReadNoHit(MsgData_t* pHcmdMsg)
{
    MsgRW_t*        pRWMsg = (MsgRW_t*)pHcmdMsg;
    BuffHold_t*     buffHold;
    FtlFragPba4B_t* pba4B;
    uint32_t        laa, laaS, laaE, ssdcnt, idx = 0, cnt = 0;
    uint32_t        prevPba = DWORD_MASK, prevMsb = DWORD_MASK, prevfrag = DWORD_MASK, cmdIdx = pRWMsg->xferEntry.hostCmdId;
    uint8_t         msbPba = 0;
    uint8_t         msbEn = gFtlMsbEnable;

    ssdcnt          = pRWMsg->ssdCnt;
    laa      = laaS = pRWMsg->xferEntry.laa;
    laaE     = laaS + ssdcnt;
    buffHold = (BuffHold_t*)&gHoldBufIdx[cmdIdx >> 1];
    do
    {
        pba4B  = (FtlFragPba4B_t*)&gTaaReadPba[(cmdIdx >> 1)].Pba[idx];
        msbPba = buffHold->msbPba[idx];

        if (prevPba == DWORD_MASK)
        {
            prevPba  = pba4B->all32 & PBA_ClST_MASK;
            prevMsb  = msbPba;
            prevfrag = pba4B->b.clst;
        }

        if (((pba4B->all32 & PBA_ClST_MASK) != prevPba) || (prevMsb != msbPba) || (pba4B->b.clst != prevfrag))
        {
            Cache_FioJobFill(pRWMsg, (FtlFragPba4B_t*)&prevPba, cnt, (laa - laaS - cnt), (prevfrag - cnt), 0, prevMsb, msbEn);

            cnt      = 0;
            prevPba  = pba4B->all32 & PBA_ClST_MASK;
            prevMsb  = msbPba;
            prevfrag = pba4B->b.clst + 1;
        }
        else
        {
            prevfrag++;
        }

        idx++;
        laa++;
        cnt++;
    }while (laa < laaE);

    if (cnt)
    {
        Cache_FioJobFill(pRWMsg, pba4B, cnt, (laa - laaS - cnt), (pba4B->b.clst + 1 - cnt), 0, msbPba, msbEn);
    }

    if(idx != ssdcnt)
    {
        D_PRINTF("laa|%x laaS|%x laaE|%x ssdcnt|%x idx|%x\n", laa, laaS, laaE, ssdcnt, idx);
        D_PRINTF("IDX|%d OP[%d] cmdIdx[%3d] E[%x] css[%x] Laa[%X] nb[%d] ssdCnt[%d] xf.me[%d.%d] div[%d] srv[%d]\n"
        , GET_DMSG_INDEX_FROM_PTR(pRWMsg)
        , pRWMsg->xferEntry.opCode
        , pRWMsg->xferEntry.hostCmdId
        , pRWMsg->error
        , pRWMsg->css
        , pRWMsg->xferEntry.laa
        , pRWMsg->xferEntry.nb
        , pRWMsg->ssdCnt
        , pRWMsg->rd.xferDone
        , pRWMsg->rd.mediaDone
        , pRWMsg->rd.divCnt
        , pRWMsg->rd.srvCnt);
    #if (DATA_TRACELOG_ENABLE)
        TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
        TraceLogDataUnexpectedErr.AssertId = 0x70;
        TraceLogDataUnexpectedErr.Param[0] = pRWMsg->ssdCnt;
        TraceLogDataUnexpectedErr.Param[1] = pRWMsg->rd.divCnt;
        TraceLogDataUnexpectedErr.Param[2] = pRWMsg->rd.srvCnt;
        TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
    #endif
        ASSERT(idx == ssdcnt);
    }
}

//-----------------------------------------------------------------------------
/**
    Cache allocation: Read cmd without cache hit (4K)

    @param[in]  pHcmdMsg
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Cache_Alloc_ReadNoHit_4K(MsgData_t* pHcmdMsg)
{
    MsgRW_t*        pRWMsg = (MsgRW_t*)pHcmdMsg;
    FioReq_t*       pReq   = NULL;
    FtlFragPba4B_t* pba4B;
    uint32_t        waitPool = 0;
    uint32_t        cmdIdx = pRWMsg->xferEntry.hostCmdId;

    pba4B    = (FtlFragPba4B_t*)&gTaaReadPba[(cmdIdx >> 1)].Pba[0];
    pReq     = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    // Issue TAA Req Done
    pReq->pMsgHost               = (uint32_t*)pRWMsg;
    // pReq->sq.nsId                = pRWMsg->xferEntry.nsId;
    pReq->reqHdr.op              = cReqMediaRead;
    pReq->reqHdr.die             = pRWMsg->rd.die;
    pReq->reqHdr.readFlowCtrl    = cXferFwll;
    #if (METADATA_FUNC_SUPPORT == TRUE)
    pReq->reqHdr.auFmt           = pRWMsg->xferEntry.dataFormat + cMediaAuFmtE2e512BAux;
    #else
    pReq->reqHdr.auFmt           = cMediaAuFmtE2e512BAux; // cMediaAuFmtE2e4KBAux
    #endif
    pReq->reqHdr.sqId            = pRWMsg->xferEntry.ioRd.sqId;
    pReq->sq.css                 = pRWMsg->css;
    pReq->sq.paaCnt              = 1;
    pReq->sq.sAu                 = 0;
    pReq->sq.flag                = 0;
    pReq->sq.bufAddr             = ((SM_R_BUFFER + (pRWMsg->bufIdx * CACHE_MAXIMUM_SIZE)) >> 2);//((SM_R_BUFFER + (pRWMsg->bufIdx * gAuFmtSize[pRWMsg->xferEntry.dataFormat - cDeviceDataFormatHost512B])) >> 2);
    pReq->sq.cmdIdx              = cmdIdx;
    pReq->sq.paaAddr             = pba4B->all32;
    pReq->readofst               = 0;

    Data_ProcMediaReq((BE_CORE_ID(pReq->reqHdr.die)), pReq);
    pRWMsg->rd.divCnt++;
}
#if TCG_ENABLE
//-----------------------------------------------------------------------------
/**
    Cache allocation: Read cmd without cache hit (TCG)

    @param[in]  pHcmdMsg
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Cache_Alloc_ReadTCG(MsgData_t* pHcmdMsg)
{
    MsgRW_t*        pRWMsg = (MsgRW_t*)pHcmdMsg;
    FioReq_t*       pReq   = NULL;
    FtlFragPba4B_t* pba4B;
    BuffHold_t*     buffHold;
    uint32_t        tcgBuff = pRWMsg->xferEntry.TcgRead.buffer;
    uint32_t lbaf   = (pRWMsg->rd.tcgType == TCG_TYPE_ADMIN) ? cDeviceDataFormatHost512B : pRWMsg->xferEntry.dataFormat;
    uint32_t nsId   = (pRWMsg->rd.tcgType == TCG_TYPE_ADMIN) ? 0 : pRWMsg->xferEntry.nsId;  // ????admin nsId?
    buffHold = (BuffHold_t*)&gHoldBufIdx[DATA_TCG_RESV_IDX];
    pba4B    = (FtlFragPba4B_t*)&gTaaReadPba[DATA_TCG_RESV_IDX].Pba[0];
    pReq     = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    Debug_Log(cLogData, cLogInfo, ("[TCG] R laa|%X left|%2d pba|%X buf.ofst|%d.%d  alloc\n", pRWMsg->xferEntry.laa, pRWMsg->xferEntry.totalNlb, pba4B->all32, buffHold->buffidx[0], buffHold->ofst[0]));

    pReq->pMsgHost               = (uint32_t*)pRWMsg;
    pReq->sq.css                 = pRWMsg->css;
    pReq->sq.paaCnt              = 1;
    pReq->sq.sAu                 = 0;
    pReq->sq.flag                = 0;
    pReq->sq.cmdIdx              = pRWMsg->xferEntry.hostCmdId;
    pReq->reqHdr.readFlowCtrl    = cXferFwll;
// #if (METADATA_FUNC_SUPPORT == TRUE)// Need to check????????????????
//     pReq->reqHdr.auFmt           = (pRWMsg->rd.tcgType == TCG_TYPE_ADMIN) ? cMediaAuFmtE2e512BAux : (pRWMsg->xferEntry.dataFormat + cMediaAuFmtE2e512BAux);
// #else
    pReq->reqHdr.auFmt           = cMediaAuFmtE2e512BAux;
// #endif
    pReq->readofst               = 0;

    if (pba4B->all32 == DWORD_MASK) // Zero Case
    {
        pReq->reqHdr.op              = cReqMediaDmacZeroBuf;
        pReq->sq.bufAddr             = (uint32_t)(smZeroBufAddr[SUP_NUM_OF_NAMESPACES]);//all zero buffer
        pReq->reqHdr.die             = gCurrentDieNum;
        if ((++gCurrentDieNum) >= gNfInfo.numDie)
        {
            gCurrentDieNum = 0;
        }
        if (pRWMsg->rd.tcgType == TCG_TYPE_ADMIN)
        {
            pReq->sq.paaAddr         = ((tcgBuff) >> 2);
        }
        else
        {
            pReq->sq.paaAddr         = ((SM_R_BUFFER + (pRWMsg->bufIdx * CACHE_MAXIMUM_SIZE)) >> 2) + (((tcgBuff) * gAuFmtSize[lbaf - cDeviceDataFormatHost512B]) >> 2);
        }
        Debug_Log(cLogData, cLogDebug, ("[TCG] R CID|%3d Zero left|%2d\n", pRWMsg->xferEntry.hostCmdId, pRWMsg->xferEntry.totalNlb));
    }
    else
    {
        if (buffHold->buffidx[0]) // Hit Case
        {
            uint32_t buffidx = buffHold->buffidx[0];
            uint64_t wBfStartAddr = (buffidx < W_FAST_BUF_START_IDX)? (uint64_t)smWBufferStartAddr : smWBufferFastStartAddr;
            uint32_t waitPool, addrBufIdx = (buffidx < W_FAST_BUF_START_IDX)? buffidx : (buffidx - W_FAST_BUF_START_IDX);
            uint32_t cau_size  = CACHE_LBAFMT_SIZE(lbaf);
            uint32_t cau_shift = _deviceDataFormatList[lbaf].cau_shift;

            // Issue TAA Req Done
            pReq->reqHdr.op              = cReqMediaDmacWriteBuf;
            pReq->sq.bufAddr             = (uint64_t)(wBfStartAddr + addrBufIdx * WBUFFER_ENTRY_SIZE + buffHold->ofst[0] * (cau_size << cau_shift));
            pReq->reqHdr.die             = gCurrentDieNum;
            if ((++gCurrentDieNum) >= gNfInfo.numDie)
            {
                gCurrentDieNum = 0;
            }
            if (pRWMsg->rd.tcgType == TCG_TYPE_ADMIN)
            {
                pReq->sq.paaAddr         = ((tcgBuff) >> 2);
            }
            else
            {
                pReq->sq.paaAddr         = ((SM_R_BUFFER + (pRWMsg->bufIdx * CACHE_MAXIMUM_SIZE)) >> 2) + (((tcgBuff) * gAuFmtSize[lbaf - cDeviceDataFormatHost512B]) >> 2);
            }
            Debug_Log(cLogData, cLogDebug, ("[TCG] R CID|%3d Hit left|%2d\n", pRWMsg->xferEntry.hostCmdId, pRWMsg->xferEntry.totalNlb));
        }
        else // Nand Read
        {
            // Issue TAA Req Done
            pReq->reqHdr.op              = cReqMediaRead;
            pReq->reqHdr.die             = pRWMsg->rd.die;
            if (pRWMsg->rd.tcgType == TCG_TYPE_ADMIN)
            {
                pReq->sq.bufAddr         = ((tcgBuff) >> 2);
            }
            else
            {
                pReq->sq.bufAddr         = ((SM_R_BUFFER + (pRWMsg->bufIdx * CACHE_MAXIMUM_SIZE)) >> 2) + (((tcgBuff) * gAuFmtSize[lbaf - cDeviceDataFormatHost512B]) >> 2);
            }
            pReq->sq.paaAddr             = pba4B->all32;
            Debug_Log(cLogData, cLogDebug, ("[TCG] R CID|%3d Nand left|%2d\n", pRWMsg->xferEntry.hostCmdId, pRWMsg->xferEntry.totalNlb));
        }
    }
    Data_ProcMediaReq((BE_CORE_ID(pReq->reqHdr.die)), pReq);
    pRWMsg->rd.divCnt++;
}
#endif
//-----------------------------------------------------------------------------
/**
    Cache allocation: Read cmd with full cache hit

    @param[in]  pHcmdMsg
**/
//-----------------------------------------------------------------------------
void Cache_Alloc_ReadPartialHit(MsgData_t* pHcmdMsg)
{
    MsgRW_t*  pRWMsg = (MsgRW_t*)pHcmdMsg;
    FtlFragPba4B_t* pba4B;
    BuffHold_t*     buffHold;
    uint32_t        laa, laaS, laaE, ssdcnt;
    uint32_t        prevPba = DWORD_MASK, prevCe = DWORD_MASK, prevfrag = DWORD_MASK;
    uint32_t        idx = 0, cnt = 0;
    uint16_t        cmdIdx = pRWMsg->xferEntry.hostCmdId;
    uint16_t        ofst = WORD_MASK, prevofst = WORD_MASK, buffIdx = WORD_MASK, prevbuffIdx = WORD_MASK, msbPba = WORD_MASK, prevmsbPba = WORD_MASK;
    uint8_t         zlcnt = 0;
    uint8_t         msbEn = gFtlMsbEnable;

    ssdcnt      = pRWMsg->ssdCnt;
    laa  = laaS = pRWMsg->xferEntry.laa;
    laaE = laaS + ssdcnt;
    buffHold = (BuffHold_t*)&gHoldBufIdx[cmdIdx >> 1];
    do
    {
        pba4B   = (FtlFragPba4B_t*)&gTaaReadPba[(cmdIdx >> 1)].Pba[idx];
        buffIdx = buffHold->buffidx[idx];
        ofst    = buffHold->ofst[idx];
        msbPba  = buffHold->msbPba[idx];

        if (buffIdx)//HIT
        {
            if (prevbuffIdx == WORD_MASK)
            {
                prevbuffIdx = buffIdx;
                prevofst    = ofst;
                if (prevPba != DWORD_MASK)//Last is Media read
                {
                    if (prevPba != PBA_ClST_MASK)
                    {
                        Cache_FioJobFill(pRWMsg, (FtlFragPba4B_t*)&prevPba, cnt, (laa - laaS - cnt), (prevfrag - cnt), 0, prevmsbPba, msbEn);
                    }
                    else
                    {
                        Cache_FioJobFill_Zero(pRWMsg, cnt, (laa - laaS - cnt));
                        zlcnt = 0;
                    }
                    prevPba    = DWORD_MASK;
                    prevfrag   = DWORD_MASK;
                    prevmsbPba = WORD_MASK;
                    cnt        = 0;
                }
            }

            if ((prevbuffIdx != buffIdx) || ((prevofst + cnt) != ofst))
            {
                //Send pReq(Hit case)
                Cache_FioJobFill_Dmac(pRWMsg, prevbuffIdx, prevofst, cnt, (laa - laaS - cnt));

                prevbuffIdx = buffIdx;
                prevofst    = ofst;
                cnt         = 0;
            }
        }
        else//NO HIT
        {
            if (prevPba == DWORD_MASK)
            {
                prevPba    = pba4B->all32 & PBA_ClST_MASK;
                prevmsbPba = msbPba;
                if (prevbuffIdx != WORD_MASK)
                {
                    //Send pReq  (Prev Hit case)
                    Cache_FioJobFill_Dmac(pRWMsg, prevbuffIdx, prevofst, cnt, (laa - laaS - cnt));

                    prevbuffIdx = WORD_MASK;
                    prevofst    = WORD_MASK;
                    cnt         = 0;
                }
            }

            if (((pba4B->all32 & PBA_ClST_MASK) != prevPba) || (prevmsbPba != msbPba))
            {
                if (prevPba != PBA_ClST_MASK)
                {
                    Cache_FioJobFill(pRWMsg, (FtlFragPba4B_t*)&prevPba, cnt, (laa - laaS - cnt), (prevfrag - cnt), 0, prevmsbPba, msbEn);
                }
                else
                {
                    Cache_FioJobFill_Zero(pRWMsg, cnt, (laa - laaS - cnt));
                    zlcnt = 0;
                }
                cnt        = 0;
                prevPba    = pba4B->all32 & PBA_ClST_MASK;
                prevmsbPba = msbPba;

                if (pba4B->all32 == DWORD_MASK)
                {
                    prevfrag = pba4B->b.clst;
                    zlcnt ++;
                }
                else
                    prevfrag = pba4B->b.clst + 1;
            }
            else
            {
                if (prevfrag == DWORD_MASK)
                {
                    prevfrag = pba4B->b.clst;
                }

                if ((pba4B->b.clst != prevfrag)||(zlcnt == 4))
                {
                    buffIdx = buffHold->buffidx[laa - laaS - cnt];

                    if (prevPba != PBA_ClST_MASK)
                    {
                        Cache_FioJobFill(pRWMsg, (FtlFragPba4B_t*)&prevPba, cnt, (laa - laaS - cnt), (prevfrag - cnt), 0, prevmsbPba, msbEn);
                    }
                    else
                    {
                        Cache_FioJobFill_Zero(pRWMsg, cnt, (laa - laaS - cnt));
                        zlcnt = 0;
                    }

                    cnt        = 0;
                    prevPba    = pba4B->all32 & PBA_ClST_MASK;
                    prevmsbPba = msbPba;

                    if (pba4B->all32 == DWORD_MASK)
                    {
                        prevfrag = pba4B->b.clst;
                        zlcnt ++;
                    }
                    else
                        prevfrag = pba4B->b.clst + 1;
                }
                else
                {
                    if (pba4B->all32 == DWORD_MASK)
                    {
                        prevfrag = pba4B->b.clst;
                        zlcnt++;
                    }
                    else
                    {
                        prevfrag++;
                    }
                }
            }
        }
        idx++;
        laa++;
        cnt++;
    }while (laa < laaE);

    if (cnt)
    {
        if (prevbuffIdx != WORD_MASK)
        {
            //Send pReq(Hit case)
            Cache_FioJobFill_Dmac(pRWMsg, prevbuffIdx, prevofst, cnt, (laa - laaS - cnt));
        }
        else if (pba4B->all32 != DWORD_MASK)
        {
            Cache_FioJobFill(pRWMsg, pba4B, cnt, (laa - laaS - cnt), (pba4B->b.clst + 1 - cnt), 0, msbPba, msbEn);
        }
        else
        {
            Cache_FioJobFill_Zero(pRWMsg, cnt, (laa - laaS - cnt));
        }
    }

    if(idx != ssdcnt)
    {
        Debug_Log(cLogData, cLogError,("laa|%x laaS|%x laaE|%x ssdcnt|%x idx|%x\n", laa, laaS, laaE, ssdcnt, idx));
    #if (DATA_TRACELOG_ENABLE)
        TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
        TraceLogDataUnexpectedErr.AssertId = 0x71;
        TraceLogDataUnexpectedErr.Param[0] = pRWMsg->ssdCnt;
        TraceLogDataUnexpectedErr.Param[1] = idx;
        TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
    #endif
        ASSERT(idx == ssdcnt);
    }

}

//-----------------------------------------------------------------------------
/**
    Cache allocation: Read cmd with full cache hit

    @param[in]  pHcmdMsg
**/
//-----------------------------------------------------------------------------
void Cache_Alloc_ReadFullHit(MsgData_t* pHcmdMsg)
{
    MsgRW_t*        pRWMsg = (MsgRW_t*)pHcmdMsg;
    BuffHold_t*     buffHold;
    uint32_t        laa, laaS, laaE, ssdcnt;
    uint32_t        idx = 0, cnt = 0;
    uint16_t        ofst = WORD_MASK, prevofst = WORD_MASK, buffIdx = WORD_MASK, prevbuffIdx = WORD_MASK, cmdIdx = pRWMsg->xferEntry.hostCmdId;

    ssdcnt      = pRWMsg->ssdCnt;
    laa  = laaS = pRWMsg->xferEntry.laa;
    laaE = laaS + ssdcnt;
    buffHold = (BuffHold_t*)&gHoldBufIdx[cmdIdx >> 1];

    do
    {
        buffIdx = buffHold->buffidx[idx];
        ofst = buffHold->ofst[idx];
        //D_PRINTF("[R]  CID|%3d  buf.ofst|%4d.%d\n", pRWMsg->xferEntry.hostCmdId, buffHold->buffidx[idx], buffHold->ofst[idx]);

        if (prevbuffIdx == WORD_MASK)
        {
            prevbuffIdx = buffIdx;
            prevofst = ofst;
        }

        if ((prevbuffIdx != buffIdx) || ((prevofst + cnt) != ofst))
        {
            //Send pReq(Hit case)
            Cache_FioJobFill_Dmac(pRWMsg, prevbuffIdx, prevofst, cnt, (laa - laaS - cnt));
            cnt      = 0;
            prevbuffIdx = buffIdx;
            prevofst = ofst;
        }

        idx++;
        laa++;
        cnt++;
    }while (laa < laaE);

    if (cnt)
    {
        //Send pReq(Hit case)
        Cache_FioJobFill_Dmac(pRWMsg, prevbuffIdx, prevofst, cnt, (laa - laaS - cnt));
    }

    if(idx != ssdcnt)
    {
        D_PRINTF("laa|%x laaS|%x laaE|%x ssdcnt|%x idx|%x\n", laa, laaS, laaE, ssdcnt, idx);
    #if (DATA_TRACELOG_ENABLE)
        TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
        TraceLogDataUnexpectedErr.AssertId = 0x72;
        TraceLogDataUnexpectedErr.Param[0] = pRWMsg->ssdCnt;
        TraceLogDataUnexpectedErr.Param[1] = idx;
        TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
    #endif
        ASSERT(idx == ssdcnt);
    }
}

//-----------------------------------------------------------------------------
/**
    Cache allocation: Read cmd with HWLL mode

    @param[in]  pHcmdMsg
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Cache_Alloc_ReadHWLL(MsgData_t* pHcmdMsg)
{
    MsgRW_t*        pRWMsg = (MsgRW_t*)pHcmdMsg;
    FtlFragPba4B_t* pba4B;
    BuffHold_t*     buffHold;
    uint32_t        laa, laaS, laaE, idx = 0, cnt = 0, msbPba = 0, ssdCnt = pRWMsg->ssdCnt;
    uint32_t        prevPba = DWORD_MASK, prevMsb = DWORD_MASK, prevfrag = DWORD_MASK, cmdIdx = pRWMsg->xferEntry.hostCmdId;
    uint16_t        didx = cmdIdx >> 1;
    uint8_t         auIdx = 0;
    uint8_t         msbEn = gFtlMsbEnable;
    uint8_t         zlcnt = 0;

    buffHold = (BuffHold_t*)&gHoldBufIdx[didx];
    pba4B   = (FtlFragPba4B_t*)&gTaaReadPba[didx].Pba[idx];
    //D_PRINTF("##R CID|%3d Pba|%X Laa|%X--[%d]--Start\n", cmdIdx, pba4B->all32, laa, idx);
    if (pba4B->all32 != DWORD_MASK)
    {
        prevPba  = pba4B->all32 & PBA_ClST_MASK;
        prevMsb  = buffHold->msbPba[idx];
        prevfrag = pba4B->b.clst + 1;
        cnt = 1;
        idx = 1;
        do
        {
            pba4B  = (FtlFragPba4B_t*)&gTaaReadPba[didx].Pba[idx];
            msbPba = buffHold->msbPba[idx];
            if (((pba4B->all32 & PBA_ClST_MASK) != prevPba) || (prevMsb != msbPba) || (pba4B->b.clst != prevfrag))
            {
                Cache_FioJobFill(pRWMsg, (FtlFragPba4B_t*)&prevPba, cnt, 0, (prevfrag - cnt), auIdx, prevMsb, msbEn);
                auIdx   += cnt;
                cnt      = 0;
                prevPba  = pba4B->all32 & PBA_ClST_MASK;
                prevMsb  = msbPba;
                prevfrag = pba4B->b.clst + 1;
            }
            else
            {
                prevfrag++;
            }
            cnt++;
            idx++;
        }while (idx < ssdCnt);
    }
    else
    {
        do
        {
            if (++zlcnt == 4)
            {
                Cache_FioJobFill(pRWMsg, pba4B, 4, 0, 0, auIdx, 0, 0);
                zlcnt = 0;
                auIdx += 4;
            }
            idx++;
        }while (idx < ssdCnt);
        if(zlcnt)
        {
            Cache_FioJobFill(pRWMsg, pba4B, zlcnt, 0, 0, auIdx, 0, 0);
        }
    }
    if (cnt)
    {
        Cache_FioJobFill(pRWMsg, pba4B, cnt, 0, (pba4B->b.clst + 1 - cnt), auIdx, msbPba, msbEn);
    }
}
//-----------------------------------------------------------------------------
/**
    Cache allocation: Read cmd with HWLL mode (4K)

    @param[in]  pHcmdMsg
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Cache_Alloc_ReadHWLL_4K(MsgData_t* pHcmdMsg)
{
    MsgRW_t*        pRWMsg = (MsgRW_t*)pHcmdMsg;
    FtlFragPba4B_t* pba4B;
    FioReq_t*       pReq   = NULL;
    uint32_t        waitPool, cmdIdx = pRWMsg->xferEntry.hostCmdId;

    pba4B    = (FtlFragPba4B_t*)&gTaaReadPba[(cmdIdx >> 1)].Pba[0];
    pReq     = FIO_PopReqHead(FIO_REQ_POOL_FREE);

    pReq->pMsgHost               = (uint32_t*)pRWMsg;
    // pReq->sq.nsId                = pRWMsg->xferEntry.nsId;
    pReq->reqHdr.op              = cReqMediaRead;
    pReq->reqHdr.sqId            = pRWMsg->xferEntry.ioRd.sqId;
    pReq->reqHdr.readFlowCtrl    = cXferHwll;
    #if (METADATA_FUNC_SUPPORT == TRUE)
    pReq->reqHdr.auFmt           = pRWMsg->xferEntry.dataFormat + cMediaAuFmtE2e512BAux;
    #else
    pReq->reqHdr.auFmt           = cMediaAuFmtE2e512BAux; //cMediaAuFmtE2e4KBAux
    #endif

    pReq->sq.css                 = CACHE_R_HWLL_4K;
    pReq->sq.paaCnt              = 1;
    pReq->sq.sAu                 = 0;
    pReq->sq.cmdIdx              = cmdIdx;
    pReq->readofst               = 0;
    pReq->sq.paaAddr             = pba4B->all32;
    pReq->sq.flag                = 0;
    if (pba4B->all32 != DWORD_MASK)
    {
        pReq->reqHdr.die         = pRWMsg->rd.die;
    }
    else
    {
        pReq->reqHdr.die         = gCurrentDieNum;
        if ((++gCurrentDieNum) >= gNfInfo.numDie)
        {
            gCurrentDieNum = 0;
        }
    }
    Data_ProcMediaReq((BE_CORE_ID(pReq->reqHdr.die)), pReq);
    pRWMsg->rd.divCnt++;
}

ATTR_ALWAYS_INLINE void Cache_Alloc_ReadZC(MsgData_t* pHcmdMsg)
{
    MsgRW_t*        pRWMsg = (MsgRW_t*)pHcmdMsg;
    pRWMsg->rd.zc = TRUE;
#if (METADATA_DEBUG == TRUE)
    D_PRINTF("[R] ZC CID|%3d Push prp xfer pool\n", pRWMsg->xferEntry.hostCmdId);
#endif
#if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
    gRD0CmdCnt--;
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
    gRD1CmdCnt--;
#endif
    DataMsg_PushTail(DMSG_POOL_WAIT_PRP_XFER, pHcmdMsg);
}

//-----------------------------------------------------------------------------
/**
    Cache allocation exception handler

    @param[in]  pHcmdMsg
**/
//-----------------------------------------------------------------------------
void Cache_Alloc_Exception(MsgData_t* pHcmdMsg)
{
    MsgRW_t* pRWMsg = (MsgRW_t*)pHcmdMsg;

    Debug_Log(cLogData, cLogError,("CSS|%d\n", pRWMsg->css));
    ASSERT(FALSE);
}

//-----------------------------------------------------------------------------
/**
    Cache Transfer Done: Read cmd with FWLL (No hit / Partial hit / Full hit)

    @param[in]  pHcmdMsg
**/
//-----------------------------------------------------------------------------
void Cache_XferDone_ReadFWLL(MsgRW_t* pXferMsg)
{
    pXferMsg->rd.xferDone = TRUE;
    // if (pXferMsg->rd.zc) D_PRINTF("[R] ZC CID|%3d XferDone\n", pXferMsg->xferEntry.hostCmdId);
#if (WORKAROUND_PRP_STARVATION_SSDD_20844 == TRUE)
    AddPrpCount(pXferMsg->ssdCnt);
#endif
#if (WORKAROUND_SSDD_23326 == TRUE)
    if (pXferMsg->xferEntry.ioRd.unaligned == TRUE) smCmdLimit[pXferMsg->xferEntry.hostCmdId % 2] = FALSE;
#endif

    Cache_Release_BufferBmp(pXferMsg);
    DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t*) pXferMsg);
}

//-----------------------------------------------------------------------------
/**
    Cache Transfer Done: Read cmd with FWLL (No hit-4K)
    @param[in]  pHcmdMsg
**/
//-----------------------------------------------------------------------------
void Cache_XferDone_ReadFWLL_4K(MsgRW_t* pXferMsg)
{
    // if (pXferMsg->rd.zc) D_PRINTF("[R] ZC CID|%3d XferDone 4k\n", pXferMsg->xferEntry.hostCmdId);
#if (WORKAROUND_SSDD_23326 == TRUE)
    if (pXferMsg->xferEntry.ioRd.unaligned == TRUE) smCmdLimit[pXferMsg->xferEntry.hostCmdId % 2] = FALSE;
#endif
    Cache_Release_BufferBmp(pXferMsg);
    DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t*) pXferMsg);
}

//-----------------------------------------------------------------------------
/**
    Cache Req Done: Read cmd without cache hit

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void Cache_ReqDone_ReadNoHit(FioReq_t* pReq)
{
    MsgRW_t*   pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;
#if (METADATA_DEBUG == TRUE)
    D_PRINTF("*****Cache_ReqDone_ReadNoHit CID|%3d cnt|%d ofst|%d\n", pHcmdMsg->xferEntry.hostCmdId, pReq->sq.paaCnt, pReq->readofst);
    uint64_t buffer = pReq->sq.bufAddr << 2;
    for(int i = 0; i < pReq->sq.paaCnt; i++)
    {
        Debug_DumpMemU32(buffer, (gAuFmtSize[pHcmdMsg->xferEntry.dataFormat - cDeviceDataFormatHost512B]));
        D_PRINTF("=================\n");
        buffer += (gAuFmtSize[pHcmdMsg->xferEntry.dataFormat - cDeviceDataFormatHost512B]);
    }
#endif

    if(++pHcmdMsg->rd.srvCnt == pHcmdMsg->rd.divCnt)
    {
        pHcmdMsg->rd.mediaDone = TRUE;
    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        gRD0CmdCnt--;
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
        gRD1CmdCnt--;
    #endif
        if (pHcmdMsg->error == cEcNoError)
        {
        #if (FRC_ENABLE == TRUE)
            Frc_Decrease(pHcmdMsg->frcpool);
        #endif
            DataMsg_PushTail(DMSG_POOL_WAIT_PRP_XFER, (MsgData_t*)pHcmdMsg);
        }
        else
        {
        #if (RAID_FEATURE_ENABLE != FEATURE_SUPPORTED) /* OneBinOK */
            Cache_Error_Release(pReq);
        #else
            if (pHcmdMsg->error == cEcMioRaidErr)//Raid XOR error
            {
                //change error state
                pHcmdMsg->error = cEcMediaReadUnrecoverableError;
            #if (DATA_SRS_STATISTICS == TRUE)
                FtlFragPba4B_t pPBA = (FtlFragPba4B_t)(pReq->sq.paaAddr);
                uint32_t PU = LEH_TO_DIE(pPBA.b.lun, pPBA.b.ce, pPBA.b.ch);
                // D_PRINTF("[SRS]#D%d RU|%d PU|%d paaCnt|%d\n",HalCpu_GetCoreId(), RU, PU, pReq->sq.paaCnt);
                if (pHcmdMsg->rd.opensru == TRUE)
                {
                    gDataStatistic.Open_F_R_num[PU] += pReq->sq.paaCnt;
                }
                else
                {
                    gDataStatistic.Closed_F_R_num[PU] += pReq->sq.paaCnt;
                }
                gDataStatistic.UNCErrCount += ((MsgRW_t*)pReq)->ssdCnt;
            #endif
                Cache_Error_Release(pReq);
            }
        #endif
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Cache Req Done: Read cmd without cache hit (4K)

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void Cache_ReqDone_ReadNoHit_4K(FioReq_t* pReq)
{
    MsgRW_t*   pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;

#if (METADATA_DEBUG == TRUE)
    D_PRINTF("*****Cache_ReqDone_ReadNoHit_4K CID|%3d cnt|%d ofst|%d\n", pHcmdMsg->xferEntry.hostCmdId, pReq->sq.paaCnt, pReq->readofst);
    uint64_t buffer = pReq->sq.bufAddr << 2;
    for(int i = 0; i < pReq->sq.paaCnt; i++)
    {
        Debug_DumpMemU32(buffer, (gAuFmtSize[pHcmdMsg->xferEntry.dataFormat - cDeviceDataFormatHost512B]));
        D_PRINTF("=================\n");
        buffer += (gAuFmtSize[pHcmdMsg->xferEntry.dataFormat - cDeviceDataFormatHost512B]);
    }
#endif

#if (FRC_ENABLE == TRUE)
    Frc_Decrease(pHcmdMsg->frcpool);
#endif
#if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
    gRD0CmdCnt--;
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
    gRD1CmdCnt--;
#endif
    if (gDataXfer2Msg[pHcmdMsg->xferEntry.hostCmdId] == 0)
    {
        Data_IssueHostXferReq(pHcmdMsg);
    }
    else
    {
        DataMsg_PushTail(DMSG_POOL_WAIT_PRP_XFER, (MsgData_t*)pHcmdMsg);
    }
}
#if (TCG_ENABLE)
//-----------------------------------------------------------------------------
/**
    Cache Req Done: Read cmd without cache hit (TCG)

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void Cache_ReqDone_ReadTCG(FioReq_t* pReq)
{
    MsgRW_t*   pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;
    //Debug_Log(cLogData, cLogDebug, ("[TCG] R CID|%3d laa|%X left|%2d ReqD\n", pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->xferEntry.laa, pHcmdMsg->xferEntry.totalNlb));
    if (pHcmdMsg->xferEntry.totalNlb == 0) ASSERT(0);
    #if (FRC_ENABLE == TRUE)
        Frc_Decrease(pHcmdMsg->frcpool);
    #endif
    Cache_Bufferhold_Release(pHcmdMsg, TRUE);
    //D_PRINTF("R Done\n");
    //Debug_DumpMemU8((uint32_t) pHcmdMsg->xferEntry.TcgRead.buffer, 16);

    pHcmdMsg->xferEntry.totalNlb--;
    pHcmdMsg->xferEntry.laa ++;
    pHcmdMsg->xferEntry.TcgRead.buffer += (pHcmdMsg->rd.tcgType == TCG_TYPE_ADMIN) ? CAU_SIZE : 1;
    pHcmdMsg->xferEntry.TcgRead.bitmap >>= 1;
    pHcmdMsg->rd.srvCnt = pHcmdMsg->rd.divCnt = 0;
    pHcmdMsg->step = TCG_MCOD_INSERT;
    if (pHcmdMsg->xferEntry.totalNlb == 0)
        Debug_Log(cLogData, cLogInfo, ("[TCG] R CID|%3d AllDone\n", pHcmdMsg->xferEntry.hostCmdId));
    DataMsg_PushTail(DMSG_POOL_WAIT, (MsgData_t*)pHcmdMsg);
}
#endif
//-----------------------------------------------------------------------------
/**
    Cache Req Done: Read cmd Partial cache hit

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void Cache_ReqDone_ReadPartialHit(FioReq_t* pReq)
{
    MsgRW_t* pHcmdMsg   = (MsgRW_t*)pReq->pMsgHost;
    uint64_t buffer;
#if (METADATA_DEBUG == TRUE)
    D_PRINTF("*****Cache_ReqDone_ReadPartialHit CID|%3d cnt|%d ofst|%d\n", pHcmdMsg->xferEntry.hostCmdId, pReq->sq.paaCnt, pReq->readofst);
    if (pReq->reqHdr.op == cReqMediaRead)
        buffer = pReq->sq.bufAddr << 2;
    else
        buffer = pReq->sq.paaAddr<< 2;

    for(int i = 0; i < pReq->sq.paaCnt; i++)
    {
        Debug_DumpMemU32(buffer, (gAuFmtSize[pHcmdMsg->xferEntry.dataFormat - cDeviceDataFormatHost512B]));
        D_PRINTF("=================\n");
        buffer += (gAuFmtSize[pHcmdMsg->xferEntry.dataFormat - cDeviceDataFormatHost512B]);
    }
#endif

    if(++pHcmdMsg->rd.srvCnt == pHcmdMsg->rd.divCnt)
    {
    #if (TCG_ENABLE)
        Cache_Bufferhold_Release(pHcmdMsg, FALSE);
    #else
        Cache_Bufferhold_Release(pHcmdMsg);
    #endif
        pHcmdMsg->rd.mediaDone = TRUE;
    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        gRD0CmdCnt--;
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
        gRD1CmdCnt--;
    #endif
        if (pHcmdMsg->error == cEcNoError)
        {
        #if (FRC_ENABLE == TRUE)
            Frc_Decrease(pHcmdMsg->frcpool);
        #endif
            DataMsg_PushTail(DMSG_POOL_WAIT_PRP_XFER, (MsgData_t*)pHcmdMsg);
        }
        else
        {
        #if (RAID_FEATURE_ENABLE != FEATURE_SUPPORTED) /*OneBinOK*/
            Cache_Error_Release(pReq);
        #else
            if (pHcmdMsg->error == cEcMioRaidErr)//Raid XOR error
            {
                //change error state
                pHcmdMsg->error = cEcMediaReadUnrecoverableError;
            #if (DATA_SRS_STATISTICS == TRUE)
                FtlFragPba4B_t pPBA = (FtlFragPba4B_t)(pReq->sq.paaAddr);
                uint32_t PU = LEH_TO_DIE(pPBA.b.lun, pPBA.b.ce, pPBA.b.ch);
                // D_PRINTF("[SRS]#D%d RU|%d PU|%d paaCnt|%d\n",HalCpu_GetCoreId(), RU, PU, pReq->sq.paaCnt);
                if (pHcmdMsg->rd.opensru == TRUE)
                {
                    gDataStatistic.Open_F_R_num[PU] += pReq->sq.paaCnt;
                }
                else
                {
                    gDataStatistic.Closed_F_R_num[PU] += pReq->sq.paaCnt;
                }
                gDataStatistic.UNCErrCount += ((MsgRW_t*)pReq)->ssdCnt;
            #endif
                Cache_Error_Release(pReq);
            }
        #endif
        }
        //D_PRINTF("[R] ReqDone Id.css|%d.%d\n", pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->css);
    }
}

//-----------------------------------------------------------------------------
/**
    Cache Req Done: Read cmd Full cache hit

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void Cache_ReqDone_ReadFullHit(FioReq_t* pReq)
{
    MsgRW_t* pHcmdMsg   = (MsgRW_t*)pReq->pMsgHost;

#if (METADATA_DEBUG == TRUE)
    D_PRINTF("*****Cache_ReqDone_ReadFullHit CID|%3d cnt|%d ofst|%d\n", pHcmdMsg->xferEntry.hostCmdId, pReq->sq.paaCnt, pReq->readofst);
    uint64_t buffer = pReq->sq.paaAddr << 2;
    for(int i = 0; i < pReq->sq.paaCnt; i++)
    {
        Debug_DumpMemU32(buffer, (gAuFmtSize[pHcmdMsg->xferEntry.dataFormat - cDeviceDataFormatHost512B]));
        D_PRINTF("=================\n");
        buffer += (gAuFmtSize[pHcmdMsg->xferEntry.dataFormat - cDeviceDataFormatHost512B]);
    }
#endif

    if(++pHcmdMsg->rd.srvCnt == pHcmdMsg->rd.divCnt)
    {
    #if (TCG_ENABLE)
        Cache_Bufferhold_Release(pHcmdMsg, FALSE);
    #else
        Cache_Bufferhold_Release(pHcmdMsg);
    #endif
        pHcmdMsg->rd.mediaDone = TRUE;
    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        gRD0CmdCnt--;
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
        gRD1CmdCnt--;
    #endif
        if (pHcmdMsg->error == cEcNoError)
        {
        #if (FRC_ENABLE == TRUE)
            Frc_Decrease(pHcmdMsg->frcpool);
        #endif
            DataMsg_PushTail(DMSG_POOL_WAIT_PRP_XFER, (MsgData_t*)pHcmdMsg);
        }
        else
        {
        #if (RAID_FEATURE_ENABLE != FEATURE_SUPPORTED) /*OneBinOK*/
            Cache_Error_Release(pReq);
        #else
            if (pHcmdMsg->error == cEcMioRaidErr)//Raid XOR error
            {
                //change error state
                pHcmdMsg->error = cEcMediaReadUnrecoverableError;
            #if (DATA_SRS_STATISTICS == TRUE)
                FtlFragPba4B_t pPBA = (FtlFragPba4B_t)(pReq->sq.paaAddr);
                uint32_t PU = LEH_TO_DIE(pPBA.b.lun, pPBA.b.ce, pPBA.b.ch);
                // D_PRINTF("[SRS]#D%d RU|%d PU|%d paaCnt|%d\n",HalCpu_GetCoreId(), RU, PU, pReq->sq.paaCnt);
                if (pHcmdMsg->rd.opensru == TRUE)
                {
                    gDataStatistic.Open_F_R_num[PU] += pReq->sq.paaCnt;
                }
                else
                {
                    gDataStatistic.Closed_F_R_num[PU] += pReq->sq.paaCnt;
                }
                gDataStatistic.UNCErrCount += ((MsgRW_t*)pReq)->ssdCnt;
            #endif
                Cache_Error_Release(pReq);
            }
        #endif
        }
        //D_PRINTF("[R] ReqDone Id.css|%3d.%d error|%d  chunkid[%d]\n", pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->css, pHcmdMsg->error, pHcmdMsg->chunkInfo.chunkId);
    }
}

//-----------------------------------------------------------------------------
/**
    Cache Req Done: Read cmd with HWLL mode

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Cache_ReqDone_ReadHWLL(FioReq_t* pReq)
{
    MsgRW_t* pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;

    if(++pHcmdMsg->rd.srvCnt == pHcmdMsg->rd.divCnt)
    {
    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        gRD0CmdCnt--;
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
        gRD1CmdCnt--;
    #endif
        if (pHcmdMsg->error == cEcNoError)
        {
        #if (FRC_ENABLE == TRUE)
            Frc_Decrease(pHcmdMsg->frcpool);
        #endif
        #if (WORKAROUND_PRP_STARVATION_SSDD_20844 == TRUE)
            AddPrpCount(pHcmdMsg->ssdCnt);
        #endif
            DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t*) pHcmdMsg);
            #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
            ReadLatencyMonitor(pHcmdMsg->rd.msgIdx);
            #endif
        }
    #if (TEST_HWLLERR_NO_RAID == TRUE)
        else if (gTTFlag) && (pHcmdMsg->error == cEcMediaReadIdsUnrecoverableError)
        {
        #if (FRC_ENABLE == TRUE)
            Frc_Decrease(pHcmdMsg->frcpool);
        #endif
        #if (WORKAROUND_PRP_STARVATION_SSDD_20844 == TRUE)
            AddPrpCount(pHcmdMsg->ssdCnt);
        #endif
            DataMsg_PushTail(DMSG_POOL_WAIT_IPCC_HP, (MsgData_t*)pHcmdMsg);
        }
    #endif
        else if (pHcmdMsg->error == cEcMioRaidErr)
        {
            pHcmdMsg->error = cEcMediaReadIdsUnrecoverableError;
            DataMsg_PushTail(DMSG_POOL_WAIT_IPCC_HP, (MsgData_t*)pHcmdMsg);
        }
    }
}
//-----------------------------------------------------------------------------
/**
    Cache Req Done: Read cmd with HWLL mode (Auto Issue Xfer)

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Cache_ReqDone_ReadHWLL_4K(FioReq_t* pReq)
{
    MsgRW_t* pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;

#if (FRC_ENABLE == TRUE)
    Frc_Decrease(pHcmdMsg->frcpool);
#endif
#if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
    gRD0CmdCnt--;
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
    gRD1CmdCnt--;
#endif
    // D_PRINTF("[FRC] #ReqDone counter=%d | nozeropool =%d\n",gFrcCounter[gFrcnozeroPool],gFrcnozeroPool);
    #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
    ReadLatencyMonitor(pHcmdMsg->rd.msgIdx);
    #endif
    DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t*) pHcmdMsg);
}

//-----------------------------------------------------------------------------
/**
    Cache Req Done: Read cmd with HWLL mode

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Cache_ReqDone_ReadHWLL_ZL(FioReq_t* pReq)
{
    MsgRW_t* pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;

    if(++pHcmdMsg->rd.srvCnt == pHcmdMsg->rd.divCnt)
    {
    #if (WORKAROUND_SSDD_23326 == TRUE)
        if (pHcmdMsg->xferEntry.ioRd.unaligned == TRUE) smCmdLimit[pHcmdMsg->xferEntry.hostCmdId % 2] = FALSE;
    #endif
    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        gRD0CmdCnt--;        
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
        gRD1CmdCnt--;
    #endif

        if (pHcmdMsg->error == cEcNoError)
        {
        #if (FRC_ENABLE == TRUE)
            Frc_Decrease(pHcmdMsg->frcpool);
        #endif
        #if (WORKAROUND_PRP_STARVATION_SSDD_20844 == TRUE)
            AddPrpCount(pHcmdMsg->ssdCnt);
        #endif
            DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t*) pHcmdMsg);
            #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
            ReadLatencyMonitor(pHcmdMsg->rd.msgIdx);
            #endif
        }
    }
}

#if CO_SUPPORT_VERIFY
//-----------------------------------------------------------------------------
/**
    Cache Req Done: Verify Cmd

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void Cache_ReqDone_Verify(FioReq_t* pReq)
{
    MsgRW_t* pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;

    if(++pHcmdMsg->rd.srvCnt == pHcmdMsg->rd.divCnt)
    {
    #if (TCG_ENABLE)
        Cache_Bufferhold_Release(pHcmdMsg, FALSE);
    #else
        Cache_Bufferhold_Release(pHcmdMsg);
    #endif
        pHcmdMsg->rd.mediaDone = TRUE;
    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        gRD0CmdCnt--;
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
        gRD1CmdCnt--;
    #endif
    #if (WORKAROUND_SSDD_23326 == TRUE)
        if (pHcmdMsg->xferEntry.ioRd.unaligned == TRUE) smCmdLimit[pHcmdMsg->xferEntry.hostCmdId % 2] = FALSE;
    #endif
    #if (FRC_ENABLE == TRUE)
        Frc_Decrease(pHcmdMsg->frcpool);
    #endif
        if (pHcmdMsg->error != cEcNoError)
        {
            Debug_Log(cLogVerify, cLogError,("[Verify] CID|%3d tot[%2d] ---Errrrr\n", pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->xferEntry.totalNlb));
            Cache_Error_Release(pReq);
        }
        else
        {
            Cache_Release_BufferBmp(pHcmdMsg);
            DataMsg_PushTail(DMSG_POOL_WAIT_IPCC_HP, (MsgData_t*)pHcmdMsg);
            Debug_Log(cLogVerify, cLogInfo,("[Verify] CID|%3d tot[%2d] ---All Done\n", pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->xferEntry.totalNlb));
        }
    }
}
#endif

//-----------------------------------------------------------------------------
/**
    Cache Req Err: Read cmd No cache hit

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void Cache_ReqDone_Exception(FioReq_t* pReq)
{
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    Debug_Log(cLogData, cLogError,("CSS|%d\n", ((MsgRW_t*)pReq->pMsgHost)->css));
    ASSERT(FALSE);
}

//-----------------------------------------------------------------------------
/**
    Cache Req Err: Read cmd with FWLL mode (Nohit / Fullhit / Partialhit)
    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void Cache_ReqError_ReadFWLL(FioReq_t* pReq)
{
    MsgRW_t* pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;
    TraceLogDataReqErr_t    TraceLogDataReqErr = {0};
    pHcmdMsg->error = cEcMediaReadUnrecoverableError;
    Data_PushBadBlk(pReq);
    //Tracelog
#if (DATA_TRACELOG_ENABLE)
    TraceLogDataReqErr.CMDID    = pHcmdMsg->xferEntry.hostCmdId;
    TraceLogDataReqErr.pba      = pReq->sq.paaAddr;
    TraceLogDataReqErr.css      = pHcmdMsg->css;
    TraceLogDataReqErr.errBmp   = pReq->reqHdr.status;
    TRACELOG_RECORD_ERROR(cTrDataReqError, &TraceLogDataReqErr, sizeof(TraceLogDataReqErr_t));
#endif
#if (WORKAROUND_SSDD_23326 == TRUE)
    if (pHcmdMsg->xferEntry.ioRd.unaligned == TRUE) smCmdLimit[pHcmdMsg->xferEntry.hostCmdId % 2] = FALSE;//temp clr
#endif
    if (pReq->reqHdr.status == 0)
    {
        Debug_Log(cLogData, cLogInfo, ("[Empty]Dump BuffHold LaaS.readofst|%X.%d\n", pHcmdMsg->xferEntry.laa, pReq->readofst));
        BuffHold_t* buffHold = (BuffHold_t*)&gHoldBufIdx[pHcmdMsg->xferEntry.hostCmdId >> 1];
        for (uint16_t idx = 0; idx < pHcmdMsg->ssdCnt; idx++)
        {
            Debug_Log(cLogData, cLogInfo, ("[Empty]Hold[%2d] Pba|%X buf.ofst.msb|%4d.%2d.%d err|%d\n", idx, *(uint32_t*)&gTaaReadPba[(pHcmdMsg->xferEntry.hostCmdId >> 1)].Pba[idx], buffHold->buffidx[idx], buffHold->ofst[idx], buffHold->msbPba[idx], buffHold->err[idx]));
        #if (DATA_TRACELOG_ENABLE)
            TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
            TraceLogDataUnexpectedErr.AssertId = 0x76;
            TraceLogDataUnexpectedErr.Param[0] = *(uint32_t*)&gTaaReadPba[(pHcmdMsg->xferEntry.hostCmdId >> 1)].Pba[idx];
            TraceLogDataUnexpectedErr.Param[1] = buffHold->buffidx[idx];
            TraceLogDataUnexpectedErr.Param[2] = buffHold->err[idx];
            TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
        #endif
        }
        uint16_t idx, buffCnt = WBUFFER_ENTRY_COUNT;
        uint16_t nextIdx, prevIdx, buffIdx;
        uint16_t hashCode;
        Debug_Log(cLogData, cLogInfo, ("[BUFMGR]Dump Ids Hash Table\n"));
        for(hashCode = 0; hashCode < BUFFER_HASH_COUNT; hashCode++)
        {
            if (gBuffHashTable[hashCode].buffIdx)
            {
                Debug_Log(cLogData, cLogInfo, ("[BUF]HASH CODE:%4d HEAD:%4x cnt|%d\n", hashCode, gBuffHashTable[hashCode].buffIdx, gBuffHashTable[hashCode].hashcnt));
                buffIdx = gBuffHashTable[hashCode].buffIdx;
                idx = 0;
                do
                {
                    nextIdx  = gBuffEntry[buffIdx].next;
                    prevIdx  = gBuffEntry[buffIdx].prev;
                    Debug_Log(cLogData, cLogInfo,
                    ("   %4d: [%4d] <-- [%4d] --> [%4d] : S[%04X] PU[%2d] PAA|%X\n",
                    idx,
                    prevIdx, buffIdx, nextIdx, gBuffEntry[buffIdx].sts, gBuffEntry[buffIdx].puIdx, gBuffEntry[buffIdx].paaL
                    ));
                    idx++;
                    buffIdx = gBuffEntry[buffIdx].next;
                } while (buffIdx);
            }
        }
        uint32_t holdcnt = 0;
        Debug_Log(cLogData, cLogInfo, ("[BUFMGR]Dump Ids Entry\n"));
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
            ("[%4d] <-- [%4d] --> [%4d][%4d] : S[%1x] PU[%3d] RU.PG[0x%4X.0x%3X] PAA|%x Rcnt[%d][%d]\n",
            prevIdx, buffIdx, nextIdx, gBuffEntry[buffIdx].nextfix, gBuffEntry[buffIdx].sts, gBuffEntry[buffIdx].puIdx, gBuffEntry[buffIdx].paaL & (BIT(RU_BITS) - 1), gBuffEntry[buffIdx].paaL >> RU_BITS, gBuffEntry[buffIdx].paaL, gBuffEntry[buffIdx].rcnt0, gBuffEntry[buffIdx].rcnt1));
            #endif
        }
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF]============================================ Hold:%d\n", holdcnt));
    }
    if(++pHcmdMsg->rd.srvCnt == pHcmdMsg->rd.divCnt)//last is error
    {
    // #if (FRC_ENABLE == TRUE)
    //     Frc_Decrease(pHcmdMsg->frcpool);
    // #endif
    #if (DATA_SRS_STATISTICS == TRUE)
        gDataStatistic.num_Retry++;
    #endif
        pHcmdMsg->rd.mediaDone = TRUE;
        // Debug_Log(cLogData, cLogInfo,("[R] Req FWLL Err Id.css|%3d.%d error|0x%x  chunkid[%d] mode[%d]\n",
        //  pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->css, pHcmdMsg->error, pHcmdMsg->chunkInfo.chunkId, pHcmdMsg->chunkInfo.chunkMode));
        #if (TCG_ENABLE)
        if ((pHcmdMsg->css == CACHE_R_FULL_HIT) || (pHcmdMsg->css == CACHE_R_PARTIAL_HIT))
        {
            Cache_Bufferhold_Release(pHcmdMsg, FALSE);
        }
        else if (pHcmdMsg->css == CACHE_R_TCG)
        {
            Cache_Bufferhold_Release(pHcmdMsg, TRUE);
        }
        #else
        if ((pHcmdMsg->css == CACHE_R_FULL_HIT) || (pHcmdMsg->css == CACHE_R_PARTIAL_HIT))
        {
            Cache_Bufferhold_Release(pHcmdMsg);
        }
        #endif
    #if (RAID_FEATURE_ENABLE != FEATURE_SUPPORTED) /* OneBinOK */
        Cache_Error_Release(pReq);
    #endif
    }
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /*OneBinOK*/
    pHcmdMsg->rd.raidrecovery++;
    pReq->sq.raidGroup = RAID_GROUP_MASK;
    pHcmdMsg->flowCtrl = cXferFwll;//make sure flowCtrl is FWLL
#if (RAID_RECOV_DATA_DEGUG == TRUE)
    Debug_Log(cLogData, cLogInfo,("##RR CID:%3d FWLL-Err css|%d --div.srv[%d.%d] recv[%d]\n", pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->css, pHcmdMsg->rd.divCnt, pHcmdMsg->rd.srvCnt, pHcmdMsg->rd.raidrecovery));
#endif
    FIO_PushReq(FIO_REQ_POOL_WAIT_RAID_RECOVERY, pReq);
    BIT_SET(gDataMsgInfo.miscReqBmp, BIT(RAIDRECOVERY_BMP_CNT));

#else
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
#endif
}

//-----------------------------------------------------------------------------
/**
    Cache Req Err: Read cmd HWLL

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void Cache_ReqError_ReadHWLL(FioReq_t* pReq)
{
    MsgRW_t* pHcmdMsg   = (MsgRW_t*)pReq->pMsgHost;
    TraceLogDataReqErr_t        TraceLogDataReqErr = {0};
    pHcmdMsg->error = cEcMediaReadIdsUnrecoverableError;
    Data_PushBadBlk(pReq);
    //Tracelog
#if (DATA_TRACELOG_ENABLE)
    TraceLogDataReqErr.CMDID    = pHcmdMsg->xferEntry.hostCmdId;
    TraceLogDataReqErr.pba      = pReq->sq.paaAddr;
    TraceLogDataReqErr.css      = pHcmdMsg->css;
    TraceLogDataReqErr.errBmp   = pReq->reqHdr.status;
    TRACELOG_RECORD_ERROR(cTrDataReqError, &TraceLogDataReqErr, sizeof(TraceLogDataReqErr_t));
#endif

    if (pHcmdMsg->ssdCnt == 1)
    {
        Debug_Log(cLogData, cLogInfo,("[R] Req HWLL4K Err Id.css|%3d.%d error|0x%x\n", pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->css, pHcmdMsg->error));

        pHcmdMsg->rd.srvCnt = pHcmdMsg->rd.divCnt = 1;
        pHcmdMsg->rd.mediaDone = TRUE;
    }
    else if(++pHcmdMsg->rd.srvCnt == pHcmdMsg->rd.divCnt)
    {
        // Debug_Log(cLogData, cLogInfo,("[R] Req HWLL Err Id.css|%3d.%d error|0x%x  chunkid[%d]\n", pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->css, pHcmdMsg->error, pHcmdMsg->chunkInfo.chunkId));
        pHcmdMsg->rd.mediaDone = TRUE;
    }
#if (DATA_SRS_STATISTICS == TRUE)
    gDataStatistic.num_Retry++;
#endif

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
#if (TEST_HWLLERR_NO_RAID == TRUE)
    if((gTTFlag == TRUE) && (pHcmdMsg->rd.divCnt == 1))//TTT
    {
        if (pHcmdMsg->ssdCnt == 1)
        {
        #if (FRC_ENABLE == TRUE)
            Frc_Decrease(pHcmdMsg->frcpool);
        #endif
        #if (WORKAROUND_PRP_STARVATION_SSDD_20844 == TRUE)
            AddPrpCount(pHcmdMsg->ssdCnt);
        #endif
            DataMsg_PushTail(DMSG_POOL_WAIT_IPCC_HP, (MsgData_t*)pHcmdMsg);
        }
        else if (pHcmdMsg->rd.srvCnt == pHcmdMsg->rd.divCnt)
        {
        #if (FRC_ENABLE == TRUE)
            Frc_Decrease(pHcmdMsg->frcpool);
        #endif
        #if (WORKAROUND_PRP_STARVATION_SSDD_20844 == TRUE)
            AddPrpCount(pHcmdMsg->ssdCnt);
        #endif
            DataMsg_PushTail(DMSG_POOL_WAIT_IPCC_HP, (MsgData_t*)pHcmdMsg);
        }
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
    else
#endif
    {
        pHcmdMsg->rd.raidrecovery++;
        pReq->sq.raidGroup = RAID_GROUP_MASK;
        pHcmdMsg->flowCtrl = cXferHwll;//make sure flowCtrl is HWLL
    #if (RAID_RECOV_DATA_DEGUG == TRUE)
        Debug_Log(cLogData, cLogInfo,("##RR CID:%3d HWLL-Err css|%d --div.srv[%d.%d] recv[%d]\n", pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->css, pHcmdMsg->rd.divCnt, pHcmdMsg->rd.srvCnt, pHcmdMsg->rd.raidrecovery));
    #endif
        FIO_PushReq(FIO_REQ_POOL_WAIT_RAID_RECOVERY, pReq);
        BIT_SET(gDataMsgInfo.miscReqBmp, BIT(RAIDRECOVERY_BMP_CNT));
    }
#else
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
#endif
}
//-----------------------------------------------------------------------------
/**
    Cache Req Err: Read cmd No cache hit

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void Cache_ReqError_Verify(FioReq_t* pReq)
{
    MsgRW_t* pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;
    TraceLogDataReqErr_t    TraceLogDataReqErr = {0};

    pHcmdMsg->error = cEcMediaReadUnrecoverableError;
    //TraceLog
#if (DATA_TRACELOG_ENABLE)
    TraceLogDataReqErr.CMDID    = pHcmdMsg->xferEntry.hostCmdId;
    TraceLogDataReqErr.pba      = pReq->sq.paaAddr;
    TraceLogDataReqErr.css      = pHcmdMsg->css;
    TraceLogDataReqErr.errBmp   = pReq->reqHdr.status;
    TRACELOG_RECORD_ERROR(cTrDataReqError, &TraceLogDataReqErr, sizeof(TraceLogDataReqErr_t));
#endif
    if(++pHcmdMsg->rd.srvCnt == pHcmdMsg->rd.divCnt)
    {
    #if (FRC_ENABLE == TRUE)
        Frc_Decrease(pHcmdMsg->frcpool);
    #endif
    #if (WORKAROUND_SSDD_23326 == TRUE)
        if (pHcmdMsg->xferEntry.ioRd.unaligned == TRUE) smCmdLimit[pHcmdMsg->xferEntry.hostCmdId % 2] = FALSE;
    #endif
        pHcmdMsg->rd.mediaDone = TRUE;
        //TODO: Add new function to service error handle
        D_PRINTF("[Verify] Da:%d CID.css|%3d.%d error|%d tot[%3d] ---Errorrrr\n", HalCpu_GetCoreId(), pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->css, pHcmdMsg->error, pHcmdMsg->xferEntry.totalNlb);
        Cache_Error_Release(pReq);
    }
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

#endif

#if 0//(_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (LOADER  != DISABLE)
//-----------------------------------------------------------------------------
/**
    Push other SSD into other pool

    @param[in]  SSD pool
    @param[in]  head pointer of SSD
    @param[in]  tail pointer of SSD
    @param[in]  SSD count
**/
//-----------------------------------------------------------------------------
void Cache_PushSSD_Other(uint16_t pool, NvmeSsd_t* pHead, NvmeSsd_t* pTail, uint16_t Count)
{
    #if (_CACHE_ == CACHE_SIMPLE)
    ASSERT(gCacheMgr->ssdCnt[pool] < NUM_OF_SSD);

    if (gCacheMgr->tail[pool])
    {
        gCacheMgr->tail[pool]->nextIndex = GET_SSD_INDEX_FROM_PTR(pHead);
        gCacheMgr->tail[pool]            = pTail;
    }
    else
    {
        gCacheMgr->head[pool] = pHead;
        gCacheMgr->tail[pool] = pTail;
    }

    pTail->nextIndex = SSD_NULL_START;
    gCacheMgr->ssdCnt[pool] += Count;
    #endif
}
#endif

//-----------------------------------------------------------------------------
/**
    @Brief Get the data cache size in Bytes.

    @param[in ]  id    lba format index

    @return      cCacheTotalSize The data cache size in Bytes
 */
//-----------------------------------------------------------------------------
uint32_t Cache_GetDiskSize(DeviceDataFormatId_t id)
{
#if (_CACHE_ == CACHE_RAMDRIVE)
    return RAMDISK_CAP;// ben
#else
    uint32_t auSize = DeviceDataFormat_GetLbaDataSize(id);
    return (RAMDISK_CAP / DeviceDataFormat_GetLargestSupportedLmuTotalSize() * auSize * _deviceDataFormatList[id].auRatio);
#endif
}

#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN) && (LOADER  == DISABLE)
static void InitIoSqCqPair(void)
{
    bool bTimeout = false;

    Mrvl_WaitUntil((gNvmeFwiaSig == NVME_FWIA_SIG), 160000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogCommon, cLogError,("FWIA Init TO\n"));
        ASSERT(FALSE);
    }

    // MEM_CLR(&smNvmeFwiaDpSqMgr[0], sizeof(HalFwQueueMgr_t*) * cNvmeFwiaNumberOfDpSq);
    // MEM_CLR(&smNvmeFwiaDpCqMgr[0], sizeof(HalFwQueueMgr_t*) * cNvmeFwiaNumberOfDpCq);

    smFwiaInitFlag = true;
}
#endif

#if (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
//-----------------------------------------------------------------------------
/**
    Cache Allocate Buffer BMP

    @param[in]  pRWMsg
**/
//----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t Cache_Alloc_BufferBmp(MsgRW_t* pRWMsg)
{
    uint32_t   startIdx, endIdx, ssdCnt = pRWMsg->ssdCnt;
    uint32_t   bmpS, bmpE;

    pRWMsg->ssdIndex = GET_R_SSDIDX_FROM_CMDID(pRWMsg->xferEntry.hostCmdId);

    if (gBufMgr->lastIdx + ssdCnt > (RBUFFER_ENTRY_COUNT - 1))
    {
        gBufMgr->lastIdx = 0;
    }

    startIdx = gBufMgr->lastIdx;
    endIdx   = startIdx + ssdCnt;

    bmpS = startIdx >> 5;
    bmpE = (endIdx - 1) >> 5;
    if (bmpS == bmpE)//In one Bmp
    {
        if ((endIdx & 31) == 0)//endidx == 32
        {
            if (readBufBMP[bmpS] & (((uint32_t)(DWORD_MASK << (startIdx & 31)))))
            {
                return cEcBufferFull;
            }
            pRWMsg->ssdIndex = GET_R_SSDIDX_FROM_CMDID(pRWMsg->xferEntry.hostCmdId);
            readBufBMP[bmpS] |= ((uint32_t)(DWORD_MASK << (startIdx & 31)));
            pRWMsg->bufIdx = startIdx;
            gSsdTable[pRWMsg->ssdIndex].startAddress = ((SM_R_BUFFER + ((startIdx) * CACHE_MAXIMUM_SIZE)) >> 2);
            gSsdTable[pRWMsg->ssdIndex].endAddress   = (((SM_R_BUFFER + ((endIdx) * CACHE_MAXIMUM_SIZE)) >> 2) - 1);
            gBufMgr->lastIdx += ssdCnt;
            gBufMgr->freeCnt -= ssdCnt;
            return cEcNoError;
            //D_PRINTF("##CID|%3d Alloc St[%4d] Cnt[%d] Ls[%4d] S|%3d BmpS[%X] F[%3d]\n", pRWMsg->xferEntry.hostCmdId, startIdx, ssdCnt, gBufMgr->lastIdx[BUFFER_READ], bmpS, readBufBMP[bmpS], gBufMgr->freeCnt[BUFFER_READ]);
        }
        else
        {
            if (readBufBMP[bmpS] & (((uint32_t)(DWORD_MASK << (startIdx & 31))) & ((uint32_t)(DWORD_MASK >> (32 - (endIdx & 31))))))
            {
                return cEcBufferFull;
            }
            readBufBMP[bmpS] |= (((uint32_t)(DWORD_MASK << (startIdx & 31))) & ((uint32_t)(DWORD_MASK >> (32 - (endIdx & 31)))));
        }
    }
    else if ((bmpS +1) == bmpE)//Cross One Bmp
    {
        if (readBufBMP[bmpS] & ((uint32_t)(DWORD_MASK << (startIdx & 31))))
        {
            return cEcBufferFull;
        }
        if ((endIdx & 31) != 0)
        {
            if (readBufBMP[bmpE] & ((uint32_t)(DWORD_MASK >> (32 - (endIdx & 31)))))
            {
                return cEcBufferFull;
            }
        }
        else if (readBufBMP[bmpE] & DWORD_MASK)
        {
            return cEcBufferFull;
        }
        readBufBMP[bmpS] |= ((uint32_t)(DWORD_MASK << (startIdx & 31)));
        if ((endIdx & 31) != 0)
            readBufBMP[bmpE] |= ((uint32_t)(DWORD_MASK >> (32 - (endIdx & 31))));
        else//endidx == 32
            readBufBMP[bmpE] = DWORD_MASK;
    }
    else//Cross more than two Bmp (ssdCnt > 34)
    {
        uint32_t tmpbmp = bmpS;
        if (readBufBMP[bmpS] & ((uint32_t)(DWORD_MASK << (startIdx & 31))))
        {
            return cEcBufferFull;
        }
        while (++tmpbmp < bmpE)
        {
            if (readBufBMP[tmpbmp] & DWORD_MASK)
            {
                return cEcBufferFull;
            }
        }
        if ((endIdx & 31) != 0)
        {
            if (readBufBMP[bmpE] & ((uint32_t)(DWORD_MASK >> (32 - (endIdx & 31)))))
            {
                return cEcBufferFull;
            }
        }
        else if (readBufBMP[bmpE] & DWORD_MASK)
        {
            return cEcBufferFull;
        }
        tmpbmp = bmpS;
        readBufBMP[bmpS] |= ((uint32_t)(DWORD_MASK << (startIdx & 31)));
        while (++tmpbmp < bmpE)
        {
            readBufBMP[tmpbmp] |= DWORD_MASK;
        }
        if ((endIdx & 31) != 0)
            readBufBMP[bmpE] |= ((uint32_t)(DWORD_MASK >> (32 - (endIdx & 31))));
        else//endidx == 32
            readBufBMP[bmpE] = DWORD_MASK;
    }

    gSsdTable[pRWMsg->ssdIndex].startAddress = ((SM_R_BUFFER + (startIdx * CACHE_MAXIMUM_SIZE)) >> 2);
    gSsdTable[pRWMsg->ssdIndex].endAddress   = (((SM_R_BUFFER + (endIdx * CACHE_MAXIMUM_SIZE)) >> 2) - 1);
    pRWMsg->bufIdx = startIdx;
    gBufMgr->lastIdx += ssdCnt;
    gBufMgr->freeCnt -= ssdCnt;
    // D_PRINTF("#D%d ##CID|%3d Alloc St.End[%d.%d] Cnt[%d] Ls[%4d] SE|%3d.%3d BmpSE[%X][%X] FREE[%4d]\n", HalCpu_GetCoreId(), pRWMsg->xferEntry.hostCmdId, startIdx, endIdx, ONE_CHUNK_READ_UNIT, gBufMgr->lastIdx[BUFFER_READ], bmpS, bmpE, readBufBMP[bmpS], readBufBMP[bmpE], gBufMgr->freeCnt[BUFFER_READ]);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Cache Release Buffer BMP

    @param[in]  pXferMsg
**/
//----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Cache_Release_BufferBmp(MsgRW_t* pRWMsg)
{
    uint32_t bufIdx = pRWMsg->bufIdx;
    uint32_t endIdx   = bufIdx + pRWMsg->ssdCnt;
    uint32_t bmpS     = bufIdx >> 5;
    uint32_t bmpE     = (endIdx-1) >> 5;

    // D_PRINTF("##CID|%3d Reles St[%4d] Cnt[%d]  SE|%3d.%3d BmpSE[%X][%X]\n", pXferMsg->xferEntry.hostCmdId, bufIdx, ONE_CHUNK_READ_UNIT, bmpS, bmpE, readBufBMP[bmpS], readBufBMP[bmpE]);
    if (bmpS == bmpE)//In one Bmp
    {
        if ((endIdx & 31) == 0)//endidx == 32
            readBufBMP[bmpS] &= (uint32_t)(~(DWORD_MASK << (bufIdx & 31)));
        else
            readBufBMP[bmpS] &= (uint32_t)(~(((uint32_t)(DWORD_MASK << (bufIdx & 31))) & ((uint32_t)(DWORD_MASK >> (32 - (endIdx & 31))))));
    }
    else if ((bmpS +1) == bmpE)//Cross One Bmp
    {
        readBufBMP[bmpS] &= (uint32_t)(~(DWORD_MASK << (bufIdx & 31)));
        if ((endIdx & 31) == 0)//endidx == 32
            readBufBMP[bmpE] = 0;
        else
            readBufBMP[bmpE] &= (uint32_t)(~(DWORD_MASK >> (32 - (endIdx & 31))));
    }
    else//Cross more than two Bmp (ssdCnt > 34)
    {
        uint32_t tmpbmp = bmpS;
        readBufBMP[bmpS] &= (uint32_t)(~(DWORD_MASK << (bufIdx & 31)));
        while (++tmpbmp < bmpE)
        {
            readBufBMP[tmpbmp] = 0;
        }
        if ((endIdx & 31) == 0)//endidx == 32
            readBufBMP[bmpE] = 0;
        else
            readBufBMP[bmpE] &= (uint32_t)(~(DWORD_MASK >> (32 - (endIdx & 31))));
    }
    gBufMgr->freeCnt += pRWMsg->ssdCnt;
}

//-----------------------------------------------------------------------------
/**
    Cache Clear Nohit error release

    @param[in]  pReq
**/
//----------------------------------------------------------------------------
void Cache_Error_Release(FioReq_t* pReq)
{
    MsgRW_t* pXferMsg = (MsgRW_t*)pReq->pMsgHost;

#if (DATA_SRS_STATISTICS == TRUE)
    uint8_t feaEn = 0;
#if (RAID_FEATURE_ENABLE != FEATURE_SUPPORTED)
    feaEn = 1;
#else

#endif

    if (feaEn == 1) //cEcMediaReadUnrecoverableError
    {
        uint8_t        msbEn = gFtlMsbEnable;
        FtlFragPba4B_t pPBA = (FtlFragPba4B_t)(pReq->sq.paaAddr);
        ruMgrPuRuNode_t* DRuNode =(ruMgrPuRuNode_t*) smRuNode;
        uint32_t       PU, block;
        PU = LEH_TO_DIE(pPBA.b.lun, pPBA.b.ce, pPBA.b.ch);
        block = pPBA.b.block;
        if (msbEn)
        {
            PU = LEH_TO_DIE(pPBA.msb.lun, pPBA.msb.ce, pPBA.msb.ch);
            block = pPBA.msb.block;
        }
        // D_PRINTF("[SRS]#D%d RU|%d PU|%d paaCnt|%d\n",HalCpu_GetCoreId(), RU, PU, pReq->sq.paaCnt);
        if (((DRuNode[PU *(gNfInfo.numBlockLogical) + block]).state) == RU_STATE_CLOSE)
        {
            gDataStatistic.Closed_F_R_num[PU] += pReq->sq.paaCnt;
        }
        else if (((DRuNode[PU *(gNfInfo.numBlockLogical) + block]).state) == RU_STATE_OPEN)
        {
            gDataStatistic.Open_F_R_num[PU] += pReq->sq.paaCnt;
        }
        gDataStatistic.UNCErrCount += ((MsgRW_t*)pReq)->ssdCnt;
    }
#endif
#if (TCG_ENABLE)
    if (pXferMsg->css == CACHE_R_TCG)
    {
        //TCG read fail ,return to admin
        pXferMsg->xferEntry.totalNlb = 0;
        DataMsg_PushTail(DMSG_POOL_WAIT, (MsgData_t*)pXferMsg);
    }
    else
#endif
    {
        Cache_Release_BufferBmp(pXferMsg);
        DataMsg_PushTail(DMSG_POOL_WAIT_IPCC_HP, (MsgData_t*)pXferMsg);
    }
}

#if (TCG_ENABLE)
void Cache_Bufferhold_Release(MsgRW_t* pHcmdMsg, uint32_t tcg)
{
    uint32_t didx = (tcg) ? DATA_TCG_RESV_IDX : (pHcmdMsg->xferEntry.hostCmdId >> 1);
    BuffHold_t* buffHold = (BuffHold_t*)&gHoldBufIdx[didx];
#else
void Cache_Bufferhold_Release(MsgRW_t* pHcmdMsg)
{
    BuffHold_t* buffHold = (BuffHold_t*)&gHoldBufIdx[pHcmdMsg->xferEntry.hostCmdId >> 1];
#endif
    uint16_t buffIdx;
    uint8_t  idx;

    for (idx = 0; idx < pHcmdMsg->ssdCnt; idx++)
    {
        if(buffHold->buffidx[idx])
        {
            uint32_t *pEntry = NULL;
            buffIdx = buffHold->buffidx[idx];
        #if _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN
            gBuffEntry[buffIdx].rcnt0--;
        #elif _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN
            gBuffEntry[buffIdx].rcnt1--;
        #endif
            // IPCC
            BuffEntry_t tEntry = gBuffEntry[buffIdx];
            if(BUF_CHK_RCNT(tEntry, buffIdx) && ((pEntry = (uint32_t*)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2BUFF_IOSQ], sizeof(uint32_t))) != NULL))
            {
                *pEntry = DATA2BUFF_RELBUFF(buffIdx);
                HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2BUFF_IOSQ], sizeof(uint32_t));
            }
        }
    }
    MEM_CLR(buffHold, sizeof(BuffHold_t));
}

//-----------------------------------------------------------------------------
/**
    DATA FIO Fill Job (Nohit / Nohit4K / HWLL / HWLL4K / Partial)
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Cache_FioJobFill(MsgRW_t* pRWMsg, FtlFragPba4B_t* pba4B, uint32_t cnt, uint32_t ofst, uint32_t clst, uint32_t auIdx, uint32_t msbPba, uint32_t msbEn)
{
    FioReq_t* pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    uint32_t  waitPool;

    // Issue TAA Req Done
    pReq->pMsgHost               = (uint32_t*)pRWMsg;
    // pReq->sq.nsId                = pRWMsg->xferEntry.nsId;
    pReq->sq.css                 = pRWMsg->css;
    pReq->sq.paaCnt              = cnt;
    pReq->sq.sAu                 = auIdx;
    pReq->sq.cmdIdx              = pRWMsg->xferEntry.hostCmdId;
    pReq->sq.flag                = 0;
    pReq->reqHdr.op              = cReqMediaRead;
    pReq->reqHdr.readFlowCtrl    = pRWMsg->flowCtrl;
#if (METADATA_FUNC_SUPPORT == TRUE)
    pReq->reqHdr.auFmt           = pRWMsg->xferEntry.dataFormat + cMediaAuFmtE2e512BAux;
#else
    pReq->reqHdr.auFmt           = cMediaAuFmtE2e512BAux; //cMediaAuFmtE2e4KBAux
#endif

    pReq->reqHdr.sqId            = pRWMsg->xferEntry.ioRd.sqId;
    pReq->readofst               = ofst;
    if (pRWMsg->flowCtrl == cXferFwll)
    {
        pReq->sq.bufAddr         = ((SM_R_BUFFER + (pRWMsg->bufIdx * CACHE_MAXIMUM_SIZE)) >> 2) + (((ofst) * gAuFmtSize[pRWMsg->xferEntry.dataFormat - cDeviceDataFormatHost512B]) >> 2);
    }
    if (pba4B->all32 != DWORD_MASK)
    {
        pReq->sq.paaAddr         = (pba4B->all32 & PBA_ClST_MASK) | clst;
        if(msbEn)
        {
            pReq->sq.paaAddr     = FTL_FillFioPaaAddr((FtlFragPba4B_t)pReq->sq.paaAddr, msbPba);
            pReq->reqHdr.die     = LEH_TO_DIE(pba4B->msb.lun, pba4B->msb.ce, pba4B->msb.ch);
        }
        else
        {
            pReq->reqHdr.die     = LEH_TO_DIE(pba4B->b.lun, pba4B->b.ce, pba4B->b.ch);
        }
    }
    else
    {
        pReq->sq.paaAddr         = DWORD_MASK;
        pReq->reqHdr.die         = gCurrentDieNum;
        if ((++gCurrentDieNum) >= gNfInfo.numDie)
        {
            gCurrentDieNum = 0;
        }
    }
    // D_PRINTF("##JOB #D%d css|%d CID|%3d cnt|%d pu|%3d  paa|%X  pba|%X  div|%d chunk|%d\n", HalCpu_GetCoreId(), pReq->sq.css, pReq->sq.cmdIdx, pReq->sq.paaCnt, pReq->reqHdr.die, pReq->sq.paaAddr, pba4B->all32, pRWMsg->rd.divCnt, pRWMsg->chunkInfo.chunkId);
#if (RAID_RECOV_DEGUG_TEST_HWLL == TRUE)
    if ((gTTFlag) &&((pReq->reqHdr.die % 128) == 0) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 50))
    {
        if ((pRWMsg->css == 7) && (pba4B->all32 != DWORD_MASK) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_RAID_RECOVERY] < 30))
        {
            pReq->reqHdr.auFmt   = cMediaAuFmtNormal;
            //Debug_Log(cLogData, cLogError, ("[DBG] #D%d Test RaidRecovery set error CID|%3d css|%d tot[%3d] left[%3d] auid[%d][HWLL]\n", HalCpu_GetCoreId(), pReq->sq.cmdIdx, pReq->sq.css, pRWMsg->xferEntry.totalNlb, pRWMsg->chunkInfo.leftNlb, auIdx));
            gTTFlag = FALSE;
        }
    }
#endif
    Data_ProcMediaReq((BE_CORE_ID(pReq->reqHdr.die)), pReq);
    pRWMsg->rd.divCnt++;
}

//-----------------------------------------------------------------------------
/**
    DATA FIO Fill Job (Fullhit / Partial)
**/
//-----------------------------------------------------------------------------
void Cache_FioJobFill_Dmac(MsgRW_t* pRWMsg, uint32_t buffidx, uint32_t buffofst, uint32_t cnt, uint32_t ofst)
{
    FioReq_t* pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    uint64_t  wBfStartAddr = (buffidx < W_FAST_BUF_START_IDX)? (uint64_t)smWBufferStartAddr : smWBufferFastStartAddr;
    uint32_t  waitPool, addrBufIdx = (buffidx < W_FAST_BUF_START_IDX)? buffidx : (buffidx - W_FAST_BUF_START_IDX);
    uint32_t  cau_shift = _deviceDataFormatList[pRWMsg->xferEntry.dataFormat].cau_shift;

    // Issue TAA Req Done
    pReq->pMsgHost               = (uint32_t*)pRWMsg;
    // pReq->sq.nsId                = pRWMsg->xferEntry.nsId;
    pReq->reqHdr.op              = cReqMediaDmacWriteBuf;

    pReq->sq.css                 = pRWMsg->css;
    pReq->sq.paaCnt              = cnt;
    pReq->sq.sAu                 = 0;
    pReq->sq.flag                = 0;
    pReq->sq.bufAddr             = (uint64_t)(wBfStartAddr + addrBufIdx * WBUFFER_ENTRY_SIZE + buffofst * (CACHE_LBAFMT_SIZE(pRWMsg->xferEntry.dataFormat) << cau_shift));
    pReq->reqHdr.die             = gCurrentDieNum;
    pReq->readofst               = ofst;
    if ((++gCurrentDieNum) >= gNfInfo.numDie)
    {
        gCurrentDieNum = 0;
    }
    pReq->sq.cmdIdx              = pRWMsg->xferEntry.hostCmdId;
    pReq->reqHdr.readFlowCtrl    = pRWMsg->flowCtrl;
#if (METADATA_FUNC_SUPPORT == TRUE)
    pReq->reqHdr.auFmt           = pRWMsg->xferEntry.dataFormat + cMediaAuFmtE2e512BAux;
#else
    pReq->reqHdr.auFmt           = cMediaAuFmtE2e512BAux;
#endif
    pReq->sq.paaAddr             = ((SM_R_BUFFER + (pRWMsg->bufIdx * CACHE_MAXIMUM_SIZE)) >> 2) + (((ofst) * gAuFmtSize[pRWMsg->xferEntry.dataFormat - cDeviceDataFormatHost512B]) >> 2);
    pReq->reqHdr.sqId            = pRWMsg->xferEntry.ioRd.sqId;

    Data_ProcMediaReq((BE_CORE_ID(pReq->reqHdr.die)), pReq);
    pRWMsg->rd.divCnt++;
}

//-----------------------------------------------------------------------------
/**
    DATA FIO Fill Job (Zero)
**/
//-----------------------------------------------------------------------------
void Cache_FioJobFill_Zero(MsgRW_t* pRWMsg, uint32_t cnt, uint32_t ofst)
{
    FioReq_t* pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    uint32_t  waitPool;

    // Issue TAA Req Done
    pReq->pMsgHost               = (uint32_t*)pRWMsg;
    pReq->sq.nsId                = pRWMsg->xferEntry.nsId;
    pReq->reqHdr.op              = cReqMediaDmacZeroBuf;

    pReq->sq.css                 = pRWMsg->css;
    pReq->sq.paaCnt              = cnt;
    pReq->sq.sAu                 = 0;
    pReq->sq.flag                = 0;
    pReq->sq.bufAddr             = (uint32_t)(smZeroBufAddr[pRWMsg->xferEntry.nsId]);
    pReq->reqHdr.die             = gCurrentDieNum;
    pReq->readofst               = ofst;
    if ((++gCurrentDieNum) >= gNfInfo.numDie)
    {
        gCurrentDieNum = 0;
    }
    pReq->sq.cmdIdx              = pRWMsg->xferEntry.hostCmdId;
    pReq->reqHdr.readFlowCtrl    = pRWMsg->flowCtrl;
#if (METADATA_FUNC_SUPPORT == TRUE)
    pReq->reqHdr.auFmt           = pRWMsg->xferEntry.dataFormat + cMediaAuFmtE2e512BAux;
#else
    pReq->reqHdr.auFmt           = cMediaAuFmtE2e512BAux;
#endif
    pReq->sq.paaAddr             = ((SM_R_BUFFER + (pRWMsg->bufIdx * CACHE_MAXIMUM_SIZE)) >> 2) + (((ofst) * gAuFmtSize[pRWMsg->xferEntry.dataFormat - cDeviceDataFormatHost512B]) >> 2);
    pReq->reqHdr.sqId            = pRWMsg->xferEntry.ioRd.sqId;

    // #if (METADATA_FUNC_SUPPORT == TRUE)
    // pReq->sq.laa                 = pRWMsg->xferEntry.laa + ofst; // for BCRC seed LAA info
    // #endif

    Data_ProcMediaReq((BE_CORE_ID(pReq->reqHdr.die)), pReq);
    pRWMsg->rd.divCnt++;
}

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
//-----------------------------------------------------------------------------
/**
    Check and divide error bmp from BE

    error bmp -> Cut1[idx.cnt], Cut2[idx.cnt]
    ex:  1101 -> Cut1[0.1], Cut2[2.2]
**/
//-----------------------------------------------------------------------------
void Cache_Raid_CheckErrBmp(FioReq_t* pReq, MsgRW_t* pRWMsg, uint8_t* erridxS, uint8_t* erridxE, uint8_t* contS, uint8_t* contE)
{
    uint32_t pbaH   = pReq->sq.paaAddr;
    uint8_t errbmp  = pReq->reqHdr.status;
    uint8_t cutflag = FALSE, cont = 0, divCnt = 1;

    *erridxS = FFS(errbmp) - ((FtlFragPba4B_t*)&pbaH)->b.clst;
    for (uint8_t idx = FFS(errbmp) ; idx < 4; idx++)
    {
        if ((errbmp >> idx) & 0x1)
        {
            cont++;
            if (cutflag == TRUE)
            {
                *erridxE = idx - ((FtlFragPba4B_t*)&pbaH)->b.clst;
                cutflag = FALSE;
                divCnt++;
            }
        }
        else
        {
            if (cutflag == FALSE)
            {
                if (divCnt == 1)
                {
                    *contS = cont;
                }
                else
                {
                    *contE = cont;
                }
                cutflag = TRUE;
                cont = 0;
            }
        }
    }
    if (cont)
    {
        if (divCnt == 1)
        {
            *contS = cont;
        }
        else
        {
            *contE = cont;
        }
    }
    if ((divCnt == 2) && (pRWMsg->rd.raiddivd == FALSE))//Only first time add
    {
        pRWMsg->rd.raidrecovery++;
        pRWMsg->rd.raidcut = TRUE;
        D_PRINTF("##CID|%3d Add recv\n", pRWMsg->xferEntry.hostCmdId);
    }
    // D_PRINTF("###TTT CID|%3d Bmp|%X clst|%d paacnt|%d divCnt|%d idx.cnt Cut1[%d.%d] Cut2[%d.%d]\n"
    // , pRWMsg->xferEntry.hostCmdId, errbmp, ((FtlFragPba4B_t*)&pbaH)->b.clst, pReq->sq.paaCnt, divCnt, *erridxS, *contS, *erridxE, *contE);
}

//-----------------------------------------------------------------------------
/**
    Check die in Nand is not empty

    SRU state (Open) -> wl vs. curwl (reserve 5 wl) -> search buffIdx

    1. curwl = wl , curwl is open      --> send IPCC to close WL
    2. curwl < wl + 5 , hit buffidx    --> wait flush done
**/
//-----------------------------------------------------------------------------
bool Cache_Raid_CheckOpenWl(uint32_t pbaH, uint32_t sru, uint32_t core)
{
    uint16_t wl;
    //pbaH get from paaAddr, so in 16T case wl is already consider msb, use b.wl get 9 bits for wl
    wl = ((FtlFragPba4B_t*)&pbaH)->b.wl;
    Debug_Printf("SRU|0x%4X send check wl|%d core|%d\n",sru,wl,core);
    smRaidFlushDoneBmp[core] = TRUE;

    uint32_t* ptr = (uint32_t*)&smRaidFlushDoneBmp;
    Debug_Printf("SET smRaidFlushDoneBmp|%x\n",(uint32_t)*ptr);

    uint32_t *pEntry = NULL;
    if ((pEntry = (uint32_t*)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2BUFF_OPENWL], sizeof(uint32_t))) != NULL)
    {
        *pEntry = DATA2BUFF_CLOSEWL(sru, wl, core);
        HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2BUFF_OPENWL], sizeof(uint32_t));
    }
    else
    {
        return FALSE;
    }
    return TRUE;
}

void Cache_Raid_CheckValidPu(RaidReq_t* pRaidReq, uint32_t sru)
{
    // parallelUintMgr_t* DPuMgr = (parallelUintMgr_t*)smPuMgr;
    ruMgrPuRuNode_t* DRuNode = (ruMgrPuRuNode_t*)smRuNode;

    uint16_t chkPu, chkRu, state, validPuCnt = 0;

    for (chkPu = 0; chkPu < MAX_DIE_NUM; chkPu++)
    {
        chkRu = sru;

        if (DRuNode[NODE_IDX(chkPu, chkRu)].state != RU_STATE_DEFECT)
        {
            validPuCnt++;
        }
    }
    pRaidReq->xorMaxCnt = validPuCnt - 1;
}
//-----------------------------------------------------------------------------
/**
    Process Raid Recovery when read error (RR step 1)

    Send other die to do XOR

    [block , die] ---> SRU ---> [block , die(0~N)]

    return TRUE  :Send XOR All Done
           FALSE :Req not enough, need to wait
**/
//-----------------------------------------------------------------------------
bool Cache_Raid_Recovery(FioReq_t* pReq, MsgRW_t* pRWMsg)
{
    FioReq_t* pXorReq;
    FtlFragPba4B_t pba;
    RaidReq_t* pRaidReq;
    ruMgrSruNode_t* DSRuNodeBuff = (ruMgrSruNode_t*)smSRuNodeBuff;
    ruMgrPuRuNode_t* DRuNode = (ruMgrPuRuNode_t*)smRuNode;
    uint32_t raidGroup, raididx, issueDie;
    uint32_t cmdid      = pRWMsg->xferEntry.hostCmdId;
    uint32_t pbaH       = pReq->sq.paaAddr;
    uint32_t dieErr     = pReq->reqHdr.die;
    uint32_t sru        = ((FtlFragPba4B_t*)&pbaH)->b.block;
    uint16_t srusts     = DSRuNodeBuff[sru].state; //SRU state
    uint32_t paaL;
    uint8_t  erridx, erridxS = BYTE_MASK, erridxE = BYTE_MASK, contS = 0, contE = 0, divCnt = 1, paacnt;
    uint8_t  msbEn = gFtlMsbEnable;
    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
    uint8_t  core = 0;
    #else
    uint8_t  core = 1;
    #endif
    #if (VPINFO_ENABLE == TRUE)
    uint32_t plIdx, vpInfo, vpCnt, vpBmp;
    #endif

    if (pReq->sq.raidGroup == RAID_GROUP_MASK)
    {
        // errBmp check
        if (pReq->reqHdr.status)
        {
            Cache_Raid_CheckErrBmp(pReq, pRWMsg, &erridxS, &erridxE, &contS, &contE);
        }
        else
        {
            D_PRINTF("###CID|%3d Bmp|%X Get zero bmp from BE XXXXX readofst|%d\n", cmdid, pReq->reqHdr.status, pReq->readofst);
        #if (DATA_TRACELOG_ENABLE)
            TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
            TraceLogDataUnexpectedErr.AssertId = 0x73;
            TraceLogDataUnexpectedErr.Param[0] = pReq->reqHdr.status;
            TraceLogDataUnexpectedErr.Param[1] = pReq->readofst;
            TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
        #endif
            ASSERT(0);
        }
        if (Cache_Raid_CheckOpenWl(pbaH, sru, core) == FALSE)
        {
            return FALSE;
        }
        pRaidReq             = Raid_PopReqHead(RAID_REQ_POOL_FREE);
        pReq->sq.raidGroup   = pRaidReq->raidGroup;
        pRaidReq->procDie    = 0;                  // Clear issue die
        pRaidReq->xorReqCnt  = 0;                  // Clear xor req cnt
        pRaidReq->reqDoneCnt = 0;                  // Clear done cnt
        pRaidReq->pending    = FALSE;              // Clear pending flag
        pRaidReq->sRuIdx     = pReq->sq.paaCnt;    // Temp record paaCnt

        gRaidErridx = ((pRWMsg->rd.raidcut == TRUE) && (pRWMsg->rd.raiddivd == TRUE)) ? erridxE : erridxS;
        gRaidPaaCnt = ((pRWMsg->rd.raidcut == TRUE) && (pRWMsg->rd.raiddivd == TRUE)) ? contE : contS;
        gRaidErrDie = dieErr;
        gRaidErrAu  = pReq->sq.sAu;

        Cache_Raid_CheckValidPu(pRaidReq, sru);
        #if (VPINFO_ENABLE == TRUE)
        uint32_t maxPlane = gNfInfo.numPlane, badPlane = 0xFF;
        uint32_t pageType = ((FtlFragPba4B_t*)&pbaH)->b.pageType, plane = ((FtlFragPba4B_t*)&pbaH)->b.plane;

        vpInfo = DRuNode[NODE_IDX(dieErr, sru)].all8[1];
        vpCnt  = VPINFO_TO_PL_CNT(vpInfo);
        vpBmp  = VPINFO_TO_PL_BMP(vpInfo);

        if (vpCnt != maxPlane) badPlane = FFS((~vpBmp));

        plIdx  = (vpCnt == maxPlane)? (plane) : ((plane > badPlane)? (plane - 1) : plane);
        plIdx += (pageType * vpCnt);

        // Debug_Log(cLogData, cLogInfo,("[RAID] =+= FAIL G|%2d SRU|0x%4X PU|%3d PlIdx|%2d WL|%3d PT|%1d PL|%1d Bmp|%1X.%1d BP|%2X MC|%3d\n",
        //     pReq->sq.raidGroup, sru, dieErr, plIdx, ((FtlFragPba4B_t*)&pbaH)->b.wl, pageType, plane, vpBmp, vpCnt, badPlane, pRaidReq->xorMaxCnt));

        for (uint32_t chkPu = 0; chkPu < MAX_DIE_NUM; chkPu++)
        {
            if ((chkPu != dieErr) && (DRuNode[NODE_IDX(chkPu, sru)].state != RU_STATE_DEFECT))
            {
                vpInfo = DRuNode[NODE_IDX(chkPu, sru)].all8[1];
                vpCnt  = VPINFO_TO_PL_CNT(vpInfo);
                vpBmp  = VPINFO_TO_PL_BMP(vpInfo);

                if ((vpCnt == (maxPlane - 1)) && (plIdx >= ((gNfInfo.numPlane - 1) * gNfInfo.numProgUnit)))
                {
                    pRaidReq->reqDoneCnt++;
                    pRaidReq->xorReqCnt++;
                    // Debug_Log(cLogData, cLogInfo,("[RAID] =+= ADD SRU|0x%4X PU|%3d PlIdx|%2d Bmp|%1X.%1d MC|%3d.%3d.%3d\n",
                    //     sru, chkPu, plIdx, vpBmp, vpCnt, pRaidReq->xorMaxCnt, pRaidReq->reqDoneCnt, pRaidReq->xorReqCnt));
                }
            }
        }
        pRWMsg->rd.plIdx = plIdx;
        #endif
        pRWMsg->rd.opensru = ((srusts > RU_STATE_ERASE_DONE) && (srusts < RU_STATE_CLOSE)) ? TRUE : FALSE;

        Debug_Log(cLogData, cLogInfo,("[RAID_RECV] CID:%3d [%s] G[%2d] XORmax[%3d] recv[%d] D[%3d] paacnt[%d] clst[%d] sAU[%d] EM[0x%x] Cut1[%d.%d] Cut2[%d.%d] LaaS[%X] Fr[%d]--Start\n",
                cmdid, (pRWMsg->flowCtrl == cXferHwll)? "HWLL" : "FWLL", pRaidReq->raidGroup, pRaidReq->xorMaxCnt, pRWMsg->rd.raidrecovery, dieErr
                , pReq->sq.paaCnt, ((FtlFragPba4B_t*)&pbaH)->b.clst, pReq->sq.sAu, pReq->reqHdr.status, erridxS, contS, erridxE, contE
                , pRWMsg->xferEntry.laa, gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE]));
    }

    raidGroup = pReq->sq.raidGroup;
    raididx   = GET_RAID_IDX(pReq->sq.raidGroup);
    erridx    = gRaidErridx;
    paacnt    = gRaidPaaCnt;

    if ((paacnt == 0) || (erridx == BYTE_MASK))
    {
        D_PRINTF("##CID|%3d G[%3d] Cut[%d.%d] idx.cnt[%d.%d] errBmp[%d]--Errrrrrrrrrr\n",
                cmdid, raidGroup, pRWMsg->rd.raidcut, pRWMsg->rd.raiddivd, erridx, paacnt, pReq->reqHdr.status);
    #if (DATA_TRACELOG_ENABLE)
        TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
        TraceLogDataUnexpectedErr.AssertId = 0x74;
        TraceLogDataUnexpectedErr.Param[0] = pReq->reqHdr.status;
        TraceLogDataUnexpectedErr.Param[1] = erridx;
        TraceLogDataUnexpectedErr.Param[2] = paacnt;
        TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
    #endif
        ASSERT(0);
    }
    pRaidReq = (RaidReq_t*)&gRaidReqBuf[raididx];
    issueDie = pRaidReq->procDie;

    if ((pRaidReq->pending) || (smRaidFlushDoneBmp[core] == TRUE))
    {
        return FALSE;
    }

    gRaidBackup = (pRWMsg->flowCtrl == cXferFwll) ? (pReq->sq.bufAddr << SSD_ADDR_SHIFT) : DWORD_MASK;//Backup Read Buffer

    //Send other die to do XOR (0 -> 127)
    if (pRaidReq->xorReqCnt < pRaidReq->xorMaxCnt)
    {
        #if (VPINFO_ENABLE == TRUE)
        vpInfo = DRuNode[NODE_IDX(issueDie, sru)].all8[1];
        vpCnt  = VPINFO_TO_PL_CNT(vpInfo);
        vpBmp  = VPINFO_TO_PL_BMP(vpInfo);
        plIdx  = pRWMsg->rd.plIdx;
        if ((issueDie != dieErr) && (DRuNode[NODE_IDX(issueDie, sru)].state != RU_STATE_DEFECT) && (!((vpCnt == (gNfInfo.numPlane - 1)) && (plIdx >= ((gNfInfo.numPlane - 1) * gNfInfo.numProgUnit)))))
        #else
        if ((issueDie != dieErr) && (DRuNode[NODE_IDX(issueDie, sru)].state != RU_STATE_DEFECT))
        #endif
        {
            pba.all32   = pbaH;
            //D_PRINTF("====mda 0 0 %x %x %x %x %x %x %x %x 0====\n", pba.b.ch, pba.b.ce, pba.b.lun, pba.b.plane, pba.b.block, pba.b.wl, pba.b.pageType, pba.b.clst);
            pba.b.block = sru;
            if (msbEn)
            {
                pba.msb.clst  += erridx;
            }
            else
            {
                pba.b.lun   = DIE_TO_LN(issueDie);
                pba.b.ce    = DIE_TO_CE(issueDie);
                pba.b.ch    = DIE_TO_CH(issueDie);
                pba.b.clst  += erridx;
            }
            #if (VPINFO_ENABLE == TRUE)
            pba.b.plane    = FTL_GET_PLIDX(vpBmp, (plIdx % vpCnt));
            pba.b.pageType = (plIdx / vpCnt);
            // Debug_Log(cLogData, cLogInfo,("[RAID] =+= PROC G|%2d SRU|0x%4X PU|%2d.%2d.%2d WL|%3d PIdx|%2d Bmp|%1X.%1d PT|%1d PL|%1d STS|%2d\n",
            //     pReq->sq.raidGroup, sru, pRaidReq->xorMaxCnt, issueDie, pRaidReq->reqDoneCnt, pba.b.wl, plIdx, vpBmp, vpCnt, pba.b.pageType, pba.b.plane,
            //     DRuNode[NODE_IDX(issueDie, pba.b.block)].state));
            #endif
           
            // if (DRuNode[NODE_IDX(issueDie, pba.b.block)].state != RU_STATE_DEFECT)
            {
                pXorReq = (FioReq_t*)Raid_XOR((uint32_t*)pRWMsg, CACHE_R_RAID_XOR, pba.all32, issueDie, raidGroup, cmdid, paacnt, FALSE, TRUE);
                pXorReq->sq.bufAddr = (SM_R_XOR_BUFFER) >> SSD_ADDR_SHIFT;
                MEM_CLR((void*)(SM_R_XOR_BUFFER), gNfInfo.sizeFullPage); // Need to Clear by another method, otherwise timeout.
                Data_ProcMediaReq((BE_CORE_ID(issueDie)), pXorReq);

                gDataInfo.raidReqCnt--;
                pRaidReq->xorReqCnt++;
                pRaidReq->pending = TRUE;
            //#if (RAID_RECOV_DATA_DEGUG == TRUE)
                // Debug_Log(cLogData, cLogInfo,("##RR CID:%3d SendXOR-G[%2d] Die[%3d] paacnt[%d -> %d] ch.ce.lun|%d.%d.%d\n", cmdid, raidGroup, issueDie, pReq->sq.paaCnt, paacnt, pba.b.ch, pba.b.ce, pba.b.lun));
            //#endif
            }
        }
        if (pRaidReq->xorReqCnt == pRaidReq->xorMaxCnt)
        {
            // Debug_Log(cLogData, cLogInfo,("##RR CID:%3d Group[%3d] paacnt[%d -> %d] Cut[%d] SendXOR-AllDone\n", cmdid, raidGroup, pReq->sq.paaCnt, paacnt, pRWMsg->rd.raiddivd));
            Debug_Log(cLogData, cLogInfo,("SRU|0x%4X Group|%d SendXOR-AllDone\n",sru,raidGroup));
            if ((pRWMsg->rd.raidcut == TRUE) && (pRWMsg->rd.raiddivd == FALSE))//have next div need to send
            {
                pReq->sq.raidGroup = RAID_GROUP_MASK;
                pRWMsg->rd.raiddivd = TRUE;
                return FALSE;
            }
            else//Send XOR All Done
            {
                pRWMsg->rd.raiddivd = FALSE;
                pRWMsg->rd.raidcut  = FALSE;
                return TRUE;
            }
        }
        issueDie ++;
        pRaidReq->procDie = issueDie;
        return FALSE;
    }
    return TRUE;
}

//-----------------------------------------------------------------------------
/**
    Cache Req Done: Read cmd with Raid XOR (RR step 2)

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void Cache_ReqDone_RaidXOR(FioReq_t* pReq)
{
    uint32_t raididx = GET_RAID_IDX(pReq->sq.raidGroup);
    RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[raididx];
    FioReq_t* pParityReq;
    TraceLogDataRaidDoneErr_t   TraceLogDataRaidDoneErr = {0};

#if (RAID_RECOV_DATA_DEGUG == TRUE)
    Debug_Log(cLogData, cLogInfo,("##RR CID:%3d GetXOR -G[%2d] Die[%3d] reqDone[%3d]\n", pReq->sq.cmdIdx, pReq->sq.raidGroup, pReq->reqHdr.die, (pRaidReq->reqDoneCnt + 1)));
#endif

    //Tracelog
#if (DATA_TRACELOG_ENABLE)
    TraceLogDataRaidDoneErr.CMDID       = pReq->sq.cmdIdx;
    TraceLogDataRaidDoneErr.pba         = pReq->sq.paaAddr;
    TraceLogDataRaidDoneErr.css         = pReq->sq.css;
    TraceLogDataRaidDoneErr.RaidGroup   = pReq->sq.raidGroup;

    TRACELOG_RECORD_ERROR(cTrDataRaidRecoveryDone, &TraceLogDataRaidDoneErr, sizeof(TraceLogDataRaidDoneErr_t));
#endif

    gDataInfo.raidReqCnt++;
    pRaidReq->pending = FALSE;

    if (++pRaidReq->reqDoneCnt == pRaidReq->xorMaxCnt)//Send RAID PARITYOUT
    {
        MsgRW_t* pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;
        {
            uint8_t  auIdx = 0;
            uint32_t raidbuf;
            uint32_t die     = gRaidErrDie;
            //uint32_t die     = 0;
            if (gRaidBackup == DWORD_MASK)//HWLL
            {
                raidbuf = DWORD_MASK;
                auIdx   = gRaidErrAu + gRaidErridx;
            }
            else//FWLL
            {
                raidbuf = ((uint32_t)gRaidReadBuf + (gNfInfo.sizeFullPage * gNfInfo.numPlane));//FWLL
                MEM_CLR((void*)raidbuf, gNfInfo.numPlane * gNfInfo.sizeFullPage);
            }
            pParityReq = (FioReq_t*)Raid_ParityOut(pReq, raidbuf, CACHE_R_RAID_DATAOUT, die, auIdx, FALSE, TRUE);

        //#if (RAID_RECOV_DATA_DEGUG == TRUE)
            // Debug_Log(cLogData, cLogInfo,("##RR CID:%3d SendDataOut-Group[%3d] Die[%d] Rbuf[%X] paacnt[%d] SAu|%d\n",
            //     pParityReq->sq.cmdIdx, pParityReq->sq.raidGroup, pParityReq->reqHdr.die, U64_TO_U32_L(gRaidBackup), pParityReq->sq.paaCnt, pParityReq->sq.sAu));
        //#endif
            Data_ProcMediaReq(BE_CORE_ID(die), pParityReq);
            gDataInfo.raidReqCnt--;
        }
    }

    pReq->sq.raidGroup = 0;
    pReq->sq.raidCmd   = 0;
    // FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

//-----------------------------------------------------------------------------
/**
    Cache Req Done: Read cmd with Raid DataOut (RR step 3)

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void Cache_ReqDone_RaidDataOut(FioReq_t* pReq)
{
    MsgRW_t* pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;
    uint32_t readbuf, raidbuf, oldBufAdr, newBufAdr;
    uint32_t raididx = GET_RAID_IDX(pReq->sq.raidGroup);
    uint32_t cacheSize = gAuFmtSize[pHcmdMsg->xferEntry.dataFormat - cDeviceDataFormatHost512B];
    //release raid group
    RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[raididx];
    TraceLogDataRaidDoneErr_t   TraceLogDataRaidDoneErr = {0};
    Raid_PushReq(RAID_REQ_POOL_FREE, pRaidReq);

    //tracelog DataOut PASS
#if (DATA_TRACELOG_ENABLE)
    TraceLogDataRaidDoneErr.CMDID       = pHcmdMsg->xferEntry.hostCmdId;
    TraceLogDataRaidDoneErr.pba         = 0;
    TraceLogDataRaidDoneErr.css         = pHcmdMsg->css;
    TraceLogDataRaidDoneErr.RaidGroup   = pReq->sq.raidGroup;

    TRACELOG_RECORD_ERROR(cTrDataRaidRecoveryDone, &TraceLogDataRaidDoneErr, sizeof(TraceLogDataRaidDoneErr_t));
#endif
    if (gRaidBackup != DWORD_MASK)//FWLL
    {
        // reorganize buffer (delete CRC)
        raidbuf  = pReq->sq.bufAddr << SSD_ADDR_SHIFT;
        readbuf  = gRaidBackup;
        #if (RAID_RECOV_DATA_DEGUG == TRUE)
        Debug_Log(cLogData, cLogInfo, ("=============Raid [0~%d]=============\n", pReq->sq.paaCnt - 1));
        for (uint8_t idx = 0; idx < pReq->sq.paaCnt; idx++)
        {
            oldBufAdr = raidbuf + (idx * ((cacheSize + sizeof(Aux_t)))) + sizeof(Aux_t);
            Debug_DumpMemU32((uint32_t)oldBufAdr, 16); // dump mda all data
        }
        Debug_Log(cLogData, cLogInfo, ("=============Read [0~%d]=============[shift:%d]\n", pReq->sq.paaCnt - 1, gRaidErridx));
        for (uint8_t idx = 0; idx < pReq->sq.paaCnt; idx++)
        {
            newBufAdr = readbuf + ((idx + gRaidErridx) * cacheSize);
            Debug_DumpMemU32((uint32_t)newBufAdr, 16); // dump mda all data
        }
        Debug_Log(cLogData, cLogInfo, ("=============Done [0~%d]=============[shift:%d]\n", pReq->sq.paaCnt - 1, gRaidErridx));
        #endif
        for (uint8_t idx = 0; idx < pReq->sq.paaCnt; idx++)//0~cnt
        {
            oldBufAdr = raidbuf + (idx * ((cacheSize + sizeof(Aux_t)))) + sizeof(Aux_t);
            newBufAdr = readbuf + ((idx + gRaidErridx) * cacheSize);
            MEM_COPY((void*)newBufAdr, (void*)oldBufAdr, cacheSize);
        #if (RAID_RECOV_DATA_DEGUG == TRUE)
            Debug_DumpMemU32((uint32_t)newBufAdr, 16); // dump mda all data
            Debug_Log(cLogData, cLogInfo, ("====================================\n"));
        #endif
        }

        if((--pHcmdMsg->rd.raidrecovery == 0) && (pHcmdMsg->rd.srvCnt == pHcmdMsg->rd.divCnt))
        {
        #if (FRC_ENABLE == TRUE)
            Frc_Decrease(pHcmdMsg->frcpool);
        #endif
        #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
            gRD0CmdCnt--;
        #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
            gRD1CmdCnt--;
        #endif

            //clear error state
            pHcmdMsg->error = cEcNoError;
            //#if (RAID_RECOV_DATA_DEGUG == TRUE)
            Debug_Log(cLogData, cLogInfo, ("[RAID_RECV] CID:%3d ReqDone RaidDataOut issueXfer Rbuf[%X] error[%X]\n", pHcmdMsg->xferEntry.hostCmdId, gSsdTable[pHcmdMsg->ssdIndex].startAddress <<2, pHcmdMsg->error));
            //#endif
            #if (TCG_ENABLE)
            if (pHcmdMsg->css == CACHE_R_TCG)
            {
                pHcmdMsg->rd.srvCnt = pHcmdMsg->rd.divCnt = 0;
                pHcmdMsg->xferEntry.totalNlb--;
                pHcmdMsg->xferEntry.laa ++;
                pHcmdMsg->xferEntry.TcgRead.bitmap = pHcmdMsg->xferEntry.TcgRead.bitmap >> 1;
                pHcmdMsg->xferEntry.TcgRead.buffer += CAU_SIZE;
                pHcmdMsg->step = TCG_MCOD_INSERT;
                DataMsg_PushTail(DMSG_POOL_WAIT, (MsgData_t*)pHcmdMsg);
            }
            else
            #endif
            {
                DataMsg_PushTail(DMSG_POOL_WAIT_PRP_XFER, (MsgData_t*)pHcmdMsg);
            }
        }
    #if (RAID_RECOV_DATA_DEGUG == TRUE)
        else
        {
            // Debug_Log(cLogData, cLogInfo, ("##RR CID|%3d Wait other recovery cnt[%d] div.srv[%d.%d]............\n", pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->rd.raidrecovery, pHcmdMsg->rd.divCnt, pHcmdMsg->rd.srvCnt));
        }
    #endif
    }
    else//HWLL
    {
        Debug_Log(cLogData, cLogInfo,("[RAID_RECV] CID:%3d [%s] G[%2d] LAAs[%X] tt[%2d] recv[%d] div.srv[%d.%d] me.xf[%d.%d] cut.divd|%d.%d --End\n"
        , pHcmdMsg->xferEntry.hostCmdId, "HWLL", pRaidReq->raidGroup, pHcmdMsg->xferEntry.laa, pHcmdMsg->xferEntry.totalNlb, pHcmdMsg->rd.raidrecovery
        , pHcmdMsg->rd.divCnt, pHcmdMsg->rd.srvCnt, pHcmdMsg->rd.mediaDone, pHcmdMsg->rd.xferDone, pHcmdMsg->rd.raidcut, pHcmdMsg->rd.raiddivd));

        if((--pHcmdMsg->rd.raidrecovery == 0) && ((pHcmdMsg->rd.srvCnt == pHcmdMsg->rd.divCnt) || (pHcmdMsg->xferEntry.totalNlb == 1)))
        {
        #if (FRC_ENABLE == TRUE)
            Frc_Decrease(pHcmdMsg->frcpool);
        #endif
        #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
            gRD0CmdCnt--;
        #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
            gRD1CmdCnt--;
        #endif
            pHcmdMsg->error = cEcNoError;
        #if (WORKAROUND_PRP_STARVATION_SSDD_20844 == TRUE)
            AddPrpCount(pHcmdMsg->ssdCnt);
        #endif
            DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t*) pHcmdMsg);
            #if (RAID_RECOV_DATA_DEGUG == TRUE)
            Debug_Log(cLogData, cLogInfo, ("##RR CID|%3d  to free\n", pHcmdMsg->xferEntry.hostCmdId));
            #endif
        }
    }

    pReq->sq.raidGroup = 0;
    pReq->sq.raidCmd = 0;
    gDataInfo.raidReqCnt++;
    // FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

//-----------------------------------------------------------------------------
/**
    Cache Req Err: Read cmd with Raid XOR (Read Empty fail)

    @param[in]  pReq
**/
//-----------------------------------------------------------------------------
void Cache_ReqError_RaidXOR(FioReq_t* pReq)
{
    MsgRW_t* pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;
    uint32_t raididx = GET_RAID_IDX(pReq->sq.raidGroup);
    RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[raididx];
    TraceLogDataRaidFailErr_t   TraceLogDataRaidFailErr = {0};
    Debug_Log(cLogData, cLogInfo,("##RR CID:%3d GetXOR -Group[%3d] Die[%3d] reqDone[%3d] Cut[%d] recv[%d] div.srv[%d.%d]Errrrrr!\n", pReq->sq.cmdIdx, pReq->sq.raidGroup, pReq->reqHdr.die, (pRaidReq->reqDoneCnt + 1), pHcmdMsg->rd.raidcut, pHcmdMsg->rd.raidrecovery, pHcmdMsg->rd.divCnt, pHcmdMsg->rd.srvCnt));

    //set error state
    pHcmdMsg->error = cEcMioRaidErr;//must set raid err , maybe have other rr doing
    //Tracelog
#if (DATA_TRACELOG_ENABLE)
    TraceLogDataRaidFailErr.CMDID       = pHcmdMsg->xferEntry.hostCmdId;
    TraceLogDataRaidFailErr.pba         = pReq->sq.paaAddr;
    TraceLogDataRaidFailErr.Laa         = (pHcmdMsg->xferEntry.laa + pReq->readofst);
    TraceLogDataRaidFailErr.RaidGroup   = pReq->sq.raidGroup;

    TRACELOG_RECORD_ERROR(cTrDataRaidRecoveryFail, &TraceLogDataRaidFailErr, sizeof(TraceLogDataRaidFailErr_t));
#endif

    //release raid group
    Raid_PushReq(RAID_REQ_POOL_FREE, pRaidReq);
    #if (RAID_RECOV_DATA_DEGUG == TRUE)
    Debug_Log(cLogData, cLogInfo, ("##RR CID:%3d Free Raid group|%d\n", pReq->sq.cmdIdx, pRaidReq->raidGroup));
    #endif

    //release raidrecovery job
    if ((pRaidReq->xorReqCnt == pRaidReq->xorMaxCnt) && (pHcmdMsg->rd.raidcut == FALSE) && (pHcmdMsg->rd.raiddivd == FALSE))//All Done , already release
    {
        pHcmdMsg->rd.raidrecovery --;
        Debug_Log(cLogData, cLogInfo, ("No Release Raid recovery job CID|%3d recv|%d cut.div|%d.%d\n", pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->rd.raidrecovery, pHcmdMsg->rd.raidcut, pHcmdMsg->rd.raiddivd));
    }
    else
    {
        FioReq_t* pRecvReq = FIO_PopReqHead(FIO_REQ_POOL_WAIT_RAID_RECOVERY);
        if (pReq->sq.cmdIdx != pRecvReq->sq.cmdIdx)
        {
        #if (DATA_TRACELOG_ENABLE)
                TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
                TraceLogDataUnexpectedErr.AssertId = 0x75;
                TraceLogDataUnexpectedErr.Param[0] = pReq->sq.cmdIdx;
                TraceLogDataUnexpectedErr.Param[1] = pRecvReq->sq.cmdIdx;
                TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
        #endif
            ASSERT(0);
        }
        Debug_Log(cLogData, cLogInfo, ("##RR CID:%3d Free Recv Job\n", pReq->sq.cmdIdx));
        FIO_PushReq(FIO_REQ_POOL_FREE, pRecvReq);
        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_RAID_RECOVERY] == 0)
        {
            BIT_CLR(gDataMsgInfo.miscReqBmp, BIT(RAIDRECOVERY_BMP_CNT));
        }
        pHcmdMsg->rd.raidrecovery --;
        Debug_Log(cLogData, cLogInfo, ("Release Raid recovery job CID|%3d recv|%d cut.div|%d.%d\n", pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->rd.raidrecovery, pHcmdMsg->rd.raidcut, pHcmdMsg->rd.raiddivd));
    }
    
    if ((pHcmdMsg->rd.raidcut == TRUE) && ((pHcmdMsg->rd.raiddivd == FALSE) || ((pHcmdMsg->rd.raiddivd == TRUE) && (pRaidReq->xorReqCnt == pRaidReq->xorMaxCnt))))//have next div need to decrease
    {
        pHcmdMsg->rd.raidrecovery --;
        Debug_Log(cLogData, cLogInfo, ("##CID|%3d dec recv|%d\n", pHcmdMsg->xferEntry.hostCmdId, pHcmdMsg->rd.raidrecovery));
    }

#if (DATA_SRS_STATISTICS == TRUE)
    // D_PRINTF("[SRS]#D%d RU|%d PU|%d paaCnt|%d\n",HalCpu_GetCoreId(), RU, PU, pReq->sq.paaCnt);
    if (pHcmdMsg->rd.opensru == TRUE)
    {
        gDataStatistic.Open_F_R_num[pReq->reqHdr.die] += pReq->sq.paaCnt;
    }
    else
    {
        gDataStatistic.Closed_F_R_num[pReq->reqHdr.die] += pReq->sq.paaCnt;
    }
    gDataStatistic.UNCErrCount += ((MsgRW_t*)pReq)->ssdCnt;
#endif
    Data_PushUNC(((FioReq_t*) pReq), pHcmdMsg);

    if (pHcmdMsg->rd.srvCnt == pHcmdMsg->rd.divCnt)
    {
        FioReq_t*   pWaitReq;
    #if (FRC_ENABLE == TRUE)
        Frc_Decrease(pHcmdMsg->frcpool);
    #endif
        if (pHcmdMsg->rd.raidrecovery)//other read job read fail (same cid), find it and push to free
        {
            uint32_t cnt = gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_RAID_RECOVERY];
            if (cnt)
            {
                for (uint32_t i = 0; i < cnt; i++)
                {
                    pWaitReq = FIO_PopReqHead(FIO_REQ_POOL_WAIT_RAID_RECOVERY);
                    if (pWaitReq->sq.cmdIdx != pHcmdMsg->xferEntry.hostCmdId)
                    {
                        FIO_PushReq(FIO_REQ_POOL_WAIT_RAID_RECOVERY, pWaitReq);
                    }
                    else
                    {
                        if (pHcmdMsg->rd.raidrecovery == 0) ASSERT(0);
                        pHcmdMsg->rd.raidrecovery --;
                        FIO_PushReq(FIO_REQ_POOL_FREE, pWaitReq);
                        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_RAID_RECOVERY] == 0)
                        {
                            BIT_CLR(gDataMsgInfo.miscReqBmp, BIT(RAIDRECOVERY_BMP_CNT));
                        }
                    }
                }
            }
        }
        if (pHcmdMsg->rd.raidrecovery) ASSERT(0);
        if (gRaidBackup == DWORD_MASK)//HWLL
        {
            //change error state
            pHcmdMsg->error = cEcMediaReadIdsUnrecoverableError;
        #if (WORKAROUND_PRP_STARVATION_SSDD_20844 == TRUE)
            AddPrpCount(pHcmdMsg->ssdCnt);
        #endif
            DataMsg_PushTail(DMSG_POOL_WAIT_IPCC_HP, (MsgData_t*)pHcmdMsg);
        }
        else
        {
            //change error state
            pHcmdMsg->error = cEcMediaReadUnrecoverableError;
            Cache_Error_Release(pReq);
        }
    }

    pReq->sq.raidGroup = 0;
    pReq->sq.raidCmd = 0;
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    gDataInfo.raidReqCnt++;
}
#endif
#endif
//-----------------------------------------------------------------------------
/**
    Dump and check cache information

    @param[in]  level: 0        => cache check only
                level: Non-Zero => cache check with F/R/W/FU cache info
                level: F        => cahhe check with all cache info
**/
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) && (LOADER == DISABLE)
DRAM_CODE void Cache_DumpInfo(uint16_t level)
{
    if (level)
    {
        // D_PRINTF("\n");
        uint32_t freeCnt=0;
        uint32_t usedCnt=0;
        uint32_t totalCnt = 0, idx = 0;
        for (idx = 0; idx < ((RBUFFER_ENTRY_COUNT) / 32); idx++)// 6144/chunk/32
        {
            usedCnt=0;
            // D_PRINTF("[R] IDX.BMP|%4d.%8X\n", idx, readBufBMP[idx]);
            usedCnt = CountNumberOfOnesInArray(&readBufBMP[idx], (1));
            // D_PRINTF("Used|%x Barry|%x\n",usedCnt, gFreeCnt[idx]);
            freeCnt = 32 - usedCnt;
            totalCnt+=freeCnt;
            // D_PRINTF("[%3d] Bmp[%X]-[%4d (%4x)---%4d (%4x)]\n", idx, readBufBMP[idx], (idx+1) * 32 - 1, (idx+1) * 32 - 1, idx * 32, idx * 32);
        }
        // D_PRINTF("Free Cnt BMP|%x Mgr|%x\n", totalCnt, gBufMgr->freeCnt[BUFFER_READ]);
        Debug_Log(cLogCache, cLogAllLevels, ("[CACHE] readBufBMP Free Cnt|%d , F.L|%d.%d\n", totalCnt, gBufMgr->freeCnt, gBufMgr->lastIdx));
    }
}
#endif
