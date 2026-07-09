/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

//=============================================================================
//
//! @file
//! @brief work load log main code
//!
//=============================================================================
/***********************************************************************************
*                                                                                  *
* Include files                                                        *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "WorkLoadLogRecord.h"
#include "SharedVarsSoc.h"
#include "Debug.h"
#include "MemIo.h"
#include "SysTypes.h"
#include "SysInfo.h"
#include "DeviceTypes.h"
#include "SharedVarsSoc.h"
#include "HalTimer.h"
#include "Media.h"
#if (_CLUSTER_ == CLUSTER_ID2)
    #if (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
    #include "AdminProcessorIpc.h"
    #include "Pcie.h"
    #endif
#else
    #include "HalIrqGic.h"
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
    #include "HostCmd.h"
    #include "HostProtocol.h"
#elif ((_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN))
    #include "DataMsg.h"
#elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    #include "BufferMsg.h"
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    #include "LutMsg.h"
    #include "Ftl.h"
    #include "Npd.h"
#else
    #include "FclFio.h"
#endif
#endif
/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define WLL_4BYTE_MAX  (0xFFFFFFFF)
#define WLL_2BYTE_MAX  (0xFFFF)
#define WLL_DEBUG_TEST (false)
/***********************************************************************************
 *                                                                                  *
 * Public Data Type Definitions                                                     *
 *                                                                                  *
 ***********************************************************************************/
#if (_CLUSTER_ != CLUSTER_ID2)
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
HostMisc_t  gWllHost;
uint8_t     gWllHostMsgCnt;
#elif ((_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN))
MsgData_t   gWllData;
uint8_t     gWllDataMsgCnt;
#elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
BufferMsg_t gWllBuf;
uint8_t     gWllBufMsgCnt;
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
LutMsg_t    gWllLut;
uint8_t     gWllLutMsgCnt;
#else
FioJob_t    gWllMedia;
uint8_t     gWllMediaMsgCnt;
#endif
#endif

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
#if (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
uint32_t WorkLoadLogRecord_pcieFatalErrCnt (void);
uint32_t WorkLoadLogRecord_pcieCorrErrCnt (void);
uint32_t WorkLoadLogRecord_GetRstCntDuringCmdExecution (void);
#endif
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Work load log record one time Init.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
#if (_CLUSTER_ != CLUSTER_ID2)
void WorkLoadLogRecord_OneTimeInit (void)
{
    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
        smWllRecordInfo.wllRecordBitmap = 0;
        smWllRecordInfo.wllSaveOffset   = 0;
        gWllHostMsgCnt                  = 1;
        MEM_CLR((void*)&gWllHost, sizeof(HostMisc_t));
    #elif ((_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN))
        gWllDataMsgCnt                  = 1;
        MEM_CLR((void*)&gWllData, sizeof(MsgData_t));
    #elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        gWllBufMsgCnt                   = 1;
        MEM_CLR((void*)&gWllBuf, sizeof(BufferMsg_t));
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        gWllLutMsgCnt                   = 1;
        MEM_CLR((void*)&gWllLut, sizeof(LutMsg_t));
    #else
        gWllMediaMsgCnt                 = 1;
        MEM_CLR((void*)&gWllMedia, sizeof(FioJob_t));
    #endif
    HalIrqGic_SetTargetsAndPriority(cIrqSgiId2, cIrqTargetAll, cIrqPriorityLevel1);
    HalIrqGic_RegisterHandler      (cIrqSgiId2, WorkLoadLogRecord_IrqHandler, ENABLE);

}
#endif
//-----------------------------------------------------------------------------
/**
    @brief Work load log Record (Software interrupt).

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogRecord_IrqHandler (uint32_t irqId)
{
    #if (_CLUSTER_ == CLUSTER_ID2)
        uint32_t bufAddr = HW_DDR_M7WORKLOADLOG_ADDR + (smWllRecordInfo.wllSaveOffset * WLL_ENTRY_SIZE);
        WLL_t* pWLL      = (WLL_t*)bufAddr;
        WLL_t* pWllPrev  = (WLL_t*)HW_DDR_M7WLLPREV_ADDR;

        #if (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
            #if (WORKLOADLOG_ENABLE == TRUE)
            IpcAdminCmdEntry_t msg = {0};

            // Send Ipc to Media0
            msg.internalOnly    = true;
            msg.internal.opc    = cIpcOpcMediaWorkLoadLog;
            HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus, (IpcAdminCmdEntry_t *)&msg);

            // Send Ipc to Host
            msg.internal.opc = cIpcOpcHostWorkLoadLog;
            HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&msg);

            //Save Entry
            BEGIN_MULTI_CS(cSpinLockWorkLoadLog);

            pWLL->pos                        = HalTimer_GetElapsedTimeSec(smTimeStampMs); //PoS
            pWLL->timeStamp                  = smNvmeTimeStamp.field.time;
            pWLL->pcieFatalErrCnt            = WorkLoadLogRecord_pcieFatalErrCnt();
            pWLL->pcieCorrErrCnt             = WorkLoadLogRecord_pcieCorrErrCnt();
            pWLL->controllerBusyTime         = ctrlBusyTimems;
            pWLL->resetCntDuringCmdExecution = WorkLoadLogRecord_GetRstCntDuringCmdExecution(); //Reset count during command execution

            smWllRecordInfo.wllRecordBitmap |= BIT(_CPU_FUNC_);

            END_MULTI_CS(cSpinLockWorkLoadLog);

            #if (WLL_DEBUG_TEST)
            Debug_Log(cLogWorkLoadLog, cLogDebug, ("[WLL] Record Finsih CPU|%d\n", _CPU_FUNC_));
            #endif
            #endif

        #elif (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)

            BEGIN_MULTI_CS(cSpinLockWorkLoadLog);
            //Save Entry
            pWLL->sign                  = WLL_SIGNATURE;
            pWLL->version               = WLL_VERSION;
            pWLL->criticalWarning       = SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn;
            pWLL->perEnduranceUsed      = SYSINFO->d.LogInfo.d.LogSmart.percentageUsed;
            pWLL->lightThrottleStartCnt = SYSINFO->d.MiscData.d.thmlInfo.lightThrottleStartCnt;
            pWLL->heavyThrottleStartCnt = SYSINFO->d.MiscData.d.thmlInfo.heavyThrottleStartCnt;
            pWLL->throttleMinutes       = gThermalStatInfo.thmlThrottlingTime / 60; //difference
            pWLL->maxTempNand           = gThermalStatInfo.nandMaxWllTemp;
            pWLL->minTempNand           = gThermalStatInfo.nandMinWllTemp;
            pWLL->maxTempSoc            = gThermalStatInfo.socMaxWllTemp;
            pWLL->minTempSoc            = gThermalStatInfo.socMinWllTemp;
            pWLL->sramSecCnt            = (uint8_t)(smSram1bitErrorCnt + SYSINFO->d.LogInfo.d.LogSmart.Sram1BitErrorCount);
            pWLL->dramSecCnt            = (uint8_t)(smDram1bitErrorCnt + SYSINFO->d.LogInfo.d.LogSmart.dram1BitErrorCount);

            MEM_COPY(pWLL->fwRevision, _SRC_REV_, 16);

            smWllRecordInfo.wllRecordBitmap |= BIT(_CPU_FUNC_);

            END_MULTI_CS(cSpinLockWorkLoadLog);
            #if (WLL_DEBUG_TEST)
            Debug_Log(cLogWorkLoadLog, cLogDebug, ("[WLL] Record Finsih CPU|%d\n", _CPU_FUNC_));
            #endif
        #endif
    #else
        #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
            if (gWllHostMsgCnt)
            {
                MEM_CLR((void*)&gWllHost, sizeof(HostMisc_t));
                gWllHost.opCode = cMiscOpWorkLoadLog;
                gWllHost.qid    = smWllRecordInfo.wllSaveOffset;
                HostCmd_PushTail(HCMD_POOL_MISC_WORKLOADLOG, (HostCmd_t*)&gWllHost);
                gWllHostMsgCnt--;
            }
            else smWllRecordInfo.wllRecordBitmap |= BIT(_CPU_FUNC_);

        #elif ((_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN))
            #if (WORKLOADLOG_ENABLE == TRUE)
            if (gWllDataMsgCnt)
            {
                MEM_CLR((void*)&gWllData, sizeof(MsgData_t));

                MsgData_t* pMsgLocal                    = &gWllData;
                ((MsgRW_t*)pMsgLocal)->xferEntry.dw[0]  = smWllRecordInfo.wllSaveOffset;

                DataMsg_PushTail(DMSG_POOL_WAIT_WORKLOADLOG, pMsgLocal);
                gWllDataMsgCnt--;
            }
            else smWllRecordInfo.wllRecordBitmap |= BIT(_CPU_FUNC_);
            #endif

        #elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            #if (WORKLOADLOG_ENABLE == TRUE)
            if (gWllBufMsgCnt)
            {
                MEM_CLR((void*)&gWllBuf, sizeof(BufferMsg_t));

                BufferMsg_t*  pMsg  = &gWllBuf;
                pMsg->localParam[0] = smWllRecordInfo.wllSaveOffset;

                BufferMsg_PushTail(BMSG_POOL_WAIT_WORKLOADLOG, pMsg);
                gWllBufMsgCnt--;

            }else smWllRecordInfo.wllRecordBitmap |= BIT(_CPU_FUNC_);
            #endif

        #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
            if (gWllLutMsgCnt)
            {
                MEM_CLR((void*)&gWllLut, sizeof(LutMsg_t));

                LutMsg_t* pMsg     = &gWllLut;
                pMsg->ipcParam[0]  = smWllRecordInfo.wllSaveOffset;

                LutMsg_PushTail(FMSG_POOL_WAIT_WORKLOADLOG, pMsg);
                gWllLutMsgCnt--;

            }else smWllRecordInfo.wllRecordBitmap |= BIT(_CPU_FUNC_);
        #else
            if (gWllMediaMsgCnt)
            {
                FioJob_t* pJob   = &gWllMedia;
                pJob->sq.flag    = smWllRecordInfo.wllSaveOffset;

                Fio_PushJob(FIO_JOB_POOL_WORKLOADLOG, pJob);
                gWllMediaMsgCnt--;

            }else smWllRecordInfo.wllRecordBitmap |= BIT(_CPU_FUNC_);
        #endif
    #endif

}

//-----------------------------------------------------------------------------
/**
    @brief Work load log Record.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogRecord_SaveEntry (uint32_t offset)
{
    WLL_t* pWLL      = (WLL_t*)(HW_DDR_R8WORKLOADLOG_ADDR + (offset * WLL_ENTRY_SIZE));
    WLL_t* pWllPrev  = (WLL_t*)(HW_DDR_R8WLLPREV_ADDR);

    BEGIN_MULTI_CS(cSpinLockWorkLoadLog);
    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
        //WLL (Host)
        pWLL->uncRdErrCnt       += gNvmeTeleIOlog.num_E3D_fail;
        pWLL->lbaWrCnt           = gNvmeTeleIOlog.nlbWrite;
        pWLL->rdCmdCnt           = Admin_Dram_gNvmeRWlog->hostReadCommands[0];
        pWLL->wrCmdCnt           = Admin_Dram_gNvmeRWlog->hostWriteCommands[0];
        pWLL->deallocateRangeCnt = gNvmeTeleIOlog.nlbTrim;
        pWLL->dsmCmdCnt          = gNvmeTeleIOlog.hostTrimCommands;
        Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Host: uncRdErr(E3D)|%d lbaWrCnt|%d rdCmdCnt|%d wrCmdCnt|%d deallocateRangeCnt|%d dsmCmdCnt|%d\n",
            (uint32_t)pWLL->uncRdErrCnt,
            (uint32_t)pWLL->lbaWrCnt,
            (uint32_t)pWLL->rdCmdCnt,
            (uint32_t)pWLL->wrCmdCnt,
            (uint32_t)pWLL->deallocateRangeCnt,
            (uint32_t)pWLL->dsmCmdCnt));

    #elif(_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        //WLL (Lut)
        uint16_t activCnt = 0, writeFailCnt = 0, eraseFailCnt = 0;
        for(uint8_t type = MINIRU_STATE_POR; type < MINIRU_STATE_MAX; type++)
        {
            if (gFtlCurHdr[type].blk != MINI_MASK)
            {
                activCnt++;
            }
            activCnt += MINI_SRU_POOL_CNT(type);
        }
        pWLL->activeBlkCnt_Lut_Snapshot = activCnt; // temp use snapshot to save all minisru table
        pWLL->freeBlkCnt_Slc            = MINI_SRU_POOL_CNT(MINIRU_STATE_FREE);

        for (uint8_t miniRu = 0; miniRu < (FTL_RU_TOTAL * SRU_PER_MINI_CNT); miniRu++)
        {
            pWLL->eraseCnt_Slc_total += MINI_SRU_NODE_EC(miniRu);

            #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED)
            writeFailCnt += gSlcBadBlk[miniRu].writeFailCnt;
            eraseFailCnt += gSlcBadBlk[miniRu].eraseFailCnt;
            #endif
        }
        pWLL->programStatusFailCnt_Lut_Snapshot = writeFailCnt; // temp use snapshot to save all minisru writeFailCnt
        pWLL->programStatusFailCnt_Slc_Blk      = writeFailCnt;
        pWLL->eraseStatusFailCnt_Slc            = eraseFailCnt;

        pWLL->formatCnt                         = SYSINFO->d.FtlData.d.formatCnt;
        pWLL->nvmeCreateCnt                     = SYSINFO->d.FtlData.d.nvmeCreateCnt;
        pWLL->nvmeDeleteCnt                     = SYSINFO->d.FtlData.d.nvmeDeleteCnt;
        pWLL->backgroudnTrimFragmentCnt         = SYSINFO->d.FtlData.d.backgroudnTrimFragmentCnt;

        #if 0
        pWLL->sslogPeriodTimes                  = SYSINFO->d.FtlData.d.sslogPeriodTimes;
        pWLL->nsIdInfo                          = FTL_NSID_HEAD;
        #endif
        //pWLL->nsIdInfo[1]                       = FTL_NSID_TAIL;
        //pWLL->nsIdInfo[2]                       = FTL_NSID_CNT;
        Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Lut: activCnt|%d freeSlcBlk|%d eraseCnt|%d writeFailCnt|%d writeFailCnt|%d eraseFailCnt|%d\n",
            (uint32_t)pWLL->activeBlkCnt_Lut_Snapshot,
            (uint32_t)pWLL->freeBlkCnt_Slc,
            (uint32_t)pWLL->eraseCnt_Slc_total,
            (uint32_t)pWLL->programStatusFailCnt_Lut_Snapshot,
            (uint32_t)pWLL->programStatusFailCnt_Slc_Blk,
            (uint32_t)pWLL->eraseStatusFailCnt_Slc ));

        Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Trim: nvmeCreateCnt|%d nvmeDeleteCnt|%d backgroudnTrimFragmentCnt|%d\n",
            (uint32_t)pWLL->nvmeCreateCnt,
            (uint32_t)pWLL->nvmeDeleteCnt,
            (uint32_t)pWLL->backgroudnTrimFragmentCnt ));

        #if (NPD_FEATURE_ENABLE && NPD_FEATURE_REFRESH_CRITERIA_ENABLE)
        //WLL (NPD)(LUT)
        pWLL->hostReadRefreshCnt          = gLutNpdInfo.lutRfInfo.rfRecord.numHostReadRefreshCnt;
        pWLL->patrolReadRefreshCnt        = gLutNpdInfo.lutRfInfo.rfRecord.numPatrolReadRefreshCnt;
        pWLL->readBackRefreshCnt          = gLutNpdInfo.lutRfInfo.rfRecord.numReadBackRefreshCnt;
        pWLL->scanReadRefreshCnt          = gLutNpdInfo.lutRfInfo.rfRecord.numScanReadRefreshCnt;
        pWLL->ReadDisturbLimitRefreshCnt  = gLutNpdInfo.lutRfInfo.rfRecord.numReadDisturbLimitRefreshCnt;
        pWLL->InternalReadRefreshCnt      = gLutNpdInfo.lutRfInfo.rfRecord.numPatrolReadRefreshCnt +
                                            gLutNpdInfo.lutRfInfo.rfRecord.numReadBackRefreshCnt +
                                            gLutNpdInfo.lutRfInfo.rfRecord.numScanReadRefreshCnt +
                                            gLutNpdInfo.lutRfInfo.rfRecord.numReadDisturbLimitRefreshCnt;
        Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] NPD: RefreshCnt HostR|%d PR|%d RB|%d SR|%d RDLimit|%d InternalR|%d\n",
                                              pWLL->hostReadRefreshCnt,
                                              pWLL->patrolReadRefreshCnt,
                                              pWLL->readBackRefreshCnt,
                                              pWLL->scanReadRefreshCnt,
                                              pWLL->ReadDisturbLimitRefreshCnt,
                                              pWLL->InternalReadRefreshCnt));
        #endif

    #endif

    smWllRecordInfo.wllRecordBitmap |= BIT(_CPU_FUNC_);
    END_MULTI_CS(cSpinLockWorkLoadLog);

    #if (WLL_DEBUG_TEST)
    Debug_Log(cLogWorkLoadLog, cLogDebug, ("[WLL] Record Finsih CPU|%d\n", _CPU_FUNC_));
    #endif
}

//-----------------------------------------------------------------------------
//  ########################### Private Function #############################
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
uint32_t WorkLoadLogRecord_GetRstCntDuringCmdExecution (void)
{
    uint32_t cnt = 0;
    cnt = gNvmeIfMgr.tele.num_Ctrl_Rst_DuringCmd;

    if ((cnt + gNvmeIfMgr.tele.num_nssr_DuringCmd) <= WLL_4BYTE_MAX)               cnt += gNvmeIfMgr.tele.num_nssr_DuringCmd;
    else                                                                           cnt  = WLL_4BYTE_MAX;

    if ((cnt + gNvmeIfMgr.tele.num_Warm_Rst_DuringCmd) <= WLL_4BYTE_MAX) cnt += gNvmeIfMgr.tele.num_Warm_Rst_DuringCmd;
    else                                                                               cnt = WLL_4BYTE_MAX;

    if ((cnt + gNvmeIfMgr.tele.num_Hot_Rst_DuringCmd) <= WLL_4BYTE_MAX)  cnt += gNvmeIfMgr.tele.num_Hot_Rst_DuringCmd;
    else                                                                               cnt = WLL_4BYTE_MAX;

    if ((cnt + gNvmeIfMgr.tele.num_Func_Rst_DuringCmd) <= WLL_4BYTE_MAX) cnt += gNvmeIfMgr.tele.num_Func_Rst_DuringCmd;
    else                                                                               cnt = WLL_4BYTE_MAX;

    return cnt;
}

uint32_t WorkLoadLogRecord_pcieFatalErrCnt (void)
{
    extern uint32_t pcieError[NUMBER_OF_HW_PCIE_PORT][TotalErr];
    uint32_t cnt = pcieError[0][BadTlp];

    // ECRC Error Status
    if (cnt + pcieError[0][Ecrc] <= WLL_4BYTE_MAX)       cnt += pcieError[0][Ecrc];
    else                                                 cnt  = WLL_4BYTE_MAX;

    // Completion Timeout Status
    if (cnt + pcieError[0][CplTimeout] <= WLL_4BYTE_MAX) cnt += pcieError[0][CplTimeout];
    else                                                 cnt  = WLL_4BYTE_MAX;

    // Completer Abort Status
    if (cnt + pcieError[0][CplCa] <= WLL_4BYTE_MAX)      cnt += pcieError[0][CplCa];
    else                                                 cnt  = WLL_4BYTE_MAX;

    // Unexpected Completion Status
    if (cnt + pcieError[0][UnexpCpl] <= WLL_4BYTE_MAX)   cnt += pcieError[0][UnexpCpl];
    else                                                 cnt  = WLL_4BYTE_MAX;

    // Data Link Protocol Error Status
    if (cnt + pcieError[0][DllpProt] <= WLL_4BYTE_MAX)   cnt += pcieError[0][DllpProt];
    else                                                 cnt  = WLL_4BYTE_MAX;

    // Receiver Overflow Status
    if (cnt + pcieError[0][Qoverflow] <= WLL_4BYTE_MAX)  cnt += pcieError[0][Qoverflow];
    else                                                 cnt  = WLL_4BYTE_MAX;

    // Flow Control Protocolo Error Status
    if (cnt + pcieError[0][FcProt] <= WLL_4BYTE_MAX)     cnt += pcieError[0][FcProt];
    else                                                 cnt  = WLL_4BYTE_MAX;


    return cnt;
}

uint32_t WorkLoadLogRecord_pcieCorrErrCnt (void)
{
    extern uint32_t pcieError[NUMBER_OF_HW_PCIE_PORT][TotalErr];
    uint32_t cnt = pcieError[0][RcvErr];

    // Bad TLP Status
    if (cnt + pcieError[0][BadTlp] <= WLL_4BYTE_MAX)         cnt += pcieError[0][BadTlp];
    else                                                     cnt  = WLL_4BYTE_MAX;

    // Bad DLLP Status
    if (cnt + pcieError[0][BadDllp] <= WLL_4BYTE_MAX)        cnt += pcieError[0][BadDllp];
    else                                                     cnt  = WLL_4BYTE_MAX;

    // REPLAY_NUM Rollover Status
    if (cnt + pcieError[0][ReplayRollover] <= WLL_4BYTE_MAX) cnt += pcieError[0][ReplayRollover];
    else                                                     cnt  = WLL_4BYTE_MAX;

    // Replay Timer Timeout Status
    if (cnt + pcieError[0][ReplayTimeout] <= WLL_4BYTE_MAX)  cnt += pcieError[0][ReplayTimeout];
    else                                                     cnt  = WLL_4BYTE_MAX;

    return cnt;
}
#endif