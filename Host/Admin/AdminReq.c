//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief Engine Core Monitor Service
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemIo.h"
#include "HalIpcc.h"
#include "AdminProcessorIpc.h"
#include "NvmeAdminCommands.h"
#include "NvmeAdminDataTransfer.h"
#include "SharedVarsSoc.h"
#include "HalNvmeCent.h"
#include "NvmeMrq.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "RegPcieX4Assist.h"
#include "HostProtocol.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
typedef enum
{
    cCHSCF_RDY   = 0x0001,
    cCHSCF_CFS   = 0x0002,
    cCHSCF_SHST  = 0x0004,

    cCHSCF_NSSRO = 0x0010,
    cCHSCF_NAC   = 0x0040,
    cCHSCF_FA    = 0x0080,

    cCHSCF_CSTS  = 0x0100,
    cCHSCF_CTEMP = 0x0200,
    cCHSCF_PDLU  = 0x0400,
    cCHSCF_SPARE = 0x0800,
    cCHSCF_CWARN = 0x1000,
} CHSCF_Flag_t;
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define GET_LOG_PAGE                                        (0x02)
#define IDENTIFY                                            (0x06)
#define SET_FEATURE                                         (0x09)
#define GET_FEATURE                                         (0x0A)
#define NAMESPACE_MANAGEMENT                                (0x0D)
#define FIRMWARE_COMMIT                                     (0x10)
#define FIRMWARE_IMAGE_DOWNLOAD                             (0x11)
#define DEVICE_SELF_TEST                                    (0x14)
#define NAMESPACE_ATTACHMENT                                (0x15)
#define VIRTUALIZATION_MANAGEMENT                           (0x1C)
#define FORMAT_NVM                                          (0x80)
#define SECURITY_SEND                                       (0x81)
#define SECURITY_RECEIVE                                    (0x82)
#define SANITIZE                                            (0x84)
#define RECOVERY                                            (0xE0)
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
HostAdminCmdCtx_t gMiAdminCmd[cMaxPortType];

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------
extern void NvmeCmd_Identify(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_GetLogPage(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_SetFeatures(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_GetFeatures(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_NamespaceManagement(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_FW_Commit(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_FW_Download(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_DeviceSelftest(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_NamespaceAttachment(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_Virtualization(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_Format(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_SecuritySend(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_SecurityReceive(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_Sanitize(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_Recovery(HostAdminCmdCtx_t* pHostCmd);
extern void CriticalWarningCheck(void);
extern void Nvme_MiControlSubsystemReset(void);
extern uint32_t Nvme_GetNumberOfSupportFunc(void);

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Process MI Receive Set CHDS CHSCF SHDS
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeMi_OutBandSetCHDS(uint32_t funId, CHSCF_Flag_t flag)
{
    uint8_t change = 0;

    if (flag < cCHSCF_CSTS)
    {
        if ((smMiOutBandCHDS[funId].CSTS.all & flag) == 0)
        {
            smMiOutBandCHDS[funId].CSTS.all |= flag;

            if ((smMiOutBandCHSCF[funId].all & flag) == 0)
            {
                smMiOutBandCHSCF[funId].all |= flag;
                smMiOutBandSHDS.CCS.all |= flag;
            }
            if ((smMiOutBandCHSCF[funId].b.CSTS) == 0)
            {
                smMiOutBandCHSCF[funId].b.CSTS = 1;
                smMiOutBandSHDS.CCS.b.CSTS = 1;
            }
        }
        // Debug_Log(cLogNvmeMI, cLogDebug,("[MI] SetCHDS flag:%x, CHDS:%x, CHSCF:%X, CCS:%X\n", flag,
        //     smMiOutBandCHDS[funId].CSTS.all, smMiOutBandCHSCF[funId].all, smMiOutBandSHDS.CCS.all));
    }
    else
    {
        if (flag == cCHSCF_CTEMP)
        {
            if (smMiOutBandCHDS[funId].CTEMP != smTempRawData.compTempRaw)
            {
                smMiOutBandCHDS[funId].CTEMP = smTempRawData.compTempRaw;
                change = true;
            }
        }
        else if (flag == cCHSCF_PDLU)
        {
            if (smMiOutBandCHDS[funId].PDLU != SYSINFO->d.LogInfo.d.LogSmart.percentageUsed)
            {
                smMiOutBandCHDS[funId].PDLU  = SYSINFO->d.LogInfo.d.LogSmart.percentageUsed;
                change = true;
            }
        }
        else if (flag == cCHSCF_SPARE)
        {
            if (smMiOutBandCHDS[funId].SPARE != SYSINFO->d.LogInfo.d.LogSmart.availableSpare)
            {
                smMiOutBandCHDS[funId].SPARE = SYSINFO->d.LogInfo.d.LogSmart.availableSpare;
                change = true;
            }
        }
        else if (flag == cCHSCF_CWARN)
        {
            if (SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn)
            {
                change = true;
            }
            smMiOutBandCHDS[funId].CWARN.all = SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn;
        }

        if ((change == true) && ((smMiOutBandCHSCF[funId].all & flag) == 0))
        {
            smMiOutBandCHSCF[funId].all |= flag;
            smMiOutBandSHDS.CCS.all |= flag;
        }
    }
}

DRAM_CODE void NvmeMi_UpdateOutBandSHDS()
{
    uint16_t funId;

    // Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] SetSHDS.CCS:%x\n", smMiOutBandSHDS.CCS.all ));

    smMiOutBandSHDS.NSS.b.P0LA  = rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.RDLH_LINK_UP;
    smMiOutBandSHDS.NSS.b.RNR   = 0x01;
    smMiOutBandSHDS.NSS.b.DF    = 0x01;

    CriticalWarningCheck();
    NvmeMi_OutBandSetCHDS(0, cCHSCF_CWARN);

    smMiOutBandSHDS.SW.all      = ~SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn;
    if (smTempRawData.compTempRaw < CEL2KELVIN_CONVERTION)
    {
        smMiOutBandSHDS.CTEMP   = 0x81;
    }
    else if ((smTempRawData.compTempRaw - CEL2KELVIN_CONVERTION) > 126)
    {
        smMiOutBandSHDS.CTEMP   = 0x7F;
    }
    else
    {
        smMiOutBandSHDS.CTEMP   = smTempRawData.compTempRaw - CEL2KELVIN_CONVERTION;
    }
    smMiOutBandSHDS.PDLU        = SYSINFO->d.LogInfo.d.LogSmart.percentageUsed;

    if (rNvmeController.controller[0].CSTS.b.RDY)
    {
        NvmeMi_OutBandSetCHDS(0, cCHSCF_RDY);
    }

    if (rNvmeController.controller[0].CSTS.b.CFS)
    {
        NvmeMi_OutBandSetCHDS(0, cCHSCF_CFS);
    }

    if (rNvmeController.controller[0].CSTS.b.SHST)
    {
        NvmeMi_OutBandSetCHDS(0, cCHSCF_SHST);
    }
}

DRAM_CODE void NvmeMi_UpdateOutBandCHDS()
{
    uint32_t numberOfSupportFunction = Nvme_GetNumberOfSupportFunc();

    CriticalWarningCheck();
    for (uint16_t fid = 0; fid < numberOfSupportFunction; fid++)
    {
        NvmeMi_OutBandSetCHDS(fid, cCHSCF_CTEMP);
        NvmeMi_OutBandSetCHDS(fid, cCHSCF_PDLU);
        NvmeMi_OutBandSetCHDS(fid, cCHSCF_SPARE);
        NvmeMi_OutBandSetCHDS(fid, cCHSCF_CWARN);

        if (rNvmeController.controller[fid].CSTS.b.RDY)
        {
            NvmeMi_OutBandSetCHDS(fid, cCHSCF_RDY);
        }

        if (rNvmeController.controller[fid].CSTS.b.SHST)
        {
            NvmeMi_OutBandSetCHDS(fid, cCHSCF_SHST);
            smMiOutBandCHDS[fid].CSTS.b.SHST = rNvmeController.controller[fid].CSTS.b.SHST;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Admin Req Cmd Handler
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Admin_plpHandler(IpcAdminStatusEntry_t* pEntry)
{
    if (pEntry->opcode == cVscSRSPLP)
    {
        Debug_Log(cLogNvme, cLogInfo,("[ADMN] Plp vendor test done OP|%d\n", pEntry->opcode));
        //SYSINFO->d.AgingData.d.PLPInfo.Station[0] = pEntry->param1;
        Debug_Log(cLogNvme, cLogInfo, ("[ADMN] BU1.2|%d.%d(mV) DisC|%d(ms), Cap = %d(uF)\n",
                                pEntry->param2,
                                pEntry->param3,
                                pEntry->param1,
                                pEntry->param0));

        smSrsVucInfo.plpCapacitorDiag = 0;
    }
    else if (pEntry->opcode == cVscSRSPlpPatrol)
    {
        Debug_Log(cLogNvme, cLogInfo,("[ADMN] Plp vendor test done OP|%d\n", pEntry->opcode));
    }
    else if (pEntry->opcode == cPlpTriggerWarn)
    {
        // Admin_EnterReadOnlyMode(TRUE);
        Debug_Log(cLogNvme, cLogInfo,("[ADMN] Plp Warning Trigger\n"));
        smPlpCapWarning = PLP_CAP_WARNING_TAG;
        CriticalWarningCheck();
    }

}
//-----------------------------------------------------------------------------
/**
    @brief Admin Req Cmd Handler
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Admin_MiAdminHandler(MsgMi_t* pMsg)
{
    Error_t error = cEcNoError;
    NvmeSdb_t miSdb = {0};
    uint8_t portType = pMsg->miPortType;
    uint16_t adminOpcode = smMiAdmin64Byte[pMsg->bufIndex].sqedw0.opcode;

    Debug_Log(cLogNvmeMI, cLogInfo,("[MI] Admin opCode|0x%02X, msgType|0x%02X, PortType|%d\n",  adminOpcode, pMsg->msgType, portType));

    switch (pMsg->msgType)
    {
        case 0x01: // Mi Admin commnad
            MEM_CLR(&gMiAdminCmd[portType], sizeof(HostAdminCmdCtx_t));
            gMiAdminCmd[portType].miFlag     = TRUE;
            gMiAdminCmd[portType].miCmdSlot  = pMsg->miCmdSlot;
            gMiAdminCmd[portType].miXferType = pMsg->miPortType;
            gMiAdminCmd[portType].ctx.error  = cEcNoError;
            gMiAdminCmd[portType].miAdminRespSize = 0;
            MEM_COPY(&gMiAdminCmd[portType].adminCmd.ADW, &smMiAdmin64Byte[pMsg->bufIndex], sizeof(NvmeAdminCmd_t));
            switch(adminOpcode)
            {
                case GET_LOG_PAGE:
                    NvmeCmd_GetLogPage(&gMiAdminCmd[portType]);
                    break;
                case IDENTIFY:
                    NvmeCmd_Identify(&gMiAdminCmd[portType]);
                    break;
                case SET_FEATURE:
                    NvmeCmd_SetFeatures(&gMiAdminCmd[portType]);
                    break;
                case GET_FEATURE:
                    NvmeCmd_GetFeatures(&gMiAdminCmd[portType]);
                    break;
                case NAMESPACE_MANAGEMENT:
                    NvmeCmd_NamespaceManagement(&gMiAdminCmd[portType]);
                    break;
                case FIRMWARE_COMMIT:
                    NvmeCmd_FW_Commit(&gMiAdminCmd[portType]);
                    break;
                case FIRMWARE_IMAGE_DOWNLOAD:
                    NvmeCmd_FW_Download(&gMiAdminCmd[portType]);
                    break;
                case DEVICE_SELF_TEST:
                    // Front-end Not ready
                    NvmeCmd_DeviceSelftest(&gMiAdminCmd[portType]);
                    break;
                case NAMESPACE_ATTACHMENT:
                    NvmeCmd_NamespaceAttachment(&gMiAdminCmd[portType]);
                    break;
                #if CO_SUPPORT_VIRTUALIZATION
                case VIRTUALIZATION_MANAGEMENT:
                    // Front-end Not ready
                    NvmeCmd_Virtualization(&gMiAdminCmd[portType]);
                    break;
                #endif
                case FORMAT_NVM:
                    NvmeCmd_Format(&gMiAdminCmd[portType]);
                    break;
                case SECURITY_SEND:
                    NvmeCmd_SecuritySend(&gMiAdminCmd[portType]);
                    break;
                case SECURITY_RECEIVE:
                    NvmeCmd_SecurityReceive(&gMiAdminCmd[portType]);
                    break;
                case SANITIZE:
                    // Front-end Not ready
                    NvmeCmd_Sanitize(&gMiAdminCmd[portType]);
                    break;
                #if (NVME_RECOVERY_ENABLE == ENABLE)
                case RECOVERY:
                    NvmeCmd_Recovery(&gMiAdminCmd[portType]);
                    break;
                #endif
                default:
                    break;
            }
            if (gMiAdminCmd[portType].ctx.error != cEcNoError)
            {
                TransferMiResp(&gMiAdminCmd[portType], NULL, 0);
            }

            break;
        case 0x02:
            // Subsys reset
            Nvme_MiControlSubsystemReset();
            break;
        case 0x03:
            // Update Mi OutBand subsystem health status
            NvmeMi_UpdateOutBandSHDS();
            pMsg->hdr.b.opCode = cExtraOpMiAdmin;
            do
            {
                error = AdminExtra_SendBackMiMessage(pMsg);
            } while (error != cEcNoError);
            break;
        case 0x04:
            // Update Mi OutBand controller health status
            NvmeMi_UpdateOutBandCHDS();
            pMsg->hdr.b.opCode = cExtraOpMiAdmin;
            do
            {
                error = AdminExtra_SendBackMiMessage(pMsg);
            } while (error != cEcNoError);
            break;
        default:
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Admin Process Send IPCC Msg Function

    @return     void
**/
//-----------------------------------------------------------------------------
DTCM_CODE void ExtraAdmin_PollingReqMsg(void)
{
    MsgMi_t* pMsg = (MsgMi_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cExAd_CqSyncCmd], sizeof(MsgMi_t));

    if (pMsg != NULL)
    {
        if (((IpcAdminStatusEntry_t*)pMsg)->plpTest)
        {
            Admin_plpHandler((IpcAdminStatusEntry_t*)pMsg);
        }
        else
        {
            Admin_MiAdminHandler(pMsg);
        }
        HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cExAd_CqSyncCmd], sizeof(MsgMi_t));
    }
}

DRAM_CODE
void HostAdmin_TraceLogMsg(void)
{
    MsgTraceLog_t* pMsg;
    uint32_t       qid;

    for (qid = cExAd_CqTraceLogFlushShutdown; qid <= cExAd_CqTraceLogRead; qid++)
    {
        // TraceLog
        if ((pMsg = (MsgTraceLog_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[qid], sizeof(MsgTraceLog_t))) != NULL)
        {
            // If you need to process completion notifications from TraceLog, implement it here.
            HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[qid], sizeof(MsgTraceLog_t));
        }
    }
}

DRAM_CODE
Error_t HostAdmin_SendTraceMsg(uint32_t localQID, void* pMsg, uint32_t size)
{
    void* pEntry = NULL;

    ASSERT(pMsg != NULL);

    pEntry = (MsgTraceLog_t*)HalIpcc_RequestProducerQueueEntry(gAdminIpccSqMgr[localQID], size);

    if (pEntry == NULL)
    {
        return cEcError;
    }
    else
    {
        MEM_COPY(pEntry, pMsg, size);
        HalIpcc_UpdateProducerQueueWrPtr(gAdminIpccSqMgr[localQID], size);

        return cEcNoError;
    }
}
