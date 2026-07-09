/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "MemIo.h"
#include "HalIrqGic.h"
#include "SharedVarsSoc.h"
#include "Timer.h"
#include "CacheInc.h"
#include "Cache.h"
#include "Fio.h"
#include "Telemetry.h"
#include "Raid.h"

#include "DataProcessorIpc.h"
#include "DataMain.h"

#include "DataMsg.h"
#include "DataMsgProc.h"
#include "Ftl.h"
#include "HalNvmeCsrm.h"
#include "HalNvmeBsrm.h"
#include "HalNvmeDatm.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#include "HalNvmeController.h"
#include "IdlePowerDown.h"
#include "RegPmu.h"
#include "WorkLoadLogRecord.h"

#if (DEBUGDUMP_ENABLE)
#include "DebugDumpRecord.h"
#endif
#if (DATA_TRACELOG_ENABLE)
#include "TraceLogRecord.h"
#endif
#include "Tcg.h"
ITCM_CODE
//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------
uint32_t     gDataXfer2Msg[NUMBER_OF_HW_IO_CMD] = {0};
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
uint64_t     gReadStartTimerms[MAX_DATA_MSG_COUNT];
#endif
DataInfo_t   gDataInfo;
#if(FRC_ENABLE == TRUE)
uint16_t*    gFrcCounter;
uint16_t     gFrcPool = 0;
#endif
uint32_t     gDBadBlk[MAX_DATA_UNC_COUNT] = {0};
uint32_t     gDBadBlkcnt  = 0;
uint32_t     gDBadBlkHead = 0;
uint32_t     gDBadBlkTail = 0;
uint64_t     gDUNC[MAX_DATA_UNC_COUNT] = {0};
uint32_t     gDUNCpba[MAX_DATA_UNC_COUNT] = {0};
uint32_t     gDUNCcnt  = 0;
uint32_t     gDUNCHead = 0;
uint32_t     gDUNCTail = 0;
uint32_t     gDelMcod[MAX_DATA_MSG_COUNT] = {0};
uint32_t     gDelMcodcnt  = 0;
uint32_t     gDelMcodHead = 0;
uint32_t     gDelMcodTail = 0;
#if(DATA_SRS_STATISTICS == TRUE)
DataStatisticTbl_t gDataStatistic;
#endif
TaaReadPba_t* gTaaReadPba;
BuffHold_t*   gHoldBufIdx;

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
#if _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN
HalFwQueueMgr_t* gNvmeFwiaDp1SqMgr[cNvmeFwiaNumberOfDpSq];
HalFwQueueMgr_t* gNvmeFwiaDp1CqMgr[cNvmeFwiaNumberOfDpCq];
#elif _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN
HalFwQueueMgr_t* gNvmeFwiaDp0SqMgr[cNvmeFwiaNumberOfDpSq];
HalFwQueueMgr_t* gNvmeFwiaDp0CqMgr[cNvmeFwiaNumberOfDpCq];
#endif
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
DataOPCLatencyMon_Feature DataLatencyMonitor;
DataOPCLatencyMon_LOG DataLatencyMonitorLog;
#endif
TaaLaaUpdBuf_t* gUncTaaUpdBuf;

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
static tDMSG_CMD_STATUS DataMsg_HostRead(MsgData_t* pMsg);
ATTR_ALWAYS_INLINE tDMSG_CMD_STATUS DataMsg_McodHostRead(MsgData_t *pMsg, taaResourceInfo_t *taaInfo);
static tDMSG_CMD_STATUS DataMsg_HostVendor(MsgVsc_t* pMsg);
static tDMSG_CMD_STATUS DataMsg_HostGetLbaStatus(MsgGetLba_t* pMsg);
static tDMSG_CMD_STATUS DataMsg_HostLbaStatusInfo(MsgLbaStatusInfo_t* pMsg);
static tDMSG_CMD_STATUS DataMsg_HostReset(MsgDataReset_t* pMsg);
#if CO_SUPPORT_SANITIZE
static tDMSG_CMD_STATUS DataMsg_Sanitize(MsgSanitize_t* pMsg);
#endif
#if TCG_ENABLE
static tDMSG_CMD_STATUS DataMsg_TcgReadLaa(MsgRW_t* pMsg);
#endif
static tDMSG_CMD_STATUS DataMsg_Verify(MsgData_t* pMsg);
static tDMSG_CMD_STATUS DataMsg_NotSupport(MsgRW_t* pMsg);
static tDMSG_CMD_STATUS DataMsg_FwCommit(MsgData_t* pMsg);
static tDMSG_CMD_STATUS DataMsg_SmartAdd(MsgData_t* pMsg);

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
static tDMSG_CMD_STATUS DataMsg_LatencyMon(MsgLatencyMon2Data* pLatencyMonCmd);
void ReadLatencyMonitor(uint16_t msgIdx);
#endif

#if (WORKLOADLOG_ENABLE == TRUE)
static tDMSG_CMD_STATUS DataMsg_WorkLoadLog(MsgData_t* pMsg);
#endif
#if TCG_ENABLE
void Data_Tcg_MsgFill(MsgData_t* pMsgLocal);
void Data_ProcMBRRead(MsgRW_t* pMsg);
#endif
void Data_TaaSetUNC(void);
#if (TRIM_UNALIGN_ENABLE == TRUE)
void Data_TrimMcodDelete(uint32_t msgidx, uint32_t hostcmdid, uint32_t laa);
#endif
ATTR_ALWAYS_INLINE tDMSG_CMD_STATUS Data_CheckPba(MsgRW_t* pMsgLocal);
ATTR_ALWAYS_INLINE tDMSG_CMD_STATUS Data_Resource_Avaliable(MsgRW_t* pMsgLocal);

ATTR_ALWAYS_INLINE void Data_TaaWrite4K(MsgRwUpdtL2p_t *pMsg, uint32_t fragId, uint32_t startPba);

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------
///-----------------------------------------------------------------------------
/**
    Check PRP Count Enough
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE bool IsPrpCountNotEnough(uint32_t cmdCnt)
{
    bool result = FALSE;
#if (WORKAROUND_PRP_STARVATION_SSDD_20844 == TRUE)
    if (gAvailablePrpEntries < cmdCnt)
    {
        result = TRUE;
    }
#else
    uint32_t prpCnt;
    prpCnt    = (uint32_t)HalNvme_DatmGetNormalPrpCount();

    if (prpCnt < cmdCnt)
    {
        result = TRUE;
    }
#endif
    return (result);
}
///-----------------------------------------------------------------------------
/**
    Dec PRP Count Enough
**/
//-----------------------------------------------------------------------------
// ATTR_ALWAYS_INLINE void DecPrpCount(uint32_t cmdCnt)
// {
//     if (cmdCnt > 2)
//     {
//         gAvailablePrpEntries -= cmdCnt;
//     }
// }
///-----------------------------------------------------------------------------
/**
    Add PRP Count Enough
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void AddPrpCount(uint32_t cmdCnt)
{
    if (cmdCnt > 2)
    {
        gAvailablePrpEntries += cmdCnt;
    }
}
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
const DataProcHostMsgTbl_t gDataProcHostMsgTable[cMcHostCmdEnd] =
{
    {(DataMsgHandler_t)DataMsg_HostRead         , DATA_MSG_ATTR_NVME_RESET },  // cMcRead
    {(DataMsgHandler_t)DataMsg_HostVendor       , DATA_MSG_ATTR_NVME_RESET },  // cMcVendor
    {(DataMsgHandler_t)DataMsg_HostGetLbaStatus , 0                        },  // cMcGetLbaStatus
    {(DataMsgHandler_t)DataMsg_HostLbaStatusInfo, 0                        },  // cMcLbaStatusInfo
    {(DataMsgHandler_t)DataMsg_HostReset        , 0                        },  // cMcHostReset
#if CO_SUPPORT_SANITIZE
    {(DataMsgHandler_t)DataMsg_Sanitize         , 0                        },  // cMcSanitize
#endif
    {(DataMsgHandler_t)DataMsg_Verify           , 0                        },  // cMcVerify
    {(DataMsgHandler_t)DataMsg_FwCommit         , 0                        },  // cMcFwCommit
#if CO_SUPPORT_OCP_LATENCYMON
    {(DataMsgHandler_t)DataMsg_LatencyMon       , 0                        },  // cMcLatencyMon
#endif
    {(DataMsgHandler_t)DataMsg_SmartAdd         , 0                        },  // cMcSmartAdd
#if (TCG_ENABLE)
    {(DataMsgHandler_t)DataMsg_TcgReadLaa       , 0                        },  // cMcTcgReadLaa
#endif
};
COMPILE_ASSERT(sizeof(gDataProcHostMsgTable) == (sizeof(DataProcHostMsgTbl_t) * cMcHostCmdEnd), "gDataProcHostMsgTable size ERROR");


void DataMsg_DumpInfo(uint32_t level);

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/

// static tDMSG_CMD_STATUS DataMsg_NotSupport(MsgRW_t* pMsg)
// {
//     Debug_Log(cLogCommon, cLogError, ("Data Not Support OP|%d\n", pMsg->xferEntry.opCode));
//     ASSERT(FALSE);
//     return DMSG_CMD_COMPLETE;
// }

//-----------------------------------------------------------------------------
/**
    Fetch Host Read Command
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void DataFetch_HostRequest(void)
{
    uint32_t hostCmdCnt  = 0;
    uint32_t cnt         = 0;
    #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
    uint32_t enable = DataLatencyMonitor.LatencyMonitorStatus.LatencyMonitorFeatureEnable;
    #endif
    HalFwAvailBufAddr_t  ipcDataInfo = {0};
    uint32_t ipcByteCnt, loopCount;
    uint8_t  msbEn = gFtlMsbEnable;


    if (gDataMsgInfo.msgCnt[DMSG_POOL_FREE] > DATA_INTER_RSVD_MSG_CNT)
    {
        cnt = gDataMsgInfo.msgCnt[DMSG_POOL_FREE] - DATA_INTER_RSVD_MSG_CNT;
    }

    ipcByteCnt = HalIpcc_PopConsumerQueueEntries(DATA_IPCC_CQMGR[HP2DATA_IOCQ], &ipcDataInfo, sizeof(IpcIOMsg_t), sizeof(IpcIOMsg_t) * cnt);
    if (ipcByteCnt)
    {
        IpcIOMsg_t *pHp2DaMsg = (IpcIOMsg_t *)ipcDataInfo.pBufAddr0;
        hostCmdCnt = loopCount = (ipcByteCnt / sizeof(IpcIOMsg_t));

        HalFwAvailBufAddr_t mcodDataInfo = {0};
        uint32_t mcodCnt = 0;
        uint32_t mcodReqSize = HalMcod_RequestSqEntries(gMcodSqMgr, hostCmdCnt * sizeof(McodSqEntry_t), &mcodDataInfo, TRUE);
        uint32_t mcodTotal = mcodReqSize / sizeof(McodSqEntry_t);
        McodSqEntry_t *pMCOD = (McodSqEntry_t *)mcodDataInfo.pBufAddr0;

        while (loopCount--)
        {
            MsgRW_t *pMsgLocal = (MsgRW_t *)DataMsg_PopHead(DMSG_POOL_FREE);
            if (pMsgLocal == NULL)
            {
                Debug_Log(cLogData, cLogError, ("FR:%d\n", gDataMsgInfo.msgCnt[DMSG_POOL_FREE]));
                ASSERT(pMsgLocal != NULL);
            }

            MEM_COPY_INLINE((void *)pMsgLocal, (void *)pHp2DaMsg, sizeof(IpcIoCmdEntry_t));


            uint8_t opCode = pMsgLocal->xferEntry.opCode;
            #if (CO_SUPPORT_VERIFY)
            if ((opCode == cMcRead) || (opCode == cMcVerify))
            #else
            if (opCode == cMcRead)
            #endif
            {
                Data_InitMsg_Service_info(pMsgLocal);
            #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
                gRD0CmdCnt++;
            #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
                gRD1CmdCnt++;
            #endif

            #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
                if (enable)
                {
                    gReadStartTimerms[pMsgLocal->rd.msgIdx] = LatencyMonTimer;
                }
            #endif

                if (mcodCnt < mcodTotal)
                {
                    mcodCnt++;
                    ASSERT(pMCOD);
                    pMCOD->dw[0] = MCOD_INSERT_CHK_CMD_DW0(MCOD_INSERT_READ_DW0_TYPE, pMsgLocal->rd.msgIdx);
                    pMCOD->insertCmd.BLK_CNT = pMsgLocal->xferEntry.totalNlb;
                    pMCOD->insertCmd.LAA_LOW = pMsgLocal->xferEntry.laa;
                    pMCOD->insertCmd.LAA_HIGH = 0;
                    pMCOD->insertCmd.NSID = pMsgLocal->xferEntry.nsId;
                    HALLIPCC_NEXT_ENTRY(mcodDataInfo, McodSqEntry_t, pMCOD);
                    // pMCOD = Mcod_Next_Entry(&mcodDataInfo, pMCOD);
                }
                else
                {
                    pMsgLocal->xferEntry.ioRd.mcodMode = cMcodCmdInsert;
                    DataMsg_PushTail(DMSG_POOL_WAIT_MCOD_PROC, (MsgData_t *)pMsgLocal);
                }
            }
        #if (TCG_ENABLE)
            else if (opCode == cMcTcgReadLaa)
            {
                Data_InitMsg_Service_info(pMsgLocal);
                Data_ProcMBRRead(pMsgLocal);
                HalMcod_AbortSqEntries(gMcodSqMgr, sizeof(McodSqEntry_t));
            }
        #endif
            else // reset
            {
                // D_PRINTF("[FwUpdt] Fwtch OP:%d\n", ((MsgRW_t*)pMsgLocal)->xferEntry.opCode);
                if (opCode == cMcHostReset)
                {
                    ((MsgDataReset_t *)pMsgLocal)->rstStep = 0;
                }
                DataMsg_PushTail(DMSG_POOL_WAIT, (MsgData_t *)pMsgLocal);
                HalMcod_AbortSqEntries(gMcodSqMgr, sizeof(McodSqEntry_t));
            }
            HALLIPCC_NEXT_ENTRY(ipcDataInfo, IpcIOMsg_t, pHp2DaMsg);
        }
        cnt -= hostCmdCnt;
        HALIPCC_UPDT_CQ_RDPTR(DATA_IPCC_CQMGR[HP2DATA_IOCQ], (sizeof(IPCCHp2Da_t) * hostCmdCnt));

        if (mcodCnt)
        {
            gDataInfo.mcodReqCnt += mcodCnt;
            HalMcod_UpdateSqWrPtr(gMcodSqMgr, mcodCnt * sizeof(McodSqEntry_t));
        }
    }

    if (msbEn)
    {
        uint32_t rwCmdCnt = 0;

        ipcByteCnt = HalIpcc_PopConsumerQueueEntries(DATA_IPCC_CQMGR[BUFF2DATA_IOCQ], &ipcDataInfo, sizeof(IpcUpdtL2P_t), sizeof(IpcUpdtL2P_t) * cnt);
        if (ipcByteCnt)
        {
            IpcUpdtL2P_t *pEntry = (IpcUpdtL2P_t *)ipcDataInfo.pBufAddr0;

            rwCmdCnt = loopCount = (ipcByteCnt / sizeof(IpcUpdtL2P_t));

            while (loopCount--)
            {
                MsgData_t *pMsg = (MsgData_t *)DataMsg_PopHead(DMSG_POOL_FREE);
                MEM_COPY(pMsg, pEntry, sizeof(IpcL2pCmdEntry_t));
                // D_PRINTF("[DataRecIpc] pMsg|%x OP|%d\n", (uint32_t)pMsg, ((IpcUpdtL2P_t*)pMsg)->data.opCode);
                if ((hostCmdCnt) && (((IpcUpdtL2P_t*)pMsg)->data.opCode == cLutOpWrite))
                {
                    DataMsg_PushTail(DMSG_POOL_UPDATE_FRAG, pMsg);
                }
                else
                {
                    DataMsg_PushTail(DMSG_POOL_UPDATE_L2P, pMsg);
                }
                HALLIPCC_NEXT_ENTRY(ipcDataInfo, IpcUpdtL2P_t, pEntry);
            }
            HALIPCC_UPDT_CQ_RDPTR(DATA_IPCC_CQMGR[BUFF2DATA_IOCQ], (sizeof(IpcUpdtL2P_t) * rwCmdCnt));

            gL2pUpdateCount += rwCmdCnt;
        }
    }
#if (TRIM_UNALIGN_ENABLE == TRUE)
    else
    {
        uint32_t trimCmdCnt = 0;

        ipcByteCnt = HalIpcc_PopConsumerQueueEntries(DATA_IPCC_CQMGR[BUFF2DATA_IOCQ], &ipcDataInfo, sizeof(IpcUpdtL2P_t), sizeof(IpcUpdtL2P_t) * cnt);
        if (ipcByteCnt)
        {
            IpcUpdtL2P_t *pEntry = (IpcUpdtL2P_t *)ipcDataInfo.pBufAddr0;

            trimCmdCnt = loopCount = (ipcByteCnt / sizeof(IpcUpdtL2P_t));

            while (loopCount--)
            {
                MsgRW_t *pMsg = (MsgRW_t *)DataMsg_PopHead(DMSG_POOL_FREE);
                MEM_COPY(pMsg, pEntry, sizeof(IpcL2pCmdEntry_t));
                if (pMsg->xferEntry.opCode == cLutOpTrimUnalign)
                {
                    Debug_Log(cLogTrim, cLogDebug, ("[TRIM_D] UA CID|%3d M.T|%3d Get from Buffer Laa|%X Dmsgidx|%d\n", pMsg->xferEntry.totalNlb, pMsg->xferEntry.hostCmdId, pMsg->xferEntry.laa, pMsg->rd.msgIdx));
                    pMsg->xferEntry.ioRd.mcodMode = cMcodCmdTrimInsert;//Temp use for trim mcod insert case
                    DataMsg_PushTail(DMSG_POOL_WAIT_MCOD_PROC, (MsgData_t *)pMsg);
                }
                else
                {
                    ASSERT(0);
                }
                HALLIPCC_NEXT_ENTRY(ipcDataInfo, IpcUpdtL2P_t, pEntry);
            }
            HALIPCC_UPDT_CQ_RDPTR(DATA_IPCC_CQMGR[BUFF2DATA_IOCQ], (sizeof(IpcUpdtL2P_t) * trimCmdCnt));
        }
    }    
#endif
    #if (FRC_ENABLE == TRUE)
    if(gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_BLK_REL] < (MAX_FRC_POOL - 32))
    {
        uint32_t frcCount = MIN(gDataMsgInfo.msgCnt[DMSG_POOL_FREE], ((MAX_FRC_POOL - 32) - gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_BLK_REL]));
        // frcCount = MIN(frcCount, DATA_MAX_REL_FETCH);
        frcCount = MIN(frcCount, DATA_INTER_RSVD_MSG_CNT);
        ipcByteCnt = HalIpcc_PopConsumerQueueEntries(DATA_IPCC_CQMGR[LUT2DATA_IOCQ], &ipcDataInfo, sizeof(IPCCLut2Da_t), sizeof(IPCCLut2Da_t) * frcCount);
        if (ipcByteCnt)
        {
            uint32_t totalCount, loopCount, ipcCount = 0;
            uint32_t chkfrc = FALSE;
            uint32_t curPool = gFrcPool;
            IPCCLut2Da_t *pLutMsg = (IPCCLut2Da_t *)ipcDataInfo.pBufAddr0;

            totalCount = loopCount = (ipcByteCnt / sizeof(IPCCLut2Da_t));
            while (loopCount--)
            {
			    #if (TRIM_UNALIGN_ENABLE == TRUE)
                if (pLutMsg->opCode == cBufferOpTrimMcod)//Trim Mcod delete
                {
                    Data_TrimMcodDelete(((pLutMsg->dw[0]) >> 8) & 0x3FF, ((pLutMsg->dw[0]) >> 18), pLutMsg->dw[1]);
                }
                else if(pLutMsg->opCode != cBufferOpNsidCreate)
			    #else
                if(pLutMsg->opCode != cBufferOpNsidCreate)
			    #endif
                {
                    if (chkfrc == FALSE)
                    {
                        uint32_t tmpPool = gFrcPool + 1;
                        if (tmpPool == MAX_FRC_POOL)
                        {
                            tmpPool = 0;
                        }
                        if (gFrcCounter[tmpPool] == 0)
                        {
                            gFrcPool = tmpPool;
                            chkfrc = TRUE;
                        }
                        else
                        {
                            goto EXIT_LOOP;
                            ASSERT(0);
                            break;
                        }
                    }
                    MsgData_t* pMsgLocal = DataMsg_PopHead(DMSG_POOL_FREE);
                    MEM_COPY_INLINE((uint32_t *)pMsgLocal, (uint32_t *)pLutMsg, sizeof(uint32_t));
                    pMsgLocal->ipccParam[1] = curPool; // Record check pool

                    DataMsg_PushTail(DMSG_POOL_WAIT_BLK_REL, pMsgLocal);
                }
                else
                {
                    uint32_t copyAddr = TRUE;
                    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
                    if (smNvmeCreateCPU[cCoreData0] == cCoreWaitStop) smNvmeCreateCPU[cCoreData0] = cCoreStop;

                    while(smNvmeCreateCPU[cCoreData0] != cCoreService)
                    {
                        if (PLP_CHECK_STATUS(PLP_DISCHARGE))
                        {
                            smNvmeCreateCPU[cCoreData0] = cCoreService;
                            copyAddr                    = FALSE;
                        }
                    }
                    #endif
                    #if (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
                    if (smNvmeCreateCPU[cCoreData1] == cCoreWaitStop) smNvmeCreateCPU[cCoreData1] = cCoreStop;

                    while(smNvmeCreateCPU[cCoreData1] != cCoreService)
                    {
                        if (PLP_CHECK_STATUS(PLP_DISCHARGE))
                        {
                            smNvmeCreateCPU[cCoreData1] = cCoreService;
                            copyAddr                    = FALSE;
                        }
                    }
                    #endif
                    if (copyAddr)
                    {
                        MEM_COPY(&gNsidStartIdx[0], (uint32_t*)smDramC0FtlRootIdxAddr, sizeof(uint32_t) * FTL_NS_COUNT);
                    }
                }
                ipcCount++;
                HALLIPCC_NEXT_ENTRY(ipcDataInfo, IPCCLut2Da_t, pLutMsg);
            }

            EXIT_LOOP:
            if (ipcCount != totalCount)
            {
                HalIpcc_RecallConsumerQueueFwRdPtr(DATA_IPCC_CQMGR[LUT2DATA_IOCQ], (totalCount - ipcCount) * sizeof(IPCCLut2Da_t));
                ipcByteCnt -= (totalCount - ipcCount) * sizeof(IPCCLut2Da_t);
            }
            HALIPCC_UPDT_CQ_RDPTR(DATA_IPCC_CQMGR[LUT2DATA_IOCQ], ipcByteCnt);
        }
    }
    #endif
}

//-----------------------------------------------------------------------------
/**
    @ brief Host command Mcod pending fiber
            Check Mcod operation status.

    @param[in]  None

    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Data_McodPendingFiber(void)
{
    McodCqEntry_t* pEntry;
    McodCmdType_t opMode;
    HalFwAvailBufAddr_t mcodAvailInfo = {0};
    tDMSG_CMD_STATUS reqResult;
    MsgData_t*       pMsgLocal;
    uint32_t rid, cnt, readCnt = 0;
    uint32_t byteCount = HalMcod_PopCqEntries(gMcodCqMgr, (gDataInfo.mcodReqCnt) * sizeof(McodCqEntry_t) * cMcodCmdTypeEnd, &mcodAvailInfo);
    uint32_t entryCount = byteCount / sizeof(McodCqEntry_t);

    cnt = entryCount;
    if (entryCount == 0)
        return;
    else if (gIdleFlag) gIdleFlag = FALSE;

    HalFwAvailBufAddr_t taaAvailInfo = {0};
    taaResourceInfo_t taaResource = {0};
    uint32_t taaTotalCnt;
    taaResource.taaAvaInfo = &taaAvailInfo;
    taaResource.taaCount = taaTotalCnt = HalTaa_GetSqEntries(gTaaQueueMgr.pNormalSq, gDataInfo.mcodReqCnt * 2, &taaAvailInfo);
    taaResource.pTaaSq = (TaaSqEntry_t *)taaAvailInfo.pBufAddr0;
#if (TRIM_UNALIGN_ENABLE == TRUE)
    uint32_t trimcnt = gTrimMcodCount;
    if (trimcnt)
    {
        while (entryCount--)
        {
            pEntry = (McodCqEntry_t*)mcodAvailInfo.pBufAddr0;
            opMode = pEntry->insertStatus.CMD;
            if (pEntry->insertStatus.STATUS != 0)
            {
                if(opMode == cMcodCmdDelete)
                {
                    Debug_Log(cLogHost, cLogError, ("Mcod Delete status error = %X\n", pEntry->delOrUpdateStatus.STATUS));
                }
                else
                {
                    Debug_Log(cLogHost, cLogError, ("Mcod Insert status error = %X\n", pEntry->insertStatus.STATUS));
                }
                #if (DEBUGDUMP_ENABLE == TRUE)
                    DebugDump_Trigger(MAIN_STOP_MEMORYERROR, 0, 0, __FILE__, __LINE__);
                #endif
            }
            else if(opMode != cMcodCmdDelete)
            {
                rid = (pEntry->insertStatus.CORE_ID << 8) + pEntry->insertStatus.CMD_ID;
                pMsgLocal = (MsgData_t*)&gDataMsgPool[rid];

                gMcodCmdMap[rid]  = pEntry->insertStatus.IN_SLOT;
                // gMcodCmdInfo[rid] = pEntry->insertStatus.SEQ_NUM;

                if (pEntry->insertStatus.LBA_WOD)
                {
                    ((MsgRW_t*)pMsgLocal)->mcodReInsert = TRUE;
                    ((MsgRW_t*)pMsgLocal)->xferEntry.ioRd.mcodMode = cMcodCmdDelete;
                    DataMsg_PushTail(DMSG_POOL_WAIT_MCOD_PROC, pMsgLocal);
                }
                else
                {
                    switch (((MsgRW_t*)pMsgLocal)->xferEntry.opCode)
                    {
                        case cLutOpTrimUnalign:
                        {
                            if (pEntry->insertStatus.LAA_ROD)
                            {
                                Debug_Log(cLogTrim, cLogInfo, ("[TRIM_D] UA M.T|%3d MCOD Insert LAA|%X Dmsgidx|%3d ---Hit Read\n", ((MsgRW_t*)pMsgLocal)->xferEntry.hostCmdId, ((MsgRW_t*)pMsgLocal)->xferEntry.laa, ((MsgRW_t *)pMsgLocal)->rd.msgIdx));
                                ((MsgRW_t*)pMsgLocal)->mcodReInsert = TRUE;
                                ((MsgRW_t*)pMsgLocal)->xferEntry.ioRd.mcodMode = cMcodCmdDelete;
                                gTrimMcodCount--;
                                DataMsg_PushTail(DMSG_POOL_WAIT_MCOD_PROC, pMsgLocal);
                            }
                            else
                            {
                                Debug_Log(cLogTrim, cLogDebug, ("[TRIM_D] UA M.T|%3d MCOD Insert LAA|%X Dmsgidx|%3d ---Done\n", ((MsgRW_t*)pMsgLocal)->xferEntry.hostCmdId, ((MsgRW_t*)pMsgLocal)->xferEntry.laa, ((MsgRW_t *)pMsgLocal)->rd.msgIdx));
                                gTrimMcodCount--;
                                DataMsg_PushTail(DMSG_POOL_WAIT_IPCC_BUF, pMsgLocal);
                            }
                        }
                            break;
                        #if (TCG_ENABLE)
                        case cMcTcgReadLaa:
                        {
                        #if (FRC_ENABLE == TRUE)
                            readCnt++;
                            ((MsgRW_t*)pMsgLocal)->frcpool = gFrcPool;
                            // D_PRINTF("[Fetch] laa:%x nb|%d. CId|%d\n",pMsg->xferEntry.laa, pMsg->xferEntry.nb, pMsg->xferEntry.hostCmdId);
                        #endif
                            ((MsgRW_t*)pMsgLocal)->step = TCG_GET_L2P;//insert done
                            DataMsg_PushTail(DMSG_POOL_WAIT, pMsgLocal);
                        }
                            break;
                        #endif

                        default:
                        {
                        #if (FRC_ENABLE == TRUE)
                            readCnt++;
                            ((MsgRW_t*)pMsgLocal)->frcpool = gFrcPool;
                            // D_PRINTF("[Fetch] laa:%x nb|%d. CId|%d\n",pMsg->xferEntry.laa, pMsg->xferEntry.nb, pMsg->xferEntry.hostCmdId);
                        #endif
                            
                            if (taaResource.taaCount >= 2)
                            {
                                reqResult = DataMsg_McodHostRead(pMsgLocal, &taaResource);

                                if (reqResult != DMSG_CMD_WAIT_COMPLETE)
                                {
                                    DataMsg_PushTail(DMSG_POOL_WAIT, pMsgLocal);
                                    // wait = 1;
                                }
                            }
                            else
                            {
                                DataMsg_PushTail(DMSG_POOL_WAIT, pMsgLocal);
                            }
                        }
                            break;
                    }
                }
                //Debug_Log(cLogHost, cLogDebug, ("Mcod insert status, cmdId = %d, row = %d, col = %d, seqNum = %d\n", cmdId, smMcodFwInfo[cmdId].b.row, smMcodFwInfo[cmdId].b.col, smMcodFwInfo[cmdId].b.seqNum));
            }
            else// if(opMode == cMcodCmdDelete)
            {
                rid = ((uint32_t)pEntry->delOrUpdateStatus.CORE_ID<<8) + (uint32_t)pEntry->delOrUpdateStatus.CMD_ID;
                pMsgLocal = (MsgData_t*)&gDataMsgPool[rid];

                if (((MsgRW_t*)pMsgLocal)->mcodReInsert)
                {
                    ((MsgRW_t*)pMsgLocal)->mcodReInsert = FALSE;
                    #if (TCG_ENABLE)
                    if (((MsgRW_t*)pMsgLocal)->xferEntry.opCode == cMcTcgReadLaa)
                    {
                        ((MsgRW_t*)pMsgLocal)->step = TCG_MCOD_INSERT;
                        DataMsg_PushTail(DMSG_POOL_WAIT, pMsgLocal);
                    }
                    else if (((MsgRW_t*)pMsgLocal)->xferEntry.opCode != cLutOpTrimUnalign)
                    #else
                    if (((MsgRW_t*)pMsgLocal)->xferEntry.opCode != cLutOpTrimUnalign)
                    #endif
                    {
                        ((MsgRW_t*)pMsgLocal)->xferEntry.ioRd.mcodMode = cMcodCmdInsert;
                    }
                    else
                    {
                        Debug_Log(cLogTrim, cLogDebug, ("[TRIM_D] UA M.T|%3d MCOD Insert LAA|%X Dmsgidx|%3d ---Reinsert\n", ((MsgRW_t*)pMsgLocal)->xferEntry.hostCmdId, ((MsgRW_t*)pMsgLocal)->xferEntry.laa, ((MsgRW_t *)pMsgLocal)->rd.msgIdx));
                        ((MsgRW_t*)pMsgLocal)->xferEntry.ioRd.mcodMode = cMcodCmdTrimInsert;
                    }
                    DataMsg_PushTail(DMSG_POOL_WAIT_MCOD_PROC, (MsgData_t*)pMsgLocal);
                }
                else
                {
                    ((MsgRW_t*)pMsgLocal)->rd.mcodDone = TRUE;
                }
            }
            //Debug_Log(cLogHost, cLogDebug, ("Mcod operation status. cmdId = %d, opMode = %d\n", cmdId, opMode));

            mcodAvailInfo.bufLen0 -= sizeof(McodCqEntry_t);
            if (mcodAvailInfo.bufLen0 == 0)
            {
                mcodAvailInfo.pBufAddr0 = mcodAvailInfo.pBufAddr1;
            }
            else
            {
                mcodAvailInfo.pBufAddr0 += (sizeof(McodCqEntry_t) >> 2);
            }
        }
    }
    else//no trim case
#endif
    {
        while (entryCount--)
        {
            pEntry = (McodCqEntry_t*)mcodAvailInfo.pBufAddr0;
            opMode = pEntry->insertStatus.CMD;
            if (pEntry->insertStatus.STATUS != 0)
            {
                if(opMode == cMcodCmdDelete)
                {
                    Debug_Log(cLogHost, cLogError, ("Mcod Delete status error = %X\n", pEntry->delOrUpdateStatus.STATUS));
                }
                else
                {
                    Debug_Log(cLogHost, cLogError, ("Mcod Insert status error = %X\n", pEntry->insertStatus.STATUS));
                }
                #if (DEBUGDUMP_ENABLE == TRUE)
                    DebugDump_Trigger(MAIN_STOP_MEMORYERROR, 0, 0, __FILE__, __LINE__);
                #endif
            }
            else if(opMode != cMcodCmdDelete)
            {
                rid = (pEntry->insertStatus.CORE_ID << 8) + pEntry->insertStatus.CMD_ID;
                pMsgLocal = (MsgData_t*)&gDataMsgPool[rid];

                gMcodCmdMap[rid]  = pEntry->insertStatus.IN_SLOT;
                // gMcodCmdInfo[rid] = pEntry->insertStatus.SEQ_NUM;

                if (pEntry->insertStatus.LBA_WOD)
                {
                    ((MsgRW_t*)pMsgLocal)->mcodReInsert = TRUE;
                    ((MsgRW_t*)pMsgLocal)->xferEntry.ioRd.mcodMode = cMcodCmdDelete;
                    DataMsg_PushTail(DMSG_POOL_WAIT_MCOD_PROC, pMsgLocal);
                }
                else
                {
                    #if 1//(TCG_ENABLE) //Open for performance issue
                    if (((MsgRW_t*)pMsgLocal)->xferEntry.opCode == cMcTcgReadLaa)
                    {
                    #if (FRC_ENABLE == TRUE)
                        readCnt++;
                        ((MsgRW_t*)pMsgLocal)->frcpool = gFrcPool;
                        // D_PRINTF("[Fetch] laa:%x nb|%d. CId|%d\n",pMsg->xferEntry.laa, pMsg->xferEntry.nb, pMsg->xferEntry.hostCmdId);
                    #endif
                        ((MsgRW_t*)pMsgLocal)->step = TCG_GET_L2P;//insert done
                        DataMsg_PushTail(DMSG_POOL_WAIT, pMsgLocal);
                    }
                    else
                    #endif
                    {
                    #if (FRC_ENABLE == TRUE)
                        readCnt++;
                        ((MsgRW_t*)pMsgLocal)->frcpool = gFrcPool;
                    // D_PRINTF("[Fetch] laa:%x nb|%d. CId|%d\n",pMsg->xferEntry.laa, pMsg->xferEntry.nb, pMsg->xferEntry.hostCmdId);
                    #endif
                        if (taaResource.taaCount >= 2)
                        {
                            reqResult = DataMsg_McodHostRead(pMsgLocal, &taaResource);

                            if (reqResult != DMSG_CMD_WAIT_COMPLETE)
                            {
                                DataMsg_PushTail(DMSG_POOL_WAIT, pMsgLocal);
                                // wait = 1;
                            }
                        }
                        else
                        {
                            DataMsg_PushTail(DMSG_POOL_WAIT, pMsgLocal);
                        }
                    }
                }
                //Debug_Log(cLogHost, cLogDebug, ("Mcod insert status, cmdId = %d, row = %d, col = %d, seqNum = %d\n", cmdId, smMcodFwInfo[cmdId].b.row, smMcodFwInfo[cmdId].b.col, smMcodFwInfo[cmdId].b.seqNum));
            }
            else// if(opMode == cMcodCmdDelete)
            {
                rid = ((uint32_t)pEntry->delOrUpdateStatus.CORE_ID<<8) + (uint32_t)pEntry->delOrUpdateStatus.CMD_ID;
                pMsgLocal = (MsgData_t*)&gDataMsgPool[rid];

                if (((MsgRW_t*)pMsgLocal)->mcodReInsert)
                {
                    ((MsgRW_t*)pMsgLocal)->mcodReInsert = FALSE;

                    #if (TRIM_UNALIGN_ENABLE == TRUE)
                    #if (TCG_ENABLE)
                    if (((MsgRW_t*)pMsgLocal)->xferEntry.opCode == cMcTcgReadLaa)
                    {
                        ((MsgRW_t*)pMsgLocal)->step = TCG_MCOD_INSERT;
                        DataMsg_PushTail(DMSG_POOL_WAIT, pMsgLocal);
                    }
                    else if (((MsgRW_t*)pMsgLocal)->xferEntry.opCode != cLutOpTrimUnalign)
                    #else
                    if (((MsgRW_t*)pMsgLocal)->xferEntry.opCode != cLutOpTrimUnalign)
                    #endif
                    {
                        ((MsgRW_t*)pMsgLocal)->xferEntry.ioRd.mcodMode = cMcodCmdInsert;
                        DataMsg_PushTail(DMSG_POOL_WAIT_MCOD_PROC, (MsgData_t*)pMsgLocal);
                    }
                    else
                    {
                        Debug_Log(cLogTrim, cLogDebug, ("[TRIM_D] UA M.T|%3d MCOD Insert LAA|%X Dmsgidx|%3d ---Reinsert\n", ((MsgRW_t*)pMsgLocal)->xferEntry.hostCmdId, ((MsgRW_t*)pMsgLocal)->xferEntry.laa, ((MsgRW_t *)pMsgLocal)->rd.msgIdx));
                        ((MsgRW_t*)pMsgLocal)->xferEntry.ioRd.mcodMode = cMcodCmdTrimInsert;
                        DataMsg_PushTail(DMSG_POOL_WAIT_MCOD_PROC, (MsgData_t*)pMsgLocal);
                    }
                    #else
                    #if (TCG_ENABLE)
                    if (((MsgRW_t*)pMsgLocal)->xferEntry.opCode == cMcTcgReadLaa)
                    {
                        ((MsgRW_t*)pMsgLocal)->step = TCG_MCOD_INSERT;
                        DataMsg_PushTail(DMSG_POOL_WAIT, pMsgLocal);
                    }
                    else
                    #endif
                    {
                        ((MsgRW_t*)pMsgLocal)->xferEntry.ioRd.mcodMode = cMcodCmdInsert;
                        DataMsg_PushTail(DMSG_POOL_WAIT_MCOD_PROC, (MsgData_t*)pMsgLocal);
                    }
                    #endif
                }
                else
                {
                    ((MsgRW_t*)pMsgLocal)->rd.mcodDone = TRUE;
                }
            }
            //Debug_Log(cLogHost, cLogDebug, ("Mcod operation status. cmdId = %d, opMode = %d\n", cmdId, opMode));

            mcodAvailInfo.bufLen0 -= sizeof(McodCqEntry_t);
            if (mcodAvailInfo.bufLen0 == 0)
            {
                mcodAvailInfo.pBufAddr0 = mcodAvailInfo.pBufAddr1;
            }
            else
            {
                mcodAvailInfo.pBufAddr0 += (sizeof(McodCqEntry_t) >> 2);
            }
        }
    }
    if (readCnt)
    {
        gFrcCounter[gFrcPool] += readCnt;
    }

    if (taaResource.taaCount)
    {
        HalTaa_RecallSqFwPtr(gTaaQueueMgr.pNormalSq, (taaResource.taaCount));
    }
    if (taaResource.taaCount != taaTotalCnt)
    {
        HALTAA_UPDT_SQ_TAIL_PTR(gTaaQueueMgr.pNormalSq, (taaTotalCnt - taaResource.taaCount));
    }

    if (byteCount > 0)
    {
        HalMcod_UpdateCqRdPtr(gMcodCqMgr, byteCount);
        gDataInfo.mcodReqCnt -= cnt;
    }
}

///-----------------------------------------------------------------------------
/**
    Fetch Admin Command
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void DataFetch_AdminRequest(void)
{
    IPCCAd2Da_t*     pAd2DaMsg = NULL;
    MsgData_t*       pMsgLocal;
    tDMSG_CMD_STATUS reqResult;
    if (gDataMsgInfo.msgCnt[DMSG_POOL_FREE])
    {
        // Admin Command
        if(( pAd2DaMsg = HALIPCC_POP_CQ_ENTRY(DATA_IPCC_CQMGR[AD2DATA_CMDCQ], sizeof(IPCCAd2Da_t))) != NULL)
        {
            pMsgLocal = DataMsg_PopHead(DMSG_POOL_FREE);

            MEM_COPY((uint8_t*)(&(pMsgLocal->ipccParam[0])), pAd2DaMsg, sizeof(IPCCAd2Da_t));
            HALIPCC_UPDT_CQ_RDPTR(DATA_IPCC_CQMGR[AD2DATA_CMDCQ], sizeof(IPCCAd2Da_t));
            #if (TCG_ENABLE)
            if (((MsgRW_t*)pMsgLocal)->xferEntry.opCode == cMcTcgReadLaa)
            {
                Data_Tcg_MsgFill(pMsgLocal);
            }
            #endif
            if (gDataMsgInfo.msgCnt[DMSG_POOL_WAIT])
            {
                DataMsg_PushTail(DMSG_POOL_WAIT, (MsgData_t*) pMsgLocal);
            }
            else
            {
                reqResult = gDataProcHostMsgTable[((MsgRW_t*)pMsgLocal)->xferEntry.opCode].fptr(pMsgLocal);
                switch (reqResult)
                {
                    case DMSG_CMD_COMPLETE:
                        DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t*) pMsgLocal);
                        break;
                    case DMSG_CMD_POSTPONE:
                        DataMsg_PushTail(DMSG_POOL_WAIT, (MsgData_t*) pMsgLocal);
                        break;
                    case DMSG_CMD_HALT:
                        DataMsg_PushHead(DMSG_POOL_WAIT, (MsgData_t*) pMsgLocal);
                        break;
                    case DMSG_CMD_WAIT_COMPLETE:
                        //Do nothing
                        break;
                    default:
                        Debug_Log(cLogData, cLogError,("reqErr|%d\n", reqResult));
                        ASSERT(0);
                        break;
                }
            }
        }
    }
}

#if (FRC_ENABLE == TRUE)
ATTR_ALWAYS_INLINE void Frc_Decrease(uint32_t pool)
{
     if (gFrcCounter[pool])
     {
        gFrcCounter[pool]--;
     }
     else
     {
        DataMsg_DumpInfo(0x6);
        ASSERT(0);
     }
}

ATTR_ALWAYS_INLINE tDMSG_CMD_STATUS Data_ProcRelBlk(void)
{
    uint32_t *pEntry = NULL;
    MsgData_t* pMsgLocal = (MsgData_t*) gDataMsgInfo.head[DMSG_POOL_WAIT_BLK_REL];
    uint32_t curpool = pMsgLocal->ipccParam[1], prevpool;
    prevpool = (curpool == 0) ? (MAX_FRC_POOL - 1) : (curpool - 1);
    if ((gFrcCounter[prevpool] == 0) && (gFrcCounter[curpool] == 0) && ((pEntry = (uint32_t*)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2BUFF_IOSQ], sizeof(uint32_t))) != NULL))
    {
        pMsgLocal = (MsgData_t*)DataMsg_PopHead(DMSG_POOL_WAIT_BLK_REL);
        *pEntry = pMsgLocal->ipccParam[0];
        //D_PRINTF("Data Rel ru|%X pu|%d\n", ((IpcReleaseBlock_t*)pEntry)->sru, ((IpcReleaseBlock_t*)pEntry)->puId);

        HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2BUFF_IOSQ], sizeof(uint32_t));
        DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t*)pMsgLocal);
        return DMSG_CMD_COMPLETE;
    }
    else
    {
        //if (gFrcCounter[pMsgLocal->ipccParam[1]] == 0) D_PRINTF("#D%d Rel chk 0 but no Da2Buf SQ\n", HalCpu_GetCoreId());
        ASSERT(pEntry == NULL);
        return DMSG_CMD_HALT;
    }
}
#endif

//push error case info for BUFFER
ATTR_ALWAYS_INLINE void Data_PushDelMcod(uint32_t value)
{
    gDelMcod[gDelMcodTail] = value;

    gDelMcodcnt++;
    if(++gDelMcodTail >= MAX_DATA_MSG_COUNT)
    {
        gDelMcodTail = 0;
    }
    BIT_SET(gDataMsgInfo.nmPerfBmp, BIT(DELMCOD_BMP_CNT));
}

//pop error case info for BUFFER
uint32_t Data_PopBadBlk(void)
{
    uint32_t value;

    ASSERT(gDBadBlkcnt != 0);
    gDBadBlkcnt--;
    value = gDBadBlk[gDBadBlkHead];
    if(++gDBadBlkHead >= MAX_DATA_UNC_COUNT)
    {
        gDBadBlkHead = 0;
    }
    return value;
}
//push error case info for BUFFER
void Data_PushBadBlk(FioReq_t* pReq)
{
    FtlFragPba4B_t pba = (FtlFragPba4B_t)pReq->sq.paaAddr;
    IpcSetBadBlock_t setBad;
    setBad.ru     = pba.b.block;
    setBad.puId   = pReq->reqHdr.die;
    setBad.plane  = pba.b.plane;
    setBad.opCode = cBufferOpSetBadBlock;
    gDBadBlk[gDBadBlkTail] = setBad.dw;

    gDBadBlkcnt++;
    if(++gDBadBlkTail >= MAX_DATA_UNC_COUNT)
    {
        gDBadBlkTail = 0;
    }
    BIT_SET(gDataMsgInfo.miscReqBmp, BIT(BADBLK_BMP_CNT));
}

//pop UNC case info for LUT
void Data_PopUNC2Lut(uint32_t idx, IpcReadUncInfo_t* pEntry, uint32_t cnt)
{
    DataUNCinfo_t UncInfo;
    FtlFragPba4B_t pba;
    UncInfo.all64 = gDUNC[idx];
    pba.all32     = gDUNCpba[idx];

    pEntry->ru    = pba.b.block;
    pEntry->pu    = UncInfo.die;
    pEntry->len   = cnt;
    Debug_Log(cLogData, cLogInfo, ("[UNC]R-SetUNC2Lut PU:%d RU:%x Cnt:%d\n", pEntry->pu, pEntry->ru, pEntry->len));

    gDUNC[idx]    = 0;
    gDUNCpba[idx] = 0;
}
//push error case info for LUT
void Data_PushUNC(FioReq_t* pReq, MsgRW_t* pHcmdMsg)
{
    DataUNCinfo_t unc_info;
    uint32_t idx = 0;
    while (gDUNC[gDUNCTail] || gDUNCpba[gDUNCTail])//Process TAA
    {
        if(++gDUNCTail >= MAX_DATA_UNC_COUNT)
        {
            gDUNCTail = 0;
        }
        if (++idx >= MAX_DATA_UNC_COUNT)
        {
            Debug_Log(cLogData, cLogError, ("[UNC]R-SetUNC Fail UNCcnt|%d\n", gDUNCcnt));
            ASSERT(0);
        }
    }
    Debug_Log(cLogData, cLogInfo, ("[UNC]R-SetUNC CID|%3d PU:%d Pba:%x Cnt:%d UNCcnt|%d\n", pHcmdMsg->xferEntry.hostCmdId, pReq->reqHdr.die, pReq->sq.paaAddr, pReq->sq.paaCnt, gDUNCcnt));
    unc_info.LaaS   = pHcmdMsg->xferEntry.laa;
    unc_info.paaCnt = pReq->sq.paaCnt;
    unc_info.ofst   = pReq->readofst;
    unc_info.nsId   = pHcmdMsg->xferEntry.nsId;
    unc_info.die    = pReq->reqHdr.die;

    gDUNC[gDUNCTail]    = unc_info.all64;
    gDUNCpba[gDUNCTail] = pReq->sq.paaAddr;
    gDUNCcnt++;
    if(++gDUNCTail >= MAX_DATA_UNC_COUNT)
    {
        gDUNCTail = 0;
    }
    BIT_SET(gDataMsgInfo.miscReqBmp, BIT(DUNC_BMP_CNT));
}

///-----------------------------------------------------------------------------
/**
    Process Host Read Command
**/
//-----------------------------------------------------------------------------
static tDMSG_CMD_STATUS DataMsg_HostRead(MsgData_t* pMsg)
{
    MsgRW_t*         pMsgLocal = (MsgRW_t*)pMsg;
    uint32_t         Laa, Entry, fragId, fragEntry;
    uint16_t         ssdCnt, nsId;
    uint8_t          msb = gFtlMsbEnable;

    Laa               = pMsgLocal->xferEntry.laa;
    ssdCnt            = pMsgLocal->xferEntry.nb;
    pMsgLocal->ssdCnt = ssdCnt;
    nsId              = pMsgLocal->xferEntry.nsId;
    /*====================================================================
    // TODO: Read flow-> Get L2P(TAA) -> check FWLL or HWLL -> PU slicing
    *///==================================================================

    if (gDataInfo.taaReqCnt >= TAA_SUBMISSION_QUEUE_ENTRY_CNT)
        return DMSG_CMD_POSTPONE;

    if (ssdCnt == 1)
    {
        // if (msb)
        // {
        //     Data_LookupRoot((MsgRwUpdtL2p_t *)pMsgLocal,cData_ReadRoot4K, nsId, Laa);
        // }
        // else
        {
            Entry = FTL_ROOT_START_ENTRY(nsId) + (Laa >> FTL_ENTRY_COUNT_BIT);
            fragId = pMsgLocal->rd.fragIdS = gFtlTable[Entry];
            if (fragId < FTL_HOST_FRAG_COUNT)
            {
                Data_TaaRead4K(pMsgLocal, Laa, fragId, NULL);
            }
            else if (fragId == FTL_UNMAP)
            {
                Data_ProcPba4K(pMsgLocal, DWORD_MASK);
            }
            else if (fragId == FTL_UNC)
            {
                return DMSG_CMD_UNC;
            }
        }
    }
    else
    {
        uint32_t readlen, Len = ssdCnt;

        Entry = FTL_ROOT_START_ENTRY(nsId) + (Laa >> FTL_ENTRY_COUNT_BIT);
        fragId = pMsgLocal->rd.fragIdS = gFtlTable[Entry];
        fragEntry  = FTL_GET_2N_MOD(Laa, FTL_ENTRY_COUNT);
        while(Len)
        {
            readlen   = MIN((FTL_ENTRY_COUNT - fragEntry), FTL_TAA_MAX_XFER_COUNT);
            readlen   = MIN(readlen, Len);

            if (fragId < FTL_HOST_FRAG_COUNT)
            {
                Data_TaaRead(pMsgLocal, Laa, fragId, readlen, NULL);
            }
            else if (fragId == FTL_UNMAP)
            {
                uint32_t hCmdIdx = pMsgLocal->xferEntry.hostCmdId;

                MEM_SET(&gTaaReadPba[(hCmdIdx >> 1)].Pba[Laa - pMsgLocal->xferEntry.laa], DWORD_MASK, sizeof(FtlFragPba4B_t) * readlen);
            }
            else if (fragId == FTL_UNC)
            {
                return DMSG_CMD_UNC;
            }
            fragEntry += readlen;
            Len -= readlen;
            Laa += readlen;
            if((fragEntry == FTL_ENTRY_COUNT) && (Len))
            {
                fragEntry = 0;
                Entry = FTL_ROOT_START_ENTRY(nsId) + (Laa >> FTL_ENTRY_COUNT_BIT);
                fragId = pMsgLocal->rd.fragIdE = gFtlTable[Entry];
                if (fragId == FTL_UNC)
                {
                    return DMSG_CMD_UNC;
                }
            }
        }

        if (pMsgLocal->rd.divCnt == 0) //Dummy case!!!!
        {
            tDMSG_CMD_STATUS cmdSt = Data_CheckPba(pMsgLocal);
            if (cmdSt == DMSG_CMD_COMPLETE)
            {
                if (gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_RES_AVA])
                {
                    DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t*)pMsgLocal);
                }
                else
                {
                    cmdSt = Data_Resource_Avaliable((MsgRW_t*)pMsgLocal);
                    if (cmdSt != DMSG_CMD_COMPLETE)
                    {
                        DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t*)pMsgLocal);
                    }
                }
            }
        }
    }
#if(DATA_SRS_STATISTICS == TRUE)
    gDataStatistic.HostReadClusterCount += ((MsgRW_t*)pMsg)->ssdCnt;
    // D_PRINTF("[SRS]#D%d Cluster Count|%d\n",HalCpu_GetCoreId(), (uint32_t) gDataStatistic.HostReadClusterCount);
#endif
    return DMSG_CMD_WAIT_COMPLETE;
}

ATTR_ALWAYS_INLINE tDMSG_CMD_STATUS DataMsg_McodHostRead(MsgData_t *pMsg, taaResourceInfo_t *taaInfo)
{
    MsgRW_t *pMsgLocal = (MsgRW_t *)pMsg;
    uint32_t Laa, Entry, fragId, fragEntry;
    uint32_t ssdCnt = pMsgLocal->xferEntry.nb, nsId = pMsgLocal->xferEntry.nsId;
    // uint8_t msb = gFtlMsbEnable;

    pMsgLocal->ssdCnt = ssdCnt;
    Laa = pMsgLocal->xferEntry.laa;
    /*====================================================================
    // TODO: Read flow-> Get L2P(TAA) -> check FWLL or HWLL -> PU slicing
    */
    //==================================================================
    if (ssdCnt == 1)
    {
        // if (msb)
        //{
        //     Data_LookupRoot((MsgRwUpdtL2p_t *)pMsgLocal,cData_ReadRoot4K, nsId, Laa);
        //        }
        // else
        {
            Entry = FTL_ROOT_START_ENTRY(nsId) + (Laa >> FTL_ENTRY_COUNT_BIT);
            fragId = pMsgLocal->rd.fragIdS = gFtlTable[Entry];
            if (fragId < FTL_HOST_FRAG_COUNT)
            {
                Data_TaaRead4K(pMsgLocal, Laa, fragId, taaInfo);
            }
            else if (fragId == FTL_UNMAP)
            {
                Data_ProcPba4K(pMsgLocal, DWORD_MASK);
            }
            else if (fragId == FTL_UNC)
            {
                return DMSG_CMD_UNC;
            }
        }
    }
    else
    {
        uint32_t readlen, Len = ssdCnt;

        Entry = FTL_ROOT_START_ENTRY(nsId) + (Laa >> FTL_ENTRY_COUNT_BIT);
        fragId = pMsgLocal->rd.fragIdS = gFtlTable[Entry];
        fragEntry = FTL_GET_2N_MOD(Laa, FTL_ENTRY_COUNT);
        while (Len)
        {
            readlen = MIN((FTL_ENTRY_COUNT - fragEntry), FTL_TAA_MAX_XFER_COUNT);
            readlen = MIN(readlen, Len);

            if (fragId < FTL_HOST_FRAG_COUNT)
            {
                Data_TaaRead(pMsgLocal, Laa, fragId, readlen, taaInfo);
            }
            else if (fragId == FTL_UNMAP)
            {
                uint32_t hCmdIdx = pMsgLocal->xferEntry.hostCmdId;

                MEM_SET(&gTaaReadPba[(hCmdIdx >> 1)].Pba[Laa - pMsgLocal->xferEntry.laa], DWORD_MASK, sizeof(FtlFragPba4B_t) * readlen);
            }
            else if (fragId == FTL_UNC)
            {
                return DMSG_CMD_UNC;
            }
            fragEntry += readlen;
            Len -= readlen;
            Laa += readlen;
            if ((fragEntry == FTL_ENTRY_COUNT) && (Len))
            {
                fragEntry = 0;
                Entry = FTL_ROOT_START_ENTRY(nsId) + (Laa >> FTL_ENTRY_COUNT_BIT);
                fragId = pMsgLocal->rd.fragIdE = gFtlTable[Entry];
                if (fragId == FTL_UNC)
                {
                    return DMSG_CMD_UNC;
                }
            }
        }

        if (pMsgLocal->rd.divCnt == 0) // Dummy case!!!!
        {
            tDMSG_CMD_STATUS cmdSt = Data_CheckPba(pMsgLocal);
            if (cmdSt == DMSG_CMD_COMPLETE)
            {
                if (gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_RES_AVA])
                {
                    DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t *)pMsgLocal);
                }
                else
                {
                    cmdSt = Data_Resource_Avaliable((MsgRW_t *)pMsgLocal);
                    if (cmdSt != DMSG_CMD_COMPLETE)
                    {
                        DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t *)pMsgLocal);
                    }
                }
            }
        }
    }
#if (DATA_SRS_STATISTICS == TRUE)
    gDataStatistic.HostReadClusterCount += ((MsgRW_t *)pMsg)->ssdCnt;
    // D_PRINTF("[SRS]#D%d Cluster Count|%d\n",HalCpu_GetCoreId(), (uint32_t) gDataStatistic.HostReadClusterCount);
#endif
    return DMSG_CMD_WAIT_COMPLETE;
}


#if CO_SUPPORT_OCP_LATENCYMON
static tDMSG_CMD_STATUS DataMsg_LatencyMon(MsgLatencyMon2Data* pLatencyMonCmd)
{
    uint32_t    result;
    IpcDataOPCLatencyMon_MSG* IpcLatMonMsg;
    switch(pLatencyMonCmd->LatencyMonOption){
        case LATENCYMON_SETFEATURE_SET:
            DataLatencyMonitor.ActiveLatencyMinimumWindow                       = pLatencyMonCmd->ActiveLatencyMinimumWindow;
            DataLatencyMonitor.ActiveLatencyConfig                              = pLatencyMonCmd->ActiveLatencyConfig;
            DataLatencyMonitor.DebugLogTriggerEnable                            = pLatencyMonCmd->DebugLogTriggerEnable;
            DataLatencyMonitor.ActiveThresholdA                                 = pLatencyMonCmd->ActiveThresholdA;
            DataLatencyMonitor.ActiveThresholdB                                 = pLatencyMonCmd->ActiveThresholdB;
            DataLatencyMonitor.ActiveThresholdC                                 = pLatencyMonCmd->ActiveThresholdC;
            DataLatencyMonitor.ActiveThresholdD                                 = pLatencyMonCmd->ActiveThresholdD;
            DataLatencyMonitor.LatencyMonitorStatus.LatencyMonitorFeatureEnable = pLatencyMonCmd->LatencyMonitorFeatureEnable;
            MEM_CLR(&DataLatencyMonitorLog, 58); //58 byte is Active data size
            memset(DataLatencyMonitorLog.ActiveBucketStamp,U8_MAX,sizeof(uint64_t)*4);
            //Debug_Log(cLogCommon, cLogInfo, (" [debug] Process Data LatencyMon Ipcc Set Feature Set\n"));
            break;
        case LATENCYMON_SETFEATURE_CLEARDEBUGLOG:
            //Debug_Log(cLogCommon, cLogInfo, (" [debug] Process Data LatencyMon Ipcc Set Feature Clear Debug Log\n"));
            MEM_CLR(&(DataLatencyMonitorLog.DebugLogMeasuredLatency), 13); // 13 bytes is DebugLog
            DataLatencyMonitorLog.DebugLogLatencyStamp = U64_MAX;
            break;
        case LATENCYMON_SETFEATURE_SETANDCLEARDEBUGLOG:
            DataLatencyMonitor.ActiveLatencyMinimumWindow                       = pLatencyMonCmd->ActiveLatencyMinimumWindow;
            DataLatencyMonitor.ActiveLatencyConfig                              = pLatencyMonCmd->ActiveLatencyConfig;
            DataLatencyMonitor.DebugLogTriggerEnable                            = pLatencyMonCmd->DebugLogTriggerEnable;
            DataLatencyMonitor.ActiveThresholdA                                 = pLatencyMonCmd->ActiveThresholdA;
            DataLatencyMonitor.ActiveThresholdB                                 = pLatencyMonCmd->ActiveThresholdB;
            DataLatencyMonitor.ActiveThresholdC                                 = pLatencyMonCmd->ActiveThresholdC;
            DataLatencyMonitor.ActiveThresholdD                                 = pLatencyMonCmd->ActiveThresholdD;
            DataLatencyMonitor.LatencyMonitorStatus.LatencyMonitorFeatureEnable = pLatencyMonCmd->LatencyMonitorFeatureEnable;
            MEM_CLR(&DataLatencyMonitorLog, sizeof(DataOPCLatencyMon_LOG));
            memset(DataLatencyMonitorLog.ActiveBucketStamp,U8_MAX,sizeof(uint64_t)*4);
            DataLatencyMonitorLog.DebugLogLatencyStamp = U64_MAX;
            //Debug_Log(cLogCommon, cLogInfo, (" [debug] Process Data LatencyMon Ipcc Set Feature Set and Clear Debug Log\n"));
            break;
        case LATENCYMON_GETLOG:
            //Debug_Log(cLogCommon, cLogInfo, (" [debug] Process Data LatencyMon Ipcc Get Log\n"));;
            if(((IpcLatMonMsg = (IpcDataOPCLatencyMon_MSG*)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2AD_LATMONSQ], sizeof(IpcDataOPCLatencyMon_MSG))) != NULL))
            {
                MEM_COPY(&IpcLatMonMsg->DataLatMonLog,&DataLatencyMonitorLog,sizeof(DataOPCLatencyMon_LOG));
                IpcLatMonMsg->LatMonOption = pLatencyMonCmd->LatencyMonOption;
                HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2AD_LATMONSQ], sizeof(IpcDataOPCLatencyMon_MSG));
            }else
                return DMSG_CMD_POSTPONE;
            break;
        case LATENCYMON_TIMEOUT:
        case LATENCYMON_IDLEPOWERTIMEOUT:
            //Debug_Log(cLogCommon, cLogInfo, (" [debug] Process Data LatencyMon Ipcc Timeout\n"));;
            if(((IpcLatMonMsg = (IpcDataOPCLatencyMon_MSG*)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2AD_LATMONSQ], sizeof(IpcDataOPCLatencyMon_MSG))) != NULL))
            {
                MEM_COPY(&IpcLatMonMsg->DataLatMonLog,&DataLatencyMonitorLog,sizeof(DataOPCLatencyMon_LOG));
                MEM_CLR(&DataLatencyMonitorLog, sizeof(DataOPCLatencyMon_LOG));
                memset(DataLatencyMonitorLog.ActiveBucketStamp,U8_MAX,sizeof(uint64_t)*4);
                DataLatencyMonitorLog.DebugLogLatencyStamp = U64_MAX;
                IpcLatMonMsg->LatMonOption = pLatencyMonCmd->LatencyMonOption;
                HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2AD_LATMONSQ], sizeof(IpcDataOPCLatencyMon_MSG));
            }else
                return DMSG_CMD_POSTPONE;
            break;
    }
    return DMSG_CMD_COMPLETE;
}
#endif

#if TCG_ENABLE
///-----------------------------------------------------------------------------
/**
    Process TCG Read Command
    Type: 0: Admin, 1: Host

    Admin: Insert MCOD -> Get L2P -> [READ] -> (All Done)Send IPCC to Admin
    Host : Alloc RBuff -> Insert MCOD -> Get L2P -> [READ] -> (All Done)Issue Xfer
**/
//-----------------------------------------------------------------------------
static tDMSG_CMD_STATUS DataMsg_TcgReadLaa(MsgRW_t* pMsg)
{
    uint32_t laaS     = pMsg->xferEntry.laa;
    uint32_t laaCnt   = pMsg->xferEntry.totalNlb;
    uint32_t bitmap   = pMsg->xferEntry.TcgRead.bitmap;
    uint32_t Entry, fragId, finalLaa;

    if (laaCnt)
    {
        finalLaa = laaS + ((bitmap & 0x1) ? TCG_MBRDS_LAA_CNT : 0);
        switch (pMsg->step)
        {
            case TCG_START:
                {
                    //Debug_Log(cLogData, cLogInfo, ("[TCG] R T|%d Start\n", pMsg->rd.tcgType));
                    if (pMsg->rd.tcgType == TCG_TYPE_ADMIN) // TCG Admin Cmd
                    {
                        pMsg->step = TCG_MCOD_INSERT;
                    }
                    else // TCG Host Cmd
                    {
                        pMsg->step = TCG_ALLOC_RBUFF;
                    }
                    return DMSG_CMD_POSTPONE;
                }
                break;

            case TCG_ALLOC_RBUFF:
                {
                    Error_t errCode = cEcNoError;
                    errCode = Cache_Alloc_BufferBmp(pMsg);
                    if (errCode == cEcBufferFull) return DMSG_CMD_POSTPONE;
                    //Debug_Log(cLogData, cLogInfo, ("[TCG] R T|%d Rbuf|%d Alloc\n", pMsg->rd.tcgType, pMsg->bufIdx));
                    // pMsg->xferEntry.TcgRead.buffer = pMsg->bufIdx;
                    pMsg->step = TCG_MCOD_INSERT;
                    return DMSG_CMD_POSTPONE;
                }
                break;

            case TCG_MCOD_INSERT:
                {
                    if (pMsg->rd.mcodDone == FALSE) return DMSG_CMD_POSTPONE;
                    McodSqEntry_t* pEntry;
                    pEntry = HalMcod_RequestSqEntry(gMcodSqMgr);
                    if (NULL != pEntry)
                    {
                        pEntry->dw[0] = MCOD_INSERT_CHK_CMD_DW0(MCOD_INSERT_READ_DW0_TYPE, pMsg->rd.msgIdx);
                        pEntry->insertCmd.BLK_CNT  = 1;
                        pEntry->insertCmd.LAA_LOW  = finalLaa;
                        pEntry->insertCmd.LAA_HIGH = 0;
                        pEntry->insertCmd.NSID     = FTL_TCG_NSID;
                        HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t));
                        pMsg->step = TCG_MCOD_INSERT_W;
                        gDataInfo.mcodReqCnt++;
                        return DMSG_CMD_WAIT_COMPLETE;
                    }
                    else
                    {
                        return DMSG_CMD_POSTPONE;
                    }
                }
                break;

            case TCG_MCOD_INSERT_W:
                ASSERT(0);
                break;

            case TCG_GET_L2P:
                {
                    //TaaRead4K
                    fragId = pMsg->rd.fragIdS = FTL_TCG_FRAG + (finalLaa >> FTL_ENTRY_COUNT_BIT);
                    Debug_Log(cLogData, cLogDebug, ("[TCG] R laa|%X.%X left|%2d frag|%X Proc\n", laaS, finalLaa, pMsg->xferEntry.totalNlb, pMsg->rd.fragIdS));

                    Data_TaaRead4K_Tcg(pMsg, finalLaa, fragId, NULL);
                    /*
                    if (fragId == FTL_TCG_FRAG)
                    {
                        Data_TaaRead4K_Tcg(pMsg, finalLaa, fragId, NULL);
                    }
                    else if (fragId == FTL_UNMAP)
                    {
                        Error_t errorSt = cEcNoError;
                        pMsg->css = CACHE_R_TCG;
                        *(uint32_t*)&gTaaReadPba[DATA_TCG_RESV_IDX].Pba[0] = DWORD_MASK;
                        errorSt = MCOD_DELETE(pMsg->rd.msgIdx);
                        if (errorSt == cEcNoError)
                        {
                            gDataInfo.mcodReqCnt++;
                        }
                        else
                        {
                            Data_PushDelMcod(pMsg->rd.msgIdx);
                        }
                        DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t *)pMsg);
                    }*/
                    // else if (fragId == FTL_UNC)
                    // {
                    //     //Todo: UNC
                    //     // return DMSG_CMD_UNC;
                    // }
                }
                break;

            default:
                break;
        }
    }
    else // Finish , send ipcc to admin
    {
        if (pMsg->rd.tcgType == TCG_TYPE_ADMIN) // TCG Admin Cmd
        {
            IpcAdminStatusEntry_t* pEntry = NULL;
            if ((pEntry = (IpcAdminStatusEntry_t*)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[cDa1Ad_SqAdCmd], sizeof(IpcAdminStatusEntry_t))) != NULL)
            {
                Debug_Log(cLogData, cLogInfo, ("[TCG] R send ipcc to admin\n"));
                pEntry->opcode = cAdminOpTcgRdWrLaaDone;
                pEntry->status = (pMsg->error == cEcNoError) ? FALSE : TRUE;//0:pass, 1:fail
                HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[cDa1Ad_SqAdCmd], sizeof(IpcAdminStatusEntry_t));
                // smTcgRdWrLaaDone = TRUE;
                return DMSG_CMD_COMPLETE;
            }
            else
            {
                return DMSG_CMD_POSTPONE;
            }
        }
        else // issue Xfer
        {
            Debug_Log(cLogData, cLogDebug, ("[TCG] R CID|%3d Issue Xfer..\n", pMsg->xferEntry.hostCmdId));
            pMsg->flowCtrl = cXferFwll;
            DataMsg_PushTail(DMSG_POOL_WAIT_PRP_XFER, (MsgData_t*)pMsg);
        }
    }
    return DMSG_CMD_WAIT_COMPLETE;
}
#endif

static tDMSG_CMD_STATUS DataMsg_Verify(MsgData_t* pMsg)
{
    tDMSG_CMD_STATUS result = DataMsg_HostRead(pMsg);
    return result;
}

static tDMSG_CMD_STATUS DataMsg_FwCommit(MsgData_t* pMsg)
{
    tDMSG_CMD_STATUS result = DMSG_CMD_COMPLETE;
    Debug_Log(cLogFwImage, cLogInfo, ("[DATA] FwCommit M|%x\n", rPmu.socRomSafemodeSetting[0]));
    #if 1
    uint32_t cnt, pool, idx;

    // ----- Check Msg -----
    for (pool = DMSG_POOL_FREE; pool < DMSG_POOL_COUNT; pool++)
    {
        cnt = gDataMsgInfo.msgCnt[pool];
        if(cnt)
        {
            Debug_Log(cLogCommon, cLogInfo, ("[DATA] MSG P[%d] C[%d]\n", pool, cnt));
        }
    }
    // ----- Check FIO -----
    Debug_Log(cLogCommon, cLogInfo, ("-----------------------------------------\n"));
    if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < (FIO_MAX_REQ_NUM - 1))
    {
        result = DMSG_CMD_POSTPONE;
        return result;
    }

    #endif
    // HalCpu_WaitForFwUpdated(_CPU_FUNC_, &rPmu.socRomSafemodeSetting[0]);
    // uint32_t* otfStatus = (uint32_t*)&(FirmwareConfig_GetFirmwareConfigPtr(FALSE)->otfStatus);
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
    // #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
    HalIrqGic_Disable(cIrqTimer3);
    // #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
    #if (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
    HalIrqGic_Disable(cIrqTimer1Int0);
    #endif
#endif

    volatile uint32_t* otfStatus = &rPmu.socRomSafemodeSetting[0];
    HalIrqGic_DistributorControl(DISABLE);
    HalIrqGic_CpuInterfaceControl(DISABLE);
    HalCpu_WaitForFwUpdated(_CPU_FUNC_, otfStatus);
    return result;
}

static tDMSG_CMD_STATUS DataMsg_SmartAdd(MsgData_t* pMsg)
{
    MsgSmart2Admin* pEntry;
    MsgSmart_t* pSmartCmd      = (MsgSmart_t *)pMsg;
    if ((pEntry = (MsgSmart2Admin*)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2AD_IOSQ], sizeof(IpcAdminStatusEntry_t))) != NULL)
    {
        //send ipcc
        #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        SYSINFO->d.LogInfo.d.LogSmartAdd.InflightRD0Cmd = gRD0CmdCnt;
        Debug_Log(cLogCommon, cLogInfo, (" [SMART] Data0 SMART-ADD smart_option = %d\n", pSmartCmd->smart_option));
        pEntry->smart_Bitmap = CPU_FUNC_DATA0_MAIN;
        #else
        SYSINFO->d.LogInfo.d.LogSmartAdd.InflightRD1Cmd = gRD1CmdCnt;
        Debug_Log(cLogCommon, cLogInfo, (" [SMART] Data1 SMART-ADD smart_option = %d\n", pSmartCmd->smart_option));
        pEntry->smart_Bitmap = CPU_FUNC_DATA1_MAIN;
        #endif
        pEntry->opcode       = cAdminOpcSmart;
        pEntry->smart_option = pSmartCmd->smart_option;
        pEntry->RAE          = pSmartCmd->RAE;
        pEntry->pCallBack    = pSmartCmd->pCallBack;
        HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2AD_IOSQ], sizeof(IpcAdminStatusEntry_t));
        DataMsg_PushTail(DMSG_POOL_FREE, pMsg);
    }
    else
    {
        DataMsg_PushTail(DMSG_POOL_WAIT, pMsg);
    }

    return DMSG_CMD_COMPLETE;
}
///-----------------------------------------------------------------------------
/**
    Process Host Reset Command
**/
//-----------------------------------------------------------------------------
static tDMSG_CMD_STATUS DataMsg_HostReset(MsgDataReset_t* pMsg)
{
    Error_t  status = cEcNoError;
    uint32_t RstStep = 0;
    uint8_t  stepDone = TRUE;
    switch (pMsg->rstStep)
    {
        case cDataRstStepInit:
            #if (PLP_LOG_MUTE == FALSE)
            Debug_Log(cLogCommon, cLogInfo, ("[RST] F.Q|%d.%d Start\n", pMsg->fid, pMsg->qid));
            #endif
            pMsg->rstTime = HalTimer_ReadGlobalTimerTick();
            break;
        case cDataRstStepChkMsg:
            for (uint32_t pool = DMSG_POOL_WAIT; pool <= DMSG_POOL_WAIT_MCOD_PROC; pool++)
            {
                uint32_t count = gDataMsgInfo.msgCnt[pool];
                MsgRW_t *pTemp = (MsgRW_t *)gDataMsgInfo.head[pool];
                for (uint32_t idx = 0; idx < count; idx++)
                {
                    uint32_t cid = pTemp->xferEntry.hostCmdId;
                    if ((pTemp->xferEntry.opCode == cMcRead) && (pMsg->fid == GET_IO_FID_FROM_INDEX(cid)) && ((pMsg->qid == BYTE_MASK) || (pMsg->qid == GET_IO_SQID_FROM_INDEX(cid))))
                    {
                        stepDone = FALSE;
                        break;
                    }
                    pTemp = pTemp->next;
                }
            }

            if (stepDone)
            {
                pMsg->rstTime = HalTimer_ReadGlobalTimerTick();
            }
            break;
        case cDataRstStepChkXfer:
            for (uint32_t xferCid = 0; xferCid < NUMBER_OF_HW_IO_CMD; xferCid++)
            {
                if ((gDataXfer2Msg[xferCid] != 0) &&
                    (pMsg->fid == GET_IO_FID_FROM_INDEX(xferCid)) && ((pMsg->qid == BYTE_MASK) || (pMsg->qid == GET_IO_SQID_FROM_INDEX(xferCid))))
                {
                    if (HalTimer_GetElapsedTimeMsec(pMsg->rstTime) > 10000)
                    {
                        ASSERT(0);
                    }
                    else
                    {
                        stepDone = FALSE;
                        break;
                    }
                }
            }
            if (stepDone)
            {
                pMsg->rstTime = HalTimer_ReadGlobalTimerTick();
            }
            break;
        case cDataRstStepCount:
            stepDone = FALSE;
            break;
        default:
            break;
    }
    if (stepDone)
    {
        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogCommon, cLogInfo, ("[RST] F.Q|%d.%d Step|%d..\n", pMsg->fid, pMsg->qid, pMsg->rstStep));
        #endif
        pMsg->rstStep++;
    }

    if (pMsg->rstStep >= cDataRstStepCount)
    {
        // Send back to Protocol core
        status = Data_SendIpccReq(DATA_IPCC_SQMGR[DATA2HP_RSTSQ], (MsgReset2Hp_t*)pMsg, sizeof(MsgReset2Hp_t));
        if(status != cEcNoError) return DMSG_CMD_POSTPONE;

        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogCommon, cLogInfo, ("[DRST] F.W|%d.%d L2p.Done.Frag|%d.%d.%d\n",
            gDataMsgInfo.msgCnt[DMSG_POOL_FREE],
            gDataMsgInfo.msgCnt[DMSG_POOL_WAIT],
            gDataMsgInfo.msgCnt[DMSG_POOL_UPDATE_L2P],
            gDataMsgInfo.msgCnt[DMSG_POOL_L2P_DONE],
            gDataMsgInfo.msgCnt[DMSG_POOL_UPDATE_FRAG]));
        Debug_Log(cLogCommon, cLogInfo, ("[RST] F.Q|%d.%d Done..\n", pMsg->fid, pMsg->qid));
        #endif
        return DMSG_CMD_COMPLETE;
    }

    return DMSG_CMD_POSTPONE;
}

//-----------------------------------------------------------------------------
/**
    Data_StartIoCmdDataXfer

    @param[in] XferRequest_t* pRequest,
               HalFwQueueMgr_t *pQueueInfo

    @return none
**/
//-----------------------------------------------------------------------------

ATTR_ALWAYS_INLINE Error_t Data_StartIoCmdDataXfer(const XferRequest_t* pRequest, HalFwQueueMgr_t *pQueueInfo)
{
    if (pRequest == NULL)
    {
        return cEcIllegalRequest;
    }

    Error_t ret = cEcNoError;

    if (pRequest->attr.b.flowCtrl == cXferFwll)
    {
        // if (pRequest->attr.b.multiChunk)
        // {
        //     //Already set DW0 Bit(12) RM
        //     //HalNvme_ProgramHwIoSramByFifo(pRequest->attr.b.cmdId, 0, HW_IO_DW0_RM_POSITION, HW_IO_DW0_RM_POSITION);
        //     ret = HalNvme_UpdateHwIoSramForMultiChunk(pRequest);
        // }

        ret = HalNvme_TransferIoCmdDataByFwia(pRequest, pQueueInfo);

        HalNvme_BsrmSetRdrbm0(pRequest->attr.b.cmdId);
    }
    else
    {
        // if (pRequest->attr.b.multiChunk)
        // {
        //     //Already set DW0 Bit(12) RM
        //     //HalNvme_ProgramHwIoSramByFifo(pRequest->attr.b.cmdId, 0, 0, HW_IO_DW0_RM_POSITION);
        //     ret = HalNvme_UpdateHwIoSramForMultiChunk(pRequest);
        // }

        ret = HalNvme_TransferHwllReadDataByFwia(pRequest, pQueueInfo);
    }

    if (ret != cEcNoError)
    {
        return ret;
    }

    return cEcNoError;
}
//-----------------------------------------------------------------------------
/**
    Data_TransferOne

    @param[in] MsgRW_t* pCtx,
               HalFwQueueMgr_t *pQueueInfo,
               MultiChunkRequest_t* pMultiChunkRequest

    @return none
**/
//-----------------------------------------------------------------------------

ATTR_ALWAYS_INLINE Error_t Data_TransferOne(MsgRW_t* pCtx, HalFwQueueMgr_t *pQueueInfo, MultiChunkRequest_t* pMultiChunkRequest)
{
    Error_t error;
    XferRequest_t xferRequest = {0};
    // uint8_t ratio_shift = LOG2(_deviceDataFormatList[pCtx->xferEntry.dataFormat].auRatio);
    MEM_CLR((void*)&xferRequest, sizeof(XferRequest_t));

    xferRequest.attr.b.cmdId     = pCtx->xferEntry.hostCmdId;
    xferRequest.attr.b.direction = cXferD2h;
    xferRequest.attr.b.flowCtrl  = pCtx->flowCtrl;
    //xferRequest.attr.b.cmdType   = pCtx->cmdType;
    //xferRequest.attr.b.zeroize   = 0;//pCtx->zeroCmd;

    //TODO:  need consider
    xferRequest.bufDesc.ssdIndex       = (uint16_t)pCtx->ssdIndex;
    //xferRequest.bufDesc.ssdBlockOffset = 0;

    // if (pMultiChunkRequest != NULL)
    // {
    //     NvmeNamespaceBaseLba_t baseLba = { .all = 0 };
    //     baseLba.b.lba         = pCtx->xferEntry.laa << ratio_shift;
    //     baseLba.b.nsId1       = pCtx->xferEntry.nsId+1;
    //     xferRequest.attr.b.multiChunk = pMultiChunkRequest->multiChunk;
    //     xferRequest.xferCount         = pCtx->xferEntry.nb << ratio_shift;

    //     if (ratio_shift != 0)
    //     {
    //         if ((pMultiChunkRequest->chunkMode == cFirstChunk) && (pCtx->xferEntry.ioRd.sLaaofst))
    //         {
    //             baseLba.b.lba         += (pCtx->xferEntry.ioRd.sLaaofst);
    //             xferRequest.xferCount -= (pCtx->xferEntry.ioRd.sLaaofst);
    //         }
    //         else if ((pMultiChunkRequest->chunkMode == cLastChunk) && (pCtx->xferEntry.ioRd.eLaaofst))
    //         {
    //             xferRequest.xferCount -= (pCtx->xferEntry.ioRd.eLaaofst);
    //         }
    //     }
    //     xferRequest.bufDesc.multiChunkDesc.startLba         = baseLba.all;
    //     pCtx->xferEntry.ioRd.lbaNb -= xferRequest.xferCount;
    //     xferRequest.bufDesc.multiChunkDesc.remainBlockCount = pCtx->xferEntry.ioRd.lbaNb;
    //     xferRequest.bufDesc.multiChunkDesc.nlbCurrentChunk  = xferRequest.xferCount;
    //     xferRequest.bufDesc.multiChunkDesc.chunkMode        = pMultiChunkRequest->chunkMode;
    //     xferRequest.bufDesc.multiChunkDesc.expectedIlbrt    = pCtx->xferEntry.initialLbaRefTag;
    //     //xferRequest.bufDesc.multiChunkDesc.metadataPointer  = MAKE_U64(pCtx->metaPtrH, pCtx->metaPtrL);
    //     xferRequest.bufDesc.multiChunkDesc.metaPtrAdjust    = ONE_CHUNK_READ_UNIT * DeviceDataFormat_GetLbaMetaDataSize(pCtx->xferEntry.dataFormat);
    // }

    Debug_Log(cLogHost, cLogDebug, ("%s cmd=%d xferCount=%X ssdIndex=%X cmdType=%d\n", __FUNCTION__, pCtx->xferEntry.hostCmdId, xferRequest.xferCount, xferRequest.bufDesc.ssdIndex, xferRequest.attr.b.cmdType));

    error = Data_StartIoCmdDataXfer(&xferRequest, pQueueInfo);

    if (error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogError, ("Activate IO Cmd Fail cmd=%4X, ErrCode = %X\n", pCtx->xferEntry.hostCmdId, error));
    }

    return error;
}
//-----------------------------------------------------------------------------
/**
    Data_IssueHostXferReq

    @param[in] MsgRW_t* pHcmdQ

    @return none
**/
//-----------------------------------------------------------------------------

ATTR_ALWAYS_INLINE void Data_IssueHostXferReq(MsgRW_t* pHcmdQ)
{
    uint16_t cmdid = pHcmdQ->xferEntry.hostCmdId;
    // if (gDataXfer2Msg[cmdid] != 0)
    // {
    //     Debug_Log(cLogData, cLogDebug, ("[DATA] Issue CID|%3d ssd|%2d XXXXXXXX\n", cmdid, pHcmdQ->ssdCnt));
    //     ASSERT(0);
    // }
    rNvmeHwIoCmd[cmdid].dw0.b.RM = cXferFwll;
#if (METADATA_FUNC_SUPPORT == TRUE)
    if (pHcmdQ->rd.zc == TRUE)
    {
    #if (FRC_ENABLE == TRUE)
        Frc_Decrease(pHcmdQ->frcpool);
    #endif
        rNvmeHwIoCmd[cmdid].dw0.b.ZC = TRUE;
    #if (METADATA_DEBUG == TRUE)
        D_PRINTF("[R] ZC CID|%3d issue Xfer   ZC|%d MS|%d\n", cmdid, rNvmeHwIoCmd[cmdid].dw0.b.ZC, rNvmeHwIoCmd[cmdid].dw0.b.MS);
    #endif
    }
    else
    {
        rNvmeHwIoCmd[cmdid].dw0.b.ZC = FALSE;
    }
#endif

    Data_TransferOne(pHcmdQ, DATA_FWIA_SQID[cNvmeFwiaFwllSq], NULL);
    gDataXfer2Msg[cmdid] = (uint32_t)pHcmdQ;
    pHcmdQ->rd.xferDone = FALSE;
    gDataInfo.dataXferCnt++;
}

ATTR_ALWAYS_INLINE uint16_t Data_GetTransferDoneIoCommand(HalFwQueueMgr_t *pQueueInfo)
{
    /// Get a pending admin command id which is transferred.
    uint16_t index = INVALID_NVME_CID;

    if (pQueueInfo == NULL)
    {
        if (!HalNvme_CsrmIsDtdFifoEmpty())
        {
            index = (uint16_t)HalNvme_CsrmPopCmdIndexFromDtdFifo();
        }
    }
    else
    {
        NvmeFwiaCqCcDtdEntry_t* pEntry = (NvmeFwiaCqCcDtdEntry_t*)HalNvme_FwiaPopCqEntry(pQueueInfo);

        if (pEntry != NULL)
        {
            index = (uint16_t)(pEntry->cmdIdx);
            HalNvme_FwiaUpdateCqReadPointer(pQueueInfo, 1);
        }
    }

    return index;
}

ATTR_ALWAYS_INLINE void Data_TransferDone(void)
{
    for (uint32_t qid = 0; qid < 2; qid++)
    {
        HalFwAvailBufAddr_t fwiaBufferInfo = {0};
        uint32_t xferCnt = gDataInfo.dataXferCnt;
        uint32_t cmdDwSize, cnt = 0;
        cmdDwSize = HalNvme_FwiaPopCqEntries(DATA_FWIA_CQID[qid], &fwiaBufferInfo, xferCnt * DTD_CMD_SIZE);

        if (cmdDwSize)
        {
            NvmeFwiaCqCcDtdEntry_t *pCmdInfo = (NvmeFwiaCqCcDtdEntry_t *)fwiaBufferInfo.pBufAddr0;
            uint32_t loop, cmdCnt;

            loop = cmdCnt = cmdDwSize / DTD_CMD_SIZE;
            while (loop--)
            {

                uint32_t ioCommandIndex = pCmdInfo->cmdIdx;
                MsgRW_t* pXferMsg = (MsgRW_t *)gDataXfer2Msg[ioCommandIndex];
                gDataXfer2Msg[ioCommandIndex] = 0;

                if(pXferMsg == NULL)
                {
                    Debug_Log(cLogData, cLogDebug, ("[DATA] XfDone CID|%3d ssd|%2d XXXX\n", ioCommandIndex, pXferMsg->ssdCnt));
                    Debug_Log(cLogData, cLogDebug, ("ioCommandIndex|%x data|%x\n", ioCommandIndex, gDataXfer2Msg[ioCommandIndex]));
                    ASSERT(0);
                }

                if (pXferMsg->ssdCnt == 1)
                {
                    Cache_XferDone_ReadFWLL_4K(pXferMsg);
                }
                else
                {
                    Cache_XferDone_ReadFWLL(pXferMsg);
                }
            #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
                ReadLatencyMonitor(pXferMsg->rd.msgIdx);
            #endif
                HALLNVME_FWIA_NEXT_ENTRY(fwiaBufferInfo, NvmeFwiaCqCcDtdEntry_t, pCmdInfo, DTD_CMD_SIZE);
            }
            gDataInfo.dataXferCnt -= cmdCnt;

            HalNvme_FwiaUpdateCqReadPointer(DATA_FWIA_CQID[qid], cmdCnt);
        }
    }
}

///-----------------------------------------------------------------------------
/**
    Process Host Read Command
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE tDMSG_CMD_STATUS Data_Resource_Avaliable(MsgRW_t* pMsgLocal)
{
    uint32_t ssdCnt = pMsgLocal->ssdCnt;
    if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < (ssdCnt + gDataInfo.raidReqCnt))
    {
        return DMSG_CMD_POSTPONE;
    }

    Error_t  errCode  = cEcNoError;
    uint32_t css = pMsgLocal->css; // ,  totalNlb = pMsgLocal->xferEntry.totalNlb;

    switch (css)
    {
        case CACHE_R_HWLL:
            {
            #if (WORKAROUND_PRP_STARVATION_SSDD_20844 == TRUE)
                if (ssdCnt > 2)
                {
                    if (IsPrpCountNotEnough(ssdCnt) == TRUE)
                    {
                        return DMSG_CMD_POSTPONE;
                    }
                    gAvailablePrpEntries -= ssdCnt;
                }
            #endif

                pMsgLocal->flowCtrl = cXferHwll;
                gCbfCacheAlloc[css]((MsgData_t*)pMsgLocal);
            }
            break;

        case CACHE_R_HWLL_4K:
            {
                Cache_Alloc_ReadHWLL_4K((MsgData_t*)pMsgLocal);
            }
            break;

        case CACHE_R_HWLL_ZL:
            {
                #if (WORKAROUND_SSDD_23326 == TRUE)
                if ((((smCmdLimit[0]) || (smCmdLimit[1]))) && (pMsgLocal->xferEntry.ioRd.unaligned == TRUE))
                {
                    return DMSG_CMD_POSTPONE;
                }
                #endif

            #if (WORKAROUND_PRP_STARVATION_SSDD_20844 == TRUE)
                if (ssdCnt > 2)
                {
                    if (IsPrpCountNotEnough(ssdCnt) == TRUE)
                    {
                        return DMSG_CMD_POSTPONE;
                    }
                    gAvailablePrpEntries -= ssdCnt;
                }
            #endif
                #if (WORKAROUND_SSDD_23326 == TRUE)
                if (pMsgLocal->xferEntry.ioRd.unaligned == TRUE)
                    smCmdLimit[pMsgLocal->xferEntry.hostCmdId % 2] = TRUE;
                #endif
                pMsgLocal->flowCtrl = cXferHwll;
                gCbfCacheAlloc[css]((MsgData_t*)pMsgLocal);
            }
            break;
        #if TCG_ENABLE
        case CACHE_R_TCG:
            {
                Cache_Alloc_ReadTCG((MsgData_t*)pMsgLocal);
            }
            break;
        #endif
        default://FWLL, ZC
            {
                #if (WORKAROUND_SSDD_23326 == TRUE)
                if (((smCmdLimit[0]) || (smCmdLimit[1])) && (pMsgLocal->xferEntry.ioRd.unaligned == TRUE))
                {
                    return DMSG_CMD_POSTPONE;
                }
                #endif

                #if (WORKAROUND_PRP_STARVATION_SSDD_20844 == TRUE)
                if ((ssdCnt > 2) && (pMsgLocal->css != CACHE_V_PARTIAL_HIT))
                {
                    if (IsPrpCountNotEnough(ssdCnt) == TRUE)
                    {
                        return DMSG_CMD_POSTPONE;
                    }
                    // gAvailablePrpEntries -= ssdCnt;
                }
                #endif

                Error_t errCode = cEcNoError;
                errCode = Cache_Alloc_BufferBmp(pMsgLocal);
                if (errCode == cEcBufferFull) return DMSG_CMD_POSTPONE;

                #if (WORKAROUND_SSDD_23326 == TRUE)
                if (pMsgLocal->xferEntry.ioRd.unaligned == TRUE)
                    smCmdLimit[pMsgLocal->xferEntry.hostCmdId % 2] = TRUE;
                #endif

                #if (WORKAROUND_PRP_STARVATION_SSDD_20844 == TRUE)
                if ((ssdCnt > 2) && (pMsgLocal->css != CACHE_V_PARTIAL_HIT))
                {
                    gAvailablePrpEntries -= ssdCnt;
                }
                #endif

                pMsgLocal->flowCtrl = cXferFwll;
                gCbfCacheAlloc[css]((MsgData_t*)pMsgLocal);
            }
            break;
    }

    return DMSG_CMD_COMPLETE;
}

//-----------------------------------------------------------------------------
/**
    @brief Data1 Core Send IPCC Msg Function

    @param[in]  localQID                Ipc User queue ID
    @param[in]  pMsg                    pointer to the entry structure
    @param[in]  size                    entry size in Byte

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t Data_SendIpccReq(HalFwQueueMgr64B_t* pQueueMgr, void* pMsg, uint32_t size)
{
    void* pEntry = NULL;

    pEntry = (Msg_t*)HALIPCC_REQ_PQ_ENTRY(pQueueMgr, size);

    if (pEntry != NULL)
    {
        //D_PRINTF("pEntry|%x pMsg|%x\n", pEntry, pMsg);
        MEM_COPY(pEntry, pMsg, size);
        HALIPCC_UPDT_PQ_WR_PTR(pQueueMgr, size);
        return cEcNoError;
    }
    else
    {
        //ASSERT(0);
        return cEcOutOfResources;
    }
}

void Data_ProcUNC(MsgRW_t* pMsgLocal)
{
    Error_t errorSt = cEcNoError;
    //D_PRINTF("TTTTTTTTTT CID|%3d set error 11111\n", pMsgLocal->xferEntry.hostCmdId);
    //TODO : Need notify host protocol core for verify cmd error
    pMsgLocal->error = cEcMediaReadUnrecoverableError;
    //Tracelog
#if (DATA_TRACELOG_ENABLE)
    TraceLogDataUNCErr_t   TraceLogDataUNCErr = {0};
    TraceLogDataUNCErr.CMDID   =   pMsgLocal->xferEntry.hostCmdId;
    TraceLogDataUNCErr.Len     =   pMsgLocal->ssdCnt;
    TraceLogDataUNCErr.nsId    =   pMsgLocal->xferEntry.nsId;
    TraceLogDataUNCErr.LAA     =   pMsgLocal->xferEntry.laa;

    TRACELOG_RECORD_ERROR(cTrDataUncCase, &TraceLogDataUNCErr, sizeof(TraceLogDataUNCErr_t));
#endif
    if ((pMsgLocal->rd.divCnt == 0) || (pMsgLocal->ssdCnt == 1))//check (already send Taa sq)
    {
    #if (FRC_ENABLE == TRUE)
        Frc_Decrease(pMsgLocal->frcpool);
    #endif
    #if (DATA_SRS_STATISTICS == TRUE)
        gDataStatistic.num_Bad++;
    #endif

        errorSt = MCOD_DELETE(pMsgLocal->rd.msgIdx);
        if (errorSt == cEcNoError)
        {
            gDataInfo.mcodReqCnt++;
        }
        else
        {
            Data_PushDelMcod(pMsgLocal->rd.msgIdx);
        }
        DataMsg_PushTail(DMSG_POOL_WAIT_IPCC_HP, (MsgData_t*)pMsgLocal);
    }
}

//-----------------------------------------------------------------------------
/**
    Process Host Command Msg
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Data_ProcWaitMsg(void)
{
    MsgData_t* pHcmdQ = NULL;
    tDMSG_CMD_STATUS reqResult;

    pHcmdQ = DataMsg_PopHead(DMSG_POOL_WAIT);
    ASSERT(pHcmdQ != NULL);

    reqResult = gDataProcHostMsgTable[((MsgRW_t*)pHcmdQ)->xferEntry.opCode].fptr(pHcmdQ);

    switch (reqResult)
    {
        case DMSG_CMD_COMPLETE:
            DataMsg_PushTail(DMSG_POOL_FREE, pHcmdQ);
            break;
        case DMSG_CMD_POSTPONE:
            DataMsg_PushTail(DMSG_POOL_WAIT, pHcmdQ);
            break;
        case DMSG_CMD_HALT:
            DataMsg_PushHead(DMSG_POOL_WAIT, pHcmdQ);
            break;
        case DMSG_CMD_UNC:
            Data_ProcUNC((MsgRW_t*)pHcmdQ);
            break;
        case DMSG_CMD_WAIT_COMPLETE:
            // do nothing
            break;
        default:
            Debug_Log(cLogData, cLogWarning,("Err result|%d\n", reqResult));
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    Data_Proc_MCOD

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Data_ProcMcodReq(void)
{
    uint32_t cnt = gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_MCOD_PROC];
    uint32_t mcodReqCnt = 0;
    if (cnt)
    {
        HalFwAvailBufAddr_t mcodDataInfo = {0};
        uint32_t reqSize = HalMcod_RequestSqEntries(gMcodSqMgr, cnt * sizeof(McodSqEntry_t), &mcodDataInfo, TRUE);
        if (reqSize)
        {
            uint32_t totalCnt, loopCnt;
            totalCnt = loopCnt = reqSize / sizeof(McodSqEntry_t);
            McodSqEntry_t *pEntry = (McodSqEntry_t*)mcodDataInfo.pBufAddr0;
            while (loopCnt--)
            {
                MsgRW_t *pMsg = (MsgRW_t *)DataMsg_PopHead(DMSG_POOL_WAIT_MCOD_PROC);
                uint32_t msgIndex = pMsg->rd.msgIdx;

                switch (pMsg->xferEntry.ioRd.mcodMode)
                {
                case cMcodCmdDelete:
                {
                    UPDATE_MCOD_DELETE_CMD_DW0_NEW(pEntry->dw[0], msgIndex, gMcodCmdMap[msgIndex])

                    if (((MsgRW_t *)pMsg)->mcodReInsert == 0)
                    {
                        if (gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_RES_AVA])
                        {
                            DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t *)pMsg);
                        }
                        else
                        {
                            tDMSG_CMD_STATUS reqResult;
                            reqResult = Data_Resource_Avaliable((MsgRW_t *)pMsg);
                            if (reqResult != DMSG_CMD_COMPLETE)
                            {
                                DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t *)pMsg);
                            }
                        }
                    }
                }
                    break;
                
                case cMcodCmdInsert:
                {
                    pEntry->dw[0] = MCOD_INSERT_CHK_CMD_DW0(MCOD_INSERT_READ_DW0_TYPE, (msgIndex));
                    pEntry->insertCmd.BLK_CNT = pMsg->xferEntry.totalNlb;
                    pEntry->insertCmd.LAA_LOW = pMsg->xferEntry.laa;
                    pEntry->insertCmd.LAA_HIGH = 0;
                    pEntry->insertCmd.NSID = pMsg->xferEntry.nsId;
                }
                    break;
                #if (TRIM_UNALIGN_ENABLE == TRUE)
                case cMcodCmdTrimInsert:
                {
                    pEntry->dw[0] = MCOD_INSERT_CHK_CMD_DW0(MCOD_INSERT_TRIM_DW0_TYPE, (msgIndex));
                    pEntry->insertCmd.BLK_CNT = 1;
                    pEntry->insertCmd.LAA_LOW = pMsg->xferEntry.laa;
                    pEntry->insertCmd.LAA_HIGH = 0;
                    pEntry->insertCmd.NSID = pMsg->xferEntry.nsId;
                    gTrimMcodCount++;
                }
                    break;
                #endif
                default:
                    break;
                }
                HALLIPCC_NEXT_ENTRY(mcodDataInfo, McodSqEntry_t, pEntry);
            }
            HalMcod_UpdateSqWrPtr(gMcodSqMgr, reqSize);
            gDataInfo.mcodReqCnt += totalCnt;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Data_ProcNMReq - Process Normal Msg

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Data_ProcNMReq(void)
{
    uint16_t cnt;
    cnt = gDataMsgInfo.msgCnt[DMSG_POOL_WAIT];
    while (cnt--)
    {
        Data_ProcWaitMsg();
    }

    cnt = gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_RES_AVA];
    while (cnt--)
    {
        tDMSG_CMD_STATUS reqResult;
        MsgRW_t* pMsg = (MsgRW_t*)gDataMsgInfo.head[DMSG_POOL_WAIT_RES_AVA];

        reqResult = Data_Resource_Avaliable(pMsg);
        if (reqResult == DMSG_CMD_COMPLETE)
        {
            pMsg   = (MsgRW_t*)DataMsg_PopHead(DMSG_POOL_WAIT_RES_AVA);
        }
        else
        {
            break;
        }
    }

    cnt = gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_PRP_XFER];
    while (cnt--)
    {
        MsgRW_t* pMsgLocal = (MsgRW_t*)gDataMsgInfo.head[DMSG_POOL_WAIT_PRP_XFER];
        if (gDataXfer2Msg[pMsgLocal->xferEntry.hostCmdId] == 0)
        {
            pMsgLocal = (MsgRW_t*) DataMsg_PopHead(DMSG_POOL_WAIT_PRP_XFER);
            Data_IssueHostXferReq(pMsgLocal);
        }
        else
        {
            break;
        }
    }

    uint32_t mcodReqCnt = 0;
    cnt = gDelMcodcnt;
    while (cnt--)
    {
        Error_t error;
        error = MCOD_DELETE(gDelMcod[gDelMcodHead]);
        if (error == cEcNoError)
        {
            mcodReqCnt++;
            if(++gDelMcodHead >= MAX_DATA_MSG_COUNT)
            {
                gDelMcodHead = 0;
            }
        }
        else
        {
            break;
        }
    }
    if (mcodReqCnt)
    {
        gDataInfo.mcodReqCnt += mcodReqCnt;
        gDelMcodcnt -= mcodReqCnt;
        if (gDelMcodcnt == 0)
        {
            BIT_CLR(gDataMsgInfo.nmPerfBmp, BIT(DELMCOD_BMP_CNT));
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Data_Proc_MiscReq

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Data_ProcMiscReq(void)
{
    uint16_t cnt;
    cnt = gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_IPCC_HP];
    while (cnt)
    {
        MsgData_t* pMsgLocal = (MsgData_t*) gDataMsgInfo.head[DMSG_POOL_WAIT_IPCC_HP];
        Error_t errCode   = Data_SendIpccReq(DATA_IPCC_SQMGR[DATA2HP_IOSQ], (MsgRW_t*)pMsgLocal, sizeof(IPCCDa2Hp_t));
        if (errCode == cEcNoError)
        {
            pMsgLocal = (MsgData_t*) DataMsg_PopHead(DMSG_POOL_WAIT_IPCC_HP);
            DataMsg_PushTail(DMSG_POOL_FREE, pMsgLocal);
        }
        if (gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_IPCC_HP] == 0)
        {
            BIT_CLR(gDataMsgInfo.miscReqBmp, BIT(DMSG_POOL_WAIT_IPCC_HP));
        }
        cnt--;
    }
#if (TRIM_UNALIGN_ENABLE == TRUE)
    cnt = gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_IPCC_BUF];
    while (cnt)
    {
        uint32_t* pEntry;
        if ((pEntry = (uint32_t*)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2BUFF_IOSQ], sizeof(uint32_t))) != NULL)
        {
            MsgData_t* pMsgLocal = (MsgData_t*) DataMsg_PopHead(DMSG_POOL_WAIT_IPCC_BUF);
            *pEntry = 0;
            *pEntry = (uint32_t)((cBufferOpTrimMcod) | (((MsgRW_t*)pMsgLocal)->xferEntry.ioRd.mcodMode << 8) | (((MsgRW_t*)pMsgLocal)->xferEntry.hostCmdId << 10));
            HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2BUFF_IOSQ], sizeof(uint32_t));
            Debug_Log(cLogTrim, cLogDebug, ("[TRIM_D] UA M.T|%3d Send to Buff LAA|%X Dmsgidx|%3d\n", ((MsgRW_t*)pMsgLocal)->xferEntry.hostCmdId, ((MsgRW_t*)pMsgLocal)->xferEntry.laa, ((MsgRW_t *)pMsgLocal)->rd.msgIdx));
            if (((MsgRW_t*)pMsgLocal)->xferEntry.ioRd.mcodMode == cMcodCmdTrimInsert)
            {
                DataMsg_PushTail(DMSG_POOL_WAIT_TRIM_DONE, (MsgData_t*)pMsgLocal);        
            }
            else
            {
                ASSERT(0);
            }
        }
        if (gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_IPCC_BUF] == 0)
        {
            BIT_CLR(gDataMsgInfo.miscReqBmp, BIT(DMSG_POOL_WAIT_IPCC_BUF));
        }
        cnt--;
    }
#endif

#if (FRC_ENABLE == TRUE)
    uint16_t count = 64;
    cnt = gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_BLK_REL];
    while ((cnt) && (count--))
    {
        tDMSG_CMD_STATUS cmdSt;
        cmdSt = Data_ProcRelBlk();
        if (cmdSt != DMSG_CMD_COMPLETE) break;
        if (gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_BLK_REL] == 0)
        {
            BIT_CLR(gDataMsgInfo.miscReqBmp, BIT(DMSG_POOL_WAIT_BLK_REL));
        }
        cnt--;
    }
#endif

    if (gDBadBlkcnt)
    {
        IpcSetBadBlock_t *pEntry = NULL;

        if ((pEntry = (IpcSetBadBlock_t*)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2BUFF_IOSQ], sizeof(IpcSetBadBlock_t))) != NULL)
        {
            pEntry->dw = Data_PopBadBlk();
            HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2BUFF_IOSQ], sizeof(IpcSetBadBlock_t));
        }

        if (gDBadBlkcnt == 0)
        {
            BIT_CLR(gDataMsgInfo.miscReqBmp, BIT(BADBLK_BMP_CNT));
        }
    }

    if (gDUNCcnt)
    {
        if (gDataInfo.taaReqCnt < TAA_SUBMISSION_QUEUE_ENTRY_CNT)
        {
            Data_TaaSetUNC();
            if (gDUNCcnt == 0)
            {
                BIT_CLR(gDataMsgInfo.miscReqBmp, BIT(DUNC_BMP_CNT));
            }
        }
    }

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_RAID_RECOVERY]) && (gDataInfo.raidReqCnt))
    {
        FioReq_t* pReq = gFioReqInfo->head[FIO_REQ_POOL_WAIT_RAID_RECOVERY];
        if ((pReq->sq.raidGroup != RAID_GROUP_MASK) || ((pReq->sq.raidGroup == RAID_GROUP_MASK) && (gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE])))
        {
            if (Cache_Raid_Recovery(pReq, (MsgRW_t*)pReq->pMsgHost))
            {
                pReq = FIO_PopReqHead(FIO_REQ_POOL_WAIT_RAID_RECOVERY);
                FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
                if (gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_RAID_RECOVERY] == 0)
                {
                    BIT_CLR(gDataMsgInfo.miscReqBmp, BIT(RAIDRECOVERY_BMP_CNT));
                }
            }
        }
    }
#endif

#if (WORKLOADLOG_ENABLE == TRUE)
    if (gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_WORKLOADLOG])
    {
        MsgData_t* pMsgLocal = DataMsg_PopHead(DMSG_POOL_WAIT_WORKLOADLOG);
        DataMsg_WorkLoadLog(pMsgLocal);

        if (gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_WORKLOADLOG] == 0)
        {
            BIT_CLR(gDataMsgInfo.miscReqBmp, BIT(DMSG_POOL_WAIT_WORKLOADLOG));
        }
    }
#endif

}

//-----------------------------------------------------------------------------
/**
    Data_ProcMediaReq

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Data_ProcMediaReq(uint32_t poolIdx, FioReq_t* pReq)
{
    uint32_t    mediaSqReq = DATA2BE_SQ_BASE + poolIdx;
    void*       pEntry     = NULL;
    uint8_t     waitPool   = poolIdx + FIO_REQ_POOL_WAIT_BE0_IPC;

    if ((pEntry = HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[mediaSqReq], sizeof(MsgReqSq_t))) != NULL)
    {
        if (gFioReqInfo->reqCnt[waitPool])
        {
            FIO_PushReq(waitPool, pReq);
            pReq = FIO_PopReqHead(waitPool);
        }
        gDataInfo.reqBeCnt[poolIdx]++;  // temp monitor BE request count.

        MEM_COPY((void*)pEntry, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));
        HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[mediaSqReq], sizeof(MsgReqSq_t));
    }
    else
    {
        FIO_PushReq(waitPool, pReq);
    }
}

//-----------------------------------------------------------------------------
/**
    Data Media Done Handler
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Data_ProcMediaDone(void)
{
    FioReq_t*   pReq;

    for (uint16_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        uint32_t pool = FIO_REQ_POOL_WAIT_BE0_IPC + idx;

        if (gDataInfo.reqBeCnt[idx])
        {
            HalFwAvailBufAddr_t ipcDataInfo = {0};
            uint32_t cmdCnt = 0;
            uint32_t mediaCqReq = BE2DATA_CQ_BASE + idx;
            uint32_t fetchCnt, loopCount, ipcByteCnt;
            ipcByteCnt = HalIpcc_PopConsumerQueueEntries(DATA_IPCC_CQMGR[mediaCqReq], &ipcDataInfo, sizeof(MsgReqCq_t), sizeof(MsgReqCq_t) * MAX_CMD_COUNT_ONE_SHOT);
            if (ipcByteCnt)
            {
                MsgReqCq_t *pMsg = (MsgReqCq_t *)ipcDataInfo.pBufAddr0;

                fetchCnt = loopCount = (ipcByteCnt / sizeof(MsgReqCq_t));

                while (loopCount--)
                {
                    pReq = &gFioReqBuf[pMsg->reqHdr.rid];
                #if (TEST_R_FAIL_INSERT_UNC)
                if (pReq->sq.css == CACHE_R_RAID_XOR)
                {
                    uint32_t raididx   = GET_RAID_IDX(pReq->sq.raidGroup);

                    if (gUNCTFlag)
                    {
                        pMsg->reqHdr.status = 1;
                        gUNCTFlag = FALSE;
                    }
                }
                #endif
                #if (RAID_RECOV_DEGUG_TEST == TRUE)
                #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
                    if ((gTTFlag))// &&((pReq->reqHdr.die % 128) == 0) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 50))
                    {
                        if (((pReq->sq.css == CACHE_R_HWLL) || (pReq->sq.css <= CACHE_R_NO_HIT_4K) || ((pReq->sq.css == CACHE_R_PARTIAL_HIT) && (pReq->reqHdr.op == cReqMediaRead) && (pReq->sq.paaAddr != DWORD_MASK))))
                        {
                            //if (pReq->sq.paaCnt == 4)
                            {
                                Debug_Log(cLogData, cLogError, ("[DBG] #D%d Test RaidRecovery set error CID|%3d css|%d [FWLL]\n", HalCpu_GetCoreId(), pReq->sq.cmdIdx, pReq->sq.css));
                                pMsg->reqHdr.status = 1;
                                pMsg->error = 0xF;
                                gTTFlag = FALSE;
                            }
                        }
                    }
                #endif
                #endif

                    if ((pReq->sq.css == CACHE_R_HWLL_4K) && (pMsg->reqHdr.status == 0))
                    {
                        MsgRW_t* pHcmdMsg = (MsgRW_t*)pReq->pMsgHost;
                    #if (FRC_ENABLE == TRUE)
                        // if (gFrcCounter[pool] == 0) //Debug use
                        // {
                        //     DataMsg_DumpInfo(0x6);
                        //     ASSERT(0);
                        // }
                        gFrcCounter[pHcmdMsg->frcpool]--;
                    #endif
                        #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
                        ReadLatencyMonitor(pHcmdMsg->rd.msgIdx);
                        #endif
                    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
                        gRD0CmdCnt--;
                    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
                        gRD1CmdCnt--;
                    #endif
                        DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t*) pHcmdMsg);
                        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
                    }
                    else if (pMsg->reqHdr.status == 0)
                    {
                        gCbfCacheReqDone[pReq->sq.css](pReq);
                        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
                    }
                    else // Error case
                    {
                        uint16_t errcss = pReq->sq.css;

                        #if (MEDIA_BYPASS_ASSERT == TRUE)
                        if (pMsg->reqHdr.status & FIO_S_ASSERT_ERR)
                        {
                            // Record TraceLog
                            TraceLogRecord_MediaUnexpectedError(&pReq->reqHdr, (sizeof(FioReq_t) - 2 * sizeof(uint32_t)));

                            // Enter admin mode
                            DebugDump_Trigger(MAIN_STOP_MEDIA_UNEXPECTED_ERROR, 0, 0, __FILE__, __LINE__);
                        }
                        #endif

                        if (errcss <= CACHE_R_FULL_HIT)//FWLL
                        {
                            pReq->reqHdr.status = (pMsg->error) & 0xF;
                            //if (pMsg->error) Debug_Log(cLogData, cLogInfo,("##RR CID:%3d GetError paacnt[%d] err[%x] sts[%x]\n", pReq->sq.cmdIdx, pReq->sq.paaCnt, pMsg->error, pReq->reqHdr.status));
                            Cache_ReqError_ReadFWLL(pReq);
                        }
                        else if ((errcss == CACHE_R_HWLL) || (errcss == CACHE_R_HWLL_4K) || (errcss == CACHE_R_HWLL_ZL))
                        {
                            pReq->reqHdr.status = (pMsg->error) & 0xF;
                            //if (pMsg->error) Debug_Log(cLogData, cLogInfo,("##RR CID:%3d GetError paacnt[%d] err[%x] sts[%x]\n", pReq->sq.cmdIdx, pReq->sq.paaCnt, pMsg->error, pReq->reqHdr.status));
                            Cache_ReqError_ReadHWLL(pReq);
                        }
                        #if (TCG_ENABLE)
                        else if (errcss == CACHE_R_TCG)
                        {
                            pReq->reqHdr.status = (pMsg->error) & 0xF;
                            //if (pMsg->error) Debug_Log(cLogData, cLogInfo,("##RR CID:%3d GetError paacnt[%d] err[%x] sts[%x]\n", pReq->sq.cmdIdx, pReq->sq.paaCnt, pMsg->error, pReq->reqHdr.status));
                            Cache_ReqError_ReadFWLL(pReq);
                        }
                        #endif
                        else if (errcss == CACHE_V_PARTIAL_HIT)
                        {
                            Cache_ReqError_Verify(pReq);
                        }
                    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                        else if (errcss == CACHE_R_RAID_XOR)
                        {
                            Cache_ReqError_RaidXOR(pReq);

                            #if (CO_SUPPORT_SMART_ADD)
                            #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
                                graidRecoveryRD0FailCnt++;
                            #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
                                graidRecoveryRD1FailCnt++;
                            #endif
                            #endif
                        }
                    #endif
                        else
                        {
                            Debug_Log(cLogData, cLogError, ("[R] CSS|%d\n", errcss));
                        #if (DATA_TRACELOG_ENABLE)
                            TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
                            TraceLogDataUnexpectedErr.AssertId = 0x80;
                            TraceLogDataUnexpectedErr.Param[0] = errcss;
                            TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
                        #endif
                            ASSERT(0);
                        }
                    }
                    HALLIPCC_NEXT_ENTRY(ipcDataInfo, MsgReqCq_t, pMsg);
                }
                gDataInfo.reqBeCnt[idx] -= fetchCnt;
                HALIPCC_UPDT_CQ_RDPTR(DATA_IPCC_CQMGR[mediaCqReq], sizeof(MsgReqCq_t) * fetchCnt);
            }
        }
        uint32_t count = gFioReqInfo->reqCnt[pool];
        if (count)
        {
            HalFwAvailBufAddr_t ipcDataInfo = {0};
            uint32_t mediaSqReq = DATA2BE_SQ_BASE + idx;
            uint32_t ipcByteCnt = HalIpcc_RequestProducerQueueEntries(DATA_IPCC_SQMGR[mediaSqReq], sizeof(MsgReqSq_t) * count, sizeof(MsgReqSq_t), &ipcDataInfo);
            if (ipcByteCnt)
            {
                uint32_t totalCnt, loopCnt;
                totalCnt = loopCnt = (ipcByteCnt / sizeof(MsgReqSq_t));
                MsgReqSq_t *pEntry = (MsgReqSq_t *)ipcDataInfo.pBufAddr0;
                while (loopCnt--)
                {
                    pReq = FIO_PopReqHead(pool);
                    MEM_COPY((void *)pEntry, (void *)&(pReq->reqHdr), sizeof(MsgReqSq_t));
                    HALLIPCC_NEXT_ENTRY(ipcDataInfo, MsgReqSq_t, pEntry);
                }
                HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[mediaSqReq], ipcByteCnt);
                gDataInfo.reqBeCnt[idx] += totalCnt;
            }
        }
    }
}

#if (TCG_ENABLE)
void Data_ProcMBRRead(MsgRW_t* pMsg)
{
    if (pMsg->xferEntry.nsId == FTL_TCG_ZERO_NSID)
    {
        uint32_t hCmdIdx = pMsg->xferEntry.hostCmdId;
        uint32_t ssdCnt  = pMsg->xferEntry.totalNlb;
        pMsg->xferEntry.nsId   = FTL_TCG_NSID;
        #if (FRC_ENABLE == TRUE)
        pMsg->frcpool = gFrcPool;
        gFrcCounter[gFrcPool] ++;
        #endif
        pMsg->ssdCnt = ssdCnt;
        #if 0//(METADATA_FUNC_SUPPORT == TRUE)
        pMsg->css = CACHE_R_ZC;
        #else
        pMsg->css = CACHE_R_HWLL_ZL;
        #endif
        MEM_SET(&gTaaReadPba[(hCmdIdx >> 1)].Pba[0], DWORD_MASK, sizeof(FtlFragPba4B_t) * ssdCnt);
        DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t*)pMsg);
    }
    else if (pMsg->xferEntry.nsId == FTL_TCG_NSID)
    {
        uint32_t laa = pMsg->xferEntry.laa;
        uint64_t mbrBmp = smSysInfoR8->d.Security.d.TcgMbrDsBmp[(laa >> 5)+1];
        mbrBmp <<= 32;
        mbrBmp |= smSysInfoR8->d.Security.d.TcgMbrDsBmp[laa >> 5];
        mbrBmp = mbrBmp >> (laa & 0x1F);

        pMsg->xferEntry.TcgRead.bitmap = (uint32_t)mbrBmp;
        pMsg->xferEntry.TcgRead.buffer = 0;
        pMsg->ssdCnt                   = pMsg->xferEntry.totalNlb;
        pMsg->rd.tcgType               = TCG_TYPE_HOST;//tcg io read   0:Admin 1:Host
        pMsg->rd.mcodDone              = TRUE;
        pMsg->flowCtrl                 = cXferFwll;
        pMsg->step                     = TCG_START;
        DataMsg_PushTail(DMSG_POOL_WAIT, (MsgData_t*) pMsg);
    }
    else
    {
        ASSERT(0);
    }
}

void Data_Tcg_MsgFill(MsgData_t* pMsgLocal)
{
    uint32_t laaS     = pMsgLocal->ipccParam[2] & 0xFFFF;
    uint32_t laaCnt   = pMsgLocal->ipccParam[2] >> 16;
    uint32_t buffer   = pMsgLocal->ipccParam[3];   // M7 DDR address
    uint32_t bitmap   = pMsgLocal->ipccParam[4];
    D_PRINTF("DataMsg_TcgReadLaa\n");
    D_PRINTF("0x%X 0x%X 0x%X 0x%X\n", pMsgLocal->ipccParam[2], pMsgLocal->ipccParam[3], pMsgLocal->ipccParam[4], pMsgLocal->ipccParam[5]);
    MsgRW_t* pMsg = (MsgRW_t*)pMsgLocal;
    pMsg->step                = TCG_START;
    pMsg->rd.tcgType          = TCG_TYPE_ADMIN;
    pMsg->rd.mcodDone         = TRUE;
    pMsg->ssdCnt              = 1;
    pMsg->xferEntry.laa       = laaS;
    pMsg->xferEntry.totalNlb  = laaCnt;
    pMsg->xferEntry.hostCmdId = WORD_MASK;
    pMsg->xferEntry.TcgRead.buffer = buffer;
    pMsg->xferEntry.TcgRead.bitmap = bitmap;
    Debug_Log(cLogData, cLogInfo, ("[TCG] R OP|%d laa.tot|%X.%d buf.bmp|%X.%X\n", pMsg->xferEntry.opCode, pMsg->xferEntry.laa, pMsg->xferEntry.totalNlb, pMsg->xferEntry.TcgRead.buffer, pMsg->xferEntry.TcgRead.bitmap));
}

ATTR_ALWAYS_INLINE void Data_Tcg_ProcPba4K(MsgRW_t* pMsgLocal, uint32_t pba32)
{
    Error_t         errorSt = cEcNoError;
    FtlFragPba4B_t  pba4B = { .all32 = pba32 };
    uint32_t        bitmap = pMsgLocal->xferEntry.TcgRead.bitmap;
    uint32_t        ofst = 0, msbPba = 0, laa = pMsgLocal->xferEntry.laa + ((bitmap & 0x1) ? TCG_MBRDS_LAA_CNT : 0);
    uint16_t        ssdCnt = pMsgLocal->ssdCnt;
    uint16_t        puId, buffIdx = 0;
    uint16_t        css, wl, numBlocks = gNfInfo.numBlockLogical;
    uint8_t         msbEn = gFtlMsbEnable;
    pMsgLocal->css = CACHE_R_TCG;
    if (pba4B.b.block < numBlocks)
    {
        if(msbEn)
        {
            uint32_t fragEntry = FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT);
            uint32_t idxS      = FTL_GET_BMP_IDX(pMsgLocal->rd.fragIdS, fragEntry);
            msbPba = (gFtlMsbBmp[idxS] & BIT(laa & 31)) ? 1 : 0;
            wl     = (msbPba << FTL_FRAG_16T_WL_BITS) | pba4B.msb.wl;
            puId = pMsgLocal->rd.die = (pba4B.all32 >> FTL_FRAG_MSBPBA_DIE_SHIFT);
            pba4B.all32 = FTL_FillFioPaaAddr((FtlFragPba4B_t)pba4B.all32, msbPba);//pba4B will be changed
        }
        else
        {
            wl     = pba4B.b.wl;
            puId = pMsgLocal->rd.die = (pba4B.all32 >> FTL_FRAG_PBA_DIE_SHIFT);
        }

        if (gBuffHashTable[puId].buffIdx)
        {
            buffIdx = Buffer_Search(pba4B.b.block, (wl * (gNfInfo.numProgUnit)), puId);
            if (buffIdx < BUF_DBG_1)
            {
                ofst = Buffer_Getofst(buffIdx, laa, &pba4B);
                if (ofst != DWORD_MASK)
                {
                    BuffHold_t *buffHold = (BuffHold_t *)&gHoldBufIdx[DATA_TCG_RESV_IDX];
                    buffHold->buffidx[0] = buffIdx;
                    buffHold->ofst[0] = ofst;
                }
                // else
                // {
                //     Debug_Log(cLogData, cLogWarning,("[R] XX Ofst no get Laa|%X bufidx|%4d\n", (laa), buffIdx));
                // }
            }
        }
    }
    *(uint32_t*)&gTaaReadPba[DATA_TCG_RESV_IDX].Pba[0] = pba4B.all32;
    // Debug_Log(cLogData, cLogDebug, ("[TCG] R pba|%X TaaCpl\n", pba4B.all32));
    pMsgLocal->rd.mcodDone = FALSE;
    errorSt = MCOD_DELETE(pMsgLocal->rd.msgIdx);
    if (errorSt == cEcNoError)
    {
        gDataInfo.mcodReqCnt++;
    }
    else
    {
        Data_PushDelMcod(pMsgLocal->rd.msgIdx);
    }

    DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t*)pMsgLocal);
}
#endif
ATTR_ALWAYS_INLINE void Data_ProcPba4K(MsgRW_t* pMsgLocal, uint32_t pba32)
{
    Error_t         errorSt = cEcNoError;
    FtlFragPba4B_t  pba4B = { .all32 = pba32 };
    uint32_t        laa = pMsgLocal->xferEntry.laa;
    uint32_t        cmdid = pMsgLocal->xferEntry.hostCmdId;
    uint32_t        msbPba, puId, buffIdx = 0;
    uint32_t        css, wl, numBlocks = gNfInfo.numBlockLogical;
    // uint8_t         opCode = pMsgLocal->xferEntry.opCode;
    uint32_t        msbEn  = gFtlMsbEnable;

    #if (TEST_GC_NO_WRITE)
    pba4B.all32 = FTL_UNMAP; //Remove
    #endif

    if (pba4B.b.block < numBlocks)
    {
        css = (gHwllFlag == TRUE) ? CACHE_R_HWLL_4K : CACHE_R_NO_HIT_4K;
        if(msbEn)
        {
            uint32_t fragEntry = FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT);
            uint32_t idxS      = FTL_GET_BMP_IDX(pMsgLocal->rd.fragIdS, fragEntry);
            msbPba = (gFtlMsbBmp[idxS] & BIT(laa & 31)) ? 1 : 0;
            wl     = (msbPba << FTL_FRAG_16T_WL_BITS) | pba4B.msb.wl;
            puId   = pMsgLocal->rd.die = (pba4B.all32 >> FTL_FRAG_MSBPBA_DIE_SHIFT);
            pba4B.all32 = FTL_FillFioPaaAddr((FtlFragPba4B_t)pba4B.all32, msbPba);//pba4B will be changed
        }
        else
        {
            wl     = pba4B.b.wl;
            puId   = pMsgLocal->rd.die = (pba4B.all32 >> FTL_FRAG_PBA_DIE_SHIFT);
        }

        if (gBuffHashTable[puId].buffIdx)
        {
            buffIdx = Buffer_Search(pba4B.b.block, (wl * (gNfInfo.numProgUnit)), puId);
            if (buffIdx < BUF_DBG_1)
            {
                uint32_t ofst = Buffer_Getofst(buffIdx, laa, &pba4B);
                if (ofst != DWORD_MASK)
                {
                    BuffHold_t *buffHold = (BuffHold_t *)&gHoldBufIdx[cmdid >> 1];
                    buffHold->buffidx[0] = buffIdx;
                    buffHold->ofst[0] = ofst;
                    css = CACHE_R_FULL_HIT;
                }
                // else
                // {
                //     Debug_Log(cLogData, cLogWarning,("[R] XX Ofst no get Laa|%X bufidx|%4d\n", (laa), buffIdx));
                // }
            }
        }

    #if (CO_SUPPORT_VERIFY)
        if (pMsgLocal->xferEntry.opCode == cMcVerify)
        {
            if(msbEn)
            {
                BuffHold_t *buffHold = (BuffHold_t *)&gHoldBufIdx[cmdid >> 1];
                //restore pba4B for verify go to partial case
                pba4B.all32 = pba32;
                buffHold->msbPba[0] = msbPba;
            }
            css = CACHE_V_PARTIAL_HIT;
        }
    #endif
        pMsgLocal->css = css;

        errorSt = MCOD_DELETE(pMsgLocal->rd.msgIdx);
        if (errorSt == cEcNoError)
        {
            gDataInfo.mcodReqCnt++;
        }
        else
        {
            Data_PushDelMcod(pMsgLocal->rd.msgIdx);
        }

        if ((gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_RES_AVA]) || (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == 0))
        {
            *(uint32_t*)&gTaaReadPba[(cmdid >> 1)].Pba[0] = pba4B.all32;
            DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t*)pMsgLocal);
        }
        else if (css == CACHE_R_HWLL_4K)
        {
            FioReq_t*       pReq   = NULL;
            pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);

            pReq->pMsgHost               = (uint32_t*)pMsgLocal;
            pReq->reqHdr.op              = cReqMediaRead;
            pReq->reqHdr.sqId            = pMsgLocal->xferEntry.ioRd.sqId;
            // pReq->sq.nsId                = pMsgLocal->xferEntry.nsId;
            pReq->reqHdr.readFlowCtrl    = cXferHwll;
        #if (METADATA_FUNC_SUPPORT == TRUE)
            pReq->reqHdr.auFmt           = pMsgLocal->xferEntry.dataFormat + cMediaAuFmtE2e512BAux;
        #else
            pReq->reqHdr.auFmt           = cMediaAuFmtE2e512BAux; //cMediaAuFmtE2e4KBAux
        #endif
            pReq->sq.css                 = CACHE_R_HWLL_4K;
            pReq->sq.paaCnt              = 1;
            pReq->sq.sAu                 = 0;
            pReq->sq.cmdIdx              = cmdid;
            pReq->readofst               = 0;
            pReq->sq.paaAddr             = pba4B.all32;
            pReq->sq.flag                = 0;
            pReq->reqHdr.die             = puId;

            Data_ProcMediaReq((BE_CORE_ID(puId)), pReq);
            ((MsgRW_t*)pMsgLocal)->rd.divCnt++;
        }
        else
        {
            *(uint32_t*)&gTaaReadPba[(cmdid >> 1)].Pba[0] = pba4B.all32;
            DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t*)pMsgLocal);
        }
    }
    else if (pba4B.all32 == FTL_UNMAP)
    {
        *(uint32_t*)&gTaaReadPba[(cmdid >> 1)].Pba[0] = pba4B.all32;
    #if (METADATA_FUNC_SUPPORT == TRUE)
        pMsgLocal->css = CACHE_R_ZC;
        // pMsgLocal->css = CACHE_R_PARTIAL_HIT;
    #else
        pMsgLocal->css = CACHE_R_HWLL_ZL;
    #endif
        errorSt = MCOD_DELETE(pMsgLocal->rd.msgIdx);
        if (errorSt == cEcNoError)
        {
            gDataInfo.mcodReqCnt++;
        }
        else
        {
            Data_PushDelMcod(pMsgLocal->rd.msgIdx);
        }
        DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t*)pMsgLocal);
    }
    else if (pba4B.all32 > FTL_UNC_MIN)
    {
        Data_ProcUNC(pMsgLocal);
    }
}

void Data_ProcUpdateL2P(void)
{
    uint8_t procCnt = MIN(pServiceCnt, gDataMsgInfo.msgCnt[DMSG_POOL_UPDATE_L2P]);

    while (procCnt-- && (gDataInfo.taaReqCnt < 512))
    {
        MsgRwUpdtL2p_t *pMsg = (MsgRwUpdtL2p_t *)DataMsg_PopHead(DMSG_POOL_UPDATE_L2P);
        uint32_t rootEntry, fragId;

        if (pMsg->xferEntry.opCode == cLutOpWrite)
        {
            rootEntry = FTL_ROOT_START_ENTRY(pMsg->xferEntry.nsId) + (pMsg->xferEntry.laa >> FTL_ENTRY_COUNT_BIT);
            fragId = gFtlTable[rootEntry];

            if (fragId > FTL_HOST_FRAG_COUNT)
            {
                DataMsg_PushTail(DMSG_POOL_UPDATE_FRAG, (MsgData_t *)pMsg);
            }
            else
            {
                Pba_t *pba = (Pba_t *)&pMsg->xferEntry.PbaBuff[0];
                FtlFragPba4B_t startPba;
                uint32_t msbPba = 0;
            #if (VPINFO_ENABLE == TRUE)
                uint8_t plIdx = 0;
                startPba = FTL_MsgPbaToFragmentPba4B(pba, &msbPba, &plIdx);
            #else
                startPba = FTL_MsgPbaToFragmentPba4B(pba, &msbPba);
            #endif
                pMsg->xferEntry.msbId = msbPba;
                pMsg->xferEntry.PbaBuff[0] = startPba.all32;
                pMsg->xferEntry.PbaBuff[1] = fragId;
                Data_TaaWrite4K(pMsg, fragId, startPba.all32);
            }
        }
        else if (pMsg->xferEntry.opCode == cLutOpEmergency)
        {
            if (HalIpcc_PeekConsumerQueueEntry(DATA_IPCC_CQMGR[BUFF2DATA_IOCQ], sizeof(IpcUpdtL2P_t)) == TRUE)
            {
                Debug_Log(cLogData, cLogInfo,("[DATA] Have other host ipcc write command pool, pending #\n"));

                DataMsg_PushTail(DMSG_POOL_UPDATE_L2P, (MsgData_t *)pMsg);
                break;
            }

            if (gL2pUpdateCount != 1)
            {
                Debug_Log(cLogData, cLogInfo,("[DATA] Have other host ipcc write command pool, pending\n"));

                DataMsg_PushTail(DMSG_POOL_UPDATE_L2P, (MsgData_t *)pMsg);
                break;
            }

            uint32_t updPool;

            #if (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
            updPool = 1;
            #else
            updPool = 0;
            #endif

            gL2pUpdateCount--;

            //Tracelog
            uint32_t traceLogInfo = 0;

            traceLogInfo = updPool;

            #if (DATA_TRACELOG_ENABLE)
            TRACELOG_RECORD_ERROR(cTrDataGcEmergencyCheckDone, &traceLogInfo, sizeof(uint32_t));
            #endif

            smEmergencyChkDone[updPool] = TRUE;

            DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t *)pMsg);
        }
    #if (TRIM_UNALIGN_ENABLE == TRUE)
        else if (pMsg->xferEntry.opCode == cLutOpTrimUnalign)
        {
            ((MsgRW_t*)pMsg)->xferEntry.ioRd.mcodMode = cMcodCmdTrimInsert;//Temp use for trim mcod insert case
            DataMsg_PushTail(DMSG_POOL_WAIT_MCOD_PROC, (MsgData_t *)pMsg);
            gL2pUpdateCount--;
            break;
        }
	#endif
        //Data_LookupRoot(pMsg, cData_WriteRoot4K, pMsg->xferEntry.nsId, pMsg->xferEntry.laa);
    }
}
void Data_ProcUpdateFragId(void)
{
    uint8_t procCnt = MIN(pServiceCnt, gDataMsgInfo.msgCnt[DMSG_POOL_UPDATE_FRAG]);
    while (procCnt--)
    {
        IpcUpdtFrag_t *pEntry;
        if ((pEntry = (IpcUpdtFrag_t *)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2LUT_L2PSQ], sizeof(IpcUpdtFrag_t))) != NULL)
        {
            MsgRwUpdtL2p_t *pMsg = (MsgRwUpdtL2p_t *)DataMsg_PopHead(DMSG_POOL_UPDATE_FRAG);

            MEM_COPY(pEntry, &pMsg->xferEntry, sizeof(IpcUpdtFrag_t));
            HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2LUT_L2PSQ], sizeof(IpcUpdtFrag_t));
            DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t *)pMsg);
            gL2pUpdateCount--;
        }
        else break;
    }
}
void Data_ProcL2PDone(void)
{
    uint8_t procCnt = MIN(pServiceCnt, gDataMsgInfo.msgCnt[DMSG_POOL_L2P_DONE]);
    while (procCnt--)
    {
        IpcRwUpdtMSB_t *pEntry;
        if ((pEntry = (IpcRwUpdtMSB_t *)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2LUT_L2PSQ], sizeof(IpcRwUpdtMSB_t))) != NULL)
        {
            MsgRwUpdtL2p_t *pMsg = (MsgRwUpdtL2p_t *)DataMsg_PopHead(DMSG_POOL_L2P_DONE);
            // pEntry->msgId = pMsg->xferEntry.msgId;
            MEM_COPY(pEntry, &pMsg->xferEntry, sizeof(uint32_t) * 5);
            pEntry->opCode = cLutOpUpdtMSB;
            // pEntry->msbId = pMsg->xferEntry.msbId;
            // pEntry->rsvd0 = 0;
            // pEntry->oldPba = pMsg->xferEntry.oldPba;
            // pEntry->FragId = pMsg->fragId;
            // pEntry->newPba = pMsg->xferEntry.PbaBuff[0];
            // D_PRINTF("[Data_ProcL2PDone] CID|%d msbId|%d oldPba|%x Frag|%x\n", pMsg->xferEntry.hostCmdId, pEntry->msbId, pEntry->oldPba, pEntry->FragId, pEntry->newPba);
            HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2LUT_L2PSQ], sizeof(IpcRwUpdtMSB_t));
            DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t *)pMsg);
            gL2pUpdateCount--;
        }
        else break;
    }
}
ATTR_ALWAYS_INLINE void Data_IssueTaaRandom(uint32_t funcId, uint16_t cmdId, uint64_t taaAddr, uint32_t value, taaResourceInfo_t *taaInfo)
{
    TaaSqEntry_t *pTaaSq;
    if (taaInfo == NULL)
        pTaaSq = (TaaSqEntry_t *)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);
    else
        pTaaSq = taaInfo->pTaaSq;

    if (pTaaSq == NULL)
    {
        Debug_Log(cLogData, cLogWarning,("[R] TAA Not enough\n"));
    #if (DATA_TRACELOG_ENABLE)
        TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
        TraceLogDataUnexpectedErr.AssertId = 0x81;
        TraceLogDataUnexpectedErr.Param[0] = DWORD_MASK;
        TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
    #endif
        ASSERT(0);
    }
    taaAddr = TAA_ADDR_CONVERT(taaAddr);

    pTaaSq->field.FUNCTION           = funcId;
    pTaaSq->field.CMD_ID             = cmdId;
    pTaaSq->field.ADDR_0             = U64_TO_U32_L(taaAddr);
    pTaaSq->field.ADDR_0_HI          = U64_TO_U32_H(taaAddr);
    pTaaSq->field.WR_RD_DATA_OR_MASK = value;

    if (taaInfo == NULL)
    {
        HALTAA_UPDT_SQ_TAIL_PTR(gTaaQueueMgr.pNormalSq, 1);
    }
    else
    {
        taaInfo->taaCount--;
        taaInfo->taaAvaInfo->bufLen0--;
        if (taaInfo->taaAvaInfo->bufLen0 == 0)
        {
            taaInfo->pTaaSq = (TaaSqEntry_t *)taaInfo->taaAvaInfo->pBufAddr1;
        }
        else
        {
            taaInfo->pTaaSq++;
        }
    }
    gDataInfo.taaReqCnt++;
}
// ATTR_ALWAYS_INLINE void Data_LookupRoot(MsgRwUpdtL2p_t *pMsg, uint8_t opCode, uint32_t nsId, uint32_t laa)
// {
//     DataCMD_t cmd = {0};
//     uint64_t taaAddr;
//     uint32_t rootEntry;

//     rootEntry = FTL_ROOT_START_ENTRY(nsId) + (laa >> FTL_ENTRY_COUNT_BIT);
//     taaAddr = (uint64_t)&gFtlTable[rootEntry];
//     cmd.opCode = opCode;
//     cmd.msgIdx = GET_DMSG_INDEX_FROM_PTR(pMsg);

//     Data_IssueTaaRandom(cTaaRandomRead, cmd.all16, taaAddr, 0, NULL);
// }
void Data_TaaWrite4K(MsgRwUpdtL2p_t* pMsg, uint32_t fragId, uint32_t startPba)
{
    TaaSqEntry_t* pTaaSq;
    DataCMD_t cmd= {0};
    uint64_t taaAddr;
    uint32_t fragEntry;

    fragEntry  = FTL_GET_2N_MOD(pMsg->xferEntry.laa, FTL_ENTRY_COUNT);
    taaAddr    = FTL_PBA_ADDR(fragId, fragEntry);
    cmd.opCode = cData_Write4K;
    cmd.msgIdx = GET_DMSG_INDEX_FROM_PTR(pMsg);

    Data_IssueTaaRandom(cTaaRandomExchange, cmd.all16, taaAddr, startPba, NULL);
}

void Data_ProcPba(MsgRW_t* pMsg)
{
    tDMSG_CMD_STATUS reqResult;
    if (pMsg->error == cEcNoError)//Check unc case
    {
        reqResult = Data_CheckPba(pMsg);
        if (reqResult == DMSG_CMD_COMPLETE)
        {
            if (gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_RES_AVA])
            {
                DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t*)pMsg);
            }
            else
            {
                reqResult = Data_Resource_Avaliable((MsgRW_t*)pMsg);
                if (reqResult != DMSG_CMD_COMPLETE)
                {
                    DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t*)pMsg);
                }
            }
        }
        else if (reqResult == DMSG_CMD_UNC)//UNC case , need delete MCOD
        {
            Data_ProcUNC(pMsg);
        }
    }
    else
    {
        Data_ProcUNC(pMsg);
    }
}

///-----------------------------------------------------------------------------
/**
    Check Pba then decide the css
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE tDMSG_CMD_STATUS  Data_CheckPba(MsgRW_t* pMsgLocal)
{
    tDMSG_CMD_STATUS  status  = DMSG_CMD_COMPLETE;
    Error_t           errorSt = cEcNoError;

    FtlFragPba4B_t* pba4B;
    BuffHold_t*     buffHold;
    uint32_t        paaL, ofst = 0, msbPba = 0, fragId;
    uint32_t        ssdCnt = pMsgLocal->ssdCnt, hCmdIdx = pMsgLocal->xferEntry.hostCmdId;
    uint32_t        bufHitCnt = 0, nandHitCnt = 0, puId, buffIdx = 0, offset;
    uint32_t        css, wl;
    uint32_t        didx   = hCmdIdx >> 1;
    uint32_t        opCode = pMsgLocal->xferEntry.opCode;
    uint32_t        msbEn  = gFtlMsbEnable;
    uint32_t        Len    = ssdCnt, idx = 0, ReadMsbBmp, laa = pMsgLocal->xferEntry.laa, fragEntry;
    buffHold = (BuffHold_t*)&gHoldBufIdx[didx];
    css = CACHE_R_NO_HIT;

    if (msbEn)
    {
        fragEntry  = FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT);
        offset     = fragEntry & 31;
        fragId     = pMsgLocal->rd.fragIdS;
        ReadMsbBmp = (fragId < FTL_HOST_FRAG_COUNT) ? gFtlMsbBmp[FTL_GET_BMP_IDX(fragId, fragEntry)] : 0;
    }

    while(Len)
    {
        pba4B = (FtlFragPba4B_t*)&gTaaReadPba[didx].Pba[idx];

        #if (TEST_GC_NO_WRITE)
        pba4B->all32 = FTL_UNMAP; //Remove
        #endif

        if (pba4B->b.block < gNfInfo.numBlockLogical)
        {
            //Todo:need consider 512B and 8T/16T condition!!
            if (msbEn)
            {
                buffHold->msbPba[idx] = msbPba = (ReadMsbBmp & BIT(offset))? 1 : 0;
                wl     = (msbPba << FTL_FRAG_16T_WL_BITS) | pba4B->msb.wl;
                puId   = LEH_TO_DIE(pba4B->msb.lun, pba4B->msb.ce, pba4B->msb.ch);
            }
            else
            {
                wl     = pba4B->b.wl;
                puId   = LEH_TO_DIE(pba4B->b.lun, pba4B->b.ce, pba4B->b.ch);
            }

            buffIdx = Buffer_Search(pba4B->b.block, (wl * (gNfInfo.numProgUnit)), puId);
            if (buffIdx >= BUF_DBG_1)
            {
                buffHold->err[idx] = buffIdx - BUF_DBG_NULL;
                nandHitCnt++;
            }
            else
            {
                ofst = Buffer_Getofst(buffIdx, (laa + idx), pba4B);
                if (ofst != DWORD_MASK)
                {
                    buffHold->buffidx[idx] = buffIdx;
                    buffHold->ofst[idx]    = ofst;
                    bufHitCnt++;
                }
                else
                {
                    buffHold->err[idx]    = 0xF;
                    // Debug_Log(cLogData, cLogWarning,("[R] XX Ofst no get Laa|%X bufidx|%4d\n", (laa + idx), buffIdx));
                    nandHitCnt++;
                }
            }
        }
        else if ((pba4B->all32 != FTL_UNMAP) && (pba4B->all32 > FTL_UNC_MIN))
        {
            return DMSG_CMD_UNC;
        }
        idx ++;
        Len --;

        if(msbEn)
        {
            fragEntry ++;
            if((offset == 0x1F) && (Len))
            {
                if(fragEntry == FTL_ENTRY_COUNT)
                {
                    fragId    = pMsgLocal->rd.fragIdE;
                    fragEntry = 0;
                }
                ReadMsbBmp = (fragId < FTL_HOST_FRAG_COUNT) ? gFtlMsbBmp[FTL_GET_BMP_IDX(fragId, fragEntry)] : 0;
            }
            offset = fragEntry & 31;
        }
    }

    if (nandHitCnt == ssdCnt)
    {
    #if (PERFORMANCE_TUNING_ENABLE == TRUE)
        if (gHwllFlag == TRUE)
        {
            css = CACHE_R_HWLL;
        }
    #endif
    }
    else if (bufHitCnt == ssdCnt)
    {
        css = CACHE_R_FULL_HIT;
    }
    else
    {
        css = CACHE_R_PARTIAL_HIT;
        if ((bufHitCnt == 0) && (nandHitCnt == 0))
        {
        #if (METADATA_FUNC_SUPPORT == TRUE)
            css = CACHE_R_ZC;
            // css = CACHE_R_PARTIAL_HIT;
        #else
            css = CACHE_R_HWLL_ZL;
        #endif
        }
    }

#if (CO_SUPPORT_VERIFY)
    if (opCode == cMcVerify)
    {
        css = CACHE_V_PARTIAL_HIT;
    }
#endif

    pMsgLocal->css = css;
#if (MCOD_READ_ENABLE == TRUE)
    errorSt = MCOD_DELETE(pMsgLocal->rd.msgIdx);
    if (errorSt == cEcNoError)
    {
        gDataInfo.mcodReqCnt++;
    }
    else
    {
        pMsgLocal->xferEntry.ioRd.mcodMode = cMcodCmdDelete;
        DataMsg_PushTail(DMSG_POOL_WAIT_MCOD_PROC, (MsgData_t*) pMsgLocal);
        status = DMSG_CMD_HALT;
    }
#endif
    return status;
}

ATTR_ALWAYS_INLINE void Data_TaaRead4K(MsgRW_t *pMsg, uint32_t laa, uint32_t fragId, taaResourceInfo_t *taaInfo)
{
    DataCMD_t cmd={0};
    uint64_t taaAddr  = FTL_PBA_ADDR(fragId, FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT));
    cmd.opCode = cData_Read4K;
    cmd.msgIdx = GET_DMSG_INDEX_FROM_PTR(pMsg);
    Data_IssueTaaRandom(cTaaRandomRead, cmd.all16, taaAddr, 0, taaInfo);
}

#if (TCG_ENABLE)
ATTR_ALWAYS_INLINE void Data_TaaRead4K_Tcg(MsgRW_t *pMsg, uint32_t laa, uint32_t fragId, taaResourceInfo_t *taaInfo)
{
    DataCMD_t cmd={0};
    uint64_t taaAddr  = FTL_PBA_ADDR(fragId, FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT));
    cmd.opCode = cData_Read4K_Tcg;
    cmd.msgIdx = GET_DMSG_INDEX_FROM_PTR(pMsg);
    Data_IssueTaaRandom(cTaaRandomRead, cmd.all16, taaAddr, 0, taaInfo);
}
#endif

ATTR_ALWAYS_INLINE void Data_TaaRead(MsgRW_t *pMsg, uint32_t laa, uint32_t fragId, uint32_t len, taaResourceInfo_t *taaInfo)
{
    TaaSqEntry_t *pTaaSq;
    if (taaInfo == NULL)
        pTaaSq = (TaaSqEntry_t *)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);
    else
        pTaaSq = taaInfo->pTaaSq;
    if (pTaaSq != NULL)
    {
        DataCMD_t cmd={0};
        uint64_t taaAddr  = FTL_PBA_ADDR(fragId, FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT));
        uint64_t readAddr = HalCpu_GetAxiAddr((uint64_t)(&gTaaReadPba[(pMsg->xferEntry.hostCmdId >> 1)].Pba[(laa - pMsg->xferEntry.laa)])); // 4 (uint32 -> uint8) * 5 (uint32) * 8 (128k / 16k)

        taaAddr   = TAA_ADDR_CONVERT(taaAddr);
        readAddr  = TAA_ADDR_CONVERT(readAddr);

        cmd.opCode= cData_ListRead;
        cmd.msgIdx = GET_DMSG_INDEX_FROM_PTR(pMsg);

        pTaaSq->field.FUNCTION  = cTaaListRead;
        pTaaSq->field.LIST_LEN  = MIN(len, FTL_TAA_MAX_XFER_COUNT);
        pTaaSq->field.CMD_ID    = cmd.all16;
        pTaaSq->field.ADDR_0    = U64_TO_U32_L(taaAddr);
        pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(taaAddr);
        pTaaSq->field.ADDR_1    = U64_TO_U32_L(readAddr);
        pTaaSq->field.ADDR_1_HI = U64_TO_U32_H(readAddr);

        if (taaInfo == NULL)
        {
            HALTAA_UPDT_SQ_TAIL_PTR(gTaaQueueMgr.pNormalSq, 1);
        }
        else
        {
            taaInfo->taaCount--;
            taaInfo->taaAvaInfo->bufLen0--;
            if (taaInfo->taaAvaInfo->bufLen0 == 0)
            {
                taaInfo->pTaaSq = (TaaSqEntry_t *)taaInfo->taaAvaInfo->pBufAddr1;
            }
            else
            {
                taaInfo->pTaaSq++;
            }
        }
        pMsg->rd.divCnt++;
        gDataInfo.taaReqCnt++;
    }
    else
    {
        Debug_Log(cLogData, cLogWarning,("[R] TAA Not enough\n"));
    #if (DATA_TRACELOG_ENABLE)
        TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
        TraceLogDataUnexpectedErr.AssertId = 0x82;
        TraceLogDataUnexpectedErr.Param[0] = pMsg->xferEntry.hostCmdId;
        TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
    #endif
        ASSERT(0);
    }
}

void Data_TaaSetUNC(void)
{
    DataUNCinfo_t  UNCInfo = {0};
    uint32_t  fragId, nsId, laa, die;
    uint32_t idx = 0;
    TaaSqEntry_t* pTaaSq = NULL;
    uint64_t addr0, addr1, addr2;
    FtlFragPba4B_t pba;
    uint8_t msbEn  = gFtlMsbEnable;
    uint8_t taacnt = 0;
    uint8_t clst;
    while ((gDUNC[gDUNCHead] = 0) && (gDUNCpba[gDUNCHead] = 0))
    {
        if(++gDUNCHead >= MAX_DATA_UNC_COUNT)
        {
            gDUNCHead = 0;
        }
        if (++idx >= MAX_DATA_UNC_COUNT)
        {
            Debug_Log(cLogData, cLogError, ("[UNC]R-SetUNC Fail UNCcnt|%d\n", gDUNCcnt));
            ASSERT(0);
        }
    }
    UNCInfo.all64 = gDUNC[gDUNCHead];
    pba.all32  = gDUNCpba[gDUNCHead];
    clst = pba.b.clst;
    nsId = UNCInfo.nsId;
    die  = UNCInfo.die;

    for (uint8_t idx = 0; idx < UNCInfo.paaCnt; idx++)
    {
        pba.b.clst = clst + idx;
        if (pba.b.clst >= gNfInfo.numFrag)
        {
        #if (DATA_TRACELOG_ENABLE)
            TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
            TraceLogDataUnexpectedErr.AssertId = 0x83;
            TraceLogDataUnexpectedErr.Param[0] = pba.b.clst;
            TraceLogDataUnexpectedErr.Param[1] = gNfInfo.numFrag;
            TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
        #endif
            ASSERT(0);
        }
        laa        = (UNCInfo.ofst) + (UNCInfo.LaaS) + idx;
        fragId     = gFtlTable[(FTL_ROOT_START_ENTRY(nsId) + (laa >> FTL_ENTRY_COUNT_BIT))];
        // D_PRINTF("[LUT] nsId|%d laa|%x fragId|%d laaS|%x len|%d ofst|%d pba|%x\n", nsId, laa, fragId, pHcmdMsg->xferEntry.laa, UNCInfo..paaCnt, UNCInfo.ofst, pba);
        if (msbEn)
        {
            FtlFragPba4B_t newPba;
            uint8_t oldmsb, newmsb;
            newPba.all32 = pba.all32;
            oldmsb = newPba.msb.ch;
            newPba.b.lun = DIE_TO_LN(die);
            newPba.b.ce  = DIE_TO_CE(die);
            newPba.b.ch  = DIE_TO_CH(die);
            pba.all32    = newPba.all32;

            newmsb      = (FTL_MSB_CHK_BMP(fragId, FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT)))? 1 : 0;
            if (oldmsb != newmsb)
            {
                continue;
            }
        }

        gUncTaaUpdBuf->taaAdr[taacnt]       = TAA_ADDR_CONVERT(FTL_PBA_ADDR(fragId, (FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT))));
        gUncTaaUpdBuf->oldPba[taacnt]       = (FtlFragPba4B_t) (pba);
        gUncTaaUpdBuf->newPba[taacnt].all32 = FTL_UNC_READ;
        taacnt ++;
    }
    if (taacnt)//Need Update
    {
        if ((pTaaSq = (TaaSqEntry_t*)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq)) != NULL)
        {
            DataCMD_t cmd={0};
            cmd.opCode = cData_ListSetUNC;
            cmd.msgIdx = gDUNCHead;

            UNCInfo.paaCnt = taacnt;//update count
            gDUNC[gDUNCHead] = UNCInfo.all64;

            MEM_CLR(&pTaaSq->field.WR_RD_DATA_OR_MASK, (sizeof(uint32_t) * 3));

            addr0 = HalCpu_GetAxiAddr((uint64_t)&gUncTaaUpdBuf->taaAdr[0]);  // L2P addr
            addr1 = HalCpu_GetAxiAddr((uint64_t)&gUncTaaUpdBuf->oldPba[0]);  // expect Buffer Addr(old pba)
            addr2 = HalCpu_GetAxiAddr((uint64_t)&gUncTaaUpdBuf->newPba[0]);  // new pba(buffer)

            pTaaSq->field.FUNCTION  = cTaaListTestSet;
            pTaaSq->field.LIST_LEN  = taacnt;
            pTaaSq->field.CMD_ID    = cmd.all16;
            pTaaSq->field.ADDR_0    = U64_TO_U32_L(addr0);
            pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(addr0);
            pTaaSq->field.ADDR_1    = U64_TO_U32_L(addr1);
            pTaaSq->field.ADDR_1_HI = U64_TO_U32_H(addr1);
            pTaaSq->field.ADDR_2    = U64_TO_U32_L(addr2);
            pTaaSq->field.ADDR_2_HI = U64_TO_U32_H(addr2);

            HALTAA_UPDT_SQ_TAIL_PTR(gTaaQueueMgr.pNormalSq, 1);
            gDataInfo.taaReqCnt++;
        }
        else
        {
        #if (DATA_TRACELOG_ENABLE)
            TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
            TraceLogDataUnexpectedErr.AssertId = 0x84;
            TraceLogDataUnexpectedErr.Param[0] = gDataInfo.taaReqCnt;
            TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
        #endif
            ASSERT(0);
        }
    }
    else
    {
        gDUNC[gDUNCHead]    = 0;
        gDUNCpba[gDUNCHead] = 0;
    }

    if(++gDUNCHead >= MAX_DATA_UNC_COUNT)
    {
        gDUNCHead = 0;
    }
    gDUNCcnt--;
}
///-----------------------------------------------------------------------------
/**
    Fetch TAA Complete info
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Data_TaaCpl(void)
{
    TaaCqEntry_t*    pTaaCq    = NULL;
    uint32_t         cmdCnt = 0, loopCnt = gDataInfo.taaReqCnt;
    uint32_t         loopCount, entrySize;
    HalFwAvailBufAddr_t taaAvailInfo = {0};

    cmdCnt = loopCount = HalTaa_PopCqEntries(gTaaQueueMgr.pNormalCq, &taaAvailInfo, sizeof(TaaCqEntry_t));
    if (loopCount == 0)
        return;

    pTaaCq = (TaaCqEntry_t *)taaAvailInfo.pBufAddr0;
    while (loopCount--)
    {
        DataCMD_t cmd;
        cmd.all16 = pTaaCq->field.CMD_ID;

        switch(cmd.opCode)
        {
            // case cData_ReadRoot4K:
            // {
            //     MsgRW_t* pMsg = (MsgRW_t*)GET_DMSG_PTR_FROM_INDEX(cmd.msgIdx);
            //     uint32_t fragId = pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA;
            //     uint32_t laa = pMsg->xferEntry.laa;

            //     #if (TEST_GC_NO_WRITE)
            //     fragId = FTL_UNMAP; //Remove
            //     #endif

            //     pMsg->rd.fragIdS = fragId;
            //     if (fragId < FTL_FRAG_COUNT)
            //     {
            //         Data_TaaRead4K(pMsg, laa, fragId, NULL);
            //     }
            //     else if (fragId == FTL_UNMAP)
            //     {
            //         tDMSG_CMD_STATUS cmdSt = DMSG_CMD_COMPLETE;
            //         MEM_SET(&gTaaReadPba[pMsg->xferEntry.hostCmdId >> 1].Pba[0], DWORD_MASK, sizeof(FtlFragPba4B_t));

            //         cmdSt = Data_CheckPba(pMsg);
            //         if (cmdSt == DMSG_CMD_COMPLETE)
            //         {
            //             if (gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_RES_AVA])
            //             {
            //                 DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t*)pMsg);
            //             }
            //             else
            //             {
            //                 cmdSt = Data_Resource_Avaliable((MsgRW_t*)pMsg);
            //                 if (cmdSt != DMSG_CMD_COMPLETE)
            //                 {
            //                     DataMsg_PushTail(DMSG_POOL_WAIT_RES_AVA, (MsgData_t*)pMsg);
            //                 }
            //             }
            //         }
            //     }
            //     else if (fragId == FTL_UNC)
            //     {
            //         Data_ProcUNC(pMsg);
            //     }
            //     break;
            // }
            case cData_Read4K:
            {
                MsgRW_t* pMsg = (MsgRW_t*)GET_DMSG_PTR_FROM_INDEX(cmd.msgIdx);
                Data_ProcPba4K(pMsg, pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA);
                break;
            }
            case cData_ListRead:
            {
                MsgRW_t* pMsg = (MsgRW_t*)GET_DMSG_PTR_FROM_INDEX(cmd.msgIdx);
                //TODO:  link with proc TAA complete function
                if (++pMsg->rd.srvCnt == pMsg->rd.divCnt)
                {
                    pMsg->rd.divCnt = pMsg->rd.srvCnt = 0;
                    Data_ProcPba(pMsg);
                }
                break;
            }
            #if (TCG_ENABLE)
            case cData_Read4K_Tcg:
            {
                MsgRW_t* pMsg = (MsgRW_t*)GET_DMSG_PTR_FROM_INDEX(cmd.msgIdx);
                Data_Tcg_ProcPba4K(pMsg, pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA);
                break;
            }
            #endif
            // case cData_WriteRoot4K:
            // {
            //     MsgRwUpdtL2p_t *pMsg = (MsgRwUpdtL2p_t *)GET_DMSG_PTR_FROM_INDEX(cmd.msgIdx);
            //     uint32_t fragId = pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA;

            //     if (fragId > FTL_HOST_FRAG_COUNT)
            //     {
            //         DataMsg_PushTail(DMSG_POOL_UPDATE_FRAG, (MsgData_t *)pMsg);
            //     }
            //     else
            //     {
            //         Pba_t *pba = (Pba_t *)&pMsg->xferEntry.PbaBuff[0];
            //         FtlFragPba4B_t startPba;
            //         uint32_t msbPba = 0;
            //     #if (VPINFO_ENABLE == TRUE)
            //         uint8_t plIdx = 0;
            //         startPba = FTL_MsgPbaToFragmentPba4B(pba, &msbPba, &plIdx);
            //     #else
            //         startPba = FTL_MsgPbaToFragmentPba4B(pba, &msbPba);
            //     #endif

            //         pMsg->xferEntry.msbId = msbPba;
            //         pMsg->xferEntry.PbaBuff[0] = startPba.all32;
            //         pMsg->xferEntry.PbaBuff[1] = fragId;
            //         Data_TaaWrite4K(pMsg, fragId, startPba.all32);
            //     }
            //     break;
            // }
            case cData_Write4K:
            {
                MsgRwUpdtL2p_t *pMsg = (MsgRwUpdtL2p_t *)GET_DMSG_PTR_FROM_INDEX(cmd.msgIdx);
                pMsg->xferEntry.oldPba = pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA;
                IpcRwUpdtMSB_t *pEntry;
                if ((pEntry = (IpcRwUpdtMSB_t *)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2LUT_L2PSQ], sizeof(IpcRwUpdtMSB_t))) != NULL)
                {
                    MEM_COPY(pEntry, &pMsg->xferEntry, sizeof(uint32_t) * 5);
                    pEntry->opCode = cLutOpUpdtMSB;

                    HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2LUT_L2PSQ], sizeof(IpcRwUpdtMSB_t));
                    DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t *)pMsg);

                    gL2pUpdateCount--;
                }
                else
                {
                    DataMsg_PushTail(DMSG_POOL_L2P_DONE, (MsgData_t *)pMsg);
                }

                break;
            }
            case cData_ListSetUNC:
            {
                IpcReadUncInfo_t *pEntryunc = NULL;
                uint32_t status = pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA;
                uint32_t    cnt = pTaaCq->field.LIST_CNT;
                uint32_t    idx = cmd.msgIdx;
                uint32_t decVac = 0;

                for (uint32_t i = 0 ; i < cnt; i++)
                {
                    if ((status & 1)) // Table Pba Match : Decrease vac for source pba.
                    {
                        decVac ++;//dec vac
                    }
                    status >>= 1;
                }
                if (decVac)
                {
                    if ((pEntryunc = (IpcReadUncInfo_t*)HALIPCC_REQ_PQ_ENTRY(DATA_IPCC_SQMGR[DATA2LUT_IOSQ], sizeof(IpcReadUncInfo_t))) != NULL)
                    {
                        Data_PopUNC2Lut(idx, pEntryunc, decVac);
                        HALIPCC_UPDT_PQ_WR_PTR(DATA_IPCC_SQMGR[DATA2LUT_IOSQ], sizeof(IpcReadUncInfo_t));
                    }
                    else
                    {
                    #if (DATA_TRACELOG_ENABLE)
                        TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
                        TraceLogDataUnexpectedErr.AssertId = 0x85;
                        // TraceLogDataUnexpectedErr.Param[0] = DWORD_MASK;
                        TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
                    #endif
                        ASSERT(0);
                    }
                }

                break;
            }
            default:
            {
            #if (DATA_TRACELOG_ENABLE)
                TraceLogDataUnexpectedErr_t   TraceLogDataUnexpectedErr = {0};
                TraceLogDataUnexpectedErr.AssertId = 0x86;
                // TraceLogDataUnexpectedErr.Param[0] = DWORD_MASK;
                TRACELOG_RECORD_ERROR(cTrDataUnexpectedErr, &TraceLogDataUnexpectedErr, sizeof(TraceLogDataUnexpectedErr_t));
            #endif
                ASSERT(0);
            }
                break;

        }

        taaAvailInfo.bufLen0--;
        if (taaAvailInfo.bufLen0 == 0)
        {
            taaAvailInfo.bufLen0   = taaAvailInfo.bufLen1;
            pTaaCq = (TaaCqEntry_t *)taaAvailInfo.pBufAddr1;
        }
        else
        {
            pTaaCq++;
        }
    }

    if (cmdCnt)
    {
        if (gDataInfo.taaReqCnt >= cmdCnt)
        {
            gDataInfo.taaReqCnt -= cmdCnt;
        }
        else
        {
            D_PRINTF("taaReq.cmdCnt|%d.%d\n", gDataInfo.taaReqCnt, cmdCnt);
            ASSERT(0);
        }
        TAA_UPDT_CQ(gTaaQueueMgr.pNormalCq, cmdCnt);
    }
}
#if (TRIM_UNALIGN_ENABLE == TRUE)
void Data_TrimMcodDelete(uint32_t msgidx, uint32_t hostcmdid, uint32_t laa)
{
    uint32_t poolcnt = gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_TRIM_DONE];
    uint32_t get = FALSE;
    while (poolcnt)
    {
        MsgRW_t* pMsg = (MsgRW_t*)DataMsg_PopHead(DMSG_POOL_WAIT_TRIM_DONE);
        if ((pMsg->xferEntry.hostCmdId == msgidx) && (pMsg->xferEntry.laa == laa) && (pMsg->xferEntry.totalNlb == hostcmdid))
        {
            Error_t errorSt = cEcNoError;
            pMsg->xferEntry.ioRd.mcodMode = cMcodCmdDelete;
            errorSt = MCOD_DELETE(pMsg->rd.msgIdx);
            if (errorSt == cEcNoError)
            {
                gDataInfo.mcodReqCnt++;
            }
            else
            {
                Data_PushDelMcod(pMsg->rd.msgIdx);
            }
            DataMsg_PushTail(DMSG_POOL_FREE, (MsgData_t *)pMsg);
            Debug_Log(cLogTrim, cLogDebug, ("[TRIM_D] Get M.T|%3d laa|%X Mcod Delete\n", msgidx, laa));
            get = TRUE;
            break;
        }
        else
        {
            DataMsg_PushTail(DMSG_POOL_WAIT_TRIM_DONE, (MsgData_t *)pMsg);
        }
        poolcnt --;
    }
    if (get == FALSE)
    {
        Debug_Log(cLogTrim, cLogWarning, ("[TRIM_D] Not Get M.T|%3d poolcnt|%d no search.....XXX\n", msgidx, gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_TRIM_DONE]));
        for (uint32_t i = 0; i < gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_TRIM_DONE]; i++)
        {
            MsgRW_t* pMsg = (MsgRW_t*)DataMsg_PopHead(DMSG_POOL_WAIT_TRIM_DONE);
            D_PRINTF("I|%2d M.T|%3d laa|%X CID|%3d\n", i, pMsg->xferEntry.hostCmdId, pMsg->xferEntry.laa, pMsg->xferEntry.totalNlb);
            DataMsg_PushTail(DMSG_POOL_WAIT_TRIM_DONE, (MsgData_t *)pMsg);
        }
        ASSERT(0);
    }
}
#endif
#if _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN
//-----------------------------------------------------------------------------
/**
    Process Vendor Command
**/
//-----------------------------------------------------------------------------
static tDMSG_CMD_STATUS DataMsg_HostVendor(MsgVsc_t* pMsg)
{
    IpcAdminStatusEntry_t adminStsEntry;

    D_PRINTF("[DA 1] Receive Vendor cmdOP|%x, SubOP|%x\n", pMsg->hdr.b.opCode, pMsg->subOpCode);

    switch(pMsg->subOpCode)
    {

        default:
        {
            ASSERT(0);
        }
    }

    return DMSG_CMD_COMPLETE;
}

//-----------------------------------------------------------------------------
/**
    Process Get Lbas Status Command
**/
//-----------------------------------------------------------------------------
static tDMSG_CMD_STATUS DataMsg_HostGetLbaStatus(MsgGetLba_t* pMsg)
{
    IpcAdminStatusEntry_t adminStsEntry;
    GetLbaList_t* pGetLbaList;

    D_PRINTF("[DA 1] GetLba OP|%x, callback:%x\n", pMsg->hdr.b.opCode, pMsg->pCallBack);

    MEM_CLR((void *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
    adminStsEntry.pCallBack = pMsg->pCallBack;
    adminStsEntry.param0    = 0;  //status
    adminStsEntry.param1    = (uint32_t)pMsg->ctxEntry;

    Data_SendIpccReq(DATA_IPCC_SQMGR[cDa1Ad_SqAdCmd], (void*)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
    return DMSG_CMD_COMPLETE;
}

//-----------------------------------------------------------------------------
/**
    Process Lba Status Information Log
**/
//-----------------------------------------------------------------------------
static tDMSG_CMD_STATUS DataMsg_HostLbaStatusInfo(MsgLbaStatusInfo_t* pMsg)
{
    IpcAdminStatusEntry_t adminStsEntry;
    DataLogPageLbaStatus_t* pLbaStatus;
    uint16_t rangeNum = 0;

    D_PRINTF("[DA 1] LbaStatusInfo OP|%x, callback:%x\n", pMsg->hdr.b.opCode, pMsg->pCallBack);

    MEM_CLR((void *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
    adminStsEntry.isMiCmd = pMsg->isMiCmd;
    adminStsEntry.pCallBack = pMsg->pCallBack;
    adminStsEntry.param0    = 0;  //status
    adminStsEntry.param1    = (uint32_t)pMsg->ctxEntry;

    pLbaStatus = (DataLogPageLbaStatus_t*)pMsg->pBuffer;
    /*pLbaStatus->NEID = pMsg->nsid;
    pLbaStatus->NLRD = 0xFFFFFFFF;
    pLbaStatus->lbaStatusLength = 16 + 16 + (rangeNum * 16);
    */
    Data_SendIpccReq(DATA_IPCC_SQMGR[cDa1Ad_SqAdCmd], (void*)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
    return DMSG_CMD_COMPLETE;
}

#if CO_SUPPORT_SANITIZE
static tDMSG_CMD_STATUS DataMsg_Sanitize(MsgSanitize_t* pMsg)
{
    if(pMsg->xferEntry.internal.sanitizeReq.type != SANITIZE_TYPE_LOG)
    {
        IpcAdminStatusEntry_t adminStsEntry;
        adminStsEntry.pCallBackState = pMsg->xferEntry.pCallBackState;
        adminStsEntry.hostCmdId      = pMsg->xferEntry.hostCmdId;
        adminStsEntry.state          = TRUE;
        adminStsEntry.isMiCmd        = pMsg->xferEntry.isMiCmd;
        Data_SendIpccReq(DATA_IPCC_SQMGR[cDa1Ad_SqAdCmd], (void*)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
    }
    return DMSG_CMD_COMPLETE;
}
#endif

#else
static tDMSG_CMD_STATUS DataMsg_HostVendor(MsgVsc_t* pMsg)
{
    Debug_Log(cLogCoreMsg, cLogError, ("NO support OPcode:%d\n", ((MsgRW_t*)pMsg)->xferEntry.opCode));
    return DMSG_CMD_COMPLETE;
}
static tDMSG_CMD_STATUS DataMsg_HostGetLbaStatus(MsgGetLba_t* pMsg)
{
    Debug_Log(cLogCoreMsg, cLogError, ("NO support OPcode:%d\n", ((MsgRW_t*)pMsg)->xferEntry.opCode));
    return DMSG_CMD_COMPLETE;
}
static tDMSG_CMD_STATUS DataMsg_HostLbaStatusInfo(MsgLbaStatusInfo_t* pMsg)
{
    Debug_Log(cLogCoreMsg, cLogError, ("NO support OPcode:%d\n", ((MsgRW_t*)pMsg)->xferEntry.opCode));
    return DMSG_CMD_COMPLETE;
}
static tDMSG_CMD_STATUS DataMsg_Sanitize(MsgSanitize_t* pMsg)
{
    Debug_Log(cLogCoreMsg, cLogError, ("NO support OPcode:%d\n", ((MsgRW_t*)pMsg)->xferEntry.opCode));
    return DMSG_CMD_COMPLETE;
}
#endif

//-----------------------------------------------------------------------------
/**
    Data_CheckCoreIdle
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Data_CheckCoreIdle(void)
{
    if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == FIO_MAX_REQ_NUM)
    {
        if (gDataMsgInfo.msgCnt[DMSG_POOL_FREE] == MAX_DATA_MSG_COUNT)
        {
            if (gIdleFlag)
            {
                if (gDataInfo.hostReqCnt == 0)
                {
                    gIdleCount++;
                    return;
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

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
uint64_t Data_GetPassTime(uint64_t timeStamp)
{
    uint64_t nowTimeStamp;
    uint64_t passTime;
    uint64_t lastTime = timeStamp;

    nowTimeStamp = smNvmeTimeStamp.field.time;

    if(lastTime==0)
    {
        passTime = U64_MAX;
    }
    if (nowTimeStamp > lastTime)
    {
        passTime = nowTimeStamp-lastTime;
    }
    else
    {
        passTime = 0xFFFFFFFFFFFF - lastTime + nowTimeStamp;
    }
    return passTime;
}

void ReadLatencyMonitor(uint16_t msgIdx)
{
    uint64_t ReadLatencyMonitorLatency;
    uint64_t NowTimeStamp;
    uint64_t NowMonTimerms;
    uint64_t PassTime;

    if(DataLatencyMonitor.LatencyMonitorStatus.LatencyMonitorFeatureEnable)
    {
        uint64_t readStartTimerms = gReadStartTimerms[msgIdx];

        NowMonTimerms = LatencyMonTimer;

        ReadLatencyMonitorLatency = (NowMonTimerms >= readStartTimerms) ? (NowMonTimerms - readStartTimerms) : (U64_MAX + NowMonTimerms - readStartTimerms);
        if(ReadLatencyMonitorLatency < (DataLatencyMonitor.ActiveThresholdA + 1) * 5)
        {
            return;
        }
        else if(ReadLatencyMonitorLatency < (DataLatencyMonitor.ActiveThresholdB + 1) * 5)
        {
            DataLatencyMonitorLog.ActiveCounter.ActiveBucketReadCounter0++;
            if(DataLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                PassTime = Data_GetPassTime(LatencyMonReadLastTimeStamp[0]);

                if(DataLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && DataLatencyMonitor.ActiveConfig.ActiveLatencyConfReadBucket0)
                {
                    if(DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency0 < ReadLatencyMonitorLatency)
                    {
                        if(PassTime > DataLatencyMonitor.ActiveLatencyMinimumWindow * 100)
                        {
                            DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency0     = LAT_GET_VAL(ReadLatencyMonitorLatency);
                            DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp0         = NowTimeStamp;
                            DataLatencyMonitorLog.ActiveStampUnit.ActiveBucketReadStampUnit0 = smNvmeTimeStamp.field.timeStampOrigin;
                            LatencyMonReadLastTimeStamp[0]                                   = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency0 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency0     = LAT_GET_VAL(ReadLatencyMonitorLatency);
                        DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp0         = NowTimeStamp;
                        DataLatencyMonitorLog.ActiveStampUnit.ActiveBucketReadStampUnit0 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(DataLatencyMonitor.DebugEnable.DebugLogTriggerReadEnable0)
                {
                    if(DataLatencyMonitorLog.DebugCounterTriggerSource == 0)
                    {
                        DataLatencyMonitorLog.DebugSource.DebugCounterTriggerSourceRead0 = 1;
                        DataLatencyMonitorLog.DebugLogLatencyStamp                       = DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp0;
                        DataLatencyMonitorLog.DebugLogMeasuredLatency                    = DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency0;
                        DataLatencyMonitorLog.DebugLogStampUnits                         = DataLatencyMonitorLog.ActiveStampUnit.ActiveBucketReadStampUnit0;
                    }
                }
            }
        }
        else if(ReadLatencyMonitorLatency < (DataLatencyMonitor.ActiveThresholdC + 1) * 5)
        {
            DataLatencyMonitorLog.ActiveCounter.ActiveBucketReadCounter1++;
            if(DataLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                PassTime = Data_GetPassTime(LatencyMonReadLastTimeStamp[1]);

                if(DataLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && DataLatencyMonitor.ActiveConfig.ActiveLatencyConfReadBucket1)
                {
                    if(DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency1 < ReadLatencyMonitorLatency)
                    {
                        if(PassTime > DataLatencyMonitor.ActiveLatencyMinimumWindow * 100)
                        {
                            DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency1     = (ReadLatencyMonitorLatency<U16_MAX) ? (uint16_t)ReadLatencyMonitorLatency : U16_MAX;
                            DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp1         = NowTimeStamp;
                            DataLatencyMonitorLog.ActiveStampUnit.ActiveBucketReadStampUnit1 = smNvmeTimeStamp.field.timeStampOrigin;
                            LatencyMonReadLastTimeStamp[1]                                   = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency1 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency1     = (ReadLatencyMonitorLatency<U16_MAX) ? (uint16_t)ReadLatencyMonitorLatency : U16_MAX;
                        DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp1         = NowTimeStamp;
                        DataLatencyMonitorLog.ActiveStampUnit.ActiveBucketReadStampUnit1 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(DataLatencyMonitor.DebugEnable.DebugLogTriggerReadEnable1)
                {
                    if(DataLatencyMonitorLog.DebugCounterTriggerSource == 0)
                    {
                        DataLatencyMonitorLog.DebugSource.DebugCounterTriggerSourceRead1 = 1;
                        DataLatencyMonitorLog.DebugLogLatencyStamp                       = DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp1;
                        DataLatencyMonitorLog.DebugLogMeasuredLatency                    = DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency1;
                        DataLatencyMonitorLog.DebugLogStampUnits                         = DataLatencyMonitorLog.ActiveStampUnit.ActiveBucketReadStampUnit1;
                    }
                }
            }
        }
        else if(ReadLatencyMonitorLatency < (DataLatencyMonitor.ActiveThresholdD + 1) * 5)
        {
            DataLatencyMonitorLog.ActiveCounter.ActiveBucketReadCounter2++;
            if(DataLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                PassTime = Data_GetPassTime(LatencyMonReadLastTimeStamp[2]);

                if(DataLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && DataLatencyMonitor.ActiveConfig.ActiveLatencyConfReadBucket2)
                {
                    if(DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency2 < ReadLatencyMonitorLatency)
                    {
                        if(PassTime > DataLatencyMonitor.ActiveLatencyMinimumWindow * 100)
                        {
                            DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency2     = LAT_GET_VAL(ReadLatencyMonitorLatency);
                            DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp2         = NowTimeStamp;
                            DataLatencyMonitorLog.ActiveStampUnit.ActiveBucketReadStampUnit2 = smNvmeTimeStamp.field.timeStampOrigin;
                            LatencyMonReadLastTimeStamp[2]                                   = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency2 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency2     = (ReadLatencyMonitorLatency<U16_MAX) ? (uint16_t)ReadLatencyMonitorLatency : U16_MAX;
                        DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp2         = NowTimeStamp;
                        DataLatencyMonitorLog.ActiveStampUnit.ActiveBucketReadStampUnit2 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(DataLatencyMonitor.DebugEnable.DebugLogTriggerReadEnable2)
                {
                    if(DataLatencyMonitorLog.DebugCounterTriggerSource == 0)
                    {
                        DataLatencyMonitorLog.DebugSource.DebugCounterTriggerSourceRead2 = 1;
                        DataLatencyMonitorLog.DebugLogLatencyStamp                       = DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp2;
                        DataLatencyMonitorLog.DebugLogMeasuredLatency                    = DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency2;
                        DataLatencyMonitorLog.DebugLogStampUnits                         = DataLatencyMonitorLog.ActiveStampUnit.ActiveBucketReadStampUnit2;
                    }
                }
            }
        }
        else
        {
            DataLatencyMonitorLog.ActiveCounter.ActiveBucketReadCounter3++;
            if(DataLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                PassTime = Data_GetPassTime(LatencyMonReadLastTimeStamp[3]);
                if(DataLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && DataLatencyMonitor.ActiveConfig.ActiveLatencyConfReadBucket3)
                {
                    if(DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency3 < ReadLatencyMonitorLatency)
                    {
                        if(PassTime > DataLatencyMonitor.ActiveLatencyMinimumWindow * 100)
                        {
                            DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency3     = LAT_GET_VAL(ReadLatencyMonitorLatency);
                            DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp3         = NowTimeStamp;
                            DataLatencyMonitorLog.ActiveStampUnit.ActiveBucketReadStampUnit3 = smNvmeTimeStamp.field.timeStampOrigin;
                            LatencyMonReadLastTimeStamp[3]                                   = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency3 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency3     = LAT_GET_VAL(ReadLatencyMonitorLatency);
                        DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp3         = NowTimeStamp;
                        DataLatencyMonitorLog.ActiveStampUnit.ActiveBucketReadStampUnit3 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(DataLatencyMonitor.DebugEnable.DebugLogTriggerReadEnable3)
                {
                    if(DataLatencyMonitorLog.DebugCounterTriggerSource == 0)
                    {
                        DataLatencyMonitorLog.DebugSource.DebugCounterTriggerSourceRead3 = 1;
                        DataLatencyMonitorLog.DebugLogLatencyStamp                       = DataLatencyMonitorLog.ActiveStamp.ActiveBucketReadStamp3;
                        DataLatencyMonitorLog.DebugLogMeasuredLatency                    = DataLatencyMonitorLog.ActiveLatency.ActiveBucketReadLatency3;
                        DataLatencyMonitorLog.DebugLogStampUnits                         = DataLatencyMonitorLog.ActiveStampUnit.ActiveBucketReadStampUnit3;
                    }
                }
            }
        }

    }
}
#endif

#if (WORKLOADLOG_ENABLE == TRUE)
static tDMSG_CMD_STATUS DataMsg_WorkLoadLog(MsgData_t* pMsg)
{
    MsgRW_t* pMsgLocal = (MsgRW_t*)pMsg;
    WLL_t*   pWLL      = (WLL_t*)(HW_DDR_R8WORKLOADLOG_ADDR + (pMsgLocal->xferEntry.dw[0] * WLL_ENTRY_SIZE));

    // Save entry
    BEGIN_MULTI_CS(cSpinLockWorkLoadLog);

    //WLL (Data)
    pWLL->uncRdErrCnt                          += (gDataStatistic.num_Retry + gDataStatistic.num_Bad);
    pWLL->lbaRdCnt                              = gDataStatistic.HostReadClusterCount;
    pWLL->UNC_Read_Cluster_Cnt_in_Host_Read     = gDataStatistic.UNCErrCount;

    Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] DATA[%d]: uncRdErr|%d lbaRd|%d UNCErr|%d\n",
        _CPU_FUNC_,
        (uint32_t)pWLL->uncRdErrCnt,
        (uint32_t)pWLL->lbaRdCnt,
        (uint32_t)pWLL->UNC_Read_Cluster_Cnt_in_Host_Read));

    smWllRecordInfo.wllRecordBitmap |= BIT(_CPU_FUNC_);
    Debug_Log(cLogWorkLoadLog, cLogDebug, ("[WLL] Record Finsih CPU|%d\n", _CPU_FUNC_));

    END_MULTI_CS(cSpinLockWorkLoadLog);

    gWllDataMsgCnt++;

    return DMSG_CMD_WAIT_COMPLETE;
}
#endif