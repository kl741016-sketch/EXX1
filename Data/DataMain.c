/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "AutoInit.h"
#include "HalIpcc.h"
#include "MrvlGen.h"
#include "SyncAck.h"
#include "NvmeFwia.h"
#include "DataMsg.h"
#include "DataMsgProc.h"
#include "DataProcessorIpc.h"
#include "DataMain.h"
#include "Timer.h"
#include "MemIo.h"
#include "Fio.h"
#include "Cache.h"
#include "FirmwareConfig.h"
#include "Ftl.h"
#include "HalPae.h"
#include "SysTypes.h"
#include "Mcod.h"
#include "DeviceProperty.h"
#include "IdlePowerDown.h"

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
#include "Raid.h"
#endif

#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDump.h"
#endif
#if (WORKLOADLOG_ENABLE == TRUE)
#include "WorkLoadLogRecord.h"
#endif
#include "TraceLogRecord.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
const uint32_t gAuFmtSize[5] =
{   (CACHE_DEFAULT_SIZE),

    #if (METADATA_FUNC_SUPPORT == TRUE)
    (CACHE_DEFAULT_SIZE + META_SIZE_64B),
    #endif

    (CACHE_DEFAULT_SIZE),

    #if (METADATA_FUNC_SUPPORT == TRUE)
    (CACHE_DEFAULT_SIZE + META_SIZE_8B),
    (CACHE_DEFAULT_SIZE + META_SIZE_64B)
    #endif
};

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
uint64_t            gFtlFragStartAddr;
uint32_t*           gFtlTable;
uint32_t            gNsidStartIdx[FTL_NS_COUNT];
uint32_t*           gFtlMsbBmp;
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
uint64_t            LatencyMonTimer;
#endif
//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
void                              Data_StartTask(void);
void                              Data_OneTimeInit(void);
ATTR_ALWAYS_INLINE void           Data_ServiceLoop(void);
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
void Data_OPCLatencyMonitorOneTimeInit();
void PLP_BackupLatencyMonitorData(void);
#endif
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
NfInfo_t              gNfInfo;
uint8_t               gFtlMsbEnable;
NvmeSsd_t*            gSsdTable;
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
uint32_t*             gRaidReadBuf;
uint64_t              gRaidBackup;//RAID_MAX_REQ_NUM
uint32_t              gRaidErrDie;
uint8_t               gRaidErrAu;
uint8_t               gRaidErridx;
uint8_t               gRaidPaaCnt;
#endif
uint32_t              gL2pUpdateCount = 0;
uint32_t              gTrimMcodCount = 0;
uint32_t              gIdleCount;
bool                  gIdleFlag;

#if (CO_SUPPORT_SMART_ADD)
#if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
uint64_t graidRecoveryRD0FailCnt = 0;
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
uint64_t graidRecoveryRD1FailCnt = 0;
#endif
#endif

uint8_t pServiceCnt = DATA_SERVICE_IO_PER_LOOP;
#if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
uint16_t gRD0CmdCnt = 0;
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
uint16_t gRD1CmdCnt = 0;
#endif
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    DATA - OneTimeInit\n
    @param[in] none
    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Data_OneTimeInit(void)
{
    uint64_t remapAddr = 0x1000000000 + ((uint64_t)(0x0040000000) * (uint64_t)(cPaePage0));
    bool bTimeout = false;
    D_PRINTF("[DATA] OneTimeInit on Core|%d\n", HalCpu_GetCoreId());

    if (!HalIpcc_IsEnabled())
    {
        Debug_Log(cLogErrorLog, cLogError, ("IPC NotRdy\n"));
        while (!HalIpcc_IsEnabled());
    }
    SET_INIT_BMP(cInitBmpDataIpccDone);


    Data_MsgInitQueue();
    Cache_OneTimeInit();
    // Cache_DumpInfo(1); // make sure readBufBMP == 0
    SET_INIT_BMP(cInitBmpDataCache);

    Mrvl_WaitUntil((smFwiaInitFlag == true), 160000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogCommon, cLogError,("FWIA Init TO\n"));
        ASSERT(FALSE); // DebugDumpNote
    }

    bTimeout = false;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    Raid_ReqInit();
    #endif

    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)

    //Init FWLL Sq
    HalFwQueueMgr_t *pAddr = NvmeFwia_InitSq(cNvmeFwiaDp0FwllXferQueue, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t), MAX_DATA_MSG_COUNT);
    gNvmeFwiaDp0SqMgr[cNvmeFwiaFwllSq] = pAddr;
    NvmeFwia_PresetIoCmdQueue(pAddr);

    //Init FWLL Cq
    pAddr = NvmeFwia_InitCq(cNvmeFwiaDp0FwllXferQueue, MAX_DATA_MSG_COUNT, 0);
    gNvmeFwiaDp0CqMgr[cNvmeFwiaFwllDoneCq] = pAddr;

    //Init HWLL Read Sq
    pAddr = NvmeFwia_InitSq(cNvmeFwiaDp0HwllXferQueue, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaHwllXferEntry_t), MAX_DATA_MSG_COUNT);
    gNvmeFwiaDp0SqMgr[cNvmeFwiaHwllSq] = pAddr;
    NvmeFwia_PresetHwllReadCmdQueue(pAddr);

    //Init HWLL read CQ(CC/DTD)
    pAddr = NvmeFwia_InitCq(cNvmeFwiaDp0HwllXferQueue, MAX_DATA_MSG_COUNT, 0);
    gNvmeFwiaDp0CqMgr[cNvmeFwiaHwllDoneCq] = pAddr;

    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)

    //Init FWLL Sq
    HalFwQueueMgr_t *pAddr = NvmeFwia_InitSq(cNvmeFwiaDp1FwllXferQueue, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t), MAX_DATA_MSG_COUNT);
    gNvmeFwiaDp1SqMgr[cNvmeFwiaFwllSq] = pAddr;
    NvmeFwia_PresetIoCmdQueue(pAddr);
    //
    // //Init FWLL Cq
    pAddr = NvmeFwia_InitCq(cNvmeFwiaDp1FwllXferQueue, MAX_DATA_MSG_COUNT, 0);
    gNvmeFwiaDp1CqMgr[cNvmeFwiaFwllDoneCq] = pAddr;

    //Init HWLL Read Sq
    pAddr = NvmeFwia_InitSq(cNvmeFwiaDp1HwllXferQueue, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaHwllXferEntry_t), MAX_DATA_MSG_COUNT);
    gNvmeFwiaDp1SqMgr[cNvmeFwiaHwllSq] = pAddr;
    NvmeFwia_PresetHwllReadCmdQueue(pAddr);

    //Init HWLL read CQ(CC/DTD)
    pAddr = NvmeFwia_InitCq(cNvmeFwiaDp1HwllXferQueue, MAX_DATA_MSG_COUNT, 0);
    gNvmeFwiaDp1CqMgr[cNvmeFwiaHwllDoneCq] = pAddr;

    //Todo: need review initial wait flow.... looks not necessary
    // SYNC_UPD_DATA(cSyncItemSsdIdx, (void*)(&(smSSDTable.pHostSsd)), sizeof(NvmeSsd_t*));

    #endif

    do
    {
        Mrvl_WaitUntil((gNvmeInitDone == NVME_INIT_SIG), 5000 * 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogCommon, cLogError, ("NVMe init Timeout\n"));
            SharedVarsSoc_Dump();
        }
    } while (bTimeout);

    MEM_COPY((void*)&gNfInfo, (void*)FirmwareConfig_GetNfinfoPtr(), sizeof(NfInfo_t));
/////////////////////////
#if(FRC_ENABLE == TRUE)
    gFrcCounter   = (uint16_t*)       MEM_AllocDtcm(sizeof(uint16_t) * MAX_FRC_POOL , 4);
    MEM_CLR((void*)&gFrcCounter[0]  , (MAX_FRC_POOL)       * sizeof(uint16_t));
#endif
    gUncTaaUpdBuf = (TaaLaaUpdBuf_t*) MEM_AllocDtcm(sizeof(TaaLaaUpdBuf_t),  8);
    MEM_CLR(gUncTaaUpdBuf, sizeof(TaaLaaUpdBuf_t));

    #if (TCG_ENABLE)
    gTaaReadPba   = (TaaReadPba_t*)   MEM_AllocDtcm(sizeof(TaaReadPba_t)  * (((NUMBER_OF_HW_IO_CMD >> 1) + DATA_TCG_RESV))     ,   8);
    MEM_CLR(gTaaReadPba  , sizeof(TaaReadPba_t)  * ((NUMBER_OF_HW_IO_CMD >> 1) + DATA_TCG_RESV) );

    gHoldBufIdx   = (BuffHold_t*)     MEM_AllocDtcm(sizeof(BuffHold_t) * ((NUMBER_OF_HW_IO_CMD >> 1) + DATA_TCG_RESV), 8);
    MEM_CLR((void*)gHoldBufIdx, sizeof(BuffHold_t) * ((NUMBER_OF_HW_IO_CMD >> 1) + DATA_TCG_RESV));
    #else
    gTaaReadPba   = (TaaReadPba_t*)   MEM_AllocDtcm(sizeof(TaaReadPba_t)  * (NUMBER_OF_HW_IO_CMD >> 1)     ,   8);
    MEM_CLR(gTaaReadPba  , sizeof(TaaReadPba_t)  * (NUMBER_OF_HW_IO_CMD >> 1) );

    gHoldBufIdx   = (BuffHold_t*)     MEM_AllocDtcm(sizeof(BuffHold_t) * (NUMBER_OF_HW_IO_CMD >> 1), 8);
    MEM_CLR((void*)gHoldBufIdx, sizeof(BuffHold_t) * (NUMBER_OF_HW_IO_CMD >> 1));
    #endif
    // MEM_CLR((void*)&gDBadBlk[0]     , (MAX_DATA_UNC_COUNT) * sizeof(uint32_t));
    // MEM_CLR((void*)&gDUNC[0]        , (MAX_DATA_UNC_COUNT) * sizeof(uint64_t));
    // MEM_CLR((void*)&gDUNCpba[0]     , (MAX_DATA_UNC_COUNT) * sizeof(uint32_t));
    // MEM_CLR((void*)&gDataXfer2Msg[0], NUMBER_OF_HW_IO_CMD  * sizeof(uint32_t));
    MEM_CLR((void*)&gDataInfo       , sizeof(DataInfo_t));
    gDataInfo.raidReqCnt = 1;
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    gRaidReadBuf    = (uint32_t*)DDR_AllocBuffer("gRaidReadBuf", gNfInfo.sizeFullPage * gNfInfo.numPlane, 8);
    MEM_CLR(gRaidReadBuf     , ALIGN_CEIL(gNfInfo.sizeFullPage * gNfInfo.numPlane, 8));
#endif
#if(DATA_SRS_STATISTICS == TRUE)
    MEM_CLR((void*)&gDataStatistic, sizeof(DataStatisticTbl_t));
#endif
///////////////////
    FIO_OneTimeInit();
    SET_INIT_BMP(cInitBmpDataFIO);

#if (MCOD_READ_ENABLE == TRUE)
    //Init MCOD Queue [1]
    McodInitOtherCore();
    SET_INIT_BMP(cInitBmpDataMCOD);
#endif
    Debug_Log(cLogHostXfer, cLogInfo, ("[DATA] Initial Done\n"));

    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();
    uint32_t timer;

    while(1)
    {
        if(smLutInitDone == TRUE)
        {
            Debug_Log(cLogFtl, cLogInfo, ("[DATA] L2P Table Init CPL\n"));
            break;
        }
    }

    do
    {
        timer = HalTimer_GetElapsedTimeMsec(lastTick);
        if (timer > 180000)
        {
            D_PRINTF(" timeout!!,timer:%X\n",timer);
            Debug_Log(cLogFtl, cLogInfo, ("[DATA] Addr Timeout!! Timer:%X Frag|%2X.%8X Root|%8X Msb|%8X\n", timer,
            U64_TO_U32_H(smDramC0FtlFragTblAddr), U64_TO_U32_L(smDramC0FtlFragTblAddr),
            smDramC0FtlRootTblAddr, smDramC0FtlMsbBmpAddr));
            break;
        }

        if ((smDramC0FtlFragTblAddr != 0) && (smDramC0FtlRootTblAddr != 0))
        {
            Debug_Log(cLogFtl, cLogInfo, ("[DATA] Addr Get TableAddr Timer:%5d ms Frag|%2X.%8X Root|%8X Msb|%8X\n", timer,
                U64_TO_U32_H(smDramC0FtlFragTblAddr), U64_TO_U32_L(smDramC0FtlFragTblAddr),
                smDramC0FtlRootTblAddr, smDramC0FtlMsbBmpAddr));
            break;
        }
    }
    while (TRUE);

    gFtlFragStartAddr = (uint64_t)smDramC0FtlFragTblAddr;
    gFtlTable         = (uint32_t*)smDramC0FtlRootTblAddr;
    gFtlMsbBmp        = (uint32_t*)smDramC0FtlMsbBmpAddr;
    gBuffEntry        = smBuffEntry;
    gBuffLaaTable     = (uint32_t*)smBuffLaaTable;
    #if (VPINFO_ENABLE == TRUE)
    gBufVpInfo        = (VPINFO_t*)smBuffVpInfo;
    #endif
    gBuffHashTable    = smBuffHashTable;
    MEM_COPY(&gNsidStartIdx[0], (uint32_t*)smDramC0FtlRootIdxAddr, sizeof(uint32_t) * FTL_NS_COUNT);

    Mrvl_WaitUntil((smLutSsLogRebuildDone == TRUE), 160000 * 1000, &bTimeout);
    #if (FTL_MSB_ENABLE == TRUE)
    gFtlMsbEnable     = TRUE;
    #else
    gFtlMsbEnable     = (gNfInfo.numDie == SI_MAX_PU_PER_RU)? TRUE : FALSE;
    #endif

    gSsdTable = smSSDTable.pHostSsd;

    HalPae_SetupPage((PaePageCore_t)HalCpu_GetCoreId(), cPaePage0, 0x00A0000000, (0x00A0000000 + 0x0040000000), remapAddr);
    SET_INIT_BMP(cInitBmpDataPAE);

    gIdleCount = 0;
    gIdleFlag = TRUE;
    #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
    Data_OPCLatencyMonitorOneTimeInit();
    #endif

    #if (WORKLOADLOG_ENABLE == TRUE)
        WorkLoadLogRecord_OneTimeInit();
    #endif

    #if (CO_SUPPORT_SMART_ADD)
    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        graidRecoveryRD0FailCnt = SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryRD0FailCnt;
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
        graidRecoveryRD1FailCnt = SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryRD1FailCnt;
    #endif
    #endif
}

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    Data - Create task.\n

    @param[in] none
    @return none
**/
//-----------------------------------------------------------------------------
void Data_StartTask(void)
{
    // Some more intialization
    Data_OneTimeInit();
    #if (DEBUGDUMP_ENABLE == TRUE)
        BOOT_FINISH(_CPU_FUNC_);

        if (smDebugFeature.bootFinishBitMap == ALL_CPU_BOOT_FINISH)
        {
            Debug_Log(cLogHostXfer, cLogInfo,("[DATA] smPorPerf|%d \n", (uint32_t)(HalTimer_GetElapsedTimeMsec(smPorPerf)) ));
        }

    #endif
    Data_ServiceLoop();
}
#if (PLP_SERVICE_TEST)
//-----------------------------------------------------------------------------
/**
    Data - Send Plp Marker
**/
//-----------------------------------------------------------------------------
void Data_SendPlpMarker(uint8_t markerID)
{
    bool  success = FALSE;
    void* pEntry = NULL;
    do
    {
        if ((pEntry = HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2HP_PLPMRKSQ], sizeof(PlpMarkerInfo_t))) != NULL)
        {
            ((PlpMarkerInfo_t*)pEntry)->id        = markerID;
            ((PlpMarkerInfo_t*)pEntry)->timeDelta = (uint64_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss);
            HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2HP_PLPMRKSQ], sizeof(PlpMarkerInfo_t));
            Debug_Log(cLogSpor, cLogDebug, ("[MRK ] Send marker|%d time|%d\n", ((PlpMarkerInfo_t*)pEntry)->id, ((PlpMarkerInfo_t*)pEntry)->timeDelta));
            success = TRUE;
        }
    } while(!success);
}

//-----------------------------------------------------------------------------
/**
    Data - Check L2P update all done
**/
//-----------------------------------------------------------------------------
void Data_CheckPlpL2PDone(void)
{
    HalFwAvailBufAddr_t  ipcDataInfo = {0};
    uint32_t ipcByteCnt, cnt = 0;
    uint8_t  check = FALSE;

    if (gDataMsgInfo.msgCnt[DMSG_POOL_FREE] > DATA_INTER_RSVD_MSG_CNT)
    {
        cnt = gDataMsgInfo.msgCnt[DMSG_POOL_FREE] - DATA_INTER_RSVD_MSG_CNT;
    }

    ipcByteCnt = HalIpcc_PopConsumerQueueEntries(DATA_IPCC_CQMGR[BUFF2DATA_IOCQ], &ipcDataInfo, sizeof(IpcUpdtL2P_t), sizeof(IpcUpdtL2P_t) * cnt);
    if (ipcByteCnt)
    {
        uint32_t loopCount = 0, rwCmdCnt = 0;
        IpcUpdtL2P_t *pEntry = (IpcUpdtL2P_t *)ipcDataInfo.pBufAddr0;

        rwCmdCnt = loopCount = (ipcByteCnt / sizeof(IpcUpdtL2P_t));

        while (loopCount--)
        {
            MsgData_t *pMsg = (MsgData_t *)DataMsg_PopHead(DMSG_POOL_FREE);
            MEM_COPY(pMsg, pEntry, sizeof(IpcL2pCmdEntry_t));
            // all send to LUT at PLP
            {
                DataMsg_PushTail(DMSG_POOL_UPDATE_L2P, pMsg);
            }
            HALLIPCC_NEXT_ENTRY(ipcDataInfo, IpcUpdtL2P_t, pEntry);
            gL2pUpdateCount++;
        }
        HALIPCC_UPDT_CQ_RDPTR(DATA_IPCC_CQMGR[BUFF2DATA_IOCQ], (sizeof(IpcUpdtL2P_t) * rwCmdCnt));
        check = TRUE;
    }

    if ((check == FALSE) && (gDataMsgInfo.msgCnt[DMSG_POOL_UPDATE_L2P] == 0) && (gDataMsgInfo.msgCnt[DMSG_POOL_L2P_DONE] == 0) && \
    (gDataMsgInfo.msgCnt[DMSG_POOL_UPDATE_FRAG] == 0) && gDataInfo.taaReqCnt == 0)
    {
        DATAL2PDONE = TRUE;
    }
}
#endif
#if (_PLP_ != PLP_NONE)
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
ITCM_CODE void Data_ServiceLoopPLP(void)
{
    static bool dumpLog = TRUE;
    tDMSG_CMD_STATUS reqResult;
    pServiceCnt = DATA_SERVICE_IO_PER_LOOP;
    if (dumpLog == TRUE)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
        smPlpCoreStat[_CPU_FUNC_] = TRUE;
        #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        Data_SendPlpMarker(PlpMrkStartDa0);
        #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
        Data_SendPlpMarker(PlpMrkStartDa1);
        #endif
        dumpLog = FALSE;
    }
    #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
        PLP_BackupLatencyMonitorData();
    #endif

    #if (CO_SUPPORT_SMART_ADD)
    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryRD0FailCnt = graidRecoveryRD0FailCnt;
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
        SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryRD1FailCnt = graidRecoveryRD1FailCnt;
    #endif
    #endif

    DATAL2PDONE = (gFtlMsbEnable) ? FALSE : TRUE;
    #if (PLP_LOG_MUTE == FALSE)
    Debug_Log(cLogSpor, cLogInfo, ("[PLP ] UP|%d DO|%d FR|%d Ta|%d\n", gDataMsgInfo.msgCnt[DMSG_POOL_UPDATE_L2P], gDataMsgInfo.msgCnt[DMSG_POOL_L2P_DONE],\
        gDataMsgInfo.msgCnt[DMSG_POOL_UPDATE_FRAG], gDataInfo.taaReqCnt));
    #endif
    while (TRUE)
    {
    #if (PLP_SERVICE_TEST)
        //TODO : plp service flow

        if (gFtlMsbEnable && DATAL2PDONE == FALSE)
        {
            Data_ProcUpdateL2P();
            Data_ProcL2PDone();
            Data_ProcUpdateFragId();
            Data_CheckPlpL2PDone();
        }

    #if (MCOD_READ_ENABLE == TRUE)
        if (gDataInfo.mcodReqCnt)
        {
            Data_McodPendingFiber();
        }
    #endif

        if (gDataInfo.taaReqCnt)
        {
            Data_TaaCpl();
        }

        if (gDataInfo.dataXferCnt)
        {
            Data_TransferDone();
        }

        Data_ProcMediaDone();

        if (gDataMsgInfo.nmPerfBmp)
        {
            Data_ProcNMReq();
        }

        if (gDataMsgInfo.miscReqBmp)
        {
            Data_ProcMiscReq();
        }

        Data_ProcMcodReq();

        if(PLP_CHECK_STATUS(PLP_CHARGE))
        {
            dumpLog = TRUE;
            DATAL2PDONE = FALSE;
            Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m End PLP\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
            break;
        }
    #else
        break;
    #endif
    }
}
#endif
//-----------------------------------------------------------------------------
/**
    DATA - Service loop.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Data_ServiceLoop(void)
{
    tDMSG_CMD_STATUS reqResult;
    bool     bTimeout  = false;
    uint32_t cpuId = (HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId());      //< data type for timer tick

    uint32_t msb= gFtlMsbEnable;
    pServiceCnt = DATA_SERVICE_IO_PER_LOOP;
    //wait until IPCC is enabled
    do
    {
        Mrvl_WaitUntil((HalIpcc_IsEnabled()), 5000 * 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogCommon, cLogError, ("IPCC init Timeout\n"));
            SharedVarsSoc_Dump();
        }
    } while (bTimeout);
    #if (!(CHK_FW_TYPE(FW_AGING)))
    Debug_Log(cLogCommon, cLogInfo, ("[DATA] ServiceLoop\n"));

    SET_INIT_BMP(cInitBmpDataSrvLoop);
    #endif



    while (TRUE)
    {
        /*================================================================================
        // TODO: Need reorgation for XD8g service flow.
        //       maybe push to other pool for next step on function internal
        //       replace every case return to upper layer then jude and push to other pool...
        //       Need consider......
        *///=============================================================================
    #if (_PLP_ != PLP_NONE)
        if (PLP_GET_STATUS(cpuId) == PLP_DISCHARGE)
        {
            Data_ServiceLoopPLP();
        }
    #endif

        DataFetch_HostRequest();
        if (msb)
        {
            Data_ProcUpdateL2P();
            Data_ProcL2PDone();
            Data_ProcUpdateFragId();
        }

        DataFetch_AdminRequest();

    #if (MCOD_READ_ENABLE == TRUE)
        if (gDataInfo.mcodReqCnt)
        {
            Data_McodPendingFiber();
        }
    #endif

        if (gDataInfo.taaReqCnt)
        {
            Data_TaaCpl();
        }

        if (gDataInfo.dataXferCnt)
        {
            Data_TransferDone();
        }

        Data_ProcMediaDone();

        if (gDataMsgInfo.nmPerfBmp)
        {
            Data_ProcNMReq();
        }

        if (gDataMsgInfo.miscReqBmp)
        {
            Data_ProcMiscReq();
        }

        if (gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_MCOD_PROC])
        {
            Data_ProcMcodReq();
        }

    #if SUPPORT_POWER_DOWN
        Data_CheckCoreIdle();
        if(gIdleCount > IDLE_COUNT_TO_POWERDOWN)
        {
            PowerDown_CoreIdleEntry();
            gIdleCount = 0;
        }
    #endif
    }
}
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
void Data_OPCLatencyMonitorOneTimeInit()
{
    if(!SYSINFO->d.LogInfo.d.AfterFirtBoot)
    {
        DataLatencyMonitor.LatencyMonitorFeatureStatus = 0x07;
        DataLatencyMonitor.ActiveThresholdA            = LATENCY_MONITOR_THRAINIT;
        DataLatencyMonitor.ActiveThresholdB            = LATENCY_MONITOR_THRBINIT;
        DataLatencyMonitor.ActiveThresholdC            = LATENCY_MONITOR_THRCINIT;
        DataLatencyMonitor.ActiveThresholdD            = LATENCY_MONITOR_THRDINIT;
        DataLatencyMonitor.ActiveLatencyConfig         = LATENCY_MONITOR_CONFIGINIT;
        DataLatencyMonitor.ActiveLatencyMinimumWindow  = LATENCY_MONITOR_MINIMUMWINDOWINIT;
        DataLatencyMonitor.DebugLogTriggerEnable       = LATENCY_MONITOR_TRIGGERINIT;
        memset(DataLatencyMonitorLog.ActiveBucketStamp,U8_MAX,sizeof(uint64_t)*4);
        DataLatencyMonitorLog.DebugLogLatencyStamp     = U64_MAX;
    }
    else
    {
        DataLatencyMonitor.LatencyMonitorFeatureStatus               = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.LatencyMonitorFeatureStatus;
        DataLatencyMonitor.ActiveThresholdA                          = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdA;
        DataLatencyMonitor.ActiveThresholdB                          = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdB;
        DataLatencyMonitor.ActiveThresholdC                          = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdC;
        DataLatencyMonitor.ActiveThresholdD                          = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdD;
        DataLatencyMonitor.ActiveLatencyConfig                       = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatencyConfig;
        DataLatencyMonitor.ActiveLatencyMinimumWindow                = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatencyMinimumWindow;
        DataLatencyMonitor.DebugLogTriggerEnable                     = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogTriggerEnable;
        /*
        DataLatencyMonitorLog.ActiveCounter.ActiveBucketReadCounter0 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketReadCounter0;
        DataLatencyMonitorLog.ActiveCounter.ActiveBucketReadCounter1 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketReadCounter1;
        DataLatencyMonitorLog.ActiveCounter.ActiveBucketReadCounter2 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketReadCounter2;
        DataLatencyMonitorLog.ActiveCounter.ActiveBucketReadCounter3 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketReadCounter3;
        DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp0     = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketReadStamp0;
        DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp1     = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketReadStamp1;
        DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp2     = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketReadStamp2;
        DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp3     = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketReadStamp3;
        DataLatencyMonitorLog.ActiveBucketStampUnit                  = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveBucketStampUnit;
        DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency0 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketReadLatency0;
        DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency1 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketReadLatency1;
        DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency2 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketReadLatency2;
        DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency3 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketReadLatency3;*/
        #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        MEM_COPY(&DataLatencyMonitorLog, &SYSINFO->d.LogInfo.d.Data0OPCLatencyMonitor, sizeof(DataOPCLatencyMon_LOG));
        #else
        MEM_COPY(&DataLatencyMonitorLog, &SYSINFO->d.LogInfo.d.Data1OPCLatencyMonitor, sizeof(DataOPCLatencyMon_LOG));
        #endif
    }
}
void PLP_BackupLatencyMonitorData()
{
    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
    MEM_COPY(&SYSINFO->d.LogInfo.d.Data0OPCLatencyMonitor, &DataLatencyMonitorLog, sizeof(DataOPCLatencyMon_LOG));
    #else
    MEM_COPY(&SYSINFO->d.LogInfo.d.Data1OPCLatencyMonitor, &DataLatencyMonitorLog, sizeof(DataOPCLatencyMon_LOG));
    #endif
}
#endif
//-----------------------------------------------------------------------------
/**
    Handler IPC for Core Msg:
**/
//-----------------------------------------------------------------------------
