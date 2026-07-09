//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief NVME host I/F protocol service code
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "AutoInit.h"
#include "Host.h"
#include "BuildPkg.h"
#include "HostProtocol.h"
#include "FiberScheduler.h"
#include "NvmeSramData.h"
#include "MemIo.h"
#include "HalNvmeCent.h"
#include "HalNvmeController.h"
#include "HalNvmeCreg.h"
#include "NvmeCmds.h"
#include "NvmeIoCmds.h"
#include "NvmeReset.h"
#include "MemAlloc.h"
#include "DeviceDataFormat.h"
#include "HalNvmeDatm.h"
#include "ProtocolProcessorIpc.h"
#include "ArmIntrinsics.h"
#include "HalNvmeBsrm.h"
#include "HalNvmeCsrm.h"
#include "HalNvmeQArb.h"
#include "HalNvmeStsm.h"
#include "NvmeSramData.h"
#include "HalCpu.h"
#include "HalNvmeDatm.h"
#include "HalNvmeCmdf.h"
#include "HalNvmeDump.h"
#include "HalNvmePktm.h"
#include "HalPcieLink.h"
#include "Timer.h"
#include "HalNvmeController.h"
#include "HalFwQueueMgr.h"
#include "HalNvmeFwia.h"
#include "Debug.h"
#include "Ipc.h"
#include "NvmeFwia.h"
#include "HalNvmeHwll.h"
#include "DeviceDataFormat.h"
#include "NvmeMrq.h"
#include "Mcod.h"

#include "SharedVarsSoc.h"
#include "SysTypes.h"
#include "NvmeStatusCodes.h"
#include "HostCmd.h"
#include "FirmwareImage.h"

#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "WarmBootStatistics.h"
#include "SysInfo.h"
#include "RegNvmeCmdf.h"

#include "RegPmu.h"
#include "FirmwareConfig.h"
#include "LoaderFirmwareImage.h"
#include "HalPmu.h"
#include "HostMain.h"
#include "HalPcieDump.h"
#include "NvmeGetLogPage.h"
#include "NvmeSanitize.h"
#include "AdminProcessorIpc.h"
#include "Cache.h"

#include "IdlePowerDown.h"
#include "MessageTypes.h"
#include "HalXorQueue.h"
#include "Telemetry.h"
#include "HalIrqGic.h"
#if (DEBUGDUMP_ENABLE)
#include "DebugDumpRecord.h"
#endif
#include "NvmeSramData.h"
#include "SerialFlash.h"
#include "NvmeDirective.h"
#include "WorkLoadLogRecord.h"
#include "DataMsg.h"
#include "RegPcieX4Assist.h"
#include "RegPcie.h"
#if (BUF_TRACELOG_ENABLE == TRUE)
#include "TraceLogRecord.h"
#endif
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#if SUPPORT_PCIE_SIG  //AMD Rlink issue
#define REG32_READ(x)           (* (volatile uint32_t*) (x))
#define REG32_WRITE(x, v)       (* (volatile uint32_t*) (x) = (uint32_t) (v))
#endif
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
void NvmeErrorIsr(uint32_t centralCtrlModuleIntr);
void UpdateNsAttr(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);
static void HostContextInit(void);
static void NvmeCmdFetchInit(bool enable, NvmeCmdfCmdFmtMode_t mode);
static void NvmeHwllInit(void);
static void PrintDebugInfo(void);
static void UpdateNsInfo(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);
static void NsDetachAbortIoCmds(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);
static void ClrAllNsLbafs(void);
static void NamespaceManagement(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);
static void WriteCacheInfo(IpcAdminCmdEntry_t* pAdminCmd);
static void FwCommit(IpcAdminCmdEntry_t* pAdminCmd);
static void HostProtocol_Reboot(IpcAdminCmdEntry_t* pAdminCmd);
static void AbortIoCmd(IpcAdminCmdEntry_t* pAdminCmd);
static void HostProtocolUpdateFormatInfo(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);
#if CO_SUPPORT_SANITIZE
static void HostProtocolProcessSanitize(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);
#endif
static void ShareWriteCacheInfo(IpcAdminCmdEntry_t* pAdminCmd, HpIpcSqId_t sqId);
static void PpShareAbortBitmapAddr(IpcAdminCmdEntry_t* pAdminCmd, HpIpcSqId_t sqId);
static void HandleCommandAbortDone(IpcAdminCmdEntry_t* pAdminCmd);
static void QueueStatusHandling(const IpcAdminCmdEntry_t* pIpccCmd);
static void ResponseFuncEnBitmapAddr(const IpcAdminCmdEntry_t* pAdminCmd);
void CleanUpHwll(uint32_t cmdIndex);
static void PcieEyeScan(IpcAdminCmdEntry_t *pAdminCmd);
static void DirectiveSync(IpcAdminCmdEntry_t* pAdminCmd);
static uint8_t Check_CIABM(void);
static void HostTelemetryInfo(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);
// static void HostTelemetryCtrlInfo(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);
#if CO_SUPPORT_LOGPAGE_SMART
static void HostMsg_HostSmartOp(MsgSmart_t* pSmartCmd);
#endif
#if (CO_SUPPORT_SMART_ADD)
static void HostMsg_HostSmartAddOp(MsgSmart_t* pSmartCmd);
#endif
static void HostTelemetryGetSmartInf();
static void HostProtocol_AbortIO(uint32_t fid, uint32_t qid, uint32_t hwCmdIdx, uint32_t admCid, uint32_t pCallBack);
static void HostProtocol_DatmErrAbortCmd(uint8_t pauseClearSetting, uint32_t errCode, uint32_t cmdId);

#if (HOST_FEATURE_MULTI_CHUNK == ENABLE)
    void OccupyCirbmGroup(void);
#endif
#if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
static const WarmBootStsTable_t cWarmBootStsTagHost[] =
{
    {WARM_BOOT_TAG_HOST,  WARM_BOOT_STS_SIZE_HOST},
};
COMPILE_ASSERT(sizeof(cWarmBootStsTagHost) == (cHostBackUp_NumberOfTypes * sizeof(WarmBootStsTable_t)), "Check the size of cWarmBootStsTagLut!");

const WarmBootFuncTbl_t gHostWarmBootStore[cHostBackUp_NumberOfTypes] =
{
    {(WarmBootHandler_t)HostProtocol_StoreToStatic,        (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF | WARM_BOOT_ATTR_RECOVERY)},
};

const WarmBootFuncTbl_t gHostWarmBootLoad[cHostBackUp_NumberOfTypes] =
{
    {(WarmBootHandler_t)HostProtocol_LoadFromStatic,       (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF | WARM_BOOT_ATTR_RECOVERY)},
};
#endif
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
static void HostMsg_HostLatencyMon(MsgLatencyMon2Host* pLatencyMonCmd);
static void Host_OPCLatencyMonitorOneTimeInit();
#endif
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
HostProtocolMgr_t gHostProMgr;
#if CO_SUPPORT_STREAM_DIRECTIVE
NvmeDirectiveMgr_t gDirectiveMgr;
#endif

HostInfo_t gHostInfo;    ///< Host infomation
volatile      uint32_t        gDataPendingEvent;
volatile      uint32_t        gHostPendingEvent;

uint32_t        gAdminWaitMsg;
uint8_t         gAdminWait;

uint8_t* gTrimBuffer;
uint8_t* gRangeBuffer;
uint8_t *gFastDataSetBuf;


HalFwQueueMgr_t* gNvmeFwiaSq[cNvmeFwiaNumberOfPpSq];
HalFwQueueMgr_t* gNvmeFwiaCq[cNvmeFwiaNumberOfPpCq];

#if CO_SUPPORT_LOGPAGE_SMART
NvmeRWLog_t* Admin_Dram_gNvmeRWlog = NULL;
NvmeHostRWLog_t gNvmeRWlog = {0};
#endif

#if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
static uint32_t printState = 0;
#endif
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
HostOPCLatencyMon_Feature HostLatencyMonitor = {0};
HostOPCLatencyMon_LOG HostLatencyMonitorLog = {0};
HostOPCLatencyMonFlush_LOG HostLatencyMonitorFlushLog = {0};
#endif
NvmeHostTeleIOLog_t gNvmeTeleIOlog = {0};
uint8_t RST_DURINGCMD = 0;
#if (CO_SUPPORT_SMART_ADD)
uint64_t gHostWriteCnt = 0; // 512Bytes Base
uint64_t gHostReadCnt  = 0; // 512Bytes Base
uint64_t guncerrSectorCnt     = 0;
#endif
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern uint16_t gHostCount[cHcqTypeCount];
extern NvmeNamespaceInfoReg_t gNvmeNsInfo[NVME_NUM_OF_NAMESPACES];
extern NvmeIoCmdMgr_t sNvmeIoMgr;

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------
extern void ResponseSupportedIoCmdBitmap(IpcAdminCmdEntry_t* pIpcAdminCmdEntry);
extern void HOST_PushQueue(uint8_t qID, uint32_t value);
extern uint32_t HOST_PopQueue(uint8_t qID);
extern uint8_t Host_AutoCQ(uint16_t opCode, uint16_t cmdID);
extern void HOST_SendCq(uint8_t opCode, uint16_t cmdID);
extern void Host_HandleIpcEvent(void);
extern void Host_McodDone(void);

ATTR_ALWAYS_INLINE void HOST_TrimSendCq(HostCmd_t *pHcmdQ);
ATTR_ALWAYS_INLINE void HOST_ReWriteSendCq(HostCmd_t *pHcmdQ);
//extern void EnableWriteManualCq(bool enable);
//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
/**
 * @Brief One-time initialization of the Host Protocol module.
 *
 * @param[in ]  N/A

 * @return      N/A
 */
//-----------------------------------------------------------------------------
#if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
void HostProtocol_OneTimeInit(void)
{
    FirmwareConfig_t *pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    InitBootMode_t bootMode = pFwCfg->bootMode;
    uint32_t idx;
    bool bTimeout = false;

    Debug_Log(cLogCommon, cLogInfo, ("[HOST] Protocol OneTimeInit BootMode|%x\n", bootMode));

    smHostIpccNullFlag = 0;
    smFwiaCqCnt        = 0;
    //0. IPCC queues initialization.
    HostProtocol_HostIpcInitQueue();

    do
    {
        Mrvl_WaitUntil((gNvmeInitDone == NVME_INIT_SIG), 5000 * 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogCommon, cLogError, ("NVMe init Timeout\n")); // TraceLogNote?
            SharedVarsSoc_Dump();
        }
    } while (bTimeout);

    NvmeCmdFetchInit(FWIA_EN, CMD_FMT);

    //#if ((WRITE_MANUAL_CQ == TRUE) || (CO_SUPPORT_DATASET_MANAGEMENT))
    Nvme_InitManualRequestQueuePair(cNvmeFwiaQosCompletionQueue);
    #if (BE_WRITE_DONE_EN == TRUE)
    // Nvme_InitManualRequestQueuePair(cNvmeFwiaQosCompletionQueue);
    InitBeWriteDoneQueuePair();
    #endif

    // Allocate Trim Buffer
    smTrimBuffer = gTrimBuffer = (uint8_t *)DDR_AllocBuffer("Trim Buffer", sizeof(FioTrimFmt_t) * TRIM_MAX_LBA_RANGE * NUMBER_OF_HW_IO_CMD, 8);
    ASSERT(gTrimBuffer != NULL); // DebugDumpNote
    MEM_CLR((void *)gTrimBuffer,ALIGN_CEIL(sizeof(FioTrimFmt_t) * TRIM_MAX_LBA_RANGE * NUMBER_OF_HW_IO_CMD, 8));
    D_PRINTF("[HOST] Trim Buffer|%x\n", gTrimBuffer);

#if (CO_SUPPORT_DATASET_MANAGEMENT)
    gRangeBuffer    = (uint8_t*)DDR_AllocBuffer("Range Buffer", RANGE_BUFFER_SIZE, 8);
    ASSERT(gRangeBuffer != NULL); // DebugDumpNote
    MEM_CLR((void *)gRangeBuffer,ALIGN_CEIL(RANGE_BUFFER_SIZE, 8));

    //TODO : Not enough DTCM to allocate fast trim buffer
    gFastDataSetBuf = (uint8_t*)MEM_AllocDtcm(TRIM_BUFFER_SIZE, 8);
    //gFastDataSetBuf = (uint8_t*)DDR_AllocBuffer("Fast Trim Buffer", TRIM_BUFFER_SIZE, 4);
    ASSERT(gFastDataSetBuf != NULL); // DebugDumpNote
    MEM_CLR((void *)gFastDataSetBuf,ALIGN_CEIL(TRIM_BUFFER_SIZE, 8));
#endif

    //2. MCOD initialization
    McodInit();

    //3. HWLL initialization
    // if (READ_MODE == cXferHwll)
    {
        smFctActNvmeEnable = 0;
        // HalNvme_EnableFctActNvme((bool)1);
        NvmeHwllInit();
    }

    //4. Power Management initialization - optional

    //5. NVMe HMB initialzaition - optional

    //6. NVMe Boot Partition initialization - optional

    //////////// //////////Limit the activated command to avoid pending commands////////////////////
    // for (idx = HOST_MAX_ACTIVATED_CMD_NUM; idx < NUMBER_OF_HW_IO_CMD; idx++)
    // {
    //     HalNvme_BsrmSetCiabm(idx);
    // }
    ////////////////////////////////////////////////////////////////////////////////////////////////

    NvmeCmd_RegisterIo();

    //7. Host data structures initialzation
    HostContextInit();

    //NvmeCmd_EnableWriteCache(0, WRITE_CACHE);
#if (HOST_FEATURE_MULTI_CHUNK == ENABLE)
        /// CIRBM is not sync with CIRBM group BM. HW will reference CIRBM group BM before read CIRBM.
        /// Set 1 bit in each CIRBM group BM, force HW read CIRBM in every CIABM clr
    if((bootMode != cInitBootFwUpdated) && (bootMode != cInitBootRecovery))
    {
        OccupyCirbmGroup();
    }
#endif
    Debug_Log(cLogHost, cLogInfo, ("HostProtocol_OneTimeInit\n"));
    PrintDebugInfo();

    WarmBoot_OneTimeInit(gHostWarmBootLoad, gHostWarmBootStore, cWarmBootStsTagHost, cHostBackUp_NumberOfTypes, bootMode);
    if(bootMode == cInitBootFwUpdated || bootMode == cInitBootRecovery)
    {
        WarmBoot_LoadFromStaticArea(_CPU_FUNC_);
        #if (BOOT_TRACELOG_ENABLE == TRUE)
        TraceLogProtocolInitInfo_t TraceLogProtocolInitInfo = {0};
        TraceLogProtocolInitInfo.stepBmp |= BIT(cInitBmpProtocolLoadStatic);
        TRACELOG_RECORD_INFO(cTrProtocolInitInfo, &TraceLogProtocolInitInfo, sizeof(TraceLogProtocolInitInfo_t));
        #endif
    }

    // Wait Until IPCC is Enabled
    if (!HalIpcc_IsEnabled())
    {
        Debug_Log(cLogErrorLog, cLogError, ("IPC NotRdy\n"));
        while (!HalIpcc_IsEnabled());
    }

    // Ack & Sync Share Var if Need Below
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
        Host_OPCLatencyMonitorOneTimeInit();
#endif

#if (UNC_TABLE_ENABLE)
    UNCT_OneTimeInit();
#endif
}

/**
 *  Set CIRBM in each CIRBM group.
 *
 *  @return    None
 */
#if (HOST_FEATURE_MULTI_CHUNK == ENABLE)
void OccupyCirbmGroup(void)
{
    Debug_Log(cLogHost, cLogInfo, ("Power on occupy command in each bitmap group\n"));

    uint32_t cmdIdx = 0;
    const uint32_t bitPerCmdGroup = 32;

    for (uint16_t cmdGroup = 0; cmdGroup < NVME_BITMAP_ENTRY_COUNT; cmdGroup++)
    {
        Debug_Log(cLogHost, cLogDebug, ("Occupy cmdIdx: %u\n", cmdIdx));
        HalNvme_BsrmSetCirbm(cmdIdx);
        cmdIdx += bitPerCmdGroup;
    }
}
#endif
void HostProtocol_StoreToStatic(WarmBootBackUpHostInfo_t* ptr)
{
    MEM_COPY((void*)&ptr->queueStatusBitmap[0], (void*)&gHostProMgr.queueStatusBitmap[0], sizeof(uint32_t) * NUMBER_OF_HW_FUNC * ((NUMBER_OF_HW_QUEUE / 32) + 1));
    MEM_COPY((void*)&ptr->funcEnFlagBitmap[0], (void*)&gHostProMgr.funcEnFlagBitmap[0], sizeof(uint32_t) * FUNCEN_FLAG_ARRAY_SIZE);
    ptr->gIoCmdBufValidTag = 0xAABBFFCC;
    MEM_COPY((void *)&ptr->gIoCmdBuf[0], (void *)((uint32_t)gNvmeFwiaCq[cNvmeFwiaIoCmdCq] + sizeof(HalFwQueueMgr_t)), CMD_FMT_SIZE * sizeof(uint32_t) * 32);

    Debug_Log(cLogHost, cLogInfo, ("[HOST] Backup Done\n"));
}

void HostProtocol_LoadFromStatic(WarmBootBackUpHostInfo_t* ptr)
{
    MEM_COPY((void*)&gHostProMgr.queueStatusBitmap[0], (void*)&ptr->queueStatusBitmap[0], sizeof(uint32_t) * NUMBER_OF_HW_FUNC * ((NUMBER_OF_HW_QUEUE / 32) + 1));
    MEM_COPY((void*)&gHostProMgr.funcEnFlagBitmap[0], (void*)&ptr->funcEnFlagBitmap[0], sizeof(uint32_t) * FUNCEN_FLAG_ARRAY_SIZE);
    if (ptr->gIoCmdBufValidTag == 0xAABBFFCC)
    {
        MEM_COPY((void *)((uint32_t)gNvmeFwiaCq[cNvmeFwiaIoCmdCq] + sizeof(HalFwQueueMgr_t)), (void *)&ptr->gIoCmdBuf[0], CMD_FMT_SIZE * sizeof(uint32_t) * 32);
    }

    HostProtocol_PauseAllIoSq(false);
    Debug_Log(cLogHost, cLogInfo, ("[HOST] Restore Done\n"));
}

#endif

//-----------------------------------------------------------------------------
/**
    @ brief Add parsed command entry to dispatch pending list after dispatch failed

    @param[in]  pList    Dispatch pending list head
    @param[in]  pEntry   The parsed command entry

    @return              None
**/
//-----------------------------------------------------------------------------
void HostProtocol_AddToDispatchPendingList(SlinkEntry_t *pEntry)
{
    LinkHeadTail_t *pList = &gHostProMgr.gDispatchIoCmdInfo.pendingList;
    PendingCmdInfo_t *pCmdInfo;
    SlAddToTail(pList, pEntry);

    pCmdInfo = STR_PTR_FROM_MEMBER(pList, PendingCmdInfo_t, pendingList);
    pCmdInfo->cmdCnt++;
}

//-----------------------------------------------------------------------------
/**
    @ brief Get host command info location pointer from host command array corresponding to the command index

    @param[in]  cmdIndex   command index

    @return The command info pointer to host command
**/
//-----------------------------------------------------------------------------
HostCmd_t* HostProtocol_GetHostCmd(uint32_t cmdIndex)
{
    ASSERT(cmdIndex < HOST_MAX_ACTIVATED_CMD_NUM);
    #if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
    return &gHostProMgr.gHostIoCmd[cmdIndex];
    #else
    return &gHostCmdPool[cmdIndex];
    #endif
}

//-----------------------------------------------------------------------------
/**
    @ brief Share SSD information to other cores
**/
//-----------------------------------------------------------------------------
void HostProtocol_ShareSsdMgrInfo(IpcAdminCmdEntry_t* pAdminCmd, HpIpcSqId_t sqId)
{
    // SsdTableMgr_t* pTableMgr = &smSSDTable;

    // IpcAdminStatusEntry_t adminStsEntry;

    // //send the ssd table information to DP0. The start SSD block index is 0. the SSD block number is half
    // adminStsEntry.pCallBack = pAdminCmd->pCallBack;
    // adminStsEntry.clusterId = HalCpu_GetClusterId();
    // adminStsEntry.coreId = HalCpu_GetCoreId();
    // adminStsEntry.param0 = (uint32_t)(smSSDTable.pHostSsd);
    // adminStsEntry.param1 = SSD_IF_START;

    //Debug_DumpMemU32((uint32_t)pTableMgr, sizeof(SsdTableMgr_t));

    // HostProtocol_SendIpccMsg(sqId, (IpcAdminStatusEntry_t *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));

    if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_FREE])
    {
        HostMisc_t *pMiscCMD = (HostMisc_t *)HostCmd_PopHead(HCMD_POOL_MISC_FREE);
        MEM_CLR((void *)&pMiscCMD->dw[0], sizeof(HostMisc_t) - sizeof(DlinkEntry_t));

        pMiscCMD->opCode = cMiscOpWaitIpccAdmin;
        pMiscCMD->error = cEcNoError;
        pMiscCMD->qid   = (U8)(sqId);
        pMiscCMD->fid   = (U8)(sqId >> 8);
        pMiscCMD->wIpcc.pCallBack = (uint32_t)pAdminCmd->pCallBack;
        pMiscCMD->wIpcc.param[0]  = (uint32_t)(smSSDTable.pHostSsd);
        pMiscCMD->wIpcc.param[1]  = SSD_IF_START;
        pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
        HostCmd_PushHead(HCMD_POOL_MISC_WAIT_PROC, (HostCmd_t *)pMiscCMD);
        return;
    }
    else
    {
        Debug_Log(cLogFwImage, cLogError, ("[HMOD] Err Misc Msg Null\n"));
        ASSERT(0);
    }
}

/***********************************************************************************
* *                                                                                *
* Private Function Definitions *                                                    *
* *                                                                                *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
 * @Brief Host command context initialization.
 *
 * @param[in ]  N/A
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------
static void HostContextInit(void)
{
    MEM_CLR((void*)&gHostProMgr.gHostIoCmd[0], sizeof(HostCmd_t) * HOST_MAX_ACTIVATED_CMD_NUM);
    /*for (uint32_t idx = 0; idx < HOST_MAX_ACTIVATED_CMD_NUM; idx++)
    {
        HostCmd_PushTail(HCMD_POOL_FREE, &gHostProMgr.gHostIoCmd[idx]);
    }*/

    gHostProMgr.gDispatchIoCmdInfo.cmdCnt = 0;
    DlInit(&(gHostProMgr.gDispatchIoCmdInfo.pendingList));
    MEM_CLR((void*)&gHostInfo, sizeof(HostInfo_t));
    MEM_CLR((void*)gHostProMgr.cmdAbortBitmap, sizeof(uint32_t) * NVME_BITMAP_ENTRY_COUNT);
    MEM_CLR((void*)gHostProMgr.hostProcReqCnt, sizeof(uint16_t) * cCommandCount);

    //TODO:Sync Namespace info with admin or sysinfo
    NvmeCmd_InitNsInfo();
    NvmeCmd_InitNsMgr(false);
    NvmeCmd_InitIoMgr();
    NvmeCmd_InitIoInUseBmp();

    #if CO_SUPPORT_STREAM_DIRECTIVE
    NvmeDirectiveMgr_t *pSysinfoDirectiveMgr = (NvmeDirectiveMgr_t *)(&SYSINFO->d.Directive);
    MEM_CLR(&gDirectiveMgr, sizeof(NvmeDirectiveMgr_t));
    MEM_COPY(&gDirectiveMgr, &SYSINFO->d.Directive, sizeof(NvmeDirectiveMgr_t));
    Debug_Log(cLogHost, cLogInfo, ("[DRTV] gDirectiveMgr.directiveMode|%d \n", gDirectiveMgr.directiveMode));

    MEM_COPY(&smDirectiveMgr, &gDirectiveMgr, sizeof(NvmeDirectiveMgr_t));
    #endif

    #if (SUPPORT_NVMEQRWT_WORKAROUND)
    gCqIenBmp = (uint32_t*)MEM_AllocDtcm(sizeof(uint32_t) * CQ_BMP_GROUP_CNT, 4);
    ASSERT(gCqIenBmp != NULL); // DebugDumpNote
    MEM_CLR((void *)gCqIenBmp, sizeof(uint32_t) * CQ_BMP_GROUP_CNT);

    gSq2CqMap = MEM_AllocDtcm(sizeof(uint32_t) * NUMBER_OF_FW_IO_QUEUE, 4);
    ASSERT(gSq2CqMap != NULL);
    //MEM_CLR((void*)gSq2CqMap, sizeof(uint32_t) * NUMBER_OF_FW_IO_QUEUE);
    MEM_SET(gSq2CqMap,  WORD_MASK, sizeof(uint32_t) * NUMBER_OF_FW_IO_QUEUE);

    gIenChk = FALSE;
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief NVMe IO command CQ Init

    @param[in]  enable    true:IO CQ mode enable; false:IO CQ mode disable

    @return  None
**/
//-----------------------------------------------------------------------------
static void NvmeCmdFetchInit(bool enable, NvmeCmdfCmdFmtMode_t mode)
{
    if (enable)
    {
        gNvmeFwiaCq[cNvmeFwiaIoCmdCq] = NvmeFwia_InitStandaloneCq(cIoCmdCq, CMD_FMT_SIZE, 32);

        //Init SQ/CQ Pair Common Property
        HalNvme_FwiaConfigureAllSqPointerPosting(true, 0, 1);
        HalNvme_FwiaConfigureAllCqPointerPosting(true, 0, 1);
        HalNvme_FwiaConfigureAllCqIntrThreshold(false, 0, 0);
        //HalNvme_FwiaConfigureAllSqFetchThreshold(2);
        gNvmeFwiaSig = NVME_FWIA_SIG; //signature "FWIA"
    }

    Nvme_InitFetchMode(mode, CMD_FMT_SIZE, FDBM);
}

//-----------------------------------------------------------------------------
/**
    @brief NVMe IO command CQ Init

    @param[in]  enable    true:IO CQ mode enable; false:IO CQ mode disable

    @return  None
**/
//-----------------------------------------------------------------------------
static void NvmeHwllInit(void)
{
    bool     timeOut = false;
    uint32_t auSize  = DeviceDataFormat_GetLargestSupportedLmuTotalSize();
    void* pPrimaryMem = MEM_AllocSids(HWLL_PRI_MEM_AU_CNT * auSize, 8);

    ASSERT(pPrimaryMem != NULL);

    //For Full dump
    smDebugFeature.hwllRdBufAddr = (uint32_t)pPrimaryMem - HW_IDS_R8_ADDR + HW_IDS_M7_ADDR;
    smDebugFeature.hwllRdBufSize = HWLL_PRI_MEM_AU_CNT * auSize;

    HalNvme_HwllSetMemAddress(cDwordAddressMode, (uint32_t)pPrimaryMem, HWLL_PRI_MEM_AU_CNT * auSize, 0, 0, auSize);
    HalNvme_HwllEnableHTinitRequest(true);
    Mrvl_WaitUntil((HalNvme_HwllIsHTinitDone() == true), 10000, &timeOut);

    if (timeOut)
    {
        Debug_Log(cLogNvme, cLogError,("NVMe Init HWLL timeout\n"));
    }

    HalNvme_DatmSetTd64BmpMode(cNvmeTd64BmpHwMode); // HW mode, support large command
}

#if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
void HostProtocol_PauseAllIoSq(uint32_t pause)
{
    uint32_t fid, qid;
    for (fid = 0; fid < MAX_SUPPORT_FUNCTION; fid++)
    {
        for (qid = 0; qid < NUMBER_OF_FW_IO_QUEUE; qid++)
        {
            if(BA_TESTB_U32_L2M(gHostProMgr.queueStatusBitmap[fid], qid) && (!BA_TESTB_U32_L2M(gHostProMgr.funcEnFlagBitmap, fid)))
            {
                // D_PRINTF("[HostProtocol_PauseAllIoSq] FID.QID|%d.%d %s\n", fid, qid, (pause) ? "Pause" : "Resume");
                HalNvme_ControllerPauseSq(fid, qid, pause);
            }
        }
    }
}

bool HostProtocol_IsAllIoDone(void)
{
    for (uint32_t cmdIdx = 0; cmdIdx < NUMBER_OF_HW_IO_CMD; cmdIdx++)
    {
        if (HalNvme_BsrmIsCiabmSet(cmdIdx))
        {
            return FALSE;
        }
    }
    return TRUE;
}

bool HostProtocal_IsPlpTrigger(uint32_t core)
{
    if (PLP_GET_STATUS(core) == PLP_DISCHARGE)
    {
        return TRUE;
    }
    return FALSE;
}

uint32_t HostProtocol_FwCommitEvent(HostMisc_t* pMiscCMD)
{
    // if(pMiscCMD->prevState == pMiscCMD->state)
    // {
    //     Debug_Log(cLogHost, cLogInfo, ("[DNFW]S(%d)\n", pMiscCMD->state));
    //     pMiscCMD->prevState++;
    // }

    switch (pMiscCMD->state)
    {
        // case cHcFwCommitPauseIo:
        // {
        //     HostProtocol_PauseAllIoSq(true);
        //     pMiscCMD->state++;
        // }
        // break;
        // case cHcFwCommitCheckIo:
        // {
        //     // D_PRINTF("queueStatusBitmap|%x funcEnFlagBitmap|%x\n", gHostProMgr.queueStatusBitmap[0][0], gHostProMgr.funcEnFlagBitmap[0]);
        //     if(HostProtocol_IsAllIoDone())
        //     {
        //         pMiscCMD->state++;
        //     }
        // }
        // break;
        case cHcFwCommitDownload:
        {
            DfwActFlag_t fwActFlag = (DfwActFlag_t)pMiscCMD->dnfw.fwActFlag;

            if (fwActFlag.b.download)
            {
                BEGIN_MULTI_CS(cSpinLockFwDramMemory)
                U8 *pBuffer = (uint8_t *)HW_DDR_R8OTFDATA_ADDR;

                pMiscCMD->error = FirmwareImage_Download_1Bin(pBuffer, pMiscCMD->dnfw.imageSize, &fwActFlag, HostProtocal_IsPlpTrigger);

                if ((pMiscCMD->error != cEcPlpTriggerProsponseCommand))
                {
                    if (pMiscCMD->error)
                    {
                        ((NvmeIfMgr_t*)smNvmeIfMgrAddrR8)->isCommitProc = FALSE;
                        pMiscCMD->state = cHcFwCommitDone; // retrun error status
                    }
                    else
                    {
                        pMiscCMD->state++;
                    }
                    smFwCommitDownLoadPostpone = FALSE;
                }
                else
                {
                    smFwCommitDownLoadPostpone = TRUE;
                }
                END_MULTI_CS(cSpinLockFwDramMemory)
            }
            else
            {
                pMiscCMD->state++;
                smFwCommitDownLoadPostpone = FALSE;
            }
        }
        break;
        case cHcFwCommitSyncSyIn:
        {
            uint32_t     area = SI_AREA_MISC;
            DfwActFlag_t fwActFlag = (DfwActFlag_t)pMiscCMD->dnfw.fwActFlag;

            smMDownFwFlag = SYSINFO_DOWNFW_ACTIVE;
            // FW_CA0_REPLACE_NOT_ACT do not change slot
            if (fwActFlag.b.ca != FW_CA0_REPLACE_NOT_ACT)
            {

                SYSINFO->d.MiscData.d.FwSlot.activeFwSlot = fwActFlag.b.slot;
            }
            SYSINFO->d.MiscData.d.FwSlot.bootArea = DFW_TAG_NAND_BOOT;

            if (fwActFlag.b.nandProgram == ENABLE)
            {
                area = SI_AREA_FIRMWARE;
            }

            if (SyIn_Synchronize(area, SYSINFO_WRITE, SI_SYNC_BY_NVME, NULL, NULL, TRUE) == cEcNoError)
            {
                pMiscCMD->state++;
            }
        }
        break;
        case cHcWaitSyInComplete:
        {
            if(smMDownFwFlag == SYSINFO_DOWNFW_COMPLETE)
            {
                pMiscCMD->state++;
            }
        }
        break;
        case cHcFwCommitDone:
        {
            IpcAdminStatusEntry_t adminStsEntry = {0};

            adminStsEntry.hostCmdId = pMiscCMD->fid;
            adminStsEntry.isMiCmd   = pMiscCMD->dnfw.isMiCmd;
            adminStsEntry.pCallBack = (IpcCallback_t)pMiscCMD->dnfw.pCallBack;
            adminStsEntry.clusterId = HalCpu_GetClusterId();
            adminStsEntry.coreId    = HalCpu_GetCoreId();
            adminStsEntry.param0    = pMiscCMD->error;
            adminStsEntry.param1    = (uint32_t)pMiscCMD->dnfw.pAdmCmd;

            if(HostProtocol_SendIpccMsg(cHpAd_SqAdminStatus, (IpcAdminStatusEntry_t *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t)) == cEcNoError)
            {
                printState = 0;
                return cEcNoError;
            }
        }
        break;
        default:
            Debug_Log(cLogHost, cLogError, ("[HMSE] OP|0x%x Undef ST|0x%x\n", pMiscCMD->opCode, pMiscCMD->state));
    }
    return cEcInProgress;
}

uint32_t HostProtocol_RebootFw(HostMisc_t *pMiscCMD)
{
    // if ((pMiscCMD->prevState == pMiscCMD->state) || (pMiscCMD->rbFw.execTime > 1000))
    // {
    //     Debug_Log(cLogHost, cLogInfo, ("[RBFW]S(%d) BM|%d BS|%d\n", pMiscCMD->state, pMiscCMD->rbFw.rebootMode, pMiscCMD->rbFw.bootState));
    //     pMiscCMD->prevState++;
    // }

    switch (pMiscCMD->state)
    {
        case cHcRebootFwPauseIo:
        {
            HostProtocol_PauseAllIoSq(true);
            pMiscCMD->state++;
            pMiscCMD->rbFw.execTime = HalTimer_GetElapsedTimeMsec(pMiscCMD->MiscCmdTimeStamp);
            pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
        }
        break;
        case cHcRebootFwCheckIo:
        {
            // D_PRINTF("queueStatusBitmap|%x funcEnFlagBitmap|%x\n", gHostProMgr.queueStatusBitmap[0][0], gHostProMgr.funcEnFlagBitmap[0]);
            if (HostProtocol_IsAllIoDone())
            {
                pMiscCMD->state++;
                pMiscCMD->rbFw.execTime = HalTimer_GetElapsedTimeMsec(pMiscCMD->MiscCmdTimeStamp);
                pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
            }
        }
        break;
        case cHcRebootFwAction:
        case cHcRebootFwSyncBuffer:
        case cHcRebootFwWaitBuffer:
        case cHcRebootFwSyncOther:
        case cHcRebootFwWaitOther:
        case cHcRebootFwReLoadSBL:
        {
            // Reboot
            if (pMiscCMD->rbFw.rebootMode == REBOOT_MODE_NORMAL)
            {
                rPcieAssistX4.pcieX4AssistCiiRegisterAddress0[0].all = 0; // for CA1, disable cii#0 VfPcieMsixCap
                rPcieAssistX4.pcieX4AssistCiiRegisterAddress0[1].all = 0; // for CA1, disable cii#1 Bar0

                if (pMiscCMD->rbFw.isRecovery) HostBootFromNewFW(cInitBootRecovery, pMiscCMD->rbFw.bootState, pMiscCMD);
                else                           HostBootFromNewFW(cInitBootFwUpdated, pMiscCMD->rbFw.bootState, pMiscCMD);
            }
            else if (pMiscCMD->rbFw.rebootMode == REBOOT_MODE_SAFE)
            {
                // Step 1. Halt All CPU Except C0C0

                rPmu.cpuWakeupCfg2.b.CLUSTER0_NCOREHALT = 1;
                rPmu.cpuWakeupCfg2.b.CLUSTER1_NCOREHALT = 0;
                rPmu.cpuWakeupCfg2.b.CM7_COREWAIT = 3;

                // Step 2. Wait for all TX FIFO empty
                HalCpu_DelayUsec(100000);

                // Step 3. Set Safe Mode
                HalPmu_ConfigRomSafeMode(ENABLE);

                // Step 4. Warm Reset CPU with 0x1D1E
                HalCpu_Reboot();
                return cEcNoError;
            }
        }
        break;
        default:
        Debug_Log(cLogHost, cLogError, ("[Misc] %s Undef ST|0x%x\n", __FUNCTION__, pMiscCMD->state));
        break;
    }
    return cEcInProgress;
}

uint32_t HostProtocol_DeletQueue(HostMisc_t* pMiscCMD)
{
    uint8_t checkTO = TRUE;
    for(uint16_t cmdIdx = 0; cmdIdx < NUMBER_OF_HW_IO_CMD; cmdIdx++)
    {
        if(((GET_IO_SQID_FROM_INDEX(cmdIdx) == pMiscCMD->qid) || (pMiscCMD->qid == DWORD_MASK)) &&
           ((GET_IO_FID_FROM_INDEX(cmdIdx) == pMiscCMD->fid) || (pMiscCMD->fid == DWORD_MASK)) &&
           BA_TESTB_U32_L2M(rNvmeBitmap.CIABM, cmdIdx))
        {
            checkTO = FALSE;
            break;
        }
    }
    if (checkTO)
    {
        // TODO: Check Command Timeout
        // Send Complete to Admin
        bool bTimeout = FALSE;
        IpcAdminStatusEntry_t adminStsEntry = {0};

        adminStsEntry.opcode    = cQsDeleteOneSq;
        adminStsEntry.pCallBack = NULL;
        adminStsEntry.clusterId = HalCpu_GetClusterId();
        adminStsEntry.coreId    = HalCpu_GetCoreId();
        adminStsEntry.param0    = cEcNoError;
        adminStsEntry.param1    = 0;
        // Debug_Log(cLogHost, cLogError, ("[HOST] DelteQ FID.QID|%x.%x\n", pMiscCMD->fid, pMiscCMD->qid));

        Mrvl_WaitUntil((HostProtocol_SendIpccMsg(cHpAd_SqCrDeQueue, (IpcAdminStatusEntry_t *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t)) == cEcNoError), 1000 * 1000, &bTimeout);
        if(bTimeout)
        {
            Debug_Log(cLogHost, cLogError, ("[HOST] DelteQ FID.QID|%x.%x TO\n", pMiscCMD->fid, pMiscCMD->qid));
            ASSERT(0);
        }
        return cEcNoError;
    }
    else
    {
        return cEcInProgress;
    }
}

uint32_t HostProtocol_AbortEvent(HostMisc_t *pMiscCMD)
{

    switch (pMiscCMD->state)
    {
        case cHcIoAbortCheckCABM:
        {
            if (!((GET_IO_SQID_FROM_INDEX(pMiscCMD->abIo.cid) == pMiscCMD->qid) &&
                  (GET_IO_FID_FROM_INDEX(pMiscCMD->abIo.cid) == pMiscCMD->fid) &&
                  BA_TESTB_U32_L2M(rNvmeBitmap.CIABM, pMiscCMD->abIo.cid)))
            {
                Debug_Log(cLogCommon, cLogInfo, ("[%s] Step|%d FID.QID|%d.%d CID|%d\n",
                    __FUNCTION__, pMiscCMD->state, pMiscCMD->fid, pMiscCMD->qid, pMiscCMD->abIo.cid));
                pMiscCMD->state++;
            }
        }
        break;
        case cHcIoAbortDone:
        {
            // TODO: Check Command Timeout
            // Send Complete to Admin
            bool bTimeout = FALSE;
            IpcAdminStatusEntry_t adminStsEntry = {0};

            adminStsEntry.opcode    = cIpcOpcAbortIoCmd;
            adminStsEntry.hostCmdId = pMiscCMD->abIo.pAdmCmd;
            adminStsEntry.pCallBack = (IpcCallback_t)pMiscCMD->abIo.pCallBack;
            adminStsEntry.clusterId = HalCpu_GetClusterId();
            adminStsEntry.coreId    = HalCpu_GetCoreId();
            adminStsEntry.param0    = pMiscCMD->error;

            if(HostProtocol_SendIpccMsg(cHpAd_SqAdminStatus, (IpcAdminStatusEntry_t *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t)) == cEcNoError)
            {
                Debug_Log(cLogCommon, cLogInfo, ("[%s] Step|%d FID.QID|%d.%d CID|%d Error|%x\n",
                    __FUNCTION__, pMiscCMD->state, pMiscCMD->fid, pMiscCMD->qid, pMiscCMD->abIo.cid, pMiscCMD->error));

                return cEcNoError;
            }
        }
        break;
        default:
            Debug_Log(cLogHost, cLogError, ("[%s]L:%d ST|0x%x\n", __FUNCTION__, __LINE__, pMiscCMD->state));
            ASSERT(0);
            break;
    }
    return cEcInProgress;
}

uint32_t HostProtocol_WaitIpccAdmin(HostMisc_t *pMiscCMD)
{
    uint32_t qid = ((pMiscCMD->fid << 8) | (pMiscCMD->qid));
    void *pEntry = HalIpcc_RequestProducerQueueEntry(gPpIpccSqMgr[qid], sizeof(IpcAdminStatusEntry_t));
    if (pEntry != NULL)
    {
        IpcAdminStatusEntry_t adminStsEntry = {0};
        // send the ssd table information to DP0. The start SSD block index is 0. the SSD block number is half
        adminStsEntry.clusterId = HalCpu_GetClusterId();
        adminStsEntry.coreId = HalCpu_GetCoreId();
        if(pMiscCMD->wIpcc.state == TRUE)
        {
            adminStsEntry.state          = TRUE;
            adminStsEntry.hostCmdId      = pMiscCMD->wIpcc.hostCmdId;
            adminStsEntry.pCallBackState = (IpcCallbackState_t)pMiscCMD->wIpcc.pCallBack;
        }
        else
        {
            adminStsEntry.pCallBack = (IpcCallback_t)pMiscCMD->wIpcc.pCallBack;
        }
        adminStsEntry.isMiCmd= pMiscCMD->wIpcc.isMiCmd;
        adminStsEntry.param0 = pMiscCMD->wIpcc.param[0];
        adminStsEntry.param1 = pMiscCMD->wIpcc.param[1];
        adminStsEntry.param2 = pMiscCMD->wIpcc.param[2];
        adminStsEntry.param3 = pMiscCMD->wIpcc.param[3];
        MEM_COPY(pEntry, &adminStsEntry, sizeof(IpcAdminStatusEntry_t));
        HalIpcc_UpdateProducerQueueWrPtr(gPpIpccSqMgr[qid], sizeof(IpcAdminStatusEntry_t));
        return cEcNoError;
    }
    return cEcInProgress;
}

void HostMiscEventHandle(void)
{
    HostMisc_t* pMiscCMD = (HostMisc_t*)HostCmd_PopHead(HCMD_POOL_MISC_WAIT_PROC);
    uint32_t result = cEcNoError;

    if (pMiscCMD->prevState == pMiscCMD->state)
    {
        TraceLogMiscEvent_t tLogMiscEvent = {0};
        tLogMiscEvent.opCode = pMiscCMD->opCode; // 0xaabbccff
        MEM_COPY(&tLogMiscEvent.param[0], &pMiscCMD->dw[0], sizeof(uint32_t) * 8);
        TRACELOG_RECORD_INFO(cTrHostMiscEventInfo, &tLogMiscEvent, sizeof(TraceLogMiscEvent_t));

        Debug_Log(cLogHost, cLogInfo, ("[MISC]O(%d)S(%d)\n", pMiscCMD->opCode, pMiscCMD->state));
        pMiscCMD->prevState++;
    }

    switch(pMiscCMD->opCode)
    {
        case cMiscOpDeleteOneSQ:
            result = HostProtocol_DeletQueue(pMiscCMD);
            break;
        case cMiscOpReset:
            result = HostProtocol_ResetEvent(pMiscCMD);
            break;
        case cMiscOpFwCommit:
            result = HostProtocol_FwCommitEvent(pMiscCMD);
            break;
        case cMiscOpAbortIo:
            result = HostProtocol_AbortEvent(pMiscCMD);
            break;
        case cMiscOpReBootFw:
            result = HostProtocol_RebootFw(pMiscCMD);
            break;
        case cMiscOpWaitIpccAdmin:
            result = HostProtocol_WaitIpccAdmin(pMiscCMD);
            break;
        default:
            Debug_Log(cLogHost, cLogError, ("[HMSE] Error OP|0x%x Unknown\n", pMiscCMD->opCode));
            ASSERT(0);
            break;
    }

    if(result == cEcInProgress)
    {
        HostCmd_PushTail(HCMD_POOL_MISC_WAIT_PROC, (HostCmd_t*)pMiscCMD);
    }
    else
    {
        HostCmd_PushTail(HCMD_POOL_MISC_FREE, (HostCmd_t*)pMiscCMD);
    }
}

ATTR_ALWAYS_INLINE void HostPendingIOHandle(void)
{
    uint32_t msgCnt;
    void*    pEntry;
    uint8_t  count = 16;

    BEGIN_HOST_PERF_COUNTER();
    for (uint32_t idx = 0; idx < 2; idx++)
    {
        uint32_t pool = HCMD_POOL_WAIT_IPCC_ALLOC_BUF_DA0 + idx;
        uint32_t qid = cHpDa0_SqIoCmd + idx;
        while (gHostCmdInfo.cmdCnt[pool])
        {
            IPCCHp2Da_t *pREntry;
            if((pREntry = (IPCCHp2Da_t*)HALIPCC_REQ_PQ_ENTRY(gPpIpccSqMgr[qid], sizeof(IPCCHp2Da_t))) != NULL)
            {
                if (gIdleFlag) gIdleFlag = FALSE;
                HostCmd_t* pHcmdQ = HostCmd_PopHead(pool);
                pREntry->xferEntry           = pHcmdQ->xferEntry;
                pHcmdQ->busy                 = cMsgReleased;
                HALIPCC_UPDT_PQ_WR_PTR(gPpIpccSqMgr[qid], sizeof(IPCCHp2Da_t));
                if (gHostProMgr.hostProcReqCnt[idx])
                {
                    gHostProMgr.hostProcReqCnt[idx]--;
                }
            }
            else break;
            count = 1;
        }
    }

    msgCnt = MIN(gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_IPCC_IO_TO_BUFF], count);
    while (msgCnt--)
    {
        if((pEntry = HALIPCC_REQ_PQ_ENTRY(gPpIpccSqMgr[cHpBuffer_SqIoCmd], sizeof(IpcIOMsg_t))) != NULL)
        {
            IpcIOMsg_t IoMsg         = {0};

            HostCmd_t *pHcmdQ = HostCmd_PopHead(HCMD_POOL_WAIT_IPCC_IO_TO_BUFF);
            HCMD_SET_STATE(pHcmdQ, cHcmdStateIpccToBuffer);
            IoMsg.xferEntry          = pHcmdQ->xferEntry;
            IoMsg.xferEntry.totalNlb = pHcmdQ->totalNlb;
            gHostProMgr.hostProcReqCnt[cBuffCommand]++;
            MEM_COPY((uint8_t *)pEntry, (uint8_t *)&IoMsg, sizeof(IpcIOMsg_t));
            HALIPCC_UPDT_PQ_WR_PTR(gPpIpccSqMgr[cHpBuffer_SqIoCmd], sizeof(IpcIOMsg_t));
        }
        else break;
    }

    msgCnt = gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_TRIM_DONE];
    while ((msgCnt --) && (mcqInUseBitmap != U32_ALL_BIT_SET))  //jira FX1-47
    {
        HostCmd_t *pHcmdQ = HostCmd_PopHead(HCMD_POOL_WAIT_TRIM_DONE);
        uint64_t TrimTotalnb = pHcmdQ->TrimTotalnb;
        HOST_TrimSendCq(pHcmdQ);

        // For WorkLoadLog
        gNvmeTeleIOlog.hostTrimCommands++;
        gNvmeTeleIOlog.nlbTrim += pHcmdQ->xferEntry.nb;
    }

    STAGE_HOST_PERF_COUNTER(cHc_HostPendingIOHandle);
}

/**
 * Host Command Pending fiber.
 * This fiber processes pending Host commands in the 'ExeReady', 'ResourceWait' and
 * 'OrderWait' command lists.
 */
ATTR_ALWAYS_INLINE void HostCommandPendingFiber(void)
{
    HostCmd_t* pHcmdQ = NULL;
    uint32_t mcodInsert = gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_INSERT];
    uint32_t mcodCheck  = gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_CHECK];
    #if 0//HOST_DATASETMANAGEMENT_QD1 == TRUE
    uint32_t mcodDel = gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_DELETE];
    #endif

    BEGIN_HOST_PERF_COUNTER();
    /*
    //TODO: Need reorgation pending service flow.........
    */

    if (mcodInsert)
    {
        HalFwAvailBufAddr_t mcodHostInfo = {0};
        uint32_t reqSize = HalMcod_RequestSqEntries(gMcodSqMgr, mcodInsert * sizeof(McodSqEntry_t), &mcodHostInfo, TRUE);
        if (reqSize)
        {
            uint32_t totalCnt, loopCnt;
            totalCnt = loopCnt = reqSize / sizeof(McodSqEntry_t);
            McodSqEntry_t *pEntry = (McodSqEntry_t *)mcodHostInfo.pBufAddr0;
            while (loopCnt--)
            {
                pHcmdQ = HostCmd_PopHead(HCMD_POOL_WAIT_MCOD_INSERT);
                IpcIoCmdEntry_t *ioEntry = GetHcmdXferEntryPtr(pHcmdQ);
                pEntry->dw[0] = MCOD_INSERT_CHK_CMD_DW0(MCOD_INSERT_COMMAND(ioEntry->direction), ioEntry->hostCmdId);
                pEntry->insertCmd.BLK_CNT  = ioEntry->totalNlb;
                pEntry->insertCmd.LAA_LOW  = ioEntry->laa;
                pEntry->insertCmd.LAA_HIGH = 0;
                pEntry->insertCmd.NSID     = ioEntry->nsId;

                HALLIPCC_NEXT_ENTRY(mcodHostInfo, McodSqEntry_t, pEntry);
            }
            HalMcod_UpdateSqWrPtr(gMcodSqMgr, reqSize);
            gHostCmdInfo.mcodInsertCnt += totalCnt;
            gHostCmdInfo.mcodCnt       += totalCnt;
        }
    }
    
    // Read Mcod delete
#if 0//HOST_DATASETMANAGEMENT_QD1 == TRUE
    if (mcodDel)
    {
        HalFwAvailBufAddr_t mcodHostInfo = {0};
        uint32_t reqSize = HalMcod_RequestSqEntries(gMcodSqMgr, mcodDel * sizeof(McodSqEntry_t), &mcodHostInfo, TRUE);
        if (reqSize)
        {
            uint32_t totalCnt, loopCnt;
            totalCnt = loopCnt = reqSize / sizeof(McodSqEntry_t);
            McodSqEntry_t *pEntry = (McodSqEntry_t *)mcodHostInfo.pBufAddr0;
            while (loopCnt--)
            {
                pHcmdQ = HostCmd_PopHead(HCMD_POOL_WAIT_MCOD_DELETE);
                uint32_t cmdId = pHcmdQ->xferEntry.hostCmdId;
                uint32_t reqDataNum = (cmdId & 1);
                uint32_t pool = HCMD_POOL_WAIT_IPCC_ALLOC_BUF_DA0 + reqDataNum;

                UPDATE_MCOD_DELETE_CMD_DW0_NEW(pEntry->dw[0], cmdId, gMcodCmdMap[cmdId])
                gHostProMgr.hostProcReqCnt[reqDataNum]++;
                HostCmd_PushTail(pool, pHcmdQ);
                HALLIPCC_NEXT_ENTRY(mcodHostInfo, McodSqEntry_t, pEntry);
            }
            HalMcod_UpdateSqWrPtr(gMcodSqMgr, reqSize);
            gHostCmdInfo.mcodDeleteCnt += totalCnt;
            gHostCmdInfo.mcodCnt += totalCnt;
        }
    }
#endif

    while (mcodCheck--)
    {
        pHcmdQ = gHostCmdInfo.head[HCMD_POOL_WAIT_MCOD_CHECK];
        if (MCOD_CHECK(pHcmdQ->xferEntry, gMcodCmdInfo[pHcmdQ->xferEntry.hostCmdId], 0, gHostCmdInfo.mcodCnt) == cEcNoError)
        {
            // gHostCmdInfo.mcodCnt++;
            HCMD_SET_STATE(pHcmdQ, cHcmdStatePushToMcod);
            HostCmd_PopHead(HCMD_POOL_WAIT_MCOD_CHECK);
        }
        else break;
    }

    STAGE_HOST_PERF_COUNTER(cHc_HostCommandPendingFiber);
}
#endif

#if SUPPORT_PCIE_SIG  //AMD Rlink issue
void HostHandleAMDRelinkIssue(void)
{
    uint32_t gSetRxEQ = 1;
    uint32_t tmp;

    tmp = rPciePfX4.pciePfX4LinkControlLinkStatus.all;
    if(gSetRxEQ && ((((tmp>>16)&0xf))==5)) //if Gen 5
    {
        tmp = REG32_READ(0x100c4010);

        if((tmp&(1>>18)) == 0) //if EQ = 0
        {
            tmp|=(1<<18);
            REG32_WRITE(0x100c4010, tmp);
            if(rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_NEGO_LINK_WIDTH == 4)
            {
                tmp = REG32_READ(0x100e4010);
                tmp|=(1<<18);
                REG32_WRITE(0x100e4010, tmp);
            }
        }
    }
}
#endif

#if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
/**
 * Host IPC Fibre.
 * This fiber processes IPC message from DC cores for I/O commands.
 */
ATTR_ALWAYS_INLINE void HostProtocolIpcFiber(void)
{
    // IpcAdminCmdEntry_t* pAdminCmd = (IpcAdminCmdEntry_t*)HalIpcc_PopConsumerQueueEntry(gPpIpccCqMgr[cAdHp_CqAdminStatus], sizeof(IpcAdminCmdEntry_t));
    IpcAdminCmdEntry_t* pAdminCmd = (IpcAdminCmdEntry_t*)HALIPCC_POP_CQ_ENTRY(gPpIpccCqMgr[cAdHp_CqAdminStatus], sizeof(IpcAdminCmdEntry_t));

    BEGIN_HOST_PERF_COUNTER();

    if (pAdminCmd != NULL)
    {
        if (gIdleFlag) gIdleFlag = FALSE;

        if (pAdminCmd->internalOnly == 0)       // NVMe VU command
        {
            MrvlVuCdb_t* pMrvlVuCdb = (MrvlVuCdb_t*) pAdminCmd->vu.vuCdbAddress;
            Debug_Log(cLogHost, cLogAllLevels, ("[AdmReq] opc=%X internal|%x\n", pAdminCmd->internal.opc, pAdminCmd->internalOnly));
            ASSERT(pMrvlVuCdb->subOpc == cVscHostTestCmd);
        }
        else                // internal command
        {
            // Debug_Log(cLogHost, cLogAllLevels, ("[AdmReq] opc=%X Msg0|%x\n", pAdminCmd->internal.opc, pAdminCmd->internal.msg[0]));

            TraceLogHostIpcFiber_t tLogIpcFiber = {0};
            tLogIpcFiber.opCode        = pAdminCmd->internal.opc; // 0xaabbccff
            MEM_COPY(&tLogIpcFiber.param[0], &pAdminCmd->internal.msg[0], sizeof(uint32_t) * 5);
            TRACELOG_RECORD_INFO(cTrHostIpcFiberInfo, &tLogIpcFiber, sizeof(TraceLogHostIpcFiber_t));

            switch (pAdminCmd->internal.opc)
            {
            case cIpcOpcRequestSupportedIoCmdBitmap:
                ResponseSupportedIoCmdBitmap(pAdminCmd);
                break;
            case cIpcOpcSetSsdTableInfo:
                HostProtocol_ShareSsdMgrInfo(pAdminCmd, cHpAd_SqAdminStatus);
                break;
            case cIpcOpcNsManagement:
                NamespaceManagement(pAdminCmd);
                break;
            case cIpcOpcWriteCacheInfo:
                WriteCacheInfo(pAdminCmd);
                break;
            case cIpcOpcRequestIoCmdAbortBitmapAddr:
                PpShareAbortBitmapAddr(pAdminCmd, cHpAd_SqAdminStatus);
                break;
            case cIpcOpcHwAbortCmdDone:
                HandleCommandAbortDone(pAdminCmd);
                break;
            case cIpcOpcQueueSync:
                QueueStatusHandling(pAdminCmd);
                break;
            case cIpcOpcRequestFuncEnBitmapAddr:
                ResponseFuncEnBitmapAddr(pAdminCmd);
                break;
            case cIpcOpcFwCommit:
            {
                BEGIN_MULTI_CS(cSpinLockFwDramMemory)
                FwCommit(pAdminCmd);
                END_MULTI_CS(cSpinLockFwDramMemory)
                break;
            }
            case cIpcOpcReboot:
                HostProtocol_Reboot(pAdminCmd);
                break;
            case cIpcOpcAbortIoCmd:
                // AbortIoCmd(pAdminCmd);
                HostProtocol_AbortIO(pAdminCmd->internal.fId, pAdminCmd->internal.sqId, pAdminCmd->internal.cmdId, pAdminCmd->hostCmdId, (uint32_t)pAdminCmd->pCallBack);
                break;
            case cIpcOpcDtamErrAbortIoCmd:
                HostProtocol_DatmErrAbortCmd(pAdminCmd->internal.pauseClearSetting, pAdminCmd->internal.hwErrAbort.errCode, pAdminCmd->hostCmdId);
                break;
            case cIpcOpcFormat:
                HostProtocolUpdateFormatInfo(pAdminCmd);
                break;
            #if CO_SUPPORT_LOGPAGE_SMART
            case cIpcOpcSmart:
                HostMsg_HostSmartOp((MsgSmart_t*)pAdminCmd);
                break;
            #endif
            #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
            case cIpcOpcLatencyMon:
                HostMsg_HostLatencyMon((MsgLatencyMon2Host*)pAdminCmd);
                break;
            #endif
            #if CO_SUPPORT_PCIE_EYE_SCAN
            case cIpcOpcPcieEyeScan:
                PcieEyeScan(pAdminCmd);
                break;
            #endif
            #if CO_SUPPORT_SANITIZE
            case cIpcOpcSanitize:
                NvmeUpdateSanitizeSts(pAdminCmd);
                break;
            case cIpcOpcSanitizeStatusSet:
                sNvmeIoMgr.sstatus = pAdminCmd->internal.sanitizeReq.sstatus;
                break;
            #endif
            #if ((CO_SUPPORT_DIRECTIVES) || (ADMIN_RECOVERY_ENABLE))
            case cIpcOpcDirectiveRequest:
                DirectiveSync(pAdminCmd);
                break;
            #endif
            #if (UNC_TABLE_ENABLE)
            case cIpcOpcUncTbl:
                UncTbl_Sysinfo_store();
                break;
            #endif
            case cIpcOpcTelemetry:
                HostTelemetryInfo(pAdminCmd);
                break;
            #if (DEBUGDUMP_ENABLE)
            case cIpcOpcHostDebugDump:
                HalIrqGic_SoftGenerateIrq(cIrqSgiId0, cIrqTargetAll, 0);
                break;
            #endif
            #if (WORKLOADLOG_ENABLE)
            case cIpcOpcHostWorkLoadLog:
                HalIrqGic_SoftGenerateIrq(cIrqSgiId2, cIrqTargetAll, 0);
                break;
            #endif
            #if (SUPPORT_READ_ONLY_MODE)
            case cIpcOpcTriggerReadOnlyMode:
            {
                smSrsVucInfo.operationMode = RO_MODE;
                gReadOnlyMode = smReadOnly = TRUE;
                Debug_Log(cLogHost, cLogInfo, ("[HOST] Enter read only mode\n"));
                break;
            }
            #endif
            #if (CO_SUPPORT_SMART_ADD)
            case cIpcOpcSmartAdd:
                HostMsg_HostSmartAddOp((MsgSmart_t *)pAdminCmd);
                break;
            #endif
            default:
                Debug_Log(cLogHost, cLogWarning, ("[Pp] Unsupported IPC request, opc=%X\n", pAdminCmd->internal.opc));
                break;
            }
        }
        //Debug_DumpMemU32((uint32_t)pAdminCmd, sizeof(IpcAdminCmdEntry_t));

        HalIpcc_UpdateConsumerQueueRdPtr(gPpIpccCqMgr[cAdHp_CqAdminStatus], sizeof(IpcAdminCmdEntry_t));
    }

    STAGE_HOST_PERF_COUNTER(cHc_HostProtocolIpcFiber);
}
#endif

void ShareWriteCacheInfo(IpcAdminCmdEntry_t* pAdminCmd, HpIpcSqId_t sqId)
{
    uint16_t fid = HIGH16(pAdminCmd->internal.msg[1]);
    bool writeCache = LOW16(pAdminCmd->internal.msg[1]);
    Debug_Log(cLogHost, cLogInfo, ("Share write cache info(%X).\n", pAdminCmd->internal.msg[1]));

    IpcAdminStatusEntry_t adminStsEntry = {0};
    adminStsEntry.param0 = writeCache;
    adminStsEntry.param1 = fid;
    adminStsEntry.clusterId = HalCpu_GetClusterId();
    adminStsEntry.coreId = HalCpu_GetCoreId();
    adminStsEntry.pCallBack = pAdminCmd->pCallBack;

    HostProtocol_SendIpccMsg(sqId, (IpcAdminStatusEntry_t *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
}

void EnableWriteCache(uint32_t cacheInfo)
{
    bool enable = LOW16(cacheInfo);
    uint16_t fid = HIGH16(cacheInfo);
    NvmeCmd_EnableWriteCache(fid, enable);
}

void WriteCacheInfo(IpcAdminCmdEntry_t* pAdminCmd)
{
    if (pAdminCmd != NULL)
    {
        switch (pAdminCmd->internal.msg[0])
        {
            case cWriteCacheOpcSetInfo:
                Debug_Log(cLogHost, cLogInfo, ("Set write cache(%X).\n", pAdminCmd->internal.msg[1]));
                EnableWriteCache(pAdminCmd->internal.msg[1]);
                ShareWriteCacheInfo(pAdminCmd, cHpAd_SqAdminStatus);
                break;
            case cWriteCacheOpcGetInfo:
                ShareWriteCacheInfo(pAdminCmd, cHpAd_SqAdminStatus);
                break;
            default:
                break;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @ brief FW Commit
**/
//-----------------------------------------------------------------------------
void FwCommit(IpcAdminCmdEntry_t* pAdminCmd)
{
    // U8*           pBuffer = (uint8_t*) HW_DDR_R8DWFW_ADDR;
    DfwActFlag_t  fwActFlag = {0};
    U8            fwSlot = SYSINFO->d.MiscData.d.FwSlot.activeFwSlot;
    U32           imageSize = pAdminCmd->internal.imageSize;
    Error_t       error = cEcNoError;
    bool          timeOut = false;

    if (pAdminCmd->internal.FS == 0)
    {
        fwActFlag.b.slot = fwSlot; //(SYSINFO->d.MiscData.d.FwSlot.activeFwSlot == DFW_NVME_SLOT1) ? DFW_NVME_SLOT2 : DFW_NVME_SLOT1;
    }
    else
    {
        fwActFlag.b.slot = pAdminCmd->internal.FS;
    }

    if ( (pAdminCmd->internal.CA == FW_CA0_REPLACE_NOT_ACT) ||
         (pAdminCmd->internal.CA == FW_CA1_REPLACE_RESET_ACT) ||
        ((pAdminCmd->internal.CA == FW_CA3_REPLACE_IMMED_ACT) && (imageSize)))
    {
        fwActFlag.b.download    = ENABLE;
        fwActFlag.b.fwSignCheck = ENABLE;
        fwActFlag.b.nandProgram = ENABLE;
    }

    if ((pAdminCmd->internal.CA == FW_CA1_REPLACE_RESET_ACT) ||
        (pAdminCmd->internal.CA == FW_CA2_NOT_REP_RESET_ACT) ||
        (pAdminCmd->internal.CA == FW_CA3_REPLACE_IMMED_ACT))
    {
        fwActFlag.b.bootNewFw = ENABLE;
        fwSlot = fwActFlag.b.slot;
    }

    fwActFlag.b.skipFwChk = pAdminCmd->internal.skipFwChk;

    // if ((pAdminCmd->internal.CA == FW_CA3_REPLACE_IMMED_ACT) && (imageSize))
    // {
    //     fwActFlag.b.ca3 = true;
    // }
    fwActFlag.b.ca = pAdminCmd->internal.CA;
    fwActFlag.b.ImageExist = (imageSize) ? TRUE : FALSE;

    // if (fwActFlag.b.download)
    // {
    //     error = FirmwareImage_Download(pBuffer, imageSize, &fwActFlag, NULL);
    // }

    if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_FREE])
    {
        HostMisc_t* pMiscCMD = (HostMisc_t*)HostCmd_PopHead(HCMD_POOL_MISC_FREE);
        MEM_CLR((void*)&pMiscCMD->dw[0], sizeof(uint32_t) * 8);

        pMiscCMD->opCode    = cMiscOpFwCommit;
        pMiscCMD->error     = error;
        pMiscCMD->qid       = pAdminCmd->hostCmdId;
        pMiscCMD->dnfw.isMiCmd     = pAdminCmd->isMiCmd;
        pMiscCMD->dnfw.fwActFlag   = fwActFlag.all;
        pMiscCMD->dnfw.imageSize   = imageSize;
        pMiscCMD->dnfw.pCallBack   = (uint32_t)pAdminCmd->pCallBack;
        pMiscCMD->dnfw.pAdmCmd     = (uint32_t)pAdminCmd->internal.pentry;
        pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
        HostCmd_PushHead(HCMD_POOL_MISC_WAIT_PROC, (HostCmd_t*)pMiscCMD);
        return;
    }
    else
    {
        Debug_Log(cLogFwImage, cLogError, ("[HMOD] Err Misc Msg Null\n"));
        ASSERT(0);
    }

}

//-----------------------------------------------------------------------------
/**
    Host BootFromNewFW
**/
//-----------------------------------------------------------------------------
void HostBootFromNewFW(InitBootMode_t bootMode, uint8_t bootState, HostMisc_t *pMiscCMD)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
    WarmBootStatistics_t *pWarmBootCfg = (HalCpu_GetClusterId() != 2) ? (WarmBootStatistics_t *)HW_DDR_R8OTFDATA_ADDR : (WarmBootStatistics_t *)(HW_DDR_M7OTFDATA_ADDR + HW_DDR_R8OTFDATA_SIZE);
    uint32_t cpuId, timer;
    uint8_t numberOfCores = 10;
    TimerTick_t lastTick;
    volatile uint32_t* otfStatus = &rPmu.socRomSafemodeSetting[0];

    // Debug_Log(cLogCommon, cLogInfo, ("[%s] M|0x%x S|0x%x Step|0x%x\n", __FUNCTION__, bootMode, bootState, pMiscCMD->state));

    switch (pMiscCMD->state)
    {
        case cHcRebootFwAction:
        {
            REG_U32(otfStatus) = 1;
            REG_U32(otfStatus) |= (1 << 16);
            // Send Ipc Request Others PC reset
            pFwCfg->bootMode = bootMode;
            pFwCfg->bootState = bootState;
            FirmwareConfig_UpdateCRC();

            // Initial WarmBootStatistics
            MEM_CLR((void *)pWarmBootCfg, sizeof(WarmBootStatistics_t));
            pWarmBootCfg->Hdr.validTag = WARM_BOOT_TAG;
            pWarmBootCfg->Hdr.crc32 = DWORD_MASK;
            WarmBoot_StoreStaticArea(_CPU_FUNC_, (uint8_t)pFwCfg->bootMode);
            HalCpu_InsertDataMemoryBarrier();
            pMiscCMD->rbFw.fwCaSyncCoreBmp = 1; // set C0C0 bit
            pMiscCMD->state++;
            pMiscCMD->rbFw.execTime = HalTimer_GetElapsedTimeMsec(pMiscCMD->MiscCmdTimeStamp);
            pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
        }
        break;
        case cHcRebootFwSyncBuffer:
        {
            // First Sync Buffer to do FwCommit Action flow
            MsgMisc_t msg = {0};
            uint8_t retry = numberOfCores;
            cpuId = CPU_FUNC_BUFF_MAIN;
            HostProtocol_SetFwCommitMsg(cpuId, &msg);

            REG_U32(otfStatus) |= MASK(numberOfCores);
            // while(HostProtocol_SendIpcMonMsg(cpuId, (void*)&msg, sizeof(msg)) != cEcNoError)
            if (HostProtocol_SendMiscEventMsg(cpuId, (void *)&msg, sizeof(msg)) == cEcNoError)
            {
                pMiscCMD->rbFw.fwCaSyncCoreBmp |= BIT(cpuId);
                pMiscCMD->state++;
                pMiscCMD->rbFw.execTime = HalTimer_GetElapsedTimeMsec(pMiscCMD->MiscCmdTimeStamp);
                pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
            }
        }
        case cHcRebootFwWaitBuffer:
        {
            uint32_t chkCoreLockBmp = ((BIT(CPU_FUNC_LUT_MAIN) | BIT(CPU_FUNC_BUFF_MAIN)) << 16);
            // check buffer & lut CA store
            if (((REG_U32(otfStatus) & chkCoreLockBmp) == chkCoreLockBmp))
            {
                pMiscCMD->state++;
                pMiscCMD->rbFw.execTime = HalTimer_GetElapsedTimeMsec(pMiscCMD->MiscCmdTimeStamp);
                pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
            }
        }
        break;
        case cHcRebootFwSyncOther:
        {
            // Step 2. Halt Other Cpu
            for (cpuId = 1; cpuId < numberOfCores; cpuId++)
            {
                if ((pMiscCMD->rbFw.fwCaSyncCoreBmp & BIT(cpuId)) == 0)
                {
                    MsgMisc_t msg = {0};

                    HostProtocol_SetFwCommitMsg(cpuId, &msg);
                    if (HostProtocol_SendMiscEventMsg(cpuId, (void *)&msg, sizeof(msg)) == cEcNoError)
                    {
                        pMiscCMD->rbFw.fwCaSyncCoreBmp |= BIT(cpuId);
                    }
                    else
                    {
                        // Retry Next round
                        return;
                    }
                }
            }
            if (pMiscCMD->rbFw.fwCaSyncCoreBmp == MASK(numberOfCores))
            {
                pMiscCMD->state++;
                pMiscCMD->rbFw.execTime = HalTimer_GetElapsedTimeMsec(pMiscCMD->MiscCmdTimeStamp);
                pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
            }
        }
        break;
        case cHcRebootFwWaitOther:
        {
            // Wait Cpu Lock
            lastTick = HalTimer_ReadGlobalTimerTick();
            if ((REG_U32(otfStatus) & ((BIT(numberOfCores) - 1) << 16)) != ((BIT(numberOfCores) - 1) << 16))
            {
                if (HalTimer_GetElapsedTimeMsec(pMiscCMD->MiscCmdTimeStamp) > 1000 * 20)
                {
                    Debug_Log(cLogCommon, cLogInfo, ("[HMOD] Cpu Lock|%x\n", REG_U32(otfStatus)));
                    ASSERT(0);
                }
                return;
            }
            else
            {
                pMiscCMD->state++;
                pMiscCMD->rbFw.execTime = HalTimer_GetElapsedTimeMsec(pMiscCMD->MiscCmdTimeStamp);
                pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
            }
        }
        break;
        case cHcRebootFwReLoadSBL:
        {
            // Step 2. Wait for all TX FIFO empty.
            Debug_Log(cLogCommon, cLogInfo, ("[HMOD] Cpu Lock|%x\n", REG_U32(otfStatus)));
            HalIpcc_Enable(false);
            HalXor_InitQueueMode(false, NULL, NULL);

            while (HalIpcc_IsEnabled())
            {
                /// Nothing, wait until IPCC engine is disabled.
                HalTimer_DelayUsec(1);
            }
            // HalCpu_DelayUsec(1000);

            // Disable FWIA
            // Debug_Log(cLogCommon, cLogInfo, ("[HMOD] Disable FWIA\n"));
            // NvmeFwia_Enable(FWIA_EN);
            HalNvme_FwiaEnable(FALSE);

            // Update WarmBootStatistics CRC
            pWarmBootCfg->Hdr.crc32 = CalcCrc32((void *)&pWarmBootCfg->Hdr.all[sizeof(WarmBootStsHdr)], sizeof(WarmBootStatistics_t) - sizeof(WarmBootStsHdr));
            Debug_Log(cLogCommon, cLogInfo, ("[HOST] Statistic Data Hdr:%x Crc: 0x%x\n", pWarmBootCfg->Hdr.validTag, pWarmBootCfg->Hdr.crc32));
            HalCpu_InsertDataMemoryBarrier();

            // Debug_Log(cLogCommon, cLogInfo, ("[HMOD] Disable IRQ\n"));
        #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
            HalIrqGic_Disable(cIrqTimer4);
        #endif
            HalCpu_DisableIrq();
            HalIrqGic_DistributorControl(DISABLE);
            HalIrqGic_CpuInterfaceControl(DISABLE);

            HalIrqGic_Disable(cIrqSgiId2);
            HalIrqGic_Disable(cIrqWatchDog);
            HalIrqGic_Disable(cIrqUartRx);
            HalIrqGic_Disable(cIrqSgiId0);
            HalIrqGic_Disable(cIrqRamErrCl0);
            HalIrqGic_Disable(cIrqAxResvB0FatalRamErrM7);
            HalIrqGic_Disable(cIrqIds);

            HalIrqGic_Disable(cIrqTimer3);
            HalIrqGic_Disable(cIrqTimer2);
            HalIrqGic_Disable(cIrqTimer1Int0);
            HalIrqGic_Disable(cIrqTimer1Int1);
            HalIrqGic_Disable(cIrqTimer1Int2);
            HalIrqGic_Disable(cIrqB0TimerC1C2);
            HalIrqGic_Disable(cIrqTimer1Int3);

            HalTimer_DisableInterrupt(0, 0, cTimerId1);
            HalTimer_ClearInterruptStatus(0, 0, cTimerId1);
            HalTimer_DisableInterrupt(0, 0, cTimerId2);
            HalTimer_ClearInterruptStatus(0, 0, cTimerId2);
            HalTimer_DisableInterrupt(0, 0, cTimerId3);
            HalTimer_ClearInterruptStatus(0, 0, cTimerId3);
            HalTimer_DisableInterrupt(0, 0, cTimerId4);
            HalTimer_ClearInterruptStatus(0, 0, cTimerId4);

        #if _CLUSTER_ == 0
            FirmwareImage_SecondBootFromNor(bootMode);
        #endif
        }
        break;
        default:
            ASSERT(0);
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    @ brief FW Reboot
**/
//-----------------------------------------------------------------------------
void HostProtocol_Reboot(IpcAdminCmdEntry_t* pAdminCmd)
{

    if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_FREE])
    {
        HostMisc_t *pMiscCMD = (HostMisc_t *)HostCmd_PopHead(HCMD_POOL_MISC_FREE);
        MEM_CLR((void *)&pMiscCMD->dw[0], sizeof(HostMisc_t) - sizeof(DlinkEntry_t));

        pMiscCMD->opCode = cMiscOpReBootFw;
        pMiscCMD->error  = cEcNoError;
        pMiscCMD->qid    = pAdminCmd->hostCmdId;
        pMiscCMD->rbFw.all32 = 0;
        pMiscCMD->rbFw.rebootMode = pAdminCmd->internal.rebootMode;
        pMiscCMD->rbFw.bootState = pAdminCmd->internal.bootState;
        pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
        HostCmd_PushHead(HCMD_POOL_MISC_WAIT_PROC, (HostCmd_t *)pMiscCMD);
        return;
    }
    else
    {
        Debug_Log(cLogFwImage, cLogError, ("[HMOD] Err Misc Msg Null\n"));
        ASSERT(0);
    }

    // if (pAdminCmd->internal.rebootMode == REBOOT_MODE_NORMAL)
    // {
    //     rPcieAssistX4.pcieX4AssistCiiRegisterAddress0[0].all=0; // for CA1, disable cii#0 VfPcieMsixCap
    //     rPcieAssistX4.pcieX4AssistCiiRegisterAddress0[1].all=0; // for CA1, disable cii#1 Bar0
    //     HostBootFromNewFW(cInitBootFwUpdated, pAdminCmd->internal.bootState);
    // }
    // else if (pAdminCmd->internal.rebootMode == REBOOT_MODE_SAFE)
    // {
    //     // Step 1. Halt All CPU Except C0C0

    //     rPmu.cpuWakeupCfg2.b.CLUSTER0_NCOREHALT = 1;
    //     rPmu.cpuWakeupCfg2.b.CLUSTER1_NCOREHALT = 0;
    //     rPmu.cpuWakeupCfg2.b.CM7_COREWAIT       = 3;

    //     // Step 2. Wait for all TX FIFO empty
    //     HalCpu_DelayUsec(100000);

    //     // Step 3. Set Safe Mode
    //     HalPmu_ConfigRomSafeMode(ENABLE);

    //     // Step 4. Warm Reset CPU with 0x1D1E
    //     HalCpu_Reboot();
    // }
}

//-----------------------------------------------------------------------------
/**
    @ brief abort Cmd
**/
//-----------------------------------------------------------------------------
void AbortIoCmd(IpcAdminCmdEntry_t* pAdminCmd)
{
    Error_t       error = cEcNoError;
    IpcAdminStatusEntry_t adminStsEntry = {0};

    adminStsEntry.hostCmdId = pAdminCmd->hostCmdId;
    adminStsEntry.pCallBack = pAdminCmd->pCallBack;


    adminStsEntry.param0 = 1; // command was not aborted
    HostProtocol_SendIpccMsg(cHpAd_SqAdminStatus, (IpcAdminStatusEntry_t *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
}

//-----------------------------------------------------------------------------
/**
    @ brief Directive Sync.
**/
//-----------------------------------------------------------------------------
void DirectiveSync(IpcAdminCmdEntry_t* pAdminCmd)
{
    #if CO_SUPPORT_STREAM_DIRECTIVE
    NvmeDirectiveMgr_t *pSysinfoDirectiveMgr = (NvmeDirectiveMgr_t *)(&SYSINFO->d.Directive);

    MEM_COPY(&gDirectiveMgr, &smDirectiveMgr, sizeof(NvmeDirectiveMgr_t));
    #endif

    IpcAdminStatusEntry_t adminStsEntry = {0};

    adminStsEntry.hostCmdId = pAdminCmd->hostCmdId;
    adminStsEntry.pCallBack = pAdminCmd->pCallBack;
    #if ADMIN_RECOVERY_ENABLE
    adminStsEntry.param0    = pAdminCmd->internal.msg[0];
    #endif

    HostProtocol_SendIpccMsg(cHpAd_SqAdminStatus, (IpcAdminStatusEntry_t *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));

    Debug_Log(cLogHost, cLogInfo, ("[Mode] Admin/RW/RO mode:%d|%d\n", smSrsVucInfo.operationMode, pAdminCmd->internal.msg[0]));

    if ((pAdminCmd->internal.msg[0] == cInitBootRecovery) || (smBadBlkInj == TRUE))
    {
        #if CO_SUPPORT_STREAM_DIRECTIVE
        MEM_COPY(&SYSINFO->d.Directive, &gDirectiveMgr, sizeof(NvmeDirectiveMgr_t));
        #endif
        SYSINFO->d.FtlData.d.PorQbtTag  = SI_TAG_RECOVERY;
        SYSINFO->d.FtlData.d.SporPbtTag = SI_TAG_RECOVERY;
        SYSINFO->d.Header.d.SubHeader[cSiAreaPuMgr].d.dwValidTag = 0;
        SYSINFO->d.Header.d.SubHeader[cSiAreaRuNodeList].d.dwValidTag = 0;

        Debug_Log(cLogHost, cLogInfo, ("[HOST] KSI Success\n"));

        #if (DEBUGDUMP_ENABLE == TRUE)
        // Exit Admin mode
        DebugDump_Recovery(TRUE);

        // Clear Debug Dump Information
        DebugDump_InfoClear();
        #endif

        smDebugFeature.bootFinishBitMap = 0;

        HostProtocol_PauseAllIoSq(true);
        Mrvl_WaitUntil(HostProtocol_IsAllIoDone(), 10*1000000, NULL);

        if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_FREE])
        {
            HostMisc_t *pMiscCMD = (HostMisc_t *)HostCmd_PopHead(HCMD_POOL_MISC_FREE);
            MEM_CLR((void *)&pMiscCMD->dw[0], sizeof(uint32_t) * 6);

            pMiscCMD->opCode           = cMiscOpReBootFw;
            pMiscCMD->error            = cEcNoError;
            pMiscCMD->qid              = pAdminCmd->hostCmdId;
            pMiscCMD->rbFw.all32       = 0;
            pMiscCMD->rbFw.rebootMode  = REBOOT_MODE_NORMAL;
            pMiscCMD->rbFw.bootState   = BOOT_FW_STATE_NOW;
            pMiscCMD->rbFw.isRecovery  = 1;
            pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
            HostCmd_PushHead(HCMD_POOL_MISC_WAIT_PROC, (HostCmd_t *)pMiscCMD);
            return;
        }
        else
        {
            Debug_Log(cLogFwImage, cLogError, ("[HMOD] Err Misc Msg Null\n"));
            ASSERT(0);
        }
        return;
    }
}

static void NamespaceManagement(IpcAdminCmdEntry_t* pIpcAdminCmdEntry)
{
    uint32_t opc = pIpcAdminCmdEntry->internal.reqOpc;
    MEM_COPY(&gNvmeNsInfo[0], (NvmeNamespaceInfoReg_t *)&rNvmeController.namespaceInfo[0], sizeof(NvmeNamespaceInfoReg_t) * SUP_NUM_OF_NAMESPACES);

    switch (opc)
    {
        case cNsMgrOpcSetNsInfo:
            //update ns info from admin
            UpdateNsInfo(pIpcAdminCmdEntry);
            break;
        case cNsMgrOpcNsDchAbortIo:
            //TODO:Abort the IO Cmds When the specified FUNC detached from the specified NS and the NS is running the IO Cmds
            NsDetachAbortIoCmds(pIpcAdminCmdEntry);
            Debug_Log(cLogHost, cLogWarning, ("Abort IO Cmds IPC request, opc=%X\n", opc));
            break;
        #if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
        case cNsMgrOpcSetNsWriteProtect:
            UpdateNsAttr(pIpcAdminCmdEntry);
            break;
        case cNsMgrOpcClrNsInfo:
            NvmeCmd_InitNsInfo();
            break;
        #endif
        default:
            Debug_Log(cLogHost, cLogWarning, ("Invalid request, opc=%X\n", opc));
            break;
    }
}

static void HostProtocolUpdateFormatInfo(IpcAdminCmdEntry_t* pIpcAdminCmdEntry)
{
    uint32_t opc = pIpcAdminCmdEntry->internal.reqOpc;

    MEM_COPY(&gNvmeNsInfo[0], (NvmeNamespaceInfoReg_t *)&rNvmeController.namespaceInfo[0], sizeof(NvmeNamespaceInfoReg_t) * SUP_NUM_OF_NAMESPACES);

    switch (opc)
    {
        case cFormatProgress:
            NvmeSetFmtBmp(pIpcAdminCmdEntry);

            if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_FREE])
            {
                HostMisc_t* pMiscCMD = (HostMisc_t*)HostCmd_PopHead(HCMD_POOL_MISC_FREE);
                MEM_CLR((void*)&pMiscCMD->dw[0], sizeof(uint32_t) * 6);

                pMiscCMD->opCode    = cMiscOpWaitIpccAdmin;  //dw0
                pMiscCMD->wIpcc.pCallBack  = (uint32_t)pIpcAdminCmdEntry->pCallBack;  //dw1
                pMiscCMD->wIpcc.param[0]   = pIpcAdminCmdEntry->hostCmdId;  //dw2
                pMiscCMD->wIpcc.param[1]   = pIpcAdminCmdEntry->isMiCmd;    //dw3
                HostCmd_PushHead(HCMD_POOL_MISC_WAIT_PROC, (HostCmd_t*)pMiscCMD);
                Debug_Log(cLogHost, cLogInfo, ("[Fmt] \n"));

                return;
            }
            else
            {
                Debug_Log(cLogHost, cLogError, ("[Fmt] assert\n"));
                ASSERT(0);
            }

         case cFormatUpdateInfo:
            //update ns format info from admin
            NvmeUpdateNsFormat(pIpcAdminCmdEntry);
            break;
         case cFormatClrFmtInProgress:
            NvmeClrFmtBmp(pIpcAdminCmdEntry);
            break;
         default:
            Debug_Log(cLogHost, cLogWarning, ("Invalid Format related request, opc=%X\n", opc));
            break;
    }
}

void  HostProtocol_TrimTransferDone(uint16_t waAdminIdx)
{
    waAdminIdx = 0;
    #if (DEBUG_DSM_TIMING == ENABLE)
        Debug_Log(cLogCommon, cLogDebug, ("[TRIM] CmdId:%x\n", waAdminIdx));
    #endif

    if(rNvmeHwAdmCmd[waAdminIdx].AB == 1)
    {
        rNvmeHwAdmCmd[waAdminIdx].AB = 0;
    }

    HalNvme_DatmReleaseAdminCommand(waAdminIdx);   // CLEAR
    HalNvme_DatmClrAdminCommandCiabm(waAdminIdx);
}

void HostProtocol_TransferWholeData(HostCmd_t* pHostCmd, void* pBuffer, uint32_t xferCount, AutoFreeBuffer_t autoFreeBuffer, HcmdHandler_t handlerFptr)
{
    NvmeSsd_t* pssdTbl = smSSDTable.pHostSsd;//(NvmeSsd_t*)((((uint32_t)smSSDTable.pHostSsd) & 0x0FFFFFFF) | 0xD0000000); //gAdminCmdResMgr.ssdTbl;
    pHostCmd->attr.b.overlapped     = true;
    pHostCmd->attr.b.autoFreeBuffer = autoFreeBuffer;
    pHostCmd->bufferStartAddr       = (uint32_t)pBuffer;
    uint16_t waAdminIdx = 0;
    uint32_t centralCtrlModuleIntr;

    //SetHcmdHandler(pHostCmd, handlerFptr);

    XferRequest_t xferRequest = { .attr = (XferAttr_t) { .b = { .cmdId     = NVME_GET_HOST_COMMAND_INDEX(pHostCmd->cmdId),
                                                                .fid       = NVME_GET_FUNCTION_INDEX(pHostCmd->cmdId),
                                                                .direction = (pHostCmd->attr.b.xferDir == cXferH2d),
                                                                .mode      = pHostCmd->attr.b.xferMode,
                                                                .flowCtrl  = cXferFwll,
                                                                .sizeMode  = cNvmeAdminDwordSizeMode} },
                                  .xferDoneParam  = (uint32_t)pHostCmd,
                                  .xferCount      = xferCount};

    xferRequest.bufDesc.bufferAddress = (uint32_t)HalCpu_GetAxiAddr((uint32_t)pBuffer);
    //xferRequest.bufDesc.ssdIndex = (uint16_t)(NVME_GET_HOST_COMMAND_INDEX(pHostCmd->cmdId) + cNumberOfSsd - NUMBER_OF_HW_ADMIN_CMD);  //SDK
    xferRequest.bufDesc.ssdIndex      = (uint16_t)SSD_IF_START;

    pssdTbl[xferRequest.bufDesc.ssdIndex].startAddress  = DATM_ADDRESS_FW2HW(xferRequest.bufDesc.bufferAddress);
    pssdTbl[xferRequest.bufDesc.ssdIndex].endAddress    = pssdTbl[xferRequest.bufDesc.ssdIndex].startAddress + (CACHE_IF_SIZE >> 2) - 1;

    waAdminIdx = HalNvme_TransferTrimData(&xferRequest);

    if(pHostCmd->attr.b.xferEoC == cXferEocInvalid)//(pHostCmd->cmdId == ADMIN_MAX_CMD_CNT - 1)
    {
        do
        {
            #if (DEBUG_DSM_TIMING == ENABLE)
                //Debug_Log(cLogCommon, cLogAllLevels, ("[TRIM] Stuck in while loop 0\n"));
            #endif

            centralCtrlModuleIntr = HalNvme_CentralControlGetInterruptStatus();
            if (centralCtrlModuleIntr != 0)
            {
                if(centralCtrlModuleIntr & (cNvmeIntrAdminXferDone | cNvmeIntrCsrmDtdFifo))
                {
                    #if (DEBUG_DSM_TIMING == ENABLE)
                        Debug_Log(cLogCommon, cLogDebug, ("[TRIM] Stuck in while loop 1\n"));
                    #endif
                    HalNvme_CentralControlClearInterrupt(cNvmeIntrAdminXferDone);
                    //NvmeCmd_ProcessCommandTransferDone();
                    HostProtocol_TrimTransferDone(waAdminIdx);
                    pHostCmd->attr.b.xferEoC      = cXferEocManual;      // Change back to manual EoC
                    break;
                }
            }
        }while(TRUE);

    }
}

//-----------------------------------------------------------------------------
/**
    @brief Update Host telemetry Information
**/
//-----------------------------------------------------------------------------
static void HostTelemetryInfo(IpcAdminCmdEntry_t* pIpcAdminCmdEntry)
{
    uint32_t result;

    Host_SmartAttrOperation();

    // IpcAdminStatusEntry_t IpcAdminMsg = {0};
    // if (HalIpcc_PeekProducerQueueEntry(gPpIpccSqMgr[cHpAd_SqAdminStatus], sizeof(IpcAdminStatusEntry_t)) == TRUE)
    // {
    //     IpcAdminMsg.tel_Bitmap = Host_Bitmap;
    //     IpcAdminMsg.hostCmdId  = pIpcAdminCmdEntry->hostCmdId;
    //     IpcAdminMsg.pCallBack  = pIpcAdminCmdEntry->pCallBack;

    //     result = HostProtocol_SendIpccMsg(cHpAd_SqAdminStatus, (IpcAdminStatusEntry_t *)&IpcAdminMsg, sizeof(IpcAdminStatusEntry_t));

    //     if(result != cEcNoError)
    //     {
    //         ASSERT(0);
    //     }
    // }

    uint32_t sqId = cHpAd_SqAdminStatus;
    if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_FREE])
    {
        HostMisc_t *pMiscCMD = (HostMisc_t *)HostCmd_PopHead(HCMD_POOL_MISC_FREE);
        MEM_CLR((void *)&pMiscCMD->dw[0], sizeof(HostMisc_t) - sizeof(DlinkEntry_t));

        pMiscCMD->opCode = cMiscOpWaitIpccAdmin;
        pMiscCMD->error = cEcNoError;
        pMiscCMD->qid = (U8)(sqId);
        pMiscCMD->fid = (U8)(sqId >> 8);
        pMiscCMD->wIpcc.hostCmdId = pIpcAdminCmdEntry->hostCmdId;
        pMiscCMD->wIpcc.isMiCmd   = pIpcAdminCmdEntry->isMiCmd;
        pMiscCMD->wIpcc.pCallBack = (uint32_t)pIpcAdminCmdEntry->pCallBack;
        pMiscCMD->wIpcc.param[0] = Host_Bitmap;
        pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
        HostCmd_PushHead(HCMD_POOL_MISC_WAIT_PROC, (HostCmd_t *)pMiscCMD);
        return;
    }
    else
    {
        Debug_Log(cLogFwImage, cLogError, ("[HMOD] Err Misc Msg Null\n"));
        ASSERT(0);
    }
}

#if CO_SUPPORT_LOGPAGE_SMART
//-----------------------------------------------------------------------------
/**
    @brief Update Host Smart Information
**/
//-----------------------------------------------------------------------------
void Host_SmartAttrOperation(void)
{
    uint64_t SmartdataUnitRead  = 0;
    uint64_t SmartdataUnitWrite = 0;
    uint64_t totalDataUnitRead  = 0;
    uint64_t totalDataUnitWrite = 0;
    uint8_t  lbafID             = 0;
    uint8_t  shift              = 0;
    uint32_t lbaSize            = 0;
    uint64_t sum                = 0;

    // Caluate all data unit IO (512 bytes unit)
    for (lbafID = 0; lbafID < cMaxNumberOfDeviceDataFormats; lbafID++)
    {
        shift = 0;
        if (DeviceDataFormat_GetLbaDataSize(lbafID) == 4096)
        {
            shift = 3;
        }

        SmartdataUnitRead  += (gNvmeRWlog.dataUnitsRead[lbafID]    << shift);
        SmartdataUnitWrite += (gNvmeRWlog.dataUnitsWritten[lbafID] << shift);
    }

    // For Smart Add
    #if (CO_SUPPORT_SMART_ADD)
    gHostReadCnt   += SmartdataUnitRead;
    gHostWriteCnt  += SmartdataUnitWrite;
    #endif

    SmartdataUnitRead  += SYSINFO->d.LogInfo.d.LogSmart.remainDataUnitRd;
    SmartdataUnitWrite += SYSINFO->d.LogInfo.d.LogSmart.remainDataUnitWr;

    totalDataUnitRead  = SmartdataUnitRead;
    totalDataUnitWrite = SmartdataUnitWrite;

    // Reference NVMe spec: 1 -> data units read/write is from 1 to 1000
    // Read
    if ((Admin_Dram_gNvmeRWlog->dataUnitsRead[0] == 0) && (Admin_Dram_gNvmeRWlog->dataUnitsRead[1] == 0))
    {
        if (SmartdataUnitRead > 0)
        {
            Admin_Dram_gNvmeRWlog->dataUnitsRead[0] = 1;

            if (((SmartdataUnitRead % 1000) == 0) && (SmartdataUnitRead != 0))
            {
                SmartdataUnitRead--;
            }
        }
    }

    // Write
    if ((Admin_Dram_gNvmeRWlog->dataUnitsWritten[0] == 0) && (Admin_Dram_gNvmeRWlog->dataUnitsWritten[1] == 0))
    {
        if (SmartdataUnitWrite > 0)
        {
            Admin_Dram_gNvmeRWlog->dataUnitsWritten[0] = 1;

            if (((SmartdataUnitWrite % 1000) == 0) && (SmartdataUnitWrite != 0))
            {
                SmartdataUnitWrite--;
            }
        }
    }

    SmartdataUnitRead  = SmartdataUnitRead  / 1000;
    SmartdataUnitWrite = SmartdataUnitWrite / 1000;

    if (Admin_Dram_gNvmeRWlog != NULL)
    {
        // Read
        if (Admin_Dram_gNvmeRWlog->hostReadCommands[0] + gNvmeRWlog.hostReadCommands < Admin_Dram_gNvmeRWlog->hostReadCommands[0])
        {
            if (Admin_Dram_gNvmeRWlog->hostReadCommands[1] + 1 > Admin_Dram_gNvmeRWlog->hostReadCommands[1])
            {
                // Avoid overflow effect next dram memory
                sum = Admin_Dram_gNvmeRWlog->hostReadCommands[0] + gNvmeRWlog.hostReadCommands;

                Admin_Dram_gNvmeRWlog->hostReadCommands[1] += 1;
                Admin_Dram_gNvmeRWlog->hostReadCommands[0]  = sum;
            }
        }
        else
        {
            Admin_Dram_gNvmeRWlog->hostReadCommands[0] += gNvmeRWlog.hostReadCommands;
        }

        if (Admin_Dram_gNvmeRWlog->dataUnitsRead[0] + SmartdataUnitRead < Admin_Dram_gNvmeRWlog->dataUnitsRead[0])
        {
            if (Admin_Dram_gNvmeRWlog->dataUnitsRead[1] + 1 > Admin_Dram_gNvmeRWlog->dataUnitsRead[1])
            {
                // Avoid overflow effect next dram memory
                sum = Admin_Dram_gNvmeRWlog->dataUnitsRead[0] + SmartdataUnitRead;

                Admin_Dram_gNvmeRWlog->dataUnitsRead[1] += 1;
                Admin_Dram_gNvmeRWlog->dataUnitsRead[0]  = sum;
            }
        }
        else
        {
            Admin_Dram_gNvmeRWlog->dataUnitsRead[0] += SmartdataUnitRead;
        }

        // Write
        if (Admin_Dram_gNvmeRWlog->hostWriteCommands[0] + gNvmeRWlog.hostWriteCommands < Admin_Dram_gNvmeRWlog->hostWriteCommands[0])
        {
            if (Admin_Dram_gNvmeRWlog->hostWriteCommands[1] + 1 > Admin_Dram_gNvmeRWlog->hostWriteCommands[1])
            {
                // Avoid overflow effect next dram memory
                sum = Admin_Dram_gNvmeRWlog->hostWriteCommands[0] + gNvmeRWlog.hostWriteCommands;

                Admin_Dram_gNvmeRWlog->hostWriteCommands[1] += 1;
                Admin_Dram_gNvmeRWlog->hostWriteCommands[0]  = sum;
            }
        }
        else
        {
            Admin_Dram_gNvmeRWlog->hostWriteCommands[0] += gNvmeRWlog.hostWriteCommands;
        }

        if (Admin_Dram_gNvmeRWlog->dataUnitsWritten[0] + SmartdataUnitWrite < Admin_Dram_gNvmeRWlog->dataUnitsWritten[0])
        {
            if(Admin_Dram_gNvmeRWlog->dataUnitsWritten[1] + 1 > Admin_Dram_gNvmeRWlog->dataUnitsWritten[1])
            {
                // Avoid overflow effect next dram memory
                sum = Admin_Dram_gNvmeRWlog->dataUnitsWritten[0] + SmartdataUnitWrite;

                Admin_Dram_gNvmeRWlog->dataUnitsWritten[1] += 1;
                Admin_Dram_gNvmeRWlog->dataUnitsWritten[0] += sum;
            }
        }
        else
        {
            Admin_Dram_gNvmeRWlog->dataUnitsWritten[0] += SmartdataUnitWrite;
        }

        SYSINFO->d.LogInfo.d.LogSmart.remainDataUnitRd = totalDataUnitRead  % 1000;
        SYSINFO->d.LogInfo.d.LogSmart.remainDataUnitWr = totalDataUnitWrite % 1000;

        for(lbafID = 0; lbafID < cMaxNumberOfDeviceDataFormats; lbafID++)
        {
            gNvmeRWlog.dataUnitsRead[lbafID]    = 0;
            gNvmeRWlog.dataUnitsWritten[lbafID] = 0;
        }

        gNvmeRWlog.hostWriteCommands = 0;
        gNvmeRWlog.hostReadCommands  = 0;
    }
    else
    {
        Debug_Log(cLogCommon, cLogError, (" [SMART] Admin_Dram_gNvmeRWlog = NULL\n"));
    }
}
//-----------------------------------------------------------------------------
/**
    Process Host SmartOp Command
**/
//-----------------------------------------------------------------------------
static void HostMsg_HostSmartOp(MsgSmart_t* pSmartCmd)
{
    MsgSmart2Admin IpcAdminMsg = {0};
    Error_t result             = cEcNoError;

    switch(pSmartCmd->smart_option)
    {
        case SMART_INIT_ADDR:
        {
            Admin_Dram_gNvmeRWlog = (NvmeRWLog_t* )(pSmartCmd->log_address1);
            break;
        }
        #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        case SMART_SNAPSHOT:
        #endif
        case SMART_GETLOGE:
        case SMART_CLEAR:
        case SMART_BACKUP:
        {
            Debug_Log(cLogCommon, cLogInfo, (" [SMART] Smart option = %d\n", pSmartCmd->smart_option));

            Host_SmartAttrOperation();

            if (HalIpcc_PeekProducerQueueEntry(gPpIpccSqMgr[cHpAd_SqAdminStatus], sizeof(IpcAdminStatusEntry_t)) == TRUE)
            {
                IpcAdminMsg.opcode       = cAdminOpcSmart;
                IpcAdminMsg.smart_option = pSmartCmd->smart_option;
                IpcAdminMsg.RAE          = pSmartCmd->RAE;
                IpcAdminMsg.smart_Bitmap = Host_Main_CtrlBitmap;
                IpcAdminMsg.pCallBack    = pSmartCmd->pCallBack;

                result = HostProtocol_SendIpccMsg(cHpAd_SqAdminStatus, (IpcAdminStatusEntry_t *)&IpcAdminMsg, sizeof(MsgSmart2Admin));
                if(result != cEcNoError)
                {
                    ASSERT(0);
                }
            }
            break;
        }
        case SMART_SHUTDOWN:
        {
            Host_SmartAttrOperation();

            SYSINFO->d.LogInfo.d.LogSmart.overHeatWarnTime = overHeatWarnTime;
            SYSINFO->d.LogInfo.d.LogSmart.overHeatCritTime = overHeatCritTime;
            SYSINFO->d.LogInfo.d.LogSmart.pwrOnHrs[0]      = pwrOnHrs[0];
            SYSINFO->d.LogInfo.d.LogSmart.pwrOnHrs[1]      = pwrOnHrs[1];
            SYSINFO->d.LogInfo.d.LogSmart.ctrlBusyTime[0]  = ctrlBusyTime[0];
            SYSINFO->d.LogInfo.d.LogSmart.ctrlBusyTime[1]  = ctrlBusyTime[1];

            SYSINFO->d.LogInfo.d.LogSmart.dataUniRd[0] = Admin_Dram_gNvmeRWlog->dataUnitsRead[0];
            SYSINFO->d.LogInfo.d.LogSmart.dataUniRd[1] = Admin_Dram_gNvmeRWlog->dataUnitsRead[1];
            SYSINFO->d.LogInfo.d.LogSmart.dataUniWr[0] = Admin_Dram_gNvmeRWlog->dataUnitsWritten[0];
            SYSINFO->d.LogInfo.d.LogSmart.dataUniWr[1] = Admin_Dram_gNvmeRWlog->dataUnitsWritten[1];
            SYSINFO->d.LogInfo.d.LogSmart.hostRdCmd[0] = Admin_Dram_gNvmeRWlog->hostReadCommands[0];
            SYSINFO->d.LogInfo.d.LogSmart.hostRdCmd[1] = Admin_Dram_gNvmeRWlog->hostReadCommands[1];
            SYSINFO->d.LogInfo.d.LogSmart.hostWrCmd[0] = Admin_Dram_gNvmeRWlog->hostWriteCommands[0];
            SYSINFO->d.LogInfo.d.LogSmart.hostWrCmd[1] = Admin_Dram_gNvmeRWlog->hostWriteCommands[1];

            #if (CO_SUPPORT_SMART_ADD)
            SYSINFO->d.LogInfo.d.LogSmartAdd.hostReads_raw        = (gHostReadCnt & SMART_ADD_MASK);
            SYSINFO->d.LogInfo.d.LogSmartAdd.hostBytesWritten_raw = (gHostWriteCnt & SMART_ADD_MASK);
            // SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryFailCnt  = (graidRecoveryFailCnt & SMART_ADD_MASK);
            SYSINFO->d.LogInfo.d.LogSmartAdd.uncerrSectorCnt      = (guncerrSectorCnt & SMART_ADD_MASK);

            uint64_t appTagFailCnt = 0, guardFailCnt = 0, reftagFailCnt = 0;
            for (uint8_t nsId = 0; nsId < SUP_NUM_OF_NAMESPACES; nsId++)
            {
                appTagFailCnt += gNvmeTeleIOlog.IOStat[nsId].piApptagFail;
                guardFailCnt  += gNvmeTeleIOlog.IOStat[nsId].piGuardFail;
                reftagFailCnt += gNvmeTeleIOlog.IOStat[nsId].piReftagFail;
            }
            SYSINFO->d.LogInfo.d.LogSmartAdd.piAppTagFail = (uint16_t)(appTagFailCnt);
            SYSINFO->d.LogInfo.d.LogSmartAdd.piGuardFail  = (uint16_t)(guardFailCnt );
            SYSINFO->d.LogInfo.d.LogSmartAdd.piReftagFail = (uint16_t)(reftagFailCnt);
            #endif

            TeleInfo_Backup();

            break;
        }
        default:
            Debug_Log(cLogCommon, cLogError, (" [SMART] No option|%d\n", pSmartCmd->smart_option));
            break;
    }

}
#endif
#if (CO_SUPPORT_SMART_ADD)
static void HostMsg_HostSmartAddOp(MsgSmart_t* pSmartCmd)
{
    MsgSmart2Admin IpcAdminMsg = {0};
    Error_t result             = cEcNoError;
    uint64_t nlbWrites         = 0;
    uint64_t appTagFailCnt     = 0;
    uint64_t guardFailCnt      = 0;
    uint64_t reftagFailCnt     = 0;
    uint64_t wrCnt             = 0;
    uint64_t rdCnt             = 0;
    uint8_t shift              = 0;

    Debug_Log(cLogCommon, cLogInfo, (" [SMART] HOST SMART-ADD smart_option = %d\n", pSmartCmd->smart_option));

    if (HalIpcc_PeekProducerQueueEntry(gPpIpccSqMgr[cHpAd_SqAdminStatus], sizeof(IpcAdminStatusEntry_t)) == TRUE)
    {
        // Caluate all data unit IO (512 bytes unit)
        for (uint8_t lbafId = 0; lbafId < cMaxNumberOfDeviceDataFormats; lbafId++)
        {
            shift = 0;
            if (DeviceDataFormat_GetLbaDataSize(lbafId) == 4096)
            {
                shift = 3;
            }

            rdCnt += (gNvmeRWlog.dataUnitsRead[lbafId]    << shift);
            wrCnt += (gNvmeRWlog.dataUnitsWritten[lbafId] << shift);
        }

        rdCnt    += gHostReadCnt;
        wrCnt    += gHostWriteCnt;

        for (uint8_t nsId = 0; nsId < NVME_NUM_OF_NAMESPACES; nsId++)
        {
            appTagFailCnt += gNvmeTeleIOlog.IOStat[nsId].piApptagFail;
            guardFailCnt  += gNvmeTeleIOlog.IOStat[nsId].piGuardFail;
            reftagFailCnt += gNvmeTeleIOlog.IOStat[nsId].piReftagFail;
        }

        SYSINFO->d.LogInfo.d.LogSmartAdd.hostReads_raw              = (rdCnt & SMART_ADD_MASK);
        SYSINFO->d.LogInfo.d.LogSmartAdd.hostBytesWritten_raw       = (wrCnt & SMART_ADD_MASK);
        SYSINFO->d.LogInfo.d.LogSmartAdd.uncerrSectorCnt            = (guncerrSectorCnt & SMART_ADD_MASK);
        // SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryFailCnt        = (graidRecoveryFailCnt & SMART_ADD_MASK);
        SYSINFO->d.LogInfo.d.LogSmartAdd.piAppTagFail               = (uint16_t)(appTagFailCnt);
        SYSINFO->d.LogInfo.d.LogSmartAdd.piGuardFail                = (uint16_t)(guardFailCnt );
        SYSINFO->d.LogInfo.d.LogSmartAdd.piReftagFail               = (uint16_t)(reftagFailCnt);
        SYSINFO->d.LogInfo.d.LogSmartAdd.e2eErrorDetectionCount_raw = ((appTagFailCnt + guardFailCnt + reftagFailCnt) & (SMART_ADD_MASK));

        IpcAdminMsg.opcode       = cAdminOpcSmart;
        IpcAdminMsg.smart_option = pSmartCmd->smart_option;
        IpcAdminMsg.RAE          = pSmartCmd->RAE;
        IpcAdminMsg.smart_Bitmap = CPU_FUNC_HOST_MAIN;
        IpcAdminMsg.pCallBack    = pSmartCmd->pCallBack;

        result = HostProtocol_SendIpccMsg(cHpAd_SqAdminStatus, (IpcAdminStatusEntry_t *)&IpcAdminMsg, sizeof(MsgSmart2Admin));
        if(result != cEcNoError)
        {
            ASSERT(0);
        }
    }

}
#endif
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
static void HostMsg_HostLatencyMon(MsgLatencyMon2Host* pLatencyMonCmd)
{
    uint32_t    result;
    IpcHostOPCLatencyMon_MSG* IpcLatMonMsg;
    //Debug_Log(cLogCommon, cLogInfo, (" [debug] Process Host LatencyMon pLatencyMonCmd->LatencyMonOption:%d\n",pLatencyMonCmd->LatencyMonOption));
    switch(pLatencyMonCmd->LatencyMonOption){
        case LATENCYMON_SETFEATURE_SET:
            HostLatencyMonitor.ActiveLatencyMinimumWindow = pLatencyMonCmd->ActiveLatencyMinimumWindow;
            HostLatencyMonitor.ActiveLatencyConfig                              = pLatencyMonCmd->ActiveLatencyConfig;
            HostLatencyMonitor.DebugLogTriggerEnable                            = pLatencyMonCmd->DebugLogTriggerEnable;
            HostLatencyMonitor.ActiveThresholdA                                 = pLatencyMonCmd->ActiveThresholdA;
            HostLatencyMonitor.ActiveThresholdB                                 = pLatencyMonCmd->ActiveThresholdB;
            HostLatencyMonitor.ActiveThresholdC                                 = pLatencyMonCmd->ActiveThresholdC;
            HostLatencyMonitor.ActiveThresholdD                                 = pLatencyMonCmd->ActiveThresholdD;
            HostLatencyMonitor.LatencyMonitorStatus.LatencyMonitorFeatureEnable = pLatencyMonCmd->LatencyMonitorFeatureEnable;

            MEM_CLR(&HostLatencyMonitorLog, 114); //114 bytes is Active data size
            memset(HostLatencyMonitorLog.ActiveBucketStamp,U8_MAX,sizeof(uint64_t)*8);

            MEM_CLR(&HostLatencyMonitorFlushLog, 58); //58 bytes is Active data (Flush) size
            memset(HostLatencyMonitorFlushLog.ActiveBucketStamp,U8_MAX,sizeof(uint64_t)*4);
            //Debug_Log(cLogCommon, cLogInfo, (" [debug] Process Host LatencyMon Ipcc Set Feature Set\n"));
            break;
        case LATENCYMON_SETFEATURE_CLEARDEBUGLOG:
            //Debug_Log(cLogCommon, cLogInfo, (" [debug] Process Host LatencyMon Ipcc Set Feature Clear Debug Log\n"));
            MEM_CLR(&(HostLatencyMonitorLog.DebugLogMeasuredLatency), 13); //13 bytes is DebugLog Data size
            HostLatencyMonitorLog.DebugLogLatencyStamp = U64_MAX;
            HostLatencyMonitorFlushLog.DebugLogLatencyStamp = U64_MAX;
            break;
        case LATENCYMON_SETFEATURE_SETANDCLEARDEBUGLOG:
            HostLatencyMonitor.ActiveLatencyMinimumWindow                       = pLatencyMonCmd->ActiveLatencyMinimumWindow;
            HostLatencyMonitor.ActiveLatencyConfig                              = pLatencyMonCmd->ActiveLatencyConfig;
            HostLatencyMonitor.DebugLogTriggerEnable                            = pLatencyMonCmd->DebugLogTriggerEnable;
            HostLatencyMonitor.ActiveThresholdA                                 = pLatencyMonCmd->ActiveThresholdA;
            HostLatencyMonitor.ActiveThresholdB                                 = pLatencyMonCmd->ActiveThresholdB;
            HostLatencyMonitor.ActiveThresholdC                                 = pLatencyMonCmd->ActiveThresholdC;
            HostLatencyMonitor.ActiveThresholdD                                 = pLatencyMonCmd->ActiveThresholdD;
            HostLatencyMonitor.LatencyMonitorStatus.LatencyMonitorFeatureEnable = pLatencyMonCmd->LatencyMonitorFeatureEnable;
            MEM_CLR(&HostLatencyMonitorLog, sizeof(HostOPCLatencyMon_LOG));
            memset(HostLatencyMonitorLog.ActiveBucketStamp,U8_MAX,sizeof(uint64_t)*8);
            HostLatencyMonitorLog.DebugLogLatencyStamp = U64_MAX;

            MEM_CLR(&HostLatencyMonitorFlushLog, sizeof(HostOPCLatencyMonFlush_LOG));
            memset(HostLatencyMonitorFlushLog.ActiveBucketStamp,U8_MAX,sizeof(uint64_t)*4);
            HostLatencyMonitorFlushLog.DebugLogLatencyStamp = U64_MAX;
            //Debug_Log(cLogCommon, cLogInfo, (" [debug] Process Host LatencyMon Ipcc Set Feature Set and Clear Debug Log\n"));
            break;
        case LATENCYMON_GETLOG:
            //Debug_Log(cLogCommon, cLogInfo, (" [debug] Process Host LatencyMon Ipcc Get Log\n"));
            if((IpcLatMonMsg = (IpcHostOPCLatencyMon_MSG*)HALIPCC_REQ_PQ_ENTRY(gPpIpccSqMgr[cHpAd_SqLatMonStatus], sizeof(IpcHostOPCLatencyMon_MSG))) != NULL)
            {
                MEM_COPY(IpcLatMonMsg->HostLatMonLog,&HostLatencyMonitorLog,sizeof(HostOPCLatencyMon_LOG));
                IpcLatMonMsg->LatMonOption = pLatencyMonCmd->LatencyMonOption;

                HALIPCC_UPDT_PQ_WR_PTR(gPpIpccSqMgr[cHpAd_SqLatMonStatus], sizeof(IpcHostOPCLatencyMon_MSG));
            }else
                ASSERT(0);
            break;
        case LATENCYMON_TIMEOUT:
        case LATENCYMON_IDLEPOWERTIMEOUT:
            //Debug_Log(cLogCommon, cLogInfo, (" [debug] Process Host LatencyMon Ipcc Timeout\n"));
            if((IpcLatMonMsg = (IpcHostOPCLatencyMon_MSG*)HALIPCC_REQ_PQ_ENTRY(gPpIpccSqMgr[cHpAd_SqLatMonStatus], sizeof(IpcHostOPCLatencyMon_MSG))) != NULL)
            {
                MEM_COPY(IpcLatMonMsg->HostLatMonLog,&HostLatencyMonitorLog,sizeof(HostOPCLatencyMon_LOG));
                MEM_CLR(&HostLatencyMonitorLog, sizeof(HostOPCLatencyMon_LOG));
                IpcLatMonMsg->LatMonOption = pLatencyMonCmd->LatencyMonOption;
                memset(HostLatencyMonitorLog.ActiveBucketStamp,U8_MAX,sizeof(uint64_t)*8);
                HostLatencyMonitorLog.DebugLogLatencyStamp = U64_MAX;
                HALIPCC_UPDT_PQ_WR_PTR(gPpIpccSqMgr[cHpAd_SqLatMonStatus], sizeof(IpcHostOPCLatencyMon_MSG));
            }else
                ASSERT(0);
            break;
        case LATENCYMONFLUSH_GETLOG:
            if((IpcLatMonMsg = (IpcHostOPCLatencyMon_MSG*)HALIPCC_REQ_PQ_ENTRY(gPpIpccSqMgr[cHpAd_SqLatMonStatus], sizeof(IpcHostOPCLatencyMon_MSG))) != NULL)
            {
                MEM_COPY(IpcLatMonMsg->HostLatMonLog,&HostLatencyMonitorFlushLog,sizeof(HostOPCLatencyMonFlush_LOG));
                IpcLatMonMsg->LatMonOption = pLatencyMonCmd->LatencyMonOption;

                HALIPCC_UPDT_PQ_WR_PTR(gPpIpccSqMgr[cHpAd_SqLatMonStatus], sizeof(IpcHostOPCLatencyMon_MSG));
            }else
                ASSERT(0);
            break;
        case LATENCYMONFLUSH_TIMEOUT:
        case LATENCYMONFLUSH_IDLEPOWERTIMEOUT:
            //Debug_Log(cLogCommon, cLogInfo, (" [debug] Process Host LatencyMon Ipcc Timeout\n"));
            if((IpcLatMonMsg = (IpcHostOPCLatencyMon_MSG*)HALIPCC_REQ_PQ_ENTRY(gPpIpccSqMgr[cHpAd_SqLatMonStatus], sizeof(IpcHostOPCLatencyMon_MSG))) != NULL)
            {
                MEM_COPY(IpcLatMonMsg->HostLatMonLog,&HostLatencyMonitorFlushLog,sizeof(HostOPCLatencyMonFlush_LOG));
                MEM_CLR(&HostLatencyMonitorFlushLog, sizeof(HostOPCLatencyMonFlush_LOG));
                IpcLatMonMsg->LatMonOption = pLatencyMonCmd->LatencyMonOption;
                memset(HostLatencyMonitorFlushLog.ActiveBucketStamp,U8_MAX,sizeof(uint64_t)*4);
                HostLatencyMonitorFlushLog.DebugLogLatencyStamp = U64_MAX;
                HALIPCC_UPDT_PQ_WR_PTR(gPpIpccSqMgr[cHpAd_SqLatMonStatus], sizeof(IpcHostOPCLatencyMon_MSG));
            }else
                ASSERT(0);
            break;
    }

}
#endif
//-----------------------------------------------------------------------------
/**
    @brief Update ns info from admin NS attachment

    @param[in]  pIpcAdminCmdEntry   pointer to ipc admin command entry

    @return     N/A
**/
//-----------------------------------------------------------------------------
void UpdateNsInfo(IpcAdminCmdEntry_t* pIpcAdminCmdEntry)
{
    //TODO : Reduce Msg data struct size
    //Sync Namespace Table from Admin
    NvmeCmd_UpdateNsInfo(pIpcAdminCmdEntry);
}

//-----------------------------------------------------------------------------
/**
    @brief Update ns info from admin set feature write protect

    @param[in]  pIpcAdminCmdEntry   pointer to ipc admin command entry

    @return     N/A
**/
//-----------------------------------------------------------------------------
void UpdateNsAttr(IpcAdminCmdEntry_t* pIpcAdminCmdEntry)
{
    NvmeCmd_UpdateNsAttr(pIpcAdminCmdEntry);
}

//-----------------------------------------------------------------------------
/**
    @brief Abort the IO Cmds refer to the specified NS and specified FUN

    @param[in]  pIpcAdminCmdEntry   pointer to ipc admin command entry

    @return     N/A
**/
//-----------------------------------------------------------------------------
void NsDetachAbortIoCmds(IpcAdminCmdEntry_t* pIpcAdminCmdEntry)
{
    uint32_t fid = pIpcAdminCmdEntry->internal.msg[0];
    uint32_t nsid = pIpcAdminCmdEntry->internal.msg[1];

    Debug_Log(cLogCommon, cLogDebug,("Detach FID(0x%X) from NS(0x%X) abort the IO Cmds.\n", nsid, fid));

    //1. TODO: abort the IO Cmds refer to the specified NS and the FUNC.

    //2. Don't update the NS LBAF, other FUNC may attach to this NS
}

//-----------------------------------------------------------------------------
/**
    @brief Clear all NS LBAFs when delete all NS from controller

    @param[in]  pIpcAdminCmdEntry   pointer to ipc admin command entry

    @return     N/A
**/
//-----------------------------------------------------------------------------
void ClrAllNsLbafs(void)
{
    Debug_Log(cLogCommon, cLogDebug,("Clear all NS LBAFs.\n"));
    //Clear the NS LBAF
    NvmeCmd_ClrNsLbaf();
}

//-----------------------------------------------------------------------------
/**
    @brief Host Protocol core share abort bitmap to Admin core

    @param[in]  pAdminCmd  Ipc Admin cmd context entry

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void PpShareAbortBitmapAddr(IpcAdminCmdEntry_t* pAdminCmd, HpIpcSqId_t sqId)
{
    // IpcAdminStatusEntry_t adminStsEntry;
    // MEM_CLR((void *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));

    // adminStsEntry.pCallBack = pAdminCmd->pCallBack;
    // adminStsEntry.clusterId = HalCpu_GetClusterId();
    // adminStsEntry.coreId = HalCpu_GetCoreId();
    // adminStsEntry.param0 = (uint32_t)HalCpu_GetAxiAddr((uint32_t)gHostProMgr.cmdAbortBitmap);

    Debug_Log(cLogNvme, cLogDebug,("Pp Abort bitmap Addr = %X\n", gHostProMgr.cmdAbortBitmap));

    // HostProtocol_SendIpccMsg(sqId, (IpcAdminStatusEntry_t *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));

    if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_FREE])
    {
        HostMisc_t *pMiscCMD = (HostMisc_t *)HostCmd_PopHead(HCMD_POOL_MISC_FREE);
        MEM_CLR((void *)&pMiscCMD->dw[0], sizeof(HostMisc_t) - sizeof(DlinkEntry_t));

        pMiscCMD->opCode = cMiscOpWaitIpccAdmin;
        pMiscCMD->error = cEcNoError;
        pMiscCMD->qid = (U8)(sqId);
        pMiscCMD->fid = (U8)(sqId >> 8);
        pMiscCMD->wIpcc.pCallBack = (uint32_t)pAdminCmd->pCallBack;
        pMiscCMD->wIpcc.param[0] = (uint32_t)HalCpu_GetAxiAddr((uint32_t)gHostProMgr.cmdAbortBitmap);
        pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
        HostCmd_PushHead(HCMD_POOL_MISC_WAIT_PROC, (HostCmd_t *)pMiscCMD);
        return;
    }
    else
    {
        Debug_Log(cLogFwImage, cLogError, ("[HMOD] Err Misc Msg Null\n"));
        ASSERT(0);
    }
}
//-----------------------------------------------------------------------------
/**
    @brief Host Protocol core share FLR bitmap to Admin core

    @param[in]  pAdminCmd  Ipc Admin cmd context entry

    @return     N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void ResponseFuncEnBitmapAddr(const IpcAdminCmdEntry_t* pAdminCmd)
{
    // IpcAdminStatusEntry_t adminStsEntry;
    // MEM_CLR((void *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));

    // adminStsEntry.pCallBack = pAdminCmd->pCallBack;
    // adminStsEntry.param0 = (uint32_t)HalCpu_GetAxiAddr((uint32_t)gHostProMgr.funcEnFlagBitmap);

    // HostProtocol_SendIpccMsg(cHpAd_SqAdminStatus, (IpcAdminStatusEntry_t *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));

    uint32_t sqId = cHpAd_SqAdminStatus;
    if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_FREE])
    {
        HostMisc_t *pMiscCMD = (HostMisc_t *)HostCmd_PopHead(HCMD_POOL_MISC_FREE);
        MEM_CLR((void *)&pMiscCMD->dw[0], sizeof(HostMisc_t) - sizeof(DlinkEntry_t));

        pMiscCMD->opCode = cMiscOpWaitIpccAdmin;
        pMiscCMD->error = cEcNoError;
        pMiscCMD->qid = (U8)(sqId);
        pMiscCMD->fid = (U8)(sqId >> 8);
        pMiscCMD->wIpcc.pCallBack = (uint32_t)pAdminCmd->pCallBack;
        pMiscCMD->wIpcc.param[0] = (uint32_t)HalCpu_GetAxiAddr((uint32_t)gHostProMgr.funcEnFlagBitmap);
        pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
        HostCmd_PushHead(HCMD_POOL_MISC_WAIT_PROC, (HostCmd_t *)pMiscCMD);
        return;
    }
    else
    {
        Debug_Log(cLogFwImage, cLogError, ("[HMOD] Err Misc Msg Null\n"));
        ASSERT(0);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Handle command abort Done

    @param[in]  pAdminCmd  Ipc Admin cmd context entry

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void HandleCommandAbortDone(IpcAdminCmdEntry_t* pAdminCmd)
{
    bool timeout;
    uint16_t cmdIndex = pAdminCmd->hostCmdId;
    HostCmd_t* pHostCmd = HostProtocol_GetHostCmd(cmdIndex);
    Error_t errsts = pHostCmd->error;
    if (pAdminCmd->internal.msg[0] == cDatmReE2eDppErrors)
    {
        NvmeDatmErrorMsg_t nvmeDatmErrorMsg = (NvmeDatmErrorMsg_t)
        {
            .dw[1] = pAdminCmd->internal.msg[1]
        };
        if (nvmeDatmErrorMsg.reE2eDpp.b.E2E_LBR_ERR)
        {
            pHostCmd->error = Nvme_MakeMediaErrorCode(cEndToEndReferenceTagCheckError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            gNvmeTeleIOlog.IOStat[pHostCmd->xferEntry.nsId].piReftagFail++;
        }
        else if (nvmeDatmErrorMsg.reE2eDpp.b.E2E_LBA_ERR)
        {
            pHostCmd->error = Nvme_MakeMediaErrorCode(cEndToEndApplicationTagCheckError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            gNvmeTeleIOlog.IOStat[pHostCmd->xferEntry.nsId].piApptagFail++;
        }
        else if (nvmeDatmErrorMsg.reE2eDpp.b.E2E_GUARD_ERR)
        {
            pHostCmd->error = Nvme_MakeMediaErrorCode(cEndToEndGuardCheckError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            gNvmeTeleIOlog.IOStat[pHostCmd->xferEntry.nsId].piGuardFail++;
        }
        else
        {
            if (nvmeDatmErrorMsg.reE2eDpp.b.BCRC_ERR)
            {
                gNvmeTeleIOlog.num_E3D_fail++;
            }
            pHostCmd->error = Nvme_MakeMediaErrorCode(cUnrecoveredReadError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);

            /*#if (UNC_TABLE_ENABLE)
            if(UNCT_CHECK_DO_INSERT(0, pHostCmd->totalNlb, sNvmeIoMgr.nsInfo.ns[pHostCmd->xferEntry.nsId].laa_start,
               pHostCmd->xferEntry.nsId, pHostCmd->xferEntry.dataFormat, UNCT_NDTP_ABORT) == UNCT_NO_ERROR);
            else
            {
                //TODO : WUNC error handle 1.no free entry case 2.align 4k case ....etc
            }
            #endif*/
        }
    }
    else if (pAdminCmd->internal.msg[0] == cDatmWeE2eDppAesErrors)
    {
        NvmeDatmErrorMsg_t nvmeDatmErrorMsg = (NvmeDatmErrorMsg_t)
        {
            .dw[1] = pAdminCmd->internal.msg[1]
        };

        if (nvmeDatmErrorMsg.weE2eDpp.b.CI == 0)
        {
            if (nvmeDatmErrorMsg.weE2eDpp.b.E2E_LBRT_ERROR)
            {
                pHostCmd->error = Nvme_MakeMediaErrorCode(cEndToEndReferenceTagCheckError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                gNvmeTeleIOlog.IOStat[pHostCmd->xferEntry.nsId].piReftagFail++;
            }
            else if (nvmeDatmErrorMsg.weE2eDpp.b.E2E_LBAT_ERROR)
            {
                pHostCmd->error = Nvme_MakeMediaErrorCode(cEndToEndApplicationTagCheckError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                gNvmeTeleIOlog.IOStat[pHostCmd->xferEntry.nsId].piApptagFail++;
            }
            else if (nvmeDatmErrorMsg.weE2eDpp.b.E2E_GUARD_ERROR)
            {
                pHostCmd->error = Nvme_MakeMediaErrorCode(cEndToEndGuardCheckError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                gNvmeTeleIOlog.IOStat[pHostCmd->xferEntry.nsId].piGuardFail++;
            }
            else
            {
                pHostCmd->error = Nvme_MakeGenericCommandErrorCode(cCommandAbortRequested, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
        }
        else
        {
            pHostCmd->error = Nvme_MakeMediaErrorCode(cWriteFault, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
    }
    else
    {
        pHostCmd->error = Nvme_MakeGenericCommandErrorCode(cCommandAbortRequested, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    
    Mrvl_WaitUntil((Host_CompleteCmd(GetIoHcmdXferEntryId(pHostCmd), pHostCmd->error) == cEcNoError), 10000, &timeout);
    if (timeout)
    {
        ASSERT(FALSE);
    }
    pHostCmd->state = cHcmdStatePostStatusToCc;
    pHostCmd->error = cEcNoError;
    if (errsts != cEcRequestAborted)//HWll error case need to release at mcqdone
    {
        pHostCmd->busy  = cMsgReleased;
    }

    Debug_Log(cLogNvme, cLogInfo /*cLogDebug*/,("Abort Complete, CmdIndex = %d\n", cmdIndex));
}

//-----------------------------------------------------------------------------
/**
    @brief Send Misc Request from Admin core to Other core.

    @param[in]  qId   : Target IPCC Queue ID
                opCode: Target function table opcode
                Info  : variable or address

    @return     void
**/
//-----------------------------------------------------------------------------

// void Host_SendBuffAbortMsg(uint32_t mode, uint32_t cid, uint32_t fid, uint32_t qid)
// {
//     MsgAbort2Buffer_t Msg = {0};
//     TimerTick_t      tick;

//     Msg.hdr.b.opCode = cBufferOpAbortIO;
//     Msg.subOp        = mode;
//     switch (mode)
//     {
//         case cAbortMsgByFunId:
//             Msg.funId = fid;
//             break;
//         case cAbortMsgByCmdId:
//             Msg.qid   = qid;
//             Msg.cmdId = cid;
//             break;
//         default:
//             Debug_Log(cLogHost, cLogError, ("[ABORT] Mode|%d CID.FID|%d.%d\n", mode, cid, fid));
//             break;
//     }
//     HostProtocol_SendIpccMsg(cHpBuffer_SqIoCmd, &Msg, sizeof(MsgAbort2Buffer_t));
// }
//-----------------------------------------------------------------------------
/**
    @brief Send Misc Request from Admin core to Other core.

    @param[in]  qId   : Target IPCC Queue ID
                opCode: Target function table opcode
                Info  : variable or address

    @return     void
**/
//-----------------------------------------------------------------------------
// void Host_SendDataAbortMsg(uint32_t mode, uint32_t cid, uint32_t fid, uint32_t qid, uint8_t index)
// {
//     MsgAbort2Data_t Msg = {0};
//     TimerTick_t      tick;
//     bool        bTimeout = FALSE;

//     Msg.hdr.b.opCode = cMcAbortIo;
//     Msg.subOp        = mode;
//     switch (mode)
//     {
//         case cAbortMsgByFunId:
//             Msg.funId = fid;
//             break;
//         case cAbortMsgByCmdId:
//             Msg.qid = qid;
//             Msg.cmdId = cid;
//             break;
//         default:
//             Debug_Log(cLogHost, cLogError, ("[ABORT] Mode|%d CID.FID|%d.%d\n", mode, cid, fid));
//             break;
//     }
//     Mrvl_WaitUntil((HostProtocol_SendIpccMsg(cHpDa0_SqIoCmd + index, &Msg, sizeof(MsgAbort2Data_t)) == cEcNoError), 1000 * 1000, &bTimeout);
//     if(bTimeout)
//     {
//         Debug_Log(cLogHost, cLogError, ("[ABORT] D%d CID|%d timeout\n", index, cid));
//     }
// }

static void HostProtocol_DeletIo(uint32_t fid, uint32_t qid, uint32_t resetType)
{
    // Pause SubmissionQueue
    #if (ENABLE_SQ_PAUSE == TRUE)
    if(fid == DWORD_MASK)
    {
        HostProtocol_PauseAllIoSq(TRUE);
    }
    else if(qid == DWORD_MASK)
    {
        for (uint32_t queueIdx = 1; queueIdx <= NUMBER_OF_HW_QUEUE; queueIdx++) /// Skip admin queue
        {
            if(BA_TESTB_U32_L2M(gHostProMgr.queueStatusBitmap[fid], queueIdx))
            {
                HalNvme_ControllerPauseSq(fid, queueIdx, TRUE);
            }
        }
    }
    else
    {
        if(BA_TESTB_U32_L2M(gHostProMgr.queueStatusBitmap[fid], qid))
        {
            HalNvme_ControllerPauseSq(fid, qid, TRUE);
        }
    }
    #endif

    #if 0
    // Search Command not release
    for(uint16_t cmdIdx = 0; cmdIdx < NUMBER_OF_HW_IO_CMD; cmdIdx++)
    {
        HostCmd_t* pHcmd = &gHostProMgr.gHostIoCmd[cmdIdx];

        if(((GET_IO_SQID_FROM_INDEX(cmdIdx) == qid) || (qid == DWORD_MASK)) &&
           ((GET_IO_FID_FROM_INDEX(cmdIdx) == fid) || (fid == DWORD_MASK)) &&
           BA_TESTB_U32_L2M(rNvmeBitmap.CIABM, cmdIdx))
        {
            if ((pHcmd->busy != cMsgReleased) && (HCMD_STATE(cmdIdx) != cHcmdStateIpccToBuffer))
            {
                pHcmd->error = cEcNvmeFuncReset;
            }
            else
            {
                // Read Command Send Abort
                if (GET_IO_RW_FROM_INDEX(cmdIdx) == cXferD2h)
                {
                    Host_SendDataAbortMsg(cAbortMsgByCmdId, cmdIdx, fid, qid, cmdIdx & 1);
                }
                // Write Command Send Abort
                else if (pHcmd->busy != cMsgReleased)
                {
                    pHcmd->error = cEcNvmeFuncReset;
                    // D_PRINTF("[HA] CID|%d QID|%d P|%x E|%x\n", cmdIdx, qid, pHcmd, pHcmd->error);
                    Host_SendBuffAbortMsg(cAbortMsgByCmdId, cmdIdx, fid, qid);
                }
            }
        }
    }
    // Handle Local Wait Pool
    for(uint8_t pool = HCMD_POOL_FREE + 1; pool < HCMD_POOL_HOST_COUNT; pool++)
    {
        uint16_t cmdIdx;
        HostCmd_t* pHcmd = gHostCmdInfo.head[pool];
        HostCmd_t* pTemp = NULL;
        while(pHcmd)
        {
            // Handle Wait Ipcc
            pTemp  = NULL;
            cmdIdx = pHcmd->xferEntry.hostCmdId;
            if (pHcmd->error == cEcNvmeFuncReset)
            {
                if ((pool == HCMD_POOL_WAIT_MCOD_INSERT) ||
                    (pool == HCMD_POOL_WAIT_IPCC_ALLOC_BUF_DA0) || (pool == HCMD_POOL_WAIT_IPCC_ALLOC_BUF_DA1))
                {
                    pHcmd->busy  = cMsgReleased;
                    pHcmd->error = cEcNoError;
                    HCMD_SET_STATE(pHcmd, cHcmdStatePostCQ);
                    HalNvme_ReleaseCommand(TRUE, cmdIdx);
                }
                else if ((pool == HCMD_POOL_WAIT_IPCC_IO_TO_LUT) ||
                        (pool == HCMD_POOL_WAIT_TRIM_DONE) ||
                        (pool == HCMD_POOL_WAIT_REWRITE_SEND_IPCC))
                {
                    Debug_Log(cLogHost, cLogError, ("[HA] Error UnExpect Msg|%x Pool|%d\n", pHcmd, pool));
                    continue;
                }
                else // HCMD_POOL_WAIT_MCOD_CHECK || HCMD_POOL_WAIT_IPCC_IO_TO_BUFF
                {
                    uint32_t msg = MAKE_U32(cHcqDelMcodOpAbort, cmdIdx);
                    HOST_PushQueue(cHcqDeleteMCOD, msg);
                }
                pTemp = pHcmd;
            }
            pHcmd = pHcmd->entry.next;
            if(pTemp != NULL) HostCmd_PopSpecific(pool, pTemp);
        }
    }
    #endif

    if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_FREE])
    {
        HostMisc_t* pMiscCMD = (HostMisc_t*)HostCmd_PopHead(HCMD_POOL_MISC_FREE);
        MEM_CLR((void*)&pMiscCMD->dw[0], sizeof(uint32_t) * 6);
        pMiscCMD->opCode = ((fid == DWORD_MASK) || (qid == DWORD_MASK)) ? cMiscOpReset : cMiscOpDeleteOneSQ;
        pMiscCMD->qid    = qid; // BYTE_MASK;
        pMiscCMD->fid    = fid; // BYTE_MASK;
        pMiscCMD->delQ.rstType = resetType;
        pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
        HostCmd_PushHead(HCMD_POOL_MISC_WAIT_PROC, (HostCmd_t*)pMiscCMD);
        return;
    }
    else
    // Send Complete
    {
        bool bTimeout = FALSE;
        IpcAdminStatusEntry_t adminStsEntry = {0};

        D_PRINTF("Error Null Msg, Send Cpl immediately\n");
        adminStsEntry.opcode    = cQsDeleteOneSq;//pAdminCmd->hostCmdId;
        adminStsEntry.pCallBack = NULL;//pAdminCmd->pCallBack;
        adminStsEntry.clusterId = HalCpu_GetClusterId();
        adminStsEntry.coreId    = HalCpu_GetCoreId();
        adminStsEntry.param0    = cEcNoError;
        adminStsEntry.param1    = 0;//(uint32_t)pAdminCmd->internal.pentry;

        Mrvl_WaitUntil((HostProtocol_SendIpccMsg(cHpAd_SqCrDeQueue, (IpcAdminStatusEntry_t *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t)) == cEcNoError), 1000 * 1000, &bTimeout);
        if(bTimeout)
        {
            Debug_Log(cLogHost, cLogError, ("[HOST] DelteQ FID.QID|%d.%d TO\n", fid, qid));
            ASSERT(0);
        }
    }

}

static void HostProtocol_AbortIO(uint32_t fid, uint32_t qid, uint32_t hwCmdIdx, uint32_t admCid, uint32_t pCallBack)
{
    // HostCmd_t* pHcmd = &gHostProMgr.gHostIoCmd[cmdIdx];
    HostCmd_t* pAbortCmd = NULL;
    uint32_t abortCmdNoExist = TRUE;

    Debug_Log(cLogHost, cLogInfo, ("[%s] FID.QID|%x.%x HwCID|0x%x AID|%x pCB|%x\n", __FUNCTION__, fid, qid, hwCmdIdx, admCid, pCallBack));

    for(uint16_t cmdIdx = 0; cmdIdx < HOST_MAX_ACTIVATED_CMD_NUM; cmdIdx++)
    {
        HostCmd_t* pHcmd = &gHostProMgr.gHostIoCmd[cmdIdx];
        if(pHcmd->cid == hwCmdIdx)
        {
            if(((GET_IO_SQID_FROM_INDEX(cmdIdx) == qid) || (qid == DWORD_MASK)) &&
               ((GET_IO_FID_FROM_INDEX(cmdIdx) == fid) || (fid == DWORD_MASK)) &&
               BA_TESTB_U32_L2M(rNvmeBitmap.CIABM, cmdIdx))
            {
                if (pHcmd->busy != cMsgReleased)
                {
                    pAbortCmd    = pHcmd;

                    if (GET_IO_RW_FROM_INDEX(cmdIdx) == cXferD2h)
                    {
                        pHcmd->error = Nvme_MakeGenericCommandErrorCode(cCommandAbortRequested, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    }
                    else if (HCMD_STATE(cmdIdx) < cHcmdStateIpccToBuffer)
                    {
                        pHcmd->error = Nvme_MakeGenericCommandErrorCode(cCommandAbortRequested, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                        // Debug_Log(cLogHost, cLogInfo, ("[%s] Error|%x\n", __FUNCTION__, pHcmd->error));
                    }
                    // else // write abort to Buffer
                    // {
                    //     D_PRINTF("[HA] CID|%d QID|%d P|%x E|%x\n", cmdIdx, qid, pHcmd, pHcmd->error);
                    //     Host_SendBuffAbortMsg(cAbortMsgByCmdId, cmdIdx, fid, qid);
                    // }
                    //abortCmdNoExist = FALSE;
                }
                // else if (GET_IO_RW_FROM_INDEX(cmdIdx) == cXferD2h)
                // {
                //     // Read Command Send Abort
                //     Host_SendDataAbortMsg(cAbortMsgByCmdId, cmdIdx, fid, qid, cmdIdx & 1);
                //     abortCmdNoExist = FALSE;
                // }
            }
        }
    }

    if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_FREE])
    {
        HostMisc_t* pMiscCMD = (HostMisc_t*)HostCmd_PopHead(HCMD_POOL_MISC_FREE);
        MEM_CLR((void*)&pMiscCMD->dw[0], sizeof(uint32_t) * 6);

        pMiscCMD->opCode    = cMiscOpAbortIo;
        pMiscCMD->qid       = qid;
        pMiscCMD->fid       = fid;
        pMiscCMD->abIo.cid  = GetIoHcmdXferEntryId(pAbortCmd);
        pMiscCMD->error     = abortCmdNoExist;
        pMiscCMD->abIo.pAdmCmd     = admCid;
        pMiscCMD->abIo.pCallBack   = (uint32_t)pCallBack;
        pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
        HostCmd_PushHead(HCMD_POOL_MISC_WAIT_PROC, (HostCmd_t*)pMiscCMD);
        Debug_Log(cLogHost, cLogError, ("[AbortIo] FID.QID|%d.%d HwID|%d Cid|0x%x\n", fid, qid, hwCmdIdx, pMiscCMD->abIo.cid));

        return;
    }
    else
    {
        Debug_Log(cLogHost, cLogError, ("[AbortIo] FID.QID|%d.%d CID|%d TO\n", fid, qid, hwCmdIdx));
        ASSERT(0);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Handle Abort I/O Cmd request due to Datm Error from Admin core.

    @param[in]

    @return     void
**/
//-----------------------------------------------------------------------------
static void HostProtocol_DatmErrAbortCmd(uint8_t pauseClearSetting, uint32_t errCode, uint32_t cmdId)
{
    if ((HalNvme_BsrmIsCiabmSet(cmdId))&&(HalNvme_BsrmIsCabmSet(cmdId)))
    {
        HostCmd_t* pCmd = &gHostProMgr.gHostIoCmd[cmdId];

        if (errCode == cDatmWePrpfPrpOffsetError);
        else if ((errCode == cDatmWePacketManagerIfError) || (errCode == cDatmPrpfPacketManagerError))
        {
            pauseClearSetting = 0;
        }

        if(cmdId < NUMBER_OF_HW_IO_CMD)
        {
            if(pCmd->xferEntry.direction == cXferD2h) // Read CMD
            {
                if(gHwllFlag)
                {
                    //BA_SET_U32_L2M(gHwllCleanUpOrAbortBitmap, pDpCmd->pXferEntry->hostCmdId);
                }
            }

            if(pCmd->xferEntry.direction == cXferH2d) // Write CMD
            {
                /*if(pDpCmd->busy == 1) // In the case, BE status come back firstly. 0x8c come back lately
                {
                    BA_SET_U32_L2M(gHwllCleanUpOrAbortBitmap, pDpCmd->pXferEntry->hostCmdId);
                }*/
            }
            HalNvme_AbortCommand(cmdId, pauseClearSetting); //Handle Activated command
        }
        else
        {
            ASSERT(0);
            //Note: This case is found when all the data has been transferred and cq auto posted, and Be still return a abort status to Data processor core.
        }

        Debug_Log(cLogHost, cLogInfo, ("Abort: %x, Error Code: %x\n", cmdId, errCode));
    }
}
//-----------------------------------------------------------------------------
/**
    @brief Sync up the submission queue status from Admin core.

    @param[in]  pIpccCmd    IPCC command

    @return     void
**/
//-----------------------------------------------------------------------------
static void QueueStatusHandling(const IpcAdminCmdEntry_t* pIpccCmd)
{
    uint32_t fid, qid, cqId, resetType;

    fid = pIpccCmd->internal.msg[1];
    qid = pIpccCmd->internal.msg[2];
    resetType = pIpccCmd->internal.msg[3];
    
    if(pIpccCmd->internal.msg[0] == cQsCreateOneSq)
    {
        BA_SET_U32_L2M(gHostProMgr.queueStatusBitmap[fid], qid);
        // Debug_Log(cLogHost, cLogDebug, ("PP core create fid %d queue %d\n", fid, qid));
        Debug_Log(cLogHost, cLogDebug, ("CreatQ FID.QID|%d.%d\n", fid, qid));
        #if (ENABLE_SQ_PAUSE == TRUE)
        HalNvme_ControllerPauseSq(fid, qid, FALSE);
        #endif
        {
            #if(SUPPORT_NVMEQRWT_WORKAROUND)
            cqId = pIpccCmd->internal.msg[4];
            #endif
            bool bTimeout;
            IpcAdminStatusEntry_t adminStsEntry = {0};

            adminStsEntry.opcode    = cQsCreateOneSq;//pAdminCmd->hostCmdId;
            adminStsEntry.pCallBack = NULL;//pAdminCmd->pCallBack;
            adminStsEntry.clusterId = HalCpu_GetClusterId();
            adminStsEntry.coreId    = HalCpu_GetCoreId();
            adminStsEntry.param0    = cEcNoError;
            adminStsEntry.param1    = 0;//(uint32_t)pAdminCmd->internal.pentry;
            
            #if(SUPPORT_NVMEQRWT_WORKAROUND)
            CREATE_SQCQ_MAPPING(qid, cqId);
            #endif

            Mrvl_WaitUntil((HostProtocol_SendIpccMsg(cHpAd_SqCrDeQueue, (IpcAdminStatusEntry_t *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t)) == cEcNoError), 1000 * 1000, &bTimeout);
            if(bTimeout)
            {
                Debug_Log(cLogHost, cLogError, ("[HOST] CreatQ FID.QID|%d.%d TO\n", fid, qid));
                ASSERT(0);
            }
        }
    }

    #if(SUPPORT_NVMEQRWT_WORKAROUND)
    if(pIpccCmd->internal.msg[0] == cQsCreateOneCq)
    {
        cqId = pIpccCmd->internal.msg[2];
        
        if(!pIpccCmd->internal.msg[3]) // CQ Interrupt enable = 0
        {
            BA_SET_U32_L2M(gCqIenBmp, cqId);
            gIenChk = TRUE;
        }
    }
    #endif

    if(pIpccCmd->internal.msg[0] == cQsDeleteOneSq)
    {
        Debug_Log(cLogHost, cLogDebug, ("[Host] DelQ FID.QID|%d.%d\n", fid, qid));
        HostProtocol_DeletIo(fid, qid, resetType);
        BA_CLR_U32_L2M(gHostProMgr.queueStatusBitmap[fid], qid);

        #if(SUPPORT_NVMEQRWT_WORKAROUND)
        DELETE_SQCQ_MAPPING(qid);
        #endif
    }

    #if(SUPPORT_NVMEQRWT_WORKAROUND)
    if(pIpccCmd->internal.msg[0] == cQsDeleteOneCq)
    {
        uint8_t groupId = 0;
        cqId = pIpccCmd->internal.msg[2];

        if(BA_TESTB_U32_L2M(gCqIenBmp, cqId))
        {
            BA_CLR_U32_L2M(gCqIenBmp, cqId);
        }

        gIenChk = FALSE;
        for(groupId = 0; groupId < CQ_BMP_GROUP_CNT; groupId++)
        {
            if(gCqIenBmp[groupId])
            {
                gIenChk = TRUE;
                break;
            }
        }
    }
    #endif

    if(pIpccCmd->internal.msg[0] == cQsDeleteAllSq)
    {
        //MEM_CLR(gHostProMgr.queueStatusBitmap[fid], sizeof(gHostProMgr.queueStatusBitmap[fid]));
        Debug_Log(cLogHost, cLogAllLevels, ("[Host] DelAllQ FID|%d ,%x\n", fid, pIpccCmd->internal.msg[2]));
        gHostCmdInfo.resetEvent.reset = true;

        if (pIpccCmd->internal.msg[2])
        {
            for(uint32_t FuncIdx = 1; FuncIdx <= NUMBER_OF_HW_PCIE_VF; FuncIdx++)
            {
                gHostCmdInfo.resetEvent.fid[FuncIdx] = 1;
            }
            HostProtocol_DeletIo(DWORD_MASK, DWORD_MASK, resetType);
        }
        else
        {
            HostProtocol_DeletIo(fid, DWORD_MASK, resetType);
            gHostCmdInfo.resetEvent.fid[fid] = 1;
        }
        #if(SUPPORT_NVMEQRWT_WORKAROUND)
        MEM_CLR(gCqIenBmp, sizeof(uint32_t) * CQ_BMP_GROUP_CNT);
        MEM_SET(gSq2CqMap,  WORD_MASK, sizeof(uint32_t) * NUMBER_OF_FW_IO_QUEUE);
        gIenChk = FALSE;
        #endif
    }
}


//-----------------------------------------------------------------------------
/**
    @brief Send ResetCpl to Admin core

    @param[in]  pAdminCmd  Ipc Admin cmd context entry

    @return     N/A
**/
//-----------------------------------------------------------------------------
uint32_t SendResetCpl(uint8_t fid)
{
    MsgReset_t resetMsg = {0};
    Error_t result = cEcNoError;

    MEM_CLR(gHostProMgr.queueStatusBitmap[fid], sizeof(gHostProMgr.queueStatusBitmap[fid]));
    // Debug_Log(cLogHost, cLogInfo, ("PP core delete all queues of fid %d\n", fid));

    resetMsg.hdr.b.opCode = cHostOpResetCpl;
    resetMsg.fid          = fid;
    resetMsg.Rst_DuringCmd = RST_DURINGCMD;
    RST_DURINGCMD = 0;
#if 1                                               // sriov, solve "drive disappear when perst (soft reboot)"
        while(1){
            result = HostProtocol_SendIpccMsg(cHpAd_SqIoCmd, &resetMsg, sizeof(MsgReset_t));
            if(result==cEcNoError) break;
            HalCpu_DelayUsec(100);
        }
#else
        result = HostProtocol_SendIpccMsg(cHpAd_SqIoCmd, &resetMsg, sizeof(MsgReset_t));
#endif

    return result;
}

void HostProtocol_DumpIoBmp(void)
{
    // Dump BMP
    extern volatile NvmeBitmapSramData_t rNvmeBitmap; ///< 0x1543E000-0x1543E1BF : NvmeBitmapSramData_t MODULE
    uint32_t testBmp[NVME_BITMAP_ENTRY_COUNT] = {0};
    uint32_t count;

    MEM_COPY(&testBmp[0], (void *)&rNvmeBitmap.CIABM[0], sizeof(uint32_t) * NVME_BITMAP_ENTRY_COUNT);
    count = CountNumberOfOnesInArray(&testBmp[0], NVME_BITMAP_ENTRY_COUNT);
    if (count)
        D_PRINTF("\nCIABM|%3d\n", CountNumberOfOnesInArray(&testBmp[0], NVME_BITMAP_ENTRY_COUNT));

    MEM_COPY(&testBmp[0], (void *)&rNvmeBitmap.CABM0[0], sizeof(uint32_t) * NVME_BITMAP_ENTRY_COUNT);
    count = CountNumberOfOnesInArray(&testBmp[0], NVME_BITMAP_ENTRY_COUNT);
    if (count)
        D_PRINTF("CABM0|%3d\n", CountNumberOfOnesInArray(&testBmp[0], NVME_BITMAP_ENTRY_COUNT));

    MEM_COPY(&testBmp[0], (void *)&rNvmeBitmap.CABM1MSK[0], sizeof(uint32_t) * NVME_BITMAP_ENTRY_COUNT);
    count = CountNumberOfOnesInArray(&testBmp[0], NVME_BITMAP_ENTRY_COUNT);
    if (count)
        D_PRINTF("CABM1MSK|%3d\n", CountNumberOfOnesInArray(&testBmp[0], NVME_BITMAP_ENTRY_COUNT));

    MEM_COPY(&testBmp[0], (void *)&rNvmeBitmap.DTDBM[0], sizeof(uint32_t) * NVME_BITMAP_ENTRY_COUNT);
    count = CountNumberOfOnesInArray(&testBmp[0], NVME_BITMAP_ENTRY_COUNT);
    if (count)
        D_PRINTF("DTDBM|%3d\n", CountNumberOfOnesInArray(&testBmp[0], NVME_BITMAP_ENTRY_COUNT));
}

uint32_t HostProtocol_ResetEvent(HostMisc_t* pMiscCMD)
{

    // if(printState == pMiscCMD->state)
    // {
    //     Debug_Log(cLogHost, cLogInfo, ("[HOST] Reset FID.QID|%x.%x St|%d\n", pMiscCMD->fid, pMiscCMD->qid, pMiscCMD->state));
    //     printState++;
    // }

    switch (pMiscCMD->state) {

        case cHcResetCheckPlp:
            smResetWaitMcodCheckCnt = 1;
            smBufferResetWaitMcod = FALSE;
            if(PLP_CHECK_STATUS(PLP_CHARGE))
            {
                // if (CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone) && CHK_INIT_BMP(CPU_FUNC_BUFF_MAIN, cInitBmpBuffInitDone))
                // {
                    if (CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone) && CHK_INIT_BMP(CPU_FUNC_BUFF_MAIN, cInitBmpBuffInitDone))
                    {
                        Debug_Log(cLogHost, cLogInfo, ("[Reset] F.Q.T|%d.%d.%d ChkPLP\n", pMiscCMD->fid, pMiscCMD->qid, pMiscCMD->delQ.rstType));
                        pMiscCMD->state++;
                    }
                    else
                    {
                        Debug_Log(cLogHost, cLogInfo, ("[Reset] Skip IO check\n"));
                        pMiscCMD->state = cHcResetSkipIo;
                    }
                // }
                // else
                // {
                //     Debug_Log(cLogHost, cLogInfo, ("[Reset] Skip IO check\n"));
                //     pMiscCMD->state = cHcResetDone;
                // }
            }
            else
            {
                pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
                break;
            }
            break;
        case cHcResetCheckHost:
        {
            bool waitIo2Buffer = FALSE;
            for (uint32_t cmdIdx = 0; cmdIdx < NUMBER_OF_HW_IO_CMD; cmdIdx++)
            {
                HostCmd_t *pHcmd = &gHostProMgr.gHostIoCmd[cmdIdx];
                if ((pHcmd->busy != cMsgReleased) && (pHcmd->state < cHcmdStateIpccToBuffer) &&
                    (BA_TESTB_U32_L2M(rNvmeBitmap.CIABM, cmdIdx)) &&
                    ((GET_IO_SQID_FROM_INDEX(cmdIdx) == pMiscCMD->qid) || (pMiscCMD->qid == BYTE_MASK)) &&
                    ((GET_IO_FID_FROM_INDEX(cmdIdx) == pMiscCMD->fid) || (pMiscCMD->fid == BYTE_MASK)))
                {
                    waitIo2Buffer = TRUE;
                }
            }

            if (waitIo2Buffer)
            {
                if(smResetWaitMcodCheckCnt >= 1000)
                {
                    D_PRINTF("[Reset] Detect lock in Mcod!!!\n");
                    D_PRINTF("[Reset] MCOD Ins.Chk.Cnt|%d.%d.%d IPC|%d TO\n",
                             gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_INSERT],
                             gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_CHECK],
                             gHostCmdInfo.mcodCnt,
                             gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_IPCC_IO_TO_BUFF]);
                    pMiscCMD->state++;

                    smBufferResetWaitMcod = TRUE;
                }  
                if ((pMiscCMD->MiscCmdTimeStamp != DWORD_MASK) && 
                    (HalTimer_GetElapsedTimeMsec(pMiscCMD->MiscCmdTimeStamp) > 5000))
                {
                    D_PRINTF("[Reset] MCOD Ins.Chk.Cnt|%d.%d.%d IPC|%d TO\n",
                             gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_INSERT],
                             gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_CHECK],
                             gHostCmdInfo.mcodCnt,
                             gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_IPCC_IO_TO_BUFF]);
                    pMiscCMD->MiscCmdTimeStamp = DWORD_MASK;
                    HostProtocol_DumpIoBmp();
                    HostCmd_DumpInfo(2);
                }
            }
            else
            {
                D_PRINTF("[Reset] MCOD Ins.Chk.Cnt|%d.%d.%d IPC|%d\n",
                         gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_INSERT],
                         gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_CHECK],
                         gHostCmdInfo.mcodCnt,
                         gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_IPCC_IO_TO_BUFF]);
                pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
                pMiscCMD->state++;
            }

            // if ((gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_INSERT] == 0) &&
            //     (gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_IPCC_IO_TO_BUFF] == 0) &&
            //     (gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_CHECK] == 0) &&
            //     (gHostCmdInfo.mcodCnt == 0))
            // {
            //     pMiscCMD->state++;
            // }
            // else
            // {
            //     D_PRINTF("[Reset] MCOD Ins.Chk.Cnt|%d.%d.%d IPC|%d\n", gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_INSERT], gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_CHECK], gHostCmdInfo.mcodCnt, gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_IPCC_IO_TO_BUFF]);
            // }
        }
            break;
        case cHcReset2Data0:
        case cHcReset2Data1:
            if(Host_IpcSendDataResetMsg(0, pMiscCMD) == cEcNoError)
            {
                pMiscCMD->state++;
            }
            break;
        case cHcReset2Buff:
            if(Host_IpcSendBufferResetMsg(0, pMiscCMD) == cEcNoError)
            {
                pMiscCMD->state++;
                pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
                Debug_Log(cLogHost, cLogInfo, ("[Reset] Buffer Send! %d\n", pMiscCMD->state));
            }
            break;
        case cHcResetHost:
            // Check Reset Complete
            if (((pMiscCMD->delQ.rstBMP & RESET_BMP_MASK) == RESET_BMP_MASK) &&
                (gHostCount[cHcqDeleteMCOD] == 0) && (gHostCount[cHcqSendCQ] == 0) &&
                (gHostCmdInfo.mcodCnt == 0) && (gHostProMgr.hostProcReqCnt[cBuffCommand] == 0) && (gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_TRIM_DONE] == 0))
            {
                D_PRINTF("[Reset] Misc|%x F.Q|%d.%d BMP|%x state|%d\n",
                         pMiscCMD, pMiscCMD->fid, pMiscCMD->qid, pMiscCMD->delQ.rstBMP, pMiscCMD->state);

                // pMiscCMD->state++;
                pMiscCMD->state = cHcResetWaitIoDone;
                pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
            }
            else if((gHostCount[cHcqDeleteMCOD] != 0) || (gHostCount[cHcqSendCQ] != 0) ||
            (gHostCmdInfo.mcodCnt != 0) || (gHostProMgr.hostProcReqCnt[cBuffCommand] != 0))
            {
                RST_DURINGCMD = 1;
            }
            if(smBufferResetWaitMcod)
            {
                if(gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_CHECK] + gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_INSERT] +gHostCmdInfo.mcodCnt == 0)
                {
                    Debug_Log(cLogHost, cLogInfo, ("[Reset][host] no mcod pending !! clear waitMcodTag!!\n"));
                    smBufferResetWaitMcod = FALSE;
                }
            }
            if ((pMiscCMD->MiscCmdTimeStamp != DWORD_MASK) &&
                (HalTimer_GetElapsedTimeMsec(pMiscCMD->MiscCmdTimeStamp) > 5000))
            {

                pMiscCMD->MiscCmdTimeStamp = DWORD_MASK;
                D_PRINTF("[Reset] Misc|%x F.Q|%d.%d BMP|%x state|%d TO\n",
                         pMiscCMD, pMiscCMD->fid, pMiscCMD->qid, pMiscCMD->delQ.rstBMP, pMiscCMD->state);
                D_PRINTF("DelMcod|%d SCq|%d MCOD|%d BuffCmd|%d WaitTrim|%d\n", gHostCount[cHcqDeleteMCOD], gHostCount[cHcqSendCQ], gHostCmdInfo.mcodCnt, gHostProMgr.hostProcReqCnt[cBuffCommand], gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_TRIM_DONE]);
                HostProtocol_DumpIoBmp();
                HostCmd_DumpInfo(2);
            }
            break;
        case cHcResetSkipIo:
        {
            // HalFwAvailBufAddr_t fwiaBufferInfo;

            // uint32_t cmdCount = MIN(HalNvme_FwiaGetCqAvailableSize(gNvmeFwiaCq[cNvmeFwiaIoCmdCq]) / CMD_FMT_SIZE, MAX_CMD_COUNT_ONE_SHOT);

            // while (cmdCount)
            // {
            //     Debug_Log(cLogHost, cLogInfo, ("[FWIA] Clr HwCnt|%d\n", cmdCount));

            //     if (HalNvme_FwiaPopStandaloneCqEntries(gNvmeFwiaCq[cNvmeFwiaIoCmdCq], &fwiaBufferInfo, cmdCount * CMD_FMT_SIZE) != cmdCount * CMD_FMT_SIZE)
            //     {
            //         ASSERT(FALSE);
            //     }
            //     HalNvme_FwiaUpdateCqReadPointer(gNvmeFwiaCq[cNvmeFwiaIoCmdCq], cmdCount * CMD_FMT_SIZE);
            //     cmdCount = MIN(HalNvme_FwiaGetCqAvailableSize(gNvmeFwiaCq[cNvmeFwiaIoCmdCq]) / CMD_FMT_SIZE, MAX_CMD_COUNT_ONE_SHOT);
            // }

            // for (uint16_t cmdIdx = 0; cmdIdx < NUMBER_OF_HW_IO_CMD; cmdIdx++)
            // {
            //     if(HalNvme_BsrmIsCiabmSet(cmdIdx))
            //     {
            //         Debug_Log(cLogHost, cLogInfo, ("[Reset] KillIo|%d\n", cmdIdx));
            //         HalNvme_BsrmClrCiabm(cmdIdx);
            //     }
            // }
            // pMiscCMD->state++;

            // Modify skip flow
            uint32_t availCmdCnt = MIN(HalNvme_FwiaGetCqAvailableSize(gNvmeFwiaCq[cNvmeFwiaIoCmdCq]) / CMD_FMT_SIZE, MAX_CMD_COUNT_ONE_SHOT);
            while (availCmdCnt)
            {
                HalFwAvailBufAddr_t fwiaBufferInfo = {0};
                uint32_t cmdByteCount = HalNvme_FwiaPopStandaloneCqEntries(gNvmeFwiaCq[cNvmeFwiaIoCmdCq], &fwiaBufferInfo, MAX_CMD_COUNT_ONE_SHOT * CMD_FMT_SIZE);
                uint32_t cmdCount = cmdByteCount / CMD_FMT_SIZE;
                while (cmdCount--)
                {
                    // Kill Io
                    NvmeFwIoCmdFmtExt_t *pCmdInfo = (NvmeFwIoCmdFmtExt_t *)fwiaBufferInfo.pBufAddr0;
                    NvmeCqFwIoCmdMode0Dw0_t cmdDw0 = pCmdInfo->DW0;
                    uint32_t cmdIdx = cmdDw0.CID;
                    Debug_Log(cLogHost, cLogInfo, ("[Reset] KillIo|%d\n", cmdIdx));
                    HalNvme_ReleaseCommand(true, cmdIdx);
                    // if (HalNvme_BsrmIsCiabmSet(cmdDw0.CID))
                    // {
                    //     Debug_Log(cLogHost, cLogInfo, ("[Reset] KillIo|%d\n", cmdDw0.CID));
                    //     HalNvme_BsrmClrCiabm(cmdDw0.CID);
                    // }

                    fwiaBufferInfo.bufLen0 -= CMD_FMT_SIZE;
                    if (fwiaBufferInfo.bufLen0 == 0)
                    {
                        fwiaBufferInfo.pBufAddr0 = fwiaBufferInfo.pBufAddr1;
                    }
                    else
                    {
                        fwiaBufferInfo.pBufAddr0 += CMD_FMT_SIZE;
                    }
                }
                if (cmdByteCount)
                {
                    HalNvme_FwiaUpdateCqReadPointer(gNvmeFwiaCq[cNvmeFwiaIoCmdCq], cmdByteCount);
                }
                availCmdCnt = MIN(HalNvme_FwiaGetCqAvailableSize(gNvmeFwiaCq[cNvmeFwiaIoCmdCq]) / CMD_FMT_SIZE, MAX_CMD_COUNT_ONE_SHOT);
            }
            pMiscCMD->state++;
        }
        break;
        case cHcResetWaitIoDone:
        {
            bool stepDone = TRUE;
            for (uint16_t cmdIdx = 0; cmdIdx < NUMBER_OF_HW_IO_CMD; cmdIdx++)
            {
                HostCmd_t *pHcmd = &gHostProMgr.gHostIoCmd[cmdIdx];
                uint32_t cmdFID = GET_IO_FID_FROM_INDEX(cmdIdx);
                uint32_t cmdQID = GET_IO_SQID_FROM_INDEX(cmdIdx);
                if ((pHcmd->busy != cMsgReleased) &&
                    ((pMiscCMD->fid == BYTE_MASK) || (cmdFID == pMiscCMD->fid)) &&
                    ((pMiscCMD->qid == BYTE_MASK) || (cmdQID == pMiscCMD->qid)))
                {
                    stepDone = FALSE;
                    // Debug_Log(cLogHost, cLogAllLevels, ("[Reset] F.Q.C|%d.%d.%d\n", pMiscCMD->fid, pMiscCMD->qid, cmdIdx));
                    break;
                }
            }
            smResetWaitMcodCheckCnt = 0;
            if (stepDone)
            {
                pMiscCMD->state++;
            }
            else if (HalTimer_GetElapsedTimeMsec(pMiscCMD->MiscCmdTimeStamp) > 5000)
            {
                Debug_Log(cLogHost, cLogAllLevels, ("[Reset] F.Q.T|%d.%d.%d TO\n", pMiscCMD->fid, pMiscCMD->qid, pMiscCMD->delQ.rstType));
                HostProtocol_DumpIoBmp();
                HostCmd_DumpInfo(2);
                ASSERT(0);
                pMiscCMD->state++;
            }
        }
        break;
        case cHcResetDone:
        {
            Debug_Log(cLogHost, cLogAllLevels, ("\n[Reset] MCOD C.I.D|%x.%x.%x\n", gHostCmdInfo.mcodCnt, gHostCmdInfo.mcodInsertCnt, gHostCmdInfo.mcodDeleteCnt));

            Debug_Log(cLogHost, cLogAllLevels, ("\n[Reset] Restore FWIA ENABLE\n"));
            HalNvme_FwiaSqEnable(cNvmeFwiaBufferFwllXferQueue, TRUE);
            if(gHostCmdInfo.mcodInsertCnt != gHostCmdInfo.mcodDeleteCnt)
            {
                HostCmd_DumpInfo(2);
            }

            /// Check Host Command Complete & CABM & CCBM Clear;
            for(uint16_t cmdIdx = 0; cmdIdx < NUMBER_OF_HW_IO_CMD; cmdIdx++)
            {
                HostCmd_t* pHcmd = &gHostProMgr.gHostIoCmd[cmdIdx];
                uint32_t cmdFID = GET_IO_FID_FROM_INDEX(cmdIdx);
                uint32_t cmdQID = GET_IO_SQID_FROM_INDEX(cmdIdx);
                if ((pHcmd->busy != cMsgReleased) &&
                    ((pMiscCMD->fid == BYTE_MASK) || (cmdFID == pMiscCMD->fid)) &&
                    ((pMiscCMD->qid == BYTE_MASK) || (cmdQID == pMiscCMD->qid)))
                {
                    Debug_Log(cLogHost, cLogAllLevels, ("[Reset] F.Q.C|%d.%d.%d Err\n", pMiscCMD->fid, pMiscCMD->qid, cmdIdx));
                    pHcmd->error = cEcNoError;
                    HostCmd_DumpInfo(2);
                    ASSERT(0);
                }
            }

            #if 1
                Debug_Log(cLogHost, cLogInfo, ("[Reset] F.Q|%d.%d Done\n", pMiscCMD->fid, pMiscCMD->qid));
            if (pMiscCMD->fid == BYTE_MASK)
            {
                for (uint32_t fid = 0; fid < MAX_SUPPORT_FUNCTION; fid++)
                {
                    SendResetCpl(fid);
                    gHostCmdInfo.resetEvent.fid[fid] = 0;
                }
            }
            else
            {
                uint32_t fid = pMiscCMD->fid;
                SendResetCpl(fid);
                gHostCmdInfo.resetEvent.fid[fid] = 0;
            }
            #else
                uint32_t fid = 0;
            fid = pMiscCMD->fid;
            //for (fid=0 ; fid < MAX_SUPPORT_FUNCTION; fid++)
            {
                if (gHostCmdInfo.resetEvent.fid[fid])
                {
                    Debug_Log(cLogHost, cLogInfo, ("[Reset] F.Q|%d.%d Done\n", pMiscCMD->fid, pMiscCMD->qid));
                    SendResetCpl(fid);
                    gHostCmdInfo.resetEvent.fid[fid] = 0;
                    {
                        gHostCmdInfo.resetEvent.reset = FALSE;
                    }
                }
            }
            #endif
            Debug_Log(cLogHost, cLogInfo, ("[Reset] F.Q|%d.%d SendCpl\n", pMiscCMD->fid, pMiscCMD->qid));

            printState = 0;
            return cEcNoError;
        }
        break;
        default:
            break;
    }
    return cEcInProgress;
}

//-----------------------------------------------------------------------------
/**
    @brief Clean up HWLL path for a read command

    @param[in]  Command index

    @return     none
**/
//-----------------------------------------------------------------------------
void CleanUpHwll(uint32_t cmdIndex)
{
    int loop = 0;
    const int maxLoops = 500;

    uint32_t val = HalNvme_HwllGetHtTableEntry(cmdIndex);
    while (((val & 0xFFFF) != 0xFFFF) && (loop < maxLoops))
    {
        HalNvme_HwllClearHwCommand(cmdIndex);
        loop++;
        val = HalNvme_HwllGetHtTableEntry(cmdIndex);
    }

    if (loop >= maxLoops)
    {
        Debug_Log(cLogCommon, cLogError,("Failed to Clean up HWLL HT Table\n"));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief PCIE EYE SCAN

    @param[in]  pIpccCmd    IPCC command

    @return     void
**/
//-----------------------------------------------------------------------------
static void PcieEyeScan(IpcAdminCmdEntry_t *pAdminCmd)
{
    uint8_t IO_empty ;
    IO_empty =Check_CIABM();
    if(IO_empty == FALSE)
    {
        Debug_Log(cLogCommon, cLogInfo,("IO cmd not empty\n"));
        MEM_COPY(&gAdminWaitMsg, pAdminCmd, sizeof(uint32_t));
        gAdminWait = TRUE;
        return;
    }
    gHostEomActive = TRUE;
    Error_t result = cEcNoError;
    uint8_t lane;
    MsgEye_t* MsgEye = (MsgEye_t*)pAdminCmd;
    PciePrintf_t printf = Debug_Printf_WO_Tag;

    uint8_t* EOM_Buff_Addr = (uint8_t*)smAdminEomStartAddr;
    uint8_t* DesBuffAddr = (uint8_t*)EOM_Buff_Addr + sizeof(EOM_Heard_t) ;

    MsgEom2Admin MsgPcieEye = {0};
    //EOM_Heard_t EOM_Heard;
    Lane_Descriptor_t  Lane_Descriptor;

    uint32_t Quality =  MsgEye->Quality;
    uint32_t NROWS, NCOLS, Padding_Size;
    uint32_t SumLogSize = 0;
    uint32_t MAXLR = 0;
    uint32_t MAXTB = 0;

    for(lane = 0 ; lane<cPcieLaneNum ; lane++)
    {
        MEM_CLR(&Lane_Descriptor, sizeof(Lane_Descriptor_t));
        HalPcie_DumpEom(printf, NULL, lane, 0, 1, 1, Quality, &Lane_Descriptor, DesBuffAddr);

        NROWS = (uint32_t)Lane_Descriptor.NROWS;
        NCOLS = (uint32_t)Lane_Descriptor.NCOLS;

        //padding
        Padding_Size= ALIGN_CEIL((NROWS * NCOLS), 4);
        SumLogSize = SumLogSize + Padding_Size + sizeof(Lane_Descriptor_t);
        D_PRINTF("[debug] Padding_Size:%x\n", Padding_Size);
        if(NROWS > MAXLR)
        {
            MAXLR = NROWS;
        }

        if(NCOLS > MAXTB)
        {
            MAXTB = NCOLS;
        }


        DesBuffAddr = (uint8_t*)((uint8_t*)DesBuffAddr + Padding_Size + sizeof(Lane_Descriptor_t));

        //Check Abort or not
        if(smEomAbort == TRUE)
        {
            smEomAbort = FALSE;
            return;
        }
    }

    //MsgPcieEye.opcode = cAdminOpPcieEyeScan;
    MsgPcieEye.RS = SumLogSize + sizeof(EOM_Heard_t);
    MsgPcieEye.ODP_P = TRUE;
    MsgPcieEye.ODP_V = FALSE;
    MsgPcieEye.LSPFC = (MsgEye->Action << 2) | (MsgEye->Quality);
    MsgPcieEye.LSIC = MsgEye->Target;
    MsgPcieEye.MAXTB = MAXTB;
    MsgPcieEye.MAXLR = MAXLR;
    MsgPcieEye.EDG = TRUE;
    MsgPcieEye.DS = 4;
    MsgPcieEye.pCallBack = MsgEye->pCallBack;

    SYSINFO->d.LogInfo.d.EOM_LOG.EOM_Gen_cnt += 1;
    if(SYSINFO->d.LogInfo.d.EOM_LOG.EOM_Gen_cnt > 0xff)
    {
        SYSINFO->d.LogInfo.d.EOM_LOG.EOM_Gen_cnt = 0;
    }
    MsgPcieEye.Cnt =  SYSINFO->d.LogInfo.d.EOM_LOG.EOM_Gen_cnt;
    result = HostProtocol_SendIpccMsg(cHpAd_SqAdminStatus, (IpcAdminStatusEntry_t *)&MsgPcieEye, sizeof(IpcAdminStatusEntry_t));
    if(result != cEcNoError)
        Debug_Log(cLogHost, cLogAllLevels, ("Error result:%d\n", result));

    gAdminWaitMsg = 0x0;
    gHostEomActive = FALSE;
}


static uint8_t Check_CIABM(void)
{
    uint32_t idx;
    for (idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
    {
        if(rNvmeBitmap.CIABM[idx] != 0)
        {
            return FALSE;
        }
    }
    return TRUE;
}

#if CO_SUPPORT_PCIE_EYE_SCAN
ATTR_ALWAYS_INLINE void Host_AdminCmdWait(void)
{
    if(gAdminWait != TRUE)
    {
        return;
    }

    IpcAdminCmdEntry_t *pAdminCmd;
    pAdminCmd = (IpcAdminCmdEntry_t *)&gAdminWaitMsg;
    if(pAdminCmd->internal.opc == cIpcOpcPcieEyeScan)
    {
        if(smEomAbort == FALSE)
        {
            PcieEyeScan((IpcAdminCmdEntry_t *)pAdminCmd);
        }
        else if(smEomAbort == TRUE)
        {
            gAdminWaitMsg =  0x0;
        }
        gAdminWait = FALSE;
    }

}
#endif



//-----------------------------------------------------------------------------
/**
    @brief Print debug information

    @param[in]  None

    @return     N/A
**/
//-----------------------------------------------------------------------------
void PrintDebugInfo(void)
{
    Debug_Log(cLogCommon, cLogInfo,("status addr(0x%X)\n", &rNvmeController.queueStatus));
    Debug_Log(cLogCommon, cLogInfo,("msix addr(0x%X)\n", &rNvmeController.msix));
    Debug_Log(cLogCommon, cLogInfo,("cmdPrp addr(0x%X)\n", &rNvmeController.cmdPrp));
    Debug_Log(cLogCommon, cLogInfo,("currentPrp addr(0x%X)\n", &rNvmeController.currentPrp));
    Debug_Log(cLogCommon, cLogInfo,("currentPrp addr(0x%X)\n", &rNvmeController.nextPrp));
    Debug_Log(cLogCommon, cLogInfo,("fidMapping addr(0x%X)\n", &rNvmeController.fidMapping));
    Debug_Log(cLogCommon, cLogInfo,("hmbCntCnfg addr(0x%X)\n", &rNvmeController.hmbCntCnfg));
    Debug_Log(cLogCommon, cLogInfo,("namespaceInfo addr(0x%X)\n", &rNvmeController.namespaceInfo));
    Debug_Log(cLogCommon, cLogInfo,("msixPba addr(0x%X)\n", &rNvmeController.msixPba));
    Debug_Log(cLogCommon, cLogInfo,("queueReg addr(0x%X)\n", &rNvmeController.queueReg));
    Debug_Log(cLogCommon, cLogInfo,("queue CAM addr(0x%X)\n", &rNvmeController.qCam));
    Debug_Log(cLogCommon, cLogInfo,("IV CAM addr(0x%X)\n", &rNvmeController.ivCam));
}

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
void Host_OPCLatencyMonitorOneTimeInit()
{
    if(!SYSINFO->d.LogInfo.d.AfterFirtBoot){
        HostLatencyMonitor.LatencyMonitorFeatureStatus                      = 0x07;
        HostLatencyMonitor.ActiveThresholdA                                 = LATENCY_MONITOR_THRAINIT;
        HostLatencyMonitor.ActiveThresholdB                                 = LATENCY_MONITOR_THRBINIT;
        HostLatencyMonitor.ActiveThresholdC                                 = LATENCY_MONITOR_THRCINIT;
        HostLatencyMonitor.ActiveThresholdD                                 = LATENCY_MONITOR_THRDINIT;
        HostLatencyMonitor.ActiveLatencyConfig                              = LATENCY_MONITOR_CONFIGINIT;
        HostLatencyMonitor.ActiveLatencyMinimumWindow                       = LATENCY_MONITOR_MINIMUMWINDOWINIT;
        HostLatencyMonitor.DebugLogTriggerEnable                            = LATENCY_MONITOR_TRIGGERINIT;
        memset(HostLatencyMonitorLog.ActiveBucketStamp,U8_MAX,sizeof(uint64_t)*8);
        HostLatencyMonitorLog.DebugLogLatencyStamp                          = U64_MAX;
        memset(HostLatencyMonitorFlushLog.ActiveBucketStamp,U8_MAX,sizeof(uint64_t)*4);
        HostLatencyMonitorFlushLog.DebugLogLatencyStamp                     = U64_MAX;
    }else{
        HostLatencyMonitor.LatencyMonitorFeatureStatus                      = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.LatencyMonitorFeatureStatus;
        HostLatencyMonitor.ActiveThresholdA                                 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdA;
        HostLatencyMonitor.ActiveThresholdB                                 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdB;
        HostLatencyMonitor.ActiveThresholdC                                 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdC;
        HostLatencyMonitor.ActiveThresholdD                                 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdD;
        HostLatencyMonitor.ActiveLatencyConfig                              = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatencyConfig;
        HostLatencyMonitor.ActiveLatencyMinimumWindow                       = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatencyMinimumWindow;
        HostLatencyMonitor.DebugLogTriggerEnable                            = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogTriggerEnable;
        //HostLatencyMonitor.ActiveBucketStampUnit = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveBucketStampUnit;
        /*HostLatencyMonitorLog.ActiveCounter.ActiveBucketWriteCounter0       = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketWriteCounter0;
        HostLatencyMonitorLog.ActiveCounter.ActiveBucketWriteCounter1       = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketWriteCounter1;
        HostLatencyMonitorLog.ActiveCounter.ActiveBucketWriteCounter2       = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketWriteCounter2;
        HostLatencyMonitorLog.ActiveCounter.ActiveBucketWriteCounter3       = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketWriteCounter3;
        HostLatencyMonitorLog.ActiveCounter.ActiveBucketDeAllocTrimCounter0 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketDeAllocTrimCounter0;
        HostLatencyMonitorLog.ActiveCounter.ActiveBucketDeAllocTrimCounter1 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketDeAllocTrimCounter1;
        HostLatencyMonitorLog.ActiveCounter.ActiveBucketDeAllocTrimCounter2 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketDeAllocTrimCounter2;
        HostLatencyMonitorLog.ActiveCounter.ActiveBucketDeAllocTrimCounter3 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketDeAllocTrimCounter3;
        HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp0           = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketWriteStamp0;
        HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp1           = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketWriteStamp1;
        HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp2           = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketWriteStamp2;
        HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp3           = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketWriteStamp3;
        HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp0     = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketDeAllocTrimStamp0;
        HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp1     = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketDeAllocTrimStamp1;
        HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp2     = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketDeAllocTrimStamp2;
        HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp3     = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketDeAllocTrimStamp3;
        HostLatencyMonitorLog.ActiveBucketStampUnit                         = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveBucketStampUnit;
        HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency0       = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketWriteLatency0;
        HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency1       = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketWriteLatency1;
        HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency2       = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketWriteLatency2;
        HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency3       = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketWriteLatency3;
        HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency0 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketDeAllocTrimLatency0;
        HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency1 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketDeAllocTrimLatency1;
        HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency2 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketDeAllocTrimLatency2;
        HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency3 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketDeAllocTrimLatency3;*/
        MEM_COPY(&HostLatencyMonitorLog, &SYSINFO->d.LogInfo.d.HostOPCLatencyMonitor, sizeof(HostOPCLatencyMon_LOG));
        MEM_COPY(&HostLatencyMonitorFlushLog, &SYSINFO->d.LogInfo.d.HostOPCLatencyMonitorFlush, sizeof(HostOPCLatencyMonFlush_LOG));

    }
}
#endif
