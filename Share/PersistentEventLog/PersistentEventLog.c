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

#include "BuildPkg.h"
#include "SharedVarsSoc.h"
#include "HalTimer.h"
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
#include "NvmeStatusCodes.h"
#include "NamingRule.h"
#include "RegPcie.h"
#include "RegPciePfX2.h"
#include "NvmeGetLogPage.h"
#include "PersistentEventLog.h"
#include "Telemetry.h"
#include "NvmeIdentify.h"
#include "FirmwareConfig.h"
#include "FirmwareRevision.h"
#include "NvmeAdminDataTransfer.h"

#include "RegPciePhyTop.h"

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define PERS_SIZE_SMART             (sizeof(PersSmartEvent_t))
#define PERS_SIZE_FIRMWARE          (sizeof(PersFirmwareEvent_t))
#define PERS_SIZE_TIMESTAMP         (sizeof(PersTimeStampEvent_t))
#define PERS_SIZE_RESET             (sizeof(PersResetEvent_t))
#define PERS_SIZE_HARDWARE          (sizeof(PersHardwareEvent_t))
#define PERS_SIZE_NAMESPACE         (sizeof(PersNamespaceEvent_t))
#define PERS_SIZE_FORMAT_STR        (sizeof(PersFormatStrEvent_t))
#define PERS_SIZE_FORMAT_CPL        (sizeof(PersFormatCplEvent_t))
#define PERS_SIZE_SANITIZE_STR      (sizeof(PersSanitizeStrEvent_t))
#define PERS_SIZE_SANITIZE_CPL      (sizeof(PersSanitizeCplEvent_t))

#define PERS_SIZE_TELEMETRY         (sizeof(PersTelemetryEvent_t))
#define PERS_SIZE_THERMAL           (sizeof(PersThermalEvent_t))
#define PERS_SIZE_DEFAULT           (sizeof(PersDefaultEvent_t))

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
const NvmePersEvent_t cPersEvent[MAX_EVENT_CNT] =
{
    {0   , 0                      },
    {0x01, PERS_SIZE_SMART        },
    {0x01, PERS_SIZE_FIRMWARE     },
    {0x01, PERS_SIZE_TIMESTAMP    },
    {0x01, PERS_SIZE_RESET        },
    {0x01, PERS_SIZE_HARDWARE     },
    {0x01, PERS_SIZE_NAMESPACE    },
    {0x01, PERS_SIZE_FORMAT_STR   },
    {0x01, PERS_SIZE_FORMAT_CPL   },
    {0x01, PERS_SIZE_SANITIZE_STR },
    {0x01, PERS_SIZE_SANITIZE_CPL },
    {0   , 0                      },
    {0x01, PERS_SIZE_TELEMETRY    },
    {0x01, PERS_SIZE_THERMAL      },
};

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 0))
DRAM_DATA U32 gRstCycleCnt;
          PersEventLogReportingContext_t *pPelReportingContext;
DRAM_DATA U32 gSmartSnapshotCoreBmap;
#endif

#if (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
U8 gTemperatureWarnFlag = 0;
U8 gTemperatureCritFlag = 0;
#endif

//-----------------------------------------------------------------------------
//  Imported data prototype
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
#if CO_SUPPORT_LOGPAGE_SMART
extern Error_t Send_Smart_Ipcc(uint8_t smart_option, uint8_t rae);
#endif

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    Build Persistent Event Log Entry

**/
//-----------------------------------------------------------------------------
U8* BuildPelEntry(uint8_t eventType)
{
    PelEntry_t* pPelEntry;
    U8* pEntryData;
    U32 maxPelEntry = PEL_MAX_ENTRIES;

    if (SYSINFO->d.Header.d.SubHeader[cSiAreaPersEvtLog].d.dwValidTag != SI_TAG_PELS)
        return NULL;

    BEGIN_MULTI_CS(cSpinLockPelInfoLog);

    if (SYSINFO->d.LogInfo.d.LogPersistent.LastPelEntryIndex == (maxPelEntry-1))
    {
        SYSINFO->d.LogInfo.d.LogPersistent.LastPelEntryIndex = 0;
    }
    else
    {
        SYSINFO->d.LogInfo.d.LogPersistent.LastPelEntryIndex++;
    }

    if (SYSINFO->d.LogInfo.d.LogPersistent.PelEntryCount < maxPelEntry)
    {
        SYSINFO->d.LogInfo.d.LogPersistent.PelEntryCount++;
    }

    pPelEntry = &SYSINFO->d.LogInfo.d.LogPersistent.PelEntries[SYSINFO->d.LogInfo.d.LogPersistent.LastPelEntryIndex];
    pEntryData = pPelEntry->pEntryData;

    #if _CLUSTER_ != 2
    pEntryData = ((U8 *)((pPelEntry->pEntryData-HW_DDR_M7_ADDR) + HW_DDR_R8_ADDR));
    #endif
    MEM_CLR(pEntryData , PERS_SIZE_DEFAULT);

    pPelEntry->entrySize = cPersEvent[eventType].eventLength;

    //Debug_Log(cLogNvme, cLogInfo, ("%s eventType=0x%x PelEntryCount=0x%x pPelEntry=0x%x pEntryData=0x%x\n", __FUNCTION__, eventType, SYSINFO->d.LogInfo.d.LogPersistent.PelEntryCount, pPelEntry, pEntryData));
    END_MULTI_CS(cSpinLockPelInfoLog);

    return pEntryData;
}

//-----------------------------------------------------------------------------
/**
    Persistent Event Log - Event Header
**/
//-----------------------------------------------------------------------------
void UpdateEventHeader(uint8_t eventType, PersEventHeader_t* pHeader, uint8_t vendorLen)
{
    // Persistent event log event header
    pHeader->eventType                 = eventType;
    pHeader->eventTypeRev              = cPersEvent[eventType].revision;
    pHeader->eventHeaderLen            = sizeof(PersEventHeader_t) - 3;
    pHeader->EHAI_PortIdType           = 1;
    pHeader->controllerId              = 1;//NVME_PCIE_ID;
    if (!pHeader->eventTimeStamp)
    {
        pHeader->eventTimeStamp        = GetCurTimeStamp(0);
    }
    pHeader->vendorSpecificInfoLen     = vendorLen;
    pHeader->eventLength               = cPersEvent[eventType].eventLength - sizeof(PersEventHeader_t);
}

//-----------------------------------------------------------------------------
/**
    Persistent Event Log - NVM Subsystem Hardware Error Event (Event Type 05h)
**/
//-----------------------------------------------------------------------------
void  UpdatePersistentHardwareEvent(uint16_t errEventCode, void* pSdb)
{
    uint8_t  eventType = HARDWARE_ERROR;
    uint16_t eventLength = 0;
    uint32_t portId = ((NvmeSdb_t*)pSdb)->PID;

    if (rPciePhyTop[0].laneStatus0.b.PM_TXDCLK_PCLK_EN_LANE == false)
    {
        M_PRINTF("[PEL] Pclk0 disable\n");
        return; 
    }
    PersHardwareEvent_t* pEvent = (PersHardwareEvent_t *)BuildPelEntry(eventType);
    if (pEvent == NULL)
        return;
    PersEventHeader_t* pHeader = (PersEventHeader_t*)pEvent;

    MEM_CLR(pEvent, cPersEvent[eventType].eventLength);

    M_PRINTF("[PEL] HW event:%x \n", errEventCode);
    // Persistent event log event data
    switch(errEventCode)
    {
        case cPCIE_CORR:
        case cPCIE_UNC_NON_FATAL:
        case cPCIE_UNC_FATAL:
            pEvent->pcie.deviceStat = (U16)((portId == cPciePort0) ? (rPciePfX4.pciePfX4DeviceControlDeviceStatus.all >> 16) : (rPciePfX2.pciePfX2DeviceControlDeviceStatus.all >> 16));
            pEvent->pcie.aerSupported = TRUE;
            if (errEventCode == cPCIE_CORR)
            {
                pEvent->pcie.aerStat[0] = ((portId == cPciePort0) ? (rPciePfX4.pciePfX4CorrErrStatusOff.all) : (rPciePfX2.pciePfX2CorrErrStatusOff.all));
                pEvent->pcie.aerMask[0] = ((portId == cPciePort0) ? (rPciePfX4.pciePfX4CorrErrMaskOff.all) : (rPciePfX2.pciePfX2CorrErrMaskOff.all));
            }
            else
            {
                pEvent->pcie.aerStat[0] = ((portId == cPciePort0) ? (rPciePfX4.pciePfX4UncorrErrStatusOff.all) : (rPciePfX2.pciePfX2UncorrErrStatusOff.all));
                pEvent->pcie.aerMask[0] = ((portId == cPciePort0) ? (rPciePfX4.pciePfX4UncorrErrMaskOff.all) : (rPciePfX2.pciePfX2UncorrErrMaskOff.all));
            }
            MEM_COPY(pEvent->pcie.aerHeader, (uint8_t*)((portId == cPciePort0) ? (rPciePfX4.pciePfX4HdrLog0Off) : (rPciePfX2.pciePfX2HdrLog0Off)), 16);
            MEM_COPY(pEvent->pcie.aerTLP, (uint8_t*)((portId == cPciePort0) ? (rPciePfX4.pciePfX4TlpPrefixLog1Off) : (rPciePfX2.pciePfX2TlpPrefixLog1Off)), 16);
            eventLength = sizeof(pEvent->pcie);
            break;

        case cPCIE_LINK_STS:
            pEvent->link.linkStat = rPciePfX4.pciePfX4LinkControlLinkStatus.all >> 16;
            eventLength = sizeof(pEvent->link);
            Debug_Log(cLogNvme, cLogInfo, ("[PER]LINK_STS:%x \n", pEvent->link.linkStat));
            break;

        case cCRITICAL_WARN:
            //gSmartWarnUpdateEnable = ENABLE;
            //CriticalWarningUpdate();
            pEvent->hardwareErrorInfo[0] = SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn;
            eventLength = 1;
            break;
/*
        case cENDURANCE_WARN:
            eventLength = 4;
            break;
*/
        case cUNSAFE_SHN:
            eventLength = 16;
            MEM_COPY(pEvent->hardwareErrorInfo, (uint8_t*)SYSINFO->d.LogInfo.d.LogSmart.unsafePwrCycCnt, eventLength);
            break;

        case cMEDIA_STS:  //completion queue entry
            eventLength = sizeof(NvmeSdb_t);
            MEM_COPY(pEvent->hardwareErrorInfo, (uint8_t*)pSdb, eventLength);
            break;

        case cPCIE_LINK_NOT_ACT:
        case cCNT_FATAL:
            break;

        default:
            Debug_Log(cLogNvme, cLogError, ("Unknown Hardware Error Event\n"));
            break;
    }
    pEvent->hardwareErrorEventCode = errEventCode;

    // Debug_Log(cLogNvme, cLogInfo, ("[PEL] HW type:%1x, ErrorCode:%x\n", eventType, errEventCode));
    UpdateEventHeader(eventType, pHeader, sizeof(pEvent->vendorInfo));
    pEvent->header.eventLength = sizeof(pEvent->vendorInfo) + 4 + eventLength;

}

#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 0))
//-----------------------------------------------------------------------------
/**
    Initialize Persistent Event Log List

**/
//-----------------------------------------------------------------------------
void InitPersistentEventLogList(void)
{
    U32 maxPelEntry = PEL_MAX_ENTRIES;
    PersDefaultEvent_t* pPelData = (PersDefaultEvent_t *)SYSINFO->d.PersEvtLog.all;

    pPelReportingContext = (PersEventLogReportingContext_t*)DDR_AllocBuffer("pPelReport", sizeof(tSI_PAYLOAD_PELS), 8);
    MEM_CLR(pPelReportingContext, ALIGN_CEIL(sizeof(tSI_PAYLOAD_PELS), 8));

    if (SYSINFO->d.Header.d.SubHeader[cSiAreaPersEvtLog].d.dwValidTag != SI_TAG_PELS)
    {
        MEM_CLR(&(SYSINFO->d.LogInfo.d.LogPersistent), sizeof(tPEL_LOG));
        MEM_CLR(&(SYSINFO->d.PersEvtLog), sizeof(tSI_PAYLOAD_PELS));
        //DlInit(&(SYSINFO->d.LogInfo.d.LogPersistent.PelEntryList));

        Debug_Log(cLogNvme, cLogInfo, ("%s\n", __FUNCTION__));

        for (int i = 0; i < maxPelEntry; i++)
        {
            SYSINFO->d.LogInfo.d.LogPersistent.PelEntries[i].pEntryData = (U8 *)(pPelData+i);
        }

        SYSINFO->d.Header.d.SubHeader[cSiAreaPersEvtLog].d.dwValidTag = SI_TAG_PELS;
    }
}
#if 0
//-----------------------------------------------------------------------------
/**
    Read persistent event log reporting context
**/
//-----------------------------------------------------------------------------
Error_t ReadPelReportingContext(void* pLogPage, void* pPelReportingCont, NvmeAdminGetLogPageCommand_t* pCdb)
{
    PelEntry_t *pPelEntry;
    DlinkEntry_t *pEntry = NULL;
    uint16_t eventLength = 0;
    uint64_t totalLogLength = sizeof(PersEventLogHeader_t);
    PersEventLogReportingContext_t* pPelRC = (PersEventLogReportingContext_t*)pPelReportingCont;
    uint64_t logPageOffset = MAKE_U64(pCdb->LPOU, pCdb->LPOL);

    //Debug_Log(cLogNvme, cLogInfo, ("%s\n", __FUNCTION__));

    MEM_COPY((uint8_t*)pLogPage, (uint8_t*)(&(pPelRC->pelHeader)), totalLogLength);

    if (!DlIsEmpty(&pPelRC->pelEventList))
    {
        DL_FOR_EACH(pEntry, &pPelRC->pelEventList)
        {
            pPelEntry = STR_PTR_FROM_MEMBER(pEntry, PelEntry_t, dlink);
            eventLength = (((PersEventHeader_t*)pPelEntry->pEntryData)->eventLength + sizeof(PersEventHeader_t));

            MEM_COPY((uint8_t*)pLogPage + totalLogLength, (uint8_t*)(pPelEntry->pEntryData), eventLength);

            totalLogLength += eventLength;
            //Debug_Log(cLogNvme, cLogInfo, ("[PEL ] ReadPel Length=0x%x\n", U64_TO_U32_L(totalLogLength)));
        }
        Debug_Log(cLogNvme, cLogInfo, ("[PEL ] ReadPel Length=0x%x\n", U64_TO_U32_L(totalLogLength)));

        if (logPageOffset > totalLogLength)
        {
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
    }
    else
    {
        Debug_Log(cLogNvme, cLogInfo, ("[PEL ] ReadPel DL Empty!!\n"));
        return cEcError;
    }

    return cEcNoError;
}
#endif
//-----------------------------------------------------------------------------
/**
    Establish a persistent event log reporting context
**/
//-----------------------------------------------------------------------------
Error_t EstablishPelReportingContext(void* pPelReportingCont)
{
    PelEntry_t *pPelEntry;
    DlinkEntry_t *pEntry = NULL;
    uint16_t eventLength;
    uint64_t totalLogLength = sizeof(PersEventLogHeader_t);
    //Debug_Log(cLogNvme, cLogInfo, ("%s\n", __FUNCTION__));

    BEGIN_MULTI_CS(cSpinLockPelInfoLog);

    PersEventLogReportingContext_t* pPelRC = (PersEventLogReportingContext_t*)pPelReportingCont;
    MEM_CLR(pPelRC, sizeof(PersEventLogReportingContext_t));
    //DlInit(&(pPelRC->pelEventList));

    pPelRC->pelHeader.logID                     = 0x0D;
    pPelRC->pelHeader.totalLogLength = sizeof(PersEventLogHeader_t);
    pPelRC->pelHeader.totalNumEvent = 0;
    #if (NVME_MAJOR_VER_NUM == 2)
    pPelRC->pelHeader.logRevision               = 0x03;
    #else
    pPelRC->pelHeader.logRevision               = 0x01;
    #endif
    pPelRC->pelHeader.logHeaderLength           = 0x01EC;   // The total length of the log header in bytes is the value in this field plus 20. 512-20 = 492 = 0x1EC
    pPelRC->pelHeader.pciVendorID               = PCI_VENDOR_ID;
    pPelRC->pelHeader.pciSubsystemVendorID      = PCI_SUBSYS_VENDOR_ID;
    pPelRC->pelHeader.eventBitmap.bitmap.all    = PERS_SUPPORT_EVENT;

    #if CO_SUPPORT_NAMESPACE_MANAGEMENT
    pPelRC->pelHeader.eventBitmap.bitmap.all   |= PERS_SUPPORT_NAMESPACE;
    #endif

    #if CO_SUPPORT_SANITIZE
    pPelRC->pelHeader.eventBitmap.bitmap.all   |= (PERS_SUPPORT_SANITIZE_STR | PERS_SUPPORT_SANITIZE_CPL);
    #endif

    pPelRC->pelHeader.timeStamp                 = GetCurTimeStamp(0);
    pPelRC->pelHeader.powerOnHours[0]           = pwrOnHrs[0];
    pPelRC->pelHeader.powerOnHours[1]           = pwrOnHrs[1];
    pPelRC->pelHeader.powerCycleCount           = SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[0];

    MEM_COPY(pPelRC->pelHeader.serialNumber, (void*)_nvmeIdentifyController.SN, NVME_ID_BYTEMAX_SERIALNUMBER);
    MEM_COPY(pPelRC->pelHeader.modelNumber, (void*)_nvmeIdentifyController.MN, 40);
    MEM_COPY(pPelRC->pelHeader.subNQN, (void*)_nvmeIdentifyController.SUBNQN, 256);

    if (SYSINFO->d.LogInfo.d.PEL_LastPelEntryIndex != SYSINFO->d.LogInfo.d.LogPersistent.LastPelEntryIndex)
    {
        SYSINFO->d.LogInfo.d.PEL_Generation_Num++;
        SYSINFO->d.LogInfo.d.PEL_LastPelEntryIndex = SYSINFO->d.LogInfo.d.LogPersistent.LastPelEntryIndex;
    }
    pPelRC->pelHeader.generationNumber = SYSINFO->d.LogInfo.d.PEL_Generation_Num;

    uint32_t index = SYSINFO->d.LogInfo.d.LogPersistent.LastPelEntryIndex;

    Debug_Log(cLogNvme, cLogInfo, ("[PEL ] LastPelEntryIndex:%x, PelEntryCount:%x \n", index,
        SYSINFO->d.LogInfo.d.LogPersistent.PelEntryCount));

    PersEventHeader_t* pPelEvent;

    for (int i = 0; i < SYSINFO->d.LogInfo.d.LogPersistent.PelEntryCount; i++)
    {
        pPelEntry = &SYSINFO->d.LogInfo.d.LogPersistent.PelEntries[index];

        eventLength = (((PersEventHeader_t*)pPelEntry->pEntryData)->eventLength + sizeof(PersEventHeader_t));
        pPelEvent   = (PersEventHeader_t*)pPelEntry->pEntryData;
		
        if (pPelEvent->eventType == 0)
        {
            Debug_Log(cLogNvme, cLogInfo, ("[PEL ] eventLength:%2x\n", eventLength));
            index = (!index)? (PEL_MAX_ENTRIES - 1) : (index - 1);
            continue;
        }

        MEM_COPY((uint8_t*)pPelReportingCont + totalLogLength, (uint8_t*)(pPelEntry->pEntryData), eventLength);
        totalLogLength += eventLength;

        pPelRC->pelHeader.totalNumEvent = pPelRC->pelHeader.totalNumEvent + 1;
        pPelRC->pelHeader.totalLogLength += eventLength;
        index = (!index)? (PEL_MAX_ENTRIES - 1) : (index - 1);
        if (i < 10)
		{
	        Debug_Log(cLogNvme, cLogInfo, ("[PEL ] Type:%2x, Time:%x_%x, Data:%x, Len:%2x\n", 
	            pPelEvent->eventType , HIGH32(pPelEvent->eventTimeStamp), LOW32(pPelEvent->eventTimeStamp), 
	            *((U32 *)pPelEvent + 8), pPelEvent->eventLength));
        }
    }
    Debug_Log(cLogNvme, cLogInfo, ("[PEL ]   NumEvent:%x  Length:%x Max:%x GenNUM:%x\n", pPelRC->pelHeader.totalNumEvent, 
        U64_TO_U32_L(pPelRC->pelHeader.totalLogLength), PEL_MAX_ENTRIES, SYSINFO->d.LogInfo.d.PEL_Generation_Num));

    END_MULTI_CS(cSpinLockPelInfoLog);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Get log page - Persistent Event Log (Log Identifier 0Dh)

    @param[in]  pLogPage   log page buffer pointer
**/
//-----------------------------------------------------------------------------
Error_t GetLogPagePersistentEventLog(HostAdminCmdCtx_t* pHostCmd, void* pLogPage, NvmeAdminGetLogPageCommand_t* pCdb, uint64_t transferSize)
{
    uint64_t logPageOffset = MAKE_U64(pCdb->LPOU, pCdb->LPOL);

    switch(pCdb->LSP)
    {
        case READ_LOG_DATA:
            Debug_Log(cLogNvme, cLogInfo, ("[PEL ] Read Log Data\n"));
            // Check if the persistent event log reporting context already existed
            if (pPelReportingContext->pelHeader.logID == 0x0D)
            {
                //if ((logPageOffset > gPelReportingContext.pelHeader.totalLogLength) || ((logPageOffset + transferSize) >= PEL_REPORTING_CONTEXT_SIZE))
                if ((logPageOffset + transferSize) > SI_PAYLOAD_SIZE_PELS)
                {
                    return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                }
                else
                {
                    // Return persistent event log page data starting at the address indicated by the LPOU field and the LPOL field in the Get Log Page command
                    //if (ReadPelReportingContext(pLogPage, pPelReportingContext, pCdb))
                    if (logPageOffset > pPelReportingContext->pelHeader.totalLogLength)
                    {
                        Debug_Log(cLogNvme, cLogDebug, ("[PEL ] Read Context fail.\n"));
                        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    }
                }
            }
            else
            {
                // If the controller does not have a persistent event log reporting context, then the controller shall abort the command with a status code of Command Sequence Error
                return Nvme_MakeGenericCommandErrorCode(cCommandSequenceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        case ESTABLISH_CONTEXT:
        case ESTABLISH_CONTEXT_512B:
            Debug_Log(cLogNvme, cLogInfo, ("[PEL ] Establish Context and Read Log Data\n"));
            // Check if the persistent event log reporting context already existed
            if (pPelReportingContext->pelHeader.logID == 0x0D)
            {
                if (pCdb->LSP == ESTABLISH_CONTEXT)
                {
                    // If a persistent event log reporting context already exists, then the controller shall abort the command with a status code of Command Sequence Error
                    return Nvme_MakeGenericCommandErrorCode(cCommandSequenceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                }
                else
                {
                    logPageOffset = 0;
                    transferSize  = 512;
                    pPelReportingContext->pelHeader.RCA_RCE = TRUE;
                    if (pHostCmd->miFlag)
                    {
                        pPelReportingContext->pelHeader.RCA_RCPIT = 2;
                        pPelReportingContext->pelHeader.RCA_RCPID = 1;  //?
                    }
                    else
                    {
                        pPelReportingContext->pelHeader.RCA_RCPIT = 1;
                        pPelReportingContext->pelHeader.RCA_RCPID = 0;
                    }
                }
            }
            else
            {
                // Establish a persistent event log reporting context to store information describing the persistent event log data to be reported and track persistent event log page data accesses
                if (EstablishPelReportingContext(pPelReportingContext))
                {
                    Debug_Log(cLogNvme, cLogDebug, ("[PEL ] Establish Context fail.\n"));
                    return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                }
                else
                {
                    Debug_Log(cLogNvme, cLogInfo, ("[PEL ] totalNumEvent:%x  Length:%x\n", pPelReportingContext->pelHeader.totalNumEvent, U64_TO_U32_L(pPelReportingContext->pelHeader.totalLogLength)));

                    if (pCdb->LSP == ESTABLISH_CONTEXT)
                    {
                        // After establishing a persistent event log reporting context the controller shall return persistent event log page data starting at the address indicated by the LPOU field and the LPOL field in the Get Log Page command
                        //if ((logPageOffset > gPelReportingContext.pelHeader.totalLogLength) || ((logPageOffset + transferSize) >= PEL_REPORTING_CONTEXT_SIZE))
                        if ((logPageOffset + transferSize) > SI_PAYLOAD_SIZE_PELS)
                        {
                            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                        }
                        else
                        {
                            // Return persistent event log page data starting at the address indicated by the LPOU field and the LPOL field in the Get Log Page command
                            //if (ReadPelReportingContext(pLogPage, pPelReportingContext, pCdb))
                            if (logPageOffset > pPelReportingContext->pelHeader.totalLogLength)
                            {
                                Debug_Log(cLogNvme, cLogDebug, ("[PEL ] Read Context fail.\n"));
                                return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                            }
                        }
                    }
                    else
                    {
                        logPageOffset = 0;
                        transferSize  = 512;
                        //MEM_COPY((uint8_t*)pLogPage, (uint8_t*)(pPelReportingContext), 512);
                    }
                }
            }
            break;
        case  RELEASE_CONTEXT:
            Debug_Log(cLogNvme, cLogInfo, ("[PEL] Release Context:%d\n", sizeof(PersEventLogReportingContext_t)));
            MEM_CLR(pPelReportingContext, sizeof(tSI_PAYLOAD_PELS));
            break;
        default:
            Debug_Log(cLogNvme, cLogInfo, ("[PEL] Not support logSpecific\n"));
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if (pHostCmd->ctx.error == cEcNoError)
    {
        void* pLogPageArea = (void *)(pPelReportingContext) + logPageOffset;
        if ((logPageOffset + transferSize) > sizeof(PersEventLogReportingContext_t))
        {
            transferSize = sizeof(PersEventLogReportingContext_t) - logPageOffset;
        }
        HostProtocol_TransferAdminData(pHostCmd, pLogPageArea, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);    // TODO:Need to support 64bit transfer size.
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Persistent SMART Log Snapshot Event Handle
**/
//-----------------------------------------------------------------------------
void PersistentSmartEventHandle(void)
{
    static uint64_t sSmartSnapshot = 0;
    uint32_t        persLogSmartTime = smSrsVucInfo.persLogSmartIntTime;

    if (!sSmartSnapshot)
    {
        sSmartSnapshot = (pwrOnHrs[0] * 3600 + pwrOnSec) + (persLogSmartTime * 60);
    }

    if ((pwrOnHrs[0] * 3600 + pwrOnSec) >= sSmartSnapshot)
    {
        sSmartSnapshot += (persLogSmartTime * 60);
        Debug_Log(cLogNvme, cLogInfo,("%s persLogSmartIntTime=0x%x\n", __FUNCTION__, persLogSmartTime));
        #if CO_SUPPORT_LOGPAGE_SMART
        Send_Smart_Ipcc(SMART_SNAPSHOT, 1);
        #endif
    }
}

//-----------------------------------------------------------------------------
/**
    Persistent Event Log - SMART / Health Log Snapshot Event (Event Type 01h)
**/
//-----------------------------------------------------------------------------
void UpdatePersistentSmartEvent(IpcAdminStatusEntry_t* pHcmdMsg)
{
    uint8_t   eventType  = SMART;
    MsgSmart2Admin* pMsg = (MsgSmart2Admin *)pHcmdMsg;
    
    gSmartSnapshotCoreBmap &= ~BIT(pMsg->smart_Bitmap);

    if(gSmartSnapshotCoreBmap != 0)
    {
        return;
    }

    PersSmartEvent_t* pEvent = (PersSmartEvent_t *)BuildPelEntry(eventType);
    if (pEvent == NULL)
        return;
    
    PersEventHeader_t* pEventHeader = (PersEventHeader_t*)pEvent;

    MEM_CLR(pEvent, cPersEvent[eventType].eventLength);

    // Persistent event log event data
    UpdateGetLogPageSmartHealthInformation((LogPageSmartHealthInfoEntry_t *)pEvent->smartSnapshot, NULL, NULL);

    Debug_Log(cLogNvme, cLogInfo, ("[PEL] Smart type:%1x\n", eventType));
    UpdateEventHeader(eventType, pEventHeader, sizeof(pEvent->vendorInfo));
}

//-----------------------------------------------------------------------------
/**
    Persistent Event Log - Firmware Event (Event Type 02h)
**/
//-----------------------------------------------------------------------------
void  UpdatePersistentFirmwareEvent(uint8_t fs, uint8_t commitAct, uint32_t errCode)
{
    uint8_t   eventType    = FIRMWARE_COMMIT;

    PersFirmwareEvent_t* pEvent = (PersFirmwareEvent_t *)BuildPelEntry(eventType);
    if (pEvent == NULL)
        return;
    PersEventHeader_t* pHeader = (PersEventHeader_t*)pEvent;

    uint8_t   statusReturned, statusCodeType;
    uint8_t   newFw[NVME_ID_BYTEMAX_FWREVISION];

    MEM_CLR(pEvent, cPersEvent[eventType].eventLength);

    // Get New Download FW Name
    //capNumber = gCapacityMap[_OP_][gCapacityIndex].CapacityChar;
    MEM_SET(newFw, ' ', NVME_ID_BYTEMAX_FWREVISION);

    if (!errCode)
    {
        MEM_COPY(&newFw[0], &SYSINFO->d.MiscData.d.FwSlot.slotCfg[fs].fwRevision[0], (NVME_ID_BYTEMAX_FWREVISION - 1));

        SYSINFO->d.LogInfo.d.LogFlags.fwActFlag = TRUE; // Persistent Hardware Error Event
    }
    else
    {
        MEM_COPY(&newFw[0], &SSSTcFWRevision[0], NVME_ID_BYTEMAX_FWREVISION);
    }

    // Persistent event log event data
    if ((!errCode) && (commitAct == FW_CA3_REPLACE_IMMED_ACT))
    {
        MEM_COPY(pEvent->oldFirmwareRev, SYSINFO->d.LogInfo.d.LogFAH.Fah_Entry[SYSINFO->d.LogInfo.d.LogFAH.currHead].preFw, NVME_ID_BYTEMAX_FWREVISION);
    }
    else
    {
        MEM_COPY(pEvent->oldFirmwareRev, &SSSTcFWRevision[0], NVME_ID_BYTEMAX_FWREVISION);
    }

    MEM_COPY(pEvent->newFirmwareRev, &newFw[0],            NVME_ID_BYTEMAX_FWREVISION);
    pEvent->commitAction              = commitAct;
    pEvent->firmwareSlot              = fs;
    pEvent->statusCodeType            = errCode >> 8 & 0x07;
    pEvent->statusReturned            = errCode & 0xFF;

    Debug_Log(cLogNvme, cLogDebug, ("[PEL] Firmware type:%1x, fs:%x, errCode:%x\n", eventType, fs, errCode));
    UpdateEventHeader(eventType, pHeader, sizeof(pEvent->vendorInfo));
}

//-----------------------------------------------------------------------------
/**
    Persistent Event Log - Timestamp Change Event (Event Type 03h)
**/
//-----------------------------------------------------------------------------
void  UpdatePersistentTimestampEvent(uint64_t preTimestamp)
{
    uint8_t   eventType    = TIME_CHANGE;

    PersTimeStampEvent_t* pEvent = (PersTimeStampEvent_t *)BuildPelEntry(eventType);
    if (pEvent == NULL)
        return;
    PersEventHeader_t* pEventHeader = (PersEventHeader_t*)pEvent;

    MEM_CLR(pEvent, cPersEvent[eventType].eventLength);

    // Persistent event log event data
    pEvent->preTimestamp = preTimestamp;
    pEvent->milliSeconds = HalTimer_GetElapsedTimeMsec(gRstCycleCnt);

    pEventHeader->eventTimeStamp = preTimestamp;

    Debug_Log(cLogNvme, cLogDebug, ("[PEL] Timestamp type:%1x\n", eventType));
    UpdateEventHeader(eventType, pEventHeader, sizeof(pEvent->vendorInfo));
}

//-----------------------------------------------------------------------------
/**
    Persistent Event Log - Power-on or Reset Event (Event Type 04h)
**/
//-----------------------------------------------------------------------------
void  UpdatePersistentResetEvent(uint32_t funId, uint8_t fwActivation)
{
    uint8_t   eventType    = RESET;

    PersResetEvent_t* pEvent = (PersResetEvent_t *)BuildPelEntry(eventType);
    if (pEvent == NULL)
        return;
    PersEventHeader_t* pHeader = (PersEventHeader_t*)pEvent;
    NvmeTimeStamp_t curTimeStamp;

    curTimeStamp.all = GetCurTimeStamp(0);

    MEM_CLR(pEvent, cPersEvent[eventType].eventLength);
    SYSINFO->d.LogInfo.d.LogFlags.fwActFlag = FALSE;

    // Persistent event log event data
    MEM_COPY(pEvent->firmwareRevision, FW_REVISION, NVME_ID_BYTEMAX_FWREVISION);
    pEvent->descriptor[0].controllerId           = (uint16_t)funId + PF_CNTID;
    pEvent->descriptor[0].firmwareActivation     = fwActivation;
    pEvent->descriptor[0].progress               = SYSINFO->d.LogInfo.d.PEL_format_start;
    pEvent->descriptor[0].powerOnCycle           = SYSINFO->d.LogInfo.d.LogSmart.pwrCycCnt[0];
    pEvent->descriptor[0].controllerTimestamp    = curTimeStamp.all;
    pEvent->descriptor[0].powerOnMillisecond     = pwrOnHrs[0];
    pHeader->eventTimeStamp = curTimeStamp.all;

    SYSINFO->d.LogInfo.d.PEL_format_start = FALSE;
    Debug_Log(cLogNvme, cLogInfo, ("[PEL] RESET type:%1x, fwActivation:%x\n",
        eventType, fwActivation));
    UpdateEventHeader(eventType, pHeader, sizeof(pEvent->vendorInfo));
}

//-----------------------------------------------------------------------------
/**
    Persistent Event Log - Change Namespace Event Data Format (Event Type 06h)
**/
//-----------------------------------------------------------------------------
void  UpdatePersistentNamespaceEvent(void* pCmd, uint32_t cdw10, uint32_t nsId0)
{
    uint8_t   eventType    = NAMESPACE;

    PersNamespaceEvent_t* pEvent = (PersNamespaceEvent_t *)BuildPelEntry(eventType);
    if (pEvent == NULL)
        return;
    PersEventHeader_t* pEventHeader = (PersEventHeader_t*)pEvent;

    MEM_CLR(pEvent, cPersEvent[eventType].eventLength);

    // Persistent event log event data
    if(nsId0 != 0xFFFFFFFF)
    {
        pEvent->namespaceManagement       = cdw10;
        pEvent->namespaceSize             = gNvmeIfMgr.NsMgr.ns[nsId0].NSZE;
        pEvent->namespaceCapacity         = gNvmeIfMgr.NsMgr.ns[nsId0].NCAP;
        pEvent->formatLbaSize             = gNvmeIfMgr.NsMgr.ns[nsId0].LBAF;
        pEvent->dataProtectionType        = 0;
        pEvent->nmic                      = 0;
        pEvent->anaGroupId                = 0;
        pEvent->nvmSetId                  = 0;
        pEvent->namespaceId               = nsId0+1;
    }
    else
    {
        pEvent->namespaceManagement       = cdw10;
        pEvent->namespaceId               = nsId0;
    }
    Debug_Log(cLogNvme, cLogDebug, ("[PEL] Namespace type:%1x\n", eventType));
    UpdateEventHeader(eventType, pEventHeader, sizeof(pEvent->vendorInfo));
}

//-----------------------------------------------------------------------------
/**
    Persistent Event Log - Format NVM Start Event (Event Type 07h)
**/
//-----------------------------------------------------------------------------
void  UpdatePersistentFormatStart(void* pCmd)
{
    uint8_t   eventType    = FORMAT_START;
    NvmeIdentifyController_t* pIdfy;
    pIdfy = &_nvmeIdentifyController;

    PersFormatStrEvent_t* pEvent = (PersFormatStrEvent_t *)BuildPelEntry(eventType);
    if (pEvent == NULL)
        return;
    PersEventHeader_t* pEventHeader = (PersEventHeader_t*)pEvent;

    NvmeAdminCmd_t* pCdb = NvmeCmd_GetAdminCmdPointer();

    MEM_CLR(pEvent, cPersEvent[eventType].eventLength);

    // Persistent event log event data
    pEvent->namespaceIdentifier       = pCdb->NSID;
    pEvent->formatNvmAttriutes        = (pIdfy->FNA_FORMAT_TO_ALL_NAMESPACES)|((pIdfy->FNA_ERASE_TO_ALL_NAMESPACES)<<1)|((pIdfy->FNA_CRYPTOGRAPHIC_ERASE_SUPPORT)<<2);
    pEvent->formatNvmCdw10            = pCdb->DW10;

    Debug_Log(cLogNvme, cLogDebug, ("[PEL] Format Str type:%1x\n", eventType));
    UpdateEventHeader(eventType, pEventHeader, sizeof(pEvent->vendorInfo));
    SYSINFO->d.LogInfo.d.PEL_format_start = TRUE;
}

//-----------------------------------------------------------------------------
/**
    Persistent Event Log - Format NVM NVM Completion Event (Event Type 08h)
**/
//-----------------------------------------------------------------------------
void  UpdatePersistentFormatCompletion(void* pCmd)
{
    uint8_t   eventType    = FORMAT_COMPLETION;

    PersFormatCplEvent_t* pEvent = (PersFormatCplEvent_t *)BuildPelEntry(eventType);
    if (pEvent == NULL)
        return;
    PersEventHeader_t* pEventHeader = (PersEventHeader_t*)pEvent;

    HostAdminCmdCtx_t *pHostCmd = REINTERPRET_CAST(HostAdminCmdCtx_t *, pCmd);
    NvmeSdb_t*  pSdb = &pHostCmd->sdb;
    NvmeAdminCmd_t* pCdb = NvmeCmd_GetAdminCmdPointer();

    MEM_CLR(pEvent, cPersEvent[eventType].eventLength);

    // Persistent event log event data
    pEvent->namespaceIdentifier        = pCdb->NSID;
    if (pHostCmd->ctx.error != cEcNoError)
    {
        #if 0//CO_SUPPORT_FPI
        pEvent->smallestFormatProgress = smFPI.percentang;
        if (smFPI.percentang)
        {
            pEvent->incompleteFormat   = TRUE;
        }
        #endif
        pEvent->formatNvmError         = TRUE;
        pEvent->completionInfo         = 0;
        pEvent->statusField            = pSdb->DW3 >> 17;
    }

    Debug_Log(cLogNvme, cLogDebug, ("[PEL] Format Cpl type:%1x\n", eventType));
    UpdateEventHeader(eventType, pEventHeader, sizeof(pEvent->vendorInfo));
    SYSINFO->d.LogInfo.d.PEL_format_start = FALSE;
}

//-----------------------------------------------------------------------------
/**
    Persistent Event Log - Sanitize Start Event (Event Type 09h)
**/
//-----------------------------------------------------------------------------
void  UpdatePersistentSanitizeStart(void* pCmd)
{
    uint8_t   eventType    = SANITIZE_START;

    PersSanitizeStrEvent_t* pEvent = (PersSanitizeStrEvent_t *)BuildPelEntry(eventType);
    if (pEvent == NULL)
        return;
    PersEventHeader_t* pEventHeader = (PersEventHeader_t*)pEvent;

    NvmeAdminCmd_t* pCdb = NvmeCmd_GetAdminCmdPointer();

    MEM_CLR(pEvent, cPersEvent[eventType].eventLength);

    // Persistent event log event data
    pEvent->saniCAP       = 0;  // Identify SANICAP
    pEvent->sanitizeCdw10 = pCdb->DW10;
    pEvent->sanitizeCdw11 = pCdb->DW11;

    Debug_Log(cLogNvme, cLogDebug, ("[PEL] Sanitize Str type:%1x\n", eventType));
    UpdateEventHeader(eventType, pEventHeader, sizeof(pEvent->vendorInfo));
}

//-----------------------------------------------------------------------------
/**
    Persistent Event Log - Sanitize Completion Event (Event Type 0Ah)
**/
//-----------------------------------------------------------------------------
void  UpdatePersistentSanitizeCompletetion(void)
{
    uint8_t   eventType    = SANITIZE_COMPLETION;

    PersSanitizeCplEvent_t* pEvent = (PersSanitizeCplEvent_t *)BuildPelEntry(eventType);
    if (pEvent == NULL)
        return;
    PersEventHeader_t* pEventHeader = (PersEventHeader_t*)pEvent;

    MEM_CLR(pEvent, cPersEvent[eventType].eventLength);

    // Persistent event log event data
    pEvent->sanitizeProgress   = gSanitizeMgr.sanitizeProg;
    pEvent->sanitizeStatus     = gSanitizeMgr.sanitizeStatus;
    pEvent->completionInfo     = 0;

    Debug_Log(cLogNvme, cLogDebug, ("[PEL] Sanitize Cpl type:%1x\n", eventType));
    UpdateEventHeader(eventType, pEventHeader, sizeof(pEvent->vendorInfo));
}

//-----------------------------------------------------------------------------
/**
    Persistent Event Log - Telemetry Log Create Event (Event Type 0Ch)
**/
//-----------------------------------------------------------------------------
void  UpdatePersistentTelemetryEvent(uint8_t* pLogPage)
{
    uint8_t   eventType    = TELEMETRY;

    PersTelemetryEvent_t* pEvent = (PersTelemetryEvent_t *)BuildPelEntry(eventType);
    if (pEvent == NULL)
        return;
    PersEventHeader_t* pEventHeader = (PersEventHeader_t*)pEvent;

    MEM_CLR(pEvent, cPersEvent[eventType].eventLength);

    // Persistent event log event data
    MEM_COPY(pEvent->telemetryInitLog, pLogPage, 512);

    Debug_Log(cLogNvme, cLogDebug, ("[PEL] TELEMETRY type:%1x\n", eventType));
    UpdateEventHeader(eventType, pEventHeader, sizeof(pEvent->vendorInfo));
}
#endif

#if (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
//-----------------------------------------------------------------------------
/**
    Persistent Event Log - Thermal Excursion Event (Event Type 0Dh)
**/
//-----------------------------------------------------------------------------
void  UpdatePersistentThermalEvent(uint8_t overTemperature, uint8_t threshold)
{
    uint8_t   eventType    = THERMAL;

    PersThermalEvent_t* pEvent = (PersThermalEvent_t *)BuildPelEntry(eventType);
    if (pEvent == NULL)
        return;
    PersEventHeader_t* pHeader = (PersEventHeader_t*)pEvent;

    MEM_CLR(pEvent, cPersEvent[eventType].eventLength);

    // Persistent event log event data
    pEvent->overTemperature           = overTemperature;
    pEvent->threshold                 = threshold;

    Debug_Log(cLogNvme, cLogDebug, ("[PEL] THERMAL type:%1x\n", eventType));
    UpdateEventHeader(eventType, pHeader, sizeof(pEvent->vendorInfo));
}
#endif
#endif

//-----------------------------------------------------------------------------
/**
    Get Current TimeStamp

    @param[in]  time

    @return Current TimeStamp Value
**/
//-----------------------------------------------------------------------------
uint64_t GetCurTimeStamp(uint8_t time)
{
    NvmeTimeStamp_t curTimeStamp;

    BEGIN_CS
    if (!time)
    {
       curTimeStamp.all = smNvmeTimeStamp.all;
    }
    else
    {
       curTimeStamp.all = 0;
    }

    //curTimeStamp.field.time += HalTimer_GetElapsedTimeMsec(smTimeStampMs);
    END_CS
    Debug_Log(cLogNvme, cLogDebug, ("Get Current Time:%x_%x\n", U64_TO_U32_H(curTimeStamp.all), U64_TO_U32_L(curTimeStamp.all)));
    return (curTimeStamp.all);
}

