/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/


//=============================================================================
//
//! @file
//! @brief NVME host I/F protocol service code
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "SysTypes.h"
#include "FiberScheduler.h"
#include "MrvlGen.h"
#include "HalIpcc.h"
#include "AutoInit.h"

#include "Taa.h"
#include "Fio.h"

#include "LutMsg.h"
#include "LutMsgProc.h"
#include "LutProcessorIpc.h"
#include "LutMain.h"
#include "Ftl.h"
#include "Trim.h"
#include "CmdRel.h"
#include "MemIo.h"
#include "FirmwareConfig.h"
// #include "PlacementCtrl.h"
#include "miniReclainUnitManager.h"
#include "reclainUnitManager.h"
#include "Multichunk.h"
#include "NvmeFetchCmd.h"
#include "SharedVarsSoc.h"
#include "Timer.h"
#include "SysInfo.h"
#include "LutDbg.h"
#include "LutMsgProc.h"
#include "BufMgr.h"

#include "NandPkg.h"
#include "Mcod.h"
#include "SsLog.h"
#include "FtlSpor.h"
#include "IdlePowerDown.h"
#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
#include "Raid.h"
#endif

#if (PLP_SERVICE_TEST)
#include "SerialFlash.h"
#include "HalSflash.h"
#include "HalNvmeController.h"
#endif
#if (ENABLE_GC == TRUE)
#include "Gc.h"
#include "Acr.h"
#endif
//-----------------------------------------------------------------------------
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
//-----------------------------------------------------------------------------
#if CHK_FW_TYPE(FW_AGING)
#include "Aging.h"
#include "ScreeningParameter.h"
#endif

#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDumpFlush.h"
#endif
#if (WORKLOADLOG_ENABLE == TRUE)
#include "WorkLoadLogFlush.h"
#endif
//-----------------------------------------------------------------------------
#if (NPD_FEATURE_ENABLE)
#include "Npd.h"
#endif
#include "TraceLogRecord.h"
#include "DeviceProperty.h"
#include "DeviceTypes.h"
#include "Purge.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

uint64_t                gFlushFragAddr;
uint16_t                gMediaReqCnt[BE_CPU_NUM];
uint32_t                gLutMsgCount[cLcMsgCountMax] = {0};
#if (PLP_SERVICE_TEST)
// bool                    gLutNormalShutdown;
bool                    gplpSyInErrorFlag;
bool                    gLutPlpEvent = FALSE;
uint16_t    volatile    gPlpLutMediaReqCnt;
uint16_t                gPlpMediaReqCnt[BE_CPU_NUM];
uint8_t                 gShutDownType = cShutDownTypeFail;
// Spor Rebuild
extern AUXFtl_t*        gFtlAuxBufAddr;
PlpNsInfo_t*            gPlpNsInfo;
uint32_t*               gPlpQuickSortStack;
uint32_t                gPlpMediaIssue;
uint32_t                gPlpRaidIssue;
#if (PLP_TEST_READ_FAIL)
uint32_t*               gPlpLutRaidTestBuf;
#endif
#endif

#if (LOADER == DISABLE)
XorCQTrkInfo_t          xorTrkMedia;
#endif

uint32_t                gFpiMaxCnt = DWORD_MASK;
uint32_t                gFpiNext   = DWORD_MASK;
uint8_t                 gPorRebuild         = FALSE;
#if (POR_FTL_RAID_RECOV_DEBUG_TEST)
uint8_t                 gPorLastLogRebuild  = FALSE;
uint8_t                 gPorRaidRetryTag    = TRUE;
#endif
//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static          void    StartTask(void);

static          void    Lut_OneTimeInit(void);
static inline   void    Lut_ProcFEMsg(void);
       inline   void    Lut_ProcMediaDone(void);
static inline   void    Lut_ServiceLoop(void);
static inline   void    Lut_CheckCoreIdle(void);
#if CO_SUPPORT_LOGPAGE_SMART
static          void    LutMsg_Smartinit(void);
                void    Lut_SmartBackup(void);
                void    Host_SmartBackup(void);
#endif
#if (PLP_SERVICE_TEST)
static          void    Lut_SporRebuild(void);
static          void    Lut_ReadFromNand(Paa_t paa, uint32_t plpBlk, uint64_t bufferAddress, uint32_t aucnt);
static          void    Lut_DumpBuffer(uint32_t buffer, uint32_t auCnt);
#endif
#if (NPD_FEATURE_ENABLE)
static inline   void    Lut_ProcNpd(void);
#endif

#if (POR_FTL_RAID_RECOV_DEBUG_TEST)
                void    Lut_PorRaidRecoveryInitDebug(void);
                uint8_t Lut_PorRaidRecoveryCompareDebug(FioReq_t* pReq);
#endif

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------
LUT_PERF_GLOBAL_VARIABLE

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
NfInfo_t         gNfInfo;
uint8_t          gFtlMsbEnable;
uint8_t          pServiceCnt = LUT_SERVICE_IO_PER_LOOP;

#if (SUPPORT_READ_ONLY_MODE)
uint32_t*        pHostReadOnlyMode;
uint32_t*        pBuffReadOnlyMode;
#endif

uint32_t gIdleCount;
bool     gIdleFlag;
ITCM_CODE uint32_t gLutCqQueue[cLcqTypeCount][NUMBER_OF_HW_IO_CMD];
uint16_t gLutCqHead[cLcqTypeCount], gLutCqTail[cLcqTypeCount], gLutCount[cLcqTypeCount];
uint16_t gLutRelCnt, gLutRelHeadIdx, gLutRelTailIdx;

#if CO_SUPPORT_LOGPAGE_SMART
NvmeSmartLutLog_t * gNvmeSmartLutlog = NULL;
NvmeSmartIOBackupLog_t * gNvmeSmartIOBackuplog = NULL;
#endif

ATTR_ALWAYS_INLINE uint32_t Lut_PopQueue(uint8_t qID)
{
    uint32_t value;

    ASSERT(gLutCount[qID] != 0);
    gLutCount[qID]--;
    value = gLutCqQueue[qID][gLutCqHead[qID]];
    if(++gLutCqHead[qID] >= NUMBER_OF_HW_IO_CMD)  gLutCqHead[qID] = 0;
    return value;
}
ATTR_ALWAYS_INLINE void Lut_PushQueue(uint8_t qID, uint32_t value)
{
    gLutCqQueue[qID][gLutCqTail[qID]] = value;
    gLutCount[qID]++;
    if(++gLutCqTail[qID] >= NUMBER_OF_HW_IO_CMD)  gLutCqTail[qID] = 0;
}

ATTR_ALWAYS_INLINE uint32_t Lut_PopRel(void)
{
    uint16_t value;

    ASSERT(gLutRelCnt != 0);
    gLutRelCnt--;
    value = gFtlRelRu[gLutRelHeadIdx];
    if(++gLutRelHeadIdx >= FTL_REL_RU_IDX) gLutRelHeadIdx = 0;
    return value;
}
ATTR_ALWAYS_INLINE void Lut_PushRel(uint16_t value)
{
    gFtlRelRu[gLutRelTailIdx] = value;
    gLutRelCnt++;
    if(++gLutRelTailIdx >= FTL_REL_RU_IDX) gLutRelTailIdx = 0;
}

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------
static tFMSG_CMD_STATUS Lut_ProcFormat(MsgL2P_t* msgL2P);
#if CO_SUPPORT_LOGPAGE_SMART
extern void Lut_SmartAttrOperation(void);
#endif
static const WarmBootStsTable_t cWarmBootStsTagLut[] =
{
    {WARM_BOOT_TAG_SYSINFO,  WARM_BOOT_STS_SIZE_SYSINFO},
    {WARM_BOOT_TAG_FTL,      WARM_BOOT_STS_SIZE_FTL},
    {WARM_BOOT_TAG_SSLOG,    WARM_BOOT_STS_SIZE_SSLOG},
};
COMPILE_ASSERT(sizeof(cWarmBootStsTagLut) == (cLutBackUp_NumberOfTypes * sizeof(WarmBootStsTable_t)), "Check the size of cWarmBootStsTagLut!");

const WarmBootFuncTbl_t gLutWarmBootStore[cLutBackUp_NumberOfTypes] =
{
    {(WarmBootHandler_t)SyIn_StoreToStatic,        (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF | WARM_BOOT_ATTR_RECOVERY)},
    {(WarmBootHandler_t)FTL_StoreToStatic,         (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF | WARM_BOOT_ATTR_RECOVERY)},
    {(WarmBootHandler_t)SsLog_StoreToStatic,       (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF)},
};

const WarmBootFuncTbl_t gLutWarmBootLoad[cLutBackUp_NumberOfTypes] =
{
    {(WarmBootHandler_t)SyIn_LoadFromStatic,       (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF | WARM_BOOT_ATTR_RECOVERY)},
    {(WarmBootHandler_t)FTL_LoadFromStatic,        (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF | WARM_BOOT_ATTR_RECOVERY)},
    {(WarmBootHandler_t)SsLog_LoadFromStatic,      (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF)},
};
//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
/**
    LUT Manual One Time Initial Function

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void Lut_OneTimeInit(void)
{
    FirmwareConfig_t *pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    InitBootMode_t bootMode = pFwCfg->bootMode;
    bool bTimeout = false;

    Mrvl_WaitUntil((smMediaInitFlag == SYNC_LUT_W_MEDIA_FLAG), 160000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogCommon, cLogError,("LUT Init TO\n"));
        SharedVarsSoc_Dump();
        ASSERT(FALSE);
    }

    #if (XOR_CQ_ENABLE_CPU == TRUE)
    Xor_OneTimeInit();
    SET_INIT_BMP(cInitBmpLutXor);
    #endif

    LutMsg_InitQueue();
    SET_INIT_BMP(cInitBmpLutGlobalVar);
    Debug_Log(cLogFtl ,cLogInfo, ("[LUT ] LutMsg    InitDone\n"));

    FIO_OneTimeInit();
    SET_INIT_BMP(cInitBmpLutFIO);
    Debug_Log(cLogFtl ,cLogDebug, ("[LUT ] FIO       InitDone\n"));

    LutDbg_OneTimeInit();
    SET_INIT_BMP(cInitBmpLutDBG);
    Debug_Log(cLogFtl ,cLogDebug, ("[LUT ] DeBug     InitDone\n"));

    SyIn_OneTimeInit(bootMode);
    SET_INIT_BMP(cInitBmpLutSysInfo);
    Debug_Log(cLogFtl ,cLogInfo, ("[LUT ] SysInfo   InitDone\n"));

    #if (FORCE_UPDATE_RANDOM_SN == TRUE)
    if (bootMode == cInitBootFwUpdated)
    {
        SfDeviceIndex_t deviceId              = cSfDeviceIndex0;
        SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

        gDeviceproperty = (DeviceProperty_t*)(HW_DDR_R8DP_ADDR);
        devProp_Write(deviceId, (uint32_t)gDeviceproperty, sizeof(DeviceProperty_t), pSfDevices);
        D_PRINTF("SN|%s\n", gDeviceproperty->productInfo.serialNumber.serialNumber);
    }
    #endif

    // Set ShutDownType
    if ((bootMode != cInitBootFwUpdated) && (bootMode != cInitBootRecovery))
    {
        if      ((SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_QBT) && (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_SSLOG))
        {
            gShutDownType = cShutDownTypeBoth;
        }
        else if (SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_QBT)
        {
            gShutDownType = cShutDownTypePor;
            SYSINFO->d.FtlData.d.porCnt++;
        }
        else if (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_SSLOG)
        {
            gShutDownType = cShutDownTypeSpor;
            SYSINFO->d.FtlData.d.sporCnt++;
        }
    }
    Debug_Log(cLogFtl ,cLogDebug, ("[LUT ] ShutDownType|%1X\n", gShutDownType));

    if (SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_RECOVERY || SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_RECOVERY)
    {
        Debug_Log(cLogFtl ,cLogDebug, ("[LUT ] Recovery Event|%X.%X\n", SYSINFO->d.FtlData.d.PorQbtTag, SYSINFO->d.FtlData.d.SporPbtTag));
        SYSINFO->d.FtlData.d.PorQbtTag = SYSINFO->d.FtlData.d.SporPbtTag = FALSE;
        smAdminModeRecoveryRebuild = TRUE;
    }

    #if (SMALL_SIZE_TEST == DISABLE)
    if ((gShutDownType != cShutDownTypeFail) &&
        (SYSINFO->d.FtlData.d.SporPbtTag != SI_TAG_NOCLSMART) && (SYSINFO->d.FtlData.d.PorQbtTag != SI_TAG_NOCLSMART))
    {
        SyIn_SyncAdmin();
        smAdminSync = TRUE;
    }
    #endif


    FTL_InitVac();
    LUT_ACK_BUFFER();
    Mrvl_WaitUntil((smBuffInitFlag == SYNC_LUT_W_BUFF_FLAG), 160000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogCommon, cLogError,("BUFFER Init TO\n"));
        ASSERT(FALSE);
    }

    MiniRU_OneTimeInit(bootMode);
    SET_INIT_BMP(cInitBmpLutMiniSru);
    Debug_Log(cLogFtl ,cLogDebug, ("[LUT ] MiniSRu   InitDone\n"));

    #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    Raid_ReqInit();
    Debug_Log(cLogFtl ,cLogDebug, ("[LUT ] RAID      InitDone\n"));
    #endif

#if (CHK_FW_TYPE(FW_NORMAL))
#if (FTL_MSB_ENABLE == TRUE)
    gFtlMsbEnable  = TRUE;
#else
    gFtlMsbEnable  = (gNfInfo.numDie == SI_MAX_PU_PER_RU)? TRUE : FALSE;
#endif
#endif
    gAcrUseMcod     = (gFtlMsbEnable)? TRUE : FALSE;
    FTL_OneTimeInit(bootMode);
    SET_INIT_BMP(cInitBmpLutFTL);
    Debug_Log(cLogFtl ,cLogInfo, ("[LUT ] FTL       InitDone\n"));

#if (ENABLE_GC == TRUE)
    GC_OneTimeInit(bootMode);
    SET_INIT_BMP(cInitBmpLutGc);
    Debug_Log(cLogGc ,cLogDebug,  ("[LUT ] GC        InitDone\n"));

    ACR_OneTimeInit(bootMode);
    SET_INIT_BMP(cInitBmpLutAcr);
    Debug_Log(cLogGc ,cLogDebug,  ("[LUT ] ACR       InitDone\n"));
#endif

    SET_INIT_BMP(cInitBmpLutSRUVac);
    Debug_Log(cLogFtl ,cLogDebug, ("[LUT ] SRU VAC   Init Complete\n"));

    LUT_FTL_BUFFER();

    #if (PLP_SERVICE_TEST && !CHK_FW_TYPE(FW_AGING))
    SsLog_OneTimeInit(bootMode);
    Debug_Log(cLogFtl ,cLogDebug, ("[LUT ] SsLog     InitDone\n"));
    FtlSpor_OneTimeInit();
    Debug_Log(cLogFtl ,cLogInfo, ("[LUT ] Spor      InitDone\n"));

    WarmBoot_OneTimeInit(gLutWarmBootLoad, gLutWarmBootStore, cWarmBootStsTagLut, cLutBackUp_NumberOfTypes, bootMode);


    xorTrkMedia = (XorCQTrkInfo_t)(*((XorCQTrkInfo_t*)smXorTrkMedia));

    Mrvl_WaitUntil((((XorCQTrkInfo_t)(*((XorCQTrkInfo_t*)smXorTrkMedia))).jobCnt[XOR_CQ_POOL_FREE] == xorTrkMedia.rsvd), 160000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogFtl, cLogError,("LUT Init TO\n"));
        ASSERT(FALSE);
    }

    if(bootMode == cInitBootFwUpdated || bootMode == cInitBootRecovery)
    {
        WarmBoot_LoadFromStaticArea(_CPU_FUNC_);
    }
    else if (SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_QBT) // normal shutdown or spor then read
    {
        #if (POR_FTL_RAID_RECOV_DEBUG_TEST)
        Lut_PorRaidRecoveryInitDebug();
        gPorLastLogRebuild = TRUE;
        #endif

        if (FTL_RebuildLastLog()) // rebuild lastLog fail
        {
            DebugDump_Trigger(MAIN_STOP_LASTLOG_REBUILD_ERROR, 0, 0, __FILE__, __LINE__);
        }

        #if (POR_FTL_RAID_RECOV_DEBUG_TEST)
        gPorLastLogRebuild = FALSE;
        #endif
        gPorRebuild = TRUE;

        if (FTL_RebuildStart()) // rebuild ftl tabel fail
        {
            SYSINFO->d.FtlData.d.PorQbtTag = FALSE;
            FTL_InitDramTable();
            SsLogMaster_TriggerSpor(2);
        }

        gPorRebuild = FALSE;
    }
    else if (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_SSLOG)
    {
        SsLogMaster_TriggerSpor(2);
    }

    #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    MEM_SET((void*)smFtlRaidGroup, 0xFF, 6);
    if ( (gShutDownType != cShutDownTypeFail) && ((bootMode != cInitBootFwUpdated) && (bootMode != cInitBootRecovery)) )
    {
        for (uint8_t flushType = MINIRU_STATE_POR; flushType < MINIRU_STATE_MAX; flushType++)
        {
            if(!FTL_CURRENT_HEADER_SLC_NEW(flushType))
            {
                ASSERT(gRaidReqInfo->head[flushType] == NULL);
                Paa_t paa;
                paa.all      = 0;
                paa.b.lun    = DIE_TO_LN(gFtlCurHdr[flushType].die);
                paa.b.ce     = DIE_TO_CE(gFtlCurHdr[flushType].die);
                paa.b.ch     = DIE_TO_CH(gFtlCurHdr[flushType].die);
                paa.b.block  = gFtlCurHdr[flushType].blk;
                while (FTL_ChkBadBlock(paa))
                {
                    Debug_Log(cLogSpor ,cLogInfo, ("[RAID] Get bad die|%x flushType|%d\n", gFtlCurHdr[flushType].die, flushType));
                    FTL_GetFreePage(flushType);
                    paa.b.lun    = DIE_TO_LN(gFtlCurHdr[flushType].die);
                    paa.b.ce     = DIE_TO_CE(gFtlCurHdr[flushType].die);
                    paa.b.ch     = DIE_TO_CH(gFtlCurHdr[flushType].die);
                    paa.b.block  = gFtlCurHdr[flushType].blk;
                    if (gFtlCurHdr[flushType].blk == MINI_MASK) break;
                }
                if (gFtlCurHdr[flushType].blk == MINI_MASK) continue;
                if (gRaidReqInfo->head[flushType] == NULL)
                {
                    Raid_GetRaidGroup(flushType, gFtlCurHdr[flushType].blk, gFtlCurHdr[flushType].page, gFtlCurHdr[flushType].die);
                }
                ASSERT(smFtlRaidGroup[flushType - MINIRU_STATE_POR] == BYTE_MASK);
                ASSERT(gRaidReqInfo->head[flushType] != NULL);

                if (gRaidReqInfo->head[flushType]->reqDoneCnt != 0)
                {
                    smFtlRaidGroup[flushType - MINIRU_STATE_POR] = gRaidReqInfo->head[flushType]->raidGroup;
                    Debug_Log(cLogSpor ,cLogInfo, ("[SPOR] Pool|%x Cnt|%x idx|%x Group|%x\n", flushType, gRaidReqInfo->reqCnt[flushType], (flushType - MINIRU_STATE_POR), smFtlRaidGroup[flushType - MINIRU_STATE_POR]));
                }
            }
        }
        uint32_t param[3] = {0, 2, 0};
        FTL_DumpFuncInfo(&param[0]);

        // MiniRU_DumpList();
    }
    #endif
    #if (!(CHK_FW_TYPE(FW_AGING)))
    SsLogInit_MasterShareSporInfo();
    FtlSpor_InitSporInfoAddr();
    FtlSpor_SporProc();
    SsLogQueue_LastLogFlushCheck();
    #endif

    smLutSsLogRebuildDone = TRUE;

    if (gShutDownType == cShutDownTypeSpor)
    {
        Lut_SporRebuild();
    }
    Spor_OneTimeInit(bootMode);
    //Lut_ProcSporMiniSruCheck();
    Debug_Log(cLogFtl ,cLogInfo, ("[LUT ] SPOR      Init Complete\n"));
    #endif

    #if (MCOD_WRITE_ENABLE == TRUE)
    // Init MCOD Queue [2]
    McodInitOtherCore();
    SET_INIT_BMP(cInitBmpLutMCOD);
    #endif

    #if (NPD_FEATURE_ENABLE)
    Npd_OneTimeInit();
    SET_INIT_BMP(cInitBmpLutNpd);
    #endif


    #if CO_SUPPORT_LOGPAGE_SMART
    LutMsg_Smartinit();
    #endif

    #if (WORKLOADLOG_ENABLE == TRUE)
        WorkLoadLogFlush_OneTimeInit();
    #endif

    MEM_CLR(gLutCqQueue, sizeof(uint16_t) * cLcqTypeCount * NUMBER_OF_HW_IO_CMD);
    MEM_CLR(gLutCqHead , sizeof(uint16_t) * cLcqTypeCount);
    MEM_CLR(gLutCqTail , sizeof(uint16_t) * cLcqTypeCount);
    MEM_CLR(gLutCount  , sizeof(uint16_t) * cLcqTypeCount);

    for(uint32_t index = 0 ; index < NUMBER_OF_HW_IO_CMD ;index++)
    {
        Lut_PushQueue(cLcqTaaIndex, index);
    }

    #if (REBUILD_DEBUG == TRUE)
    FTL_VacCheck();
    #endif
    smLutInitDone  = TRUE;
#if CHK_FW_TYPE(FW_AGING)
    Aging_ReadNorData();
    Aging_OneTimeInit(cInitBootCold);
    ScreeningProp_AgingInit();
    SET_INIT_BMP(cInitBmpLutAging);
#endif
#if (CHK_FW_TYPE(FW_NORMAL))
    gFlushFragAddr = gFtlFragStartAddr;
    gTaaCnt        = TAA_SUBMISSION_QUEUE_PROC_CNT;
    gLutRelCnt     = gLutRelHeadIdx = gLutRelTailIdx = 0;
    // #if (FTL_MSB_ENABLE == TRUE)
    // gFtlMsbEnable  = TRUE;
    // #else
    // gFtlMsbEnable  = (gNfInfo.numDie == SI_MAX_PU_PER_RU)? TRUE : FALSE;
    // #endif
    MEM_CLR(gMediaReqCnt, sizeof(uint16_t)* BE_CPU_NUM);
#endif

    #if (PLP_SERVICE_TEST && !CHK_FW_TYPE(FW_AGING))
    // gLutNormalShutdown = FALSE;
    // gMcodDelCnt  = 0;
    gPlpLutMediaReqCnt = 0;
    #endif

    #if (SUPPORT_READ_ONLY_MODE && !CHK_FW_TYPE(FW_AGING))
    bTimeout = false;
    Mrvl_WaitUntil((CHK_INIT_BMP((CPU_FUNC_BUFF_MAIN), cInitBmpBuffInitDone)), 160000 * 1000, &bTimeout);

    pHostReadOnlyMode = (uint32_t*) smHostReadOnlyAxiAddr;
    pBuffReadOnlyMode = (uint32_t*) smBuffReadOnlyAxiAddr;

    Debug_Log(cLogCommon, cLogInfo, ("[LUT ] RO|%d Host AxiAddr|%x%x RO|%d Buff AxiAddr|%x%x\n", *pHostReadOnlyMode,
        U64_TO_U32_H(smHostReadOnlyAxiAddr), U64_TO_U32_L(smHostReadOnlyAxiAddr), *pBuffReadOnlyMode,
        U64_TO_U32_H(smBuffReadOnlyAxiAddr), U64_TO_U32_L(smBuffReadOnlyAxiAddr)));
    #endif

    #if (DEBUGDUMP_ENABLE == TRUE)
    BOOT_FINISH(_CPU_FUNC_);
    DebugDumpFlush_OneTimeInit();
    #endif

    #if (PLP_SERVICE_TEST && !CHK_FW_TYPE(FW_AGING))
    // CLR PLP NOR information and release plp block in the end of init flow
    SyIn_SyncToBank();
    Lut_GetNewMiniSru();
    Spor_ErasePlpNor(gShutDownType, bootMode);
    Spor_ReleaseOldPlpBlock(bootMode);
    smAdminModeRecoveryRebuild = FALSE;
    #endif
    SET_INIT_BMP(cInitBmpLutDone);

    #if (DEBUGDUMP_ENABLE == TRUE)
    if (smDebugFeature.bootFinishBitMap == ALL_CPU_BOOT_FINISH)
    {
        D_PRINTF("[LUT] smPorPerf|%d \n", (uint32_t)(HalTimer_GetElapsedTimeMsec(smPorPerf)) );
    }
    #endif
    for (uint32_t core = cCoreData0; core < cCoreMaxCnt; core++)
    {
        smNvmeCreateCPU[core] = cCoreService;
    }
}

//-----------------------------------------------------------------------------
/**
    LPFTL - Create task.\n

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void Lut_StartTask(void)
{
    Debug_Log(cLogFtl ,cLogInfo,("[LUT ] StartTask\n"));
    MEM_COPY((void*)&gNfInfo, (void*)FirmwareConfig_GetNfinfoPtr(), sizeof(NfInfo_t));
    Lut_OneTimeInit();
    {
        TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();
        uint32_t timer;
        do
        {
            timer = HalTimer_GetElapsedTimeMsec(lastTick);
            if (timer > 10000)
            {
                D_PRINTF(" timeout!!,timer:%X\n",timer);
                Debug_Log(cLogFtl, cLogInfo, ("[FTL] Addr Timeout!! Timer:%X Frag|%2X.%8X Root|%8X \n", timer,
                U64_TO_U32_H(smDramC0FtlFragTblAddr), U64_TO_U32_L(smDramC0FtlFragTblAddr),
                smDramC0FtlRootTblAddr));
                break;
            }

            if ((smDramC0FtlFragTblAddr != 0) && (smDramC0FtlRootTblAddr != 0))
            {
                Debug_Log(cLogFtl, cLogInfo, ("[FTL] Addr Get TableAddr Timer:%5d ms Frag|%2X.%8X Root|%8X\n", timer,
                    U64_TO_U32_H(smDramC0FtlFragTblAddr), U64_TO_U32_L(smDramC0FtlFragTblAddr),
                    smDramC0FtlRootTblAddr));
                break;
            }
        }
        while (TRUE);
    }
    gIdleCount = 0;
    gIdleFlag = TRUE;
    Lut_ServiceLoop();
}
// #if CHK_FW_TYPE(FW_NORMAL)
// ATTR_ALWAYS_INLINE void FMSG_PushPool(tFMSG_CMD_STATUS cmdStatus, LutMsg_t* pMsg)
// {
//     if      (cmdStatus == FMSG_CMD_POSTPONE) LutMsg_PushTail(FMSG_POOL_WAIT_PROC, pMsg);
//     else if (cmdStatus == FMSG_CMD_HALT)     LutMsg_PushHead(FMSG_POOL_WAIT_PROC, pMsg);
// }

static inline uint8_t Lut_ProcWaitBeReq(uint16_t waitPool)
{
    void* pEntry;
    FioReq_t* pReq =  gFioReqInfo->head[waitPool];
    uint8_t   localQID;

    localQID = cLutB0_SqIoCmd + waitPool - FIO_REQ_POOL_WAIT_BE0_IPC;


    //if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[localQID], sizeof(MsgReqSq_t))) != NULL)
    if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[localQID], sizeof(MsgReqSq_t))) != NULL)
    {
        MsgReqSq_t msgSq;
        uint32_t   dataSize = sizeof(FioReqHeader_t) + sizeof(FioReqSq_t);
        pReq = FIO_PopReqHead(waitPool);
        // MEM_COPY((uint8_t*)(&(msgSq.reqHdr)), (uint8_t*)(&(pReq->hdr)), dataSize);
        // MEM_COPY((uint8_t*)pEntry, (uint8_t*)&msgSq, sizeof(MsgReqSq_t));
        MEM_COPY((void*)pEntry, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));
        //HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[localQID], sizeof(MsgReqSq_t));
        HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[localQID], sizeof(MsgReqSq_t));

    }
    else
    {
        return FALSE;
    }

    return TRUE;
}
#if (NPD_FEATURE_ENABLE)
static inline uint8_t Lut_ProcNpdWaitBeReq(uint16_t waitPool)
{
    void* pEntry;
    FioReq_t* pReq =  gFioReqInfo->head[waitPool];
    uint8_t   localQID;

    localQID = cLutB0_SqNpdCmd + waitPool - FIO_REQ_POOL_WAIT_NPD_BE0_IPC;

    if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[localQID], sizeof(MsgReqSq_t))) != NULL)
    {
        MsgReqSq_t msgSq;
        uint32_t   dataSize = sizeof(FioReqHeader_t) + sizeof(FioReqSq_t);
        pReq = FIO_PopReqHead(waitPool);
        MEM_COPY((void*)pEntry, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));
        HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[localQID], sizeof(MsgReqSq_t));

        // Release NPD Req
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);

    }
    else
    {
        return FALSE;
    }

    return TRUE;
}
#endif
 inline void Lut_ProcMediaReq(void)
{
    uint8_t     waitPool;
    BEGIN_LUT_PERF_COUNTER();


    //TODO:  need optimize
    if (gFioReqInfo->reqWaitBmap)
    {
        for (waitPool = FIO_REQ_POOL_WAIT_BE0_IPC; waitPool < FIO_REQ_POOL_HALT; waitPool++)
        {
            uint16_t cnt = 0;

            while (gFioReqInfo->reqCnt[waitPool])
            {
                if (Lut_ProcWaitBeReq(waitPool))
                {
                    //gMediaReqCnt[(waitPool - FIO_REQ_POOL_WAIT_BE0_IPC)]++;
                    cnt++;
                }
                else
                {
                    break;
                }
            }
            gMediaReqCnt[(waitPool - FIO_REQ_POOL_WAIT_BE0_IPC)]+=cnt;
        }
        #if (NPD_FEATURE_ENABLE)
        for (waitPool = FIO_REQ_POOL_WAIT_NPD_BE0_IPC; waitPool < FIO_REQ_POOL_COUNT; waitPool++)
        {
            while (gFioReqInfo->reqCnt[waitPool])
            {
                if (!Lut_ProcNpdWaitBeReq(waitPool))  break;
            }
        }
        #endif
    }


    STAGE_LUT_PERF_COUNTER(cLc_ProcMediaReq);
}

inline void Lut_ProcMediaDone(void)
{
    MsgReqCq_t* pMsg;
    FioReq_t*   pReq;
    uint8_t     localQID, NpdQID;

    BEGIN_LUT_PERF_COUNTER();

    //if(gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_DONE])

    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        uint32_t originalCnt = gMediaReqCnt[idx];
        uint16_t cnt = 0;
        if (originalCnt && gIdleFlag) gIdleFlag = FALSE;
        while (originalCnt--)
        {
            localQID = cB02Lut_CqReqDone + idx;

            //pMsg = (MsgReqCq_t*)HalIpcc_PopConsumerQueueEntry(gLutIpccCqMgr[localQID], sizeof(MsgReqCq_t));
            //if (pMsg != NULL)
            if((pMsg = (MsgReqCq_t*)HALIPCC_POP_CQ_ENTRY(gLutIpccCqMgr[localQID], sizeof(MsgReqCq_t))) != NULL)
            {
                pReq = &gFioReqBuf[pMsg->reqHdr.rid];

                #if (POR_FTL_RAID_RECOV_DEBUG_TEST)
                if ((SYSINFO->d.FtlData.d.porCnt + SYSINFO->d.FtlData.d.sporCnt) < 100)
                {
                    pMsg->reqHdr.status = Lut_PorRaidRecoveryCompareDebug(pReq);
                }

                #endif

                if (pMsg->reqHdr.status)
                {
                    #if (MEDIA_BYPASS_ASSERT == TRUE)
                    if (pMsg->reqHdr.status & FIO_S_ASSERT_ERR)
                    {
                        // Record TraceLog
                        TraceLogRecord_MediaUnexpectedError(&pReq->reqHdr, (sizeof(FioReq_t) - 2 * sizeof(uint32_t)));

                        // Enter admin mode
                        DebugDump_Trigger(MAIN_STOP_MEDIA_UNEXPECTED_ERROR, 0, 0, __FILE__, __LINE__);
                    }
                    #endif

                    gLutReqErrorFT[pReq->sq.css](pReq);
                }
                else
                {
                    gLutReqDoneFT[pReq->sq.css](pReq);
                }
                cnt++;
                //gMediaReqCnt[idx]--;

                //HalIpcc_UpdateConsumerQueueRdPtr(gLutIpccCqMgr[localQID], sizeof(MsgReqCq_t));
                HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[localQID], sizeof(MsgReqCq_t));
            }
            else
            {
                break;
            }
        }
        gMediaReqCnt[idx] -= cnt;

        #if (NPD_FEATURE_ENABLE)
        NpdQID = cB02Lut_CqNpdCmd + idx;
        if ((pMsg = (MsgReqCq_t *)HALIPCC_POP_CQ_ENTRY(gLutIpccCqMgr[NpdQID], sizeof(MsgReqCq_t))) != NULL)
        {
            Npd_LutReqDone(pMsg);

            HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[NpdQID], sizeof(MsgReqCq_t));
        }
        #endif
    }

    STAGE_LUT_PERF_COUNTER(cLc_ProcMediaDone);
}

//-----------------------------------------------------------------------------
/**
    Host write send CQ.
**/
//-----------------------------------------------------------------------------

ATTR_ALWAYS_INLINE void Lut_SendCQ(MsgUpdtL2P_t *pWrMsg)
{
    uint32_t* pEntry;

    if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutHp_SqIoCmd], sizeof(uint32_t))) != NULL)
    {
        // if(pWrMsg->xferEntry.opCode !=cLutOpWrite) D_PRINTF("[LUT] %d|%d\n", pWrMsg->xferEntry.opCode, pWrMsg->xferEntry.hostCmdId);
        FtlWriteEntry_t data;
        data.dw0 = pWrMsg->xferEntry.data.dw0;
        if (data.opCode == cLutOpUpdtMSB)
            *pEntry = (((uint16_t)cLutOpWrite) << 16) | ((uint16_t)data.hostCmdId);
        else
            *pEntry = (((uint16_t)data.opCode) << 16) | ((uint16_t)data.hostCmdId);

        HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutHp_SqIoCmd], sizeof(uint32_t));
        LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t *)pWrMsg);
        SET_MSG_STEP(pWrMsg, FMSG_STEP_FREE);
    }
    else
    {
        LutMsg_PushTail(FMSG_POOL_WAIT_SEND_CQ, (LutMsg_t*)pWrMsg);
        SET_MSG_STEP(pWrMsg, FMSG_STEP_SEND_CQ);
    }
}

//-----------------------------------------------------------------------------
/**
    Process Command Msg
**/
//-----------------------------------------------------------------------------
static inline void Lut_ProcFEMsg(void)
{
    LutMsg_t*  pLutMsg = NULL;
    tFMSG_CMD_STATUS cmdStatus;
    cmdStatus = FMSG_CMD_POSTPONE;
    uint32_t cnt;
    uint32_t freeTableCnt = 0, logCnt, eraseCnt, decCnt = 0, CmdCnt = 0;
    uint32_t count = pServiceCnt;

    BEGIN_LUT_PERF_COUNTER();

    cnt = gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_SEND_CQ];
    while (cnt)
    {
        // Lut_SendCQ(pWrMsg);
        uint32_t* pEntry;
        if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutHp_SqIoCmd], sizeof(uint32_t))) != NULL)
        {
            MsgUpdtL2P_t* pMsg  = (MsgUpdtL2P_t*)LutMsg_PopHead(FMSG_POOL_WAIT_SEND_CQ);
            FtlWriteEntry_t data;
            data.dw0 = pMsg->xferEntry.data.dw0;

            *pEntry = (((uint16_t)data.opCode) << 16) | ((uint16_t)data.hostCmdId);

            //HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutHp_SqIoCmd], sizeof(uint32_t));
            LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t *)pMsg);
            SET_MSG_STEP(pMsg, FMSG_STEP_FREE);
            cnt--;
            CmdCnt++;
        }
        else break;
    }

    if (CmdCnt)
    {
       HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutHp_SqIoCmd], (sizeof(uint32_t) * CmdCnt));
       CmdCnt = 0;
    }
    #if (TRIM_UNALIGN_ENABLE == TRUE)
    cnt = gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_IPCC_DATA];//Lut 2 Data
    while (cnt)
    {
        MsgUpdtL2P_t* pMsg  = (MsgUpdtL2P_t*)gLutMsgInfo.head[FMSG_POOL_WAIT_IPCC_DATA];
        IPCCLut2Da_t* pEntry;
        uint32_t qid = cLutDa0_SqIoCmd + (pMsg->trimmsgidx & 1);//by buffer msgidx
        if((pEntry = (IPCCLut2Da_t*)HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[qid], sizeof(IPCCLut2Da_t))) != NULL)
        {
            pEntry->dw[0] = MAKE_TRIM_MCOD_DELETE_DW0(pMsg->trimmsgidx, pMsg->xferEntry.data.hostCmdId);
            pEntry->dw[1] = pMsg->xferEntry.laa;
            HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[qid], sizeof(IPCCLut2Da_t));
            Debug_Log(cLogTrim, cLogDebug, ("[TRIM_L] CID|%3d M.T|%3d LAA|%X Send to Data[%d]...\n", pMsg->xferEntry.data.hostCmdId, pMsg->trimmsgidx, pMsg->xferEntry.laa, qid - cLutDa0_SqIoCmd));
            LutMsg_PopHead(FMSG_POOL_WAIT_IPCC_DATA);
            if (pMsg->trimdone)//UA the last one
            {
                pMsg->xferEntry.data.opCode = cLutOpTrimUnalign;
                LutMsg_PushTail(FMSG_POOL_WAIT_PROC, (LutMsg_t *)pMsg);
            }
            else
            {
                LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t *)pMsg);
            }
            cnt--;
        }
        else
        {
            break;
        }
    }
    #endif

    cnt = gLutRelCnt;
    while(cnt)
    {
    #if(FRC_ENABLE == TRUE)
        IPCCLut2Da_t* pEntry0;
        IPCCLut2Da_t* pEntry1;
        if((HalIpcc_PeekProducerQueueEntry(gLutIpccSqMgr[cLutDa0_SqIoCmd], sizeof(IPCCLut2Da_t)) == TRUE) && (HalIpcc_PeekProducerQueueEntry(gLutIpccSqMgr[cLutDa1_SqIoCmd], sizeof(IPCCLut2Da_t)) == TRUE))
        {
            pEntry0 = (IPCCLut2Da_t*)HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutDa0_SqIoCmd], sizeof(IPCCLut2Da_t));
            pEntry1 = (IPCCLut2Da_t*)HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutDa1_SqIoCmd], sizeof(IPCCLut2Da_t));

            pEntry0->dw[0] = pEntry1->dw[0] = MAKE_RELEASE_SRU_DW0(Lut_PopRel(), SRU_PU_ID);
            cnt--;
            CmdCnt++;
        }
        else break;
    #else
        uint32_t* pEntry;
        if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
        {
            *pEntry = Lut_PopRel();
            ?????
            // need to check
            //HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t));
            cnt--;
            CmdCnt++;
        }
        else break;
    #endif
    }

    if (CmdCnt)
    {

        #if(FRC_ENABLE == TRUE)
        uint32_t size = sizeof(IPCCLut2Da_t) * CmdCnt;
        HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutDa0_SqIoCmd], size);
        HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutDa1_SqIoCmd], size);
        #else
        uint32_t size = sizeof(uint32_t) * CmdCnt;
        HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutBuffer_SqIoCmd], size);
        #endif
        CmdCnt = 0;
    }

    cnt = gLutCount[cLcqUaTrim];
    while(cnt)
    {
        uint32_t* pEntry;
        if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
        {
            *pEntry = Lut_PopQueue(cLcqUaTrim);
            Debug_Log(cLogTrim, cLogDebug, ("[TRIM_L] UA CID|%3d align done send to Buff...\n", (*pEntry) >> 8));
            cnt--;
            CmdCnt++;
        }
        else break;
    }

    cnt = gLutCount[cLcqMCNext];
    while(cnt)
    {
        uint32_t* pEntry;
        if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
        {
            *pEntry = Lut_PopQueue(cLcqMCNext);
            //HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t));
            cnt--;
            CmdCnt++;
        }
        else break;
    }

    if (CmdCnt)
    {
        uint32_t size = sizeof(uint32_t) * CmdCnt;

        HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutBuffer_SqIoCmd], (sizeof(uint32_t) * CmdCnt));
        CmdCnt = 0;
    }

    cnt = MIN(count ,gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_PROC]);
    while (cnt--)
    {
        MsgRW_t* pMsg;

        pMsg = (MsgRW_t*)LutMsg_PopHead(FMSG_POOL_WAIT_PROC);
        ASSERT(pMsg != NULL);
        cmdStatus = gLutProcMsgFuncTable[pMsg->xferEntry.opCode].fptr((LutMsg_t*)pMsg);
        if (cmdStatus)
        {
            FMSG_PushPool(cmdStatus, (LutMsg_t*)pMsg);
            SET_MSG_STEP(pMsg, FMSG_STEP_WAIT_PROC);
            break;
        }
    }

    cnt = gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_MSB_UPDATE];//MIN(count, gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_MSB_UPDATE]);
    while (cnt--)
    {
        if ((gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt > 2) && (MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE) >= 1))
        {
            MsgUpdtMSB_t *pMsg = (MsgUpdtMSB_t *)LutMsg_PopHead(FMSG_POOL_WAIT_MSB_UPDATE);
            FTL_UpdateMsbVac(pMsg);
        }
        else
        {
            break;
        }
    }

    STAGE_LUT_PERF_COUNTER(cLc_ProcFEMsg);
}

#if (ENABLE_GC == TRUE)
#if (MCOD_WRITE_ENABLE == TRUE)
//-----------------------------------------------------------------------------
/**
    @ brief Host command Mcod pending fiber
            Check Mcod operation status.

    @param[in]  None

    @return None
**/
//-----------------------------------------------------------------------------
void Lut_McodPendingFiber(void)
{
    McodCqEntry_t*      pEntry                      = NULL;
    McodCqEntry_t       entry;
    HalFwAvailBufAddr_t mcodAvailInfo               = {0};
    McodCmdType_t       opMode                      = cMcodCmdTypeEnd;
    McodGcInfo_t        gcInfo                      = {0};
    GcL2pMsg_t*         pGcMsg                      = NULL;
    uint32_t            byteCount   = 0, entryCount = 0, cnt = 0, index = 0, cmdId = 0;
    bool                msbEnable   = gFtlMsbEnable, emergency = gGcActInfo.emergency;

    BEGIN_LUT_PERF_COUNTER();

    byteCount  = HalMcod_PopCqEntries(gMcodCqMgr, MAX_MCOD_REQ_NUM * sizeof(McodCqEntry_t) * cMcodCmdTypeEnd, &mcodAvailInfo);
    // byteCount  = HalMcod_PopCqEntries(gMcodCqMgr, LUT_MCOD_MAX_BYTE_COUNT_ONE_SHOT, &mcodAvailInfo);
    entryCount = byteCount / sizeof(McodCqEntry_t);

    while (entryCount > 0)
    {
        pEntry = (McodCqEntry_t*)mcodAvailInfo.pBufAddr0;
        // opMode = pEntry->insertStatus.CMD;
        gcInfo = ACR_GetMcodInfo();

        if (gMcodRPtr == 0) index = MAX_MCOD_REQ_LUT_CNT - 1;
        else                index = gMcodRPtr            - 1;

        gMcodGcInfo[index].all = WORD_MASK;

        // if (gcInfo.b.opMode != opMode)
        // {
        //     Debug_Log(cLogHost, cLogError, ("Mcod operation status. SQ[2] cmdId = %d, opMode = %d, opModeFromLut = %d, sq_hwWptr = %d, cq_hwRdptr = %d ,gMcodReqLutWptr = %d, gMcodReqLutRptr = %d\n", cmdId,  opMode, gcInfo.b.opMode, gMcodSqMgr->queueMgr.sq.hwWrPtr, gMcodCqMgr->queueMgr.cq.hwRdPtr, gMcodWPtr, gMcodRPtr));
        //     Debug_DumpMemU32((uint32_t)pEntry, sizeof(McodCqEntry_t));
        //     Debug_DumpMemU32((uint32_t)gMcodGcInfo, sizeof(McodGcInfo_t) * MAX_MCOD_FW_CMD_ID);
        //     ASSERT(FALSE);
        // }

        opMode = gcInfo.b.opMode;

        switch (opMode)
        {
            case cMcodCmdInsert:
            {
                // entry  = *pEntry;

                MEM_COPY(&entry.dw[0], &pEntry->dw[0], sizeof(uint32_t) * 3);

                cmdId  = ((entry.insertStatus.CORE_ID << 8) | entry.insertStatus.CMD_ID);
                cmdId -= (MAX_MCOD_HOST_CNT);

                pGcMsg = GC_GET_L2P_MSG(cmdId);

                if (entry.insertStatus.STATUS != 0)
                {
                    Debug_Log(cLogHost, cLogError, ("Mcod Insert status error = %X cmdIdx|%d mcodIdx|%d\n", pEntry->insertStatus.STATUS, cmdId, gcInfo.b.mcodIdx));
                    ASSERT(0);
                }
                else
                {
                    if (entry.insertStatus.LBA_ROD)
                    {
                        pGcMsg->checkAuBmp  |= BIT(gcInfo.b.servAu);
                        gMcodCmdInfo[gcInfo.b.mcodIdx] = entry.insertStatus.SEQ_NUM;
                    }
                    else if ((entry.insertStatus.LBA_WOD) && (emergency == FALSE))    //Decrease dummy vac
                    {
                        FTL_DecreaseVac(pGcMsg->destRu, 1, FTL_VAC_TYPE_IPC_MCOD_WOD);
                    }
                    else
                    {
                        pGcMsg->updAuBmp    |= BIT(gcInfo.b.servAu);
                    }

                    gMcodCmdMap[gcInfo.b.mcodIdx]  = entry.insertStatus.IN_SLOT;
                    pGcMsg->mcodDoneCnt++;
                    Debug_Log(cLogHost, cLogDebug, ("Mcod insert status, cmdId = %d, mcodIdx=%d, row = %d, col = %d\n", cmdId, gcInfo.b.rid, gMcodGcInfo[gcInfo.b.rid].b.row, gMcodGcInfo[gcInfo.b.rid].b.col));
                }
                break;
            }
            case cMcodCmdCheck:
            {
                // entry  = *pEntry;
                MEM_COPY(&entry.dw[0], &pEntry->dw[0], sizeof(uint32_t) * 2);
                cmdId  = ((entry.insertStatus.CORE_ID << 8) | entry.insertStatus.CMD_ID);
                cmdId -= (MAX_MCOD_HOST_CNT);

                pGcMsg = GC_GET_L2P_MSG(cmdId);

                if (entry.checkStatus.STATUS)
                {
                    Debug_Log(cLogHost, cLogError, ("Mcod Check status error = %X cmdIdx|%d\n", pEntry->insertStatus.STATUS, cmdId));
                    #if (DEBUGDUMP_ENABLE == TRUE)
                        DebugDump_Trigger(MAIN_STOP_MEMORYERROR, 0, 0, __FILE__, __LINE__);
                    #endif
                    ASSERT(0);
                }
                else
                {
                    if (entry.checkStatus.LBA_ROD)
                    {
                        pGcMsg->checkAuBmp |= BIT(gcInfo.b.servAu);
                    }
                    else
                    {
                        pGcMsg->updAuBmp   |= BIT(gcInfo.b.servAu);
                    }
                }
                pGcMsg->mcodDoneCnt++;
                #if 0//(GC_DEBUG_MSG == TRUE)
                Debug_Log(cLogHost, cLogInfo, ("Mcod Check Done\n"));
                #endif
                break;
            }
            case cMcodCmdDelete:
            {
                // entry  = *pEntry;
                MEM_COPY(&entry.dw[0], &pEntry->dw[0], sizeof(uint32_t));
                // cmdId  = ((entry.insertStatus.CORE_ID << 8) | entry.insertStatus.CMD_ID);
                // cmdId -= (MAX_MCOD_HOST_CNT);

                // pGcMsg = GC_GET_L2P_MSG(cmdId);

                if (entry.delOrUpdateStatus.STATUS)
                {
                    Debug_Log(cLogHost, cLogError, ("Mcod Delete status error = %X cmdIdx|%d\n", pEntry->delOrUpdateStatus.STATUS, cmdId));
                    Debug_Log(cLogHost, cLogInfo, ("Mcod del status, cmdId = %d, mcodIdx|%d, row = %d, col = %d\n", cmdId, gcInfo.b.mcodIdx, MCOD_INFO2ROW(gMcodCmdMap[cmdId]) , MCOD_INFO2COL(gMcodCmdMap[cmdId])));
                    ASSERT(0);
                }
                // else
                // {
                //     pGcMsg->mcodDoneCnt++;
                //     pGcMsg->mcodDelCnt++;

                //     ACR_FreeMcodId(gcInfo.b.mcodIdx);

                //     gMcodCmdInfo[gcInfo.b.mcodIdx]      = DWORD_MASK;
                //     gMcodCmdMap[gcInfo.b.mcodIdx]       = WORD_MASK;
                // }
                break;
            }
            case cMcodCmdTrimInsert:
            {
                ASSERT(0);
                break;
            }
            default:
            {
                ASSERT(0);
                break;
            }
        }

        Debug_Log(cLogHost, cLogDebug, ("Mcod operation status. cmdId = %d, opMode = %d\n", cmdId, opMode));

        mcodAvailInfo.bufLen0 -= sizeof(McodCqEntry_t);
        if (mcodAvailInfo.bufLen0 == 0)
        {
            mcodAvailInfo.pBufAddr0 = mcodAvailInfo.pBufAddr1;
        }
        else
        {
            mcodAvailInfo.pBufAddr0 += sizeof(McodCqEntry_t) / 4;
        }

        entryCount--;

        cnt++;
    }

    gMcodCnt -= cnt;

    if (byteCount > 0)
    {
        HalMcod_UpdateCqRdPtr(gMcodCqMgr, byteCount);
    }

    STAGE_LUT_PERF_COUNTER(cLc_McodPendingFiber);
}
#endif

static inline void Lut_ProcGc(void)
{

    //Gc l2p update request from buffer
    BEGIN_LUT_PERF_COUNTER();
    GC_ProcUpdReq();
    STAGE_LUT_PERF_COUNTER(cLc_ProcGc);

    //Insert Mcod & Update l2p
    BEGIN_LUT_PERF_COUNTER();
    ACR_ProcUpdateReq();
    STAGE_LUT_PERF_COUNTER(cLc_ProcAcr);

    #if (GC_PERF_MONITOR)
    if (gCurrAcrServiceCnt >= (3 * (gNfInfo.numDie - 1) * gNfInfo.numWl)) //every 3 blk
    {
        GC_DumpInfo(GC_DUMP_PERF, 0, 0, GC_DUMP_LEVEL_PARTIAL);
        DUMP_LUT_PERF_COUNTER();
        gCurrAcrServiceCnt = 0;
    }
    #endif
}
#endif

#if (NPD_FEATURE_ENABLE)
static inline void Lut_ProcNpd(void)
{
    //if (LutMsg_FastPeek(FMSG_POOL_WAIT_NPD))
    if (gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_NPD])
    {
        Npd_LutProcNpdReq();
    }

    #if (NPD_FEATURE_PATROL_READ_ENABLE)
    if ((gLutNpdInfo.lutPrInfo.msgDone) && (gLutNpdInfo.lutPrInfo.currBlk != gLutNpdInfo.lutPrInfo.targetBlk) && (gLutMsgInfo.msgCnt[FMSG_POOL_FREE]))
    {
        Npd_LutCreatePrMsg();
    }
    #endif

    #if (NPD_FEATURE_REFRESH_CRITERIA_ENABLE)
    if (gLutNpdInfo.lutRfInfo.rfCnt && gLutMsgInfo.msgCnt[FMSG_POOL_FREE] && gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
    {
        Npd_LutCreateRfMsg();
    }
    #endif
}
#endif

#if (XOR_CQ_ENABLE_CPU == TRUE)
void Lut_ProcMemSet( uint64_t addr, uint64_t  size, uint32_t pattern)
{
    // uint64_t maxLen = 1023*MBYTE;
    uint64_t maxLen = 256 * KBYTE;

    while(size)
    {
        uint64_t len = MIN(size,maxLen);

        if (XOR_CQ_FREE_FASTPEEK() && HalXor_GetAvailableQueueEntry(pXorQueueMgr))
        {
            Error_t error = HalXor_ProcReq(cXorPatternFillCmd, 0, 0, addr, len, 1, pattern, 0, 0, 0, cXorLinearAddressMode, 0, Lut_ProcXorCb);

            if (error == cEcNoError)
            {
                addr += len;
                size-=len;
            }
        }

        HalXor_UpdateJobStatus(pXorQueueMgr);
    }
}

void Lut_ProcMemCopy(uint64_t srcAddr, uint64_t dstAddr, uint32_t size)
{
    uint64_t maxLen = 1023 * MBYTE;

    while(size)
    {
        uint64_t len = MIN(size, maxLen);

        if (XOR_CQ_FREE_FASTPEEK() && HalXor_GetAvailableQueueEntry(pXorQueueMgr))
        {
            Error_t error = HalXor_ProcReq(cXorCopyCmd, (U64)srcAddr, 0, (U64)dstAddr, (U32)size, 1, 0, 0, 0, 0, cXorLinearAddressMode, 0, Lut_ProcXorCb);

            if (error == cEcNoError)
            {
                size -= len;
            }
        }

        HalXor_UpdateJobStatus(pXorQueueMgr);
    }
}

void Lut_ProcXorCb(void* argv)
{
    Error_t         error   = cEcNoError;
    XorCQJobInfo_t *pXorJob = argv;

    switch(pXorJob->jobParam.cmdType)
    {
        case cXorSearchCmd:
        {
            XorSearchResult_t   searchResult;
            uint8_t             matchCnt, index;
            error = HalXor_GetSearchCmdResult(pXorQueueMgr, pXorJob->jobParam.cmdID, &searchResult);
            if (error == cEcNoError)
            {
                matchCnt = (uint8_t)searchResult.patternSearchMatchCount;
                matchCnt = (matchCnt > 16) ? 16 : matchCnt;
                Debug_Log(cLogCommon, cLogInfo,("Search count is %d!\n", matchCnt));

                for (index = 0; index < matchCnt; index++)
                {
                    Debug_Log(cLogCommon, cLogInfo,("Addr[%d] = 0x%X\n", index, searchResult.patternMatchAddress[index]));
                }
            }
            break;
        }
        case cXorCopyCmd:
        {
            if (pXorJob->jobParam.error == cEcError)
            {
                Debug_Log(cLogFtl, cLogInfo, ("[LUT ] Xor Error handle pass OP|%d Src1|%2x%x Src2|%2x%x Dest|%2x%x size|%x Pattern|%x\n",
                      pXorJob->jobParam.cmdType,
                      pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL,
                      pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                      pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                      pXorJob->jobParam.byteCount, pXorJob->jobParam.pattern));
            }
            break;
        }
        case cXorCompareCmd:
        {
            if (pXorJob->jobParam.error == cEcMisCompare)
            {
                Debug_Log(cLogFtl, cLogInfo, ("[LUT ] Xor Compare result is miscompare Src1|%2x%x Src2|%2x%x Dest|%2x%x size|%x\n",
                      pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL,
                      pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                      pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                      pXorJob->jobParam.byteCount));
            }
            else if (pXorJob->jobParam.error == cEcError)
            {
                Debug_Log(cLogFtl, cLogInfo, ("[LUT ] Xor Error handle pass OP|%d Src1|%2x%x Src2|%2x%x Dest|%2x%x size|%x Pattern|%x\n",
                      pXorJob->jobParam.cmdType,
                      pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL,
                      pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                      pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                      pXorJob->jobParam.byteCount, pXorJob->jobParam.pattern));
            }
            break;
        }
        case cXorGeneralCmd:
        {
            //Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT ] Xor general Done\n"));
            break;
        }
        case cXorBitCountCmd:
        {
            if (pXorJob->jobParam.callBackArg[0] == INVALID_XOR_COUNT_NUM)
            {
                Debug_Log(cLogFtl, cLogInfo, ("[LUT ] Xor bit count Command fail\n"));
            }
            Debug_Log(cLogFtl, cLogInfo, ("[LUT ] Xor bit count Command result is %d\n", pXorJob->jobParam.callBackArg[0]));
            break;
        }
        case cXorPatternFillCmd:
        {
            if (pXorJob->jobParam.error == cEcError)
            {
                Debug_Log(cLogFtl, cLogInfo, ("[LUT ] Xor Error handle pass OP|%d Src1|%2x%x Src2|%2x%x Dest|%2x%x size|%x Pattern|%x\n",
                      pXorJob->jobParam.cmdType,
                      pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL,
                      pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                      pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                      pXorJob->jobParam.byteCount, pXorJob->jobParam.pattern));
            }
            break;
        }
        case cXorMemSelfChkCmd:
        {
            break;
        }
        default:
        {
            ASSERT(0);
        }
    }
}
#endif

//-----------------------------------------------------------------------------
/**
    Check all media job done
**/
//-----------------------------------------------------------------------------

bool Lut_CheckMediaDone(void)
{
    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        if(gMediaReqCnt[idx]!=0)
        {
            return FALSE;
        }
    }
    return TRUE;
}


#if (PLP_SERVICE_TEST && !CHK_FW_TYPE(FW_AGING))
//-----------------------------------------------------------------------------
/**
    Process saving RAID info at SPOR
**/
//-----------------------------------------------------------------------------
#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
static inline void Lut_SaveRaidInfo(void)
{
    // ASSERT(gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_PLP] <= 1);

    uint8_t idx, raidIdx, jobCnt, pool, cnt, raidCntTlc;
    RaidReq_t* pRaidReq;
    for(idx=0; idx<RAID_MAX_REQ_NUM; idx++)
    {
        //ASSERT((idx + RAID_REQ_NUM_TLC)<49);//45
        SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].wlIdx      = gRaidReqBuf[idx].wlIdx;
        SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].sRuIdx     = gRaidReqBuf[idx].sRuIdx;
        SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].raidGroup  = gRaidReqBuf[idx].raidGroup;
        SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].reqDoneCnt = gRaidReqBuf[idx].reqDoneCnt;
        if(gRaidReqBuf[idx].next != NULL)
        {
            SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].nextIdx    = gRaidReqBuf[idx].next->raidGroup;
        }
        else
        {
            SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].nextIdx = MASK(6); // nextIdx have 6 bit
        }

    }

    for(pool=0; pool<RAID_REQ_POOL_COUNT; pool++)
    {
        jobCnt = gRaidReqInfo->reqCnt[pool];
        pRaidReq = gRaidReqInfo->head[pool];
        cnt = 0;
        Debug_Log(cLogSpor, cLogDebug,("[LUT ] pool[%02x] reqCnt|%x\n", pool, jobCnt));
        while(jobCnt--)
        {
            raidIdx = pRaidReq->raidGroup;
            Debug_Log(cLogSpor, cLogDebug,("[LUT ] raidIdx[%02x] Cnt|%x\n", raidIdx, cnt));
            SYSINFO->d.MiscData.d.raidInfo[raidIdx].pool    = pool;
            SYSINFO->d.MiscData.d.raidInfo[raidIdx].poolIdx = cnt++;
            pRaidReq = pRaidReq->next;
        }
        ASSERT(pRaidReq==NULL);
    }

    // debug log
    for(idx=0; idx<RAID_MAX_REQ_NUM; idx++)
    {
        Debug_Log(cLogSpor, cLogDebug,("[LUT ] idx[%02x] wl|%04x sRu|%04x Group|%02x DCnt|%02x Next|%02x Pool|%02x poolIdx|%02x\n",
            idx,
            SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].wlIdx,       SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].sRuIdx,
            SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].raidGroup,   SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].reqDoneCnt,
            SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].nextIdx,     SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].pool,
            SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].poolIdx));

        Debug_Log(cLogSpor, cLogDebug,("[LUT ] idx[%02x] wl|%04x sRu|%04x Group|%02x DCnt|%02x Next|%02x\n",
            idx,
            gRaidReqBuf[idx].wlIdx,     gRaidReqBuf[idx].sRuIdx,
            gRaidReqBuf[idx].raidGroup, gRaidReqBuf[idx].reqDoneCnt,
            gRaidReqBuf[idx].next == NULL ? RAID_GROUP_MASK : gRaidReqBuf[idx].next->raidGroup));
    }
}
#endif
//-----------------------------------------------------------------------------
/**
    Send Plp Marker IPCC to HOST
**/
//-----------------------------------------------------------------------------

void Lut_SendPlpMarker(uint8_t markerID)
{
    if (gLutPlpEvent)
    {
        bool  success = FALSE;
        void* pEntry;
        do
        {
            if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutHp_SqPlpMrk], sizeof(PlpMarkerInfo_t))) != NULL)
            {
                ((PlpMarkerInfo_t*)pEntry)->id        = markerID;
                ((PlpMarkerInfo_t*)pEntry)->timeDelta = (uint64_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss);
                HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutHp_SqPlpMrk], sizeof(PlpMarkerInfo_t));
                Debug_Log(cLogSpor, cLogDebug, ("[MRK ] Send marker|%d time|%d\n", ((PlpMarkerInfo_t*)pEntry)->id, ((PlpMarkerInfo_t*)pEntry)->timeDelta));
                success = TRUE;
            }
        } while(!success);
    }
}
//-----------------------------------------------------------------------------
/**
    Process Command Msg at Spor
**/
//-----------------------------------------------------------------------------

IDS_CODE static bool Lut_SporProcFEMsg()
{
    LutMsg_t*  pLutMsg = NULL;
    tFMSG_CMD_STATUS cmdStatus;
    cmdStatus = FMSG_CMD_POSTPONE;
    uint32_t count = 0, jobCnt=0;
    bool    updateL2p = FALSE;
    #if 0
    // deal with Send Cq
    while (gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_SEND_CQ])
    {
        // Lut_SendCQ(pWrMsg);
        uint32_t* pEntry;
        if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutHp_SqIoCmd], sizeof(uint32_t))) != NULL)
        {
            MsgRW_t* pMsg  = (MsgRW_t*)LutMsg_PopHead(FMSG_POOL_WAIT_SEND_CQ);

            *pEntry = (((uint16_t)pMsg->xferEntry.opCode) << 16) | ((uint16_t)pMsg->xferEntry.hostCmdId);

            HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutHp_SqIoCmd], sizeof(uint32_t));
            LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t *)pMsg);
            Debug_Log(cLogSpor, cLogDebug, ("[LUT ] Deal with Send CQ Cmd\n"));
        }
        else break;
    }
    #endif

    //  update L2P
    if(gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_PROC])
    {
        jobCnt = gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_PROC];
        while (jobCnt--)
        {
            MsgRW_t* pMsg;

            pMsg = (MsgRW_t*)LutMsg_PopHead(FMSG_POOL_WAIT_PROC);
            ASSERT(pMsg != NULL);
            #if TCG_ENABLE
            if(pMsg->xferEntry.opCode == cLutOpWrite || pMsg->xferEntry.opCode == cLutOpTcgWrite)
            #else
            if(pMsg->xferEntry.opCode == cLutOpWrite)
            #endif
            {
                cmdStatus = gLutProcMsgFuncTable[pMsg->xferEntry.opCode].fptr((LutMsg_t*)pMsg);
                #if TCG_ENABLE
                if (pMsg->xferEntry.opCode == cLutOpTcgWrite) Debug_Log(cLogSpor, cLogInfo, ("[LUT ] Deal with TCG Cmd in WAIT_PROC\n"));
                #endif
                updateL2p = TRUE;
                if (cmdStatus)
                {
                    FMSG_PushPool(FMSG_CMD_POSTPONE, (LutMsg_t*)pMsg);
                }
            }
            else
            {
                FMSG_PushPool(FMSG_CMD_POSTPONE, (LutMsg_t*)pMsg);
            }
        }
    }

    // update MSB
    count = MIN(pServiceCnt, gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_MSB_UPDATE]);
    while (count--)
    {
        if ((gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt > 2) && (MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE) >= 1))
        {
            MsgUpdtMSB_t *pMsg = (MsgUpdtMSB_t *)LutMsg_PopHead(FMSG_POOL_WAIT_MSB_UPDATE);
            FTL_UpdateMsbVac(pMsg);
        }
        else
        {
            break;
        }
    }

    return updateL2p;
    // //  update Vac
    // if(gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_PROC])
    // {
    //     jobCnt = gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_PROC];
    //     while (jobCnt--)
    //     {
    //         MsgRW_t* pMsg;

    //         pMsg = (MsgRW_t*)LutMsg_PopHead(FMSG_POOL_WAIT_PROC);
    //         ASSERT(pMsg != NULL);
    //         if(pMsg->xferEntry.opCode == cLutOpUpdateVac)
    //         {
    //             cmdStatus = gLutProcMsgFuncTable[pMsg->xferEntry.opCode].fptr((LutMsg_t*)pMsg);
    //             Debug_Log(cLogSpor, cLogInfo, ("[LUT ] Deal with Updata Vac Cmd in WAIT_PROC\n"));
    //         }
    //         else
    //         {
    //             FMSG_PushPool(FMSG_CMD_POSTPONE, (LutMsg_t*)pMsg);
    //         }
    //     }
    //     // *vacJobCheck = FALSE;
    // }
}
//-----------------------------------------------------------------------------
/**
    LUT Process shared memory update
**/
//-----------------------------------------------------------------------------

static inline void Lut_ProcSmUpdate(uint8_t type, bool g2sm)
{
    switch(type)
    {
        case PlpSPORInfo:
        {
            if(g2sm)
            {
                ASSERT(!PLP_SPOR_MINISRU_NEW);
                MEM_COPY((void*)&smPlpSPORInfo, &gPlpSPORInfo, sizeof(PlpSPORInfo_t));
                #if (PLP_LOG_MUTE == FALSE)
                Debug_Log(cLogSpor, cLogInfo, ("[LUT ] BLK|%d.%d pg|%d.%d pl|%d.%d die|%d.%d\n", gPlpSPORInfo.blk, smPlpSPORInfo.blk,
                gPlpSPORInfo.page, smPlpSPORInfo.page, gPlpSPORInfo.plane, smPlpSPORInfo.plane, gPlpSPORInfo.die, smPlpSPORInfo.die));
                #endif
            }
            else
            {
                ASSERT(smPlpSPORInfo.blk != WORD_MASK);
                MEM_COPY(&gPlpSPORInfo, (void*)&smPlpSPORInfo, sizeof(PlpSPORInfo_t));
            }
            break;
        }
        case PlpStateInfo:
        {
            if(g2sm)
            {
                MEM_COPY((void*)&smPlpStateInfo, &gPlpStateInfo, sizeof(PlpStateInfo_t));
            }
            else
            {
                MEM_COPY(&gPlpStateInfo, (void*)&smPlpStateInfo, sizeof(PlpStateInfo_t));
            }
            break;
        }
        default:
        {
            ASSERT(0);
            break;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    LUT get miniSru flow
**/
//-----------------------------------------------------------------------------

static inline void Lut_ProcSporMiniSruCheck(void)
{
    MiniRU_ProcPreErase();
    if(PLP_SPOR_MINISRU_NEW)
    {
        //MiniRu_ProcEraseMiniSruCheck((FTL_SPOR_MINISRU_CNT+1)); // SPOR & FTL
        if (MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE) > MINISRU_ERASE_CNT) // SPOR & FTL
        {
            uint16_t blk, ru, puId=0, minPuId, MaxPuId;
            bool     getNewMiniSru = FALSE;
            for (uint16_t idx = 0; idx < MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE); idx++)
            {
                blk = MiniRU_PopHead(MINIRU_STATE_ERASE);
                if (MINIRU_TO_DIE(blk, puId))
                {
                    getNewMiniSru = TRUE;
                    break;
                }
                MiniRU_PushTail(MINIRU_STATE_ERASE, blk);
            }
            if (!getNewMiniSru)
            {
                blk = MiniRU_PopHead(MINIRU_STATE_ERASE);
            }
            gPlpSPORInfo.blk = blk;
            MiniRU_PushTail(MINIRU_STATE_PLP, gPlpSPORInfo.blk);

            minPuId = MINIRU_TO_DIE(gPlpSPORInfo.blk, puId);
            MaxPuId = minPuId + MINISRU_PER_DIE;
            gPlpSPORInfo.die   = 0;
            gPlpSPORInfo.page  = 0;
            gPlpSPORInfo.plane = 0;
            Debug_Log(cLogSpor, cLogInfo, ("[PLP ] SLC Open MiniSru|%2X Pu|%2d -> %2d ECnt|%1d\n",
                gPlpSPORInfo.blk, minPuId, MaxPuId , MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE)));
            Debug_Log(cLogSpor, cLogInfo, ("[PLP ] SPOR SLC Blk|%2d\n", gPlpSPORInfo.blk));
            #if (PLP_TRACELOG)
            TracelogPlpCommon_t traceLog = {0};
            traceLog.dw[0] = gPlpSPORInfo.blk;
            traceLog.dw[1] = minPuId;
            traceLog.dw[2] = MaxPuId;
            traceLog.dw[3] = MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE);
            TRACELOG_RECORD_INFO(cTrFakePlpMiniSruOpen, &traceLog, sizeof(uint32_t) * 4);
            #endif
        }
    }
}
//-----------------------------------------------------------------------------
/**
    LUT get miniSru flow
**/
//-----------------------------------------------------------------------------

static inline void Lut_ProcSporMiniSru(void)
{
    uint16_t blk, ru, pu=0, minPuId, MaxPuId;
    bool     getNewMiniSru = FALSE;
    ASSERT(!PLP_SPOR_MINISRU_NEW);
    if(MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE) >= MINISRU_ERASE_CNT)
    {
        for (uint16_t idx = 0; idx < MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE); idx++)
        {
            blk = MiniRU_PopHead(MINIRU_STATE_ERASE);
            if (MINIRU_TO_DIE(blk, pu))
            {
                getNewMiniSru = TRUE;
                break;
            }
            MiniRU_PushTail(MINIRU_STATE_ERASE, blk);
        }
        if (getNewMiniSru)
        {
            // Use new PLP block
            MiniRU_ReleaseMiniRu(MINIRU_STATE_PLP);
            gPlpSPORInfo.blk = blk;
            MiniRU_PushTail(MINIRU_STATE_PLP, gPlpSPORInfo.blk);
            // PLP statistic
            SYSINFO->d.FtlData.d.plpAllocCnt++;

            Debug_Log(cLogSpor, cLogDebug, ("[PLP ] SLC Open New MiniSru|%2X Pu|%2d -> %2d ECnt|%1d\n", gPlpSPORInfo.blk , minPuId ,MaxPuId , gMiniSruMgr->eraseMiniSruCnt));
            Debug_Log(cLogSpor, cLogDebug, ("[PLP ] SPOR SLC Blk|%2d\n", gPlpSPORInfo.blk));
        }
    }
    else
    {
        // Use original PLP block
        Debug_Log(cLogSpor, cLogDebug, ("[PLP ]SLC Original MiniSru|%2X Pu|%2d -> %2d ECnt|%1d\n", gPlpSPORInfo.blk , minPuId ,MaxPuId , gMiniSruMgr->eraseMiniSruCnt));
        Debug_Log(cLogSpor, cLogDebug, ("[PLP ] SPOR SLC Blk|%2d\n", gPlpSPORInfo.blk));
    }
    minPuId = MINIRU_TO_DIE(gPlpSPORInfo.blk, pu);
    MaxPuId = minPuId + MINISRU_PER_DIE;
    #if (PLP_LOG_MUTE == FALSE)
    D_PRINTF("[PLP ] minPuId|%d\n", minPuId);
    #endif

    gPlpSPORInfo.die   = 0;
    gPlpSPORInfo.page  = 0;
    gPlpSPORInfo.plane = 0;

}


//-----------------------------------------------------------------------------
/**
    Check all media job done
**/
//-----------------------------------------------------------------------------

bool Lut_CheckFctDone(void)
{
    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        if((smPlpBeCheck[idx] == 0) || (smPlpLutFreCnt[idx] != gMediaReqCnt[idx]))
        {
            return FALSE;
        }
    }
    return TRUE;
}

//-----------------------------------------------------------------------------
/**
    Record all media Req Cnt
**/
//-----------------------------------------------------------------------------

void Lut_RecordMediaReqCnt(void)
{
    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        gPlpMediaReqCnt[idx] = gMediaReqCnt[idx];
        gMediaReqCnt[idx]    = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    Record all media Req Cnt
**/
//-----------------------------------------------------------------------------

void Lut_RecoverMediaReqCnt(void)
{
    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        D_PRINTF("[PLP ]Recover %02x Req Cnt|%x\n", idx, gPlpMediaReqCnt[idx]);
        gMediaReqCnt[idx] = gPlpMediaReqCnt[idx];
        #if (PLP_TRACELOG)
        TracelogPlpCommon_t traceLog = {0};
        traceLog.dw[0] = idx;
        traceLog.dw[1] = gPlpMediaReqCnt[idx];
        TRACELOG_RECORD_INFO(cTrFakePlpMediaReq, &traceLog, sizeof(uint32_t) * 2);
        #endif
    }
}
//-----------------------------------------------------------------------------
/**
    LUT get new mini sru after fake plp
**/
//-----------------------------------------------------------------------------
inline void Lut_GetNewMiniSru(void)
{
    while(PLP_SPOR_MINISRU_NEW || gFioReqInfo->reqWaitBmap!=0 || !(Lut_CheckMediaDone()))
    {
        Lut_ProcSporMiniSruCheck();
        #if(RAM_DRIVE == FALSE)
        Lut_ProcMediaReq();
        Lut_ProcMediaDone();
        #endif
    }
}

//-----------------------------------------------------------------------------
/**
    Check BE IPCC empty
**/
//-----------------------------------------------------------------------------

IDS_CODE bool Lut_IsBeIpccEmpty(void)
{

    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        uint32_t localQID = cB02Lut_CqReqDone + idx;
        if (HalIpcc_PeekConsumerQueueEntry(gLutIpccCqMgr[localQID], sizeof(MsgReqCq_t)) == TRUE) return FALSE;
    }
    return TRUE;
}

//-----------------------------------------------------------------------------
/**
    Check BUFF IPCC empty
**/
//-----------------------------------------------------------------------------

IDS_CODE bool Lut_IsBuffIpccEmpty(void)
{
    uint32_t localQID = cBuffer2Lut_CqIoCmd;
    if (HalIpcc_PeekConsumerQueueEntry(gLutIpccCqMgr[localQID], sizeof(IpcUpdtL2P_t)) == TRUE) return FALSE;
    return TRUE;
}

//-----------------------------------------------------------------------------
/**
    LUR wait all BE job done
**/
//-----------------------------------------------------------------------------

static void Lut_WaitAllBeJob(void)
{
    do
    {
        Lut_ProcMediaDone();
    } while(!(Lut_CheckFctDone()) || !(Lut_IsBeIpccEmpty()));
    #if (PLP_LOG_MUTE == FALSE)
    Debug_Log(cLogSpor, cLogInfo, ("[LUT ] WBEC Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
    #endif
}

//-----------------------------------------------------------------------------
/**
    LUT Process SPOR Fake Plp
**/
//-----------------------------------------------------------------------------

static inline void Lut_ProcFakePlp(void)
{
    uint32_t jobCnt     = 0;
    uint8_t  waitPool, waitPoolhalt;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    if (Lut_CheckMediaDone())
    {
        Lut_RecoverMediaReqCnt();
    }
    else
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            D_PRINTF("[LUT ] Idx|%01x Cnt|%03x\n", idx, gMediaReqCnt[idx]);
            #if (PLP_TRACELOG)
            TracelogPlpCommon_t traceLog = {0};
            traceLog.dw[0] = idx;
            traceLog.dw[1] = gMediaReqCnt[idx];
            TRACELOG_RECORD_INFO(cTrFakePlpMediaReq, &traceLog, sizeof(uint32_t) * 2);
            #endif
        }
        D_PRINTF("[LUT ] BMP%x\n", gFioReqInfo->reqWaitBmap);
        ASSERT(0);
    }

    // push halt job back
    jobCnt = gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_HALT_BE];
    // ASSERT(gFioReqInfo->reqCnt[waitPool] == 0);
    while(jobCnt--)
    {
        FioReq_t* pReq = FIO_PopReqHead(FIO_REQ_POOL_SPOR_HALT_BE);
        uint16_t  die  = pReq->reqHdr.die;
        waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(die);
        FIO_PushReq(waitPool, pReq);
    }

     // Sync VAC
    while (smPlpSporStage != PlpSporFakeRecoverVac){Lut_ProcMediaDone();}
    smPlpSporStage = PlpSporFakeSyncVac;

    // SYSINFO recover
    SYSINFO->d.FtlData.d.SporPbtTag = FALSE;
    MEM_SET(&(SYSINFO->d.MiscData.d.sporPbaInfo[0]), 0xFF, sizeof(PaaL_t) * MAX_PU_STREAM_CNT);
    MEM_SET(&(SYSINFO->d.MiscData.d.hostDataPba[0]), 0xFF, sizeof(U32) * MAX_PU_2WL_CNT);


    MEM_SET(&gPlpSPORInfo,  0xFF, sizeof(PlpSPORInfo_t));
    MEM_SET(&gPlpStateInfo, 0xFF, sizeof(PlpStateInfo_t));

    // Check last log flush
    SsLogQueue_LastLogFlushCheck();

    xorTrkInfo.forceUpdCQ = FALSE;
    // debug log
    if (MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE) < 2)
    {
        D_PRINTF("[LUT ] Get corner case Cnt|%02x\n", MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE));
        #if (PLP_TRACELOG)
        TracelogPlpCommon_t traceLog = {0};
        traceLog.dw[0] = MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE);
        TRACELOG_RECORD_INFO(cTrFakePlpMiniSruErase, &traceLog, sizeof(uint32_t) * 1);
        #endif
    }
    Lut_GetNewMiniSru();
    // push PLP miniSRU to free pool at last, prevent that block be erased and power loss
    MiniRU_ReleaseMiniRu(MINIRU_STATE_PLP);

    while(smPlpSporStage != (PlpSporFakeVacChk)){Lut_ProcMediaDone();}
    smPlpSporStage = PlpSporFakeLut;
    gLutPlpEvent   = FALSE;
    // wait BUFFER done
    while(smPlpSporStage != (PlpSPOREnd)){Lut_ProcMediaDone();}
}

//-----------------------------------------------------------------------------
/**
    LUT Process SPOR Sysinfo sync
**/
//-----------------------------------------------------------------------------

void Lut_ProcSporSysinfo(void)
{
    uint8_t  error = cEcNoError;

    // Saving FTL data to SYSINFO
    if (smTrimTag) SYSINFO->d.FtlData.d.PorQbtTag = FALSE;
    if (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_CLSMART)
    {
        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] SRSVUC Clear Smart\n"));
        #endif
    }
    else if (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_NOCLSMART)
    {
        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] SRSVUC No Clear Smart\n"));
        #endif
    }
    else if (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_RECOVERY)
    {
        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] SRSVUC Recovery\n"));
        #endif
    }
    else
    {
        SYSINFO->d.FtlData.d.SporPbtTag = SI_TAG_SSLOG;
    }

    FTL_SaveShutdownInfo();
    #if (PLP_LOG_MUTE == FALSE)
    Debug_Log(cLogSpor, cLogInfo, ("[SPOR] FTLSInfo Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
    #endif
}

//-----------------------------------------------------------------------------
/**
    LUT Process SPOR FTL Log Flush Job and Sysinfo sync
**/
//-----------------------------------------------------------------------------

void Lut_ProcSporFtl(void)
{
    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < 2) // 2 last log
    {
        Debug_Log(cLogSpor, cLogInfo, ("No FIO job in ProcSporFtl\n"));
        Lut_ProcMediaDone();
    }
    Lut_PlpPopPushRaidReq();

    // clr vac
    Lut_SendPlpMarker(PlpMrkClrVac);
    #if (PLP_SERVICE_TEST && !CHK_FW_TYPE(FW_AGING))
    SsLogSys_PLP(TRUE);
    if (gFioReqInfo->reqWaitBmap) Lut_ProcMediaReq(); // send to BE ASAP
    Lut_SendPlpMarker(PlpMrkSsLog);
    #endif
    // Saving FTL data to SYSINFO
    Lut_ProcSporSysinfo();
    Lut_SendPlpMarker(PlpMrkSaveSysinfoDone);
}
/*
void MiniRu_ProcEraseMiniSruInit(uint32_t reqMiniSruCnt)
{
    uint32_t MAX_TIME      = 1000000;
    while(MAX_TIME-- && gMiniSruMgr->eraseMiniSruCnt < reqMiniSruCnt)
    {
        //MiniRu_ProcEraseMiniSruCheck(reqMiniSruCnt);
        Lut_ProcMediaReq();
        Lut_ProcMediaDone();
        if(gMiniSruMgr->eraseMiniSruCnt >= reqMiniSruCnt) break;
    }
}*/
//-----------------------------------------------------------------------------
/**
    LUT Process SPOR FTL Log Flush Job and Sysinfo sync
**/
//-----------------------------------------------------------------------------

static inline bool Lut_ProcSporSysInfoSync(void)
{
    tFMSG_CMD_STATUS cmdStatus;

    // if (gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_PROC] > 0)
    // {
    //     LutMsg_t* pLutMsg;

    //     pLutMsg = LutMsg_PopHead(FMSG_POOL_WAIT_PROC);
    //     ASSERT(pLutMsg != NULL);
    //     // only serve PlpFlush & SI (syncby SPOR or already in execute)
    //     if( ((pLutMsg->hdr.b.opCode==cLutOpSI)&&(((MsgSI_t*)pLutMsg)->siReq.syncby == SI_SYNC_BY_SPOR))||\
    //         ((pLutMsg->hdr.b.opCode==cLutOpSI)&&(((MsgSI_t*)pLutMsg)->siReq.status == cMsgExecuted))   ||\
    //         ((pLutMsg->hdr.b.opCode==cLutOpSI)&&(((MsgSI_t*)pLutMsg)->siReq.status == cMsgCompleted)) )
    //     {
    //         cmdStatus = gLutProcMsgFuncTable[pLutMsg->hdr.b.opCode].fptr((LutMsg_t*)pLutMsg);
    //         FMSG_PushPool(cmdStatus, (LutMsg_t*)pLutMsg);
    //         if((((MsgSI_t*)pLutMsg)->siReq.syncby == SI_SYNC_BY_SPOR) && (((MsgSI_t*)pLutMsg)->siReq.status == cMsgCompleted) && (cmdStatus==FMSG_CMD_COMPLETE))
    //         {
    //             Debug_Log(cLogSpor, cLogInfo, ("[LUT ] SyIn Complete, Duration|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
    //             Lut_SendPlpMarker(PlpMrkSyncSysinfoDone);
    //             return TRUE;
    //         }
    //         else if ((((MsgSI_t*)pLutMsg)->siReq.syncby == SI_SYNC_BY_SPOR) && ((gSysInfoMgr.doneJob == 0) && (gSysInfoMgr.dataStep == gSysInfoMgr.numJob - 1)))
    //         {
    //             // start of area
    //             Debug_Log(cLogSpor, cLogDebug,("[LUT ] opAreaNand|%x areaNandIdx|%x\n", gSysInfoMgr.opAreaNand, gSysInfoMgr.areaNandIdx));
    //             Lut_SendPlpMarker((PlpMrkSyncSysinfoStartArea + gSysInfoMgr.areaNandIdx));
    //         }
    //         else if ((((MsgSI_t*)pLutMsg)->siReq.syncby == SI_SYNC_BY_SPOR) &&((gSysInfoMgr.doneJob % PLP_MRK_SYS_CNT) == 0) && (gSysInfoMgr.doneJob != 0))
    //         {
    //             // every 48 Job
    //             Debug_Log(cLogSpor, cLogDebug,("[LUT ] areaNandIdx|%x doneJob|%x\n", gSysInfoMgr.areaNandIdx, gSysInfoMgr.doneJob));
    //             Lut_SendPlpMarker(PlpMrkSyncSysinfoEvery48Jobs);
    //         }

    //     }
    //     else
    //     {
    //         LutMsg_PushTail(FMSG_POOL_WAIT_PROC, pLutMsg);
    //     }
    // }

    if(gPlpSIInfo.status & SI_S_PLPSIWRITE_DONE)
    {
        BIT_CLR(gPlpSIInfo.status, SI_S_PLPSIWRITE_DONE);
        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogSpor, cLogInfo, ("[LUT ] PLPSyIn Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
        #endif

        #if (RAID_FEATURE_ENABLE == ENABLE)
        // shared last RAID raid group to BUFFER
        if (gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_PLP])
        {
            ASSERT(gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_PLP] == 1);
            MEM_COPY((void*)(&gPlpSPORInfo.raidReq[0]), (void*)gRaidReqInfo->head[RAID_REQ_POOL_SLC_PLP], sizeof(RaidReq_t));
            Raid_PushReq(RAID_REQ_POOL_SLC_FREE, Raid_PopReqHead(RAID_REQ_POOL_SLC_PLP));
        }
        #endif
        Lut_ProcSmUpdate(PlpSPORInfo,   TRUE); // g->sm
        Lut_ProcSmUpdate(PlpStateInfo,  TRUE); // g->sm
        SPOR_STAGE_SET(PlpBlockRaid);
        Lut_SendPlpMarker(PlpMrkSyncSysinfoDone);
        return TRUE;
    }
    return FALSE;
}
//-----------------------------------------------------------------------------
/**
    LUT Process SPOR Pending Job
**/
//-----------------------------------------------------------------------------

static inline void Lut_ProcPendingJob(void)
{
    tFMSG_CMD_STATUS cmdStatus;
    cmdStatus = FMSG_CMD_POSTPONE;
    uint16_t jobCnt=0;
    #if (ENABLE_GC == TRUE)
    uint8_t  gcPool = GC_MSG_POOL_MCOD_INSERT;
    #endif
    bool updateL2p = FALSE;

    do
    {
        // ToDo: Need to check essential??
        LutCore_SporHandleFEIpcMsg();
        updateL2p = Lut_SporProcFEMsg();
        FTL_ProcTaaReq();
        Lut_ProcMediaReq();
        Lut_ProcMediaDone();
        SsLogQueue_ProcFlushReq();
        #if (XOR_CQ_ENABLE_CPU == TRUE)
        if (XOR_CQ_ACT)
        {
            HalXor_UpdateJobStatus(pXorQueueMgr);
        }
        #endif

        // GC
        #if (ENABLE_GC == TRUE)
        #if (MCOD_WRITE_ENABLE == TRUE)
        Lut_McodPendingFiber();
        #endif
        GC_ProcUpdReq();
        #endif
        ACR_ProcUpdateReq();
    } while ((smPlpSporStage!=PlpFtlRelated) || (smPlpData0L2PDone != TRUE) || (smPlpData1L2PDone != TRUE) || (gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT) || \
            updateL2p || gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_MSB_UPDATE] || \
            gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_ISSUE_POOL].cnt|| gFioReqInfo->reqWaitBmap || \
            !Lut_CheckMediaDone() || xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT] || (!Lut_IsBuffIpccEmpty()));
    Lut_SendPlpMarker(PlpMrkPendingJobLoop);

    #if (ENABLE_GC == TRUE)
    while (gcPool < GC_MSG_POOL_COUNT)
    {
        if (gGcL2pMsgInfo.msgCnt[gcPool])
        {
            Lut_McodPendingFiber();
            GC_ProcUpdReq();
            ACR_ProcUpdateReq();
        }
        else gcPool++;
    }
    #endif
    Lut_SendPlpMarker(PlpMrkPendingJobGcLoop);
    // last check of UpdateVac
    if(gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_PROC])
    {
        jobCnt = gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_PROC];
        while (jobCnt--)
        {
            MsgRW_t* pMsg;

            pMsg = (MsgRW_t*)LutMsg_PopHead(FMSG_POOL_WAIT_PROC);
            ASSERT(pMsg != NULL);
            #if TCG_ENABLE
            if(pMsg->xferEntry.opCode == cLutOpUpdateVac || pMsg->xferEntry.opCode == cLutOpWrite || pMsg->xferEntry.opCode == cLutOpTcgWrite)
            #else
            if(pMsg->xferEntry.opCode == cLutOpUpdateVac || pMsg->xferEntry.opCode == cLutOpWrite)
            #endif
            {
                cmdStatus = gLutProcMsgFuncTable[pMsg->xferEntry.opCode].fptr((LutMsg_t*)pMsg);
                #if TCG_ENABLE
                if (pMsg->xferEntry.opCode == cLutOpTcgWrite) Debug_Log(cLogSpor, cLogInfo, ("[LUT ] Deal with TCG Cmd in WAIT_PROC\n"));
                #endif
                if (cmdStatus)
                {
                    Debug_Log(cLogSpor, cLogInfo, ("[LUT ] OP|%d\n", pMsg->xferEntry.opCode));
                    D_PRINTF("gTaaCnt|%d cLcqTaaIndex|%d FTL_FREE_TABLE_POOL|%d FTL_LOG_FLUSH_FREE_POOL|%d MINI|%d\n",
                        gTaaCnt,
                        gLutCount[cLcqTaaIndex],
                        gFtlQueueInfo[FTL_FREE_TABLE_POOL].cnt,
                        gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt,
                        MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE));
                    ASSERT(0);
                }
            }
            else
            {
                FMSG_PushPool(FMSG_CMD_POSTPONE, (LutMsg_t*)pMsg);
            }
        }
    }
    Lut_SendPlpMarker(PlpMrkPendingUpVac);

    // Clean FTL rel ru pool
    while (gLutRelCnt)
    {
        uint16_t sru = Lut_PopRel();
        SRU_NODE_TAG(sru) = TRUE;
        #if PLP_REL_DEBUG
        Debug_Log(cLogFtl, cLogInfo, ("[PLMT] WAIT REL SRU|0x%4x Q\n", sru));
        #endif
    }

}
//-----------------------------------------------------------------------------
/**
    Modify BE FIO req at Plp.
**/
//-----------------------------------------------------------------------------

static ATTR_ALWAYS_INLINE void Lut_PushFioHaltPool(void)
{
    FioReq_t*   pReq;
    uint8_t     waitPool, waitPoolhalt;
    uint8_t     reqCnt[BE_REQ_TYPE_COUNT] = {0};
    uint32_t    jobCnt = 0;

    if (gFioReqInfo->reqWaitBmap)
    {
        // First: Push all to halt pool
        for (waitPool = FIO_REQ_POOL_WAIT_BE0_IPC; waitPool <= FIO_REQ_POOL_WAIT_BE2_IPC; waitPool++)
        {
            jobCnt = gFioReqInfo->reqCnt[waitPool];
            waitPoolhalt = FIO_REQ_POOL_SPOR_HALT_BE;
            // ASSERT(gFioReqInfo->reqCnt[waitPoolhalt] == 0);
            while (jobCnt--)
            {
                pReq = FIO_PopReqHead(waitPool);
                if (pReq->sq.css == BE_REQ_SSLOG || pReq->sq.css == BE_REQ_SI || pReq->sq.css == BE_REQ_RAID)
                {
                    Debug_Log(cLogSpor, cLogDebug, ("[LUT ] Proc FIO CSS|%02x\n", pReq->sq.css));
                    reqCnt[pReq->sq.css]++;
                    FIO_PushReq(waitPool, pReq); // will do at PLP
                }
                else
                {
                    FIO_PushReq(waitPoolhalt, pReq); // won't do at plp
                }
            }
        }
        for (uint8_t css = 0; css < BE_REQ_TYPE_COUNT; css++)
        {
            if (reqCnt[css])
            {
                Debug_Log(cLogSpor, cLogInfo, ("[LUT ] css|%02x C|%03x\n", css, reqCnt[css]));
            }
        }
    }
    else
    {
        Debug_Log(cLogSpor, cLogDebug, ("[LUT ] No job need push!\n"));
    }
}

//-----------------------------------------------------------------------------
/**
    Pop & push Raid req at Plp.
**/
//-----------------------------------------------------------------------------

void Lut_PlpPopPushRaidReq(void)
{
    #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    while(gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_FREE]==0)
    {
        Debug_Log(cLogSpor, cLogDebug, ("[F] No Free RAID Req\n"));
        Lut_ProcMediaDone();
    }

    Raid_GetRaidGroup(RAID_REQ_POOL_SLC_PLP, gPlpSPORInfo.blk, gPlpSPORInfo.page, 0);
    #endif
}

//-----------------------------------------------------------------------------
/**
    Proc Raid info save at Plp.
**/
//-----------------------------------------------------------------------------

static void Lut_ProcPlpSysInfoSave(void)
{
    uint8_t  error = cEcNoError;

    SfDeviceIndex_t            deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED)
    Lut_SaveRaidInfo();
    // Lut_PlpPopPushRaidReq();
    #endif

    if (smFwCommitDownLoadPostpone)
    {
        error = SyIn_NandFullWritePLP(SI_PLP_AREA_NOFW, FALSE);
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] Skip FW area\n"));
    }
    else
    {
        error = SyIn_NandFullWritePLP(SI_PLP_AREA, FALSE);
    }


    if(error)// Need to do error handle
    {
        gplpSyInErrorFlag = TRUE;
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] Sysinfo No Cmd\n"));
    }
    else
    {
        PlpNorTag_t tag;
        uint8_t  errorSpi          = cEcNoError;
        uint32_t plpShutDownStatus = SI_PLP_SHUTDOWN;
        uint32_t norAddr           = SFH_PLPINFO_BYTE + (SFLASH_SIZE_SECTOR * smSDNorSlot) + sizeof(PlpStateInfo_t);

        errorSpi |= HalSflash_Program(deviceId, (void*)&plpShutDownStatus, (norAddr + sizeof(plpShutDownStatus)), sizeof(plpShutDownStatus), pSfDevices);
        errorSpi |= HalSflash_Compare(deviceId, (void*)&plpShutDownStatus, (norAddr + sizeof(plpShutDownStatus)), sizeof(plpShutDownStatus), pSfDevices);
        if (smSDNorEraseDone) // only program when POR no program
        {
            PlpNorTag_t tag;
            tag.validTag = PLP_TAG_PLP;
            tag.SN       = smSDNorSN;
            norAddr  += sizeof(PlpSDInfo_t);
            errorSpi |= HalSflash_Program(deviceId, (void*)&tag, norAddr, sizeof(PlpNorTag_t), pSfDevices);
            smSDNorSN++;
            smSDNorEraseDone = FALSE;
            #if (PLP_LOG_MUTE == FALSE)
            Debug_Log(cLogSpor, cLogInfo, ("[PLP ] Marker SN %d\n", tag.SN));
            #endif
        }

        if (errorSpi == cEcNoError)
        {
            #if (PLP_LOG_MUTE == FALSE)
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[PLP ] SI SD|0x%x\n", plpShutDownStatus));
            #endif
        }
        else
        {
            Debug_Log(cLogMediaFtlLut, cLogError, ("[PLP ] SI SD FAIL|%x\n", errorSpi));
            ASSERT(0);
        }

        SISlcBadBlock_t siSlcbadblkbmp = {0};
        Paa_t paa = {0};

        siSlcbadblkbmp.bmp       = gSlcBadBlk[gPlpSPORInfo.blk].bmp;
        siSlcbadblkbmp.remainCnt = MINISRU_PER_PU;
        siSlcbadblkbmp.raidPu    = gSlcBadBlk[gPlpSPORInfo.blk].raidPu;
        paa.b.block = gPlpSPORInfo.blk;
        for (uint8_t die = 0; die < MINISRU_PER_DIE; die++)
        {
            paa.b.lun   = DIE_TO_LN(die);
            paa.b.ce    = DIE_TO_CE(die);
            paa.b.ch    = DIE_TO_CH(die);
            if(FTL_ChkBadBlock(paa))
            {
                // Debug_Log(cLogSpor, cLogInfo, ("[SPOR] Die = %d block = %d\n", die, paa.b.block));
                BIT_SET((siSlcbadblkbmp.bmp), BIT(die));
                siSlcbadblkbmp.remainCnt--;
            }
        }
        MEM_COPY((void*)&gPlpStateInfo.miniSruBadBlkBmp, (void*)&siSlcbadblkbmp, sizeof(SISlcBadBlock_t));
        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] B.BMP.RCNT|%3d.%x.%d\n", gPlpSPORInfo.blk, gPlpStateInfo.miniSruBadBlkBmp.bmp, gPlpStateInfo.miniSruBadBlkBmp.remainCnt));
        #endif
    }
    #if (PLP_LOG_MUTE == FALSE)
    Debug_Log(cLogSpor, cLogInfo, ("[SPOR] SyInC Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
    #endif
}

static void Lut_ProcSporSmart(void)
{
    #if CO_SUPPORT_LOGPAGE_SMART
    bool bTimeout = FALSE;
    Lut_SmartBackup();
    if (SmartHostBackupFlag != TRUE)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] Smart backup timeout warning|%x\n", SmartHostBackupFlag));
    }
    Mrvl_WaitUntil((SmartHostBackupFlag == TRUE), 100, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] Smart timeout"));
    }
    Host_SmartBackup();
    SmartHostBackupFlag = FALSE;
    #if (PLP_LOG_MUTE == FALSE)
    Debug_Log(cLogSpor, cLogInfo, ("[SPOR] SB Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
    #endif
    #endif
}
static void Lut_ProcFtlRaid(void)
{
    #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    // set FTL RAID group
    for (uint8_t state = MINIRU_STATE_SS_LOG; state < MINIRU_STATE_MAX; state++)
    {
        RaidReq_t* pRaidReq;
        uint8_t    reqCnt;
        if (state != MINIRU_STATE_POR)
        {
            ASSERT(gRaidReqInfo->reqCnt[state] <= 1);
        }
        reqCnt = 0;
        pRaidReq = gRaidReqInfo->head[state];
        while (pRaidReq)
        {
            if (pRaidReq->reqDoneCnt != 0)
            {
                ASSERT(pRaidReq != NULL);
                if (state != MINIRU_STATE_POR)
                {
                    ASSERT(reqCnt < 1);
                }
                if (gPlpStateInfo.areaFTLP[state - MINIRU_STATE_POR].tag != PLP_TAG_FTLRAID)
                {
                    gPlpStateInfo.areaFTLP[state - MINIRU_STATE_POR].tag = PLP_TAG_FTLRAID;
                }
                if (reqCnt == 0)
                {
                    smFtlRaidGroup[(state - MINIRU_STATE_POR) + reqCnt] = pRaidReq->raidGroup;
                    #if (PLP_LOG_MUTE == FALSE)
                    Debug_Log(cLogSpor, cLogInfo, ("[LUT ] T|%02x RG|%02x\n",state, pRaidReq->raidGroup));
                    #endif
                }
            }
            reqCnt++;
            pRaidReq = pRaidReq->next;
        }
    }
    #endif
}

static void Lut_SporChkNSIDCreate(void)
{
    LutMsg_t* pMsg;

    pMsg = gLutMsgInfo.head[FMSG_POOL_WAIT_PROC];
    if (pMsg->hdr.b.opCode == cLutOpFormat && ((LutAdminCmdMsg_t*)pMsg)->xferEntry.internal.formatMsg.toLut.type == PURGE_FORMAT_CRENAMESPACE)
    {
        uint8_t deleteType = ((LutAdminCmdMsg_t*)pMsg)->xferEntry.internal.formatMsg.toLut.delType;
        if (deleteType <= cLutNsidRootIdx)
        {
            Debug_Log(cLogSpor, cLogInfo, ("[LUT ] Reset NSIDCreateType%d\n", deleteType));
            ((LutAdminCmdMsg_t*)pMsg)->xferEntry.internal.formatMsg.toLut.delType = cLutNsidHaltCore;

        }
        else
        {
            Debug_Log(cLogSpor, cLogInfo, ("[LUT ] NSIDCreate %d\n", deleteType));
        }
    }
}
#endif
#if (_PLP_ != PLP_NONE && !CHK_FW_TYPE(FW_AGING))
/*__________________________________________________________________________________
  _____  _      _____     _____                 _          _
 |  __ \| |    |  __ \   / ____|               (_)        | |
 | |__) | |    | |__) | | (___   ___ _ ____   ___  ___ ___| |     ___   ___  _ __
 |  ___/| |    |  ___/   \___ \ / _ \ '__\ \ / / |/ __/ _ \ |    / _ \ / _ \| '_ \
 | |    | |____| |       ____) |  __/ |   \ V /| | (_|  __/ |___| (_) | (_) | |_) |
 |_|    |______|_|      |_____/ \___|_|    \_/ |_|\___\___|______\___/ \___/| .__/
                                                                            | |
                                                                            |_|
____________________________________________________________________________________*/
// For PLP Only, please do NOT jump to this service loop arbitrary!!!
IDS_CODE void Lut_ServiceLoopPLP(void)
{
    #if (PLP_SERVICE_TEST)
    static bool dumpLog = TRUE;
    bool plpSyInFlag = FALSE, plpBeFlag = FALSE, plpRaidFlag = FALSE, plpSysinfoFlag = FALSE;

    if (dumpLog == TRUE)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
        smPlpCoreStat[_CPU_FUNC_] = TRUE;
        Lut_SendPlpMarker(PlpMrkStartLut);
        // dumpLog = FALSE;
    }

    /*
    if(gLutNormalShutdown == TRUE)
    {
        if (dumpLog == TRUE)
        {
            Debug_Log(cLogPlp, cLogInfo, ("[LUT ] Normal Shutdown \n"));
            dumpLog = FALSE;
        }
    }
    else
    */
    {
        // xorTrkInfo.forceUpdCQ = TRUE;

        // Stage: MiniSru
        gStopBgTrim  = TRUE;
        gLutPlpEvent = TRUE;
        Lut_SendPlpMarker(PlpMrkStartLut);
        // Handle NSID create job
        Lut_SporChkNSIDCreate();
        SPOR_STAGE_WAIT(PlpMiniSruRelated);
        Lut_SendPlpMarker(PlpMrkMiniSruTag);

        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogSpor, cLogInfo, ("[LUT ] SWBD Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
        #endif
        Lut_WaitAllBeJob();
        Lut_SendPlpMarker(PlpMrkLutWaitBeDone);
        Lut_RecordMediaReqCnt();
        // get MiniSru
        Lut_ProcSporMiniSru();
        Lut_SendPlpMarker(PlpMrkGetMiniSru);
        Lut_ProcSmUpdate(PlpSPORInfo, TRUE); // g->sm
        SPOR_STAGE_SET(PlpWriteRelated);
        Lut_PushFioHaltPool();
        Lut_SendPlpMarker(PlpMrkPushFioHaltPool);
        #if (UNC_TABLE_ENABLE)
        UncTbl_Sysinfo_store();
        #endif
        Lut_ProcPendingJob();
        Lut_SendPlpMarker(PlpMrkPendingJob);

        // Stage: FTL
        SPOR_STAGE_WAIT_SEND(PlpFtlRelated);
        Lut_ProcSmUpdate(PlpSPORInfo, FALSE); // sm->g
        // Proc FTL
        // Lut_ProcSporFtl();
        Lut_SendPlpMarker(PlpMrkSporFtl);
        Lut_ProcSporSmart();

        Lut_ProcSmUpdate(PlpSPORInfo, TRUE); // g->sm
        Lut_SendPlpMarker(PlpMrkLutWhileLoop);
        while (TRUE)
        {
            //TODO : plp service flow
            if(!plpSyInFlag)
            {
                if(gplpSyInErrorFlag){plpSyInFlag = TRUE;}
                plpSyInFlag = Lut_ProcSporSysInfoSync();
            }

            if(!plpBeFlag)
            {
                //be core relative
                #if(RAM_DRIVE == FALSE)
                Lut_ProcMediaReq();
                Lut_ProcMediaDone();
                #endif

                // ToDo: Need to check every flag check is essential
                if(gFioReqInfo->reqWaitBmap==0 && gPlpLutMediaReqCnt==0 && Lut_CheckMediaDone())
                {
                    if(plpSyInFlag)
                    {
                        Lut_SendPlpMarker(PlpMrkLutBeCmplt);
                        #if (PLP_LOG_MUTE == FALSE)
                        Debug_Log(cLogSpor, cLogInfo, ("[LUT ] BEC Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
                        #endif
                        plpBeFlag = TRUE;
                    }
                    else if(!plpRaidFlag)
                    {
                        Lut_SendPlpMarker(PlpMrkFtlRaidStart);
                        Lut_ProcFtlRaid();
                        Lut_SendPlpMarker(PlpMrkFtlRaidEnd);
                        SPOR_STAGE_SET(PlpHostRaidRelated);
                        SPOR_STAGE_WAIT(PlpLutBe);
                        Lut_ProcSmUpdate(PlpSPORInfo,   FALSE); // sm->g
                        Lut_ProcSmUpdate(PlpStateInfo,  FALSE); // sm->g
                        // ToDo: modify name to sync sysinfo
                        Lut_ProcSporFtl();
                        plpRaidFlag = TRUE;
                    }
                    else if (!plpSysinfoFlag)
                    {
                        Lut_ProcSmUpdate(PlpStateInfo, FALSE);
                        Lut_ProcPlpSysInfoSave();
                        Lut_ProcSmUpdate(PlpStateInfo, TRUE);
                        Lut_SendPlpMarker(PlpMrkSyncSysinfo);
                        plpSysinfoFlag = TRUE;
                    }
                }
            }

            #if (XOR_CQ_ENABLE_CPU == TRUE)
            if (XOR_CQ_ACT)
            {
                HalXor_UpdateJobStatus(pXorQueueMgr);
            }
            #endif
            //Fake plp
            if(PLP_CHECK_STATUS(PLP_CHARGE))
            {
                dumpLog = TRUE;
                Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m End PLP\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
                Lut_ProcFakePlp();
                Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m End PLP\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
                break;
            }
        }
    }
    #else
    static bool dumpLog = TRUE;
#if CO_SUPPORT_LOGPAGE_SMART
    static bool SmartBackup = TRUE;
#endif
    if (dumpLog == TRUE)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
        dumpLog = FALSE;
    }

    while (TRUE)
    {
    #if CO_SUPPORT_LOGPAGE_SMART
        if(SmartBackup){
            SmartBackup=FALSE;
            Lut_SmartBackup();
        }
        if(SmartHostBackupFlag){
            SmartHostBackupFlag = FALSE;
            Host_SmartBackup();
        }
    #endif
        //TODO : plp service flow
        break;
    }
    #endif
}
#endif
//-----------------------------------------------------------------------------
/**
    Ftl - Service loop.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
static void Lut_ServiceLoop(void)
{
    bool bTimeout = false;

#if CHK_FW_TYPE(FW_AGING)
    TimerTick_t      tick, waitTime;
#endif
    // TimerTick_t tick = HalTimer_ReadGlobalTimerTick();
    //wait until IPCC is enabled
    if (!HalIpcc_IsEnabled())
    {
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("IPC NotRdy\n"));
        while (!HalIpcc_IsEnabled());
    }

    _DEBUG_PRINTF("[LUT ] LUT Task Run\n");
#if CHK_FW_TYPE(FW_AGING)
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT ] ServiceLoopAging|C%1dC%1d\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
    tick = HalTimer_ReadGlobalTimerTick();
#else
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT ] ServiceLoop\n"));
    Debug_Log( cLogFtl, cLogInfo,("[LUT ] FTL table Cnt free %d trim %d\n"
    ,gFtlQueueInfo[FTL_FREE_TABLE_POOL].cnt , gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt));

    SET_INIT_BMP(cInitBmpLutSrvLoop);
#endif

    pServiceCnt = LUT_SERVICE_IO_PER_LOOP;

    while (TRUE)
    {
        #if CHK_FW_TYPE(FW_AGING)
            waitTime = HalTimer_GetElapsedTimesec(tick);
            //D_PRINTF("waittime|%d\n", waitTime);
            Aging_Entrance(waitTime, gAgNorData.agResult);
            LutCore_HandleFEIpcMsg();
            Lut_ProcFEMsg();
            Lut_ProcMediaReq();
            Lut_ProcMediaDone();
        #else
            BEGIN_LUT_PERF_COUNTER_MAIN();
            #if (_PLP_ != PLP_NONE)
            if (PLP_GET_STATUS(CPU_FUNC_LUT_MAIN) == PLP_DISCHARGE)
            {
                Lut_ServiceLoopPLP();
            }
            #endif
            //spor relative
            #if (FTL_SPOR_DEBUG == TRUE)
            FtlSpor_SporProc();
            #endif
            MiniRU_ProcPreErase();
            SsLogQueue_ProcFlushReq();
            //fe core relative
            LutCore_HandleFEIpcMsg();
            Lut_ProcFEMsg();
            //be core relative
            #if(RAM_DRIVE == FALSE)
            Lut_ProcMediaReq();
            Lut_ProcMediaDone();
            #endif
            /*
            if(gLogRbBuffer.rbState != FTL_RB_IDLE)
            {
                FTL_SsLogPowerOnRebuild();
            }        */
            //miniSru relative
            //MiniRu_ProcEraseMiniSruCheck(11);

            //internal relative
            FTL_ProcTaaReq();
            STAGE_LUT_PERF_COUNTER(cLc_ProcTaaReq);

            if (gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt) Trim_BgTrim();

            #if (ENABLE_GC == TRUE)
            #if (MCOD_WRITE_ENABLE == TRUE)
            if (gMcodCnt) Lut_McodPendingFiber();
            #endif
            Lut_ProcGc();
            #endif

            // FTL_ProcBgTrimTable();
            //// TODO: The following code should be removed when LPFTL feature enable
            // __wfi();
            //Debug_Log(cLogMediaFtlLut, cLogInfo, ("%s: LPFTL Run\n"));
            //----------Use for UART Test------------
            //if(gFuncTrigger == 1)
            //{
            //    FTL_LogRebuildFragment(gFtlLogInfo.logCnt , 0);
            //    gFuncTrigger = 0;
            //}
            //-----------------------------------------
            #if (XOR_CQ_ENABLE_CPU == TRUE)
            if (XOR_CQ_ACT)
            {
                BEGIN_LUT_PERF_COUNTER();
                HalXor_UpdateJobStatus(pXorQueueMgr);
                STAGE_LUT_PERF_COUNTER(cLc_Xor_UpdateJobStatus);
            }
            #endif
            STAGE_LUT_PERF_COUNTER_MAIN();

            #if (NPD_FEATURE_ENABLE)
            BEGIN_LUT_PERF_COUNTER();
            Lut_ProcNpd();
            STAGE_LUT_PERF_COUNTER(cLc_ProcNpd);
            #endif

            #if (WORKLOADLOG_ENABLE == TRUE)
            if (gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_WORKLOADLOG])
            {
                LutMsg_t* pMsg = LutMsg_PopHead(FMSG_POOL_WAIT_WORKLOADLOG);
                WorkLoadLogRecord_SaveEntry(pMsg->ipcParam[0]);
                gWllLutMsgCnt++;
            }
            if (gWLLInfo.wrWaitCnt > 0)
            {
                WorkLoadLogFlush_ProcWait((uint32_t)gWLLInfo.waitBuf + ((gWLLInfo.wrWaitCnt -1) * WLL_FLUSH_SIZE), WLL_PP_WRITE);
            }
            #endif
            #if SUPPORT_POWER_DOWN
            Lut_CheckCoreIdle();
            if(gIdleCount > IDLE_COUNT_TO_POWERDOWN)
            {
                PowerDown_CoreIdleEntry();
                gIdleCount = 0;
            }
            #endif
        #endif
    }
}

#if CO_SUPPORT_LOGPAGE_SMART
static void LutMsg_Smartinit(void){

}

DRAM_CODE
void Lut_SmartBackup(void){
    if( gNvmeSmartLutlog){
        Lut_SmartAttrOperation();
        SYSINFO->d.LogInfo.d.LogSmart.overHeatWarnTime    = overHeatWarnTime;
        SYSINFO->d.LogInfo.d.LogSmart.overHeatCritTime    = overHeatCritTime;
        SYSINFO->d.LogInfo.d.LogSmart.pwrOnHrs[0]         = pwrOnHrs[0];
        SYSINFO->d.LogInfo.d.LogSmart.pwrOnHrs[1]         = pwrOnHrs[1];
        SYSINFO->d.LogInfo.d.LogSmart.ctrlBusyTime[0]     = ctrlBusyTime[0];
        SYSINFO->d.LogInfo.d.LogSmart.ctrlBusyTime[1]     = ctrlBusyTime[1];

        SYSINFO->d.LogInfo.d.LogSmart.dataUniRd[0]        = gNvmeSmartIOBackuplog->dataUnitsRead[0];
        SYSINFO->d.LogInfo.d.LogSmart.dataUniRd[1]        = gNvmeSmartIOBackuplog->dataUnitsRead[1];
        SYSINFO->d.LogInfo.d.LogSmart.dataUniWr[0]        = gNvmeSmartIOBackuplog->dataUnitsWritten[0];
        SYSINFO->d.LogInfo.d.LogSmart.dataUniWr[1]        = gNvmeSmartIOBackuplog->dataUnitsWritten[1];
        SYSINFO->d.LogInfo.d.LogSmart.hostRdCmd[0]        = gNvmeSmartIOBackuplog->hostReadCommands[0];
        SYSINFO->d.LogInfo.d.LogSmart.hostRdCmd[1]        = gNvmeSmartIOBackuplog->hostReadCommands[1];
        SYSINFO->d.LogInfo.d.LogSmart.hostWrCmd[0]        = gNvmeSmartIOBackuplog->hostWriteCommands[0];
        SYSINFO->d.LogInfo.d.LogSmart.hostWrCmd[1]        = gNvmeSmartIOBackuplog->hostWriteCommands[1];

        SYSINFO->d.LogInfo.d.LogSmart.badPoolBlkCnt       = gNvmeSmartLutlog->badPoolBlkCnt;
        SYSINFO->d.LogInfo.d.LogSmart.availableSpare      = gNvmeSmartLutlog->availableSpare;
        SYSINFO->d.LogInfo.d.LogSmart.percentageUsed      = gNvmeSmartLutlog->percentageUsed;
        SYSINFO->d.LogInfo.d.LogSmart.pwrOnSec            = pwrOnSec;

        SYSINFO->d.LogInfo.d.LogSmart.dram1BitErrorCount += smDram1bitErrorCnt;
        SYSINFO->d.LogInfo.d.LogSmart.dram2BitErrorCount += smDram2bitErrorCnt;
        SYSINFO->d.LogInfo.d.LogSmart.Sram1BitErrorCount += smSram1bitErrorCnt;
        SYSINFO->d.LogInfo.d.LogSmart.Sram2BitErrorCount += smSram2bitErrorCnt;

        #if (!PLP_SERVICE_TEST)
        SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_WRITE, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
        #endif
    }
}
DRAM_CODE
void Host_SmartBackup(void){
    if( gNvmeSmartIOBackuplog){
        SYSINFO->d.LogInfo.d.LogSmart.dataUniRd[0] = gNvmeSmartIOBackuplog->dataUnitsRead[0];
        SYSINFO->d.LogInfo.d.LogSmart.dataUniRd[1] = gNvmeSmartIOBackuplog->dataUnitsRead[1];
        SYSINFO->d.LogInfo.d.LogSmart.dataUniWr[0] = gNvmeSmartIOBackuplog->dataUnitsWritten[0];
        SYSINFO->d.LogInfo.d.LogSmart.dataUniWr[1] = gNvmeSmartIOBackuplog->dataUnitsWritten[1];
        SYSINFO->d.LogInfo.d.LogSmart.hostRdCmd[0] = gNvmeSmartIOBackuplog->hostReadCommands[0];
        SYSINFO->d.LogInfo.d.LogSmart.hostRdCmd[1] = gNvmeSmartIOBackuplog->hostReadCommands[1];
        SYSINFO->d.LogInfo.d.LogSmart.hostWrCmd[0] = gNvmeSmartIOBackuplog->hostWriteCommands[0];
        SYSINFO->d.LogInfo.d.LogSmart.hostWrCmd[1] = gNvmeSmartIOBackuplog->hostWriteCommands[1];
        #if (!PLP_SERVICE_TEST)
        SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_WRITE, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
        #endif
    }
}
#endif

#if SUPPORT_POWER_DOWN
static inline void Lut_CheckCoreIdle(void)
{
    // msgCount conditions are changed for 16T npd patrol read speed
    if (gLutMsgInfo.msgCnt[FMSG_POOL_FREE] + gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_NPD] == FTL_MSG_NUM)
    {
        if (gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_NPD] <= 1)
        {
            if (gIdleFlag)
            {
                #if (NPD_FEATURE_ENABLE)
                if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] >= (FIO_MAX_REQ_NUM - NPD_PR_ONESHOT_USE_REQ_NUM)) // reserved for npd patrol read
                #else
                if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] >= FIO_MAX_REQ_NUM)
                #endif
                {
                    if (gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt == 0)
                    {
                        #if (!CHK_FW_TYPE(FW_AGING))
                        if (gGcL2pMsgInfo.msgCnt[GC_MSG_POOL_FREE] == GC_MAX_L2P_MSG_CNT)
                        #endif
                        {
                            gIdleCount++;
                            return;
                        }
                    }
                }
            }
            else
            {
                gIdleFlag = TRUE;
            }
        }
    }

    if (gIdleCount) gIdleCount = 0;
    if (smIdlePwrDnRdy[_CPU_FUNC_]) smIdlePwrDnRdy[_CPU_FUNC_] = false;
}
#endif
// SPOR Rebuild Related Code
MODULE_SECTION_CODE_DRAM
#if (PLP_SERVICE_TEST)
#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
DRAM_CODE static void Lut_RaidStatusRebuild(void)
{
    uint8_t idx, raidIdx, jobCnt, pool, cnt;
    uint8_t reqCnt[RAID_REQ_POOL_COUNT] = {0};
    RaidReq_t* pRaidReq;

    for(idx=0; idx<RAID_MAX_REQ_NUM; idx++)
    {
        //ASSERT(idx + RAID_REQ_NUM_TLC<49); //45
        gRaidReqBuf[idx].wlIdx           = SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].wlIdx;
        gRaidReqBuf[idx].sRuIdx          = SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].sRuIdx;
        gRaidReqBuf[idx].raidGroup       = SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].raidGroup;
        gRaidReqBuf[idx].reqDoneCnt      = SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].reqDoneCnt;
        if(SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].nextIdx == MASK(6))
        {
            gRaidReqBuf[idx].next        = NULL;
        }
        else
        {
            gRaidReqBuf[idx].next        = &gRaidReqBuf[(SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].nextIdx) - RAID_REQ_NUM_TLC];
        }

        reqCnt[SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].pool]++;
        if(SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].poolIdx == 0)// head
        {
            gRaidReqInfo->head[SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].pool] = &gRaidReqBuf[idx];
        }
    }
    for(pool=0; pool<RAID_REQ_POOL_COUNT; pool++)
    {
        gRaidReqInfo->reqCnt[pool] = jobCnt = reqCnt[pool];
        pRaidReq = gRaidReqInfo->head[pool];
        while((pRaidReq!=NULL) && (--jobCnt))
        {
            pRaidReq = pRaidReq->next;
        }
        gRaidReqInfo->tail[pool] = pRaidReq;
    }
    // debug log
    for(idx=0; idx<RAID_MAX_REQ_NUM; idx++)
    {
        Debug_Log(cLogSpor, cLogDebug,("[BUFF] idx[%02x] wl|%04x sRu|%04x Group|%02x DCnt|%02x Next|%02x Pool|%02x poolIdx|%02x\n",
            idx,
            SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].wlIdx,       SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].sRuIdx,
            SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].raidGroup,   SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].reqDoneCnt,
            SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].nextIdx,     SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].pool,
            SYSINFO->d.MiscData.d.raidInfo[idx + RAID_REQ_NUM_TLC].poolIdx));
        Debug_Log(cLogSpor, cLogDebug,("[BUFF] idx[%02x] wl|%04x sRu|%04x Group|%02x DCnt|%02x Next|%02x\n",
            idx,
            gRaidReqBuf[idx].wlIdx,     gRaidReqBuf[idx].sRuIdx,
            gRaidReqBuf[idx].raidGroup, gRaidReqBuf[idx].reqDoneCnt,
            gRaidReqBuf[idx].next == NULL ? RAID_GROUP_MASK : gRaidReqBuf[idx].next->raidGroup));
    }
    for(pool=0; pool<RAID_REQ_POOL_COUNT; pool++)
    {
        Debug_Log(cLogSpor, cLogDebug,("[BUFF] pool[%02x] head|%04x tail|%04x Cnt|%02x\n",
            pool,
            gRaidReqInfo->head[pool]->raidGroup,
            gRaidReqInfo->tail[pool]->raidGroup,
            gRaidReqInfo->reqCnt[pool]));
    }
}

DRAM_CODE void Lut_RaidRebuild(void)
{
    // debug log
    for(uint8_t idx=0; idx<RAID_MAX_REQ_NUM; idx++)
    {
        Debug_Log(cLogSpor, cLogDebug,("[LUT ] idx[%02x] wl|%04x sRu|%04x Group|%02x DCnt|%02x Next|%02x\n",
        idx, gRaidReqBuf[idx].wlIdx, gRaidReqBuf[idx].sRuIdx,
        gRaidReqBuf[idx].raidGroup, gRaidReqBuf[idx].reqDoneCnt,
        gRaidReqBuf[idx].next->raidGroup));
    }
    for(uint8_t pool=0; pool<RAID_REQ_POOL_COUNT; pool++)
    {
        Debug_Log(cLogSpor, cLogDebug,("[LUT ] pool[%02x] head|%04x tail|%04x Cnt|%02x\n",
        pool, gRaidReqInfo->head[pool]->raidGroup, gRaidReqInfo->tail[pool]->raidGroup,
        gRaidReqInfo->reqCnt[pool]));
    }
}

DRAM_CODE void Lut_SporRaidRecovery(uint8_t status)
{
    FioReq_t*   pReq;
    RaidReq_t*  pRaidReq;

    pReq = gFioReqInfo->head[FIO_REQ_POOL_SLC_RAID_RECOVERY];

    // Raid_ProcIssueSlcRecovery(pReq, TRUE, FALSE);
    Raid_ProcIssueSlcRecovery(pReq, status, BYTE_MASK); // 1 pRaidReq, 32 pXorReq; pXorReq -> FIO_REQ_POOL_POR_RAID_RECOVERY

    if (pReq->sq.readRaidGroup != BYTE_MASK)
    {
        pRaidReq = (RaidReq_t*)&gRaidReqBuf[pReq->sq.readRaidGroup - RAID_REQ_NUM_TLC];
        if (pRaidReq->procDie == gRaidRecoverDieIssueMax[pReq->sq.readRaidGroup - RAID_REQ_NUM_TLC])
        {
            pReq->sq.readRaidGroup = 0;
            pRaidReq->procDie = 0;
            FIO_PopReqHead(FIO_REQ_POOL_SLC_RAID_RECOVERY);
        }
    }
}

#endif

static void Lut_HandleBufferMsg(void)
{
    tFMSG_CMD_STATUS cmdStatus;
    cmdStatus = FMSG_CMD_POSTPONE;
    uint16_t jobCnt = 0;

    LutCore_SporHandleFEIpcMsg();
    // last check of UpdateVac
    if(gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_PROC])
    {
        jobCnt = gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_PROC];
        while (jobCnt--)
        {
            MsgRW_t* pMsg;

            pMsg = (MsgRW_t*)LutMsg_PopHead(FMSG_POOL_WAIT_PROC);
            ASSERT(pMsg != NULL);
            if(pMsg->xferEntry.opCode == cLutOpUpdateVac)
            {
                cmdStatus = gLutProcMsgFuncTable[pMsg->xferEntry.opCode].fptr((LutMsg_t*)pMsg);
                Debug_Log(cLogSpor, cLogInfo, ("[LUT ] Deal with Updata Vac Cmd in WAIT_PROC\n"));
            }
            else
            {
                FMSG_PushPool(FMSG_CMD_POSTPONE, (LutMsg_t*)pMsg);
            }
        }
    }
}

static void Lut_SporRebuild()
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t addr    = SFH_PLPINFO_BYTE + (SFLASH_SIZE_SECTOR * smSDNorSlot);
    Error_t  error   = cEcNoError;
    uint32_t size    = sizeof(PlpStateInfo_t);
    uint16_t retryCount = 3;

    // handle IPCC from Buffer
    smLutRebuildDone = FALSE;
    while(!smBufferRebuildDone)
    {
        Lut_HandleBufferMsg();
    }
    gPlpMediaIssue = 0;
    gPlpRaidIssue  = 0;

    error = HalSflash_Read(deviceId, (void*)&gPlpStateInfo, addr, size, pSfDevices); // read plpState in NOR
    if(error)
    {
        #if (PLP_FAIL_FACTOR)
        DebugDump_Trigger(MAIN_STOP_TOC_READ_ERROR, 0, 0, __FILE__, __LINE__);
        #endif
        ASSERT(0);
    }

    if(gPlpStateInfo.stateTag == PLP_TAG_PLP)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR LUT] SPOR event detected, start to rebuild\n"));
        Debug_Log(cLogSpor, cLogInfo,("[SPOR LUT] stateTag|%x MiniSru|%x\n", gPlpStateInfo.stateTag, gPlpStateInfo.miniSru));

        PlpAreaInfo_t* areaInfo;
        areaInfo = (PlpAreaInfo_t*)(((uint32_t)&gPlpStateInfo) + PLP_HEADER_AREA_SIZE); // move to first areaInfo
        for(uint8_t idx = 0; idx < (PLP_AREA_TOTAL_CNT); idx++)
        {
            if(areaInfo[idx].tag != DWORD_MASK)
            {
                Debug_Log(cLogSpor, cLogInfo, ("[LUT ] Area[%02x] Tag|%x aucnt|%04x Paa|%x\n", idx, areaInfo[idx].tag,
                areaInfo[idx].auCnt,  areaInfo[idx].startPaa));
            }
        }
        // ToDo: FTL RAID
        #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        Lut_RaidRebuild();
        #endif
    }
    else
    {
       Debug_Log(cLogSpor, cLogInfo,("[SPOR LUT] No SPOR event detected\n"));
    }
}
void Lut_PlpProcMediaDone(void)
{
    MsgReqCq_t* pMsg;
    FioReq_t*   pReq;
    uint8_t     localQID;

    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        while (gMediaReqCnt[idx])
        {
            localQID = cB02Lut_CqReqDone + idx;

            pMsg = (MsgReqCq_t*)HalIpcc_PopConsumerQueueEntry(gLutIpccCqMgr[localQID], sizeof(MsgReqCq_t));
            if (pMsg != NULL)
            {
                // TODO: Copy pMsg Information to gFioReqBuf[] buffer (PAUL)
                pReq = &gFioReqBuf[pMsg->reqHdr.rid];

                #if (PLP_TEST_READ_FAIL)
                if (pReq->sq.css == BE_REQ_SPOR && pReq->reqHdr.op == cReqMediaReadSlc)
                {
                    // if ((pReq->reqHdr.die % 16) == 7)
                    if (1)
                    {
                        pMsg->reqHdr.status = 1;
                    }
                }
                #endif

                if (pMsg->reqHdr.status)
                {
                    if(pReq->sq.css == BE_REQ_SPOR)
                    {
                        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] Read error|%x\n", pMsg->reqHdr.status));
                        if (pReq->reqHdr.op == cReqMediaReadSlc)
                        {
                            // start recovery flow
                            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
                            Raid_ProcRecovery(pReq);
                            #endif
                        }
                        else
                        {
                            ASSERT(0);
                        }
                    }
                    else gLutReqErrorFT[pReq->sq.css](pReq);
                }
                else
                {
                    if(pReq->sq.css == BE_REQ_SPOR)
                    {
                        gPlpMediaIssue--;
                        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
                    }
                    else gLutReqDoneFT[pReq->sq.css](pReq);
                }
                HalIpcc_UpdateConsumerQueueRdPtr(gLutIpccCqMgr[localQID], sizeof(MsgReqCq_t));
                gMediaReqCnt[idx]--;
            }
            else
            {
                break;
            }
        }
    }
}

void Lut_PlpProcBeReq(FioReq_t* pReq)
{
    // Send FIO to BE Directly
    void*      pEntry;
    uint32_t   dataSize = sizeof(FioReqHeader_t) + sizeof(FioReqSq_t);
    uint8_t    localQID;
    bool       success  = FALSE;

    localQID = cLutB0_SqIoCmd + BE_CORE_ID(pReq->reqHdr.die);

    do
    {
        if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[localQID], sizeof(MsgReqSq_t))) != NULL)
        {
            MEM_COPY((void*)pEntry, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));
            HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[localQID], sizeof(MsgReqSq_t));
            gMediaReqCnt[(localQID - cLutB0_SqIoCmd)]++;
            if (pReq->sq.css == BE_REQ_SPOR)
            {
                gPlpMediaIssue++;
            }
            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
            else if (pReq->sq.css == BE_REQ_RAIDXOR || pReq->sq.css == BE_REQ_DATAOUT)
            {
                gPlpRaidIssue++;
            }
            #endif
            else
            {
                D_PRINTF("[LUT ] Invalid CSS|%x\n", pReq->sq.css);
                ASSERT(0);
            }

            success = TRUE;
        }
        else
        {
            Debug_Log(cLogSpor, cLogInfo, ("[BUFFER] No Free IPCC to BE\n"));
            Lut_PlpProcMediaDone();
        }
    }while(!success);
}

static void Lut_ReadPage(uint32_t plpBlk, uint32_t die, uint8_t plane, uint32_t page, uint64_t bufferAddress)
{
    FioReq_t* pReq;
    Paa_t     paa;
    uint16_t  paaIdx, startPlane, planeCount, sRu;

    pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    paa.all = 0;
    pReq->pMsgHost        = NULL;
    pReq->reqHdr.op       = cReqMediaReadSlc;
    pReq->sq.css          = BE_REQ_SPOR;
    pReq->sq.flag         = FIO_F_NO_MKERR;
    //pReq->sq.paaAddr      = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)];
    pReq->reqHdr.readFlowCtrl = cXferFwll;

    pReq->reqHdr.auFmt    = cMediaAuFmtE2e512BAux; //cMediaAuFmtE2e4KB;
    pReq->reqHdr.die      = MINIRU_TO_DIE(plpBlk, die);
    // pReq->lutSq.bufAddr   = (addr >> SSD_ADDR_SHIFT);
    pReq->sq.bufAddr      = bufferAddress >> SSD_ADDR_SHIFT;
    pReq->reqHdr.cpuId    = _CPU_FUNC_;
    pReq->sq.auxAddr      = ((uint32_t)gFtlAuxBufAddr);

    paaIdx = 0;
    startPlane = plane;
    planeCount = startPlane + 1; // Single plane
    sRu       = MINIRU_TO_SRU(plpBlk);
    pReq->sRu = sRu;
    paa.b.lun = DIE_TO_LN(pReq->reqHdr.die);
    paa.b.ce  = DIE_TO_CE(pReq->reqHdr.die);
    paa.b.ch  = DIE_TO_CH(pReq->reqHdr.die);
    paa.b.page= page;
    for (uint8_t pl = startPlane; pl < planeCount; pl++)
    {
        paa.b.block = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(pReq->reqHdr.die, sRu, pl)];
        paa.b.plane = pl;
        //gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid) + paaIdx] = paa;
        // Debug_Log(cLogFtl, cLogInfo, ("[FTL ] SRU|%2d DIE|%3d Paa|%8X\n",
        //     sRu, pReq->reqHdr.die, gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid) + paaIdx].all));
        paaIdx++;
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] F SRU|%2d DIE|%3d CH.CE.LUN|%2d.%1d.%1d Wl|%3d Pl|%1d -> B|%4X\n",
            sRu, pReq->reqHdr.die, paa.b.ch, paa.b.ce, paa.b.lun, paa.b.page, pl, paa.b.block));
    }
    pReq->sq.paaAddr = paa.all;
    pReq->sq.paaCnt = paaIdx * gNfInfo.numFrag;
    Lut_PlpProcBeReq(pReq);
}

static void Lut_ReadFromNand(Paa_t paa, uint32_t plpBlk, uint64_t bufferAddress, uint32_t auCnt)
{
    Paa_t    paaChkbadBlock;
    uint64_t buffer;
    uint8_t  phyDie, logDie, readCnt, plane;
    // phyDie = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
    // logDie = phyDie - ((plpBlk%SRU_PER_MINI_CNT) * MINISRU_PER_DIE);
    logDie = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
    plane  = paa.b.plane;
    readCnt = 0;
    Debug_Log(cLogSpor, cLogInfo, ("[SPOR] Start read from NAND ReqCnt|%x AuCnt|%x\n", gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE], auCnt));
    do
    {
        while(!gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
        {
            Debug_Log(cLogSpor, cLogInfo, ("[F] No Free Fio\n"));
            Lut_PlpProcMediaDone();
        }
        #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        if(logDie != gSlcBadBlk[plpBlk].raidPu)
        #endif
        {
            // Paa Info
            paaChkbadBlock.all     = 0;
            paaChkbadBlock.b.lun   = DIE_TO_LN(logDie);
            paaChkbadBlock.b.ce    = DIE_TO_CE(logDie);
            paaChkbadBlock.b.ch    = DIE_TO_CH(logDie);
            paaChkbadBlock.b.plane = plane;
            paaChkbadBlock.b.page  = paa.b.page;
            paaChkbadBlock.b.block = plpBlk;

            if (!FTL_ChkBadBlock(paaChkbadBlock))
            {
                paa.b.lun     = DIE_TO_LN(logDie);
                paa.b.ce      = DIE_TO_CE(logDie);
                paa.b.ch      = DIE_TO_CH(logDie);

                buffer        = bufferAddress + (readCnt * gNfInfo.numFrag * gNfInfo.sizeFrag);

                Lut_ReadPage(plpBlk, logDie, plane, paa.b.page, buffer);
                if(++plane == gNfInfo.numPlane)
                {
                    plane = 0;
                    if (++logDie == gSlcBadBlk[plpBlk].raidPu)
                    {
                        logDie = 0;
                        paa.b.page++;
                    }
                }
                readCnt++;
                auCnt -= gNfInfo.numFrag; // single plane in SLC
            }
            else
            {
                if (++logDie == gSlcBadBlk[plpBlk].raidPu)
                {
                    logDie = 0;
                    paa.b.page++;
                }
            }
        }
        #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        else
        {
            if (++logDie == gSlcBadBlk[plpBlk].raidPu)
            {
                logDie = 0;
                paa.b.page++;
            }
        }
        #endif
    }while(auCnt);

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    while(gPlpMediaIssue || gPlpRaidIssue || gFioReqInfo->reqCnt[FIO_REQ_POOL_SLC_RAID_RECOVERY] || gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_RAID_RECOVERY])
    #else
    while(gPlpMediaIssue)
    #endif
    {
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_SLC_RAID_RECOVERY] && gPlpRaidIssue == 0) // Recovery RAID
        {
            Lut_SporRaidRecovery(RAID_PLP);
        }

        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_RAID_RECOVERY]) // Send FIO to BE
        {
            FioReq_t* pRaidFioReq;
            pRaidFioReq = FIO_PopReqHead(FIO_REQ_POOL_SPOR_RAID_RECOVERY);
            Lut_PlpProcBeReq(pRaidFioReq);
        }
        #endif
        Lut_PlpProcMediaDone();
    }
}

#if (POR_FTL_RAID_RECOV_DEBUG_TEST)
DRAM_CODE void Lut_PorRaidRecoveryInitDebug(void)
{
    SRAND(HalTimer_ReadGlobalTimerTick());
    gPorFtlRaidTest[0] = RANDOM(4); // for lastLog
    SRAND(HalTimer_ReadGlobalTimerTick());
    gPorFtlRaidTest[1] = RANDOM(MINISRU_PER_DIE); // for ftl table miniDie
    SRAND(HalTimer_ReadGlobalTimerTick());
    gPorFtlRaidTest[2] = RANDOM((FTL_PAGE_NUM / FTL_PAGE_TYPE_NUM)); // for ftl table page
    SRAND(HalTimer_ReadGlobalTimerTick());
    gPorFtlRaidTest[3] = RANDOM(4); // 0:for ftl no raid, 1:raid recovery success, 2:raid parity fail, 3: raid xor fail

    for(uint8_t i = 0; i < 4; i++)
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[FTL ] i|%2d test|%2d\n", i, gPorFtlRaidTest[i]));
    }

    if (gPorFtlRaidTest[0] == 0)
    {
        gMiniPaaLastLog.all = SYSINFO->d.FtlData.d.LastLogAddr;
    }
    else if (gPorFtlRaidTest[0] == 1)
    {
        gMiniPaaLastLog.all = SYSINFO->d.FtlData.d.LastLogAddr;
        gMiniPaaLastLog = FTL_GetNextPage(gMiniPaaLastLog);
        gMiniPaaLastLog = FTL_GetNextPage(gMiniPaaLastLog);
    }
    else // gPorFtlRaidTest[0] == 2 or 3
    {
        gMiniPaaLastLog.all = DWORD_MASK;
    }

    gMiniPaaFtlTable.b.ch = DIE_TO_CH(gPorFtlRaidTest[1]);
    gMiniPaaFtlTable.b.ce = DIE_TO_CE(gPorFtlRaidTest[1]);
    gMiniPaaFtlTable.b.lun = DIE_TO_LN(gPorFtlRaidTest[1]);
    gMiniPaaFtlTable.b.page = gPorFtlRaidTest[2];

    Debug_Log(cLogSysInfo, cLogInfo, ("[LUT] gMiniPaaLastLog: all|%x B|%2d CH.CE.LUN|%2d.%1d.%1d Page|%4d Pl|%1d\n",
        gMiniPaaLastLog.all,
        gMiniPaaLastLog.b.block, gMiniPaaLastLog.b.ch, gMiniPaaLastLog.b.ce, gMiniPaaLastLog.b.lun,
        gMiniPaaLastLog.b.page, gMiniPaaLastLog.b.plane ));
    Debug_Log(cLogSysInfo, cLogInfo, ("[LUT] gMiniPaaFtlTable: B|%2d CH.CE.LUN|%2d.%1d.%1d Page|%4d Pl|%1d\n",
        gMiniPaaFtlTable.b.block, gMiniPaaFtlTable.b.ch, gMiniPaaFtlTable.b.ce, gMiniPaaFtlTable.b.lun,
        gMiniPaaFtlTable.b.page, gMiniPaaFtlTable.b.plane ));
}

DRAM_CODE uint8_t Lut_PorRaidRecoveryCompareDebug(FioReq_t* pReq)
{
    Paa_t paa;
    paa.all = pReq->sq.paaAddr;
    uint32_t page = paa.b.page;
    uint32_t die = pReq->reqHdr.die;
    uint32_t miniDie = (die % MINISRU_PER_DIE);
    uint32_t miniSru = ((pReq->sRu - FTL_RU_START) * SRU_PER_MINI_CNT + (die / MINISRU_PER_DIE));

    uint32_t miniDieLastLog = LEH_TO_DIE(gMiniPaaLastLog.b.lun, gMiniPaaLastLog.b.ce, gMiniPaaLastLog.b.ch);
    if ((gPorLastLogRebuild == TRUE) && (miniDie == miniDieLastLog) &&
        (page == gMiniPaaLastLog.b.page) && (pReq->sq.css == BE_REQ_POR))
    {
        Debug_Log(cLogFtl, cLogInfo, ("[FTL] LastLogError: gMiniPaaLastLog.all|%x B|%2d CH.CE.LUN|%2d.%1d.%1d Page|%4d Pl|%1d\n",
            paa.all,
            paa.b.block, paa.b.ch, paa.b.ce, paa.b.lun,
            paa.b.page, paa.b.plane ));
        return TRUE;
    }

    uint32_t miniDieFtlTable = LEH_TO_DIE(gMiniPaaFtlTable.b.lun, gMiniPaaFtlTable.b.ce, gMiniPaaFtlTable.b.ch);
    if ( (gPorRebuild == TRUE) && (gPorFtlRaidTest[3] != 0) && (gPorRaidRetryTag == TRUE) &&
        ((miniDie == miniDieFtlTable) && (page == gMiniPaaFtlTable.b.page)) && (pReq->sq.css == BE_REQ_POR) )
    {
        gPorRaidRetryTag = FALSE;
        Debug_Log(cLogFtl, cLogInfo, ("[FTL] FtlTableError: gMiniPaaFtlTable.all|%x B|%2d CH.CE.LUN|%2d.%1d.%1d Page|%4d Pl|%1d\n",
            paa.all,
            paa.b.block, paa.b.ch, paa.b.ce, paa.b.lun,
            paa.b.page, paa.b.plane ));
        return TRUE;
    }
    if ( (gPorRebuild == TRUE) && (gPorFtlRaidTest[3] == 2) && (pReq->sq.css == BE_REQ_DATAOUT) )
    {
        Debug_Log(cLogFtl, cLogInfo, ("[FTL] parityError: pReq->sq.css|%d\n",
            pReq->sq.css));
        return TRUE;
    }
    if ( (gPorRebuild == TRUE) && (gPorFtlRaidTest[3] == 3) && ((die % MINISRU_PER_DIE) == 5) &&
        (pReq->sq.css == BE_REQ_RAIDXOR) )
    {
        Debug_Log(cLogFtl, cLogInfo, ("[FTL] raidXorError: pReq->sq.css|%d die|%d\n",
            pReq->sq.css, die));
        return TRUE;
    }
    return FALSE;
}
#endif

static void Lut_DumpBuffer(uint32_t buffer, uint32_t auCnt)
{
    uint32_t auSize = gNfInfo.sizeFrag;
    if(auCnt==0)return;
    do
    {
        // Debug_DumpMemU32CrossAu(buffer, auSize, 16);
        Debug_DumpMemU32((uint32_t)buffer, 4096);
        buffer += auSize; ///< TODO: Need to revisit
    }
    while (--auCnt);
}
#endif
