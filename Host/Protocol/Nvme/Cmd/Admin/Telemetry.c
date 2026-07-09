/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "string.h"
#include "SysTypes.h"
#include "stdio.h"
#include "SharedVarsSoc.h"
#include "Telemetry.h"
#include "ErrorCodes.h"
#include "NvmeGetLogPage.h"
#include "NvmeStatusCodes.h"
#include "NvmeIdentify.h"

#include "MemoryMapM7.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "FirmwareImage.h"
#include "FirmwareRevision.h"
#include "PersistentEventLog.h"
#include "DeviceProperty.h"
#include "NvmeSRSVendorCmd.h"
#include "NamingRule.h"
#include "DeviceTypes.h"
#include "FwConfig.h"
#include "NvmeAdminInc.h"
#include "HostAdminVar.h"
#include "CharIo.h"
#include "AdminProcessorIpc.h"
#include "MessageTypes.h"
#include "DebugDumpRecord.h"
#include "HostProtocol.h"
#include "HalNvmeBsrm.h"
#include "HalNvmeCsrm.h"
#include "TraceLog.h"
#include "TraceLogBlock.h"
#include "HalDram.h"
#include "FirmwareConfig.h"
//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
static uint32_t Int_Concat_Str(char* item, uint8_t* pBuffer, uint32_t Parameter);

/***Telemetry Host***/
static Error_t TelemetryHostSendMsg(HostAdminCmdCtx_t* pHostCmd, uint8_t* pTeleBuffer, uint32_t size, uint32_t offset);
void NvmeCmd_TelemetryHostCpl(IpcAdminStatusEntry_t* pMsg);
static void TelemetryFeature_Dump(uint8_t* pBuffer);
static void TelemetrySmartClear_Dump(uint8_t* pBuffer);
static void TelemetryErrorInfr_Dump(uint8_t* pBuffer);
static void TelemetryNS_Management(uint8_t* pBuffer);
static void Telemetry_WorkLoadLog (uint8_t* pBuf, uint32_t offset, bool isSend);
static void Telemetry_TraceLog (uint8_t* pBuf, uint32_t offset, uint32_t size, bool isSend);

/***Telemetry Controller***/
static void Telemetry_FillDfiReg(uint8_t* pBuf);
static void Telemetry_FillminiDump(uint8_t* pBuf, uint32_t offset);
static Error_t TelemetryCtrlSendMsg(HostAdminCmdCtx_t* pHostCmd, uint8_t* pTeleBuffer, uint32_t pageOffset);
void NvmeCmd_TelemetryCtrlCpl(IpcAdminStatusEntry_t* pMsg);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DRAM_DATA NvmeTelemetryMgr_t  gTelemetryMgr;
DRAM_DATA uint64_t gNGUID[32];
DRAM_DATA uint8_t  gSendTraceLogNum = 0;
DRAM_DATA uint32_t gPageOffset      = 0;
//-----------------------------------------------------------------------------
//-------- STCM Shared Variables
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//-------- DRAM Shared Variables
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------

extern NvmeRWLog_t gAdminNvmeRWlog;
extern HostAdminCmdCtx_t gMiAdminCmd[cMaxPortType];
//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @brief description for telemetry code
//!
//=============================================================================
//-----------------------------------------------------------------------------
/**
    One time initialization for telemetry
**/
//-----------------------------------------------------------------------------
void AplTelemetry_OneTimeInit(void)
{

    gTelemetryMgr.pTelemetryHostInitBuffer = (uint8_t *)DDR_AllocBuffer("Create Telemetry Host Buffer", TELHI_BUF_SIZE, 8);
    gTelemetryMgr.pTelemetryCtrlInitBuffer = (uint8_t *)DDR_AllocBuffer("Create Telemetry Ctrl Buffer", TELCI_BUF_SIZE, 8);

    MEM_CLR(gTelemetryMgr.pTelemetryHostInitBuffer, ALIGN_CEIL(TELHI_BUF_SIZE, 8));
    MEM_CLR(gTelemetryMgr.pTelemetryCtrlInitBuffer, ALIGN_CEIL(TELCI_BUF_SIZE, 8));

    smTeleCtrlBufAddr = (gTelemetryMgr.pTelemetryCtrlInitBuffer - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR);

    D_PRINTF("[Tel] Buf Init size:%x|%x\n", sizeof(gTelemetryMgr.pTelemetryHostInitBuffer), sizeof(gTelemetryMgr.pTelemetryCtrlInitBuffer));

}

//-----------------------------------------------------------------------------
//  ########################### Telemetry Host #############################
//-----------------------------------------------------------------------------
Error_t GetLogPageCmdSupportedTelemetryHost(HostAdminCmdCtx_t* pHostCmd, LogPageTelemetryHeader_t* pLogPage, NvmeAdminGetLogPageCommand_t* pCdb ,uint64_t transferSize, uint32_t funId, uint32_t NSID)
{
    NvmeAdminGetLogPageCommand_t* pNvmeAdminCmd     = NULL;
    LogPageTelemetryHeader_t*     pLogPageTelHeader = NULL;
    Error_t state = cEcNoError;
    uint32_t offset = 0;
    NvmeIdentifyController_t* pIdfy = &_nvmeIdentifyController;

    if (pHostCmd->miFlag)
    {
        uint8_t bufIndex = (pHostCmd->miXferType * cMaxPortType) + (pHostCmd->miCmdSlot);
        pNvmeAdminCmd = (NvmeAdminGetLogPageCommand_t *)&smMiAdmin64Byte[bufIndex];
    }
    else
    {
        pNvmeAdminCmd = (NvmeAdminGetLogPageCommand_t*)pHostCmd->adminCmd.ADW;
    }

    uint64_t logPageOffset = ((uint64_t)pNvmeAdminCmd->LPOU << 32) + (uint64_t)pNvmeAdminCmd->LPOL;

    if ((logPageOffset + transferSize) > TELHI_MAX_PAYLOADSIZE)
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if ((pNvmeAdminCmd->LPOL % TELEMETRY_DATABYTE_UNIT) || (transferSize % TELEMETRY_DATABYTE_UNIT))
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    // Get Telemetry Host Data
    uint8_t* pTelemetryBuffer = gTelemetryMgr.pTelemetryHostInitBuffer;

    if (pCdb->LSP & 0x1)
    {
        MEM_CLR(pTelemetryBuffer, TELHI_BUF_SIZE);

        gTelemetryMgr.gTeleCore_BitMap = 0;
        TelemetryHostSendMsg(pHostCmd, pTelemetryBuffer, transferSize, logPageOffset);

        // Telemetry Header
        pLogPageTelHeader                        = (LogPageTelemetryHeader_t*)pTelemetryBuffer;
        pLogPageTelHeader->LogPageId             = cLidTelemetryHostInit;
        pLogPageTelHeader->IEEE                  = _nvmeIdentifyController.IEEE;
        pLogPageTelHeader->Area1LastBlk          = TELHI_AREA1_SIZE / TELEMETRY_DATABYTE_UNIT;
        pLogPageTelHeader->Area2LastBlk          = pLogPageTelHeader->Area1LastBlk + ((TELHI_AREA2_SIZE + 511) / TELEMETRY_DATABYTE_UNIT);  // (area1Size+area2Size)/512
        pLogPageTelHeader->Area3LastBlk          = pLogPageTelHeader->Area2LastBlk + ((TELHI_AREA3_SIZE + 511) / TELEMETRY_DATABYTE_UNIT);  // (area1Size+area2Size+area3Size)/512
        pLogPageTelHeader->LogAvailable          = SYSINFO->d.LogInfo.d.LogTEL.dataAvailable;
        pLogPageTelHeader->Area4LastBlk          = pLogPageTelHeader->Area3LastBlk + ((TELHI_AREA4_SIZE + 511) / TELEMETRY_DATABYTE_UNIT);  // (area1Size+area2Size+area3Size+area4Size)/512;
        pLogPageTelHeader->LogGenerateCnt        = SYSINFO->d.LogInfo.d.LogTEL.dataGenerationNumber;

        pLogPageTelHeader->ReasonID.Version      = TEL_FORMAT_VERSION;
        pLogPageTelHeader->ReasonID.ErrBitmap    = smDebugDumpInfo.symbol;
        pLogPageTelHeader->ReasonID.OpMode       = smSrsVucInfo.operationMode;
        pLogPageTelHeader->ReasonID.PowerSec     = pwrOnHrs[0] * 60 * 60;

        /***** Area2 *****/
        // Feature Setting
        TelemetryFeature_Dump(pTelemetryBuffer + TELHI_FEATURE_OFFSET);

        // Error Information
        TelemetryErrorInfr_Dump(pTelemetryBuffer + TELHI_ERROR_INFO_OFFSET);

        // Identify Controller Data Structure
        IdentifyControllerData((NvmeIdentifyController_t *)(pTelemetryBuffer + TELHI_IDEN_CTRL_OFFSET), 0, NULL, funId);

        // Identify Namespace data structure (common)
        IdentifyNamespace((NvmeIdentifyNamespace_t *)(pTelemetryBuffer+ TELHI_IDEN_NS_OFFSET), NULL, funId, 0xFFFFFFFF);

        // Namespace Management Information
        TelemetryNS_Management(pTelemetryBuffer + TELHI_NS_MANAGE_OFFSET);

        /***** Area3 *****/
        // Work Load Log
        MEM_COPY(pTelemetryBuffer + TELHI_AREA3_OFFSET, (uint8_t*)HW_DDR_M7WORKLOADLOG_ADDR, HW_DDR_WORKLOADLOG_SIZE);

        // TraceLog in Dram
        MEM_COPY(pTelemetryBuffer + TELHI_TRACELOG_DRAM_OFFSET, (uint8_t *)HW_DDR_M7TRACELOG_ADDR, TELHI_TRACELOG_DRAM_SIZE);

        if (!gTelemetryMgr.gTeleCore_BitMap)
        {
            void* pLogPageArea = NULL;

            if  (logPageOffset >= TELHI_AREA4_OFFSET) pLogPageArea = (void *)(pTelemetryBuffer + TELHI_REMAIN_OFFSET);
            else                                      pLogPageArea = (void *)(pTelemetryBuffer + logPageOffset);

            return HostProtocol_TransferAdminData(pHostCmd, pLogPageArea, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);
        }
        else
        {
            pHostCmd->ctx.attr.b.overlapped |= TRUE;
            ADMIN_OVERLAP_REQ();
        }
    }
    else if ((pCdb->LID == cLidTelemetryHostInit) && (pCdb->LSP == 0x0))
    {
        void* pLogPageArea = NULL;
        // Telemetry Header
        pLogPageTelHeader                        = (LogPageTelemetryHeader_t*)pTelemetryBuffer;
        pLogPageTelHeader->LogPageId             = cLidTelemetryHostInit;
        pLogPageTelHeader->IEEE                  = _nvmeIdentifyController.IEEE;
        pLogPageTelHeader->ReasonID.Version      = TEL_FORMAT_VERSION;
        
        if (logPageOffset >= TELHI_AREA4_OFFSET)
        {
            pLogPageArea = (void *)(pTelemetryBuffer + TELHI_REMAIN_OFFSET);
            MEM_CLR(pLogPageArea, TELHI_REMAIN_SIZE);

            //TraceLog
            if ((logPageOffset >= TELHI_TRACELOG_SLOT0_OFFSET) && (logPageOffset < TELHI_WLL_NAND_OFFSET))
            {
                //Send Read TraceLog Request
                Telemetry_TraceLog(pTelemetryBuffer + TELHI_COPY_BUF_OFFSET, logPageOffset, TELHI_MAX_TRANSFER_SIZE + (16 * KBYTE), true);

                //Get Read TraceLog Response
                Telemetry_TraceLog(pTelemetryBuffer, logPageOffset, transferSize, false);
            }
            else //WLL
            {
                //Send Read WLL Request
                Telemetry_WorkLoadLog(pTelemetryBuffer, logPageOffset, true);

                //Check Read WLL Finish
                Telemetry_WorkLoadLog(pTelemetryBuffer, logPageOffset, true);
            }
        }
        else
        {
            pLogPageArea = (void *)(pTelemetryBuffer + logPageOffset);
        }

        return HostProtocol_TransferAdminData(pHostCmd, pLogPageArea, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);    // TODO:Need to support 64bit transfer size.
    }

    return (cEcNoError);
}

//-----------------------------------------------------------------------------
/**
    Telemetry Host Area 2
**/
//-----------------------------------------------------------------------------
static void TelemetryFeature_Dump(uint8_t* pBuffer)
{
    Tel_Feature_t* pTel_Feature = (Tel_Feature_t *)pBuffer;

    pTel_Feature->AsyncEventConfig   = currentFeatureValue.asynchronousEventConfiguration.value;
    pTel_Feature->OverTempThreshold  = currentFeatureValue.temperatureThreshold[0].TMPTH;
    pTel_Feature->UnderTempThreshold = currentFeatureValue.temperatureThreshold[1].TMPTH;
    pTel_Feature->NumberOfQueues     = currentFeatureValue.numberOfQueues[0].value;
    pTel_Feature->Timestamp          = smNvmeTimeStamp.all;

}

static void TelemetryErrorInfr_Dump(uint8_t* pBuffer)
{
    Tel_Error_t* pTelErr = (Tel_Error_t *)pBuffer;
    NvmeErrorLogInfoEntry_t *pErrorLogInfoEntry = NULL;
    uint32_t maxTelErrorEntry = TELHI_ERROR_SIZE / sizeof(Tel_Error_t);
    uint32_t Count = 0;

    BEGIN_MULTI_CS(cSpinLockErrorInfoLog);

    uint32_t index = SYSINFO->d.LogInfo.d.LogError.lastErrorLogIndex;

    for (Count = 0; Count < SYSINFO->d.LogInfo.d.LogError.errorInfoEntryCount; Count++)
    {
        pErrorLogInfoEntry = &SYSINFO->d.LogInfo.d.LogError.ErrorLogEntry[index];

        if (Count < maxTelErrorEntry)
        {
            (pTelErr + Count)->LBA         = pErrorLogInfoEntry->errorInformationLogEntry.lba;
            (pTelErr + Count)->Specific    = pErrorLogInfoEntry->errorInformationLogEntry.commandSpecificInformation;
            (pTelErr + Count)->PowerOnSec  = pErrorLogInfoEntry->errorInformationLogEntry.Power_on_Sec;
            (pTelErr + Count)->PowerOnCnt  = pErrorLogInfoEntry->errorInformationLogEntry.Power_on_cout;
            (pTelErr + Count)->NSID        = pErrorLogInfoEntry->errorInformationLogEntry.nsId;
            (pTelErr + Count)->SQID        = pErrorLogInfoEntry->errorInformationLogEntry.submissionQueueID;
            (pTelErr + Count)->CMDID       = pErrorLogInfoEntry->errorInformationLogEntry.commandId;
            (pTelErr + Count)->StatusField = pErrorLogInfoEntry->errorInformationLogEntry.statusField;
            (pTelErr + Count)->EQID        = pErrorLogInfoEntry->errorInformationLogEntry.paraErrLoc;
            (pTelErr + Count)->VSIA        = pErrorLogInfoEntry->errorInformationLogEntry.vendorSpecificInformationAvailable;
            (pTelErr + Count)->Error       = 0;
        }
        else
        {
            break;
        }

        index = (!index)? (NVME_ERROR_LOG_ENTIRIES - 1) : (index - 1);
    }

    END_MULTI_CS(cSpinLockErrorInfoLog);

    Debug_Log(cLogNvme, cLogInfo, ("%s maxTelErrorEntry = 0x%x Count = 0x%x\n", __FUNCTION__, maxTelErrorEntry, Count));
}

static void TelemetryNS_Management(uint8_t* pBuffer)
{
    DeviceProperty_t* pDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;
    uint64_t euiTemp;
    uint8_t  Index;

    uint16_t nsid0;
    Tel_NS_Infr_t *Tel_NS_Infr;
    Tel_NS_Infr = (Tel_NS_Infr_t *)(pBuffer + 64);

    for(nsid0 =0 ; nsid0 < SUP_NUM_OF_NAMESPACES ; nsid0++)
    {

        if (gNvmeIfMgr.NsMgr.ns[nsid0].Attach)
        {
            (Tel_NS_Infr+nsid0)->State = 2;
        }
        else if (gNvmeIfMgr.NsMgr.ns[nsid0].Create)
        {
            (Tel_NS_Infr+nsid0)->State = 1;
        }
        else
        {
            (Tel_NS_Infr+nsid0)->State = 0;
            continue;
        }

        for (Index = 0; Index < 8; Index++)
        {
            memcpy((U8*)&euiTemp+Index, &pDeviceproperty->productInfo.eui64.eui_64[7-Index], 1);
        }
        euiTemp += (nsid0);
        for (Index = 0; Index < 8; Index++)
        {
            memcpy((U8*)&(Tel_NS_Infr+nsid0)->NGUID_H+Index, (U8*)&euiTemp+7-Index, 1);
        }

		gNGUID[nsid0] = (Tel_NS_Infr+nsid0)->NGUID_H;

        (Tel_NS_Infr+nsid0)->NGUID_L     = 0;
        (Tel_NS_Infr+nsid0)->Capacity    = gNvmeIfMgr.NsMgr.ns[nsid0].NCAP;
        (Tel_NS_Infr+nsid0)->Utilization = (Tel_NS_Infr+nsid0)->Capacity;

        (Tel_NS_Infr+nsid0)->NVM_Capacity = (uint64_t)gNvmeIfMgr.NsMgr.ns[nsid0].NSZE << LOG2(_deviceDataFormatList[gNvmeIfMgr.NsMgr.ns[nsid0].LBAF].lbaDataSize);
        (Tel_NS_Infr+nsid0)->FLBAS = gNvmeIfMgr.NsMgr.ns[nsid0].LBAF;

    }

}

void Update_PCIe_CorErr_Sts(uint32_t aerStat)
{
    uint8_t  bitPos     = 0;
    uint32_t CorrErrSts = aerStat;

    for(bitPos = cRxErrSts; bitPos < cPCIeCorErrCnt; bitPos++)
    {
        if(CorrErrSts & BIT(bitPos))
        {
             switch(bitPos)
             {
                 case cRxErrSts:
                     gNvmeIfMgr.tele.num_RES++;
                     break;

                 case cBadTlpErrSts:
                     gNvmeIfMgr.tele.num_BTS++;
                     break;

                 case cBadDllpErrSts:
                     gNvmeIfMgr.tele.num_BDS++;
                     break;

                case cReplayNoRoleOverSts:
                     gNvmeIfMgr.tele.num_RRS++;
                     break;

                case cReplayTimeoutSts:
                     gNvmeIfMgr.tele.num_RTS++;
                     break;

                case cAdvisoryNonFatalErrSts:
                     break;

                case cCorrectedIntErrSts:
                     break;

                case cHeaderLogOverflowSts:
                     break;

                default:
                break;
             }
        }
    }

}

void Update_Telemetry_Rst_Info(HostResetMode_t resetType, uint8_t ioCheck)
{
    uint8_t  bootCheck  = FALSE;
    uint8_t  adminCheck = FALSE;
    uint32_t intCmdId;


    for (intCmdId = 0; intCmdId < ADMIN_MAX_INT_CMD_CNT; intCmdId++)
    {
        if(BA_TESTB_U32_L2M(gNvmeIfMgr.intCmdId, intCmdId))
        {
            adminCheck = TRUE;
        }
    }

    if(!gNvmeIfMgr.systemRdy)
    {
        bootCheck = TRUE;
    }

    if (resetType == cPcieWarmReset)
    {
        //Check IO Cmd in progress
        for(uint32_t i = 0; i < NUMBER_OF_HW_IO_CMD; i++)
        {
            if((HalNvme_BsrmIsCiabmSet(i))) //&& (HalNvme_CsrmGetCurrentCommandFid(i) == funId))
            {
                ioCheck = TRUE;
            }
        }
    }


    switch (resetType)
    {
        case cFunctionLevelReset:
            gNvmeIfMgr.tele.num_Func_Rst++;

            if(bootCheck)
            {
                gNvmeIfMgr.tele.num_Func_Rst_DuringBoot++;
            }

            if(adminCheck || ioCheck)
            {
                gNvmeIfMgr.tele.num_Func_Rst_DuringCmd++;
            }
            break;

        // Conventional reset
        // Warm Reset
        case cPcieWarmReset:
            gNvmeIfMgr.tele.num_Warm_Rst++;
            if(bootCheck)
            {
                gNvmeIfMgr.tele.num_Warm_Rst_DuringBoot++;
            }

            if(adminCheck || ioCheck)
            {
                gNvmeIfMgr.tele.num_Warm_Rst_DuringCmd++;
            }
            break;

        // Hot  Reset
        case cPcieLinkDownInterrupt:
            gNvmeIfMgr.tele.num_Hot_Rst++;
            if(bootCheck)
            {
                gNvmeIfMgr.tele.num_Hot_Rst_DuringBoot++;
            }

            if(adminCheck || ioCheck)
            {
                gNvmeIfMgr.tele.num_Hot_Rst_DuringCmd++;
            }
            break;

        default:
            break;
    }

}

//-----------------------------------------------------------------------------
/**
    Telemetry Host Area 3 and Area 4
**/
//-----------------------------------------------------------------------------
static void Telemetry_WorkLoadLog (uint8_t* pBuf, uint32_t offset, bool isSend)
{
    #if (WORKLOADLOG_ENABLE == TRUE)
        if (isSend)
        {
            LutMsg_t msg = {0};

            msg.hdr.b.opCode = cLutOpDebugFeature;
            msg.ipcParam[0]  = cOpWorkLoadLogRead;
            msg.ipcParam[1]  = (uint32_t)pBuf - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR;
            msg.ipcParam[2]  = offset;

            //Init WLL Read flag
            smDebugFeature.wllRdFinish = 0;

            HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&msg);
        }
        else
        {
            //Check WLL Read Finish
            if (offset >= TELHI_WLL_NAND_OFFSET)
            {
                bool bTimeout = false;
                Mrvl_WaitUntil(smDebugFeature.wllRdFinish, 5000000, &bTimeout);

                if (bTimeout)
                {
                    Debug_Log(cLogCommon, cLogError,("Read WLL Timeout\n"));
                }
            }
        }
    #endif
}

static void Telemetry_TraceLog (uint8_t* pBuf, uint32_t offset, uint32_t size, bool isSend)
{
    #if ((TRACELOG_SLOT0_ENABLE == TRUE) || (TRACELOG_SLOT1_ENABLE == TRUE))
        if (isSend)
        {
            extern NfInfo_t         gNfInfo;
            extern TracelogInfo_t*  pTracelogInfo;
            Error_t                 error;
            MsgTraceLog_t           traceLogMsg = {0};
            uint32_t                pageId      = 0;
            uint32_t                pageOfst    = 0;
            uint8_t                 slotId      = (offset >= TELHI_TRACELOG_SLOT1_OFFSET) ? 1 : 0;
            uint32_t                ofstStart   = (offset >= TELHI_TRACELOG_SLOT1_OFFSET) ? TELHI_TRACELOG_SLOT1_OFFSET : TELHI_TRACELOG_SLOT0_OFFSET;
            gPageOffset = 0;

            //Check Slot0 or Slot1
            if (offset >= TELHI_TRACELOG_SLOT0_OFFSET)
            {
                if (size > TELHI_MAX_TRANSFER_SIZE)
                {
                    gPageOffset = (offset - ofstStart) % (gNfInfo.sizePage);
                }
                pageId = (offset - ofstStart) / (gNfInfo.sizePage);
                traceLogMsg.rd.serialPageId = (slotId * SI_PARTITION_TLS0_COUNT * (uint32_t)(gNfInfo.numWl)) + pageId;
            }

            traceLogMsg.hdr.b.opCode    = cTraceLogRead;
            traceLogMsg.rd.bufferAddr   = (uint32_t)(pBuf - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR);
            traceLogMsg.rd.numberOfPage = size / (gNfInfo.sizePage);

            error = HostAdmin_SendTraceMsg(cAdEx_SqTraceLogRead, &traceLogMsg, sizeof(MsgTraceLog_t));

            gSendTraceLogNum++;

            Debug_Log(cLogCommon, cLogDebug,("[Tele TraceLog]ID:%d|Err:%x\n", traceLogMsg.rd.serialPageId, error));

        }
        else
        {
            void *pEntry = NULL;
            do
            {
                pEntry = HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cExAd_CqTraceLogRead], sizeof(MsgTraceLog_t));
                if (pEntry != NULL)
                {
                    Debug_Log(cLogCommon, cLogDebug,("Trace Log Finish|pageNum %d\n", ((MsgTraceLog_t *)pEntry)->rd.numberOfPage));
                    HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cExAd_CqTraceLogRead], sizeof(MsgTraceLog_t));
                    gSendTraceLogNum--;

                    // Copy TraceLog
                    if (((MsgTraceLog_t *)pEntry)->rd.numberOfPage > (TELHI_MAX_TRANSFER_SIZE / (16 * KBYTE)))
                    {
                        uint8_t* src   = pBuf + TELHI_COPY_BUF_OFFSET + gPageOffset;
                        uint8_t* dst   = pBuf + TELHI_REMAIN_OFFSET;
                        uint32_t size1 = 0;
                        uint32_t size2 = 0;

                        // Slot0 and Slot1 Junction
                        if (offset > TELHI_TRACELOG_SLOT0_OFFSET && (offset + size) > TELHI_TRACELOG_SLOT1_OFFSET && offset < TELHI_TRACELOG_SLOT1_OFFSET)
                        {
                            size1 = TELHI_TRACELOG_SLOT1_OFFSET - offset;
                            size2 = (offset + size) - TELHI_TRACELOG_SLOT1_OFFSET;

                            MEM_COPY(dst, src, size1);
                            MEM_COPY(dst + size1, pBuf + TELHI_SLOT1_FIRST_OFFSET, size2);
                            Debug_Log(cLogCommon, cLogInfo,("Slot0 Slot1 Junction|%d\n", ((MsgTraceLog_t *)pEntry)->rd.numberOfPage));
                        }
                        // Slot1 and WLL Junction
                        else if (offset > TELHI_TRACELOG_SLOT1_OFFSET && (offset + size) > TELHI_WLL_NAND_OFFSET && offset < TELHI_WLL_NAND_OFFSET)
                        {
                            size1 = TELHI_WLL_NAND_OFFSET - offset;
                            size2 = (offset + size) - TELHI_WLL_NAND_OFFSET;

                            MEM_COPY(dst, src, size1);
                            MEM_COPY(dst + size1, pBuf + TELHI_WLL_FIRST_OFFSET, size2);
                            Debug_Log(cLogCommon, cLogInfo,("Slot1 WLL Junction|%d\n", ((MsgTraceLog_t *)pEntry)->rd.numberOfPage));
                        }
                        // Other
                        else
                        {
                            MEM_COPY(dst, src, TELHI_MAX_TRANSFER_SIZE);
                        }
                    }
                }

            } while (gSendTraceLogNum);
        }
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Telemetry Host Send Msg
**/
//-----------------------------------------------------------------------------
static Error_t TelemetryHostSendMsg(HostAdminCmdCtx_t* pHostCmd, uint8_t* pTeleBuffer, uint32_t size, uint32_t offset)
{
    Error_t result = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry.opCode    = 0;
    ipcAdminCmdEntry.hostCmdId = pHostCmd->intCmdId;
    ipcAdminCmdEntry.pCallBack = (IpcCallback_t)(&NvmeCmd_TelemetryHostCpl);

    ipcAdminCmdEntry.isMiCmd                   = pHostCmd->miFlag;
    ipcAdminCmdEntry.internalOnly              = 1;
    ipcAdminCmdEntry.internal.opc              = cIpcOpcTelemetry;
    ipcAdminCmdEntry.internal.pageOffset       = offset;
    ipcAdminCmdEntry.internal.teleBufferAdr    = (uint8_t*)(pTeleBuffer - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR);

    //sent to Host (For Smart/Health Information Log)
    result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus,  (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    if (result != cEcNoError)
    {
        Debug_Log(cLogHost, cLogAllLevels, ("Error result:%d\n", result));
        return result;
    }
    gTelemetryMgr.gTeleCore_BitMap  |= (1 << Host_Bitmap);

    //sent to Lut (Work Load Log)
    ipcAdminCmdEntry.opCode          = cLutTelemetry;
    result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus,  (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    if (result != cEcNoError)
    {
        Debug_Log(cLogHost, cLogAllLevels, ("Error result:%d\n", result));
        return result;
    }
    gTelemetryMgr.gTeleCore_BitMap  |= (1 << Lut_Bitmap);

    // TraceLog (Read Slot0 First 128 KB)
    Telemetry_TraceLog((uint8_t *)(pTeleBuffer + TELHI_SLOT0_FIRST_OFFSET), TELHI_TRACELOG_SLOT0_OFFSET, TELHI_MAX_TRANSFER_SIZE, true);

    // TraceLog (Read Slot1 First 128 KB)
    Telemetry_TraceLog((uint8_t *)(pTeleBuffer + TELHI_SLOT1_FIRST_OFFSET), TELHI_TRACELOG_SLOT1_OFFSET, TELHI_MAX_TRANSFER_SIZE, true);

    // TraceLog (Offset > First 128 KB)
    if ((offset >= TELHI_TRACELOG_SLOT0_OFFSET) && (offset < TELHI_WLL_NAND_OFFSET))
    {
        Telemetry_TraceLog((uint8_t *)(pTeleBuffer + TELHI_COPY_BUF_OFFSET), offset, TELHI_MAX_TRANSFER_SIZE + (16 * KBYTE), true);
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Telemetry Host Complete
**/
//-----------------------------------------------------------------------------
void NvmeCmd_TelemetryHostCpl(IpcAdminStatusEntry_t* pMsg)
{
    void* pLogPage = NULL;
    uint8_t* pTelemetryBuffer = NULL;
    IpcAdminStatusEntry_t *pMsgTelemetry = (IpcAdminStatusEntry_t *)pMsg;
    HostAdminCmdCtx_t* pHostCmd = NULL;

    gTelemetryMgr.gTeleCore_BitMap &= ~(1<<(pMsgTelemetry->tel_Bitmap));
    D_PRINTF("[debug]gTeleCore_BitMap:%x\n", gTelemetryMgr.gTeleCore_BitMap);

    if (gTelemetryMgr.gTeleCore_BitMap != 0)
    {
        return;
    }

    if (pMsg->isMiCmd)
        pHostCmd = &gMiAdminCmd[gMiAdminXferType];
    else
        pHostCmd = &gHostAdminCmd[pMsgTelemetry->hostCmdId];

    NvmeAdminGetLogPageCommand_t* pNvmeAdminCmd = (NvmeAdminGetLogPageCommand_t*)pHostCmd->adminCmd.ADW;
    uint32_t logPageOffset = ((uint64_t)pNvmeAdminCmd->LPOU << 32) + (uint64_t)pNvmeAdminCmd->LPOL;
    uint64_t transferSize  = (((uint32_t)pNvmeAdminCmd->NUMDU << 16) + (uint32_t)pNvmeAdminCmd->NUMDL + 1) * sizeof(uint32_t); // convert to 1 based byte size
    pTelemetryBuffer = gTelemetryMgr.pTelemetryHostInitBuffer;

    // Smart Health Information
    pLogPage = (void *)(pTelemetryBuffer + TELHI_SMART_OFFSET);
    UpdateGetLogPageSmartHealthInformation((LogPageSmartHealthInfoEntry_t *)pLogPage, NULL, &transferSize);

    // Check TracLog
    void *pEntry = NULL;
    do
    {
        pEntry = HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cExAd_CqTraceLogRead], sizeof(MsgTraceLog_t));
        if (pEntry != NULL)
        {
            Debug_Log(cLogCommon, cLogDebug,("Trace Log Finish|pageNum %d\n", ((MsgTraceLog_t *)pEntry)->rd.numberOfPage));
            HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cExAd_CqTraceLogRead], sizeof(MsgTraceLog_t));
            gSendTraceLogNum--;

            // Copy TraceLog
            if (((MsgTraceLog_t *)pEntry)->rd.numberOfPage > (TELHI_MAX_TRANSFER_SIZE / (16 * KBYTE)))
            {
                uint8_t* src   = pTelemetryBuffer + TELHI_COPY_BUF_OFFSET + gPageOffset;
                uint8_t* dst   = pTelemetryBuffer + TELHI_REMAIN_OFFSET;
                uint32_t size1 = 0;
                uint32_t size2 = 0;

                // Slot0 and Slot1 Junction
                if (logPageOffset > TELHI_TRACELOG_SLOT0_OFFSET && (logPageOffset + transferSize) > TELHI_TRACELOG_SLOT1_OFFSET && logPageOffset < TELHI_TRACELOG_SLOT1_OFFSET)
                {
                    size1 = TELHI_TRACELOG_SLOT1_OFFSET    - logPageOffset;
                    size2 = (logPageOffset + transferSize) - TELHI_TRACELOG_SLOT1_OFFSET;

                    MEM_COPY(dst, src, size1);
                    MEM_COPY(dst + size1, pTelemetryBuffer + TELHI_SLOT1_FIRST_OFFSET, size2);
                }
                // Slot1 and WLL Junction
                else if (logPageOffset > TELHI_TRACELOG_SLOT1_OFFSET && (logPageOffset + transferSize) > TELHI_WLL_NAND_OFFSET && logPageOffset < TELHI_WLL_NAND_OFFSET)
                {
                    size1 = TELHI_WLL_NAND_OFFSET - logPageOffset;
                    size2 = (logPageOffset + transferSize) - TELHI_WLL_NAND_OFFSET;

                    MEM_COPY(dst, src, size1);
                    MEM_COPY(dst + size1, pTelemetryBuffer + TELHI_WLL_FIRST_OFFSET, size2);
                }
                // Other
                else
                {
                    MEM_COPY(dst, src, TELHI_MAX_TRANSFER_SIZE);
                }
            }
        }

    } while (gSendTraceLogNum);

    pHostCmd->ctx.attr.b.overlapped &= ~TRUE;
    ADMIN_OVERLAP_DONE();
    Debug_Log(cLogCommon, cLogInfo,(" Telemetry Host Done\n"));

    if  (logPageOffset >= TELHI_AREA4_OFFSET) pLogPage = (void *)(pTelemetryBuffer + TELHI_REMAIN_OFFSET);
    else                                      pLogPage = (void *)(pTelemetryBuffer + logPageOffset);

    HostProtocol_TransferAdminData(pHostCmd, pLogPage, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);
    if (pHostCmd->ctx.error)
    {
        NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);
        return;
    }
}

//-----------------------------------------------------------------------------
//  ########################### Telemetry Controller #############################
//-----------------------------------------------------------------------------
Error_t GetLogPageCmdSupportedTelemetryController(HostAdminCmdCtx_t* pHostCmd, LogPageTelemetryHeader_t* pLogPage, NvmeAdminGetLogPageCommand_t* pCdb ,uint64_t transferSize, uint32_t funId, uint32_t NSID)
{
    LogPageTelemetryHeader_t* pLogPageTelHeader = NULL;
    NvmeAdminGetLogPageCommand_t* pNvmeAdminCmd = (NvmeAdminGetLogPageCommand_t*)pHostCmd->adminCmd.ADW;

    uint64_t logPageOffset = ((uint64_t)pNvmeAdminCmd->LPOU << 32) + (uint64_t)pNvmeAdminCmd->LPOL;

    if ((logPageOffset + transferSize) > TELCI_MAX_PAYLOADSIZE)
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if ((pNvmeAdminCmd->LPOL % TELEMETRY_DATABYTE_UNIT) || (transferSize % TELEMETRY_DATABYTE_UNIT))
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    uint8_t* pTelemetryBuffer = gTelemetryMgr.pTelemetryCtrlInitBuffer;

    {
        gTelemetryMgr.gTeleCore_BitMap = 0;
        TelemetryCtrlSendMsg(pHostCmd, pTelemetryBuffer, logPageOffset);

        // Telemetry Header
        pLogPageTelHeader = (LogPageTelemetryHeader_t*)pTelemetryBuffer;
        pLogPageTelHeader->LogPageId             = cLidTelemetryControllerInit;
        pLogPageTelHeader->IEEE                  = _nvmeIdentifyController.IEEE;
        pLogPageTelHeader->Area1LastBlk          = TELCI_AREA1_SIZE / TELEMETRY_DATABYTE_UNIT; // area1Size/512
        pLogPageTelHeader->Area2LastBlk          = pLogPageTelHeader->Area1LastBlk + ((TELCI_AREA2_SIZE + 511) / TELEMETRY_DATABYTE_UNIT);  // (area1Size+area2Size)/512  // (area1Size + area2Size) / 512
        pLogPageTelHeader->Area3LastBlk          = pLogPageTelHeader->Area2LastBlk + ((TELCI_AREA3_SIZE + 511) / TELEMETRY_DATABYTE_UNIT);  // (area1Size+area2Size+area3Size)/512
        pLogPageTelHeader->Area4LastBlk          = pLogPageTelHeader->Area3LastBlk + ((TELCI_AREA4_SIZE + 511) / TELEMETRY_DATABYTE_UNIT);  // (area1Size + area2Size + area3Size + area4Size) / 512
        pLogPageTelHeader->LogAvailable          = SYSINFO->d.LogInfo.d.LogTEL.dataAvailable;
        pLogPageTelHeader->LogGenerateCnt        = SYSINFO->d.LogInfo.d.LogTEL.dataGenerationNumber;

        pLogPageTelHeader->ReasonID.Version      = TEL_FORMAT_VERSION;
        pLogPageTelHeader->ReasonID.ErrBitmap    = smDebugDumpInfo.symbol;
        pLogPageTelHeader->ReasonID.OpMode       = smSrsVucInfo.operationMode;
        pLogPageTelHeader->ReasonID.PowerSec     = pwrOnHrs[0] * 60 * 60;

        /***** Area1 *****/
        // DFI Data
        Telemetry_FillDfiReg(pTelemetryBuffer + TELCI_DFIDATA_OFFSET);

        /***** Area2 *****/
        // PLP Exception Dump
        MEM_COPY(pTelemetryBuffer + TELCI_PLP_EXCEPTION_OFFSET, (uint8_t *)HW_DDR_M7PLPEXDUMP_ADDR, TELCI_PLP_EXCEPTION_SIZE);

        /***** Area3 and Area4 *****/
        // MiniDump
        Telemetry_FillminiDump(pTelemetryBuffer + TELCI_MINIDUMP_OFFSET, logPageOffset);

        if (!gTelemetryMgr.gTeleCore_BitMap)
        {
            void* pLogPageArea = NULL;

            if  (logPageOffset >= TELCI_AREA4_OFFSET) pLogPageArea = (void *)(pTelemetryBuffer + TELCI_REMAIN_OFFSET);
            else                                      pLogPageArea = (void *)(pTelemetryBuffer + logPageOffset);

            return HostProtocol_TransferAdminData(pHostCmd, pLogPageArea, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);
        }
        else
        {
            pHostCmd->ctx.attr.b.overlapped |= TRUE;
            ADMIN_OVERLAP_REQ();
        }
    }

    return (cEcNoError);
}

//-----------------------------------------------------------------------------
/**
    @brief Telemetry Controller Area1
**/
//-----------------------------------------------------------------------------
static void Telemetry_FillDfiReg(uint8_t* pBuf)
{
    DFIData_t*        pDfiData = (DFIData_t *)pBuf;
    FirmwareConfig_t* pFwCfg   = FirmwareConfig_GetFirmwareConfigPtr(TRUE);

    MEM_CLR(pDfiData, sizeof(DFIData_t));

    pDfiData->clock = pFwCfg->ddrInfo.speed;
    MEM_COPY(pDfiData->vendor, pFwCfg->ddrInfo.vendor, sizeof(pFwCfg->ddrInfo.vendor));

    HalDram_GetAllDfiReg((void *)pDfiData);
}

//-----------------------------------------------------------------------------
/**
    @brief Telemetry Controller Area3
**/
//-----------------------------------------------------------------------------
static void Telemetry_FillminiDump(uint8_t* pBuf, uint32_t offset)
{
    // Read All Mini Dump
    DebugDump_MiniDumpNorRead((uint32_t)pBuf, SFH_ADDR(MINIDUMP), TELCI_MINIDUMP_SIZE, 0);

    // Check if Mini dump exit
    for (uint8_t idx = 0; idx < (TELCI_MINIDUMP_SIZE / HW_DDR_MINIDUMP_SIZE); idx++)
    {
        MiniDump_t* pMiniDump = (MiniDump_t *)(pBuf + (idx * HW_DDR_MINIDUMP_SIZE));

        if (pMiniDump->header.signature != MINIDUMP_SIGNATURE)
        {
            Debug_Log(cLogDebugDump, cLogError,("[Tele] No Minidump Data idx %d|Sign %x\n", idx, pMiniDump->header.signature));
            MEM_CLR((uint8_t *)pMiniDump, HW_DDR_MINIDUMP_SIZE);
        }
    }

}
//-----------------------------------------------------------------------------
/**
    @brief Telemetry Controller Send Msg
**/
//-----------------------------------------------------------------------------
static Error_t TelemetryCtrlSendMsg(HostAdminCmdCtx_t* pHostCmd, uint8_t* pTeleBuffer, uint32_t pageOffset)
{
    Error_t result = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry.opCode                    = 0;
    ipcAdminCmdEntry.hostCmdId                 = pHostCmd->intCmdId;
    ipcAdminCmdEntry.pCallBack                 = (IpcCallback_t)(&NvmeCmd_TelemetryCtrlCpl);
    ipcAdminCmdEntry.isMiCmd                   = pHostCmd->miFlag;
    ipcAdminCmdEntry.internalOnly              = 1;
    ipcAdminCmdEntry.internal.opc              = cIpcOpcTelemetryCtrl;
    ipcAdminCmdEntry.internal.pageOffset       = pageOffset;
    ipcAdminCmdEntry.internal.teleBufferAdr    = (uint8_t*)(pTeleBuffer - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR);
    ipcAdminCmdEntry.internal.badBlockTableAdr = (uint8_t*)(pTeleBuffer - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR + TELCI_BAD_BLOCK_OFFSET);

    //sent to Buff (For Bad Block Table)
    #if 0
    ipcAdminCmdEntry.opCode          = cBufferOpTelemetry;
    result = HostAdmin_SendIpcMessage(cAdBuff_SqAdminStatus,  (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    if(result != cEcNoError)
    {
        Debug_Log(cLogHost, cLogAllLevels, ("Error result:%d\n", result));
        return result;
    }
    gTelemetryMgr.gTeleCore_BitMap  |= (1 << Buff_Bitmap);
    #endif

    ///sent to C1C2 Lut_main (Debug Dump)
    ipcAdminCmdEntry.opCode         = cLutTelemetryCtrl;
    result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    if (result != cEcNoError)
    {
        Debug_Log(cLogHost, cLogAllLevels, ("Error result:%d\n", result));
        return result;
    }
    gTelemetryMgr.gTeleCore_BitMap |= (1 << Lut_CtrlBitmap);

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Telemetry Controller Complete
**/
//-----------------------------------------------------------------------------
void NvmeCmd_TelemetryCtrlCpl(IpcAdminStatusEntry_t* pMsg)
{
    void* pLogPage = NULL;
    uint8_t* pTelemetryBuffer = NULL;
    IpcAdminStatusEntry_t *pMsgTelemetry = (IpcAdminStatusEntry_t *)pMsg;
    HostAdminCmdCtx_t* pHostCmd;


    gTelemetryMgr.gTeleCore_BitMap &= ~(1<<(pMsgTelemetry->tel_Bitmap));
    D_PRINTF("[debug]gTeleCore_BitMap:%x\n", gTelemetryMgr.gTeleCore_BitMap);

    if (gTelemetryMgr.gTeleCore_BitMap != 0)
    {
        return;
    }

    if (pMsg->isMiCmd)
        pHostCmd = &gMiAdminCmd[gMiAdminXferType];
    else
        pHostCmd = &gHostAdminCmd[pMsgTelemetry->hostCmdId];

    NvmeAdminGetLogPageCommand_t* pNvmeAdminCmd = (NvmeAdminGetLogPageCommand_t*)pHostCmd->adminCmd.ADW;
    uint32_t logPageOffset = ((uint64_t)pNvmeAdminCmd->LPOU << 32) + (uint64_t)pNvmeAdminCmd->LPOL;
    uint64_t transferSize  = (((uint32_t)pNvmeAdminCmd->NUMDU << 16) + (uint32_t)pNvmeAdminCmd->NUMDL + 1) * sizeof(uint32_t); // convert to 1 based byte size
    pTelemetryBuffer       = gTelemetryMgr.pTelemetryCtrlInitBuffer;

    pHostCmd->ctx.attr.b.overlapped &= ~TRUE;
    ADMIN_OVERLAP_DONE();

    if  (logPageOffset >= TELCI_AREA4_OFFSET) pLogPage = (void *)(pTelemetryBuffer + TELCI_REMAIN_OFFSET);
    else                                      pLogPage = (void *)(pTelemetryBuffer + logPageOffset);

    HostProtocol_TransferAdminData(pHostCmd, pLogPage, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);    // TODO:Need to support 64bit transfer size.

    if (pHostCmd->ctx.error)
    {
        NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);
        return;
    }

    Debug_Log(cLogCommon, cLogInfo,(" Telemetry Ctrl Done|%x|%x\n", logPageOffset, transferSize));
}