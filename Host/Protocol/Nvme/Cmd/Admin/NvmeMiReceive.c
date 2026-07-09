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
#include "NvmeAdminCommands.h"
#include "NvmeStatusCodes.h"
#include "HostAdminVar.h"
#include "SharedVarsSoc.h"
#include "NvmeMi.h"
#include "MemIo.h"
#include "NvmeMiReceive.h"
#include "RegPcieX4Assist.h"
#include "MemoryMapM7.h"

#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "HalNvmeMi.h"
#include "FirmwareConfig.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
static void OnDataTransferDone(void* pCmd);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DRAM_DATA NVMSubsystemHealthDataStructure_t gInBandNSHDS;
DRAM_DATA ControllerHealthStatus_t gInBandCHS[NUMBER_OF_HW_FUNC];

//-----------------------------------------------------------------------------
//  Imported data prototype
//-----------------------------------------------------------------------------
// extern NvmeMiMgr_t gMiMgr[];
//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
extern Error_t GetSmbusFreq(NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd);
extern Error_t GetHealthStatusChange(NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd);
extern Error_t GetMctpTransUnitSize(MctpMsgHandler_t* pMctpOps, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd);
extern Error_t ReadSubSystemInformation(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *prespDataSize);
extern Error_t ReadPortInformation(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *prespDataSize);
extern Error_t ReadControllerList(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *respDataSize);
extern Error_t ReadControllerInfo(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *respDataSize);
extern Error_t ReadOptionalSupportCmdList(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *respDataSize);
extern Error_t NvmeMiSetParamErr(uint8_t portType, void* pRespMsg, uint8_t bitAddr, uint8_t byteAddr);
extern void    CriticalWarningCheck(void);
extern uint32_t Nvme_GetNumberOfSupportFunc(void);

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
 *  Called when the data transfer completed.
 *
 *  @param[in ] pHostCmd  the command
 **/
//-----------------------------------------------------------------------------
static void OnDataTransferDone(void* pCmd)
{
    HostAdminCmdCtx_t *pHostCmd = REINTERPRET_CAST(HostAdminCmdCtx_t *, pCmd);
    NvmeAdminNvmeMiReceiveCommand_t* pCdb = REINTERPRET_CAST(NvmeAdminNvmeMiReceiveCommand_t*, pHostCmd->adminCmd.ADW);
    NvmeMiCmdReqMsg_t* pReqCmd = &(pCdb->ReqMsg);

    // Debug_Log(cLogNvmeMI, cLogDebug, ("%s\n", __FUNCTION__));

    if (pHostCmd->ctx.error == cEcNoError)
    {
        if((pCdb->ReqMsg.opCode == cNvmeSubsystemHealthStsPoll) && (pReqCmd->NMDW0_1.DW0_1[1] >> 31))  //NVM Subsystem Health Status Poll - Dword 1 Bit 31 : Clear Status (CS)
        {
            gInBandNSHDS.CCS.all = 0;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Process MI command-Read NVMe-MI Data Structure

    @param[in]  pHcmdQ                Host command queue pointer
    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return     Error_t    cEcNoError   : success to handle received message

**/
//-----------------------------------------------------------------------------
Error_t NvmeMiReceive_ReadDataStructure(HostAdminCmdCtx_t* pHostCmd, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;
    uint32_t respDataSize = 0x0;
    NvmeMiDataStructureType_t dataType = cNvmeSubSysInfo;
    uint8_t portType = 0x0;

    portType = pReqCmd->NMDW0_1.readDS.DW0.b.portId;
    dataType = (NvmeMiDataStructureType_t)(pReqCmd->NMDW0_1.readDS.DW0.b.dtype);

    Debug_Log(cLogNvmeMI, cLogDebug, ("DW0 = 0x%8x, portType = 0x%2x, dataType = 0x%2x\n", pReqCmd->NMDW0_1.DW0_1[0], portType, dataType));

    switch(dataType)
    {
        case cNvmeSubSysInfo:
            ReadSubSystemInformation(portType, pRespCmd, pReqCmd, &respDataSize);
            break;

        case cPortInfo:
            ReadPortInformation(portType, pRespCmd, pReqCmd, &respDataSize);
            break;

        case cControllerList:
            ReadControllerList(portType, pRespCmd, pReqCmd, &respDataSize);
            break;

        case cControllerInfo:
            ReadControllerInfo(portType, pRespCmd, pReqCmd, &respDataSize);
            break;

        case cOptionalCmdSuppot:
            ReadOptionalSupportCmdList(portType, pRespCmd, pReqCmd, &respDataSize);
            break;

        default:
            error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW0.b.dtype));
            break;
    }

    if ((error == cEcNoError) && (respDataSize))
    {
        NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, pRespCmd->respData.responseData, respDataSize,  cNoAutoFreeBuffer, NULL);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Process MI Receive init
**/
//-----------------------------------------------------------------------------
void NvmeMiReceive_Init(void)
{
    gInBandNSHDS.CCS.all = 0;
    MEM_CLR(&gInBandCHS, sizeof(ControllerHealthStatus_t) * NUMBER_OF_HW_FUNC);

}

//-----------------------------------------------------------------------------
/**
    @brief Process MI Receive reset
**/
//-----------------------------------------------------------------------------
void NvmeMiReceive_Reset(uint32_t funId)
{
    Error_t  error = cEcNoError;
    MsgMi_t  msgMi = {0};
    //Debug_Log(cLogNvmeMI, cLogDebug,("NvmeMiReceive_Reset\n"));

    msgMi = (MsgMi_t)
    {
        .hdr.b.opCode = cExtraOpMiAdmin,
        .msgType      = 0x06, // Msg Type of Mi Reset
    };
    do
    {
        error = AdminExtra_SendBackMiMessage(&msgMi);
    } while (error != cEcNoError);

    gInBandNSHDS.CCS.all            = 0;
    gInBandCHS[funId].CCEN          = 0;
    gInBandCHS[funId].CHSCF.all     = 0;
    gInBandCHS[funId].CHDS.CSTS.all = 0;
    gInBandCHS[funId].CHDS.SPARE    = SYSINFO->d.LogInfo.d.LogSmart.availableSpare;
    gInBandCHS[funId].CHDS.PDLU     = SYSINFO->d.LogInfo.d.LogSmart.percentageUsed;

}

//-----------------------------------------------------------------------------
/**
    @brief Process MI Receive Set CHDS CHSCF SHDS
**/
//-----------------------------------------------------------------------------
void NvmeMiReceive_SetCHDS(uint32_t funId, CHSCF_Type_t flag)
{
    uint8_t change = 0;

    if (flag < cCHSCF_CSTS)
    {
        if (flag == cCHSCF_CECO)
        {
            if (gInBandCHS[funId].CCEN == rNvmeController.controller[funId].CC.b.EN)
            {
                return;
            }
            gInBandCHS[funId].CCEN = rNvmeController.controller[funId].CC.b.EN;
        }

        if ((gInBandCHS[funId].CHDS.CSTS.all & flag) == 0)
        {
            gInBandCHS[funId].CHDS.CSTS.all |= flag;

            if ((gInBandCHS[funId].CHSCF.all & flag) == 0)
            {
                gInBandCHS[funId].CHSCF.all |= flag;
                gInBandNSHDS.CCS.all |= flag;
            }
            if ((gInBandCHS[funId].CHSCF.b.CSTS) == 0)
            {
                gInBandCHS[funId].CHSCF.b.CSTS = 1;
                gInBandNSHDS.CCS.b.CSTS = 1;
            }
        }
        // Debug_Log(cLogNvmeMI, cLogDebug,("[MI] SetCHDS flag:%x, CHDS:%x, CHSCF:%X, CCS:%X\n", flag,
        //     gInBandCHS[funId].CHDS.CSTS.all, gInBandCHS[funId].CHSCF.all, gInBandNSHDS.CCS.all));
    }
    else
    {
        if (flag == cCHSCF_CTEMP)
        {
            if (gInBandCHS[funId].CHDS.CTEMP != smTempRawData.compTempRaw)
            {
                gInBandCHS[funId].CHDS.CTEMP = smTempRawData.compTempRaw;
                change = true;
            }
        }
        else if (flag == cCHSCF_PDLU)
        {
            if (gInBandCHS[funId].CHDS.PDLU != SYSINFO->d.LogInfo.d.LogSmart.percentageUsed)
            {
                gInBandCHS[funId].CHDS.PDLU  = SYSINFO->d.LogInfo.d.LogSmart.percentageUsed;
                change = true;
            }
        }
        else if (flag == cCHSCF_SPARE)
        {
            if (gInBandCHS[funId].CHDS.SPARE != SYSINFO->d.LogInfo.d.LogSmart.availableSpare)
            {
                gInBandCHS[funId].CHDS.SPARE = SYSINFO->d.LogInfo.d.LogSmart.availableSpare;
                change = true;
            }
        }
        else if (flag == cCHSCF_CWARN)
        {
            if (SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn)
            {
                change = true;
            }
            gInBandCHS[funId].CHDS.CWARN.all = SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn;
        }

        if ((change == true) && ((gInBandCHS[funId].CHSCF.all & flag) == 0))
        {
            gInBandCHS[funId].CHSCF.all |= flag;
            gInBandNSHDS.CCS.all |= flag;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Process MI command-NVM Subsystem Health Status Poll

    @param[in]  pHcmdQ                Host command queue pointer
    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return     Error_t    cEcNoError   : success to handle received message

**/
//-----------------------------------------------------------------------------
Error_t NvmeMiReceive_NVMSubsystemHealthStatusPoll(HostAdminCmdCtx_t* pHostCmd, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;
    uint32_t respDataSize = sizeof(NVMSubsystemHealthDataStructure_t);
    NVMSubsystemHealthDataStructure_t* pNSHDS = (NVMSubsystemHealthDataStructure_t *)pRespCmd->respData.responseData;
    uint16_t funId;

    // Debug_Log(cLogNvmeMI, cLogDebug, ("%s\n", __FUNCTION__));

    //TODO: update the NVM Subsystem Health Data Structure dedicated to the in-band tunneling mechanism
    gInBandNSHDS.NSS.b.P0LA  = rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.RDLH_LINK_UP;
    gInBandNSHDS.NSS.b.RNR   = 0x01;
    gInBandNSHDS.NSS.b.DF    = 0x01;

    CriticalWarningCheck();
    NvmeMiReceive_SetCHDS(0, cCHSCF_CWARN);

    gInBandNSHDS.SW          = ~SYSINFO->d.LogInfo.d.LogSmart.CriticalWarn;
    if (smTempRawData.compTempRaw < CEL2KELVIN_CONVERTION)
    {
        gInBandNSHDS.CTEMP   = 0x81;
    }
    else if ((smTempRawData.compTempRaw - CEL2KELVIN_CONVERTION) > 127)
    {
        gInBandNSHDS.CTEMP   = 0x7F;
    }
    else
    {
        gInBandNSHDS.CTEMP   = smTempRawData.compTempRaw - CEL2KELVIN_CONVERTION;
    }
    gInBandNSHDS.PDLU        = SYSINFO->d.LogInfo.d.LogSmart.percentageUsed;

    MEM_COPY(pNSHDS, &gInBandNSHDS, sizeof(NVMSubsystemHealthDataStructure_t));

    if (pReqCmd->NMDW0_1.subHSP.DW1.b.CS)
    {
        gInBandNSHDS.CCS.all = 0;
    }
    // Debug_Log(cLogNvmeMI, cLogDebug, ("%s gInBandNSHDS.CCS:%x\n", "HealthStatus", gInBandNSHDS.CCS.all ));

    if ((error == cEcNoError) && (respDataSize))
    {
        NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, pRespCmd->respData.responseData, respDataSize,  cNoAutoFreeBuffer, &OnDataTransferDone);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Process MI command-Controller Health Status Poll

    @param[in]  pHcmdQ                Host command queue pointer
    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return     Error_t    cEcNoError   : success to handle received message

**/
//-----------------------------------------------------------------------------
Error_t NvmeMiReceive_ControllerHealthStatusPoll(HostAdminCmdCtx_t* pHostCmd, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;
    uint32_t respDataSize = 0x0;
    ControllerHealthStatusPollCmdDw0_t filterControllerType = (ControllerHealthStatusPollCmdDw0_t)(pReqCmd->NMDW0_1.DW0_1[0]);
    ControllerHealthStatusPollCmdDw1_t filterCHSCF = (ControllerHealthStatusPollCmdDw1_t)(pReqCmd->NMDW0_1.DW0_1[1]);
    ControllerHealthDataStructure_t* pCHDS = (ControllerHealthDataStructure_t *)pRespCmd->respData.responseData;
    uint16_t ctlId, fid, filterOffst = 0;
    uint32_t numberOfSupportFunction = Nvme_GetNumberOfSupportFunc();

    // Debug_Log(cLogNvmeMI, cLogDebug, ("clearFlags= 0x%01x, SCTLID = 0x%04x, ALL= 0x%01x, MAXRENT= 0x%02x\n",
    //  filterCHSCF.b.CCF, filterControllerType.b.SCTLID, filterControllerType.b.ALL, filterControllerType.b.MAXRENT));

    if (filterControllerType.b.MAXRENT >= 0xFF)
    {
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.ctrlHSP.DW0.b.MAXRENT));
        return error;
    }
    else if (filterControllerType.b.rsvd27_30)
    {
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 4, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.ctrlHSP.DW0.b.MAXRENT)+1);
        return error;
    }
    else if (filterCHSCF.b.rsvd5_30)
    {
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 5, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.ctrlHSP.DW1.byte12_15));
        return error;
    }

    pRespCmd->miResponse.ctrlerHSP.RENT = 0;  //Response Entries (RENT)

    // Debug_Log(cLogNvmeMI, cLogInfo, ("[MIinband] CHS req SCTLID:%01x, MAXRENT:%01x, INCF:%01x, INCPF:%01x, INCVF:%01x, ALL:%01x, CSTS:%01x, CTEMP:%01x, PDLU:%01x, SPARE:%01x, CWARN:%01x, CCF:%01x\n",
    //  filterControllerType.b.SCTLID,
    //  filterControllerType.b.MAXRENT,
    //  filterControllerType.b.INCF,
    //  filterControllerType.b.INCPF,
    //  filterControllerType.b.INCVF,
    //  filterControllerType.b.ALL,
    //  filterCHSCF.b.CSTS,
    //  filterCHSCF.b.CTEMP,
    //  filterCHSCF.b.PDLU,
    //  filterCHSCF.b.SPARE,
    //  filterCHSCF.b.CWARN,
    //  filterCHSCF.b.CCF));

    ctlId = filterControllerType.b.SCTLID;
    if (!ctlId) ctlId = PF_CNTID;

    for (fid = (ctlId - PF_CNTID); fid < numberOfSupportFunction; fid++)  //ctlId : 0=> port id = 0 ; PF, 1=> port id = 1, PF ; others=> VF
    {
        if (BA_TESTB_U32_L2M(gNvmeIfMgr.ctrlReady, fid) == 0)
        {
            continue;
        }

        // Filtering by Controller Type
        #if SUPPORT_SRIOV
        // PCI Functions not supprot when enable SRIOV
        if (fid == 0)
        {
            // Filtering SR-IOV PF
            if (!(filterControllerType.b.INCPF || filterControllerType.b.INCF)) continue;
        }
        else
        {
            // Filtering SR-IOV VF
            if (!filterControllerType.b.INCVF) continue;
        }
        #else
        if (filterControllerType.b.INCF)  // Include PCI Functions
        {
            if (fid != 0) continue;
        }
        #endif

        gInBandCHS[fid].CHDS.CTLID     = fid + PF_CNTID;
        NvmeMiReceive_SetCHDS(fid, cCHSCF_CECO);
        CriticalWarningCheck();
        NvmeMiReceive_SetCHDS(fid, cCHSCF_CTEMP);
        NvmeMiReceive_SetCHDS(fid, cCHSCF_PDLU);
        NvmeMiReceive_SetCHDS(fid, cCHSCF_SPARE);
        NvmeMiReceive_SetCHDS(fid, cCHSCF_CWARN);

        if (rNvmeController.controller[fid].CSTS.b.RDY)
        {
            NvmeMiReceive_SetCHDS(fid, cCHSCF_RDY);
        }

        if (rNvmeController.controller[fid].CSTS.b.SHST)
        {
            NvmeMiReceive_SetCHDS(fid, cCHSCF_SHST);
            gInBandCHS[fid].CHDS.CSTS.b.SHST = rNvmeController.controller[fid].CSTS.b.SHST;
        }

        //Filtering by Controller Health Status Changed Flags
        if (!filterControllerType.b.ALL)
        {
            if (filterCHSCF.b.CSTS || filterCHSCF.b.CTEMP || filterCHSCF.b.PDLU || filterCHSCF.b.SPARE || filterCHSCF.b.CWARN)
            {
                if ((!gInBandCHS[fid].CHSCF.b.CSTS) && (!gInBandCHS[fid].CHSCF.b.CTEMP) && (!gInBandCHS[fid].CHSCF.b.PDLU) && (!gInBandCHS[fid].CHSCF.b.SPARE) && (!gInBandCHS[fid].CHSCF.b.CWARN))
                    continue;

                // Memory copy controller ID
                MEM_COPY((void *)pCHDS ,(void *)&(gInBandCHS[fid].CHDS.CTLID), sizeof(uint8_t));
                filterOffst += sizeof(uint8_t);

                if (filterCHSCF.b.CSTS)
                {
                    if (gInBandCHS[fid].CHSCF.b.CSTS)
                    {
                        // Memory copy Controller Status field
                        MEM_COPY((void *)pCHDS + filterOffst ,(void *)&(gInBandCHS[fid].CHDS.CSTS), sizeof(uint16_t));
                    }
                }
                filterOffst += sizeof(uint16_t);

                if (filterCHSCF.b.CTEMP)
                {
                    if (gInBandCHS[fid].CHSCF.b.CTEMP)
                    {
                        // Memory copy Composite Temperature field
                        MEM_COPY((void *)pCHDS + filterOffst ,(void *)&(gInBandCHS[fid].CHDS.CTEMP), sizeof(uint16_t));
                    }
                }
                filterOffst += sizeof(uint16_t);

                if (filterCHSCF.b.PDLU)
                {
                    if (gInBandCHS[fid].CHSCF.b.PDLU)
                    {
                        // Memory copy Percentage Used field
                        MEM_COPY((void *)pCHDS + filterOffst ,(void *)&(gInBandCHS[fid].CHDS.PDLU), sizeof(uint8_t));
                    }
                }
                filterOffst += sizeof(uint8_t);

                if (filterCHSCF.b.SPARE)
                {
                    if (filterCHSCF.b.SPARE)
                    {
                        // Memory copy Available Spare field
                        MEM_COPY((void *)pCHDS + filterOffst ,(void *)&(gInBandCHS[fid].CHDS.SPARE), sizeof(uint8_t));
                    }
                }
                filterOffst += sizeof(uint8_t);

                if (filterCHSCF.b.CWARN)
                {
                    if (filterCHSCF.b.CWARN)
                    {
                        // Memory copy Critical Warning field
                        MEM_COPY((void *)pCHDS + filterOffst ,(void *)&(gInBandCHS[fid].CHDS.CWARN), sizeof(uint8_t));
                    }
                }
                filterOffst += sizeof(uint8_t);
            }
            else
            {
                continue;
            }
        }
        else
        {
            MEM_COPY((void *)pCHDS ,(void *)&(gInBandCHS[fid].CHDS), sizeof(ControllerHealthDataStructure_t));
        }

        // Debug_Log(cLogNvmeMI, cLogInfo,("[MIinband] CHS fid: %d, CSTS:%04x, CHSCF:%04X, CWARN:%02X, RENT:%d\n",
        //  fid, gInBandCHS[fid].CHDS.CSTS.all, gInBandCHS[fid].CHSCF.all, gInBandCHS[fid].CHDS.CWARN.all, pRespCmd->miResponse.ctrlerHSP.RENT));


        if (filterCHSCF.b.CCF)
        {
            gInBandCHS[fid].CHSCF.all = 0;
            gInBandCHS[fid].CHDS.CSTS.all = 0;
        }
        pCHDS++;
        pRespCmd->miResponse.ctrlerHSP.RENT++;
        if (pRespCmd->miResponse.ctrlerHSP.RENT > filterControllerType.b.MAXRENT)
        {
            // Debug_Log(cLogNvmeMI, cLogDebug, ("MAXRENT=%d\n", filterControllerType.b.MAXRENT));
            break;
        }
    }

    respDataSize = pRespCmd->miResponse.ctrlerHSP.RENT * sizeof(ControllerHealthDataStructure_t);
    if (error == cEcNoError)
    {
        NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, pRespCmd->respData.responseData, respDataSize,  cNoAutoFreeBuffer, NULL);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Process MI command-Configuration Get

    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return     Error_t    cEcNoError   : success to handle received message

**/
//-----------------------------------------------------------------------------
Error_t NvmeMiReceive_ConfigGet(NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;
    NvmeMiCfgIdentifier_t  cfgIdentifier = cNvmeMiCfgIdReserved;

    cfgIdentifier = (NvmeMiCfgIdentifier_t)(pReqCmd->NMDW0_1.cfgGet.DW0.b.cfgID);

    // Debug_Log(cLogNvmeMI, cLogDebug, ("id:%x pid:%x\n", cfgIdentifier, pReqCmd->NMDW0_1.cfgGet.DW0.b.portID));

    if (cfgIdentifier == cHealthStatChange)
    {
        GetHealthStatusChange(pRespCmd, pReqCmd);
    }
    else
    {
        pRespCmd->status = cInvalidParameter;
        pRespCmd->miResponse.errResp.byteAddr = offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgGet.DW0.b.cfgID);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Process NVMeMi VPD Read command

    @param[in]  pHcmdQ                Host command queue pointer
    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return     Error_t    cEcNoError   : success to handle received message

**/
//-----------------------------------------------------------------------------
Error_t NvmeMiReceive_VPDRead(HostAdminCmdCtx_t* pHostCmd, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;
    uint32_t dataOffset = pReqCmd->NMDW0_1.vpdRW.DW0.b.DOFST;
    uint32_t dataLength = pReqCmd->NMDW0_1.vpdRW.DW1.b.DLEN;
    uint8_t* pVpdData   = (uint8_t*)SYSINFO->d.MiscData.d.vpdInfo.vpdData;

    // Debug_Log(cLogNvmeMI, cLogDebug, ("dataOffset=0x%x dataLength=0x%x\n", dataOffset, dataLength));

    if (pReqCmd->NMDW0_1.vpdRW.DW0.b.rsvd16_31)
    {
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW0.b.rsvd16_31));
        return error;
    }
    else if (pReqCmd->NMDW0_1.vpdRW.DW1.b.rsvd16_31)
    {
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW1.b.rsvd16_31));
        return error;
    }
    else if (dataOffset > NVME_MI_VPD_SIZE)
    {
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW0.b.DOFST));
        return error;
    }
    else if ((dataOffset+dataLength) > NVME_MI_VPD_SIZE)
    {
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW1.b.DLEN));
        return error;
    }

    if (error == cEcNoError)
    {
        VPD_OneTimeInit();

        uint8_t alignedOffset = dataOffset % 4;
        if (alignedOffset == 0)
        {
            MEM_COPY((void *)&pRespCmd->respData.responseData, (void *)(pVpdData + dataOffset), dataLength);
            HostProtocol_TransferAdminData(pHostCmd, pRespCmd->respData.responseData, dataLength, cNoAutoFreeBuffer, NULL);
        }
        else
        {
            // workarround for non-dword aligned data transfer
            MEM_COPY((void *)&pRespCmd->respData.responseData, (void *)pVpdData, 256);
            MEM_COPY((void *)&pRespCmd->respData.responseData, (void *)&pRespCmd->respData.responseData[dataOffset], dataLength);
            HostProtocol_TransferAdminData(pHostCmd, pRespCmd->respData.responseData, dataLength, cNoAutoFreeBuffer, NULL);
        }
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    NVMe-MI Receive command handler (1Eh)

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_NvmeMiReceive(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminNvmeMiReceiveCommand_t* pCdb = REINTERPRET_CAST(NvmeAdminNvmeMiReceiveCommand_t*, NvmeCmd_GetAdminCmdPointer());
    NvmeMiCmdReqMsg_t* pReqCmd = &(pCdb->ReqMsg);
    NvmeMiCmdRespMsg_t* pRespCmd = (NvmeMiCmdRespMsg_t*)gAdminCmdResMgr.pAdminXferBuff;
    Error_t error = cEcNoError;

    Debug_Log(cLogNvmeMI, cLogInfo, ("[CMD ] %s NvmeMi: MsgHdr = 0x%x, OpCode = 0x%2x, DW0 = 0x%8x, DW1 = 0x%8x\n",
     __FUNCTION__, pReqCmd->msgHdr.all, pReqCmd->opCode, pReqCmd->NMDW0_1.DW0_1[0], pReqCmd->NMDW0_1.DW0_1[1]));

    MEM_CLR(pRespCmd, gAdminCmdResMgr.cAdminXferBuffSize);

    if ((pCdb->DW9_0.FUSE != 0) || (pCdb->DW9_0.PSDT != 0))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if ((pCdb->DW9_0.NSID != 0) && (pCdb->DW9_0.NSID != 0xFFFFFFFF))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    pRespCmd->status = cSuccessful;
    //Check request message
    if (pReqCmd->msgHdr.NMP.Byte0.IC)
    {
        // Debug_Log(cLogNvmeMI, cLogError, ("IC error: 0x%x\n", pReqCmd->msgHdr.NMP.Byte0.IC));
        // NvmeMiInfo[currCmdSlot].state.BMICE = TRUE;
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 7, offsetof(NvmeMiMsgHdr_t, NMP.Byte0));
    }
    else if (pReqCmd->msgHdr.NMP.Byte1.CSI >= cCmdSlotCount)
    {
        // Debug_Log(cLogNvmeMI, cLogError, ("CSI error: 0x%x\n", pReqCmd->msgHdr.NMP.Byte1.CSI));
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 0, offsetof(NvmeMiMsgHdr_t, NMP.Byte1));
    }
    else if (pReqCmd->msgHdr.NMP.Byte1.ROR != cMiRequestCmd)
    {
        // Debug_Log(cLogNvmeMI, cLogError, ("ROR error: 0x%x\n", pReqCmd->msgHdr.NMP.Byte1.ROR));
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 7, offsetof(NvmeMiMsgHdr_t, NMP.Byte1));
    }
    else if (pReqCmd->msgHdr.NMP.Byte2.MEB)
    {
        // Debug_Log(cLogNvmeMI, cLogError, ("MEB error: 0x%x\n", pReqCmd->msgHdr.NMP.Byte2.MEB));
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 0, offsetof(NvmeMiMsgHdr_t, NMP.Byte2));
    }
    else if (pReqCmd->msgHdr.NMP.Byte2.Reserved)
    {
        // Debug_Log(cLogNvmeMI, cLogError, ("Byte2 Reserved bit error: 0x%x\n", pReqCmd->msgHdr.NMP.Byte2.Reserved));
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 1, offsetof(NvmeMiMsgHdr_t, NMP.Byte2));
    }
    else if (pReqCmd->msgHdr.NMP.Byte3.all)
    {
        // Debug_Log(cLogNvmeMI, cLogError, ("Byte3 Reserved bit error: 0x%x\n", pReqCmd->msgHdr.NMP.Byte3));
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 0, offsetof(NvmeMiMsgHdr_t, NMP.Byte3));
    }

    if (pRespCmd->status == cSuccessful)
    {
        if (pReqCmd->msgHdr.NMP.Byte1.NMIMT == cNvmeMiCmd)
        {
            switch(pCdb->ReqMsg.opCode)
            {
                case cGetMiDataStruct:
                    pHostCmd->ctx.error = NvmeMiReceive_ReadDataStructure(pHostCmd, pRespCmd, pReqCmd);
                    break;

                case cNvmeSubsystemHealthStsPoll:
                    pHostCmd->ctx.error = NvmeMiReceive_NVMSubsystemHealthStatusPoll(pHostCmd, pRespCmd, pReqCmd);
                    break;

                case cControllerHealthStsPoll:
                    pHostCmd->ctx.error = NvmeMiReceive_ControllerHealthStatusPoll(pHostCmd, pRespCmd, pReqCmd);
                    break;

                case cConfigurationGet:
                    pHostCmd->ctx.error = NvmeMiReceive_ConfigGet(pRespCmd, pReqCmd);
                    break;

                case cVpdRead:
                    pHostCmd->ctx.error = NvmeMiReceive_VPDRead(pHostCmd, pRespCmd, pReqCmd);
                    break;

                default:
                    pRespCmd->status = cInvalidCmdOpcode;
                    break;
            }
        }
        else
        {
            // Debug_Log(cLogNvmeMI, cLogDebug, ("Not support this NMIMT: 0x%x\n", pReqCmd->msgHdr.NMP.Byte1.NMIMT));
            error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 3, offsetof(NvmeMiMsgHdr_t, NMP.Byte1));
        }
    }

    pHostCmd->sdb.DW0 = ((uint32_t)(pRespCmd->miResponse.byte5_7[2] << 24) | (pRespCmd->miResponse.byte5_7[1] << 16) | (pRespCmd->miResponse.byte5_7[0] << 8) | pRespCmd->status);

}


