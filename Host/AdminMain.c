//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief M7 Core0 test APIs source file.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_CODE_DRAM

#include "HalApb.h"
//#include "FiberScheduler.h"
#include "RegAxiMon.h"
#include "HalAxiMonitor.h"
#include "HalTimer.h"
#include "HalNvmeController.h"
#include "HalPcieLink.h"
#include "HalNvmeCreg.h"
#include "HalNvmeBsrm.h"
#include "HalNvmeCsrm.h"
#include "HalNvmeQArb.h"
#include "HalNvmeStsm.h"
#include "HalNvmeDatm.h"
#include "HalNvmeCmdf.h"
#include "HalNvmeDump.h"
#include "HalNvmePktm.h"
#include "HalPcieIrq.h"
#include "HalNvmeCent.h"
#include "MemoryMapM7.h"
#include "AutoInit.h"
#include "FirmwareConfig.h"
#include "MemIo.h"
#include "Timer.h"
#include "Pcie.h"
#include "Ipc.h"
//#include "Fio.h"
#include "DeviceDataFormat.h"
#include "NvmeIrq.h"
#include "Host.h"
#include "NvmeIdentify.h"
#include "AdminProcessorIpc.h"
#include "NvmeAdminCommands.h"
#include "NvmeCmds.h"
#include "NvmeFwia.h"
#include "NvmeMrq.h"
#include "NvmeNamespaceManagement.h"
#include "NvmeSramData.h"
//#include "Raid.h"
#include "NvmeFeatures.h"
#include "Monitor.h"
#include "NvmeError.h"
#include "NvmeReset.h"
#include "State.h"
//#include "NvmeMi.h"
#include "NvmeSubsystem.h"
#include "HalIrqNvic.h"
//#include "PcieVdmIrq.h"
//#include "TestTimer.h"

#include "SharedVarsApi.h"
#include "SharedVarsSoc.h"
#include "HostAdminVar.h"
#include "WarmBootStatistics.h"
#include "AdminProcessorIpc.h"
#include "NvmeDirective.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#include "NvmeSRSVendorCmd.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "NamingRule.h"
#include "NvmeAsynchronousEventRequest.h"
#include "NvmeGetLogPage.h"
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
#include "PersistentEventLog.h"
#endif
#include "ErrorInformationLog.h"
#include "Telemetry.h"
#include "NvmeSanitize.h"
#include "NvmeMiReceive.h"
#include "IdlePowerDown.h"
#include "DebugDumpMain.h"

#include "RegPcie.h"
#if CO_SUPPORT_VIRTUALIZATION
#include "NvmeVirtualization.h"
#endif

#include "HalIrqNvic.h"
#include "HalPmu.h"
#include "NvmeDirective.h"
#include "NvmeFirmware.h"

#include "TraceLogRecord.h"
#include "NvmeDeviceSelfTest.h"
#include "RegPcieVfX4.h"
#include "TeleInfo.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define SSD_TABLE_READY                     (BIT(0))
#define CAPACITY_READY                      (BIT(1))
#define SYSINFO_READY                       (BIT(2))
#define ADMIN_INIT_READY                    (SSD_TABLE_READY|CAPACITY_READY|SYSINFO_READY)

#define REMAP_BUFFER_SIZE                   (4 * KBYTE)
#define PCIE_FEATURE_CHANGE_INVALID         (0xFF)
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static void    StartTask(void);
static void    ServiceLoop(void);
static Error_t RequestCapacity(void);
static void    HostAdmin_OneTimeInit(void);
static void    NvmeResetHandling(void);
static void    NvmeLbaFormatInit(void);
static void    InitMemories(void);
static void    NvmeOneTimeInit(InitBootMode_t initBootMode);
static void    InitControllerRegisters(uint32_t funId, bool cmbEnable, bool pmrEnable);
static void    NvmeWrapperInit(void);
static void    EnableCmbCap(bool enable);
static void    Admin_CheckCoreIdle(void);

static Error_t SetNvmeDstrdForAllFunId(NvmeDoorBellStrideSize_t nvmeDstrd);
static void    ClearNsConfiguration(void);
static Error_t SendClrNsInfo(void);
static Error_t RequestSupportedIoCmdBitmap(void);
static void    NvmeCmdAbortInit(void);
static Error_t RequestSsdTableCfg(void);
static void    UartEnablePmr(bool enable);
static void    Nvme_DeleteAllSqCq(uint32_t funId, uint8_t sQueue);
static void    Nvme_CentralControlClearInterrupt(NvmeCentralInterrupt_t intrId, NvmeCentralHostInterruptSel_t intInfoSel);
static uint32_t GetCcEnableSetPort(const uint32_t *pIntInfo);
uint32_t Nvme_GetNumberOfSupportFunc(void);
#if CO_SUPPORT_VIRTUALIZATION
uint32_t Nvme_GetNumberOfQueuePerFunc(uint32_t funId, bool IsVIResource);
#else
uint32_t Nvme_GetNumberOfQueuePerFunc(void);
#endif
#if CO_SUPPORT_LOGPAGE_SMART
Error_t BackupHostSmart(void);
void NvmeCmd_SmartTimeoutDone(void);
#endif
#if UNC_TABLE_ENABLE
Error_t BackupUncTbl(void);
#endif
void NvmeCmd_AdminHandleMiscEvent(void);
void AdminSystemRdy(uint8_t ready);

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
void PLP_BackupLatencyMonitorAdmin(void);
#endif
void Admin_TelemetryNvmeInit(void);
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
uint8_t HostAdminTaskStack[3072] ATTR_ALIGNED(16);     ///< Stack and TCB for Host task


HalFwQueueMgr_t* gNvmeFwiaSq[cNvmeFwiaNumberOfAdSq];
HalFwQueueMgr_t* gNvmeFwiaCq[cNvmeFwiaNumberOfAdCq];

uint32_t         gSocRevision = 0;
static uint32_t  systemRdy = 0;        ///< BIT(0) - SSD table ready
uint8_t          gAdminWaitSysinfoDone = FALSE;
                                       ///< BIT(1) - Capacity ready
DRAM_DATA  NvmeIfMgr_t      gNvmeIfMgr = {0};     ///< NVMe I/F protocol and command service manager
DRAM_DATA  NsMgrInfo_t      gNsMgr = {0};

DRAM_DATA  AdminMiscInfo_t  gAdminMiscInfo;

NfInfo_t         gNfInfo;
uint8_t          gHostCmbEnable = 0;   // SRS_NVMeSpec 0.8.0

bool             gPmrFeatureEnable = false;        //pmr feature is enabled by uart
uint32_t         gPmrRegionSize = PMR_REG_SIZE; //8 * MBYTE;
PcieBarIndx_t    gPmrBarIdx = cPcieBar5;

uint8_t          gNextPcieFeatureSelect = PCIE_FEATURE_CHANGE_INVALID;
LinkHeadTail_t   gStatePauseCtxQueue;  ///< Admin pending state machine list
uint32_t         gIdleCount;
uint32_t         gSanitizeInit = FALSE;
bool             gIdleFlag;

static uint8_t   gXorInitCount = 0;


uint32_t         gAdminMsgBMP = ADMIN_IPCC_REQ_MASK;
uint32_t         gAdminMsgCnt = ADMIN_IPCC_MSG_COUNT;
IPCCHp2Ad_t      gAdminMsg[ADMIN_IPCC_MSG_COUNT] = {0};
uint8_t          gAdminQHead[cAdmQueueCount]  = {0};
uint8_t          gAdminQTail[cAdmQueueCount]  = {0};
uint8_t          gAdminQcnt[cAdmQueueCount]   = {0};
uint8_t          gAdminQueue[cAdmQueueCount][ADMIN_IPCC_MSG_COUNT] = {0};
uint8_t          gXferMap[ADMIN_MAX_CMD_CNT];
uint8_t          gXferCount = 0;
uint16_t         gADCmdCnt = 0;

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern uint32_t  gFuncEnMaskOfPort0[FUNCEN_FLAG_ARRAY_SIZE];
extern uint32_t  gFuncEnMaskOfPort1[FUNCEN_FLAG_ARRAY_SIZE];

extern const WarmBootStsTable_t cWarmBootStsTagAdmin[];
extern const WarmBootFuncTbl_t gAdminWarmBootStore[cAdminBackUp_NumberOfTypes];
extern const WarmBootFuncTbl_t gAdminWarmBootLoad[cAdminBackUp_NumberOfTypes];

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
extern tOPCLatencyMon_LOG gAdminOPCLatencyMonitorlog;
extern tOPCLatencyMonFlush_LOG gAdminOPCLatencyMonitorFlushlog;
extern TimerTick_t LatencyMonStartTick;
extern TimerTick_t LatencyMonFlushStartTick;
#endif

#if CO_SUPPORT_VIRTUALIZATION
extern uint32_t funcVQChangeFlag[];
extern uint32_t funcVIChangeFlag[];
#endif
extern uint32_t pcieError[NUMBER_OF_HW_PCIE_PORT][TotalErr];
//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------
extern void HostAdmin_ProcessIpcMessage(void);
extern void NvmeCmd_ProcessCommandTransferDone(void);
extern void NvmeCmd_ProcessPendingList(void);
extern bool NvmeCmd_CheckDeleteSqComplete(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_AdminCmdProcess(void);
extern bool NvmeCmd_CheckFormatComplete(HostAdminCmdCtx_t* pCmdCtx);
extern void NvmeCmd_SetFeatures_Init(uint8_t init);
extern void Core_SmartOneTimeInit(void);
#if CO_SUPPORT_LOGPAGE_SMART
extern Error_t Send_Smart_Ipcc(uint8_t smart_option, uint8_t rae);
#endif
#if CO_SUPPORT_DEVICE_SELF_TEST
extern void NvmeDeviceSelfTestInit(void);
extern void DSTOperationTimer(void);
#endif
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
extern void Core_OPCLatencyMonitorOneTimeInit();
#endif
#if CO_SUPPORT_NVME_MI
extern void NvmeMi_OutBandSetCHDS(uint32_t funId, CHSCF_Type_t flag);
#endif
//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
 * @Brief Host Admin Core ont time initialization
 *
 * @param[in ]  N/A
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------

IDS_CODE void HostAdmin_EnableIrq(void)
{
    HalIrqNvic_Enable(cIrqPerstFalling0);
    HalIrqNvic_Enable(cIrqPerstRising);
    HalIrqNvic_Enable(cIrqPciePort0);
    HalIrqNvic_Enable(cIrqPciePort1);
    HalIrqNvic_Enable(cIrqPerstFalling1);
    // HalPmu_CtrlGpioIntr(ENABLE, 0);
    // HalCpu_EnableIrq();
}

IDS_CODE static void HostAdmin_IrqHandle(uint32_t param)
{
    // D_PRINTF("[ADMN] IRQ Handle\n");
    HalIpcc_ClearIrq(_CLUSTER_, _CORE_, IPCC_IRQ_CMDCOMPTLT);
    if (PLP_CHECK_STATUS(PLP_DISCHARGE) && (smPlpCoreStat[CPU_FUNC_HOST_MAIN] == TRUE))
    {
        // D_PRINTF("[ADMN] IRQ Dump\n");
        #if (PLP_FAIL_FACTOR)
        DebugDump_PlpExDump();
        #endif
        BEGIN_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
        smPlpExceptionDumpBmp |= BIT(_CPU_FUNC_);
        END_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
    }
}

IDS_CODE static void HostAdmin_OneTimeInit(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    InitBootMode_t initBootMode = pFwCfg->bootMode;
    // bool timeout = FALSE;

    systemRdy = 0;
    gSocRevision = HalApb_GetRevision();

    smNvmeIfMgrAddrR8 = DDR_AXI_M72R8((uint32_t)(&gNvmeIfMgr));
    // Debug_Log(cLogCommon, cLogInfo, ("[COMMIT] smNvmeIfMgrAddrR8 R8 | M7 : %x | %x\n", smNvmeIfMgrAddrR8, (uint32_t)&gNvmeIfMgr));

    /// Apply the same doorbell stride value to all controller
    if (SYSINFO->d.Header.d.MainHeader.d.dwTag == SI_TAG_SYSINFO)
    {
        SetNvmeDstrdForAllFunId(SYSINFO->d.NVMeData.d.Feature.doorbellStride & 0xF);
    }
    /// Set up Admin core IPCC queues.
    HostAdmin_InitIpccQueue();
    HalIrqNvic_SetPriority(cIrqIpccInt0, cIrqPriorityLevel0);
    HalIrqNvic_RegisterIrqHandler(cIrqIpccInt0, HostAdmin_IrqHandle, ENABLE);
    SET_INIT_BMP(cInitBmpAdmIpc);

    NvmeOneTimeInit(initBootMode);
    SET_INIT_BMP(cInitBmpAdmNvme);

    //Debug_Log(cLogCommon, cLogInfo, ("Encrypt Enable!\n"));
    // Init Ehsm for encryption
    //DataEncryption_Init();

    Debug_Log(cLogCommon, cLogInfo, ("NvmeLbaFormatInit stack|%x\n", HalCpu_GetStackPointer(0)));
    //2. NVMe LBAF intialzaition
    NvmeLbaFormatInit();
    SET_INIT_BMP(cInitBmpAdmLbaFormat);

#if (METADATA_FUNC_SUPPORT == TRUE)
    uint32_t* pDatmZcPi = (uint32_t*)&rNvmeDatm.datmZcPi[0];
    MEM_SET(pDatmZcPi, DWORD_MASK, sizeof(uint32_t));
#endif


    //Nvme Ax Monitor wrapper setup
    NvmeWrapperInit();
    SET_INIT_BMP(cInitBmpAdmNvmeWrapper);

    NvmeCmd_AdminCtxOneTimeInit();
    if (initBootMode == cInitBootFwUpdated || initBootMode == cInitBootRecovery)
    {
        Pcie_Reboot();
    }
    else
    {
    // Init PCIe interrupt
    Pcie_IntrInit();
    }
    SET_INIT_BMP(cInitBmpAdmPcieInt);

    if (FWIA_EN)
    {
        bool bTimeout = false;
        do
        {
            Mrvl_WaitUntil((gNvmeFwiaSig == NVME_FWIA_SIG), 160000 * 1000, &bTimeout);
            if (bTimeout)
            {
                Debug_Log(cLogCommon, cLogError, ("FWIA init Timeout\n"));
            }
        } while (bTimeout);

        gNvmeFwiaCq[cNvmeFwiaAdminCmdCq] = NvmeFwia_InitStandaloneCq(cAdminCmdCq, sizeof(NvmeFwAdmCmd_t) / 4, 8);
        Nvme_InitManualRequestQueuePair(cNvmeFwiaAdminCompletionQueue);
    }
    SET_INIT_BMP(cInitBmpAdmCTX);

    NvmeCmd_RegisterAdmin();
    SET_INIT_BMP(cInitBmpAdmREG);

    // Init Admin state machine list
    SlInit(&gStatePauseCtxQueue);

    /// Start IPCC engine
    Ipc_OneTimeInit();
    SET_INIT_BMP(cInitBmpAdmIPCC);

    //Request Write Cache information
    //RequestWriteCacheCfg();
    NvmeCmd_EnableWriteCache(0, WRITE_CACHE);

    HalNvme_StsmEnableCcbm(FALSE);
    HalNvme_StsmEnableCcFifo(FALSE);
    HalNvme_DatmEnableDtdFifo(TRUE, TRUE, TRUE);

    // HalNvme_StsmEnableCcFifo(true);
    // HalNvme_DatmEnableDtdFifo(FALSE, FALSE, FALSE);
    // HalNvme_DatmEnableDtdFifo(true, true, true);
    HalNvme_DatmEnableReadEngineDualPort((pFwCfg->pcieFeatureSelect == cDualPort)? TRUE: FALSE);
    SET_INIT_BMP(cInitBmpAdmDualPort);

	// Wait Until IPCC is Enabled
    if (!HalIpcc_IsEnabled())
    {
        Debug_Log(cLogErrorLog, cLogError, ("IPC NotRdy\n"));
        while (!HalIpcc_IsEnabled());
    }

    NvmeCmd_AllocXferInfoBuff();

    // Setup device capacity
    RequestCapacity();

    // Request SSD Table information
    RequestSsdTableCfg();

    //Request Supported Io command bitmap
    RequestSupportedIoCmdBitmap();

    // Mrvl_WaitUntil((CHK_INIT_BMP((CPU_FUNC_EXTRA_MAIN), cInitBmpExtraAes)), 160000 * 1000, &timeout);
    // if (timeout)
    // {
    //     Debug_Log(cLogCommon, cLogError,("Extra AES Init TO\n"));
    //     ASSERT(FALSE);
    // }
    NvmeFwia_Enable(FWIA_EN);
    SET_INIT_BMP(cInitBmpAdmFWIA);

    //Process Flc Initial setting IPC commands for raid
    //Raid_PopFlcInfoMessage();

    AplNamingRule_OneTimeInit();

    NvmeCmdAbortInit();
    SET_INIT_BMP(cInitBmpAdmCmdAbort);

    //Init NVMe reset resource.
    Asynchronous_Reset(cHAsyncWait, TRUE, 0);
    NvmeReset_Init();
    SET_INIT_BMP(cInitBmpAdmNvmeRst);

    MEM_SET(gXferMap, BYTE_MASK, sizeof(uint8_t) * ADMIN_MAX_CMD_CNT);


    // for (uint32_t i = 0; i < 16; i++)
    // {
    //     // //uint32_t idx = i;
    //     // if (i == 0)
    //     // {
    //     //     HalNvme_BsrmResevedSetCirbm(i);
    //     // }
    //     // else
    //     // {
    //     //     uint32_t idx = i%32;

    //     //     if (idx == 0)
    //     //     {
    //     //         {
    //     //             HalNvme_BsrmResevedSetCirbm(i);
    //     //         }
    //     //     }
    //     // }
    // rNvmeBitmapW1s.CIRBM[i] = BIT(0);
    // rNvmeBsrm.bsrmCirbmCntInc.b.INCNUM = 1;

    // D_PRINTF("SetCirbm %d 0x%8x\n", i, rNvmeBitmapW1s.CIRBM[i]);

    // }


    //Init NVMe-MI
    //NvmeMi_OneTimeInit();

    //Directive Manager Init
    DirectiveMgr_Init();
    AplTelemetry_OneTimeInit();

#if CO_SUPPORT_NVME_MI
    if (initBootMode == cInitBootCold || initBootMode == cInitBootColdFAMode)
    {
        NvmeMiReceive_Init();
    }
#endif

#if (DEBUGDUMP_ENABLE == TRUE)
    DebugDumpMain_OneTimeInit();
#endif



    WarmBoot_OneTimeInit(gAdminWarmBootLoad, gAdminWarmBootStore, cWarmBootStsTagAdmin, cAdminBackUp_NumberOfTypes, initBootMode);
    if(initBootMode == cInitBootFwUpdated || initBootMode == cInitBootRecovery)
    {
        WarmBoot_LoadFromStaticArea(_CPU_FUNC_);
    }

    if (initBootMode == cInitBootFwUpdated || initBootMode == cInitBootRecovery)
    {
        //HostAdmin_EnableIrq();
        // Init PCIe interrupt
        Pcie_IntrInit();

        Debug_Log(cLogCommon, cLogInfo, ("%s initBootMode=%d bootState=%d\n", __FUNCTION__, initBootMode, pFwCfg->bootState));

        if (pFwCfg->bootState == BOOT_FW_STATE_NOW)
        {
            gNvmeIfMgr.bootNewFwState = BOOT_FW_STATE_IMMED_READY;
        }
        // pFwCfg->bootMode = 0;
        // pFwCfg->bootState = 0;
        // pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
    }

#if CO_SUPPORT_LOGPAGE_SMART
    WCTEMP = _nvmeIdentifyController.WCTEMP;
    CCTEMP = _nvmeIdentifyController.CCTEMP;
    Send_Smart_Ipcc(SMART_INIT_ADDR, 1);
#endif
    TeleInfo_OneTimeInit();
    gIdleCount    = 0;
    gIdleFlag     = TRUE;
    smIdentifyFpi = 100;

    NvmeCmd_FW_Download_Init();
    smNvmeErrorCode = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&gNvmeDatmErrorMsg[0]);
}
#if 0
//-----------------------------------------------------------------------------
/**
 * @Brief Continus to dump function id table content in a time period
 *
 * @param[in ]  num: entry number need to be dumped  timeInSec : time period in second
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------
void VfThruDump(uint32_t num, uint32_t timeInSec)
{
    uint32_t interval = timeInSec * 1000; //continus dump time period in ms

    uint8_t i = 0;

    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();

    while(HalTimer_GetElapsedTimeMsec(lastTick) < interval)
    {
        for(i = 0; i < num; i++)
        {
            volatile NvmeFunctionIdReg_t* fidTlb = &rNvmeController.fidMapping[i];

            Debug_Log(cLogMonitor, cLogDebug, \
                        ("Elapsed time %u fid %u pid %u vfv %u vfn %u pfn %u then %u, maxDu %u minDu %u, curDu %u\n", \
                         HalTimer_GetElapsedTimeMsec(lastTick), i, fidTlb->PID, \
                        fidTlb->VFV, fidTlb->VFN, fidTlb->PFN, fidTlb->THEN, fidTlb->MaxDU, fidTlb->MinDU, fidTlb->CurDU));
        }
    }
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief Process Monitor Admin command.

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HostAdmin_ProcessMonitorCmd(IpcAdminCmdEntry_t* pAdminCmd)
{
    uint32_t opc = pAdminCmd->internal.msg[0];
    switch (opc)
    {
        case cMonCmdOpcNvmeCmb:
            Debug_Log(cLogHost, cLogInfo, ("%s %d CMB: %s\n", __FUNCTION__, pAdminCmd->internal.msg[1], pAdminCmd->internal.msg[1] ? "On" : "Off"));
            EnableCmbCap(pAdminCmd->internal.msg[1]);
            break;
        case cMonCmdOpcNvmePmr:
            Debug_Log(cLogHost, cLogInfo, ("%s %d Pmr: %s\n", __FUNCTION__, pAdminCmd->internal.msg[1], pAdminCmd->internal.msg[1] ? "On" : "Off"));
            UartEnablePmr(pAdminCmd->internal.msg[1]);
            break;
        case cMonCmdOpcNsMgr:
            Debug_Log(cLogHost, cLogInfo, ("%s %d NSMGR: %s\n", __FUNCTION__, pAdminCmd->internal.msg[1], pAdminCmd->internal.msg[1] ? "On" : "Off"));
            NvmeCmd_EnableNsMgr(pAdminCmd->internal.msg[1]);
            break;
        case cMonCmdOpcSriov:
            Debug_Log(cLogHost, cLogInfo, ("%s %d SRIOV: %s\n", __FUNCTION__, pAdminCmd->internal.msg[1], pAdminCmd->internal.msg[1] ? "On" : "Off"));
            NvmeCmd_EnableSriov(pAdminCmd->internal.msg[1]);
            break;
        default:
            Debug_Log(cLogHost, cLogWarning, ("Invalid request, opc=%X\n", opc));
            break;
    }
}

//-----------------------------------------------------------------------------
/**
   @brief Setup the device capacity after Admin Core get device capacity

   @param[in]   pIpcEntry    pointer to Ipc entry

   @return      N/A
 **/
//-----------------------------------------------------------------------------
IDS_CODE void NvmeCmd_PresetWriteCache(bool wcEnable)
{
    NvmeHwIoCmdDw0_t wrDw0, wrDw1;
    NvmeHwIoCmdDw0_t rdDw0, rdDw1;
    HalNvme_CmdfGetPresetContentFromRegister((uint32_t *)&wrDw0.all, (uint32_t *)&wrDw1.all, (uint32_t *)&rdDw0.all, (uint32_t *)rdDw1.all);
    //Todo: Need consider used case because normal fw always manual CQ and buffer mode.
    //wrDw0.b.WC = wcEnable ? 1 : 0;

    Debug_Log(cLogNvme, cLogInfo, ("Preset wr = (0x%x) rd = (0x%x) wc = (0x%x).\n", wrDw0.all, rdDw0.all, wcEnable));
    HalNvme_CmdfSetPresetContentFromRegister(wrDw0.all, wrDw1.all, rdDw0.all, rdDw1.all);
}

IDS_CODE void NvmeCmd_PresetWrRdRegister(void)
{
    NvmeHwIoCmdDw0_t wrDw0;
    NvmeHwIoCmdDw0_t rdDw0;

    wrDw0.b.RWMODE = 1;
    wrDw0.b.BWDONE = 0;
#if (WRITE_MANUAL_CQ == TRUE)
    wrDw0.b.CD     = 1;
#else
    wrDw0.b.CD     = 0;
#endif
    wrDw0.b.IT     = 0;
    wrDw0.b.MC     = 0;
    wrDw0.b.ZC     = 0;
    wrDw0.b.JU     = 1;
    wrDw0.b.RM     = 0;
    wrDw0.b.WM     = 1;
#if (BE_WRITE_DONE_EN == TRUE)
    wrDw0.b.WC     = 0;
#else
    wrDw0.b.WC     = ((WRITE_CACHE)? 1 : 0);
#endif
    wrDw0.b.WS     = 0;

    rdDw0.b.RWMODE = 0;
    rdDw0.b.BWDONE = 0;
    rdDw0.b.CD     = 0;
    rdDw0.b.IT     = 0;
    rdDw0.b.MC     = 0;
    rdDw0.b.ZC     = 0;
    rdDw0.b.JU     = 1;
    rdDw0.b.RM     = READ_MODE;
    rdDw0.b.WM     = 0;
    rdDw0.b.WC     = 0;
    rdDw0.b.WS     = 0;

    Debug_Log(cLogNvme, cLogInfo, ("Preset wr = (0x%x) rd = (0x%x).\n", wrDw0.all, rdDw0.all));
    HalNvme_CmdfSetPresetContentFromRegister(wrDw0.all, 0, rdDw0.all, 0);
    //HalNvme_CmdfSetPresetMode(cNvmeCmdfFromNsTable, cNvmeCmdfFromNsTable, nsPrstMsk.all);
}

IDS_CODE void NvmeCmd_CreateDefaultNs(uint64_t deviceCapacityInByte)
{
    uint32_t nsid0 = 0;
    DeviceDataFormatId_t formatId = DEFAULT_DEVICEDATA_FORMAT;    // Need to update
    uint64_t nsze;
    NvmeNamespacePreset_t nsPrstInfo; //(NvmeNamespacePreset_t) { .all = 0 };
    uint32_t numberOfSupportFunction = Nvme_GetNumberOfSupportFunc();
    NvmeNamespaceBaseLba_t baseLba;
    uint32_t funIndex;

    nsPrstInfo.b.LBAF      = (uint32_t)formatId;
    nsPrstInfo.b.MS        = cNvmeMetaDataDix;
    nsPrstInfo.b.PI        = cNvmeDataProtectionType1;
    nsPrstInfo.b.PIL       = cNvmeDpcFirstEightBytes;
    nsPrstInfo.b.RM        = READ_MODE;
    nsPrstInfo.b.WC        = 1;

    nsze = (uint64_t)(deviceCapacityInByte / DeviceDataFormat_GetLbaDataSize(formatId));

    if(DeviceDataFormat_GetAesEnableStatus(formatId) == 1)
    {
        baseLba.b.lba   = 0;
        baseLba.b.nsId1 = nsid0 + 1;  ///< NSID1 should use 1-based.
        // DataEncryption_MaesInit(nsid0, DEFAULT_ENCRYPTION_START_RANGE_INDEX, DEFAULT_ENCRYPTION_RANGE_COUNT, 0, nsze);
    }
    else
    {
       baseLba.all = 0;
    }
    if (nsPrstInfo.b.MS == cNvmeMetaDataDix)
    {
        HalNvme_ControllerSetNsInfo(nsid0, baseLba.all, nsze, CONVERT_TO_BLOCK_CNT_DIX(HOST_MDTS, formatId), 0, 1);
    }
    else
    {
        HalNvme_ControllerSetNsInfo(nsid0, baseLba.all, nsze, CONVERT_TO_BLOCK_CNT_DIF(HOST_MDTS, formatId), 0, 1);
    }
    for (funIndex = 0; funIndex < numberOfSupportFunction; funIndex++)
    {
        HalNvme_ControllerSetNamespaceOwner(nsid0, funIndex, true);
    }

    HalNvme_ControllerSetNsPreset(nsid0, nsPrstInfo);
    gNvmeIfMgr.NsMgr.allocatedNsCnt = 1;

    Debug_Log(cLogNvme, cLogInfo, ("Device Capacity [%X_%Xh] bytes,sizeHbu[%X_%Xh], Ready to service host commands...\n",
         (uint32_t)(deviceCapacityInByte >> 32), (uint32_t)deviceCapacityInByte, (uint32_t)(nsze >> 32), (uint32_t)nsze));

}

IDS_CODE void NvmeCmd_PresetDefaultNs(void)
{
    NvmeNamespacePreset_t nsPrstMsk = {0};
    nsPrstMsk.b.LBAF       = 0xF;
    nsPrstMsk.b.MS         = 1;
    nsPrstMsk.b.PI         = 0x7;
    nsPrstMsk.b.PIL        = 1;
    nsPrstMsk.b.RM         = 1;
    nsPrstMsk.b.WC         = 1;
    #if (METADATA_FUNC_SUPPORT == TRUE)
    HalNvme_CmdfSetPresetMode(cNvmeCmdfFromNsTable, cNvmeCmdfFromNsTable, nsPrstMsk.all); //not workable on R2.3, use the DW preset then.
    #else
    HalNvme_CmdfSetPresetMode(cNvmeCmdfFromNsTable, cNvmeCmdfFromRegister, nsPrstMsk.all); //not workable on R2.3, use the DW preset then.
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief  NVMe admin commands completion handling.

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void NvmeAdminCmdCompletePendingHandle(void)
{
    bool complete = 0;
    HostAdminCmdCtx_t* pCmdCtx = NULL;
    NvmeAdminCmd_t* pAdminCmd = NULL;

    pCmdCtx = NvmeCmd_PopCompletePendingList();
    if(pCmdCtx == NULL)
    {
        return;
    }
    //Debug_Log(cLogHostNonRw, cLogInfo,("----------------\n"));
    //Debug_DumpMemU32((uint32_t)pCmdCtx, sizeof(HostAdminCmdCtx_t));

    pAdminCmd = (NvmeAdminCmd_t*)pCmdCtx->adminCmd.ADW;
    switch(pAdminCmd->OPC)
    {
        case cDeleteIoSubmissionQueue:
            complete = NvmeCmd_CheckDeleteSqComplete(pCmdCtx);
            break;

        case cFormatNvm:
            complete = NvmeCmd_CheckFormatComplete(pCmdCtx);
            #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
            UpdatePersistentFormatCompletion(pCmdCtx);
            #endif
            break;
        case cSanitize:
            break;
        default:
            break;
    }

    if((complete) || (pCmdCtx->ctx.error))
    {
        NvmeCmd_AdminComplete(pCmdCtx, pCmdCtx->ctx.cmdId, &pCmdCtx->sdb, pCmdCtx->ctx.error);
        //MEM_FreeBuffer(pCmdCtx);
    }
    else if (pAdminCmd->OPC != cFormatNvm)
    {
        if (BA_TESTB_U32_L2M(gNvmeIfMgr.funcEnFlag, pCmdCtx->adminCmd.DW0.b.FID))
        {
            D_PRINTF("Drop the Admin command %x  cmccnt:%x  dw10:%x\n", gNvmeIfMgr.funcEnFlag[0],
                     gNvmeIfMgr.adminCmdCnt[pCmdCtx->adminCmd.DW0.b.FID], pAdminCmd->DW10);
            BEGIN_CS
            if (gNvmeIfMgr.adminCmdCnt[pCmdCtx->adminCmd.DW0.b.FID])
            {
                gNvmeIfMgr.adminCmdCnt[pCmdCtx->adminCmd.DW0.b.FID]--;
                gADCmdCnt--;
            }
            END_CS
            HalNvme_ReleaseCommand(false, (pCmdCtx->ctx.cmdId & INVALID_NVME_CID));
            BA_CLR_U32_L2M(gNvmeIfMgr.intCmdId, pCmdCtx->intCmdId);
            return;
        }
        NvmeCmd_PushCompletePendingList(&pCmdCtx->ctx.entry);
    }
}

//-----------------------------------------------------------------------------
/**
   @brief Setup the device capacity after Admin Core get device capacity

   @param[in]   pIpcEntry    pointer to Ipc entry

   @return      N/A
 **/
//-----------------------------------------------------------------------------
IDS_CODE static void SetupSsdTableCfg(void* pIpcEntry)
{
    IpcAdminStatusEntry_t* pAdminEntry = (IpcAdminStatusEntry_t*)pIpcEntry;
    NvmeSsd_t* ssdTbl;
    uint32_t   adminSsdIdx = 0;

    Debug_Log(cLogNvme, cLogAllLevels, ("[ADMIN] Setup SSD Table| SSDIdx[%X] BuffADDR[%X]\n", pAdminEntry->param1, pAdminEntry->param0));

    MEM_CLR(&gAdminCmdResMgr, sizeof(AdminCmdResMgr_t));
    ssdTbl      = (NvmeSsd_t*)(((pAdminEntry->param0) & 0x0FFFFFFF) | 0xD0000000);
    adminSsdIdx = pAdminEntry->param1;

    gAdminCmdResMgr.pAdminXferBuff      = (uint8_t*)((ssdTbl[adminSsdIdx].startAddress << 2) - HW_DDR_R8_ADDR + HW_DDR_M7_ADDR);
    gAdminCmdResMgr.cAdminXferBuffSize  = ((ssdTbl[adminSsdIdx].endAddress - ssdTbl[adminSsdIdx].startAddress + 1) << 2);
    gAdminCmdResMgr.cAdminSSDIdx        = pAdminEntry->param1;
    gAdminCmdResMgr.ssdTbl              = ssdTbl;

    Debug_Log(cLogNvme, cLogAllLevels, ("[ADMIN] Setup index|%X ADR base=0x%X IF=0x%X, start=0x%X end=0x%X\n", gAdminCmdResMgr.cAdminSSDIdx, ssdTbl, &ssdTbl[SSD_IF_START], ssdTbl[adminSsdIdx].startAddress, ssdTbl[adminSsdIdx].endAddress));
    Debug_Log(cLogNvme, cLogAllLevels, ("[ADMIN] Setup Admin SSD Addr|%X Size|%X\n" , (uint32_t)gAdminCmdResMgr.pAdminXferBuff, gAdminCmdResMgr.cAdminXferBuffSize));

    AdminSystemRdy(SSD_TABLE_READY);
    Debug_Log(cLogNvme, cLogInfo, ("Setup SSD Table...\n"));

}

//-----------------------------------------------------------------------------
/**
 * @Brief Request the device capacity from Admin Core to back end core
 *
 * @param[in ]  N/A
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------
Error_t RequestSsdTableCfg(void)
{
    Error_t result = cEcNoError;

    IpcAdminCmdEntry_t ipcAdminCmdEntry;

    MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly = 1,
        .pCallBack    = (IpcCallback_t)(&SetupSsdTableCfg),
        .internal.opc = cIpcOpcSetSsdTableInfo
    };

    result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    return result;
}

//-----------------------------------------------------------------------------
/**
   @brief Get Abort Bitmap after Admin Core get Abort bitmap from R8 Core

   @param[in]   pIpcEntry    pointer to Ipc entry

   @return      N/A
 **/
//-----------------------------------------------------------------------------
void GetAbortBitmapAddr(void* pIpcEntry)
{
    IpcAdminStatusEntry_t* pIpcAdminStatusEntry = (IpcAdminStatusEntry_t*)pIpcEntry;
    ClusterId_t clusterId = pIpcAdminStatusEntry->clusterId;
    CoreId_t coreId = pIpcAdminStatusEntry->coreId;

    ASSERT(cCluster2 > clusterId);// Only R8 cores use Abort bitmap, cluster 0, cluster 1

    gNvmeIfMgr.cmdAbortBitmapAddr[clusterId][coreId] = CONVERT_TCM_AXI_R8_TO_M7(pIpcAdminStatusEntry->param0);

    Debug_Log(cLogNvme, cLogDebug, ("Get Cluster = %X Core = %X Abort Bitmap Addr =%X\n", clusterId, coreId, pIpcAdminStatusEntry->param0));
}

//-----------------------------------------------------------------------------
/**
   @brief Setup the device capacity after Admin Core get device capacity

   @param[in]   pIpcEntry    pointer to Ipc entry

   @return      N/A
 **/
//-----------------------------------------------------------------------------
IDS_CODE static void SetupCapacity(void* pIpcEntry)
{
    IpcAdminStatusEntry_t* pIpcAdminStatusEntry = (IpcAdminStatusEntry_t*)pIpcEntry;
    // Use buffer address and Rsvd field to save device capacity
    uint64_t deviceCapacityInByte = MAKE_U64(pIpcAdminStatusEntry->param1, pIpcAdminStatusEntry->param0);
    IpcAdminStatusEntry_t* pEntry = NULL;
    bool bTimeout = false;

    Debug_Log(cLogNvme, cLogAllLevels, ("Get Device Capacity = %X_%X\n", pIpcAdminStatusEntry->param1, pIpcAdminStatusEntry->param0));


    gHostInfo.capacityInBytes = deviceCapacityInByte;

    MEM_COPY((void*)&gNfInfo, (void*)FirmwareConfig_GetNfinfoPtr(), sizeof(NfInfo_t));

    TRACELOG_RECORD_ERROR(cTrSysCapacityReady, &deviceCapacityInByte, 8);
    AdminSystemRdy(CAPACITY_READY);

}

//-----------------------------------------------------------------------------
/**
 * @Brief Request the device capacity from Admin Core to back end core
 *
 * @param[in ]  N/A
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------
static Error_t RequestCapacity(void)
{
    Error_t result = cEcNoError;

    IpcAdminCmdEntry_t ipcAdminCmdEntry;

    MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly = 1,
        .pCallBack    = (IpcCallback_t)(&SetupCapacity),
        .internal.opc = cIpcOpcRequestCapacity
    };

    Debug_Log(cLogNvme, cLogAllLevels, ("Send Admin req Capacity\n"));

    result = HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    return result;
}

//-----------------------------------------------------------------------------
/**
   @brief Admin SysInfo Sync

   @param[in]   pIpcEntry    pointer to Ipc entry

   @return      N/A
 **/
//-----------------------------------------------------------------------------
void AdminSysInfoSync(void* pIpcEntry)
{
    InitErrorInfoLogList();
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    InitPersistentEventLogList();
#endif

    Debug_Log(cLogCommon, cLogInfo, ("NvmeDeviceSelfTestInit\n"));
    #if CO_SUPPORT_DEVICE_SELF_TEST
    NvmeDeviceSelfTestInit();
    #endif

    //#if (CO_SUPPORT_SRS_KIOXIA_VUC)
    SRSVendorCmdInit();
    //#endif

    Debug_Log(cLogCommon, cLogInfo, ("Core_SmartOneTimeInit\n"));

#if CO_SUPPORT_LOGPAGE_SMART
    Core_SmartOneTimeInit();
#endif

    if(!SYSINFO->d.MiscData.d.FwSlot.bootFwSlot)
    {
        AsynchronousEventErrorStatus(0, cEcAerFirmwareImageLoadFail);
    }

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
    Core_OPCLatencyMonitorOneTimeInit();
#endif

    AdminSystemRdy(SYSINFO_READY);
}

//-----------------------------------------------------------------------------
/**
   @brief Admin System Rdy

   @return      N/A
 **/
//-----------------------------------------------------------------------------
void AdminSystemRdy(uint8_t ready)
{
    bool bTimeout = false;

    systemRdy |= ready;

    Debug_Log(cLogNvme, cLogInfo, ("AdminSystemRdy | systemRdy = %x | isMiFwCommit = %d\n", systemRdy, gNvmeIfMgr.isMiFwCommit));
    TRACELOG_RECORD_ERROR(cTrSysInfoReady, &ready, 1);

    if (systemRdy == ADMIN_INIT_READY)
    {
        bool timeout = FALSE;
        Mrvl_WaitUntil((CHK_INIT_BMP((CPU_FUNC_EXTRA_MAIN), cInitBmpExtraAes)), 160000 * 1000, &timeout);
        if (timeout)
        {
            Debug_Log(cLogCommon, cLogError,("Extra AES Init TO\n"));
            ASSERT(FALSE);
        }
        #if CO_SUPPORT_VIRTUALIZATION
        NvmeVirtualizationInit();
        #endif

        #if (SMALL_SIZE_TEST == DISABLE)
        if (smSysInfoM7->d.NVMeData.d.testCapSize == 0)
        {
            gHostInfo.capacityInBytes = smSysInfoM7->d.NVMeData.d.testCapSize = smHostCapSize;
        }
        else
        {
            smHostCapSize = gHostInfo.capacityInBytes = smSysInfoM7->d.NVMeData.d.testCapSize;
        }
        #endif

        HalNvme_CmdfSetMaxNsId(SUP_NUM_OF_NAMESPACES);
        if (NvmeCmd_IsNsMgrEnable())
        {
            //TODO: Sync Sysinfo Namespace Info
            //TODO: Check sysinfo namespace tag
            NvmeCmd_NvmespaceInit(gHostInfo.capacityInBytes);
        }
        else
        {
            NvmeCmd_CreateDefaultNs(gHostInfo.capacityInBytes);
            gNvmeIfMgr.NsMgr.allocatedNsCnt = 1;
        }
        SET_INIT_BMP(cInitBmpAdmNsInt);

        NvmeCmd_PresetWrRdRegister();
        NvmeCmd_PresetDefaultNs();

        //gNvmeIfMgr.ns[nsid0].status = cNvmeNamespaceStatusReady;

        Debug_Log(cLogNvme, cLogInfo, ("Device Capacity [%X_%Xh] bytes,unallocated [%X_%Xh] , Ready to service host commands...\n",
                                        (uint32_t)(gNvmeIfMgr.NsMgr.tNVMCap >> 32), (uint32_t)gNvmeIfMgr.NsMgr.tNVMCap, (uint32_t)(gNvmeIfMgr.NsMgr.uNVMCap >> 32), (uint32_t)gNvmeIfMgr.NsMgr.uNVMCap));
        TRACELOG_RECORD_INFO(cTrAdminSystemReady, &gNvmeIfMgr.NsMgr.tNVMCap, 8);

        UpdateIdentifyControllerData();

        //If Capacity Management is implemented, Nvme subsystem should distribute its capacity to domains
        NvmeSubsystemInit();

        Debug_Log(cLogCommon, cLogInfo, ("%s bootNewFwState|%d\n", __FUNCTION__, gNvmeIfMgr.bootNewFwState));

    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        if (gNvmeIfMgr.bootNewFwState == BOOT_FW_STATE_NONE)
        {
            uint8_t fwActivation = (SYSINFO->d.LogInfo.d.LogFlags.fwActFlag) ? cPersFwActive : cPersFwActiveNot;

            Debug_Log(cLogCommon, cLogDebug,("%s initBootMode=%1x\n", __FUNCTION__, initBootMode));
            UpdatePersistentResetEvent(0, fwActivation);
        }
        else
        {
            if (!rNvmeController.controller[0].CSTS.b.PP)
            {
                Debug_Log(cLogCommon, cLogDebug,("%s initBootMode=%1x\n", __FUNCTION__, initBootMode));
                UpdatePersistentResetEvent(0, cPersFwActive);
            }
            SYSINFO->d.LogInfo.d.LogFlags.fwActFlag = FALSE;
        }
    #endif


        if (gNvmeIfMgr.bootNewFwState == BOOT_FW_STATE_NONE)
        {
            NvmeCmd_SetFeatures_Init(TRUE);
        }
        else
        {
            Mrvl_WaitUntil((CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone) && CHK_INIT_BMP(CPU_FUNC_BUFF_MAIN, cInitBmpBuffInitDone)), 20*1000000, &bTimeout);
            if (bTimeout)
            {
                Debug_Log(cLogCommon, cLogError,("[CMD] Commit Timeout!!!\n"));
            }
        }

        if (gNvmeIfMgr.bootNewFwState == BOOT_FW_STATE_IMMED_READY)
        {
            HostAdminCmdCtx_t *pHostAdminCtx = &gHostAdminCmd[gNvmeIfMgr.bootNewFwCmdId];
            InitBootMode_t bootMode = FirmwareConfig_GetFirmwareConfigPtr(TRUE)->bootMode;

            if (bootMode == cInitBootRecovery)
            {
                Mrvl_WaitUntil((smDebugFeature.bootFinishBitMap == ALL_CPU_BOOT_FINISH), 20*1000000, &bTimeout);
                if (bTimeout)
                {
                    Debug_Log(cLogCommon, cLogError,("[DD] Recovery time out!!!\n"));
                    ASSERT(FALSE);
                }
            }
            Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s Complete cmdid:%x FuncEn:%x\n", (bootMode == cInitBootFwUpdated) ? "CA3":"Recovery", gNvmeIfMgr.bootNewFwCmdId, gNvmeIfMgr.funcEnFlag[0]));
            
            if (gNvmeIfMgr.isMiFwCommit)
            {
                Debug_Log(cLogNvme, cLogInfo,("[MI] isMiFwCommit, Ptype|%d\n", gMiAdminXferType));

                gNvmeIfMgr.isMiFwCommit = FALSE;

                extern HostAdminCmdCtx_t gMiAdminCmd[cMaxPortType];
                pHostAdminCtx = &gMiAdminCmd[gMiAdminXferType];
                TransferMiResp(pHostAdminCtx, NULL, 0x0);
            }
            else
            {
                NvmeCmd_AdminComplete(pHostAdminCtx, pHostAdminCtx->ctx.cmdId, &pHostAdminCtx->sdb, pHostAdminCtx->ctx.error);
            }
            
            rNvmeController.controller[0].CSTS.b.PP = 0;
            gNvmeIfMgr.bootNewFwState = BOOT_FW_STATE_NONE;

            #if CO_SUPPORT_NVME_MI
            NvmeMiReceive_SetCHDS(0, cCHSCF_FA);
            NvmeMi_OutBandSetCHDS(0, cCHSCF_FA);
            #endif

            // SharedVarApi_SetLedPattern(c50ms);
        }
        else if (gNvmeIfMgr.bootNewFwState == BOOT_FW_STATE_READY_RBT)
        {
            Debug_Log(cLogNvme, cLogInfo,("[ADM] CA1 Complete\n"));

            gNvmeIfMgr.bootNewFwState = BOOT_FW_STATE_NONE;

            #if CO_SUPPORT_NVME_MI
            NvmeMiReceive_SetCHDS(0, cCHSCF_FA);
            NvmeMi_OutBandSetCHDS(0, cCHSCF_FA);
            #endif
        }
        WarmBoot_ResetBootMode(cInitBootCold, BOOT_FW_STATE_NONE);
        gNvmeIfMgr.systemRdy = TRUE;
        gNvmeIfMgr.isCommitProc = FALSE;
        // Debug_Log(cLogNvme, cLogInfo,("[COMMIT] gNvmeIfMgr.isCommitProc release : %d\n", gNvmeIfMgr.isCommitProc));
    }

}

//-----------------------------------------------------------------------------
/**
   @brief Setup the device capacity after Admin Core get device capacity

   @param[in]   pIpcEntry    pointer to Ipc entry

   @return      N/A
 **/
//-----------------------------------------------------------------------------
IDS_CODE static void SetupWriteCache(void* pIpcEntry)
{
    if (pIpcEntry != NULL)
    {
        IpcAdminStatusEntry_t* pIpcAdminStatusEntry = (IpcAdminStatusEntry_t*)pIpcEntry;

        NvmeCmd_EnableWriteCache(pIpcAdminStatusEntry->param1, pIpcAdminStatusEntry->param0);
        NvmeCmd_PresetWriteCache(pIpcAdminStatusEntry->param0);
        Debug_Log(cLogNvme, cLogInfo, ("SetupWriteCache (0x%X)\n", pIpcAdminStatusEntry->param0));
    }
}

Error_t SendWriteCacheRequest(uint32_t fid, bool enable)
{
    Error_t result = cEcNoError;

    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly = 1,
        .pCallBack    = (IpcCallback_t)(&SetupWriteCache),
        .internal.opc = cIpcOpcWriteCacheInfo
    };
    ipcAdminCmdEntry.internal.msg[0] = cWriteCacheOpcSetInfo;
    ipcAdminCmdEntry.internal.msg[1] = enable | (fid << 16);

    result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    Debug_Log(cLogHostNonRw, cLogInfo,("Send write cache request(%X)(0x%X)\n", enable, result));

    return result;
}

//-----------------------------------------------------------------------------
/**
 * @Brief Request supported Io cmd Bitmap Ipc from Admin Core to Protocol core (common implementation)
 *
 * @param[in ]  N/A
 *
 * @return      Error code
 */
//-----------------------------------------------------------------------------
static Error_t RequestSupportedIoCmdBitmap(void)
{
    Error_t result = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminCmdEntry;
    uint32_t param;

    MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly = 1,
        .internal.opc = cIpcOpcRequestSupportedIoCmdBitmap,
    };

    param = CONVERT_DTCM_ADDR_M7C0_TO_R8((uint32_t)NvmeCmd_GetIoCmdInUseBitmapAddr()),
    MEM_COPY((void*)(&ipcAdminCmdEntry.internal.msg[0]), (void*)&param, sizeof(uint32_t));

    result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);

    return result;
}

//-----------------------------------------------------------------------------
/**
 * @Brief Init command Abort Resources
 *
 * @param[in]   N/A
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------
static void NvmeCmdAbortInit(void)
{
    uint32_t reqCoreNum = 1;
    Error_t result = cEcNoError;
    AdIpcSqId_t qId;

    IpcAdminCmdEntry_t ipcAdminCmdEntry;

    MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly = 1,
        .pCallBack    = (IpcCallback_t)(&GetAbortBitmapAddr),
        .internal.opc = cIpcOpcRequestIoCmdAbortBitmapAddr,
    };

    /*
    if (_MEDI_CORES_ != 0)
    {
        reqCoreNum = cAdminC0IpcToDp1 +1;
    }
    else
    {
        reqCoreNum = 0;
    }
    */

    for (qId = cAdHp_SqAdminStatus; qId < reqCoreNum; qId++)
    {
        /*
        if ((qId >= cAdminC0IpcToQos) && (qId <= cAdminC0IpcToBe3))
        {
            continue;
        }
        */
        result = HostAdmin_SendIpcMessage(qId, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);

        if (result != cEcNoError)
        {
            Debug_Log(cLogCommon, cLogError,("Request Io Cmd Abort Bitmap fail, qid =%X\n",qId));
        }
    }
}

//-----------------------------------------------------------------------------
/**
 * @Brief notify initial zone namespace data structure from admin core to pp core
 *
 * @param[in]  funId                      Function ID
 *
 * @return     NvmeDoorBellStrideSize_t   Doorbell stride size
                                          -cNvmeDoorBellStride4Byte      Doorbell stride is 4 Bytes
                                          -cNvmeDoorBellStride8Byte,     Doorbell stride is 8 Bytes
                                         - cNvmeDoorBellStride16Byte,    Doorbell stride is 16 Bytes
                                          -cNvmeDoorBellStride32Byte,    Doorbell stride is 32 Bytes
                                          -cNvmeDoorBellStride64Byte,    Doorbell stride is 64 Bytes
                                          -cNvmeDoorBellStride128Byte,   Doorbell stride is 128 Bytes
                                          -cNvmeDoorBellStride256Byte,   Doorbell stride is 256 Bytes
                                          -cNvmeDoorBellStride512Byte,   Doorbell stride is 512 Bytes
                                          -cNvmeDoorBellStride1024Byte,  Doorbell stride is 1 KBytes
                                          -cNvmeDoorBellStride2048Byte,  Doorbell stride is 2 KBytes
                                          -cNvmeDoorBellStride4096Byte,  Doorbell stride is 4 KBytes
                                          -cNvmeDoorBellStrideInvalid,   Doorbell stride Invalid
 */
//-----------------------------------------------------------------------------
NvmeDoorBellStrideSize_t GetNvmeDstrd(uint32_t funId)
{
    ASSERT(funId < NUMBER_OF_HW_FUNC);

    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);

    if ((funId) % 2 == 0)
    {
        return pFwCfg->nvmeDstrd[funId / 2] & 0xF;
    }
    else
    {
        return (pFwCfg->nvmeDstrd[funId / 2] & 0xF0) >> 4;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Set the Doorbell stride with target function to Firmware configuration.

    @param[in]  nvmeDstrd                  Doorbell stride size
                                           -cNvmeDoorBellStride4Byte      Doorbell stride is 4 Bytes
                                           -cNvmeDoorBellStride8Byte,     Doorbell stride is 8 Bytes
                                           -cNvmeDoorBellStride16Byte,    Doorbell stride is 16 Bytes
                                           -cNvmeDoorBellStride32Byte,    Doorbell stride is 32 Bytes
                                           -cNvmeDoorBellStride64Byte,    Doorbell stride is 64 Bytes
                                           -cNvmeDoorBellStride128Byte,   Doorbell stride is 128 Bytes
                                           -cNvmeDoorBellStride256Byte,   Doorbell stride is 256 Bytes
                                           -cNvmeDoorBellStride512Byte,   Doorbell stride is 512 Bytes
                                           -cNvmeDoorBellStride1024Byte,  Doorbell stride is 1 KBytes
                                           -cNvmeDoorBellStride2048Byte,  Doorbell stride is 2 KBytes
                                           -cNvmeDoorBellStride4096Byte,  Doorbell stride is 4 KBytes
                                           -cNvmeDoorBellStrideInvalid,   Doorbell stride Invalid or input parameter is invalid
    @param[in]  funId                      Function id

    @return     Error_t                    cEcNoError: Configure successful
                                           cEcInvalidParameter: The value of nvmeDstrd is not supported, or funId out of range
**/
//-----------------------------------------------------------------------------
static Error_t SetNvmeDstrd(NvmeDoorBellStrideSize_t nvmeDstrd, uint32_t funId)
{
    CHECK_DSTRD_RANGE(nvmeDstrd);
    CHECK_FID_RANGE(funId, cEcInvalidParameter);

    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);

    uint8_t org = pFwCfg->nvmeDstrd[funId/ 2];
    if (funId % 2 == 0)
    {
        org &= 0xF0;
        org |= (uint8_t)nvmeDstrd;
        pFwCfg->nvmeDstrd[funId / 2] = org;
    }
    else
    {
        org &= 0x0F;
        org |= (uint8_t)(nvmeDstrd << 4);
        pFwCfg->nvmeDstrd[funId / 2] = org;
    }

    pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Set the Doorbell stride for all functions to Firmware configuration.

    @param[in]  nvmeDstrd                  Doorbell stride size
                                           -cNvmeDoorBellStride4Byte      Doorbell stride is 4 Bytes
                                           -cNvmeDoorBellStride8Byte,     Doorbell stride is 8 Bytes
                                           -cNvmeDoorBellStride16Byte,    Doorbell stride is 16 Bytes
                                           -cNvmeDoorBellStride32Byte,    Doorbell stride is 32 Bytes
                                           -cNvmeDoorBellStride64Byte,    Doorbell stride is 64 Bytes
                                           -cNvmeDoorBellStride128Byte,   Doorbell stride is 128 Bytes
                                           -cNvmeDoorBellStride256Byte,   Doorbell stride is 256 Bytes
                                           -cNvmeDoorBellStride512Byte,   Doorbell stride is 512 Bytes
                                           -cNvmeDoorBellStride1024Byte,  Doorbell stride is 1 KBytes
                                           -cNvmeDoorBellStride2048Byte,  Doorbell stride is 2 KBytes
                                           -cNvmeDoorBellStride4096Byte,  Doorbell stride is 4 KBytes
                                           -cNvmeDoorBellStrideInvalid,   Doorbell stride Invalid or input parameter is invalid

    @return     Error_t                    cEcNoError: Configure successful
                                           cEcInvalidParameter: The value of nvmeDstrd is not supported, or funId out of range
**/
//-----------------------------------------------------------------------------
static Error_t SetNvmeDstrdForAllFunId(NvmeDoorBellStrideSize_t nvmeDstrd)
{
    CHECK_DSTRD_RANGE(nvmeDstrd);

    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);

    for(uint16_t funId = 0; funId < NUMBER_OF_HW_FUNC; funId++)
    {
        if (funId % 2 == 0)
        {
            pFwCfg->nvmeDstrd[funId/ 2] &= 0xF0;
            pFwCfg->nvmeDstrd[funId/ 2] |= (uint8_t)nvmeDstrd;
        }
        else
        {
            pFwCfg->nvmeDstrd[funId / 2] &= 0x0F;
            pFwCfg->nvmeDstrd[funId / 2] |= (uint8_t)(nvmeDstrd << 4);
        }
    }

    pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
   @brief  Get the max doorbell stride of each functions. When the doorbell stride of NVMe CAP is not equal to cNvmeDoorBellStride4Byte,       \n
           MSIx tables and PBA tables and iATU address should match the 16MB PCIe Bar Size configuration. If all doorbell stride of functions  \n
           are cNvmeDoorBellStride4Byte, MSIx tables and PBA tables and iATU address should match the 64KB PCIe Bar Size configuration.

   @param[in]   @param[in]  FirmwareConfig_t  Pointer to Firmware Configuration

   @return      NvmeDoorBellStrideSize_t   Doorbell stride size
                                          -cNvmeDoorBellStride4Byte      Doorbell stride is 4 Bytes
                                          -cNvmeDoorBellStride8Byte,     Doorbell stride is 8 Bytes
                                         - cNvmeDoorBellStride16Byte,    Doorbell stride is 16 Bytes
                                          -cNvmeDoorBellStride32Byte,    Doorbell stride is 32 Bytes
                                          -cNvmeDoorBellStride64Byte,    Doorbell stride is 64 Bytes
                                          -cNvmeDoorBellStride128Byte,   Doorbell stride is 128 Bytes
                                          -cNvmeDoorBellStride256Byte,   Doorbell stride is 256 Bytes
                                          -cNvmeDoorBellStride512Byte,   Doorbell stride is 512 Bytes
                                          -cNvmeDoorBellStride1024Byte,  Doorbell stride is 1 KBytes
                                          -cNvmeDoorBellStride2048Byte,  Doorbell stride is 2 KBytes
                                          -cNvmeDoorBellStride4096Byte,  Doorbell stride is 4 KBytes
                                          -cNvmeDoorBellStrideInvalid,   Doorbell stride Invalid or input parameter is invalid

 **/
//-----------------------------------------------------------------------------
NvmeDoorBellStrideSize_t Nvme_GetMaxDstrd(void)
{
    uint32_t funId = 0;
    NvmeDoorBellStrideSize_t maxNvmeDstrd = cNvmeDoorBellStride4Byte;
    NvmeDoorBellStrideSize_t temp = cNvmeDoorBellStride4Byte;

    for(funId = 0; funId < NUMBER_OF_HW_FUNC; funId++)
    {
        temp = GetNvmeDstrd(funId);
        if (temp > maxNvmeDstrd)
        {
            maxNvmeDstrd = temp;
        }
    }

    return maxNvmeDstrd;
}

//-----------------------------------------------------------------------------
/**
    @brief Init NVMe controller registers defined in NVMe Spec

    @param[in]  funId   Function ID3
    @param[in]  cmbEnable
    @param[in]  pmrEnable

    @return     None
**/
//-----------------------------------------------------------------------------
static void InitControllerRegisters(uint32_t funId, bool cmbEnable, bool pmrEnable)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    //1. init capability
    NvmeCap_t nvmeCap;
    nvmeCap.all = 0;
    nvmeCap.b.CMBS   = cmbEnable; // CMB support
    nvmeCap.b.MPSMAX = 0x4;       // 64k
    nvmeCap.b.MPSMIN = 0x0;       // 4K
    nvmeCap.b.CSS    = 0x1;       // NVM command set
    nvmeCap.b.NSSRS  = 0x1;       // supports the NVM Subsystem Reset feature
    nvmeCap.b.DSTRD =   (uint64_t)GetNvmeDstrd(funId);  //Doorbell stride size

    nvmeCap.b.TO     = 0xF0;      // 120s, This field is in 500 millisecond units.
    nvmeCap.b.AMS    = 0x1;       // Weighted Round Robin with Urgent Priority Class
    nvmeCap.b.CQR    = 0x1;       // 0:the controller supports I/O Submission Queues and I/O Completion Queues that are not physically contiguous
    nvmeCap.b.MQES   = 0xFFFF;    // Max command count 512 per queue

    #if (NVME_MAJOR_VER_NUM == 2)
    nvmeCap.b.CRWMS = 1;
    HalNvme_ControllerReadyTimeoutCfg(funId, 0xF0,0);
    #endif

    HalNvme_ControllerConfigureCap(funId, &nvmeCap);

    //2. init VS to version 1.4.0
    NvmeVersion_t nvmeVS;
    nvmeVS.all = 0;
    nvmeVS.b.MJR = NVME_MAJOR_VER_NUM;
    nvmeVS.b.MNR = NVME_MINOR_VER_NUM;
    HalNvme_ControllerConfigureVersion(funId, &nvmeVS);

    //3. init CMB capability
    if (cmbEnable)
    {
        uint32_t CmbSizeUnit = (4 * KBYTE) * (1 << CMB_BUF_SIZE_UNIT_MODE * 4);
        HalNvme_ControllerConfigureCmbCap(funId, CMB_BUF_SIZE / CmbSizeUnit, CMB_BUF_SIZE_UNIT_MODE, CMB_LOC_OFFSET, CMB_DATA_TYPES_SUPPORT);
    }

    //4. init PMR capability

    //5. init boot partition information

    uint32_t centralCtrlModuleIntr = HalNvme_CentralControlGetInterruptStatus();
    if (!(centralCtrlModuleIntr & cNvmeIntrCcEnSet))
    {


        //6. clear CC
        HalNvme_ControllerClearCc(funId);
    }

    //7. Clear interrupt mask
    if (gSocRevision < SOC_REV_B0)
    {
        HalNvme_ControllerInterruptMaskClear(funId);
    }

}

static void InitMemories(void)
{
    //Init Msix table
    #if CO_SUPPORT_VIRTUALIZATION
    HalNvme_CtrlRegConfigureMsixTable(NUMBER_OF_SUPPORTED_MSIX_TS, cPerFuncSize);
    #else
    HalNvme_CtrlRegConfigureMsixTable(NUMBER_OF_SUPPORTED_MSIX_TS, cUniformSize);
    #endif
    //Set memory mode and start init
    HalNvme_CtrlRegConfigureMemoryZeroize(cRegularZeroize, true);//val set

    //Init bitmap SRAM
    HalNvme_BsrmZeroize(true);

    //init qarb
    HalNvme_QArbQueueSramInit();

    //Init HW/FW command SRAM
    HalNvme_CsrmZeroizeMemory(cHwCmdSram);
    HalNvme_CsrmZeroizeMemory(cFwCmdSram);

    //Check init done status
    const uint32_t timeOutUsec = 100 * 1000;//100ms
    bool timeOut;
    Timer_WaitUntil(HalNvme_BsrmIsZeroizeDone(), timeOutUsec, &timeOut);
    Timer_WaitUntil(HalNvme_CtrlRegIsMemoryZeroizeDone(), timeOutUsec, &timeOut);
    Timer_WaitUntil(HalNvme_CsrmIsMemoryZeroized(cHwCmdSram), timeOutUsec, &timeOut);
    Timer_WaitUntil(HalNvme_CsrmIsMemoryZeroized(cFwCmdSram), timeOutUsec, &timeOut);
    Timer_WaitUntil(HalNvme_QArbGetQueueInitDoneStatus(), timeOutUsec, &timeOut);

    // Revert zeroize mode to default
    HalNvme_CtrlRegConfigureMemoryZeroize(cRegularZeroize, false);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Port Id

    @param[in]  funId   Function ID

    @return     PciePort_t
**/
//-----------------------------------------------------------------------------
static PciePort_t GetPortIdFromFunId(uint32_t funId)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    PciePort_t portId = cPciePort0;
    if (pFwCfg->pcieFeatureSelect == cDualPort)
    {
        portId = (funId == PCIE_PORT1_PF_FID) ? cPciePort1 : cPciePort0;
    }
    else
    {
        portId = cPciePort0;
    }
    return portId;
}

//-----------------------------------------------------------------------------
/**
    @brief Get physical function number(PFN)

    @param[in]  funId   Function ID

    @return     uint8_t physical function number
**/
//-----------------------------------------------------------------------------
static uint8_t GetPfnFromFunId(uint32_t funId)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    uint8_t pfn = 0;

    if(pFwCfg->pcieFeatureSelect == cMultiPf)
    {
        pfn = funId;
    }
    else
    {
        pfn = 0;
    }

    return pfn;
}

//-----------------------------------------------------------------------------
/**
    @brief Get virtual function valid(VFV)

    @param[in]  funId   Function ID

    @return     uint8_t virtual function valid
**/
//-----------------------------------------------------------------------------
static uint8_t GetVfvFromFunId(uint32_t funId)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    uint8_t vfv = 0;

    if(pFwCfg->pcieFeatureSelect == cSriov)
    {
        vfv = (funId != 0) ? 1 : 0;
    }
    else
    {
        vfv = 0;
    }

    return vfv;
}
//-----------------------------------------------------------------------------
/**
    @brief Get virtual function number(VFN)

    @param[in]  funId   Function ID

    @return     uint8_t virtual function number
**/
//-----------------------------------------------------------------------------
static uint8_t GetVfnFromFunId(uint32_t funId)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    uint8_t vfn = 0;

    if(pFwCfg->pcieFeatureSelect == cSriov)
    {
        vfn = (funId != 0) ? (funId - 1) : 0;
    }
    else
    {
        vfn = 0;
    }

    return vfn;
}
//-----------------------------------------------------------------------------
/**
    @brief initialize FID table

    @param[in]  funId   Function ID

    @return     uint8_t virtual function number
**/
//-----------------------------------------------------------------------------
static void InitFidTbl(NvmeFunctionIdReg_t* pFidTlb, uint32_t funId)
{
    // Function ID Mapping table
    pFidTlb->EV = 1;
    pFidTlb->PID = GetPortIdFromFunId(funId);
    pFidTlb->VFV = GetVfvFromFunId(funId);
    pFidTlb->VFN = GetVfnFromFunId(funId);
    pFidTlb->PFN = GetPfnFromFunId(funId);
    #if CO_SUPPORT_VIRTUALIZATION
    pFidTlb->MSIXTS = Nvme_GetNumberOfQueuePerFunc(funId, true);
    #endif
}

static void InitFuncEnableMask(PciePort_t portId, uint32_t funId)
{
    if (funId >= MAX_SUPPORT_FUNCTION)
    {
        return;
    }

    uint32_t* fidMaskOfPort = (portId == cPciePort0) ? gFuncEnMaskOfPort0 : gFuncEnMaskOfPort1;
    BA_SET_U32_L2M(fidMaskOfPort, funId);
}

static void ClearFuncEnableMask(void)
{
    MEM_CLR(gFuncEnMaskOfPort0, FUNCEN_FLAG_ARRAY_SIZE *sizeof(uint32_t));
    MEM_CLR(gFuncEnMaskOfPort1, FUNCEN_FLAG_ARRAY_SIZE *sizeof(uint32_t));
}

static void InitPerFunc(void)
{
    uint32_t index;
    NvmeFunctionIdReg_t fidTlb = {0};
    #if (!CO_SUPPORT_VIRTUALIZATION)
    uint32_t numberOfQueuePerFunion = Nvme_GetNumberOfQueuePerFunc();
    #endif
    uint32_t numberOfSupportFunction = Nvme_GetNumberOfSupportFunc();

    // Assign number of queues and the base index of Queue Status Table
    // CREG QAL FUN0-31 (Fucntion Queue Allocation Information) should be adjustable if SRIOV supported
    for (index = 0; index < numberOfSupportFunction; index++)
    {
        #if CO_SUPPORT_VIRTUALIZATION
        //Debug_Log(cLogNvme, cLogInfo,("%s index=%x\n", __FUNCTION__, index));
        HalNvme_CtrlRegSetQueueAllocteInfo(index, Nvme_GetNumberOfQueuePerFunc(index, false));
        #else
        HalNvme_CtrlRegSetQueueAllocteInfo(index, numberOfQueuePerFunion);
        #endif
    }

    Debug_Log(cLogCommon, cLogDebug,("init func qarb start\n"));
    //init qarb
    HalNvme_QArbQueueSramInit();
    const uint32_t timeOutUsec = 100 * 1000;//100ms
    bool timeOut;
    Timer_WaitUntil(HalNvme_QArbGetQueueInitDoneStatus(), timeOutUsec, &timeOut);

    Debug_Log(cLogCommon, cLogDebug,("init func qarb set\n"));

    for (index = 0; index < numberOfSupportFunction; index++)
    {
        HalNvme_QArbSetupQueueArbitrationMechanism(index, 3, 2, 2, 2);
    }
    Debug_Log(cLogCommon, cLogDebug,("init func fidmap\n"));
    ClearFuncEnableMask();
    for (index = 0; index < numberOfSupportFunction; index++)
    {
        // Function ID Mapping table
        InitFidTbl(&fidTlb, index);
        Debug_Log(cLogMonitor, cLogDebug, ("fid %u pid %u vfv %u vfn %u pfn %u\n", index, fidTlb.PID,
                fidTlb.VFV, fidTlb.VFN, fidTlb.PFN));

        HalNvme_ControllerSetFunctionIdTable(index, &fidTlb);
        InitFuncEnableMask(fidTlb.PID, index);
        InitControllerRegisters(index, gHostCmbEnable, gPmrFeatureEnable);
    }
    Debug_Log(cLogCommon, cLogDebug,("init func init ctrl reg finish\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief Clear all NVMe interrupts.

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
static void NvmeClearInterrupt(void)
{
    uint32_t centralCtrlModuleIntr = HalNvme_CentralControlGetInterruptStatus();
    uint32_t selectedIntr = cNvmeIntrCcEnClr|cNvmeIntrCcEnSet|cNvmeIntrCcShnSet|
                            cNvmeIntrSubsystemRst|cNvmeIntrBprSelect|cNvmeIntrSqDb;

    if (centralCtrlModuleIntr & cNvmeIntrCcEnClr)
    {
        Nvme_CentralControlClearInterrupt(cNvmeIntrCcEnClr, cCcEnClr);
    }

    if (centralCtrlModuleIntr & cNvmeIntrCcEnSet)
    {
        Nvme_CentralControlClearInterrupt(cNvmeIntrCcEnSet, cCcEnSet);
    }

    if (centralCtrlModuleIntr & cNvmeIntrCcShnSet)
    {
        Nvme_CentralControlClearInterrupt(cNvmeIntrCcShnSet, cCcShn);
    }

    if (centralCtrlModuleIntr & cNvmeIntrSubsystemRst)
    {
        Nvme_CentralControlClearInterrupt(cNvmeIntrSubsystemRst, cSubsystemReset);
    }

    if (centralCtrlModuleIntr & cNvmeIntrBprSelect)
    {
        Nvme_CentralControlClearInterrupt(cNvmeIntrBprSelect, cBootPartitionRdSelSet);
    }

    if (centralCtrlModuleIntr & cNvmeIntrSqDb)
    {
        Nvme_CentralControlClearInterrupt(cNvmeIntrSqDb, cSqDb);
    }

    if(centralCtrlModuleIntr & ~selectedIntr)
    {
        HalNvme_CentralControlClearInterrupt(centralCtrlModuleIntr & ~selectedIntr);
    }
}

static void NvmeReset(void)
{
    Error_t res;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    #if CO_SUPPORT_VIRTUALIZATION
    uint32_t indexOffset = 0;
    uint32_t numberOfQueue = 0;
    #else
    uint32_t numberOfQueue = Nvme_GetNumberOfQueuePerFunc();
    #endif
    uint32_t numberOfSupportFunction = Nvme_GetNumberOfSupportFunc();
    uint32_t idx;

    Debug_Log(cLogCommon, cLogDebug,("Nvme init\n"));

    // Abort and shutdown all lnternal Interfaces
    HalNvme_CmdfAbortAxiReq();
    HalNvme_CtrlRegAhbShutdown();
    HalNvme_DatmAbortAxiPending(true);

    const uint32_t timeOutUsec = 100 * 1000; // 100ms
    bool timeOut;

    Timer_WaitUntil(HalNvme_CmdfIsAxiReqAbortDone(), timeOutUsec, &timeOut);
    Timer_WaitUntil(HalNvme_CtrlRegIsAhbShutdownDone(), timeOutUsec, &timeOut);
    Timer_WaitUntil(HalNvme_DatmGetAxiAbortStatus().all != 0, timeOutUsec, &timeOut);

    //4. reset all
    HalNvme_CentralControlModuleResetAll();

    // Abort
    HalNvme_DatmAbortAxiPending(false);

    HalNvme_CentralControlModuleReset(NVME_DATM_RST);

    //1. init memory
    InitMemories();

    HalNvme_CtrlRegConfigureFuncRegionSize(cFuncRegionSize64KB);
    Debug_Log(cLogCommon, cLogDebug,("delete all q\n"));
    //5. delete all queues DeleteAllQueues
    for (idx = 0; idx < NUMBER_OF_HW_QUEUE; idx++)
    {
        HalNvme_ControllerDeleteSqCqPair(idx);
    }

    Debug_Log(cLogCommon, cLogDebug,("init func\n"));
    //6. init func
    InitPerFunc();

    Debug_Log(cLogCommon, cLogDebug,("init datm\n"));
    //7.Initialize the NVMe Data Manager registers
    for (idx = 0; idx < NUMBER_OF_HW_ADMIN_CMD; idx++)
    {
        HalNvme_ReleaseCommand(false, idx);
    }

    Debug_Log(cLogCommon, cLogDebug,("clear valid bits\n"));
    //8. clear int valid bits
    HalNvme_StsmClearAllInterruptVectorValid();

    Debug_Log(cLogCommon, cLogDebug,("clear int\n"));
    //9. host interrupt all clear
    NvmeClearInterrupt();

    Debug_Log(cLogCommon, cLogDebug,("enable coal\n"));
    //10.disable all coalescing
    HalNvme_StsmDisAllInterruptVectorCoalescing();

    Debug_Log(cLogCommon, cLogDebug,("set shres\n"));
    //11.set default threshold in case host not set it
    for (uint32_t funcId = 0; funcId < numberOfSupportFunction; funcId++)
    {
        HalNvme_StsmSetIntrAggrThr(funcId, 1, 0);

        /// IVCAM initialization should be done before MSI-X initialization
        #if CO_SUPPORT_VIRTUALIZATION
        numberOfQueue = Nvme_GetNumberOfQueuePerFunc(funcId, true);
        //Debug_Log(cLogNvme, cLogInfo,("%s funcId=%d numberOfQueue=0x%x\n", __FUNCTION__, funcId, numberOfQueue));
        for (idx = 0; idx < numberOfQueue; idx++)
        {
            HalNvme_ControllerSetIvCamEntry(idx + indexOffset, funcId, idx, TRUE);
        }
        indexOffset += numberOfQueue;
        #else
        for (idx = 0; idx < numberOfQueue; idx++)
        {
            HalNvme_ControllerSetIvCamEntry(idx + funcId * numberOfQueue, funcId, idx, TRUE);
        }
        #endif
    }

    Debug_Log(cLogCommon, cLogDebug,("enable port0\n"));
    //12.enable cache
    HalNvme_StsmEnableWriteCache(true);
    // HalNvme_StsmEnableCcFifo(true);

    //15.stsm cabm auto en clr
    HalNvme_StsmEnableAutoCcbmClear(true);
    HalNvme_StsmEnableCqFullReport(true);
    ASSERT(pFwCfg->pcieFeatureSelect >= 0);

    // Multi PF configuration
    HalNvme_CentralControlEnableMultiPf((pFwCfg->pcieFeatureSelect == cMultiPf)? TRUE: FALSE);

    // Dual port configuration
    HalNvme_CentralControlEnableDualPort((pFwCfg->pcieFeatureSelect == cDualPort)? TRUE: FALSE);
    HalNvme_StsmConfigurePciePort((pFwCfg->pcieFeatureSelect == cDualPort)? cPort01Enable: cPort0Enable);

    // unlock mem
    Debug_Log(cLogCommon, cLogDebug,("unlock mem\n"));
    HalNvme_CtrlRegLockMemoryAccess(false);

    Debug_Log(cLogCommon, cLogDebug,("clear csts\n"));
    //13.clear csts
    for (idx = 0; idx < numberOfSupportFunction; idx++)
    {
        HalNvme_ControllerClearAllCsts(idx);
        HalNvme_CentralControlClearCcEnable(idx);
    }

    #if (WORKAROUND_DOUBLE_COMPLETE_QUEUE == TRUE)
    rNvmeStsm.controlRegister0.b.MAXRETRY = 0;
    #endif

    #if (WORKAROUND_PCIE_MISS_DETECTE_ISSUE == TRUE)
    HalNvme_CmdfEnablePauseOnErr(0);
    #endif

    //HalNvme_CentralControlClearInterrupt(cNvmeIntrCcEnClr);
    //HalNvme_CentralControlClearCcEnable(0, true);
    //HalNvme_CentralControlClearInterrupt(cNvmeIntrCcShnSet);
}

//-----------------------------------------------------------------------------
/**
    @brief Enable CMB in PKTM

    @param[in]  None

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void EnableCmb(uint32_t funId)
{
    if (gHostCmbEnable)
    {
        if (funId == 0)
        {
            extern uint64_t gCmbBufferBase[cPciePortNum];
            uint32_t CmbSizeUnit = (4 * KBYTE) * (1 << CMB_BUF_SIZE_UNIT_MODE * 4);
            HalNvme_PktmConfigureCmbBufferSize(CMB_BUF_SIZE / CmbSizeUnit, CMB_BUF_SIZE_UNIT_MODE);
            HalNvme_PktmConfigureCmbDataTypes(CMB_DATA_TYPES_SUPPORT);
            HalNvme_PktmConfigureCmbHostPfBaseAddress(0, HalPcie_LinkGetCmbHostAddr(cPciePort0));
            HalNvme_PktmConfigureCmbPfBaseAddress(HIGH32(gCmbBufferBase[0]), LOW32(gCmbBufferBase[0]));
            HalNvme_PktmConfigureCmbHostVfBaseAddress(0, HalPcie_LinkGetCmbHostAddr(cPciePort0));
            HalNvme_PktmConfigureCmbVfBaseAddress(HIGH32(gCmbBufferBase[0]), LOW32(gCmbBufferBase[0]));
            HalNvme_PktmConfigureCmbOffset(CMB_LOC_OFFSET);
            HalNvme_PktmEnableCmbBypass(false);
            Debug_Log(cLogHost, cLogInfo,("EnableCmb physicalAddr = 0x%X_%X HostAddr:%0X\n", HIGH32(gCmbBufferBase[0]), LOW32(gCmbBufferBase[0]), HalPcie_LinkGetCmbHostAddr(cPciePort0)));
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Nvme One time init

    @param[in]  None

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void NvmeOneTimeInit(InitBootMode_t initBootMode)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    Debug_Log(cLogCommon, cLogInfo,("NvmeOneTimeInit  bootMode:%x, bootState:%x\n", pFwCfg->bootMode, pFwCfg->bootState));


    if (initBootMode == cInitBootCold || initBootMode == cInitBootColdFAMode)
    {
        NvmeReset();
    }
    Debug_Log(cLogCommon, cLogDebug,("NvmeReset finish\n"));

    //14.for FPGA
    // Prevent a command timeout failure at a mixed read/write test in a HAPS FPGA system.
    // PCIe IP cannot accept write data is because the max tag is 8 in the Gen1 IP.
    // Reduce outstanding DAB1_CR_MAXREQ  (Read request counter) in PKTM PKTM_DAB1_RD_CFG register to 8.
    if (HW_TYPE == HW_TYPE_FPGA)
    {
        HalNvme_PktmConfigureDabMaxReadReq(8);
    }
    //16.
    //rNvmeCmdFetch.cmdfFetTimer.b.Threshold = 0x1000;
    NvmeCmdfCmdCheckInfo_t  checkInfo;
    checkInfo.all = 0;
    checkInfo.b.NSIDCheck    = 1;
    checkInfo.b.NSSZCheck    = 1;
    checkInfo.b.NSWPCheck    = 1;
    checkInfo.b.PRPCheck     = 1;
    checkInfo.b.NSOWNCheck   = 1;
    checkInfo.b.MAXNSIDCheck = 1;
    checkInfo.b.RangeCheck   = 0;
    checkInfo.b.MDTSCheck    = 1;

    // Enable PI check of EC bit for only B0 and later
    if (gSocRevision >= SOC_REV_B0)
    {
        checkInfo.b.PICheck = 1;
    }

    HalNvme_CmdfEnableCmdCheck(checkInfo);
    HalNvme_CmdfSetFetcherTimerThreshold(0x1000);

    // Set Register Data Manager Control 1 BIT6 to 1. The data manager does not set DTDBM until ABBM abort for E2E/AES error command.
    DatmDppErrIntrMsk_t dppErrIntrMsk;
    dppErrIntrMsk.b.WR_ERR_INT_MSK_BCRC_ERR = 1;
    if (gSocRevision >= SOC_REV_B0)
    {
        dppErrIntrMsk.b.PI_NEW_BYTE_SWAP = 1;
    }
    HalNvme_DatmSetDppIntrMask(dppErrIntrMsk);

    #if SUPPORT_SQ_DELETE_BITMAP
    // Allocate and clear memory for the SQ delete check bitmap.
    gSqDeleteBitmap = DDR_AllocBuffer("DeleteBitmap", sizeof(uint32_t) * NUMBER_OF_HW_QUEUE * MAX_SQ_BITMAP_SIZE, 8);
    ASSERT(gSqDeleteBitmap != NULL);
    MEM_CLR((void*)gSqDeleteBitmap, ALIGN_CEIL(sizeof(uint32_t) * NUMBER_OF_HW_QUEUE * MAX_SQ_BITMAP_SIZE, 8));
    #endif

    //Allocate ddr buffer for EOM
    // gEomSaveBuf = (uint8_t*)DDR_AllocBuffer("save PCie eye scan", EOM_BUFFER_SIZE, 4);
    gEomSaveBuf = (uint8_t*)DDR_AllocBuffer("save PCie eye scan", EOM_BUFFER_SIZE, 8);
    ASSERT(gEomSaveBuf != NULL);
    MEM_CLR((void *)gEomSaveBuf, ALIGN_CEIL(EOM_BUFFER_SIZE, 8));


    gNvmeInitDone = NVME_INIT_SIG;

    Debug_Log(cLogCommon, cLogInfo,("NvmeOneTimeInit finish\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Nvme Axi-monitor wrapper for Port X4/Port X2

    @param[in]  port  cPciePort0/cPciePort1

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void NvmeWrapperPortEnable(PciePort_t port)
{
    if(gSocRevision < SOC_REV_B0)
    {
        //enable AXI read/write monitor of inbound and outbound.
        HalAxiMonitor_InboundEnable(port, cAxiMotorRead, FALSE);
        HalAxiMonitor_InboundEnable(port, cAxiMotorWrite, FALSE);
        HalAxiMonitor_OutboundEnable(port, cAxiMotorRead, FALSE);
        HalAxiMonitor_OutboundEnable(port, cAxiMotorWrite, FALSE);
        HalAxiMonitor_AddrRemapDisable(port, FALSE);
        HalAxiMonitor_AxiErrorMaskDisable(port, FALSE);
        HalAxiMonitor_WarmRestSignalReset(port);
        HalAxiMonitor_RemapRestSignalReset(port);

        //enables the AXI Monitor handling of a warm reset of outbound/inbound.
        HalAxiMonitor_HandleWarmRestEnable(port, TRUE);

        //default disable the NVMe outbound traffic pause when the Host reset occurs.
        HalAxiMonitor_PauseOutboundEnable(port, FALSE);

    }
    else
    {
        HalAxiMonitor_DisableAllInAndOutBound();
        HalAxiMonitor_DisableAllInAndOutBoundCtrl();
        Debug_Log(cLogCommon, cLogInfo, ("[Wrap] Remap\n"));
        HalAxiMonitor_AddrRemapDisable(port, TRUE);
        HalAxiMonitor_AddrRemapDisable(port, FALSE);
        Debug_Log(cLogCommon, cLogInfo, ("[Wrap] Rest\n"));
        HalAxiMonitor_RemapRestSignalReset(port);//change 2

        if(HW_TYPE == HW_TYPE_FPGA)
        {
            HalPcie_PhyEnablePerstFwReset(TRUE, cPciePort0); // change 4
        }
        HalAxiMonitor_DisableAllInAndOutBound();
        Debug_Log(cLogCommon, cLogInfo, ("[Wrap] Mask\n"));
        HalAxiMonitor_AxiErrorMaskDisable(port, TRUE);//change 1

        HalAxiMonitor_PauseOutboundEnable(port, TRUE); //change 3
        Debug_Log(cLogCommon, cLogInfo, ("[Wrap] Ctrl\n"));

        // rAxiMon.fwOutboundReadResponseControl.b.FLR_ENHNACE_DISABLE = 1;
        rAxiMon.rsvd80[0] = 0x00000010;
        rAxiMon.fwOutboundReadResponseControl.all = 0x00010000;
        // Marvell workaround for pcie falling edge no change rAxiMon.fwOutboundReadResponseControl.all value
        // HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadResponsesHold, FALSE);
        // HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadResponseErrMsk, FALSE);
        // HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadDataMsk, FALSE);
        // HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadResponsesHold, TRUE);
        // HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadResponseErrMsk, TRUE);
        // HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadDataMsk, TRUE);
        // HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadResponseHold, FALSE);
        // HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadResponseErrMsk, FALSE);
        // HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadDataMsk, FALSE);
        // HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadResponseHold, TRUE);
        // HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadResponseErrMsk, TRUE);
        // HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadDataMsk, TRUE);
        // HalAxiMonitor_OutBoundReadResponseCtrl(cFlrEnhanceDisable, TRUE);

    }

}

//-----------------------------------------------------------------------------
/**
    @brief Nvme Axi-monitor wrapper setup

    @param[in]  None

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void NvmeWrapperInit(void)
{
    uint32_t remapBuffReadBase, remapBuffWriteBase;
    uint64_t remapReadPhysicalBuffBase, remapWritePhysicalBuffBase;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);

    NvmeWrapperPortEnable(cPciePort0);
    if (pFwCfg->pcieFeatureSelect == cDualPort)
    {
        NvmeWrapperPortEnable(cPciePort1);
    }
    Debug_Log(cLogCommon, cLogInfo, ("[Wrap] Flr\n"));
    /// Mrvl Support check this disable,
    /// FLR_VF_ACTIVE_SEL field is as RSVD, Do not chamge H/W default value
    // if(gSocRevision > SOC_REV_A1)
    // {
    //     //enable FLR_VF_ACTIVE_SEL
    //     HalPcie_LinkEnableFlrVfActiveSel(TRUE);
    // }
    Debug_Log(cLogCommon, cLogInfo, ("[Wrap] DDR Re\n"));
    //configure Underfined Address write buffer
    //remapBuffBase = (uint32_t)MEM_AllocBuffer(REMAP_BUFFER_SIZE, REMAP_BUFFER_SIZE);
    remapBuffReadBase = (uint32_t)DDR_AllocBuffer("NvmeWrapperInit", REMAP_BUFFER_SIZE, REMAP_BUFFER_SIZE);
    ASSERT(remapBuffReadBase != NULL);
    MEM_CLR((void*)remapBuffReadBase, ALIGN_CEIL(REMAP_BUFFER_SIZE, REMAP_BUFFER_SIZE));
    remapReadPhysicalBuffBase = CONVERT_DRAM_ADDR_M7_TO_PHYSICAL_ADDR(remapBuffReadBase);
    HalAxiMonitor_ConfigUndefineWrAddress(remapReadPhysicalBuffBase);

    Debug_Log(cLogCommon, cLogInfo, ("[Wrap] DDR Wr\n"));
    //configure Underfined Address Read buffer
    //remapBuffBase = (uint32_t)MEM_AllocBuffer(REMAP_BUFFER_SIZE, REMAP_BUFFER_SIZE);
    remapBuffWriteBase = (uint32_t)DDR_AllocBuffer("NvmeWrapperInit", REMAP_BUFFER_SIZE, REMAP_BUFFER_SIZE);
    ASSERT(remapBuffWriteBase != NULL);
    MEM_CLR((void*)remapBuffWriteBase, ALIGN_CEIL(REMAP_BUFFER_SIZE, REMAP_BUFFER_SIZE));
    //MEM_SET((void*)remapBuffBase, 0Xff, REMAP_BUFFER_SIZE);
    remapWritePhysicalBuffBase = CONVERT_DRAM_ADDR_M7_TO_PHYSICAL_ADDR(remapBuffWriteBase);
    HalAxiMonitor_ConfigUndefinedRdAddress(remapWritePhysicalBuffBase);
}

//-----------------------------------------------------------------------------
/**
    @brief NVMe module LBAF initialization per supported Device Data Format.

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void NvmeLbaFormatInit(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    uint32_t lbaf = 0;
    for(; lbaf < cTotalNumverOfDeviceDataFormats; lbaf++)
    {
        const DeviceDataFormat_t* pDevDataFormat = DeviceDataFormat_GetDeviceDataFormat((DeviceDataFormatId_t)lbaf);
        DatmLbaFormat_t lbaFmt = {0};

        lbaFmt.b.MS = pDevDataFormat->lbaMetaSize;
        lbaFmt.b.LBADS = LOG2(pDevDataFormat->lbaDataSize) - 9;
        lbaFmt.b.ALRATIO = LOG2(pDevDataFormat->auRatio);
        lbaFmt.b.HLBA_EN = (pDevDataFormat->hlbaSize == 0)? 0 : 1;
        lbaFmt.b.HLBA_SIZE = (pDevDataFormat->hlbaSize == 0)? 0 : (pDevDataFormat->hlbaSize / 4) -1;
        lbaFmt.b.HLBA_FIRST = pDevDataFormat->hlbaFirst;

        lbaFmt.b.BCRC_EN = (pDevDataFormat->bcrcSize == 0)? 0 : 1;
        lbaFmt.b.MPECC_EN = (pDevDataFormat->mpeccSize == 0)? 0 : 1;

        lbaFmt.b.AES_EN = (pDevDataFormat->aesEnable == 0)? 0 : 1;
        lbaFmt.b.BCRC_LBA_EMB_MODE = (lbaFmt.b.BCRC_EN)? cNvmeBcrcSeedFromLba : cNvmeBcrcSeedZero;

        //initialize lbaFmt per Device data format.
        HalNvme_DatmSetHlbaFormat(lbaf, lbaFmt);

        /*if (gSocRevision >= SOC_REV_B0)
        {
            DatmLbaFormatExt_t lbaFmtExt = {0};
            lbaFmtExt.b.STS = pDevDataFormat->storageTagSize;
            lbaFmtExt.b.STM = pDevDataFormat->storageTagMask;
            lbaFmtExt.b.GS = pDevDataFormat->PIF;
            HalNvme_DatmSetExtendedLbaFormat(lbaf, lbaFmtExt);
        }*/

        //Identify namespace data will get from LBAF registers
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Sync up Sq info to protocol core through IPC

    @param[in]  fid     FID
    @param[in]  qid     SQ ID

    @return     void
**/
//-----------------------------------------------------------------------------
void SyncUpControllerResetToProtocolCore(uint32_t fid, uint8_t resetType)
{
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
    uint8_t allVF = 0;

    if (gNvmeIfMgr.systemRdy == FALSE) return;
    BA_SET_U32_L2M((uint32_t*)gNvmeIfMgr.syncHostReset, fid);

    #if CO_SUPPORT_DEVICE_SELF_TEST
    DST_Completion(cDSTAbortReset);
    #endif

    if ((resetType == cFunctionLevelReset) ||
        (resetType == cPcieResetFallingEdge) ||
        (resetType == cPcieLinkDownInterrupt))
    {
        if      (fid == 0)  allVF = FALSE;
        else if (fid == 1)  allVF = TRUE;
        else                return;
    }

    ipcAdminCmdEntry.internalOnly = 1;
    ipcAdminCmdEntry.internal.opc = cIpcOpcQueueSync;
    ipcAdminCmdEntry.internal.msg[0] = cQsDeleteAllSq;  ///< All submission queues are deleted.
    ipcAdminCmdEntry.internal.msg[1] = fid;             ///< FID
    ipcAdminCmdEntry.internal.msg[2] = allVF;
    ipcAdminCmdEntry.internal.msg[3] = resetType;       ///< resetType

    HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    Debug_Log(cLogCommon, cLogInfo, ("SyncHP fid:%d sHR|0x%x.0x%1x Type:%d\n", fid, gNvmeIfMgr.syncHostReset[0], gNvmeIfMgr.syncHostReset[1], resetType));
    TRACELOG_RECORD_INFO(cTrResetSync, &resetType, 1);
}

void Nvme_ResetCompleteCommonHandle(uint32_t funId)
{
    Nvme_DeleteAllSqCq(funId, 0);
    /// Clear CSTS.RDY

    InitControllerRegisters(funId, gHostCmbEnable, gPmrFeatureEnable);

#if CO_SUPPORT_VIRTUALIZATION
    if (funId == 0)
    {
        HalNvme_ControllerClearAllCsts(funId);
    }
    else
    {
        if (SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].SCS == 0)
        {
            rNvmeController.controller[funId].CSTS.all = 0x02;  //CSTS.CFS=1
        }
        else
        {
            HalNvme_ControllerClearAllCsts(funId);
        }
    }
#else
    HalNvme_ControllerClearAllCsts(funId);
#endif
    Debug_Log(cLogCommon, cLogDebug,("Controller[%d] reset done.\n", funId));
    TRACELOG_RECORD_INFO(cTrResetDone, &funId, 1);

    TRACELOG_RECORD_INFO(cTrPfErrStatus, &rPciePfX4.pciePfX4UncorrErrStatusOff.all, 4);
    TRACELOG_RECORD_INFO(cTrPfErrMask,   &rPciePfX4.pciePfX4UncorrErrMaskOff.all, 4);
    TRACELOG_RECORD_INFO(cTrPfcap,       &rPciePfX4.cap.all, 4);
    TRACELOG_RECORD_INFO(cTrVfcap,       &rPcieVfX4.vfCap.all, 4);

    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    UpdatePersistentResetEvent(funId, cPersFwActiveNot);
    #endif

    //if(intInfoData[0]&BIT(0))
    if (funId == 0)
    {                      // sriov, only pf do
        // Set Feature Reset
        if (systemRdy == ADMIN_INIT_READY)
        {
            NvmeCmd_SetFeatures_Init(FALSE);
        }
        #if (CO_SUPPORT_SRS_KIOXIA_VUC)
        smSrsVucInfo.vendorCmdMode = 0;
        #endif
    }
    #if CO_SUPPORT_VIRTUALIZATION
    if (funId != 0)  // SRIOV_10.csv
    {
        uint32_t numberOfQueue = Nvme_GetNumberOfQueuePerFunc(funId, false);
        if (numberOfQueue > 1)
        {
            currentFeatureValue.numberOfQueues[funId].NSQA = numberOfQueue - 2;
            currentFeatureValue.numberOfQueues[funId].NCQA = numberOfQueue - 2;
        }
        currentFeatureValue.allocQueFlag[funId] = false;
    }
    #endif
}

void Nvme_ClrCqPostContext(void)
{
    // reset CQ full bitmap and MCQ repost bitmap
    NvmeError_ResetFullCqBitmap();
    NvmeMrq_ResetRepostBitmap();
}

//Update for sriov
static void Nvme_DeleteAllSqCq(uint32_t funId, uint8_t sQueue)
{
    uint32_t queue = 0;
    uint16_t sqCamEntry = INVALID_CAM_INDEX;
    uint16_t cqCamEntry = INVALID_CAM_INDEX;
    uint16_t ivCamEntry = INVALID_CAM_INDEX;

    bool waitDone = TRUE;
    TimerTick_t tick;

    #if CO_SUPPORT_VIRTUALIZATION
    uint32_t numberOfQueue = (funId == 0) ? (NUMBER_OF_FW_IO_QUEUE+1) : VQ_VI_FRSM; //Nvme_GetNumberOfQueuePerFunc(funId, false);
    #else
    uint32_t numberOfQueue = Nvme_GetNumberOfQueuePerFunc();
    #endif

    Debug_Log(cLogCommon, cLogInfo,("%s [funId:%d]\n", __FUNCTION__, funId));

    /// Sync the controller status to PP core.
    //SyncUpControllerResetToProtocolCore(funId);

    Debug_Log(cLogCommon, cLogInfo,("DeleteAllSqCq\n"));

    if (sQueue)  //shutdown
    {
        {
            IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

            ipcAdminCmdEntry.internalOnly = 1;
            ipcAdminCmdEntry.internal.opc = cIpcOpcQueueSync;
            ipcAdminCmdEntry.internal.msg[0] = cQsDeleteAllSq;  ///< All submission queues are deleted.
            ipcAdminCmdEntry.internal.msg[1] = funId;             ///< FID
            ipcAdminCmdEntry.internal.msg[2] = 0;
            ipcAdminCmdEntry.internal.msg[3] = cNvmeControllerReset;       ///< resetType

            HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        }

        tick = HalTimer_ReadGlobalTimerTick();
        while (waitDone)
        {
            IPCCHp2Ad_t* pEntry = (IPCCHp2Ad_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cHp2Ad_CqIoCmd], sizeof(IPCCHp2Ad_t));
            if(pEntry != NULL)
            {
                waitDone = FALSE;
                Debug_Log(cLogCommon, cLogError,("[ADMI] DeleteQ  FID.QID|%x.%x\n", funId, queue));
                HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cHp2Ad_CqIoCmd], sizeof(IPCCHp2Ad_t)); // Buffer should be operate before pointer is updated
            }

            if(HalTimer_GetElapsedTimeUsec(tick) > 1000*1000*5)
            {
                Debug_Log(cLogCommon, cLogError,("[ADMI] DeleteQ timeout\n"));
                break;
            }
        }
    }

    /// Delete CQs and clear MSI-X pending bits
    for(queue = sQueue; queue < numberOfQueue; queue++)
    {
        sqCamEntry = HalNvme_CtrlRegCamSearchExist(cQueueCam, funId, queue);
        //cqCamEntry = HalNvme_CtrlRegCamSearchExist(cQueueCam, funId, HalNvme_ControllerGetSqAssociativeCqId(sqCamEntry));
        cqCamEntry = HalNvme_CtrlRegCamSearchExist(cQueueCam, funId, queue);  // Delete all created CQs not only associative with SQs for JIRA FX1-100 & FX1-218

        if (sqCamEntry != INVALID_CAM_INDEX)
        {
            /// Delete SQ
            HalNvme_ControllerDeleteSq(sqCamEntry);
            if(HalNvme_ControllerIsCqCreated(sqCamEntry) == FALSE)
            {
                HalNvme_ControllerSetQueueCamEntry(sqCamEntry, 0, 0, FALSE);
            }

            /// Clear SQ created bit
            ASSERT(sqCamEntry < NUMBER_OF_HW_QUEUE);
            DELETE_SQ_FW(sqCamEntry);
            /// Clear the bitmap of the SQ corresponding to CQ
            //ASSERT(cqCamEntry < NUMBER_OF_HW_QUEUE);
            #if SUPPORT_SQ_DELETE_BITMAP
            DELETE_SQ_OF_CQ(cqCamEntry, sqCamEntry);
            #endif
        }

        if (cqCamEntry != INVALID_CAM_INDEX)
        {
            /// Delete CQ
            HalNvme_ControllerDeleteCq(cqCamEntry);
            if(HalNvme_ControllerIsSqCreated(cqCamEntry) == FALSE)
            {
                HalNvme_ControllerSetQueueCamEntry(cqCamEntry, 0, 0, FALSE);
            }

            /// Clear the CQ created bit
            ASSERT(cqCamEntry < NUMBER_OF_HW_QUEUE);
            DELETE_CQ_FW(cqCamEntry);

            /// Clear the IV valid bits belong to the cq to be deleted.
            ivCamEntry = rNvmeController.queueStatus[cqCamEntry].cq.b.vector;
            if (ivCamEntry != INVALID_CAM_INDEX)
            {
                HalNvme_StsmSetInterruptVectorValid(ivCamEntry, FALSE);
            }

            /// Clear MSIX Pending status.
            HalNvme_ControllerClearMsixPba(ivCamEntry);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Clear the specified interrupt which have host interrupt vector.

    @param[in]  intrId  The specified interrupt
                intInfoSel  interrupt info select

    @return     None
**/
//-----------------------------------------------------------------------------
static void Nvme_CentralControlClearInterrupt(NvmeCentralInterrupt_t intrId, NvmeCentralHostInterruptSel_t intInfoSel)
{
    uint32_t intInfoData[(MAX_SUPPORT_FUNCTION + 31) / 32] = {0};
    uint32_t funId;
    Error_t res;

    /// Get function information for specified interrupt
    res = HalNvme_CentralControlSaveIntInfo(intInfoSel, intInfoData, (MAX_SUPPORT_FUNCTION + 31) / 32);
    ASSERT(res == cEcNoError);

    /// For each int occurred function, do controller reset
    for (uint32_t i = 0; i < (MAX_SUPPORT_FUNCTION + 31) / 32; i++)
    {
        while (intInfoData[i] != 0)
        {
            /// Get the function ID of controller reset
            funId = 31 - __clz(intInfoData[i]);
            intInfoData[i] &= ~BIT(funId);
            funId += i * 32;

            HalNvme_CentralControlClearCcEnable(funId);
            /// Clear CCEN clear interrupt status
            HalNvme_CentralControlClearInterrupt(intrId);
        }
    }

}

//-----------------------------------------------------------------------------
/**
    @brief  CC enable clear handling

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void Nvme_CentralControlCcEnableClear(void)
{
    uint32_t intInfoData[(MAX_SUPPORT_FUNCTION + 31) / 32] = {0};
    uint32_t funId;
    Error_t res;

    if (gNvmeIfMgr.resetInProgress)
    {
        return;
    }
    Debug_Log(cLogCommon, cLogInfo,("[ADMI] CC.EN clear\n"));
    //TRACELOG_RECORD_INFO(cTrCcClear, NULL, 0);

    #if SUPPORT_POWER_DOWN
    if (!smIdlePwrDnDisable)
    {
        smIdlePwrDnDisable = true;
        D_PRINTF("PD disabled\n");
    }
    #endif

    /// Get function information for CCEN clear interrupt
    res = HalNvme_CentralControlSaveIntInfo(cCcEnClr, intInfoData, (MAX_SUPPORT_FUNCTION + 31) / 32);
    ASSERT(res == cEcNoError);

    /// For each int occurred function, do controller reset
    for (uint32_t i = 0; i < (MAX_SUPPORT_FUNCTION + 31) / 32; i++)
    {
        while (intInfoData[i] != 0)
        {
            /// Get the function ID of controller reset
            funId = 31 - __clz(intInfoData[i]);
            intInfoData[i] &= ~BIT(funId);
            funId += i * 32;
            Debug_Log(cLogCommon, cLogInfo,("CC.EN clear fid:%d\n", funId));
            TRACELOG_RECORD_INFO(cTrCcClear, &funId, 1);

            if (funId == 0)
            {
                HalNvme_FwiaSqEnable(cNvmeFwiaBufferFwllXferQueue, FALSE);
            }
            //Debug_Log(cLogCommon, cLogInfo, ("Disable %x FWIA SQ\n", cNvmeFwiaBufferFwllXferQueue));

            NvmeReset_CommonHandling(funId, cNvmeControllerReset);

            if (funId == 0)
            {
                rNvmeController.queueStatus[0].cq.headTailPtr = 0;
                rNvmeController.queueStatus[0].sq.headTailPtr = 0;
            }

            HalNvme_CentralControlClearCcEnable(funId);
            /// Clear CCEN clear interrupt status
            HalNvme_CentralControlClearInterrupt(cNvmeIntrCcEnClr);
        }
    }

}

//-----------------------------------------------------------------------------
/**
    @brief  CC enable set handling

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void Nvme_CentralControlCcEnableSet(void)
{
    uint32_t intInfoData[(MAX_SUPPORT_FUNCTION + 31) / 32] = {0};
    uint32_t funId, idx;
    Error_t res;

    // Read MRRS value and program PKTM DAB1 length read
    res = HalNvme_PktmConfigureDabLengthRead();
    ASSERT(res == cEcNoError);

    /// Get function information for CCEN clear interrupt
    res = HalNvme_CentralControlSaveIntInfo(cCcEnSet, intInfoData, (MAX_SUPPORT_FUNCTION + 31) / 32);
    ASSERT(res == cEcNoError);

    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    if (pFwCfg->pcieFeatureSelect != cDualPort)
    {
        //for single port
        if(gSocRevision < SOC_REV_B0)
        {
            HalAxiMonitor_WarmRestSignalReset(cPciePort0);
        }
        HalAxiMonitor_RemapRestSignalReset(cPciePort0);
        if(gSocRevision >= SOC_REV_B0)
        {
            HalAxiMonitor_PauseOutboundEnable(cPciePort0, TRUE);
        }
    }
    else
    {
        //for dual-port
        uint32_t portInfo = 0;
        portInfo = GetCcEnableSetPort(intInfoData);
        if(gSocRevision < SOC_REV_B0)
        {
            if (portInfo & BIT(cPciePort0))
            {
                HalAxiMonitor_WarmRestSignalReset(cPciePort0);
                HalAxiMonitor_RemapRestSignalReset(cPciePort0);
            }
            if (portInfo & BIT(cPciePort1))
            {
                HalAxiMonitor_WarmRestSignalReset(cPciePort1);
                HalAxiMonitor_RemapRestSignalReset(cPciePort1);
            }
        }
        else
        {
            if (portInfo & BIT(cPciePort0))
            {
                HalAxiMonitor_RemapRestSignalReset(cPciePort0);
                HalAxiMonitor_PauseOutboundEnable(cPciePort0, TRUE);
            }
            if (portInfo & BIT(cPciePort1))
            {
                HalAxiMonitor_RemapRestSignalReset(cPciePort1);
                HalAxiMonitor_PauseOutboundEnable(cPciePort1, TRUE);
            }
        }
    }

    // Marvell workaround for pcie falling edge no change rAxiMon.fwOutboundReadResponseControl.all value
    // if(gSocRevision >= SOC_REV_B0)
    // {
    //     HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadResponsesHold, FALSE);
    //     HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadResponseErrMsk, FALSE);
    //     HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadDataMsk, FALSE);
    //     HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadResponsesHold, TRUE);
    //     HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadResponseErrMsk, TRUE);
    //     HalAxiMonitor_OutBoundReadResponseCtrl(cHotResetReadDataMsk, TRUE);
    //     HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadResponseHold, FALSE);
    //     HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadResponseErrMsk, FALSE);
    //     HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadDataMsk, FALSE);
    //     HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadResponseHold, TRUE);
    //     HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadResponseErrMsk, TRUE);
    //     HalAxiMonitor_OutBoundReadResponseCtrl(cFlrReadDataMsk, TRUE);
    // }

    // The controller should clear this log page by removing all entries on power cycle and Controller Level Reset
    InitErrorInfoLogList();




    /// For each int occurred function, init admin queue and set ready status
    for (uint32_t i = 0; i < (MAX_SUPPORT_FUNCTION + 31) / 32; i++)
    {
        while (intInfoData[i] != 0)
        {
            funId = 31 - __clz(intInfoData[i]);
            intInfoData[i] &= ~BIT(funId);
            funId += i * 32;
            if (BA_TESTB_U32_L2M(gNvmeIfMgr.syncHostReset, funId))
            {
                Debug_Log(cLogCommon, cLogInfo,("CC.EN pending fid:%d\n", funId));
                continue;
            }

            #if CO_SUPPORT_VIRTUALIZATION
            Debug_Log(cLogCommon, cLogInfo,("CC.EN set fid:%d\n", funId));
            // A secondary controller is able to be enabled only when in the Online state
            if ((funId == 0) || ((funId > 0) && (SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].SCS)))
            {
                BA_SET_U32_L2M(gNvmeIfMgr.ctrlReady, funId);
                HalNvme_ControllerInitAdminQueue(funId);
                EnableCmb(funId);
                HalNvme_ControllerSetCstsRdy(funId);
                smDASInfo.CSTSRDY = 1;
                // SharedVarApi_SetLedPattern(c50ms);
            }
            else
            {
                Debug_Log(cLogCommon, cLogInfo,("funId:%d Offline CC.EN:%d\n", funId, rNvmeController.controller[funId].CC.b.EN));

                // Offline : The secondary controller may not be used by a host. CSTS.CFS shall be set to "1". Controller registers other than CSTS are undefined in this state.
                HalNvme_ControllerSetCstsCfs(funId);
            }
            #else

            Debug_Log(cLogCommon, cLogInfo,("CC.EN set fid:%d\n", funId));
            BA_SET_U32_L2M(gNvmeIfMgr.ctrlReady, funId);
            HalNvme_ControllerInitAdminQueue(funId);
            EnableCmb(funId);
            //need consider
            HalNvme_ControllerSetCstsRdy(funId);
            #endif
            //currentFeatureValue.allocQueFlag[funId] = false;        // ben

            HalNvme_CentralControlClearCcEnable(funId);
            HalNvme_CentralControlClearInterrupt(cNvmeIntrCcEnSet);

        }
    }

    #if CO_SUPPORT_VIRTUALIZATION // ben:not necessary
    if (rPciePfX4.statusControl.b.SRIOV_VF_ENABLE)
    {
        //For implementations that support SR-IOV, if VF Enable is cleared to 0 or NumVFs specifies a value that does not enable the associated secondary controller, then the secondary controller shall implicitly transition to the Offline state.
        Debug_Log(cLogCommon, cLogInfo,("sriovNumVfs = %d, totalVfs = %d\n", rPciePfX4.sriovNumVfs.b.SRIOV_NUM_VFS, rPciePfX4.totalVfsInitialVfs.b.SRIOV_TOTAL_VFS));
        for (funId = (rPciePfX4.sriovNumVfs.b.SRIOV_NUM_VFS+1); funId <= rPciePfX4.totalVfsInitialVfs.b.SRIOV_TOTAL_VFS; funId++)
        {
            Debug_Log(cLogCommon, cLogInfo,("funId:%d Offline CC.EN:%d\n", funId, rNvmeController.controller[funId].CC.b.EN));

            // Place the secondary controller in the Offline state
            SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].SCS = 0;

            // Remove all Flexible Resources
            SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFA -= SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].NVQ;
            SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFA -= SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].NVI;
            SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].NVQ = 0;
            SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].NVI = 0;

            BA_SET_U32_L2M((uint32_t*)funcVQChangeFlag, funId);
            BA_SET_U32_L2M((uint32_t*)funcVIChangeFlag, funId);

            // Offline : The secondary controller may not be used by a host. CSTS.CFS shall be set to "1". Controller registers other than CSTS are undefined in this state.
            HalNvme_ControllerSetCstsCfs(funId);
        }
    }
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief  Shut down handling

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
 * @Brief ShutDown handling
 *
 * @param[in ]  N/A
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------
static void Nvme_ControlShutDownCpl(void* pIpcEntry)
{
    #if (1)
    IpcAdminStatusEntry_t* pAdminEntry = (IpcAdminStatusEntry_t*)pIpcEntry;

    TRACELOG_RECORD_INFO(cTrShutdownCpl, &rNvmeController.controller[0].CSTS.all , 4);
    if (HalNvme_ControllerGetShst(0) == cNvmeCcShStOccurring)
    {
        Debug_Log(cLogCommon, cLogInfo,("Nvme_ControlShutDownCpl fid:%x\n", 0));
        HalNvme_ControllerSetShst(0, cNvmeCcShStComplete);
    }
    #else
    Error_t err;
    MsgTraceLog_t traceLogMsg = {0};
    traceLogMsg.hdr.b.opCode  = cTraceLogShutdown;
    traceLogMsg.error         = cEcNoError;

    TRACELOG_RECORD_INFO(cTrShutdownCpl, NULL, 0);
    err = HostAdmin_SendTraceMsg(cAdEx_SqTraceLogFlushShutdown, &traceLogMsg, sizeof(MsgTraceLog_t));

    Debug_Log(cLogCommon, cLogInfo,("[TraceLog SD]Err:%x\n", err));
    #endif
}

DRAM_CODE Error_t RequestShutDown2Buffer(void)
{
    Error_t result = cEcNoError;

    IpcAdminCmdEntry_t ipcAdminCmdEntry;

    MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .opCode           = cBufferOpShutdown,
        .internalOnly     = 0,
        .pCallBack        = (IpcCallback_t)(&Nvme_ControlShutDownCpl),
        .internal.opc     = 0
    };

    result = HostAdmin_SendIpcMessage(cAdBuff_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    return result;
}

static void Nvme_CentralControlShutDown(void)
{
    uint32_t intInfoData[(MAX_SUPPORT_FUNCTION + 31) / 32] = {0};
    Msg_t* pMsg;
     TimerTick_t tick;
    Error_t res;
    #if CO_SUPPORT_LOGPAGE_SMART
        #if 0
        uint32_t timer;
        TimerTick_t lastTick ;
        #endif
    #endif
    //1. save interrupt info for shutdown
    res = HalNvme_CentralControlSaveIntInfo(cCcShn, intInfoData, (MAX_SUPPORT_FUNCTION+ 31) / 32);
    ASSERT(res == cEcNoError);

    //for each int occurred function, do controller reset
    uint32_t funId;
    for (uint32_t i = 0; i < (MAX_SUPPORT_FUNCTION + 31) / 32; i++)
    {
        while (intInfoData[i] != 0)
        {
            funId = 31 - __clz(intInfoData[i]);
            intInfoData[i] &= ~BIT(funId);
            funId += i * 32;

            HalNvme_ControllerSetShst(funId, cNvmeCcShStOccurring);
            TRACELOG_RECORD_INFO(cTrCcShutdown, &funId, 4);

            if (funId != 0)  // sriov, only vf do
            {
                #if CO_SUPPORT_VIRTUALIZATION // ben:not necessary
                Debug_Log(cLogCommon, cLogInfo,("shutdown fid:%d offline CC.EN:%d\n", funId, rNvmeController.controller[funId].CC.b.EN));
                // Place the secondary controller in the Offline state
                SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].SCS = 0;

                // Remove all Flexible Resources
                SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFA -= SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].NVQ;
                SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFA -= SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].NVI;
                SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].NVQ = 0;
                SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].NVI = 0;

                BA_SET_U32_L2M((uint32_t*)funcVQChangeFlag, funId);
                BA_SET_U32_L2M((uint32_t*)funcVIChangeFlag, funId);

                // Offline: The secondary controller may not be used by a host. CSTS.CFS shall be set to 1. Controller registers other than CSTS are undefined in this state.
                HalNvme_ControllerSetCstsCfs(SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].VFN);
                Nvme_DeleteAllSqCq(funId, 0);
                currentFeatureValue.allocQueFlag[funId] = false;
                #endif

                //NvmeReset_CommonHandling(funId, cNvmeControllerReset);    // not necessary to delete sqcq
                //NvmeReset_CommonHandling(funId, cVfFunctionLevelReset);   // and, both cause csts.sht cleared
                HalNvme_ControllerSetShst(funId, cNvmeCcShStComplete);
            }
            else
            {

                Nvme_DeleteAllSqCq(funId, 1);

                #if CO_SUPPORT_LOGPAGE_SMART
                //2.Smart
                res = BackupHostSmart();
                SYSINFO->d.LogInfo.d.LogSmart.unsafePwrflag  = true;
                SYSINFO->d.LogInfo.d.LogSmartAdd.pcieEcrcErr = pcieError[cPciePort0][Ecrc];
                #endif

                TeleInfo_Backup();
                
                #if UNC_TABLE_ENABLE
                BackupUncTbl();
                #endif
                // 4. shutdown to Lut
                if(CHK_INIT_BMP((CPU_FUNC_LUT_MAIN), cInitBmpLutSrvLoop))
                {
                    res = RequestShutDown2Buffer();
                    Debug_Log(cLogCommon, cLogInfo,("Send shutdown status:0x%x\n", res));
                }
                else
                {
                    if (HalNvme_ControllerGetShst(0) == cNvmeCcShStOccurring)
                    {
                        Debug_Log(cLogCommon, cLogInfo,("Nvme_ControlShutDownCpl fid:%x\n", 0));
                        HalNvme_ControllerSetShst(0, cNvmeCcShStComplete);
                    }
                }
            }
            HalNvme_ControllerCleanShn(funId);
            HalNvme_CentralControlClearCcEnable(funId);
            HalNvme_CentralControlClearInterrupt(cNvmeIntrCcShnSet);
        }
    }

}

//-----------------------------------------------------------------------------
/**
    @brief  Subsystem reset handling

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void Nvme_CentralControlSubsystemReset(void)
{
    uint32_t intInfoData[(MAX_SUPPORT_FUNCTION + 31) / 32] = {0};
    uint32_t funId;
    Error_t res;

    //if one reset in progress, we should not start a new reset
    if (gNvmeIfMgr.resetInProgress)
    {
        return;
    }

    Debug_Log(cLogCommon, cLogInfo,("NSSR\n"));
    // Disable Buffer FWIA SQ
    // cNvmeFwiaBufferFwllXferQueue

    HalNvme_FwiaSqEnable(cNvmeFwiaBufferFwllXferQueue, FALSE);
    Debug_Log(cLogCommon, cLogInfo, ("Disable %x FWIA SQ\n", cNvmeFwiaBufferFwllXferQueue));

    gNvmeIfMgr.resetInProgress = true;

    /// Get function information for subsystem interrupt
    res = HalNvme_CentralControlSaveIntInfo(cSubsystemReset, intInfoData, (MAX_SUPPORT_FUNCTION + 31) / 32);
    TRACELOG_RECORD_INFO(cTrNSSR, &res, 4);
    ASSERT(res == cEcNoError);

    {
        // Reset Nvme-Mi
        Error_t error = cEcNoError;
        MsgMi_t msgMi = {0};

        msgMi = (MsgMi_t)
        {
            .hdr.b.opCode = cExtraOpMiAdmin,
            .msgType      = 0x06, // Msg Type of Mi Reset
        };

        do
        {
            error = AdminExtra_SendBackMiMessage(&msgMi);
        } while (error != cEcNoError);
    }

    /// For each int occurred function, do controller reset
    for (uint32_t i = 0; i < (MAX_SUPPORT_FUNCTION + 31) / 32; i++)
    {
        while (intInfoData[i] != 0)
        {
            /// Get the function ID of controller reset
            funId = 31 - __clz(intInfoData[i]);
            intInfoData[i] &= ~BIT(funId);
            funId += i * 32;
            Debug_Log(cLogCommon, cLogInfo,("NSSR fid:%d\n", funId));

            //save funId
            BA_SET_U32_L2M(gNvmeIfMgr.nssrFunId, funId);

            HalNvme_CentralControlClearCcEnable(funId);
            /// Clear CCEN clear interrupt status
            HalNvme_CentralControlClearInterrupt(cNvmeIntrSubsystemRst);
            NvmeReset_CommonHandling(funId, cNvmeSubsystemReset);

            rNvmeController.controller[0].AQA.all = 0;  // reset_0502
            rNvmeController.controller[0].ASQB    = 0;
            rNvmeController.controller[0].ACQB    = 0;
            rNvmeController.queueStatus[0].sq.all = 0;
            rNvmeController.queueStatus[0].cq.all = 0;

            #if CO_SUPPORT_NVME_MI
            NvmeMiReceive_SetCHDS(funId, cCHSCF_NSSRO);
            NvmeMi_OutBandSetCHDS(funId, cCHSCF_NSSRO);
            #endif

        }
    }
    Pcie_SubsystemResetHandling(0);

    for (uint32_t funId = 0; funId < MAX_SUPPORT_FUNCTION; funId++)
    {
        if (BA_TESTB_U32_L2M(gNvmeIfMgr.nssrFunId, funId))
        {
            HalNvme_ControllerClearNssro(funId);
            if (gNvmeIfMgr.bootNewFwState == BOOT_FW_STATE_AFT_RST)
            {
                rNvmeController.controller[funId].CSTS.b.NSSRO = 0;
            }
            Debug_Log(cLogCommon, cLogInfo,("nssro fId:%d\n", funId));
        }
    }
    //for (uint32_t fid = 0; fid < MAX_SUPPORT_FUNCTION; fid++)
    //{
    //    NvmeReset_CommonHandling(fid, cNvmeSubsystemReset);
    //}

    //gNvmeIfMgr.resetType = cNvmeSubsystemReset;
}

//-----------------------------------------------------------------------------
/**
    @brief  MI Send Subsystem reset handling

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Nvme_MiControlSubsystemReset(void)
{
    //uint32_t intInfoData[(MAX_SUPPORT_FUNCTION + 31) / 32] = {0};
    uint32_t funId = 0;
    Error_t res;

    gNvmeIfMgr.resetInProgress = true;
    HalNvme_FwiaSqEnable(cNvmeFwiaBufferFwllXferQueue, FALSE);
    Debug_Log(cLogCommon, cLogInfo, ("Disable %x FWIA SQ\n", cNvmeFwiaBufferFwllXferQueue));

    {
        Debug_Log(cLogCommon, cLogInfo, ("NSSR fid:%d\n", funId));

        // save funId
        BA_SET_U32_L2M(gNvmeIfMgr.nssrFunId, funId);

        HalNvme_ControllerClearNssro(funId);

        NvmeReset_CommonHandling(funId, cNvmeSubsystemReset);

        rNvmeController.controller[0].AQA.all = 0; // reset_0502
        rNvmeController.controller[0].ASQB = 0;
        rNvmeController.controller[0].ACQB = 0;
        rNvmeController.queueStatus[0].sq.all = 0;
        rNvmeController.queueStatus[0].cq.all = 0;

        #if CO_SUPPORT_NVME_MI
        NvmeMiReceive_SetCHDS(funId, cCHSCF_NSSRO);
        NvmeMi_OutBandSetCHDS(funId, cCHSCF_NSSRO);
        #endif

        Pcie_SubsystemResetHandling(0);
    }

}

//-----------------------------------------------------------------------------
/**
    @brief  Subsystem shutdown handling

    @param[in]  intInfoSel    interrupt info select

    @return     void
**/
//-----------------------------------------------------------------------------
static void Nvme_SubsystemShutDown(NvmeCentralInterrupt_t intrId)
{
    uint32_t intInfoData[(NUMBER_OF_HW_FUNC + 31) / 32] = {0};
    uint32_t domainCtrllerBitmap = 0;
    NvmeCentralHostInterruptSel_t intInfoSel = cNvmeCentHostIntrSelInvalid;
    uint32_t funId = 0;
    uint32_t funIdOfDomain = 0;
    Error_t res;

    if (intrId == cNvmeIntrSubsystemNrmlShn)
    {
        intInfoSel = cSubsystemNrmlShutdown;
    }
    else if(intrId == cNvmeIntrSubsystemAbptShn)
    {
        intInfoSel = cSubsystemAbptShutdown;
    }
    else
    {
        intInfoSel = cNvmeCentHostIntrSelInvalid;
    }

    res = HalNvme_CentralControlSaveIntInfo(intInfoSel, intInfoData, (NUMBER_OF_HW_FUNC+ 31) / 32);
    ASSERT(res == cEcNoError);

    for (uint32_t i = 0; i < (NUMBER_OF_HW_FUNC + 31) / 32; i++)
    {
        while (intInfoData[i] != 0)
        {
            funId = 31 - __clz(intInfoData[i]);
            funId += i * 32;
            intInfoData[i] &= ~BIT(funId);

            uint32_t domainId = NvmeSubsystem_SearchFunctionDomainId(funId);
            if(domainId == 0xFFFFFFFF)
            {
                HalNvme_CentralControlClearCcEnable(funId);
                HalNvme_CentralControlClearInterrupt(intrId);
                Debug_Log(cLogCommon, cLogError,("Can't find function domain, funId = %d\n", funId));
                continue;
            }

            //Shutdown all controller in this domain
            for(uint32_t ctrllerGrpId = 0; ctrllerGrpId < (NUMBER_OF_HW_FUNC + 31) / 32; ctrllerGrpId++)
            {
                domainCtrllerBitmap = gHostInfo.nvmeSubsystem.nvmeDomainAttr[domainId].controllerIdBitmap[ctrllerGrpId];
                while (domainCtrllerBitmap != 0)
                {
                    funIdOfDomain = 31 - __clz(domainCtrllerBitmap);
                    domainCtrllerBitmap &= ~BIT(funIdOfDomain);
                    HalNvme_ControllerSetShutdownType(funIdOfDomain, cNvmeCstsShSubsystem);
                    HalNvme_ControllerSetShst(funIdOfDomain, cNvmeCcShStOccurring);
                    HalNvme_ControllerSetShst(funIdOfDomain, cNvmeCcShStComplete);
                    Debug_Log(cLogCommon, cLogInfo,("NSSD Event on funId:%d, domainId:%d\n", funIdOfDomain, domainId));
                }
            }

            HalNvme_CentralControlClearCcEnable(funId);
            HalNvme_CentralControlClearInterrupt(intrId);

        }
    }

}

uint32_t Nvme_GetNumberOfSupportFunc(void)
{
    uint32_t numberOfSupportFunction = MIN_SUPPORT_FUNCTION;  //MAX_SUPPORT_FUNCTION;  //sriov

    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);

    if (pFwCfg->pcieFeatureSelect == cMultiPf)
    {
        numberOfSupportFunction = NUMBER_OF_HW_PCIE_PF;
    }

    if (pFwCfg->pcieFeatureSelect == cSriov)
    {
        numberOfSupportFunction = NUMBER_OF_HW_PCIE_VF + MIN_SUPPORT_FUNCTION;
    }

    return numberOfSupportFunction;
}

#if CO_SUPPORT_VIRTUALIZATION
uint32_t Nvme_GetNumberOfQueuePerFunc(uint32_t funId, bool IsVIResource)
{
    uint32_t numberOfQueuePerFunion = SINGLE_PF_QUEUE_NUM_PER_FUNC;

    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);

    if (pFwCfg->pcieFeatureSelect == cMultiPf)
    {
        numberOfQueuePerFunion = MULTI_PF_QUEUE_NUM_PER_FUNC;
    }

    if (pFwCfg->pcieFeatureSelect == cSriov)
    {
        if (SYSINFO->d.NVMeData.d.VM.TAG != VM_TAG)
        {
            SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFAP = VQ_VI_FRT;
            SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQPRT  = ((1 + NUMBER_OF_FW_IO_QUEUE) - VQ_VI_FRT);
            SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].NVQ = 0;
            SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFAP = VQ_VI_FRT;
            SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIPRT  = ((1 + NUMBER_OF_FW_IO_QUEUE) - VQ_VI_FRT);
            SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].NVI = 0;
        }

        if (funId == 0)
        {
            if (IsVIResource)
            {
                numberOfQueuePerFunion = SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIPRT + SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFAP;
            }
            else
            {
                numberOfQueuePerFunion = SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQPRT + SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFAP;
            }
        }
        else
        {
            if (IsVIResource)
            {
                numberOfQueuePerFunion = SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].NVI;
            }
            else
            {
                numberOfQueuePerFunion = SYSINFO->d.NVMeData.d.VM.secondaryController[funId-1].NVQ;
            }
        }
    }

    if (numberOfQueuePerFunion)
    {
        Debug_Log(cLogNvme, cLogInfo,("GetNumQ FID:%d NQ=0x%4x IsVIResource=%d\n", funId, numberOfQueuePerFunion, IsVIResource));
    }
    return numberOfQueuePerFunion;
}
#else
uint32_t Nvme_GetNumberOfQueuePerFunc(void)
{
    uint32_t numberOfQueuePerFunion = SINGLE_PF_QUEUE_NUM_PER_FUNC;

    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);

    if (pFwCfg->pcieFeatureSelect == cMultiPf)
    {
        numberOfQueuePerFunion = MULTI_PF_QUEUE_NUM_PER_FUNC;
    }

    if (pFwCfg->pcieFeatureSelect == cSriov)
    {
        numberOfQueuePerFunion = SRIOV_QUEUE_NUM_PER_FUNC;
    }
    return numberOfQueuePerFunion;
}
#endif

static uint32_t GetCcEnableSetPort(const uint32_t *pIntInfo)
{
    ASSERT(pIntInfo != NULL);

    uint32_t portInfo = 0;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    if (pFwCfg->pcieFeatureSelect != cDualPort)
    {
        portInfo = BIT(cPciePort0);
        return portInfo;
    }

    //dual-port
    uint32_t funId = 0;
    uint32_t intData[(MAX_SUPPORT_FUNCTION + 31) / 32] = {0};
    MEM_COPY(intData, pIntInfo, ((MAX_SUPPORT_FUNCTION + 31) / 32));
    for (uint32_t i = 0; i < ((MAX_SUPPORT_FUNCTION + 31) / 32); i++)
    {
        while ((portInfo != (BIT(cPciePort0)|BIT(cPciePort1))) && (intData[i] != 0))
        {
            funId = 31 - __clz(intData[i]);
            intData[i] &= ~BIT(funId);
            funId += i * 32;
            if (funId == PCIE_PORT1_PF_FID)
            {
                portInfo |= BIT(cPciePort1);
            }
            else
            {
                portInfo |= BIT(cPciePort0);
            }
        }
    }
    return portInfo;
}

//-----------------------------------------------------------------------------
/**
    @brief Controller reset ISR.

    @param[in]  centralCtrlModuleIntr        NVMe module interrupt status

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void NvmeResetIsr(uint32_t centralCtrlModuleIntr)
{
    #if SUPPORT_POWER_DOWN
    if (!smIdlePwrDnDisable)
    {
        smIdlePwrDnDisable = true;
        D_PRINTF("PD disabled\n");
    }
    #endif

    if (gNvmeIfMgr.bootNewFwState == BOOT_FW_STATE_READY_RBT) return;

    if (centralCtrlModuleIntr & cNvmeIntrCcEnClr) // CC.EN = 0 (from 1)
    {
        if(smDASInfo.isMoning)
        {
            smDASInfo.stopMon = TRUE;
            IpcAdminCmdEntry_t ipcAdminTcgEntry = {0};
            ipcAdminTcgEntry = (IpcAdminCmdEntry_t)
            {
                .opCode = cExtraOpDASblink,
                .internal.DASblink.FC = SYSINFO->d.MiscData.d.DASInfo.Mode,
                .internal.DASblink.value = SYSINFO->d.MiscData.d.DASInfo.Value
            };
            HostAdmin_SendIpcMessage(cAdEx_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminTcgEntry);
        }
        Nvme_CentralControlCcEnableClear();
        #if CO_SUPPORT_PCIE_EYE_SCAN
        InitEOM();
        #endif

    }

    if (centralCtrlModuleIntr & cNvmeIntrCcEnSet) // CC.EN = 1 (from 0)
    {
        // if (!CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone)) return; // Fix AMD Init Hotplug issue
        if (gNvmeIfMgr.bootNewFwState == BOOT_FW_STATE_AFT_RST)
        {
            IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
            ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
            {
                .internalOnly = 1,
                .internal.opc = cIpcOpcReboot,
                .internal.rebootMode = REBOOT_MODE_NORMAL,
                .internal.bootState = BOOT_FW_STATE_AFT_RST
            };
            HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
            gNvmeIfMgr.bootNewFwState = BOOT_FW_STATE_READY_RBT;
        }
        else
        {
            #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
            gRstCycleCnt = HalTimer_ReadGlobalTimerTick();
            #endif

            if (!gNvmeIfMgr.ccEnSet)
            {
                Debug_Log(cLogCommon, cLogInfo,("[ADMI] CC.EN set\n"));
                TRACELOG_RECORD_INFO(cTrCcEnSet, &rNvmeController.controller[0].CC, 4);
            }
            gNvmeIfMgr.ccEnSet = TRUE;
            if (gNvmeIfMgr.systemRdy == FALSE) return;
            //gNvmeIfMgr.bootNewFwState = BOOT_FW_STATE_NONE;

        #if SOC_WORKAROUND_ISSUE_SSDD22153
            uint8_t speed = rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_LINK_SPEED;
            uint8_t width = rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_NEGO_LINK_WIDTH;

            if ((speed == 5) && (width == 4))
            {
                rNvmeDatm.dataManagerConfigRegister0.b.RE_PCIE_BURST_LEN = 0x0F;
            }
            else
            {
                rNvmeDatm.dataManagerConfigRegister0.b.RE_PCIE_BURST_LEN = 0x01;
            }
            Debug_Log(cLogHost, cLogInfo, ("[ADMI] PCIe_burst=%1x, Link:%1x_%1x\n",
                rNvmeDatm.dataManagerConfigRegister0.b.RE_PCIE_BURST_LEN, speed, width));
        #endif

            Nvme_CentralControlCcEnableSet();
            Debug_Log(cLogNvme, cLogInfo,("[ADMI] CC.EN=1 cpl\n"));
            TRACELOG_RECORD_INFO(cTrCcEnCpl, &rPciePfX4.pciePfX4LinkControlLinkStatus, 4);
            #if SUPPORT_POWER_DOWN
            smIdlePwrDnDisable = false;
            D_PRINTF("PD enabled\n");
            #endif

            //#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
            //UpdatePersistentResetEvent(0, cPersFwActiveNot);
            //#endif

            gNvmeIfMgr.ccEnSet = FALSE;

        }
    }

    if (centralCtrlModuleIntr & cNvmeIntrCcShnSet)
    {
        Debug_Log(cLogCommon, cLogInfo,("Shutdown\n"));

        smTrCloseIpcFlag = true;
        // SharedVarApi_SetLedPattern(c500ms);
        Nvme_CentralControlShutDown();
        // SharedVarApi_SetLedPattern(cOFF);

        #if TCG_FS_BLOCK_SID_AUTH
        #if (TCG_ENABLE)
        IpcAdminCmdEntry_t ipcAdminTcgEntry = {0};
        ipcAdminTcgEntry = (IpcAdminCmdEntry_t)
        {
            .opCode = cExtraTcgHardReset
        };
        HostAdmin_SendIpcMessage(cAdEx_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminTcgEntry);
        #endif
        #endif
    }

    if (centralCtrlModuleIntr & cNvmeIntrSubsystemRst)
    {
        // SharedVarApi_SetLedPattern(c500ms);
        if(smDASInfo.isMoning)
        {
            smDASInfo.stopMon = TRUE;
            IpcAdminCmdEntry_t ipcAdminTcgEntry = {0};
            ipcAdminTcgEntry = (IpcAdminCmdEntry_t)
            {
                .opCode = cExtraOpDASblink,
                .internal.DASblink.FC = SYSINFO->d.MiscData.d.DASInfo.Mode,
                .internal.DASblink.value = SYSINFO->d.MiscData.d.DASInfo.Value
            };
            HostAdmin_SendIpcMessage(cAdEx_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminTcgEntry);
        }
        Nvme_CentralControlSubsystemReset();
        // SharedVarApi_SetLedPattern(cON);
        #if (CO_SUPPORT_SRS_KIOXIA_VUC)
        smSrsVucInfo.vendorCmdMode = 0;
        #endif
    }

    if (centralCtrlModuleIntr & cNvmeIntrSubsystemNrmlShn)
    {
        Debug_Log(cLogCommon, cLogInfo,("Nvme Subsystem Normal Shutdown\n"));
        Nvme_SubsystemShutDown(cNvmeIntrSubsystemNrmlShn);
    }

    if (centralCtrlModuleIntr & cNvmeIntrSubsystemAbptShn)
    {
        Debug_Log(cLogCommon, cLogInfo,("Nvme Subsystem Abrupt Shutdown\n"));
        Nvme_SubsystemShutDown(cNvmeIntrSubsystemAbptShn);
    }
}

//-----------------------------------------------------------------------------
/**
 * @Brief Polling interrupt status to process interrupt
 *
 * @param[in ]  N/A

 * @return      N/A
 */
//-----------------------------------------------------------------------------
static ATTR_ALWAYS_INLINE void NvmeResetHandling(void)
{
    uint32_t centralCtrlModuleIntr = HalNvme_CentralControlGetInterruptStatus();

    if (centralCtrlModuleIntr & NVME_RESET_INTR)
    {
        if (gIdleFlag) gIdleFlag = FALSE;
        NvmeResetIsr(centralCtrlModuleIntr);
        gNvmeIfMgr.queuedError = cEcNoError;
        gNvmeIfMgr.asyncEventMask = 0;
        MEM_CLR(&gHostIfMgr.gAsyncEventInfo.VendorAsyncMask, sizeof(Vendor_Async_Mask_t));
    }

    //PCIe return UR when host access other function or issue Configure_Type_1.
    //In the FPGA R2.0 bootup sequence, pcie register will be cleared by PERST.
    //So firmware need to keep writing it.This is a W/A for R2.0
    //HalPcie_LinkReturnUr();
}

//-----------------------------------------------------------------------------
/**
    @brief Update Next PCIE Feature Select.

    @param[in]  pcieFeature    valid value: cSinglePf, cSriov, cMultiPf, cCmb

    @return     N/A
**/
//-----------------------------------------------------------------------------
void UpdateNextPcieFeatureSelect(PcieInfo_t pcieFeature)
{
    if (cDualPort == pcieFeature)
    {
        Debug_Log(cLogHost, cLogInfo, ("Current status: dual port, can't change PCIe feature.\n"));
        return;
    }
    gNextPcieFeatureSelect = pcieFeature;
}

PcieInfo_t GetNextPcieFeatureSelect(void)
{
    return gNextPcieFeatureSelect;
}

PcieInfo_t GetCurrentPcieFeatureSelect(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    return (pFwCfg->pcieFeatureSelect);
}

//-----------------------------------------------------------------------------
/**
    @brief Update PCIE configuration.

    @param[in]  pPcieConfig         pointer to the FW configure
    @param[in]  pcieFeature         the PCIE feature need to update

    @return     N/A
**/
//-----------------------------------------------------------------------------
void UpdatePcieFeature(FirmwareConfig_t* pFwCfg, PcieInfo_t pcieFeature)
{
    ASSERT(NULL != pFwCfg);
    pFwCfg->pcieFeatureSelect = pcieFeature;
    pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
}

//-----------------------------------------------------------------------------
/**
    @brief Update PCIE Feature if the feature changed.

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void UpdatePcieFeatureSelect(void)
{
    if ((cDualPort == gNextPcieFeatureSelect) || (PCIE_FEATURE_CHANGE_INVALID == gNextPcieFeatureSelect))
    {
        return;
    }

    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    if (pFwCfg->pcieFeatureSelect != gNextPcieFeatureSelect)
    {
        Debug_Log(cLogHost, cLogInfo, ("PCIE Feature changed. From (%d) to (%d).\n", pFwCfg->pcieFeatureSelect, gNextPcieFeatureSelect));
        UpdatePcieFeature(pFwCfg, gNextPcieFeatureSelect);
        gNextPcieFeatureSelect = PCIE_FEATURE_CHANGE_INVALID;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the PCIE Feature Changed.

    @param[in]  N/A

    @return     bool    true: changed; false: not change
**/
//-----------------------------------------------------------------------------
bool IsPcieFeatureChange(void)
{
    if (PCIE_FEATURE_CHANGE_INVALID == gNextPcieFeatureSelect)
    {
        return false;
    }
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    return ((pFwCfg->pcieFeatureSelect != gNextPcieFeatureSelect) ? true : false);
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or Disable CMB Capability

    @param[in]  enable    true:enable; false:disable

    @return     None
**/
//-----------------------------------------------------------------------------
void EnableCmbCap(bool enable)
{
    uint8_t enValue = (enable) ? 1 : 0;

    if (gHostCmbEnable != enValue)
    {
        gHostCmbEnable = enValue;
        InitControllerRegisters(0, gHostCmbEnable, gPmrFeatureEnable);
        if (enable)
        {
            UpdateNextPcieFeatureSelect(cCmb);
        }
        else
        {
            UpdateNextPcieFeatureSelect(cSinglePf);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or Disable PMR Capability

    @param[in]  enable    true:enable; false:disable

    @return     None
**/
//-----------------------------------------------------------------------------
void UartEnablePmr(bool enable)
{
    uint8_t enValue = (enable) ? 1 : 0;

    Debug_Log(cLogHost, cLogInfo, ("uart set pmr feature, origin %d, new %d\n",gPmrFeatureEnable,enValue));

    if (gPmrFeatureEnable != enValue)
    {
        gPmrFeatureEnable = enValue;
        InitControllerRegisters(0, gHostCmbEnable, gPmrFeatureEnable);
        if (enable)
        {
            UpdateNextPcieFeatureSelect(cPmr);
        }
        else
        {
            UpdateNextPcieFeatureSelect(cSinglePf);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or Disable CMB Capability

    @param[in]  enable    true:enable; false:disable

    @return     None
**/
//-----------------------------------------------------------------------------
void EnableMultiPf(bool enable)
{
    uint8_t enValue = (enable) ? cMultiPf : 0;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);

    if (pFwCfg->pcieFeatureSelect != enValue)
    {
        if (enable)
        {
            UpdateNextPcieFeatureSelect(cMultiPf);
        }
        else
        {
            UpdateNextPcieFeatureSelect(cSinglePf);
        }
    }
}

void PcieFeaturePerstFailingHandler(void)
{
    if (IsPcieFeatureChange())
    {
        //Clear queue resource
        for (uint32_t i = 0; i < NUMBER_OF_HW_QUEUE; i++)
        {
            HalNvme_ControllerDeleteSqCqPair(i);
        }

        PcieInfo_t curFeature = GetCurrentPcieFeatureSelect();
        PcieInfo_t nextFeature = GetNextPcieFeatureSelect();

        //clear ns config, set ns owner
        Debug_Log(cLogHost, cLogInfo, ("Config NS.\n"));
        ClearNsConfiguration();

        //clear multi-pf
        Debug_Log(cLogMonitor, cLogInfo, ("curFeature 0x%x, nextFeature 0x%x\n", curFeature, nextFeature));

        //Update next feature to pcie feature
        UpdatePcieFeatureSelect();

        Debug_Log(cLogHost, cLogInfo, ("Init per functions.\n"));
        InitPerFunc();

        #if CO_SUPPORT_VIRTUALIZATION
        uint32_t indexOffset = 0;
        uint32_t numberOfQueue = 0;
        #else
        uint32_t numberOfQueue = Nvme_GetNumberOfQueuePerFunc();
        #endif
        uint32_t numberOfSupportFunction = Nvme_GetNumberOfSupportFunc();
        FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);

        //set default threshold in case host not set it
        for (uint32_t funcId = 0; funcId < numberOfSupportFunction; funcId++)
        {
            HalNvme_StsmSetIntrAggrThr(funcId, 1, 0);

            /// IVCAM initialization should be done before MSI-X initialization
            #if CO_SUPPORT_VIRTUALIZATION
            numberOfQueue = Nvme_GetNumberOfQueuePerFunc(funcId, true);
            //Debug_Log(cLogNvme, cLogInfo,("%s funcId=%d numberOfQueue=0x%x\n", __FUNCTION__, funcId, numberOfQueue));
            for (uint32_t i = 0; i < numberOfQueue; i++)
            {
                HalNvme_ControllerSetIvCamEntry(i + indexOffset, funcId, i, TRUE);
            }
            indexOffset += numberOfQueue;
            #else
            for (uint32_t i = 0; i < numberOfQueue; i++)
            {
                HalNvme_ControllerSetIvCamEntry(i + funcId * numberOfQueue, funcId, i, TRUE);
            }
            #endif
        }

        // Multi PF configuration
        HalNvme_CentralControlEnableMultiPf((pFwCfg->pcieFeatureSelect == cMultiPf) ? TRUE: FALSE);

        //clear csts
        for (uint32_t i = 0; i < numberOfSupportFunction; i++)
        {
            HalNvme_ControllerClearAllCsts(i);
            HalNvme_CentralControlClearCcEnable(i);
        }
    }

}

//-----------------------------------------------------------------------------
/** @breif  Init namespace management context

    @param[in]  enable      true: init nsmgr ; false: init single ns

    @return     HostAdminCmdCtx_t*
**/
//-----------------------------------------------------------------------------
void InitNsMgrCtx(bool enable)
{
    if (enable)
    {
        gNsMgr.uNVMCap = gNsMgr.tNVMCap;
        gNsMgr.allocatedNsCnt = 0;
    }
    else
    {
        gNsMgr.uNVMCap = 0;
        gNsMgr.allocatedNsCnt  = 1;
    }
}

//-----------------------------------------------------------------------------
/**
    @ brief Enable or Disable SRIOV Namespace Configuration

    @param[in]  enable      true:enable SRIOV NS config; false:disable SRIOV config

    @return        None
**/
//-----------------------------------------------------------------------------
void ClearNsConfiguration(void)
{
    PcieInfo_t nextFeature = GetNextPcieFeatureSelect();
    PcieInfo_t curFeature = GetCurrentPcieFeatureSelect();
    uint32_t numberOfSupportFunction = MAX_SUPPORT_FUNCTION;

    //clear ns
    for (uint32_t i = 0; i < NUMBER_OF_SUPPORTED_NS; i++)
    {
        HalNvme_ControllerEnableNamespace(i, false);

        //clean ns owner
        HalNvme_ControllerClearNamespaceOwner(i);
    }
    //clear ns info
    //MEM_SET(&gNsMgr.nsLbaf, 0xFF, sizeof(NsFormatInfo_t));
    //MEM_CLR(&gNsMgr.nsNmic, sizeof(NsNmic_t));
    //MEM_CLR(&gNsMgr.nsAttr, sizeof(NsAttr_t));
    //TODO Reset cleat ns info need to change to Ns Management function
    SendClrNsInfo();

    if ((cSriov == nextFeature) || (cMultiPf == nextFeature))
    {
         InitNsMgrCtx(1);
    }

    if ((cSriov == curFeature) || (cMultiPf == curFeature))
    {
        //create default ns
        NvmeCmd_CreateDefaultNs(gHostInfo.capacityInBytes);
        NvmeCmd_PresetDefaultNs();
        //update ns mgr ctx
        InitNsMgrCtx(0);
    }

    if ((cSriov != nextFeature) && (cMultiPf != nextFeature))
    {
        HalNvme_ControllerEnableNamespace(0, true);
        HalNvme_ControllerSetNamespaceOwner(0, 0, true);
    }
}

//-----------------------------------------------------------------------------
/**
   @Brief Send NS info to protocal core

   @param[in ]  nsId        NS ID
   @param[in ]  lbaf        LBA Format

   @return      error info
 */
//-----------------------------------------------------------------------------
static Error_t SendClrNsInfo(void)
{
    Error_t result = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly = 1,
        .internal.opc = cIpcOpcNsManagement,
        .internal.reqOpc = cNsMgrOpcClrNsInfo
    };
    //ipcAdminCmdEntry.internal.msg[0] = cNsMgrOpcClrNsInfo;

    result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    Debug_Log(cLogHostNonRw, cLogInfo,("PCIE feature change, clear all NS info.\n"));

    return result;
}

#if (SUPPORT_READ_ONLY_MODE)
void Admin_EnterReadOnlyMode(bool notifyBuff)
{
    IpcAdminCmdEntry_t adminCmd = {0};

    adminCmd.internalOnly   = TRUE;
    adminCmd.internal.opc   = cIpcOpcTriggerReadOnlyMode;
    HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus,  (IpcAdminCmdEntry_t *)&adminCmd);

    Debug_Log(cLogHost, cLogError, ("[ADMN] Enter read only mode\n"));

    if (smSrsVucInfo.operationMode == RW_MODE) smSrsVucInfo.operationMode = RO_MODE;

    if (notifyBuff)
    {
        Error_t result = cEcNoError;

        IpcAdminCmdEntry_t ipcAdminCmdEntry;

        MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));

        ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
        {
            .opCode           = cBufferOpReadOnly,
            .internalOnly     = 0,
            .pCallBack        = NULL,
            .internal.opc     = 0
        };

        result = HostAdmin_SendIpcMessage(cAdBuff_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        ASSERT(result == cEcNoError);
    }
}

void Admin_CheckReadOnlyMode(void)
{
    uint32_t* pChkEntry;

    if ((pChkEntry = (uint32_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cBuf2Ad_CqReadOnlyMode], sizeof(uint32_t))) != NULL)
    {
        Admin_EnterReadOnlyMode(FALSE);
        HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cBuf2Ad_CqReadOnlyMode], sizeof(IpcAdminStatusEntry_t)); // Buffer should be operate before pointer is updated
    }
}
#endif

void Admin_SendPlpMarker(uint8_t markerID)
{
    bool  success = FALSE;
    void* pEntry = NULL;
    do
    {
        if((pEntry = HalIpcc_RequestProducerQueueEntry(gAdminIpccSqMgr[cAdHp_SqPlpMrk], sizeof(PlpMarkerInfo_t))) != NULL)
        {
            ((PlpMarkerInfo_t*)pEntry)->id        = markerID;
            ((PlpMarkerInfo_t*)pEntry)->timeDelta = (uint64_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss);
            HalIpcc_UpdateProducerQueueWrPtr(gAdminIpccSqMgr[cAdHp_SqPlpMrk], sizeof(PlpMarkerInfo_t));
            Debug_Log(cLogSpor, cLogDebug, ("[MRK ] Send marker|%d time|%d\n", ((PlpMarkerInfo_t*)pEntry)->id, ((PlpMarkerInfo_t*)pEntry)->timeDelta));
            success = TRUE;
        }
    } while (!success);
}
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
IDS_CODE void ServiceLoopPLP(void)
{
    static bool dumpLog = TRUE;

    if (dumpLog == TRUE)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
        dumpLog = FALSE;
    }
    smPlpCoreStat[_CPU_FUNC_] = TRUE;
    Admin_SendPlpMarker(PlpMrkStartAdm);
    Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
    SYSINFO->d.LogInfo.d.LogSmartAdd.pcieEcrcErr = pcieError[cPciePort0][Ecrc];
    #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
    PLP_BackupLatencyMonitorAdmin();
    #endif

    TeleInfo_Backup();
    
    #if CO_SUPPORT_DIRECTIVES
    MEM_COPY(&SYSINFO->d.Directive, &gDirectiveMgr, sizeof(NvmeDirectiveMgr_t));
    #endif

    while (TRUE)
    {
        #if (PLP_SERVICE_TEST)
        //TODO : plp service flow
        //Process Monitor IPC commands
        HostAdmin_PollingMonMsg();
        #if (PLP_NVME_ERROR_HANDLE)
        NvmeError_PLPHandling();
        #endif
        // HostAdmin_ProcessIpcMessage(); // Need to consider delete cores IPCC except LUT
        // Fake Plp
        if(PLP_CHECK_STATUS(PLP_CHARGE))
        {
            dumpLog = TRUE;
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
    Host - Service loop.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
ITCM_CODE void ServiceLoop(void)
{
    #if CO_SUPPORT_LOGPAGE_SMART
    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();
    uint32_t timer;
    #endif

    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    NvmeSdb_t sdb = {.PID = cPciePort0};
    #endif
    
    #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
    LatencyMonStartTick      = HalTimer_ReadGlobalTimerTick();
    LatencyMonFlushStartTick = HalTimer_ReadGlobalTimerTick();
    #endif

    HostAdmin_OneTimeInit();
    Debug_Log(cLogHost, cLogInfo, ("[Admin MAIN LOOP RUNNING...][Cortex-M7 Core-0]\n"));
    SET_INIT_BMP(cInitBmpAdmSrvLoop);

    #if (DEBUGDUMP_ENABLE == TRUE)
        BOOT_FINISH(_CPU_FUNC_);
    #endif
    while (TRUE)
    {

    #if (_PLP_ != PLP_NONE)
        if (PLP_GET_STATUS((HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId())) == PLP_DISCHARGE)
        {
            ServiceLoopPLP();
        }
    #endif
    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        if (PersistenEvent_LinkUp_OneTime == FALSE && HalPcie_LinkIsDataLinkLayerUp(cPciePort0) == TRUE)
        {
            UpdatePersistentHardwareEvent(cPCIE_LINK_STS, &sdb);
            PersistenEvent_LinkUp_OneTime = TRUE;
        }
    #endif

        if ((gSanitizeInit == FALSE) && (CHK_INIT_BMP((CPU_FUNC_LUT_MAIN), cInitBmpLutSysInfo)))
        {
            SanitizeMgrInit();
            gSanitizeInit = TRUE;
        }

        // Process NVMe reset
        NvmeResetHandling();
        // Push paused admin command state machine
        if (gStatePauseCtxQueue.head)
            State_RunStateList(&gStatePauseCtxQueue);
        // Process IPC commands
        HostAdmin_ProcessIpcMessage();
        // Process NVMe Admin Commands
        NvmeCmd_AdminCmdProcess();
        // Process NVMe Error handling
        NvmeError_Handling();

        #if (SUPPORT_READ_ONLY_MODE)
        // Check read only mode status
        Admin_CheckReadOnlyMode();
        #endif

        if (gAdminIfMgr.perfReqCnt == 0)
        {
            // Admin command completion handle
            NvmeAdminCmdCompletePendingHandle();

            // Process FLR'ed functions completion
            NvmeReset_ResetCmpl();
            //Raid_PopRecoveryIpcMessage();

            //Process Monitor IPC commands
            HostAdmin_PollingMonMsg();

            // Process Asynchronous Event
            NvmeCmd_AsyncEventHandling();

            // Process Misc Event
            NvmeCmd_AdminHandleMiscEvent();
            #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
            Update_LatencyMonTimer();
            #endif
            #if CO_SUPPORT_LOGPAGE_SMART

            timer = HalTimer_GetElapsedTimeMsec(lastTick);
            if(timer > 21600000)
            {
                lastTick = HalTimer_ReadGlobalTimerTick();
                Send_Smart_Ipcc(SMART_BACKUP, 1);
            }

            #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
            if (systemRdy == ADMIN_INIT_READY)
            {
                PersistentSmartEventHandle();
            }
            #endif
                #if 0 //Smart timeout

                if(gSmartInform.core_bmap && !Smart_Coremap_Start){
                    Smart_Coremap_Start = true;
                    Smart_Coremap_lastTick = HalTimer_ReadGlobalTimerTick();
                }else if(gSmartInform.core_bmap && Smart_Coremap_Start){
                    Smart_Coremap_Timer = HalTimer_GetElapsedTimeMsec(Smart_Coremap_lastTick);
                    if(Smart_Coremap_Timer>5000){
                        NvmeCmd_SmartTimeoutDone();
                        Smart_Coremap_Start = false;
                        Smart_Coremap_Timer = 0;
                    }
                }else{
                    Smart_Coremap_Start = false;
                    Smart_Coremap_Timer = 0;
                }
                #endif
            #endif
            DSTOperationTimer();
        }
        #if SUPPORT_POWER_DOWN
        Admin_CheckCoreIdle();
        if(gIdleCount > M7_IDLE_COUNT_TO_POWERDOWN)
        {
            PowerDown_CoreIdleEntry();
            gIdleCount = 0;
        }
        #endif

        //Process Mi IPC commands
        ExtraAdmin_PollingReqMsg();

#if 0
        /** This is sample to implement TraceLog. */
        HostAdmin_TraceLogMsg();
#endif
        //Detect fail
        #if (DEBUGDUMP_ENABLE == ENABLE)
            DebugDumpMain_CheckFailOccurred();
        #endif
    }
}

#if CO_SUPPORT_LOGPAGE_SMART
DRAM_CODE Error_t BackupHostSmart(void)
{
    Error_t result      = cEcNoError;
    MsgSmart_t smartMsg = {0};

    smartMsg.smart_option = SMART_SHUTDOWN;
    smartMsg.internalOnly = 1;
    smartMsg.host.opCode  = cIpcOpcSmart;

    result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus,  (IpcAdminCmdEntry_t *)&smartMsg);
    if(result != cEcNoError)
    {
        Debug_Log(cLogHost, cLogAllLevels, ("[SMART] Shutdown Backup result:%d\n", result));
    }
    return result;
}
#if 0
void NvmeCmd_SmartTimeoutDone(void)
{

    uint64_t    transferSize;
    HostAdminCmdCtx_t* pHostCmd;
    void* pLogPage;
    gSmartInform.core_bmap = 0;
    pHostCmd = (HostAdminCmdCtx_t*) gSmartInform.Ctx_address;
    transferSize = (uint64_t)gSmartInform.xferSize;
    pLogPage  = (void*)gAdminCmdResMgr.pAdminXferBuff;
    MEM_CLR(pLogPage, 256 * KBYTE);
    pHostCmd->ctx.error = UpdateGetLogPageSmartHealthInformation((LogPageSmartHealthInfoEntry_t *)pLogPage, NULL, &transferSize);

    if (pHostCmd->ctx.error == cEcNoError)
    {
        NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, pLogPage, (uint32_t)transferSize, cAutoFreeBuffer, NULL);
    }
    pHostCmd->ctx.attr.b.overlapped &= ~TRUE;
    ADMIN_OVERLAP_DONE();
    Debug_Log(cLogCommon, cLogInfo,("[GTLG] Smart Done\n"));
}
#endif
#endif

#if (UNC_TABLE_ENABLE)
DRAM_CODE Error_t BackupUncTbl(void)
{
    Error_t result = cEcNoError;

    IpcAdminCmdEntry_t entry = {0};

    MEM_CLR(&entry, sizeof(IpcAdminCmdEntry_t));

    entry.internal.opc = cIpcOpcUncTbl;
    entry.internalOnly = 1;
    result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&entry);

    if(result != cEcNoError)
    {
        Debug_Log(cLogHost, cLogAllLevels, ("Error result:%d\n", result));
    }
    return result;
}
#endif

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
void PLP_BackupLatencyMonitorAdmin()
{
    MEM_COPY(SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.StaticBucketCounter,gAdminOPCLatencyMonitorlog.StaticBucketCounter,sizeof(uint32_t)*16);
    MEM_COPY(SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.StaticBucketStamp,gAdminOPCLatencyMonitorlog.StaticBucketStamp,sizeof(uint64_t)*12);
    MEM_COPY(SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.StaticBucketLatency,gAdminOPCLatencyMonitorlog.StaticBucketLatency,sizeof(uint16_t)*12);
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveBucketTimer = gAdminOPCLatencyMonitorlog.ActiveBucketTimer;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.StaticBucketStampUnit = gAdminOPCLatencyMonitorlog.StaticBucketStampUnit;
    //SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogPointer = gAdminOPCLatencyMonitorlog.DebugLogPointer;
    if(gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource){
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugCounterTriggerSource = gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogStampUnits = gAdminOPCLatencyMonitorlog.DebugLogStampUnits;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogMeasuredLatency = gAdminOPCLatencyMonitorlog.DebugLogMeasuredLatency;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogLatencyStamp = gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp;
    }

    MEM_COPY(SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.StaticBucketCounter,gAdminOPCLatencyMonitorFlushlog.StaticBucketCounter,sizeof(uint32_t)*16);
    MEM_COPY(SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.StaticBucketStamp,gAdminOPCLatencyMonitorFlushlog.StaticBucketStamp,sizeof(uint64_t)*12);
    MEM_COPY(SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.StaticBucketLatency,gAdminOPCLatencyMonitorFlushlog.StaticBucketLatency,sizeof(uint16_t)*12);
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveBucketTimer = gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimer;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.StaticBucketStampUnit = gAdminOPCLatencyMonitorFlushlog.StaticBucketStampUnit;

    if(gAdminOPCLatencyMonitorFlushlog.DebugCounterTriggerSource){
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugCounterTriggerSource = gAdminOPCLatencyMonitorFlushlog.DebugCounterTriggerSource;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugLogStampUnits = gAdminOPCLatencyMonitorFlushlog.DebugLogStampUnits;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugLogMeasuredLatency = gAdminOPCLatencyMonitorFlushlog.DebugLogMeasuredLatency;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugLogLatencyStamp = gAdminOPCLatencyMonitorFlushlog.DebugLogLatencyStamp;
    }
}
#endif

static void Admin_CheckCoreIdle(void)
{
    if (gIdleFlag)
    {
        gIdleCount++;
        return;
    }
    else
    {
        gIdleFlag = TRUE;
    }

    if (gIdleCount) gIdleCount = 0;
    if (smIdlePwrDnRdy[_CPU_FUNC_]) smIdlePwrDnRdy[_CPU_FUNC_] = false;
}

DEFINE_INIT_ENTRY(ServiceLoop, ORDER_CREATE_TASK);
