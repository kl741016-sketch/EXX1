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

//=============================================================================
//
//! @file ExtraMain.c
//! @brief C main() routine for CLUSTER-2 CORE-1.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "MemoryMapShared.h"
#include "MemoryMapM7.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "HalIpcc.h"
#include "Ipc.h"
#include "SyncAck.h"
#include "HalTMP112.h"
#include "HalCpuSysTickM7.h"
#include "HalI2c.h"
#include "HalNvmeMi.h"
#include "NvmeMi.h"
#include "ExtraProcessorIpc.h"
#include "ExtraMain.h"
#include "FirmwareConfig.h"
#include "SharedVarsSoc.h"
#include "Timer.h"
#include "DataEncryption.h"
#include "HalTMP112.h"
#include "Tsensor.h"
#include "RegPmu.h"
#include "HalPmu.h"
#include "DAS.h"
#include "RegI2cPort0Interface.h"
#include "RegI2cPort1Interface.h"

#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDumpRecord.h"
#endif
#include "SysInfo.h"
#include "IdlePowerDown.h"
#include "HalPcieIrq.h"
#include "HalNvmeCent.h"
#include "HalUart.h"
#include "RegCounterTimer.h"
#include "RegClockPll.h"
#include "RegDfi.h"
#include "RegUart.h"
#include "RegUmctl2.h"
#include "WorkLoadLogMain.h"
#include "SharedVarsApi.h"
#include "TraceLogMain.h"
#include "TraceLog.h"
#include "TraceLogRecord.h"
#include "TraceLogSnapshot.h"
#include "FirmwareConfig.h"
#include "Fde.h"
#include "NvmeMi.h"
#include "WarmBootStatistics.h"
#include "HalNvmeBsrm.h"
#include "PersistentEventLog.h"

#include "Tcg.h"
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define SMART_ONE_HOUR   3600
#define SMART_ONE_MINUTE 60
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static Error_t  Extra_AdminVUCHandler(IpcAdminCmdEntry_t* pMsg);
#if CO_SUPPORT_DEVICE_SELF_TEST
Error_t         Extra_PlpCapTest(IpcAdminCmdEntry_t* pCmd);
#endif
static void     Extra_ThermalEntrance (void);
DRAM_CODE void Extra_ProcPurgeMpPreformat (IpcAdminCmdEntry_t* pMsg);
DRAM_CODE void Extra_MI_StoreToStatic(WarmBootBackUpExtraMI_t* ptr);
DRAM_CODE void Extra_MI_LoadFromStatic(WarmBootBackUpExtraMI_t* ptr);
#if (CO_SUPPORT_LOGPAGE_SMART)
void     Extra_NvmeSmartTimeCal         (void);
uint32_t Extra_MdlAreAnyCommandsPending (void);
void     Extra_OverHeatTimerUpdate      (void);
#endif
static void     TCG_SyncTcgStatusToHost(void);
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
SyncMgr_t   gSyncMgr;
uint32_t    gIdleCount;
bool        gIdleFlag;
uint32_t    origPllA;
uint32_t gIdlePwrdnTimeout  = 0;
uint32_t idleStatus         = cActive;
uint32_t gCtrlBusyTimeCount = 0;
uint32_t gWarnPeriodCnt     = 0;
uint32_t gCritPeriodCnt     = 0; 

uint32_t gBlinkCurrByte = 0;
const uint64_t gBlinkPattern[] =
{
    /*
        bit[7]  => 1:ON, 0:OFF
        bit[6:0]=> 50ms count
    */

    /* 0  | OFF |         */ 0x7F,
    /* 1  | ON  |         */ 0xFF,
    /* 2  |  A  | . _     */ 0x0C8C0484,
    /* 3  |  B  | _ . . . */ 0x0C8404840484048C,
    /* 4  |  C  | _ . _ . */ 0x0C84048C0484048C,
    /* 5  |  D  | _ . .   */ 0x0C840484048C,
    /* 6  |  E  | .       */ 0x0C84,
    /* 7  |  F  | . . _ . */ 0x0C84048C04840484,
    /* 8  |  G  | _ _ .   */ 0x0C84048C048C,
    /* 9  |  H  | . . . . */ 0x0C84048404840484,
    /* 10 |  I  | . .     */ 0x0C840484,
    /* 11 |  J  | . _ _ _ */ 0x0C8C048C048C0484,
    /* 12 |  K  | _ . _   */ 0x0C8C0484048C,
    /* 13 |  L  | . _ . . */ 0x0C840484048C0484,
    /* 14 |  M  | _ _     */ 0x0C8C048C,
    /* 15 |  N  | _ .     */ 0x0C84048C,
    /* 16 |  O  | _ _ _   */ 0x0C8C048C048C,
    /* 17 |     | rsvd    */ 0x7F,
    /* 18 |     | rsvd    */ 0x7F,
    /* 19 |     | rsvd    */ 0x7F,
    /* 20 |     | rsvd    */ 0x7F,
    /* 21 |     |         */ 0x0181,    // 50ms ON   -> 50ms OFF
    /* 22 |     |         */ 0x0A8A,    // 500ms ON  -> 500ms OFF
    /* 23 |     |         */ 0x1494,    // 1000ms ON -> 1000ms OFF
    /* 24 |     |         */ 0x0585,     // 2500ms ON -> 2500ms OFF
};

static const WarmBootStsTable_t cWarmBootStsTagExtra[] =
{
    {WARM_BOOT_TAG_EXTRA,     WARM_BOOT_STS_SIZE_EXTRA},
};
COMPILE_ASSERT(sizeof(cWarmBootStsTagExtra) == (cExtraBackUp_NumberOfTypes * sizeof(WarmBootStsTable_t)), "Check the size of cWarmBootStsTagLut!");

const WarmBootFuncTbl_t gExtraWarmBootStore[cExtraBackUp_NumberOfTypes] =
{
    {(WarmBootHandler_t)Extra_MI_StoreToStatic,         (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF | WARM_BOOT_ATTR_RECOVERY)},
};

const WarmBootFuncTbl_t gExtraWarmBootLoad[cExtraBackUp_NumberOfTypes] =
{
    {(WarmBootHandler_t)Extra_MI_LoadFromStatic,        (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF | WARM_BOOT_ATTR_RECOVERY)},
};

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
extern NvmeMiMgr_t gMiMgr[cMaxPortType+1];
extern uint8_t gMiCmdOpcode;
extern NvmeMiSSTA_t gPrevSSTA[cMaxPortType*cCmdSlotCount];
extern NvmeMiCtx_t gMiSendRespBuf[cMaxPortType];
extern NvmeMiCtx_t gMiRecvBuf[cMaxPortType*(cCmdSlotCount+1)];
extern NvmeMiCmdState_t gCmdState[cMaxPortType*cCommandCnt];
extern MctpMsgInfo_t gMctpXferInfo[cMaxPortType];
extern uint32_t gRespMsgSize[cMaxPortType*cCmdSlotCount];
extern NvmeMiXferPortType_t gMiProccesingPort;
extern uint32_t gAdminDataLength;
extern uint32_t gAdminDataOffset;
extern uint8_t  gCurrCmdSlot;
extern uint8_t  gVdmMiMsgBuf0[NVME_MI_LOADER_BUF_SIZE];
extern uint8_t  gVdmMiMsgBuf1[NVME_MI_LOADER_BUF_SIZE];
extern uint8_t  gVdmMctpMsgBuf[0x20];
extern uint8_t  gSmbMiMsgBuf0[NVME_MI_LOADER_BUF_SIZE];
extern uint8_t  gSmbMiMsgBuf1[NVME_MI_LOADER_BUF_SIZE];
extern uint8_t  gSmbMctpMsgBuf[0x20];

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------
extern void SendDiscoverNotifyCmd();
extern Error_t PcieVdmRecvIbMsg(uint16_t portId);
extern void NvmeMi_Dump(uint32_t para0, uint32_t para1);

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
DRAM_CODE void Extra_MI_StoreToStatic(WarmBootBackUpExtraMI_t* ptr)
{
    MEM_COPY(&(ptr->miBackup.gMiMgr[0]),         &gMiMgr[0],          (cMaxPortType+1)                * sizeof(NvmeMiMgr_t));
    MEM_COPY(&(ptr->miBackup.gNvmeMiInfo[0]),    &gNvmeMiInfo[0],     (cMaxPortType*cCmdSlotCount)    * sizeof(NvmeMiInfo_t));
    MEM_COPY(&(ptr->miBackup.gPrevSSTA[0]),      &gPrevSSTA[0],       (cMaxPortType*cCmdSlotCount)    * sizeof(NvmeMiSSTA_t));
    MEM_COPY(&(ptr->miBackup.gMiSendRespBuf[0]), &gMiSendRespBuf[0],  (cMaxPortType)                  * sizeof(NvmeMiCtx_t));
    MEM_COPY(&(ptr->miBackup.gMiRecvBuf[0]),     &gMiRecvBuf[0],      (cMaxPortType*(cCmdSlotCount+1))* sizeof(NvmeMiCtx_t));
    MEM_COPY(&(ptr->miBackup.gCmdState[0]),      &gCmdState[0],       (cMaxPortType*cCommandCnt)      * sizeof(NvmeMiCmdState_t));
    MEM_COPY(&(ptr->miBackup.gMctpXferInfo[0]),  &gMctpXferInfo[0],   (cMaxPortType)                  * sizeof(MctpMsgInfo_t));
    MEM_COPY(&(ptr->miBackup.gRespMsgSize[0]),   &gRespMsgSize[0],    (cMaxPortType*cCmdSlotCount)    * sizeof(uint32_t));
    MEM_COPY(&(ptr->miBackup.smMiAdmin64Byte[0]),&smMiAdmin64Byte[0], (4)                             * sizeof(NvmeMiAdminReqData_t));

    MEM_COPY(&(ptr->miBackup.gVdmMiMsgBuf0[0]),  &gVdmMiMsgBuf0[0],   NVME_MI_LOADER_BUF_SIZE);
    MEM_COPY(&(ptr->miBackup.gVdmMiMsgBuf1[0]),  &gVdmMiMsgBuf1[0],   NVME_MI_LOADER_BUF_SIZE);
    MEM_COPY(&(ptr->miBackup.gVdmMctpMsgBuf[0]), &gVdmMctpMsgBuf[0],  0x20);
    MEM_COPY(&(ptr->miBackup.gSmbMiMsgBuf0[0]),  &gSmbMiMsgBuf0[0],   NVME_MI_LOADER_BUF_SIZE);
    MEM_COPY(&(ptr->miBackup.gSmbMiMsgBuf1[0]),  &gSmbMiMsgBuf1[0],   NVME_MI_LOADER_BUF_SIZE);
    MEM_COPY(&(ptr->miBackup.gSmbMctpMsgBuf[0]), &gSmbMctpMsgBuf[0],  0x020);

    ptr->miBackup.gMiProccesingPort = gMiProccesingPort;
    ptr->miBackup.gAdminDataLength  = gAdminDataLength;
    ptr->miBackup.gAdminDataOffset  = gAdminDataOffset;
    ptr->miBackup.gCurrCmdSlot      = gCurrCmdSlot;

    // Debug_Log(cLogSysInfo, cLogInfo, ("[EXTRA] Mgr backup Done\n"));
}

DRAM_CODE void Extra_MI_LoadFromStatic(WarmBootBackUpExtraMI_t* ptr)
{
    /*
       Do NOT recover miMctpOps,
       read/send function pointer should be assgined by init process.
    */
    gMiMgr[0].mctpMsgList = ptr->miBackup.gMiMgr[0].mctpMsgList;
    gMiMgr[1].mctpMsgList = ptr->miBackup.gMiMgr[1].mctpMsgList;
    gMiMgr[2].mctpMsgList = ptr->miBackup.gMiMgr[2].mctpMsgList;

    MEM_COPY(&gNvmeMiInfo[0],    &(ptr->miBackup.gNvmeMiInfo[0]),    (cMaxPortType*cCmdSlotCount)    * sizeof(NvmeMiInfo_t));
    MEM_COPY(&gPrevSSTA[0],      &(ptr->miBackup.gPrevSSTA[0]),      (cMaxPortType*cCmdSlotCount)    * sizeof(NvmeMiSSTA_t));

    gMiSendRespBuf[0].msgInfo = ptr->miBackup.gMiSendRespBuf[0].msgInfo;
    gMiSendRespBuf[1].msgInfo = ptr->miBackup.gMiSendRespBuf[1].msgInfo;

    MEM_COPY(&gMiRecvBuf[0],     &(ptr->miBackup.gMiRecvBuf[0]),     (cMaxPortType*(cCmdSlotCount+1))* sizeof(NvmeMiCtx_t));
    MEM_COPY(&gRespMsgSize[0],   &(ptr->miBackup.gRespMsgSize[0]),   (cMaxPortType*cCmdSlotCount)    * sizeof(uint32_t));
    MEM_COPY(&gMctpXferInfo[0],  &(ptr->miBackup.gMctpXferInfo[0]),  (cMaxPortType)                  * sizeof(MctpMsgInfo_t));
    MEM_COPY(&smMiAdmin64Byte[0],&(ptr->miBackup.smMiAdmin64Byte[0]),(4)                             * sizeof(NvmeMiAdminReqData_t));

    gMiProccesingPort = ptr->miBackup.gMiProccesingPort;
    gAdminDataLength  = ptr->miBackup.gAdminDataLength;
    gAdminDataOffset  = ptr->miBackup.gAdminDataOffset;
    gCurrCmdSlot      = ptr->miBackup.gCurrCmdSlot;

    MEM_COPY(&gVdmMiMsgBuf0[0],  &(ptr->miBackup.gVdmMiMsgBuf0[0]),  NVME_MI_LOADER_BUF_SIZE);
    MEM_COPY(&gVdmMiMsgBuf1[0],  &(ptr->miBackup.gVdmMiMsgBuf1[0]),  NVME_MI_LOADER_BUF_SIZE);
    MEM_COPY(&gVdmMctpMsgBuf[0], &(ptr->miBackup.gVdmMctpMsgBuf[0]), 0x20);
    MEM_COPY(&gSmbMiMsgBuf0[0],  &(ptr->miBackup.gSmbMiMsgBuf0[0]),  NVME_MI_LOADER_BUF_SIZE);
    MEM_COPY(&gSmbMiMsgBuf1[0],  &(ptr->miBackup.gSmbMiMsgBuf1[0]),  NVME_MI_LOADER_BUF_SIZE);
    MEM_COPY(&gSmbMctpMsgBuf[0], &(ptr->miBackup.gSmbMctpMsgBuf[0]), 0x20);

    gMiMgr[0].miMctpOps.xferInfo = &gMctpXferInfo[0];
    gMiMgr[1].miMctpOps.xferInfo = &gMctpXferInfo[1];

    gMiRecvBuf[0].msg.payload = &gVdmMiMsgBuf0[0];
    gMiRecvBuf[1].msg.payload = &gVdmMiMsgBuf1[0];
    gMiRecvBuf[2].msg.payload = &gVdmMctpMsgBuf[0];
    gMiRecvBuf[3].msg.payload = &gSmbMiMsgBuf0[0];
    gMiRecvBuf[4].msg.payload = &gSmbMiMsgBuf1[0];
    gMiRecvBuf[5].msg.payload = &gSmbMctpMsgBuf[0];

    MEM_COPY(&gCmdState[0],      &(ptr->miBackup.gCmdState[0]),      (cMaxPortType*cCommandCnt)      *sizeof(NvmeMiCmdState_t));

    Debug_Log(cLogSysInfo, cLogInfo, ("[EXTRA] Mgr Restore Pass\n"));
}

DRAM_CODE void LED_Blinking(void)
{
    // D_PRINTF("smLedBlinkInfo.BlinkPatternIdx|%d\n", smLedBlinkInfo.BlinkPatternIdx);
    if (smLedBlinkInfo.BlinkCnt == 0)
    {
        smLedBlinkInfo.BlinkByteIdx++;
        gBlinkCurrByte = (gBlinkPattern[smLedBlinkInfo.BlinkPatternIdx] >> (smLedBlinkInfo.BlinkByteIdx * 8)) & 0xFF;

        if (gBlinkCurrByte == 0)
        {
            smLedBlinkInfo.BlinkByteIdx = 0;
            gBlinkCurrByte = (gBlinkPattern[smLedBlinkInfo.BlinkPatternIdx] >> (smLedBlinkInfo.BlinkByteIdx * 8)) & 0xFF;
            //D_PRINTF("\n");
        }

        smLedBlinkInfo.BlinkCnt = (gBlinkCurrByte & 0x7F) - 1;

        if (gBlinkCurrByte & 0x80)
        {
            //D_PRINTF("T");
            HalApb_SetGpioOutputValue(cPin11, FALSE);
        }
        else
        {
            //D_PRINTF("off");
            HalApb_SetGpioOutputValue(cPin11, TRUE);
        }
    }
    else
    {
        smLedBlinkInfo.BlinkCnt--;
    }
}

DRAM_CODE static void Extra_IrqHandle(uint32_t param)
{
    // D_PRINTF("[EXTR] IRQ Handle\n");
    HalIpcc_ClearIrq(_CLUSTER_, _CORE_, IPCC_IRQ_CMDCOMPTLT);
    if (PLP_CHECK_STATUS(PLP_DISCHARGE) && (smPlpCoreStat[CPU_FUNC_HOST_MAIN] == TRUE))
    {
        // D_PRINTF("[EXTR] IRQ Dump\n");
        #if (PLP_FAIL_FACTOR)
        DebugDump_PlpExDump();
        #endif
        BEGIN_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
        smPlpExceptionDumpBmp |= BIT(_CPU_FUNC_);
        END_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
    }
}
#if (TCG_ENABLE && TCG_WRITE_LOOP_TEST)
DRAM_CODE static void Extra_TCGPatrolWrite(void)
{
    if (gEnableTCGTest)
    {
        SRAND(HalTimer_ReadGlobalTimerTick());
        uint32_t* pTmp = &gTcgTmpBuf[0];
        uint32_t  bitMap = RANDOM(DWORD_MASK);
        uint32_t  laaS   = RANDOM(TCG_MBRDS_LAA_CNT - 32 - 1);
        uint8_t   laaCnt = RANDOM(32) + 1; //1-32

        Debug_Log(cLogPlp, cLogInfo, ("[TCG] BMP|%X laaS|%d laaCnt|%d\n", bitMap, laaS, laaCnt));
        pTmp[0] = 0x11111111 + laaCnt;
        pTmp[1] = 0x22222222;
        pTmp[2] = 0x33333333;
        pTmp[3] = 0x44444444;
        TCG_WriteLAA(laaS, laaCnt, (U8*)gTcgTmpBuf, bitMap, 0x0, TRUE);
    }
}
#endif
DRAM_CODE static void Extra_ResultCapTestIrqHandle(void)
{
    Error_t error = cEcNoError;
    uint8_t retryCnt = 3;
    capTResult_t capTResult = {0};
    capTResult = Plp_GetI2cDoneCapTest();
    while (capTResult.capacitance == 0 && retryCnt)
    {
        HalI2c_Enable(cI2cPort0, DISABLE);
        HalI2c_Enable(cI2cPort0, ENABLE);
        capTResult = Plp_GetI2cDoneCapTest();
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Retry...\n"));
        retryCnt--;
    }
    Debug_Log(cLogPlp, cLogInfo, ("[PLP ] BU1.2|%d.%d(mV) DisC|%d(ms), Cap = %d(uF)\n",
                                capTResult.backVol1,
                                capTResult.backVol2,
                                capTResult.disChargeTime,
                                capTResult.capacitance));
    #if (PLP_TRACELOG)
    TracelogPlpCommon_t traceLog = {0};
    traceLog.dw[0] = capTResult.backVol1;
    traceLog.dw[1] = capTResult.backVol2;
    traceLog.dw[2] = capTResult.disChargeTime;
    traceLog.dw[3] = capTResult.capacitance;
    TRACELOG_RECORD_INFO(cTrPlpCapTestResultRunTime, &traceLog, sizeof(uint32_t) * 4);
    #endif
    // Enter Admin mode and send Warning
    if (capTResult.capacitance < PLP_DISC_LOW_BDY_CAP)
    {
        IpcAdminStatusEntry_t adminStsEntry = {0};
        adminStsEntry.opcode    = cPlpTriggerWarn;
        adminStsEntry.plpTest   = TRUE;
        do
        {
            error = Extra_SendSyncMsg(cExAd_SqSyncCmd, (void*)&adminStsEntry, sizeof(MsgSync_t));
        } while (error != cEcNoError);

        #if (PLP_FAIL_FACTOR)
        DebugDump_Trigger(MAIN_STOP_PLP_CAP_FAILED, 0, 0, __FILE__, __LINE__);
        #endif
    }
    else
    {
        smPlpCapWarning = FALSE;
    }
    // Disable timer
    HalSysTick_TimerEnable(cPlpCapTestResult, false);
}

DRAM_CODE static void Extra_IssueCapTestIrqHandle(void)
{
    if (!smIssueCapTest)
    {
        Error_t error = cEcNoError;
        uint8_t retryCnt = 3;
        error = Plp_GetI2cIssueCapTest();
        while (error && retryCnt)
        {
            HalI2c_Enable(cI2cPort0, DISABLE);
            HalI2c_Enable(cI2cPort0, ENABLE);

            #if (PLP_TRACELOG)
            TracelogPlpCommon_t traceLog = {0};
            traceLog.dw[0] = error << retryCnt;
            TRACELOG_RECORD_INFO(cTrPlpCapTestPatrol, &traceLog, sizeof(uint32_t) * 1);
            #endif
            error = cEcNoError;
            error = Plp_GetI2cIssueCapTest();
            retryCnt--;
        }
        HalSysTick_RegisterTimer(cPlpCapTestResult, PLP_CAPTEST_CHK_TIME, Extra_ResultCapTestIrqHandle, cSysTickModeContinuous);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Issue Patrol capTest\n"));
        #if (PLP_TRACELOG)
        TracelogPlpCommon_t traceLog = {0};
        traceLog.dw[0] = error;
        TRACELOG_RECORD_INFO(cTrPlpCapTestPatrol, &traceLog, sizeof(uint32_t) * 1);
        #endif
    }
}

DRAM_CODE static void Extra_IssueEmergencyCapTestIrqHandle(void)
{
    #if (!(CHK_FW_TYPE(FW_AGING)))
    if (smEmergencyCapTest)
    {
        Error_t error = cEcNoError;
        uint8_t retryCnt = 3;
        error = Plp_GetI2cIssueCapTest();
        while (error && retryCnt)
        {
            HalI2c_Enable(cI2cPort0, DISABLE);
            HalI2c_Enable(cI2cPort0, ENABLE);

            #if (PLP_TRACELOG)
            TracelogPlpCommon_t traceLog = {0};
            traceLog.dw[0] = error << retryCnt;
            TRACELOG_RECORD_INFO(cTrPlpCapTestEmergency, &traceLog, sizeof(uint32_t) * 1);
            #endif
            error = cEcNoError;
            error = Plp_GetI2cIssueCapTest();
            retryCnt--;
        }
        HalSysTick_RegisterTimer(cPlpCapTestResult, PLP_CAPTEST_CHK_TIME, Extra_ResultCapTestIrqHandle, cSysTickModeContinuous);
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Issue Emergency capTest\n"));
        smEmergencyCapTest = FALSE;
        #if (PLP_TRACELOG)
        TracelogPlpCommon_t traceLog = {0};
        traceLog.dw[0] = error;
        TRACELOG_RECORD_INFO(cTrPlpCapTestEmergency, &traceLog, sizeof(uint32_t) * 1);
        #endif
    }
    #endif
}

#if (CO_SUPPORT_LOGPAGE_SMART)
void Extra_NvmeSmartTimeCal (void)
{
    Debug_Log(cLogNvme, cLogDebug, ("[SMART] Timer %d\n", pwrOnSec));
    if(pwrOnSec++ >= SMART_ONE_HOUR)
    {
        // Reset timer
        pwrOnSec = 0;

        if((pwrOnHrs[0] + 1) < pwrOnHrs[0])
        {
            if((pwrOnHrs[1] + 1) > pwrOnHrs[1])
            {
                pwrOnHrs[0]++;
                pwrOnHrs[1]++;
            }
        }
        else
        {
            pwrOnHrs[0]++;
        }
    }

    // Check controller busy
    if(Extra_MdlAreAnyCommandsPending())
    {
        ctrlBusyTimems++;
        if(gCtrlBusyTimeCount++ >= SMART_ONE_MINUTE)
        {
            // Reset Counter
            gCtrlBusyTimeCount = 0;

            if((ctrlBusyTime[0] + 1) < ctrlBusyTime[0])
            {
                if((ctrlBusyTime[1] + 1) > ctrlBusyTime[1])
                {
                    ctrlBusyTime[1]++;
                    ctrlBusyTime[0]++;
                }
            }
            else
            {
                ctrlBusyTime[0]++;
            }
        }
    }

    // Check Critial Warning
    Extra_OverHeatTimerUpdate();
}

uint32_t Extra_MdlAreAnyCommandsPending (void)
{
    // uint32_t adminCmdActive;
    uint32_t ioCmdActive;
    uint32_t ioCmdIndexAvailableCounter;
    bool result = FALSE;

    static const uint32_t cFwMaxIoCmdIndex=(NUMBER_OF_HW_IO_CMD - (FALSE ? 2 : 0));  // Due to Index 0 have xfer not done issue so decrease 2 to check if controller is busy or not

    //do not check admin
    //adminCmdActive = rNvmeDataMngr.dataManagerCtrl0.b.DATM_ACMD_CABM;
    ioCmdIndexAvailableCounter = HalNvme_BsrmGetCiabmCount();
    ioCmdActive = ioCmdIndexAvailableCounter < cFwMaxIoCmdIndex;

    if (ioCmdActive) // (!adminCmdActive) &&
    {
        result = TRUE;
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief OverHeat Timer Update.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Extra_OverHeatTimerUpdate(void)
{
    int32_t   temperature   = 0;
    int32_t   warnThreshold = 0;
    int32_t   critThreshold = 0;

    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    int8_t    overTemperature;
    #endif

    temperature        = smTempRawData.compTempRaw;
    warnThreshold      = WCTEMP;
    critThreshold      = CCTEMP;

    if (temperature == ERRORTEMP) return;

    if (temperature > warnThreshold)
    {
        if (temperature > critThreshold)
        {
            if (gCritPeriodCnt++ >= SMART_ONE_MINUTE)
            {
                if (overHeatCritTime < 0xFFFFFFFF)
                {
                    overHeatCritTime++;
                }
                gCritPeriodCnt = 0;
            }
            
            #if (CO_SUPPORT_LOGPAGE_PERSISTENTLOG)
            if((gTemperatureCritFlag == FALSE) && (temperature < 0xffff))
            {
                overTemperature = temperature - critThreshold;

                UpdatePersistentThermalEvent(overTemperature, 0x02);
                BIT_SET(SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn, B_1);
                UpdatePersistentHardwareEvent(cCRITICAL_WARN, 0);
                gTemperatureCritFlag = TRUE;
                gTemperatureWarnFlag = TRUE;
                Debug_Log(cLogMonitor, cLogDebug, ("[PEL] 0x2 temp|0x%d crit|0x%d Flag|%d\n",temperature, critThreshold, gTemperatureCritFlag));
            }
            #endif
        }
        else if (temperature > warnThreshold)
        {
            if (gWarnPeriodCnt++ >= SMART_ONE_MINUTE)
            {
                if (overHeatWarnTime < 0xFFFFFFFF)
                {
                    overHeatWarnTime++;
                }
                gWarnPeriodCnt = 0;
            }

            #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
            if((gTemperatureWarnFlag == FALSE) && (temperature < 0xffff))
            {
                overTemperature = temperature - warnThreshold;
                UpdatePersistentThermalEvent(overTemperature, 0x01);
                UpdatePersistentHardwareEvent(cCRITICAL_WARN, 0);
                gTemperatureWarnFlag = TRUE;
                Debug_Log(cLogMonitor, cLogDebug, ("[PEL] 0x1 temperature|0x%d warnThreshold|0x%d Flag|%d\n", temperature, warnThreshold, gTemperatureWarnFlag));
            }
            #endif
        }
    }

    #if (CO_SUPPORT_LOGPAGE_PERSISTENTLOG)
    if ((temperature < warnThreshold) && (gTemperatureWarnFlag == TRUE))
    {
        Debug_Log(cLogMonitor, cLogDebug, ("[PEL] 0x88 temp|0x%d warn|0x%d Flag|%d %d\n", temperature, warnThreshold, gTemperatureWarnFlag, gTemperatureCritFlag));
        overTemperature = warnThreshold - temperature;
        UpdatePersistentThermalEvent(overTemperature, 0x88);
        gTemperatureWarnFlag = FALSE;
        gTemperatureCritFlag = FALSE;
    }
    #endif
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief  Extra Manual One Time Initial Function

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void Extra_ManualOneTimeInit(void)
{
    D_PRINTF("[EXTR] Manual OneTimeInit\n");
    FirmwareConfig_t* pFwCfg    = FirmwareConfig_GetFirmwareConfigPtr(true);
    InitBootMode_t initBootMode = pFwCfg->bootMode;

    // SyncAck_InitSyncMgr((SyncMgr_t*)(&gSyncMgr));

    //Init NVMe-MI
    NvmeMi_ExtraOneTimeInit();
    SET_INIT_BMP(cInitBmpExtraMIDone);

    // Wait Until IPCC is Enabled
    if (!HalIpcc_IsEnabled())
    {
        while (!HalIpcc_IsEnabled());
    }
    SET_INIT_BMP(cInitBmpExtraIPCCDone);

    bool bTimeout = false;
    Mrvl_WaitUntil((CHK_INIT_BMP((CPU_FUNC_LUT_MAIN), cInitBmpLutSysInfo)), 160000 * 1000, &bTimeout);
    TraceLog_OneTimeInit(initBootMode);
    TraceLogMain_Initialize();
    SET_INIT_BMP(cInitBmpExtraTraceLog);

    // Init AES
    DataEncryption_Init1();
    SET_INIT_BMP(cInitBmpExtraLoadEhsmPie);
    #if CO_SUPPORT_FDE
    Fde_OneTimeInit();
    #endif
    SET_INIT_BMP(cInitBmpExtraAes);

    HalSysTick_Init();
    SET_INIT_BMP(cInitBmpExtraSystemTimer);

    #if (THERMAL_BLOCKING_MODE != TRUE)
    I2cCmd_OneTimeInit();
    SET_INIT_BMP(cInitBmpExtraI2C);
    #endif

    Tsensor_OneTimeInit();
    Temperature_OneTimeInit();
    TMP112_OneTimeInit();
    SET_INIT_BMP(cInitBmpExtraThermal);

    WarmBoot_OneTimeInit(gExtraWarmBootLoad, gExtraWarmBootStore, cWarmBootStsTagExtra, cExtraBackUp_NumberOfTypes, initBootMode);
    if(initBootMode == cInitBootFwUpdated || initBootMode == cInitBootRecovery)
    {
        WarmBoot_LoadFromStaticArea(_CPU_FUNC_);
    }

    //WLL
    #if (WORKLOADLOG_ENABLE == TRUE)
        WorkLoadLogMain_OneTimeInit(initBootMode);
    #endif

    #if (CHK_FW_TYPE(FW_NORMAL))
    LED_OneTimeInit();
    DAS_OneTimeInit();
    #endif

    // PLP related
    #if (_PLP_ != PLP_NONE)
    // Wait Sysinfo ready
    // bool bTimeout = false;
    // Mrvl_WaitUntil((CHK_INIT_BMP((CPU_FUNC_LUT_MAIN), cInitBmpLutSysInfo)), 160000 * 1000, &bTimeout);
    Plp_SecTimeInit(0);
    HalIrqNvic_SetPriority(cIrqIpccInt1, cIrqPriorityLevel0);
    HalIrqNvic_RegisterIrqHandler(cIrqIpccInt1, Extra_IrqHandle, ENABLE);
    HalSysTick_RegisterTimer(cPlpCapTestEmergency, PLP_CAP_EMERGENCY_CHK_PERIOD * 1000, Extra_IssueEmergencyCapTestIrqHandle, cSysTickModeContinuous);
    if (SYSINFO->d.MiscData.d.plpPatrolVucTag) {HalSysTick_RegisterTimer(cPlpCapTestIssue, PLP_CAP_TEST_PERIOD_VUC * 1000, Extra_IssueCapTestIrqHandle, cSysTickModeContinuous);}
    else                                       {HalSysTick_RegisterTimer(cPlpCapTestIssue, PLP_CAP_TEST_PERIOD     * 1000, Extra_IssueCapTestIrqHandle, cSysTickModeContinuous);}
    // HalSysTick_RegisterTimer(cPlpCapTestIssue, 3600 * 1000, Extra_IssueCapTestIrqHandle, cSysTickModeContinuous);
    #endif

    #if (_TCG_ != TCG_NONE)
    #if (TCG_ENABLE)
        Tcg_OneTimeInit();
        #if (TCG_WRITE_LOOP_TEST)
        HalSysTick_RegisterTimer(cTcgWriteTest, 5000, Extra_TCGPatrolWrite, cSysTickModeContinuous);
        #endif
    #endif
    #endif

    #if SUPPORT_POWER_DOWN
    gIdleCount = 0;
    gIdleFlag  = TRUE;
    origPllA = rClockAndPll.pllaControl1.all;
    #endif

    //LED
    HalApb_ConfigGpio(cPin11, cOutput, TRUE);
    TCG_SyncTcgStatusToHost();
    ///< Run Time print temerature info per sec
    #if (NAND_TEMPERATURE_DETECT == TRUE)
    HalSysTick_RegisterTimer(cDumpLog, 1000, Temperature_DumpI2cDeviceValue, cSysTickModeContinuous);
    #endif

    #if (CO_SUPPORT_LOGPAGE_SMART)
    gCtrlBusyTimeCount   = 0;
    gWarnPeriodCnt       = 0;
    gCritPeriodCnt       = 0;
    gTemperatureWarnFlag = 0;
    gTemperatureCritFlag = 0; 
    pwrOnSec             = SYSINFO->d.LogInfo.d.LogSmart.pwrOnSec;
    HalSysTick_RegisterTimer(cNvmeSmart, 1000, Extra_NvmeSmartTimeCal, cSysTickModeContinuous);
    #endif
    
    #if(_MODEL_TYPE_ == TYPE_E3S)
    SmbusReset_RegisterIsr();
    #endif

    // Enable I2C for SpinLock function Init done
    #if (I2C_SPINLOCK_WORKAROUND)
    HalI2c_Enable(cI2cPort1, ENABLE);
    #endif

}

void TCG_SyncTcgStatusToHost(void)
{
    uint32_t* pEntry = NULL;

    if((pEntry = (uint32_t*)HalIpcc_RequestProducerQueueEntry(gExIpccSqMgr[cExHp_SqTcgCmd], sizeof(uint32_t))) != NULL)
    {
        *pEntry = cExtraSyncTcgStatus;
        HalIpcc_UpdateProducerQueueWrPtr(gExIpccSqMgr[cExHp_SqTcgCmd], sizeof(uint32_t));
    }
}
//-----------------------------------------------------------------------------
/**
    Admin VUC Msg Handler

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t Extra_AdminVUCHandler(IpcAdminCmdEntry_t* pMsg)
{
    Error_t    result = cEcError;
    MsgSync_t  adminStsEntry;
    MsgVsc_t * pVscMsg;
    pVscMsg = (MsgVsc_t*) pMsg;
    D_PRINTF("[EXTRA] Receive Vendor cmdOP|%x, SubOP|%x\n", pVscMsg->hdr.b.opCode, pVscMsg->subOpCode);

    switch(pVscMsg->subOpCode)
    {
        #if (_PLP_ != PLP_NONE)
        case cVscHwCheckPLP:
        {
            Error_t error = cEcNoError;
            uint8_t healthPct;

            healthPct = Plp_VscHwCheck(pVscMsg);

            MEM_CLR((void *)&adminStsEntry, sizeof(MsgSync_t));

            ((IpcAdminStatusEntry_t*)&adminStsEntry)->plpTest   = TRUE;
            ((IpcAdminStatusEntry_t*)&adminStsEntry)->param1    = healthPct;
            do
            {
                error = Extra_SendSyncMsg(cExAd_SqSyncCmd, (void*)&adminStsEntry, sizeof(MsgSync_t));
            } while (error != cEcNoError);
            result = cEcNoError;
            break;
        }
        case cVscSRSPLP:
        {
            Error_t error = cEcNoError;
            capTResult_t capTResult = {0};
            Plp_ForeceWaitCapTestDone(&capTResult);
            Debug_Log(cLogPlp, cLogDebug, ("[PLP ] BU1.2|%d.%d(mV) DisC|%d(ms), Cap = %d(uF)\n",
                                                    capTResult.backVol1,
                                                    capTResult.backVol2,
                                                    capTResult.disChargeTime,
                                                    capTResult.capacitance));

            MEM_CLR((void *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));

            ((IpcAdminStatusEntry_t*)&adminStsEntry)->opcode    = cVscSRSPLP;
            ((IpcAdminStatusEntry_t*)&adminStsEntry)->plpTest   = TRUE;
            ((IpcAdminStatusEntry_t*)&adminStsEntry)->param0    = capTResult.capacitance;
            ((IpcAdminStatusEntry_t*)&adminStsEntry)->param1    = capTResult.disChargeTime;
            ((IpcAdminStatusEntry_t*)&adminStsEntry)->param2    = capTResult.backVol1;
            ((IpcAdminStatusEntry_t*)&adminStsEntry)->param3    = capTResult.backVol2;

            do
            {
                error = Extra_SendSyncMsg(cExAd_SqSyncCmd, (void*)&adminStsEntry, sizeof(MsgSync_t));
            } while (error != cEcNoError);
            result = cEcNoError;
            break;
        }
        case cVscSRSPlpPatrol:
        {
            Error_t error = cEcNoError;

            Debug_Log(cLogPlp, cLogInfo,("[PLP ] Set Patrol Cycle Time\n"));
            HalSysTick_RegisterTimer(cPlpCapTestIssue, PLP_CAP_TEST_PERIOD_VUC * 1000, Extra_IssueCapTestIrqHandle, cSysTickModeContinuous);

            ((IpcAdminStatusEntry_t*)&adminStsEntry)->opcode    = cVscSRSPlpPatrol;
            ((IpcAdminStatusEntry_t*)&adminStsEntry)->plpTest   = TRUE;

            do
            {
                error = Extra_SendSyncMsg(cExAd_SqSyncCmd, (void*)&adminStsEntry, sizeof(MsgSync_t));
            } while (error != cEcNoError);
            result = cEcNoError;
            break;
        }
        #endif
        default:
        {
            ASSERT(0);
            break;
        }
    }
    return result;
}
//-----------------------------------------------------------------------------
/**
    Extra Process Purge Mp Preformat

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Extra_ProcPurgeMpPreformat (IpcAdminCmdEntry_t* pMsg)
{
    // Clear WLL
    WorkLoadLogMain_PurgeMpPreformat();

    // Clear TraceLog
    TraceLogBlock_ClearTraceLog();
    TraceLogMain_ProcErase();

    IpcAdminStatusEntry_t msg = {0};

    msg.pCallBack = pMsg->pCallBack;
    msg.hostCmdId = pMsg->hostCmdId;
    msg.clusterId = (_CLUSTER_);
    msg.coreId    = (_CORE_);

    Extra_SendSyncMsg(cExAd_SqAdCmd, &msg, sizeof(IpcAdminStatusEntry_t));
}

//-----------------------------------------------------------------------------
/**
    Extra Sync Msg Processor

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void Extra_ProcAdm_Ipcc(void)
{
    Error_t    result;
    IpcAdminCmdEntry_t* pCmd = (IpcAdminCmdEntry_t*)HalIpcc_PopConsumerQueueEntry(gExIpccCqMgr[cAdEx_CqAdCmd], sizeof(IpcAdminCmdEntry_t));
    if (pCmd != NULL)
    {
        if (gIdleFlag) gIdleFlag = FALSE;
        Debug_Log(cLogHost, cLogAllLevels, ("[Extra] IPCC recv idx|%u opCode|%X\n", cAdEx_CqAdCmd, pCmd->opCode));

        if ((pCmd->opCode == cExtraOpTcgSend) || (pCmd->opCode == cExtraOpTcgReceive))
        {
            #if (TCG_ENABLE)
            Tcg_SecurityCmd(pCmd);
            TCG_SyncTcgStatusToHost();
            #endif
        }
        else if(pCmd->opCode == cExtraOpProcAdminCmd)
        {
            #if (TCG_ENABLE)
            Tcg_ProcAdminCmd(pCmd);
            #endif
        }
        #if (DEBUGDUMP_ENABLE)
        else if (pCmd->opCode == cIpcOpcExtraDebugDump)
        {
            DebugDumpRecord_CaptureData(0);
        }
        #endif
        else if (pCmd->opCode == cExtraOpDASblink)
        {
            isBootSts = FALSE;
            DAS_Blinking((IpcAdminCmdEntry_t*)pCmd);
        }

        #if CO_SUPPORT_DEVICE_SELF_TEST
        else if(pCmd->opCode == cExtraOpDstPlpTest)
        {
            result = Extra_PlpCapTest(pCmd);
        }
        #endif
        #if (WORKLOADLOG_ENABLE)
        else if (pCmd->opCode == cExtraOpWorkLoadLog)
        {
            WorkLoadLogMain_SetIntervalTime(pCmd->dw[0]);
        }
        #endif
        else if (pCmd->opCode == cExtraOpPurgeMp)
        {
            Extra_ProcPurgeMpPreformat(pCmd);
        }
        else if (pCmd->opCode == cExtraOpFormat)
        {
            #if TCG_ENABLE
            Tcg_ResetKey(pCmd, cExtraOpFormat);
            #else
            Fde_FormatResetKey(pCmd, cExtraOpFormat);
            #endif
        }
        else if (pCmd->opCode == cExtraOpFdeSanitize)
        {
            #if TCG_ENABLE
            Tcg_ResetKey(pCmd, cExtraOpFdeSanitize);
            #else
            Fde_FormatResetKey(pCmd, cExtraOpFdeSanitize);
            #endif
        }
        else if (pCmd->opCode == cExtraOpHctm)
        {
            Temperature_SetHCTM(pCmd->hctm.isEnable, pCmd->hctm.mt1Temp, pCmd->hctm.mt2Temp);
        }
        else if (pCmd->opCode == cExtraOpPowerState)
        {
            Temperature_SetPowerState(pCmd->pwrSt.stateLevel);
        }
        #if (_PLP_ != PLP_NONE)
        else if(pCmd->opCode == cExtraOpSvcPlp)
        {
            Extra_AdminVUCHandler(pCmd);
        }
        #endif

        #if TCG_FS_BLOCK_SID_AUTH
        #if (TCG_ENABLE)
        else if (pCmd->opCode == cExtraTcgHardReset)
        {
            TcgHardReset();
        }
        #endif
        #endif
        HalIpcc_UpdateConsumerQueueRdPtr(gExIpccCqMgr[cAdEx_CqAdCmd], sizeof(IpcAdminCmdEntry_t));
    }
}

void Extra_DisableIrq(void)
{
    // Disable I2c
    HalI2c_DisableIntr(cI2cPort0, cNumberOfI2cIrq);
    HalIrqNvic_Disable(cIrqI2c0);

    // Disable SMBus
    HalI2c_DisableIntr(cI2cPort1, cNumberOfI2cIrq);
    HalIrqNvic_Disable(cIrqI2c1);
    HalI2c_Enable(cI2cPort1, FALSE);

    // Disable GPIO
    HalPmu_CtrlGpioIntr(DISABLE, 0);

    // Disable MI
    HalIrqNvic_Disable(cIrqNvmeInt0);
    HalNvmeMi_EnIntr(cIntPcieVdmAll, DISABLE);
    HalNvmeMi_ClearIntrStatus(cIntPcieVdmAll);
    HalNvme_CentralControlConfigureInterrupt(cNvmeIntrMsgIf, FALSE);
}

static void Extra_ProcHostMsg(void)
{
    Error_t    result;
    MsgMisc_t* pCmd = (MsgMisc_t*)HalIpcc_PopConsumerQueueEntry(gExIpccCqMgr[cHpEx_Misc], sizeof(MsgMisc_t));
    if (pCmd != NULL)
    {
        if (gIdleFlag) gIdleFlag = FALSE;
        Debug_Log(cLogHost, cLogAllLevels, ("[Extra] IPCC recv idx|%u opCode|%X\n", cHpEx_Misc, pCmd->hdr.b.opCode));

        if (pCmd->hdr.b.opCode == cIpcOpcFwUpdtOTF)
        {
            FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
            uint8_t bootMode = pFwCfg->bootMode;
            smTrCloseIpcFlag = true;
            Extra_SendTcgMsg((void*)pCmd);
            Debug_Log(cLogFwImage, cLogInfo, ("cIpcOpcFwUpdtOTF...%x\n", rPmu.socRomSafemodeSetting[0]));
            HalIpcc_UpdateConsumerQueueRdPtr(gExIpccCqMgr[cHpEx_Misc], sizeof(MsgMisc_t));
            HalSysTick_Reset();
            Extra_DisableIrq();
            WarmBoot_StoreStaticArea(_CPU_FUNC_, bootMode);
            TracelogSnapshot_NorWrite();
            // HalCpu_WaitForFwUpdated(_CPU_FUNC_, &rPmu.socRomSafemodeSetting[0]);
            // uint32_t* otfStatus = (uint32_t*)&(FirmwareConfig_GetFirmwareConfigPtr(FALSE)->otfStatus);
            volatile uint32_t* otfStatus = &rPmu.socRomSafemodeSetting[0];
            HalCpu_WaitForFwUpdated(_CPU_FUNC_, otfStatus);
        }
        else
        {
            Debug_Log(cLogHost, cLogAllLevels, ("[Extra] IPCC recv idx|%u opCode|%X Unknown\n", cHpEx_Misc, pCmd->hdr.b.opCode));
            ASSERT(0);
        }
        HalIpcc_UpdateConsumerQueueRdPtr(gExIpccCqMgr[cHpEx_Misc], sizeof(MsgMisc_t));
    }
}


//-----------------------------------------------------------------------------
/**
    Extra Sync Msg Processor

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
static void Extra_ProcSyncMsg(void)
{
    MsgSync_t* pMsg = NULL;
    uint32_t OrgfwRdPtr = gExIpccCqMgr[cAdEx_CqSyncCmd]->queueMgr.cq.fwRdPtr;

    pMsg = (MsgSync_t *)HalIpcc_PopConsumerQueueEntry(gExIpccCqMgr[cAdEx_CqSyncCmd], sizeof(MsgSync_t));

    if (pMsg != NULL)
    {
        if (gIdleFlag) gIdleFlag = FALSE;

        D_PRINTF("[Sync] Extra Op:%d\n", cAdEx_CqSyncCmd, pMsg->hdr.b.opCode);
        if (pMsg->hdr.b.opCode == cExtraOpMiAdmin)
        {
            MsgMi_t* pMiMsg = (MsgMi_t*)pMsg;
            switch (pMiMsg->msgType)
            {
                case 0x01:
                    NvmeMiAdminRespCmdHandler(pMiMsg);
                    break;

                case 0x03:
                    NvmeMiSubsysHealthPollRespCmdHandler(pMiMsg);
                    break;

                case 0x04:
                    NvmeMiControllerHealthPollRespCmdHandler(pMiMsg);
                    break;

                case 0x05:  // MCTP Discovery Notify, send by Pcie_CiiCheckBar0BusChange()
                    // SendDiscoverNotifyCmd();

                case 0x06:
                    {
                        uint32_t value = HalI2c_SmbusReg70();

                        TRACELOG_RECORD_INFO(cTrOobSmbusReg70, &value, sizeof(value));
                        if ((value & 0xFF) != 0x06) {
                            // avoid I2C xfering entry NvmeMiReset() to change SmbFreq.
                            gExIpccCqMgr[cAdEx_CqSyncCmd]->queueMgr.cq.fwRdPtr = OrgfwRdPtr;
                            Debug_Log(cLogNvmeMI, cLogInfo, ("Brk MI Reset! Reg %08X, Restore fwRdPtr.\n", value));
                            return;
                        } else {
                            NvmeMiReset();
                        }
                    }
                    break;

                default:
                    NvmeMiAdminRespCmdHandler(pMiMsg);
                    break;
            }
        }

        HalIpcc_UpdateConsumerQueueRdPtr(gExIpccCqMgr[cAdEx_CqSyncCmd], sizeof(MsgSync_t));
    }
}
#if CO_SUPPORT_DEVICE_SELF_TEST
//-----------------------------------------------------------------------------
/**
    @brief Device self test Volatile Memory


    @return    Error_t          cEcNoError   : Meta Data Validation successful
                                cEcError     : Meta Data Validation fail
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Extra_PlpCapTest(IpcAdminCmdEntry_t* pCmd)
{
    IpcAdminStatusEntry_t IpcAdminMsg = {0};
    Error_t    result = cEcNoError;

    IpcAdminMsg.opcode = cExtraOpDstPlpTest;

    IpcAdminMsg.pCallBack = pCmd->pCallBack;

    #if (_PLP_ != PLP_NONE)
        IpcAdminMsg.param0 = Plp_DeviceSelfTest();
    #else
        IpcAdminMsg.param0 = cEcError;
    #endif

    do
    {
        result = Extra_SendSyncMsg(cExAd_SqAdCmd, &IpcAdminMsg, sizeof(IpcAdminStatusEntry_t));
    } while (result != cEcNoError);
    return result;
}
#endif

IDS_CODE void Extra_SendPlpMarker(uint8_t markerID)
{
    bool  success = FALSE;
    void* pEntry = NULL;
    do
    {
        if((pEntry = HalIpcc_RequestProducerQueueEntry(gExIpccSqMgr[cExHp_SqPlpMrk], sizeof(PlpMarkerInfo_t))) != NULL)
        {
            ((PlpMarkerInfo_t*)pEntry)->id        = markerID;
            ((PlpMarkerInfo_t*)pEntry)->timeDelta = (uint64_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss);
            HalIpcc_UpdateProducerQueueWrPtr(gExIpccSqMgr[cExHp_SqPlpMrk], sizeof(PlpMarkerInfo_t));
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
        smPlpCoreStat[_CPU_FUNC_] = TRUE;
        Extra_SendPlpMarker(PlpMrkStartEx);
        dumpLog = FALSE;
    }

    #if _TCG_ != TCG_NONE
        TcgBridgeRoutine(BROP_FWUPDATE_BACKUP);
    #endif

    while (TRUE)
    {
        #if (PLP_SERVICE_TEST)
        Extra_ProcMonMsg();

        #if (TRACELOG_SLOT0_ENABLE == TRUE) || (TRACELOG_SLOT1_ENABLE == TRUE)
        // Tracelog
        TraceLogMain_Service();
        #endif

        //TODO : plp service flow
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
    Extra_CheckTick

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void Extra_CheckTick (void)
{
    HalSysTick_CheckTimerBitMap();
}

void Extra_ThermalEntrance (void)
{
    #if (THERMAL_THROTTLING_CONTROL == true)
        if (smTTDisable)
        {
            Temperature_ShutdownCheck();
        }
        else
    #endif
        {
            if (gThmlFinish == true)
            {
                Temperature_ThermalEntrance();
            }
        }
}
#if (THERMAL_BLOCKING_MODE != TRUE)
//-----------------------------------------------------------------------------
/**
    Extra_CheckI2cCmdBuf

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void Extra_CheckI2cCmdBuf (void)
{
    I2cCmd_CheckI2cCmdBuf();
}
#endif

#if (SUPPORT_POWER_DOWN)
DRAM_CODE static void Extra_PreSleepProcess(void)
{
    // TODO: re-adjust I2C clock with HW by new SYSAXI clock setting in PD
    // HalSysTick_TimerEnable(cTempDetect, FALSE);
    // HalI2c_Enable(cI2cPort0, DISABLE);
    // HalI2c_Enable(cI2cPort1, DISABLE);

    // rI2cPort0Interface.i2cStandardSpeedClockSclLowCountPort0.b.I2C0_SS_SCL_LCNT  = (uint16_t)(202);
    // rI2cPort0Interface.i2cStandardSpeedClockSclHighCountPort0.b.I2C0_SS_SCL_HCNT = (uint16_t)(174);
    // // rI2cPort0Interface.i2cFastSpeedClockSclLowCountPort0.b.I2C0_FS_SCL_LCNT  = (uint16_t)(38);
    // // rI2cPort0Interface.i2cFastSpeedClockSclHighCountPort0.b.I2C0_FS_SCL_HCNT = (uint16_t)(32);
    // rI2cPort1Interface.i2cStandardSpeedClockSclLowCountPort1.b.I2C0_SS_SCL_LCNT  = (uint16_t)(202);
    // rI2cPort1Interface.i2cStandardSpeedClockSclHighCountPort1.b.I2C0_SS_SCL_HCNT = (uint16_t)(174);
    // rI2cPort1Interface.i2cFastSpeedClockSclLowCountPort1.b.I2C0_FS_SCL_LCNT  = (uint16_t)(38);
    // rI2cPort1Interface.i2cFastSpeedClockSclHighCountPort1.b.I2C0_FS_SCL_HCNT = (uint16_t)(32);

    // HalI2c_Enable(cI2cPort0, ENABLE);
    // HalI2c_Enable(cI2cPort1, ENABLE);
    // HalSysTick_TimerEnable(cTempDetect, TRUE);

    volatile CortexM7PPB_t* regInit = &rCortexM7PPB;

    regInit->systemTimer.scsr.b.EN = 0;
    regInit->systemTimer.srvr.b.RELOAD  = (uint32_t)(3000000ul - 1ul);
    regInit->systemTimer.scvr.b.CURRENT = regInit->systemTimer.srvr.b.RELOAD;
    regInit->systemTimer.scsr.b.EN = 1;
}

DRAM_CODE static void Extra_PostSleepProcess(void)
{
    // TODO: re-adjust I2C clock with HW by new SYSAXI clock setting in PD
    // HalSysTick_TimerEnable(cTempDetect, FALSE);
    // HalI2c_Enable(cI2cPort0, DISABLE);
    // HalI2c_Enable(cI2cPort1, DISABLE);

    // rI2cPort0Interface.i2cStandardSpeedClockSclLowCountPort0.b.I2C0_SS_SCL_LCNT  = (uint16_t)(3270);
    // rI2cPort0Interface.i2cStandardSpeedClockSclHighCountPort0.b.I2C0_SS_SCL_HCNT = (uint16_t)(2730);
    // // rI2cPort0Interface.i2cFastSpeedClockSclLowCountPort0.b.I2C0_FS_SCL_LCNT  = (uint16_t)(768);
    // // rI2cPort0Interface.i2cFastSpeedClockSclHighCountPort0.b.I2C0_FS_SCL_HCNT = (uint16_t)(667);
    // rI2cPort1Interface.i2cStandardSpeedClockSclLowCountPort1.b.I2C0_SS_SCL_LCNT  = (uint16_t)(3270);
    // rI2cPort1Interface.i2cStandardSpeedClockSclHighCountPort1.b.I2C0_SS_SCL_HCNT = (uint16_t)(2730);
    // rI2cPort1Interface.i2cFastSpeedClockSclLowCountPort1.b.I2C0_FS_SCL_LCNT  = (uint16_t)(768);
    // rI2cPort1Interface.i2cFastSpeedClockSclHighCountPort1.b.I2C0_FS_SCL_HCNT = (uint16_t)(667);

    // HalI2c_Enable(cI2cPort0, ENABLE);
    // HalI2c_Enable(cI2cPort1, ENABLE);
    // HalSysTick_TimerEnable(cTempDetect, TRUE);

    volatile CortexM7PPB_t* regInit = &rCortexM7PPB;

    regInit->systemTimer.scsr.b.EN = 0;
    regInit->systemTimer.srvr.b.RELOAD  = (uint32_t)(6000000ul - 1ul);
    regInit->systemTimer.scvr.b.CURRENT = regInit->systemTimer.srvr.b.RELOAD;
    regInit->systemTimer.scsr.b.EN = 1;
}

static void HalDram_DdrPhySync(void)
{
    rDfi.dphyDfiCtrl4.b.MC_SYNC_RSTN = 0;  /// assert MC_SYNC_RST
    HalCpu_DelayUsec(20);

    rDfi.dphyDfiCtrl4.b.MC_SYNC_RSTN = 1;  /// de-assert MC_SYNC_RST
    HalCpu_DelayUsec(20);

    rDfi.dphyDfiCtrl4.b.MC_SYNC2_EN = 1;   /// assert MC_SYNC2_EN
    HalCpu_DelayUsec(20);

    rDfi.dphyDfiCtrl4.b.MC_SYNC2_EN = 0;   /// de-assert MC_SYNC2_EN
    HalCpu_DelayUsec(20);
}

static void HalDram_DfiDllLockSequence(void)
{
    rDfi.dphyDllCtrl0.b.DLL_FAST_LOCK = 1;
    rDfi.dphyDllCtrl0.b.DLL_RESET = 1;
    HalCpu_DelayUsec(20);

    rDfi.dphyDllCtrl0.b.DLL_RESET = 0;
    HalCpu_DelayUsec(20);
    while(rDfi.dphyDllCtrl0.b.DLL_LOCK == 0);
    rDfi.dphyDllCtrl0.b.DLL_FAST_LOCK = 0;

    rDfi.dphyDllCtrl0.b.DLL_UPDT_EN = 1;
    HalCpu_DelayUsec(20);

    rDfi.dphyDllCtrl0.b.DLL_UPDT_EN = 0;
    HalCpu_DelayUsec(20);
}

static void HalDram_DfiInitialSequence(void)
{
    rUmctl2.swctl.b.SW_DONE = 0;
    rDfi.dphyPhyUser0.b.DFI_INIT_ST_RST = 0;           // dfi init st rst = 0
    rUmctl2.dfimisc.b.DFI_INIT_START = 1;              // DFIMISC: dfi init start
    HalCpu_DelayUsec(1);

    rUmctl2.dfimisc.b.DFI_INIT_START = 1;              // DFIMISC: dfi init start
    HalCpu_DelayUsec(1);
    while (rUmctl2.dfistat.b.DFI_INIT_COMPLETE == 0);   // DFISTAT: check if dfi init complete

    HalCpu_DelayUsec(1);
    rUmctl2.swctl.b.SW_DONE = 1;                       // SWCTL
    while (rUmctl2.stat.b.OPERATING_MODE == 0);         // STAT
}

static void PLL_PowerDown_Enter(void)
{
    BEGIN_MULTI_CS(cSpinLockFwDramMemory)
    HalUart_PurgeTxData();
    // PLL settings PLLC 1200 MHz => 300 MHz
    rClockAndPll.pllcControl1.b.PLLC_BYPASS_EN = 1;         // PLLC_BYPASS_EN = 1
    rClockAndPll.pllcControl3.b.PLLC_RST = 1;               // reset TBGC
    rClockAndPll.pllcControl1.b.PLLC_CLKOUT_SE_DIV_SEL = 4;
    rClockAndPll.clockDividerControl1.b.UART_CLKDIV_SEL = 1;
    rClockAndPll.clockDividerControl0.b.BCM_CLKDIV_SEL = 6;
    rClockAndPll.clockDividerControl1.b.SYSAXI_CLKDIV_SEL = 1;
    rClockAndPll.pllcControl3.b.PLLC_RST = 0;               // release TBGC reset
    Mrvl_WaitUntil((rClockAndPll.pllcControl1.b.PLLC_LOCK), 20000000, NULL);// check PLLC_LOCK
    rClockAndPll.pllcControl1.b.PLLC_BYPASS_EN = 0;         // PLLC bypass disable

    // PLL settings PLLB (2000/2)=1000 MHz => (2000/3)=666 MHz
    // rClockAndPll.clockDividerControl0.b.ECC_CLKDIV_SEL = 1;   // ECC freq = 666MHz
    rClockAndPll.pllbControl1.b.PLLB_CLKOUT_SE_DIV_SEL = 3;

    HalCpu_DelayUsec(10);
    HalDram_SelfRefresh(cSelfRefreshEnter);

    HalDram_DfiInitialSequence();
    rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 1;         // PLLA_BYPASS_EN = 1
    #if 1//(_NAND_TYPE_ == NAND_3DTLC_4PL)
    // PLL settings PLLA 3200 MHz => 1200 MHz
    // PLLA_FBDIV = 15, KVCO = 2, CLKOUT_DIV = 1
    rClockAndPll.pllaControl1.all = 0x00903FF5;
    rClockAndPll.pllaControl2.all = 0x800000C4;
    #else
    // PLL settings PLLA 3200 MHz => 600 MHz
    rClockAndPll.pllaControl1.all = 0x01103FF5;
    #endif
    rClockAndPll.pllaControl3.b.PLLA_RST = 1;               // reset TBGA
    rClockAndPll.clockSelectionControl.b.DDR_PHY_OSC_CLK_SEL = 1;
    rClockAndPll.pllaControl3.b.PLLA_RST = 0;               // release TBGA reset
    // PLLA and PLLC bypass disable
    Mrvl_WaitUntil((rClockAndPll.pllaControl1.b.PLLA_LOCK), 20000000, NULL);// check PLLA_LOCK
    rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 0;         // PLLA bypass disable
    HalCpu_DelayUsec(1);

    // Exit SR
    HalDram_DdrPhySync();
    HalDram_DfiDllLockSequence();
    HalDram_SelfRefresh(cSelfRefreshExit);
    END_MULTI_CS(cSpinLockFwDramMemory)
}

static void PLL_PowerDown_Exit(void)
{
    BEGIN_MULTI_CS(cSpinLockFwDramMemory)
    HalUart_PurgeTxData();
    // Recover the PLLC freq
    rClockAndPll.pllcControl1.b.PLLC_BYPASS_EN = 1;         // PLLC_BYPASS_EN = 1
    rClockAndPll.pllcControl3.b.PLLC_RST = 1;               // reset TBGC
    rClockAndPll.pllcControl1.b.PLLC_CLKOUT_SE_DIV_SEL = 1;
    rClockAndPll.clockDividerControl1.b.UART_CLKDIV_SEL = 4;
    rClockAndPll.clockDividerControl0.b.BCM_CLKDIV_SEL = 3;
    rClockAndPll.clockDividerControl1.b.SYSAXI_CLKDIV_SEL = 2;
    rClockAndPll.pllcControl3.b.PLLC_RST = 0;               // release TBGC reset
    Mrvl_WaitUntil((rClockAndPll.pllcControl1.b.PLLC_LOCK), 20000000, NULL);// check PLLC_LOCK
    rClockAndPll.pllcControl1.b.PLLC_BYPASS_EN = 0;         // PLLC bypass disable

    // Recover the PLLB freq
    rClockAndPll.pllbControl1.b.PLLB_CLKOUT_SE_DIV_SEL = 2;
    // rClockAndPll.clockDividerControl0.b.ECC_CLKDIV_SEL = 2;   // ECC freq = 500MHz

    HalCpu_DelayUsec(10);
    HalDram_SelfRefresh(cSelfRefreshEnter);

    HalDram_DfiInitialSequence();
    rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 1;         // PLLA_BYPASS_EN = 1
    // Recover the PLLA freq
    rClockAndPll.pllaControl1.all = origPllA;
    rClockAndPll.pllaControl3.b.PLLA_RST = 1;               // reset TBGA
    rClockAndPll.clockSelectionControl.b.DDR_PHY_OSC_CLK_SEL = 1;
    rClockAndPll.pllaControl3.b.PLLA_RST = 0;               // release TBGA reset
    // PLLA and PLLC bypass disable
    Mrvl_WaitUntil((rClockAndPll.pllaControl1.b.PLLA_LOCK), 20000000, NULL);// check PLLA_LOCK
    rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 0;
    HalCpu_DelayUsec(1);

    // Exit SR
    HalDram_DdrPhySync();
    HalDram_DfiDllLockSequence();
    HalDram_SelfRefresh(cSelfRefreshExit);
    END_MULTI_CS(cSpinLockFwDramMemory)
}

DRAM_CODE void PreSleepProcessing(void)
{
    D_PRINTF("[PD]>>\n");
    // Switch SYSAXI to OSC clock
    // rClockAndPll.clockSelectionControl.b.SYSAXI_OSC_CLK_SEL = 0;
    // Reduce Cluster0 and Cluster1 frequencies
    rClockAndPll.clockDividerControl0.b.CPUC0_CLKDIV_SEL = 6;
    rClockAndPll.clockDividerControl0.b.CPUC1_CLKDIV_SEL = 6;
    rClockAndPll.clockDividerControl1.b.COUNTER_CLKDIV_SEL = 6;
    // Switch NVMe to OSC clock
    // rClockAndPll.clockSelectionControl.b.NVME_OSC_CLK_SEL = 0;
    rClockAndPll.clockSelectionControl.all &= ~0x7C00;  // Never modify the BCM when using signed firmware

    /*
        921600 UART baudrate settings for 40Mhz(OSC) clock freq
        oversampling value = 40M / 921600 ~= 43.4

        BAUD_RATE_DIV_UART = 1;
        POSSR_ENT_1_UART = 43;
        POSSR_ENT_2_UART = 43;
        POSSR_ENT_3_UART = 44;
        POSSR_ENT_4_UART = 44;
    */
    // rClockAndPll.clockDividerControl1.b.UART_CLKDIV_SEL = 1;
    // rUart.uartPrgrmmblOversamplingStack1.all = 0x2B2B0001;
    // rUart.uartPrgrmmblOversamplingStack2.all = 0x00002C2C;

    /*
        counter prescale setting for 40Mhz(OSC) clock freq
        prescale value = {(OSC clock / counter divider ) / (target freq)} - 1
                       = {(40M / 4 ) / 2M} - 1
                       = 4
    */
    rCounterTimer.socGlobalCounterControl.b.GLBL_CNTR_CLK_PRE = 24;
    rCounterTimer.counter1Control.b.CNTR_1_CLK_PRE = 24;
    rCounterTimer.counter2Control.b.CNTR_1_CLK_PRE = 24;
    rCounterTimer.counter3Control.b.CNTR_1_CLK_PRE = 24;
    rCounterTimer.counter4Control.b.CNTR_1_CLK_PRE = 24;
    Extra_PreSleepProcess();

    PLL_PowerDown_Enter();
}

DRAM_CODE void PostSleepProcessing(void)
{
    // switch SYSAXI to PLL
    // rClockAndPll.clockSelectionControl.b.SYSAXI_OSC_CLK_SEL = 1;
    // Change Cluster0 and Cluster1 frequencies to original
    rClockAndPll.clockDividerControl0.b.CPUC0_CLKDIV_SEL = 1;
    rClockAndPll.clockDividerControl0.b.CPUC1_CLKDIV_SEL = 1;
    rClockAndPll.clockDividerControl1.b.COUNTER_CLKDIV_SEL = 4;
    // Switch NVMe to OSC clock
    // rClockAndPll.clockSelectionControl.b.NVME_OSC_CLK_SEL = 1;
    rClockAndPll.clockSelectionControl.all |= 0x7C00;

    // rClockAndPll.clockDividerControl1.b.UART_CLKDIV_SEL = 4;
    // rUart.uartPrgrmmblOversamplingStack1.all = 0x1A1B000C;
    // rUart.uartPrgrmmblOversamplingStack2.all = 0x00001A1A;

    rCounterTimer.socGlobalCounterControl.b.GLBL_CNTR_CLK_PRE = 149;
    rCounterTimer.counter1Control.b.CNTR_1_CLK_PRE = 149;
    rCounterTimer.counter2Control.b.CNTR_1_CLK_PRE = 149;
    rCounterTimer.counter3Control.b.CNTR_1_CLK_PRE = 149;
    rCounterTimer.counter4Control.b.CNTR_1_CLK_PRE = 149;
    Extra_PostSleepProcess();

    PLL_PowerDown_Exit();

    D_PRINTF("[PD]Exit!!");
}

DRAM_CODE void Extra_CheckCoreIdle(void)
{
    if (gIdleFlag)
    {
        if (!smIdlePwrDnDisable)
        {
            if (++gIdleCount > M7_IDLE_COUNT_TO_POWERDOWN)
            {
                #if AUTO_IDLE_POWER_DOWN
                    for (uint8_t cpuId = CPU_FUNC_HOST_MAIN; cpuId < CPU_FUNC_EXTRA_MAIN; cpuId++)
                    {
                        if (!smIdlePwrDnRdy[cpuId])
                        {
                            gIdleFlag = false;
                            break;
                        }
                    }
                    if (gIdleFlag)
                    {
                        smIdlePwrDnRdy[_CPU_FUNC_] = true;
                        idleStatus = cPwrDwnReady;
                    }
                    else
                    {
                        smIdlePwrDnRdy[_CPU_FUNC_] = false;
                    }
                #endif
            }
            return;
        }
    }
    gIdleCount = 0;
    gIdleFlag = TRUE;
}

DRAM_CODE void Extra_CheckPwrDwnStatus(void)
{
    smIdlePwrDn[_CPU_FUNC_] = true;
    for (uint8_t cpuId = CPU_FUNC_HOST_MAIN; cpuId < CPU_FUNC_EXTRA_MAIN; cpuId++)
    {
        if (!smIdlePwrDn[cpuId] || !smIdlePwrDnRdy[cpuId])
        {
            smIdlePwrDn[_CPU_FUNC_] = false;
            smIdlePwrDn[cpuId] = false;
            smIdlePwrDnRdy[cpuId] = false;
            break;
        }
    }
    if (smIdlePwrDn[_CPU_FUNC_])
    {
        uint32_t i1, i2, i3, i4, i5, i6;
        i1 = HalNvme_CentralControlGetInterruptStatus() & (0xFFEBA7B7);
        i2 = HalPcie_IrqGetPciePerstIntrStatus() & (0x5A800);
        i3 = HalPcie_IrqGetPcieIntrStatus(cPciePort0) & (0xFF1399);
        i4 = HalI2c_GetIrqStatus(cI2cPort1) & (0x24);
        i5 = HalNvmeMi_GetIntrStatus() & (0x11);
        i6 = (HalApb_GetGpioInputValue(10) == 0);
        if ((i1) || (i2) || (i3) || (i4) || (i5) || (i6) || smIdlePwrDnDisable || (!gIdleFlag))
        {
            D_PRINTF("Not doing PD %8X %5X %6X %2X %2X, %d, %d\n", i1, i2, i3, i4, i5, i6, smIdlePwrDnDisable);
            idleStatus = cActive;
            smIdlePwrDn[_CPU_FUNC_] = false;
            smIdlePwrDnRdy[_CPU_FUNC_] = false;
        }
        else
        {
            PreSleepProcessing();
            // SharedVarApi_SetLedPattern(cON);
            smIdleIsSleep = TRUE;
            idleStatus = cIdlePwrDwn;
        }
        for (uint8_t cpuId = CPU_FUNC_HOST_MAIN; cpuId < CPU_FUNC_EXTRA_MAIN; cpuId++)
        {
            smIdlePwrDn[cpuId] = false;
            smIdlePwrDnRdy[cpuId] = false;
        }
    }
    else
    {
        if ((++gIdlePwrdnTimeout > IDLE_POWERDOWN_TIMEOUT))
        {
            // D_PRINTF("[PD] gIdlePwrdnTimeout > IDLE_POWERDOWN_TIMEOUT, not doing PD\n");
            idleStatus = cActive;
            gIdlePwrdnTimeout = 0;
            for (uint8_t cpuId = CPU_FUNC_HOST_MAIN; cpuId <= CPU_FUNC_EXTRA_MAIN; cpuId++)
            {
                smIdlePwrDn[cpuId] = false;
                smIdlePwrDnRdy[cpuId] = false;
            }
        }
    }
}

DRAM_CODE void Extra_CheckIdleIntr(void)
{
    uint32_t i1, i2, i3, i4, i5, i6;
    i1 = HalNvme_CentralControlGetInterruptStatus() & (0xFFEBA7B7);
    i2 = HalPcie_IrqGetPciePerstIntrStatus() & (0x5A800);
    i3 = HalPcie_IrqGetPcieIntrStatus(cPciePort0) & (0xFF1399);
    i4 = HalI2c_GetIrqStatus(cI2cPort1) & (0x24);
    i5 = HalNvmeMi_GetIntrStatus() & (0x11);
    i6 = (HalApb_GetGpioInputValue(10) == 0);
    if ((i1) || (i2) || (i3) || (i4) || (i5) || (i6) || HalUart_IsRxReady() || smIdlePwrDnDisable || (!gIdleFlag))
    {
        PostSleepProcessing();
        D_PRINTF(" %8X %5X %6X %2X %2X, %d, %d\n", i1, i2, i3, i4, i5, i6, smIdlePwrDnDisable);
        // SharedVarApi_SetLedPattern(c50ms);
        smIdleIsSleep = FALSE;
        gIdlePwrdnTimeout = 0;
        idleStatus = cActive;
        smIdlePwrDn[_CPU_FUNC_] = false;
        smIdlePwrDnRdy[_CPU_FUNC_] = false;
    }
}
#endif

//-----------------------------------------------------------------------------
/**
    Extra - Service loop.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void Extra_ServiceLoop(void)
{
    Extra_ManualOneTimeInit();
    Debug_Log(cLogCommon, cLogInfo, ("[EXTR] ServiceLoop\n"));
    SET_INIT_BMP(cInitBmpExtraSrvLoop);

    smTrCloseIpcFlag = false;
    #if (DEBUGDUMP_ENABLE == TRUE)
        BOOT_FINISH(_CPU_FUNC_);
    #endif

    while (TRUE)
    {
        #if (_PLP_ != PLP_NONE)
        if (PLP_GET_STATUS((HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId())) == PLP_DISCHARGE)
        {
            // record power state
            uint8_t powerState;
            powerState = smPowerState;
            // D_PRINTF("MP|%d\n", powerState);
            Temperature_SetPowerState(0); // Set to max power state
            // set MT 0
            Temperature_ResetState();
            WorkLoadLogMain_StopTimer();
            ServiceLoopPLP();
            // restore power state
            Temperature_SetPowerState(powerState);
        }
        #endif
        Extra_ProcAdm_Ipcc();
        Extra_ProcSyncMsg();
        Extra_ProcMonMsg();
        Extra_ProcHostMsg();
        Extra_CheckTick();
        Extra_ThermalEntrance();
        #if (THERMAL_BLOCKING_MODE != TRUE)
        Extra_CheckI2cCmdBuf();
        #endif

#if TRACELOG_SLOT0_ENABLE == TRUE || TRACELOG_SLOT1_ENABLE == TRUE
        // Tracelog
        TraceLogMain_Service();
#endif

        #if SUPPORT_POWER_DOWN
        switch (idleStatus)
        {
            case cActive:
            {
                Extra_CheckCoreIdle();
                break;
            }
            case cPwrDwnReady:
            {
                Extra_CheckPwrDwnStatus();
                break;
            }
            case cIdlePwrDwn:
            {
                Extra_CheckIdleIntr();
                break;
            }
            default:
                break;
        }
        #endif

        // SMBus
        NvmeMi_RecvMsgHandler(cSmbus, &gMiMgr[cSmbus]);

        // VDM
        extern uint32_t gVdmIbRecvFlag;
        if (gVdmIbRecvFlag)
        {
            gVdmIbRecvFlag = FALSE;
            PcieVdmRecvIbMsg(cInbound0);
            HalNvmeMi_EnIntr(cIntIbP0ReceivedMsg, ENABLE);
        }

        NvmeMi_RecvMsgHandler(cInbound0, &gMiMgr[cPcieVdm]);

        #if (SMBUS_MCTP_TEST != TRUE)
            SmbusI2c_CheckI2cTxBuf();
        #endif

        #if (WORKLOADLOG_ENABLE == TRUE)
        if (gWLLMainInfo.retry)
        {
            WorkLoadLogMain_Trigger();
        }
        #endif

        if (smSMBusRstFlag)
        {
            if (HalPmu_SmBusIsReset() == FALSE)
            {
                bool isSmbusReset = FALSE;
                smSMBusRstFlag = FALSE;
                HalI2c_Enable(cI2cPort1, TRUE);
                TRACELOG_RECORD_INFO(cTrOobSmbusReset, &isSmbusReset, sizeof(isSmbusReset));
            }
        }
    }
}

DEFINE_INIT_ENTRY(Extra_ServiceLoop, ORDER_CREATE_TASK);
