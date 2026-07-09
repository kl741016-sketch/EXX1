// ============================================================================
//
//         Copyright (c) SSSTC Corporation  -  All rights reserved
//
//  This computer program contains confidential and proprietary information,
//  and may NOT be reproduced or transmitted, in whole or in part, in any form,
//  or by any means electronic, mechanical, photo-optical, or otherwise, and
//  may NOT be translated into another language without the express written
//  permission from SSTC Corporation.
//
//
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "NvmeAdminCommands.h"
#include "SysInfo.h"
#include "HalNvme.h"
#include "FwConfig.h"
#include "ErrorInformationLog.h"
#include "SharedVarsSoc.h"
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
#include "HostProtocol.h"
#endif
#include "HalNvmeController.h"
#include "HalTimer.h"

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data prototype
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
extern void SetStatusFromErrorCode(NvmeSdb_t* pSdb, Error_t error);

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 0))
//-----------------------------------------------------------------------------
/**
    initialize error info log list

**/
//-----------------------------------------------------------------------------
void InitErrorInfoLogList(void)
{
    BEGIN_MULTI_CS(cSpinLockErrorInfoLog);

    DlInit(&(SYSINFO->d.LogInfo.d.LogError.errorInfoEntryList));
    SYSINFO->d.LogInfo.d.LogError.errorInfoEntryCount = 0;
    MEM_CLR(SYSINFO->d.LogInfo.d.LogError.ErrorLogEntry, (sizeof(NvmeErrorLogInfoEntry_t) * (NVME_ERROR_LOG_ENTIRIES)));
    SYSINFO->d.LogInfo.d.LogError.lastErrorLogIndex = 0;

    END_MULTI_CS(cSpinLockErrorInfoLog);
}

//-----------------------------------------------------------------------------
/**
    Get log page - error log

    @param[in]  pLogPage   log page buffer pointer
**/
//-----------------------------------------------------------------------------
Error_t GetLogPageError(void* pLogPage, uint64_t transferSize)
{
    NvmeErrorLogInfoEntry_t *pErrorLogInfoEntry;
    uint64_t count = 0;
    DlinkEntry_t *pEntry = NULL;
    LogPageErrorInfoEntry_t* pEntryBuf = (LogPageErrorInfoEntry_t*)pLogPage;

    BEGIN_MULTI_CS(cSpinLockErrorInfoLog);

    uint32_t index = SYSINFO->d.LogInfo.d.LogError.lastErrorLogIndex;

    for (count = 0; count < SYSINFO->d.LogInfo.d.LogError.errorInfoEntryCount; count++)
    {
        pErrorLogInfoEntry = &SYSINFO->d.LogInfo.d.LogError.ErrorLogEntry[index];
        /*if (count == 0)
        {
            Debug_Log(cLogNvme, cLogInfo, ("[ADMIN] ErrEntr1:%x\n", U64_TO_U32_L(pErrorLogInfoEntry->errorInformationLogEntry.errorCount)));
        }*/
        if ((count+1) * sizeof(LogPageErrorInfoEntry_t) <= transferSize)
        {
            MEM_COPY(&pEntryBuf[count], &pErrorLogInfoEntry->errorInformationLogEntry, sizeof(LogPageErrorInfoEntry_t));
            if ((gFormatBitMap != 0) || (gFormatCnt != 0))
            {
                pEntryBuf[count].lba = 0;
            }
        }
        else
        {
            break;
        }
        index = (!index)? (NVME_ERROR_LOG_ENTIRIES - 1) : (index - 1);
    }

    END_MULTI_CS(cSpinLockErrorInfoLog);

    return (cEcNoError);
}
#endif

//-----------------------------------------------------------------------------
/**
    @brief Build error info log entry

    @param[in]  isSpecificCmd     specific to a particular command or not
    @param[in]  isIoCmd           admin cmd or io cmd
    @param[in]  cmdId             hardware command identifier
    @param[in]  pSdbBuf           Status data buffer pointer
    @param[in]  error             error code

    @return none
**/
//-----------------------------------------------------------------------------
#if (((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 0)) || (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN))
void BuildErrorInfoLogEntry(bool isSpecificCmd, bool isIoCmd, uint32_t cmdId, NvmeSdb_t *pSdb, Error_t error)
{
    NvmeErrorLogInfoEntry_t *pErrorLogInfoEntry;
    DlinkEntry_t *pEntry;
    uint32_t maxErrorLogEntry = NVME_ERROR_LOG_ENTIRIES;
    ParameterErrorLocation_t paraErrLoc;
    uint64_t lba;
    uint32_t nsId;
    uint16_t cid = 0;

    Debug_Log(cLogNvme, cLogDebug, ("%s error = 0x%x\n", __FUNCTION__, error));

    if (isSpecificCmd)
    {
        if (isIoCmd)
        {
            #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
            HostCmd_t* pHcmd = HostProtocol_GetHostCmd(cmdId);
            //lba = MAKE_U64(pHcmd->lba_H, pHcmd->lba_L);
            nsId = pHcmd->xferEntry.nsId+1;
            cid  = pHcmd->cid;
            #endif
        }
        else
        {
            lba = 0;
            #if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 0))
            NvmeAdminCmd_t* pNvmeAdminCmd = NvmeCmd_GetAdminCmdPointer();
            nsId = pNvmeAdminCmd->NSID;
            #endif
        }

        //paraErrLoc.b.ByteLoc = gNvmeIfMgr.lastErrorByteOffset;
        //paraErrLoc.b.BitLoc = (gNvmeIfMgr.lastErrorBitOffset) & 0x7;
    }
    else
    {
        NvmeSdb_t sdb = {0};
        pSdb = &sdb;

        SetStatusFromErrorCode(pSdb, error);
        pSdb->SQID = 0xFFFF;
        pSdb->CID = 0xFFFF;
        lba = 0;
        nsId = U32_MAX;
        paraErrLoc.all = 0xFFFF;
    }

    BEGIN_MULTI_CS(cSpinLockErrorInfoLog);

    if (SYSINFO->d.LogInfo.d.LogError.lastErrorLogIndex == (NVME_ERROR_LOG_ENTIRIES-1))
    {
        SYSINFO->d.LogInfo.d.LogError.lastErrorLogIndex = 0;
    }
    else
    {
        SYSINFO->d.LogInfo.d.LogError.lastErrorLogIndex++;
    }

    if (SYSINFO->d.LogInfo.d.LogError.errorInfoEntryCount < NVME_ERROR_LOG_ENTIRIES)
    {
        SYSINFO->d.LogInfo.d.LogError.errorInfoEntryCount++;
    }

    Debug_Log(cLogNvme, cLogDebug, ("ErrorLogTotalCount(H) = 0x%x_%x errorInfoEntryCount = 0x%x lastErrorLogIndex = 0x%x\n",
        U64_TO_U32_H(SYSINFO->d.LogInfo.d.LogError.ErrorLogTotalCount),
        U64_TO_U32_L(SYSINFO->d.LogInfo.d.LogError.ErrorLogTotalCount),
        SYSINFO->d.LogInfo.d.LogError.errorInfoEntryCount,
        SYSINFO->d.LogInfo.d.LogError.lastErrorLogIndex));

    pErrorLogInfoEntry = &SYSINFO->d.LogInfo.d.LogError.ErrorLogEntry[SYSINFO->d.LogInfo.d.LogError.lastErrorLogIndex];
    MEM_CLR(pErrorLogInfoEntry, sizeof(NvmeErrorLogInfoEntry_t));
    SYSINFO->d.LogInfo.d.LogError.ErrorLogTotalCount++;

    // fill error log entry
    if (isIoCmd)
    {
        HostCmd_t* pHcmd = &gHostProMgr.gHostIoCmd[cmdId];
        pErrorLogInfoEntry->errorInformationLogEntry.errorCount = SYSINFO->d.LogInfo.d.LogError.ErrorLogTotalCount;
        pErrorLogInfoEntry->errorInformationLogEntry.submissionQueueID = GET_IO_SQID_FROM_INDEX(cmdId);;
        pErrorLogInfoEntry->errorInformationLogEntry.commandId = cid;
        pErrorLogInfoEntry->errorInformationLogEntry.statusField = (pSdb->DW3 >> 16) & 0xFFFF;
        pErrorLogInfoEntry->errorInformationLogEntry.paraErrLoc.all = paraErrLoc.all;
        pErrorLogInfoEntry->errorInformationLogEntry.lba = MAKE_U64(GET_IO_LBAH_FROM_INDEX(cmdId), GET_IO_LBAL_FROM_INDEX(cmdId));
        pErrorLogInfoEntry->errorInformationLogEntry.lba -= rNvmeController.namespaceInfo[nsId - 1].BLBA;

        pErrorLogInfoEntry->errorInformationLogEntry.nsId = nsId;
        pErrorLogInfoEntry->errorInformationLogEntry.commandSpecificInformation = pSdb->DW0;

    }
    else
    {
        pErrorLogInfoEntry->errorInformationLogEntry.errorCount = SYSINFO->d.LogInfo.d.LogError.ErrorLogTotalCount;
        pErrorLogInfoEntry->errorInformationLogEntry.submissionQueueID = (uint16_t)pSdb->SQID;
        pErrorLogInfoEntry->errorInformationLogEntry.commandId = (uint16_t)pSdb->CID;
        pErrorLogInfoEntry->errorInformationLogEntry.statusField = (pSdb->DW3 >> 16) & 0xFFFF;
        pErrorLogInfoEntry->errorInformationLogEntry.paraErrLoc.all = paraErrLoc.all;
        pErrorLogInfoEntry->errorInformationLogEntry.lba = lba;
        pErrorLogInfoEntry->errorInformationLogEntry.nsId = nsId;
        pErrorLogInfoEntry->errorInformationLogEntry.commandSpecificInformation = pSdb->DW0;
    }


    // telemetry using
    TimerTick_t tick = HalTimer_ReadGlobalTimerTick();
    pErrorLogInfoEntry->errorInformationLogEntry.Power_on_Sec  = HalTimer_GetElapsedTimeSec(tick);
    pErrorLogInfoEntry->errorInformationLogEntry.Power_on_cout = SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[0];

    END_MULTI_CS(cSpinLockErrorInfoLog);
}
#endif
