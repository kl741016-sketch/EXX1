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
#include "SharedVarsSoc.h"
#include "HostAdminVar.h"
#include "NvmeMi.h"
#include "MemIo.h"
#include "NvmeMiSend.h"
#include "MemoryMapM7.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "HalNvmeMi.h"
#include "NvmeMiReceive.h"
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

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DRAM_DATA uint16_t gVpdDataOffset = 0x00;
DRAM_DATA uint16_t gVpdDataLength = 0x00;

//-----------------------------------------------------------------------------
//  Imported data prototype
//-----------------------------------------------------------------------------
// extern NvmeMiMgr_t gMiMgr[];
//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
extern Error_t SetSmbusFreq(NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd);
//extern Error_t SetHealthStatusChange(NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd);
extern Error_t SetMctpTransUnitSize(MctpMsgHandler_t* pMctpOps, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd);
extern void Nvme_MiControlSubsystemReset(void);
extern Error_t NvmeMiSetParamErr(uint8_t portType, void* pRespMsg, uint8_t bitAddr, uint8_t byteAddr);
#if NVME_MI_SUPPORT_VPDWRITE_CMD
extern void VPD_UpdateContent(uint8_t* pData, uint32_t length, uint16_t offset);
#endif
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

#if NVME_MI_SUPPORT_VPDWRITE_CMD
//-----------------------------------------------------------------------------
/**
 *  Called when the VPD write data transfer completed.
 *
 *  @param[in ] pCmd  the command
 **/
//-----------------------------------------------------------------------------
static void OnVpdWriteDataTransferDone(void* pCmd)
{
    HostAdminCmdCtx_t *pHostCmd = REINTERPRET_CAST(HostAdminCmdCtx_t *, pCmd);
    NvmeMiCmdReqMsg_t* pNvmeAdminCmd = REINTERPRET_CAST(NvmeMiCmdReqMsg_t *, pHostCmd->adminCmd.ADW);

    // Debug_Log(cLogNvmeMI, cLogDebug, ("%s\n", __FUNCTION__));

    if (pHostCmd->ctx.error == cEcNoError)
    {
        VPD_UpdateContent(gAdminCmdResMgr.pAdminXferBuff, gVpdDataLength, gVpdDataOffset);
        SYSINFO->d.MiscData.d.vpdInfo.vpdWriteTime++;
    }
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief ConfigSet - health status change

    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return   Error_t              cEcInvalidParameter: Input parameter is valid
                                   cEcNoError         : Write successful
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t SetInBandHealthStatusChange(NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;

    if (NULL == pRespCmd || NULL == pReqCmd)
    {
        return cEcInvalidParameter;
    }

    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.CWARN)
        gInBandNSHDS.CCS.b.CWARN = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.SPARE)
        gInBandNSHDS.CCS.b.SPARE = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.PDLU)
        gInBandNSHDS.CCS.b.PDLU = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.CTEMP)
        gInBandNSHDS.CCS.b.CTEMP = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.CSCHNG)
        gInBandNSHDS.CCS.b.CSTS = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.FA)
        gInBandNSHDS.CCS.b.FA = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.NAC)
        gInBandNSHDS.CCS.b.NAC = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.CECO)
        gInBandNSHDS.CCS.b.CECO = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.NSSRO)
        gInBandNSHDS.CCS.b.NSSRO = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.SHST)
        gInBandNSHDS.CCS.b.SHST = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.CFS)
        gInBandNSHDS.CCS.b.CFS = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.RDY)
        gInBandNSHDS.CCS.b.RDY = 0;
    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Process NVMeMi ConfigureSet command

    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return     Error_t    cEcNoError   : success to handle received message

**/
//-----------------------------------------------------------------------------
Error_t NvmeMiSend_ConfigSet(NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;
    NvmeMiCfgIdentifier_t  cfgIdentifier = cNvmeMiCfgIdReserved;

    // Debug_Log(cLogNvmeMI, cLogDebug, ("%s\n", __FUNCTION__));

    cfgIdentifier = (NvmeMiCfgIdentifier_t)(pReqCmd->NMDW0_1.DW0_1[0] & 0xFF);

    if (cfgIdentifier == cHealthStatChange)
    {
        SetInBandHealthStatusChange(pRespCmd, pReqCmd);
    }
    else
    {
        pRespCmd->status = cInvalidParameter;
        pRespCmd->miResponse.errResp.byteAddr = offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgSet.changeHealth.cfgID);
    }

    return error;
}

#if NVME_MI_SUPPORT_VPDWRITE_CMD
//-----------------------------------------------------------------------------
/**
    @brief Process NVMeMi VPD Write command

    @param[in]  pHcmdQ                Host command queue pointer
    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return     Error_t    cEcNoError   : success to handle received message

**/
//-----------------------------------------------------------------------------
Error_t NvmeMiSend_VPDWrite(HostAdminCmdCtx_t* pHostCmd, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;
    void*    pBuffer  = NULL;
    gVpdDataOffset = pReqCmd->NMDW0_1.vpdRW.DW0.b.DOFST;
    gVpdDataLength = pReqCmd->NMDW0_1.vpdRW.DW1.b.DLEN;

    // Debug_Log(cLogNvmeMI, cLogDebug, ("dataOffset=0x%x dataLength=0x%x\n", gVpdDataOffset, gVpdDataLength));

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
    else if (gVpdDataOffset >= NVME_MI_VPD_SIZE)
    {
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW0.b.DOFST));
        return error;
    }
    else if ((gVpdDataOffset+gVpdDataLength) > NVME_MI_VPD_SIZE)
    {
        error = NvmeMiSetParamErr(cPcieVdm, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW1.b.DLEN));
        return error;
    }

    if (error == cEcNoError)
    {
        if (gVpdDataLength)
        {
            MEM_CLR(gAdminCmdResMgr.pAdminXferBuff, gAdminCmdResMgr.cAdminXferBuffSize);
            pBuffer = gAdminCmdResMgr.pAdminXferBuff;

            pHostCmd->ctx.attr.b.xferDir = cXferH2d;
            NvmeCmd_TransferNonDwordAlignedWholeData(pHostCmd, pBuffer, (uint32_t)gVpdDataLength, cNoAutoFreeBuffer, &OnVpdWriteDataTransferDone);
        }
    }

    return error;
}
#endif

//-----------------------------------------------------------------------------
/**
    NVMe-MI Send command handler (1Dh)

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_NvmeMiSend(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminNvmeMiSendCommand_t* pCdb = REINTERPRET_CAST(NvmeAdminNvmeMiSendCommand_t*, NvmeCmd_GetAdminCmdPointer());
    NvmeMiCmdReqMsg_t* pReqCmd = &(pCdb->ReqMsg);
    NvmeMiCmdRespMsg_t* pRespCmd = (NvmeMiCmdRespMsg_t*)gAdminCmdResMgr.pAdminXferBuff;
    Error_t error = cEcNoError;

    Debug_Log(cLogNvmeMI, cLogInfo, ("[CMD ] %s NvmeMi: MsgHdr = 0x%4x, OpCode = 0x%4x, DW0 = 0x%4x, DW1 = 0x%4x\n", __FUNCTION__, pReqCmd->msgHdr.all, pReqCmd->opCode, pReqCmd->NMDW0_1.DW0_1[0], pReqCmd->NMDW0_1.DW0_1[1]));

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
                case cConfigurationSet:
                    pHostCmd->ctx.error = NvmeMiSend_ConfigSet(pRespCmd, pReqCmd);
                    break;

                #if NVME_MI_SUPPORT_VPDWRITE_CMD
                case cVpdWrite:
                    pHostCmd->ctx.error = NvmeMiSend_VPDWrite(pHostCmd, pRespCmd, pReqCmd);
                    break;
                #endif

                case cSubsysReset:
                    if (pReqCmd->NMDW0_1.reset.DW0.b.resetType == 0)  //Reset NVM Subsystem
                    {
                        //gNvmeIfMgr.resetType = cNvmeSubsystemReset;
                        pHostCmd->ctx.attr.b.overlapped = true;
                        if (gNvmeIfMgr.adminCmdCnt[pHostCmd->adminCmd.DW0.b.FID])
                        {
                            gNvmeIfMgr.adminCmdCnt[pHostCmd->adminCmd.DW0.b.FID]--;
                            gADCmdCnt--;
                            HalNvme_ReleaseCommand(false, (pHostCmd->ctx.cmdId & INVALID_NVME_CID));
                            BA_CLR_U32_L2M(gNvmeIfMgr.intCmdId, pHostCmd->intCmdId);
                        }
                        Nvme_MiControlSubsystemReset();
                    }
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


