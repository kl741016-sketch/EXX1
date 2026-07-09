//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2017 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_CODE_DRAM

#include "FirmwareRevision.h"
#include "HostProtocol.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "NvmeAdminCommands.h"
#include "NvmeCmds.h"
#include "NvmeGetLogPage.h"
#include "NvmeIdentify.h"
#include "NvmeStatusCodes.h"
#include "NvmeMrq.h"
#include <string.h>
#include <stddef.h>

#include "AdminProcessorIpc.h"
#include "MemoryMapM7.h"
#include "HostAdminVar.h"
#include "CacheInc.h"
#include "FirmwareConfig.h"

#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "FirmwareImage.h"
#include "HalNvmeCent.h"
#include "HalNvmeDatm.h"
#include "SharedVarsSoc.h"
#include "NvmeSRSVendorCmd.h"
#include "NvmeGetLbaStatus.h"
#include "NvmeAsynchronousEventRequest.h"
#include "NvmeSrsHostIF.h"
#include "LutMain.h"
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
#include "PersistentEventLog.h"
#endif
#include "ErrorInformationLog.h"
#if CO_SUPPORT_SANITIZE
#include "NvmeSanitize.h"
#endif

#include "HostAdminVar.h"
#include "RegPcie.h"
#include "HalPcieDump.h"
#include "Telemetry.h"
#if CO_SUPPORT_DEVICE_SELF_TEST
#include "NvmeDeviceSelfTest.h"
#endif
#include "NvmeFeatures.h"
#include "NvmeMi.h"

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
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
uint8_t* gEomSaveBuf;
uint8_t  gEomActive;


//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------



//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
/**
    @brief Get log page - PCIE eye scan

    @param[in]  pLogPage   log page buffer pointer

    @return Error code
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t GetLogPagePcieEyeScan(HostAdminCmdCtx_t *pHostCtx ,NvmeAdminEomCommand_t* pHostCmd, uint8_t* pLogPagebuff, uint32_t* transferSize)
{
    Error_t result = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminEyeEntry;
    MsgEye_t MsgEye;

    if( pHostCmd->Quality == No_quality)
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    gNvmeEOM_Inform.Ctx_address = pHostCtx;

    pLogPagebuff  = (uint8_t*)gAdminCmdResMgr.pAdminXferBuff;
    MEM_CLR(pLogPagebuff, gAdminCmdResMgr.cAdminXferBuffSize);

    smAdminEomStartAddr = ((uint8_t*)gEomSaveBuf) - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR;

    MsgEye.Action = pHostCmd->Action;

    uint64_t logPageOffset = ((uint64_t)pHostCmd->LPOU << 32) + (uint64_t)pHostCmd->LPOL;
    D_PRINTF("logPageOffset:%d EOM_Size:%x\n" ,(uint32_t)logPageOffset, gNvmeEOM_Inform.EOM_Size);
    if(MsgEye.Action == Read_LOG)
    {

        if((gNvmeEOM_Inform.EOM_Size == 0) || (gEomActive == TRUE))
        {
            // No measurement has been started since this log page was initialized.
            if(logPageOffset > sizeof(EOM_Heard_t))
            {
                return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            Update_EOM_Heard(pHostCtx, pLogPagebuff, Read_LOG, pHostCmd->Quality, pHostCmd->Target, logPageOffset);
        }
        else if(gNvmeEOM_Inform.EOM_Size > 0)
        {
            if(logPageOffset > gNvmeEOM_Inform.EOM_Size)
            {
                return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            else
            {
                *transferSize = gNvmeEOM_Inform.EOM_Size - logPageOffset;
                MEM_COPY(pLogPagebuff, (uint8_t *)gEomSaveBuf + logPageOffset, *transferSize);
                HostProtocol_TransferAdminData(pHostCtx, pLogPagebuff, (uint32_t)*transferSize, cNoAutoFreeBuffer, NULL);
            }
            #if (EOM_DEBUG == TRUE)
            EOM_Test((uint32_t*)gEomSaveBuf, Read_LOG, logPageOffset, *transferSize);
            #endif
        }

    }

    else if( MsgEye.Action == Start_Mea_And_Read)
    {

        //gNvmeEOM_Inform.Offset = logPageOffset;
        if(gEomActive == TRUE)
        {
            smEomAbort = TRUE;
        }
        else if(gEomActive == FALSE)
        {
            gEomActive = TRUE;
            smEomAbort = FALSE;
        }

        MsgEye.Quality = pHostCmd->Quality;
        MsgEye.Target = pHostCmd->Target;
        MsgEye.LPOL = pHostCmd->LPOL;
        MsgEye.LPOU = pHostCmd->LPOU;

        MsgEye.opc = cIpcOpcPcieEyeScan;
        MsgEye.hdr.internalOnly = 1;
        MsgEye.pCallBack = (IpcCallback_t)(&NvmeCmd_PcieEyeMsg);


        MEM_COPY(&ipcAdminEyeEntry, &MsgEye, sizeof(MsgEye));

        result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminEyeEntry);
        if(result != cEcNoError)
        {
            Debug_Log(cLogHost, cLogAllLevels, ("Error result:%d\n", result));
        }
        if(logPageOffset > sizeof(EOM_Heard_t))
        {
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        Update_EOM_Heard(pHostCtx, pLogPagebuff, Start_Mea_And_Read,  pHostCmd->Quality, pHostCmd->Target, logPageOffset);

    }
    else if(MsgEye.Action == Abort_Mea_And_Clear)
    {

        MEM_CLR(gEomSaveBuf, gNvmeEOM_Inform.EOM_Size);
        MEM_CLR(pLogPagebuff, gNvmeEOM_Inform.EOM_Size);

        if(gEomActive == TRUE)
        {
            smEomAbort = TRUE;
            gEomActive = FALSE;
        }
        else if(gEomActive == FALSE)
        {
            smEomAbort = FALSE;
        }
        gNvmeEOM_Inform.EOM_Size = 0;

        if(logPageOffset > sizeof(EOM_Heard_t))
        {
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        Update_EOM_Heard(pHostCtx, pLogPagebuff, Abort_Mea_And_Clear, pHostCmd->Quality, pHostCmd->Target, logPageOffset);
    }

    return result;
}


//-----------------------------------------------------------------------------
/**
    GetLogPage PCIE eye scan

**/
//-----------------------------------------------------------------------------

DRAM_CODE void NvmeCmd_PcieEyeMsg(IpcAdminStatusEntry_t* pMsg)
{

    MsgEom2Admin *MsgPcieEye;
    MsgPcieEye =(MsgEom2Admin*)pMsg;
    EOM_Heard_t EOM_Heard = {0};
    //void* pLogPage  = (void*)gAdminCmdResMgr.pAdminXferBuff;
    uint32_t transferSize ;
    //HostAdminCmdCtx_t* pHostCmd =  (HostAdminCmdCtx_t*)gNvmeEOM_Inform.Ctx_address;
    //int64_t logPageOffset = 0;

    if(MsgPcieEye->EDG == TRUE)
    {

        //SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)EOM_GEN_COUNTER, FALSE);

        EOM_Heard.LID = cLidPcieEyeScan;
        EOM_Heard.EOMIP = completed_Mea;
        EOM_Heard.HSIZE = 0x40;    //64 bytes
        EOM_Heard.RS = ALIGN_CEIL(MsgPcieEye->RS, 4);      //include EOM_Heard_t size and padding
        EOM_Heard.EDGN = SYSINFO->d.LogInfo.d.EOM_LOG.EOM_Gen_cnt;
        EOM_Heard.LR = EOM_Revision;
        EOM_Heard.ODP = (MsgPcieEye->ODP_V << 1) | (MsgPcieEye->ODP_P);
        EOM_Heard.Lanes = 4;
        EOM_Heard.EPL = 1;
        EOM_Heard.LSPFC = MsgPcieEye->LSPFC;
        EOM_Heard.LI = rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_LINK_SPEED;
        EOM_Heard.LSIC = MsgPcieEye->LSIC;
        EOM_Heard.DS = MsgPcieEye->DS;
        EOM_Heard.ND = 4;
        EOM_Heard.MAXLR = MsgPcieEye->MAXLR;
        EOM_Heard.MAXTB = MsgPcieEye->MAXTB;
        EOM_Heard.ETGOOD = 0x07;               // 7s
        EOM_Heard.ETBETTER = 0x14;             // 20s
        EOM_Heard.ETBEST = 0x1E;               // 30S

        gNvmeEOM_Inform.EOM_Size = EOM_Heard.RS;

        MEM_COPY((uint8_t*)gEomSaveBuf, &EOM_Heard, sizeof(EOM_Heard_t));

        //cpy to buffer
        //MEM_COPY( (uint8_t*)gEomSaveBuf,(uint8_t*)pLogPage, EOM_Heard.RS);

        //pHostCmd->ctx.attr.b.xferDir = cXferD2h;

        transferSize = gNvmeEOM_Inform.EOM_Size;
        D_PRINTF(" EOM transferSize:%x\n", gNvmeEOM_Inform.EOM_Size );
        gEomActive = FALSE;

        #if (EOM_DEBUG == TRUE)
        EOM_Test((uint32_t*)gEomSaveBuf, Start_Mea_And_Read, 0, transferSize);
        #endif
        //}

    }
}




//No measurement has been started since this log page was initialized.
DRAM_CODE static void Update_EOM_Heard(HostAdminCmdCtx_t* pHostCmd ,uint8_t* pLogPagebuff, uint8_t Action, uint8_t Quality, uint16_t Target, uint32_t logPageOffset)
{
    uint32_t transferSize;
    EOM_Heard_t EOM_Heard = {0};
    if(Action == Read_LOG)
    {
        if(gEomActive == FALSE )
        {
            if(gNvmeEOM_Inform.EOM_Size == 0)
            {
                EOM_Heard.EOMIP = No_Mea;
            }
            else
            {
                EOM_Heard.EOMIP = completed_Mea;
            }
        }
        else if(gEomActive == TRUE)
        {
            EOM_Heard.EOMIP = progress_Mea;
        }
    }
    else if(Action == Start_Mea_And_Read)
    {
        EOM_Heard.EOMIP = progress_Mea;
        gNvmeEOM_Inform.EOM_Size = 0;
    }
    else if(Action == Abort_Mea_And_Clear)
    {
        EOM_Heard.EOMIP = No_Mea;
    }

    EOM_Heard.LID = cLidPcieEyeScan;
    EOM_Heard.HSIZE = 0x40;    //64 bytes
    EOM_Heard.RS = 0x40;    //64 bytes
    EOM_Heard.EDGN = smSysInfoM7->d.LogInfo.d.EOM_LOG.EOM_Gen_cnt;
    EOM_Heard.LR = EOM_Revision;
    EOM_Heard.ODP =  0x0;
    EOM_Heard.Lanes = 4;
    EOM_Heard.EPL = 1;
    EOM_Heard.LSPFC = (Action<<2)|(Quality);
    EOM_Heard.LI = rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_LINK_SPEED;
    EOM_Heard.LSIC = Target;
    EOM_Heard.DS = 0x0;
    EOM_Heard.ND = 0;
    EOM_Heard.MAXLR = 0x0;
    EOM_Heard.MAXTB = 0x0;
    EOM_Heard.ETGOOD = 0x07;               // 7s
    EOM_Heard.ETBETTER = 0x14;             // 20s
    EOM_Heard.ETBEST = 0x1E;               // 30S

    MEM_COPY( (uint8_t*)pLogPagebuff,(uint8_t*)&EOM_Heard + logPageOffset, sizeof(EOM_Heard));
    transferSize = sizeof(EOM_Heard_t);
    HostProtocol_TransferAdminData(pHostCmd, (uint8_t*)pLogPagebuff , transferSize, cNoAutoFreeBuffer, NULL);
    #if (EOM_DEBUG == TRUE)
    EOM_Test((uint32_t*)pLogPagebuff, Read_LOG, logPageOffset, sizeof(EOM_Heard_t));
    #endif

}



void InitEOM(void)
{
    if(gEomActive == TRUE)
    {
        smEomAbort = TRUE;
        gEomActive = FALSE;
    }
    else if(gEomActive == FALSE)
    {
        smEomAbort = FALSE;
    }
    gNvmeEOM_Inform.EOM_Size = 0;
    MEM_CLR(gEomSaveBuf, gNvmeEOM_Inform.EOM_Size);
}

