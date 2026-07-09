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

#include "HalIpcc.h"
#include "MemIo.h"
#include "NvmeCmds.h"
#include "NvmeStatusCodes.h"
#include "Ipc.h"
#include "Mathematics.h"
#include "Host.h"
#include "NvmeVendorUnique.h"
#include "MrvlVuCmd.h"
#include "MemAlloc.h"
#include "HalCpu.h"
#include "FirmwareConfig.h"
#include "Dram.h"

#include "FirmwareImage.h"
#include "FirmwareImageDataTypes.h"
#include "FirmwareInformation.h"
#include "TimBlock.h"

#include "MemoryMapM7.h"
#include "HostAdminVar.h"
#include "CacheInc.h"

#include "RegDfi.h"
#include "RegPcie.h"
#include "RegPcieX4Assist.h"
#include "RegPciePhyTop.h"
#include "FirmwareRevision.h"
#include "HalSflash.h"
#include "SerialFlash.h"
#include "SysInfo.h"
#include "DeviceTypes.h"
#include "NamingRule.h"
#include "NvmeAsynchronousEventRequest.h"
#include "SharedVarsSoc.h"
#include "HalNvmeController.h"
#include "HalApb.h"
#include "Svc.h"
#if (_PLP_ == PLP_INT)
#include "Plp.h"
#endif
#include "DebugDump.h"
#include "DeviceProperty.h"
#include "CharIo.h"
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
#include "PersistentEventLog.h"
#endif
#include "HalEhsmIrom.h"
#include "OtpKey.h"
#include "RegWtmBiu.h"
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
#if CO_SUPPORT_SRS_KIOXIA_VUC == FALSE
Error_t VscDeviceHWCheck(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo);
Error_t VscDeviceFWCheck(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo);
Error_t VscSysInfoOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo);
Error_t VscPurgeOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo);
Error_t VscAgingOnlyOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo);
Error_t VscInternalTableOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo);
Error_t VscFtlRelatedOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo);
Error_t VscDebugOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo);
Error_t VscAgingSwpSetting(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo);
Error_t VscSecurityOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo);
Error_t VscAsynchronousEventTriger(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo);
#if (!(CHK_FW_TYPE(FW_AGING)))
Error_t Purge_MP_Preformat(HostAdminCmdCtx_t* pHostCmd);
Error_t Purge_MP_SendMsg (HostAdminCmdCtx_t* pHostCmd);
void Purge_MP_Completion (IpcAdminStatusEntry_t* pMsg);
#endif
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
uint32_t gPurgeMpCoreBitmap = 0;
//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
ATTR_ALIGNED(8) VscFunction_t mVscCmdVectorTable[]=
{
    {VscDeviceHWCheck,               Vsc_DeviceHWCheck},
    {VscDeviceFWCheck,               Vsc_DeviceFWCheck},
    {VscSysInfoOperation,            Vsc_SysInfoOperation},
    {VscPurgeOperation,              Vsc_PurageOperation},
    {VscAgingOnlyOperation,          Vsc_AgingOnlyOperation},
    {VscFtlRelatedOperation,         Vsc_FTLRelatedOperation},
    {VscInternalTableOperation,      Vsc_InternalTableOperation},
    {VscDebugOperation,              Vsc_DebugOperation},
    {VscAgingSwpSetting,             Vsc_AgingSwpSetting},
    {VscSecurityOperation,           Vsc_SecurityOperation},
    {VscAsynchronousEventTriger,     Vsc_AEREventTriger},
    {NULL,                           0xFF}
};
static  VscFunction_t* VsccmdTableList = mVscCmdVectorTable;

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------
static void WriteOnDataTransferDone(void* pCmd);
Error_t ReadFlashIDVsc(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo);

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
     Get Funtion Information
**/
//-----------------------------------------------------------------------------
static Error_t VSC_GetVscFunInfo(VscFunction_t* pHcmdTbl, VscFunction_t* pHcmdQ, U32 cmdCode)
{
    Error_t GetVscStatus = cEcNoError;

    while(pHcmdTbl->cmdCode != 0xFF)
    {
        if (pHcmdTbl->cmdCode == cmdCode)
        {
            pHcmdQ->Fnt = pHcmdTbl->Fnt;
            return GetVscStatus;
        }
        pHcmdTbl++;
    }
    return GetVscStatus;
}

//-----------------------------------------------------------------------------
/**
    @brief Setup NVMe Vendor specific command - Admin 0xFC

    @param[in]  pHostCmd   Host command pointer

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_VscNoData(HostAdminCmdCtx_t* pHostCmd)
{
    VscAdminCommand_t* pVscCdb;
    VscInternalInfo_t  VscInternalInfo;
    VscFunction_t      fntGetFunInfo;

    pVscCdb = REINTERPRET_CAST(VscAdminCommand_t*, NvmeCmd_GetAdminCmdPointer());

    MEM_CLR(&VscInternalInfo, sizeof(VscInternalInfo_t));
    VscInternalInfo.pCdb = pVscCdb;

    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s dw12:%x\n", "VUC_FC", pVscCdb->VscDW12));

    if ((SYSINFO->d.MPInfo.d.VUCDisable) && (pVscCdb->VscDW12.all != 0x00004013))  // VSC Enable
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (VSC_GetVscFunInfo(VsccmdTableList, &fntGetFunInfo, pVscCdb->VscDW12.VscFunction) != cEcNoError)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if ((pVscCdb->Signature == SIGNATURE_CHK) &&
        (pVscCdb->NDT == 0))
    {
        switch (pVscCdb->VscDW12.VscFunction)
        {
        case Vsc_DeviceHWCheck:
        case Vsc_PurageOperation:
            pHostCmd->ctx.error = fntGetFunInfo.Fnt(pHostCmd, &VscInternalInfo);
            break;
        case Vsc_AgingOnlyOperation:
        case Vsc_FTLRelatedOperation:
        case Vsc_SecurityOperation:
        case Vsc_AEREventTriger:
        case Vsc_DebugOperation:
            pHostCmd->ctx.error = fntGetFunInfo.Fnt(pHostCmd, &VscInternalInfo);
            break;
        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        }
    }
    else
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Setup NVMe Vendor specific command - Admin 0xFD

    @param[in]  pHostCmd   Host command pointer

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_VscWrite(HostAdminCmdCtx_t* pHostCmd)
{
    VscAdminCommand_t* pVscCdb;
    VscInternalInfo_t  VscInternalInfo;
    VscFunction_t      fntGetFunInfo;

    pVscCdb = REINTERPRET_CAST(VscAdminCommand_t*, NvmeCmd_GetAdminCmdPointer());

    MEM_CLR(&VscInternalInfo, sizeof(VscInternalInfo_t));
    VscInternalInfo.pCdb        = pVscCdb;
    VscInternalInfo.pVenBuffer  = (U8*)gAdminCmdResMgr.pAdminXferBuff;
    VscInternalInfo.xferSize    = pVscCdb->NDT << 2;

    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s dw12:%x\n", "VUC_FD", pVscCdb->VscDW12));

    if (SYSINFO->d.MPInfo.d.VUCDisable)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (VSC_GetVscFunInfo(VsccmdTableList, &fntGetFunInfo, pVscCdb->VscDW12.VscFunction) != cEcNoError)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    switch (pVscCdb->VscDW12.VscFunction)
    {
    case Vsc_DeviceHWCheck:
    case Vsc_SysInfoOperation:
        break;
    default:
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if ((pVscCdb->Signature == SIGNATURE_CHK) &&
        (pVscCdb->NDT > 0) &&
        ((pVscCdb->NDT << 2) <= gAdminCmdResMgr.cAdminXferBuffSize))
    {
        MEM_CLR(VscInternalInfo.pVenBuffer, sizeof(gAdminCmdResMgr.cAdminXferBuffSize));

        pHostCmd->ctx.attr.b.xferDir = cXferH2d;
        NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, VscInternalInfo.pVenBuffer, pVscCdb->NDT * 4, cNoAutoFreeBuffer, &WriteOnDataTransferDone);
    }
    else
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Execute NVMe Vendor specific command - Admin 0xFE

    @param[in]  pHostCmd   Host command pointer

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_VscRead(HostAdminCmdCtx_t* pHostCmd)
{
    VscAdminCommand_t* pVscCdb;
    VscInternalInfo_t  VscInternalInfo;
    VscFunction_t      fntGetFunInfo;
    //uint32_t           transferSize = 0;

    pVscCdb = REINTERPRET_CAST(VscAdminCommand_t*, NvmeCmd_GetAdminCmdPointer());

    MEM_CLR(&VscInternalInfo, sizeof(VscInternalInfo_t));
    VscInternalInfo.pCdb        = pVscCdb;
    VscInternalInfo.pVenBuffer  = (U8*)gAdminCmdResMgr.pAdminXferBuff;
    VscInternalInfo.xferSize    = pVscCdb->NDT << 2;

    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s dw12:%x, dw10:%x\n", "VUC_FE", pVscCdb->VscDW12, pVscCdb->NDT));

    if (SYSINFO->d.MPInfo.d.VUCDisable)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (VSC_GetVscFunInfo(VsccmdTableList, &fntGetFunInfo, pVscCdb->VscDW12.VscFunction) != cEcNoError)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (( pVscCdb->NDT > 0) &&
        ((pVscCdb->NDT << 2) <= gAdminCmdResMgr.cAdminXferBuffSize) &&
        ( pVscCdb->Signature == SIGNATURE_CHK))
    {
        switch (pVscCdb->VscDW12.VscFunction)
        {
        case Vsc_DeviceHWCheck:
        case Vsc_DeviceFWCheck:
        case Vsc_SysInfoOperation:
        case Vsc_FTLRelatedOperation:
        case Vsc_InternalTableOperation:
        case Vsc_SecurityOperation:
            pHostCmd->ctx.error = fntGetFunInfo.Fnt(pHostCmd, &VscInternalInfo);
            break;
        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
        }
        if ((pHostCmd->ctx.error == cEcNoError) && VscInternalInfo.xferSize)
        {
            pHostCmd->ctx.attr.b.xferDir = cXferD2h;
            NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, VscInternalInfo.pVenBuffer, pVscCdb->NDT * 4, cNoAutoFreeBuffer, NULL);
        }
    }
    else
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
}

//-----------------------------------------------------------------------------
/**
    Called when the data transfer completed.

    @param[in ] pHostCmd  the command
**/
//-----------------------------------------------------------------------------
static void WriteOnDataTransferDone(void* pCmd)
{
    HostAdminCmdCtx_t *pHostCmd = REINTERPRET_CAST(HostAdminCmdCtx_t *, pCmd);
    VscAdminCommand_t *pVscCdb  = REINTERPRET_CAST(VscAdminCommand_t*, NvmeCmd_GetAdminCmdPointer());

    VscInternalInfo_t  VscInternalInfo;
    VscFunction_t      fntGetFunInfo;

    MEM_CLR(&VscInternalInfo, sizeof(VscInternalInfo_t));
    VscInternalInfo.pCdb        = pVscCdb;
    VscInternalInfo.pVenBuffer  = (U8*)gAdminCmdResMgr.pAdminXferBuff;
    VscInternalInfo.xferSize    = pVscCdb->NDT << 2;

    VSC_GetVscFunInfo(VsccmdTableList, &fntGetFunInfo, pVscCdb->VscDW12.VscFunction);

    switch (pVscCdb->VscDW12.VscFunction)
    {
    case Vsc_DeviceHWCheck:
    case Vsc_SysInfoOperation:
        pHostCmd->ctx.error = fntGetFunInfo.Fnt(pHostCmd, &VscInternalInfo);
        break;
    default:
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        break;
    }
}

//-----------------------------------------------------------------------------
/**
    VSC : Vsc Device HW Check           [FC,FD,FE]
    DW12(BYTE 0)  Function    0x10      Device HW Check
    DW12(BYTE 1)  Mode        0x00      Read Flash ID
    DW12(BYTE 1)  Mode        0x10      Read PCIE Link Status
    DW12(BYTE 1)  Mode        0x20      PLP Check
    DW13                                reserved
    DW14                                reserved
**/
//-----------------------------------------------------------------------------
Error_t VscDeviceHWCheck(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo)
{
    MEM_CLR(&pVscInternalInfo->pVenBuffer[0], gAdminCmdResMgr.cAdminXferBuffSize);
    if (pVscInternalInfo->pCdb->DW9_0.OPC == 0xFE)
    {
        switch (pVscInternalInfo->pCdb->VscDW12.VscMode)
        {
        case VSC_HW_READ_FLASHID:
            pHostCmd->ctx.error = ReadFlashIDVsc(pHostCmd, pVscInternalInfo);
            break;
        case VSC_HW_READ_SFLASHID:
        {
            // SfDeviceIndentifyId_t deviceIdentify;
            // pHostCmd->ctx.error = HalSflash_FindDeviceIdInfo(0, &deviceIdentify);
            //
            // *((U16*)pVscInternalInfo->pVenBuffer) = deviceIdentify.deviceId;
            // *((U16*)pVscInternalInfo->pVenBuffer + 1) = deviceIdentify.manufactureId;
            *((U32*)pVscInternalInfo->pVenBuffer) = HalSflash_ReadId(cSfDeviceIndex0, cSflashCmdReadIdManufacture);
            pVscInternalInfo->xferSize = pVscInternalInfo->pCdb->NDT << 2;
            break;
        }
        case VSC_HW_PCIE_CONFIG:
            if (rPciePhyTop[0].laneStatus0.b.PM_TXDCLK_PCLK_EN_LANE)
            {
                D_PRINTF("Gen:%u X:%u\n", rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_LINK_SPEED,
                                              rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_NEGO_LINK_WIDTH);
                *((U8 *)pVscInternalInfo->pVenBuffer)     = rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_LINK_SPEED;
                *((U8 *)pVscInternalInfo->pVenBuffer + 1) = rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_NEGO_LINK_WIDTH;
            }
            pVscInternalInfo->xferSize = pVscInternalInfo->pCdb->NDT << 2;
            SYSINFO->d.MPInfo.d.StationCode[0].FunctionFC |= pHostCmd->ctx.error;
            
            break;
        case VSC_HW_PCIE_DID_VID:
            //if (rPciePhyTop[0].laneStatus0.b.PM_TXDCLK_PCLK_EN_LANE)
            {
                *((U32 *)pVscInternalInfo->pVenBuffer)     = rPciePfX4.pciePfX4DeviceIdVendorId.all;
                *((U32 *)pVscInternalInfo->pVenBuffer+1)   = rPciePfX4.pciePfX4SubsystemIdSubsystemVendorId.all;
            }
            pVscInternalInfo->xferSize = pVscInternalInfo->pCdb->NDT << 2;
            break;
        case VSC_HW_READ_DRAM_DLL:
            //if (smHwInfo.d.dramDll.tag == VSC_AGING_DRAM)
            for(uint8_t x=0;x<5;x++)
            {
                *((U32 *)pVscInternalInfo->pVenBuffer + x) = rDfi.dphyDll0Ctrl[x].all;
            }
            pVscInternalInfo->xferSize = pVscInternalInfo->pCdb->NDT << 2;
            break;
        case VSC_HW_CHECK_SOC_TYPE:
        {
            FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(false);    
            svcID_e svcIdx = pFwCfg->svcRtnSts.svcIdx;
            if     (svcIdx == SVC_ID_SS)
            {
                *((U32 *)pVscInternalInfo->pVenBuffer) = 0x384;
            }
            else if(svcIdx == SVC_ID_TT)
            {
                *((U32 *)pVscInternalInfo->pVenBuffer) = 0x359;
            }
            else if(svcIdx == SVC_ID_FF)
            {
                *((U32 *)pVscInternalInfo->pVenBuffer) = 0x32E;
            }
            
            pVscInternalInfo->xferSize = pVscInternalInfo->pCdb->NDT << 2;
            break;
        }
        #if (_PLP_ == PLP_INT)
        case VSC_HW_CHECK_PLP:
        {
            IpcAdminStatusEntry_t* pEntry = NULL;
            IpcAdminCmdEntry_t msg        = {0};
            MsgVsc_t vendorCmd            = {0};
            bool cmplt                    = FALSE;
            void* pBuffer                 = NULL;

            // M7 core to M7 core don't need transfer
            pBuffer = (void *)pVscInternalInfo->pVenBuffer;

            vendorCmd.hdr.b.opCode = cExtraOpSvcPlp;    // used in Extra
            vendorCmd.subOpCode    = cVscHwCheckPLP;
            vendorCmd.pBuffer      = pBuffer;
            vendorCmd.byteCount    = pVscInternalInfo->xferSize = pVscInternalInfo->pCdb->NDT << 2;

            D_PRINTF("[ADMN] Plp pBUF|%x->|%x\n", pVscInternalInfo->pVenBuffer, pBuffer);

            // send IPCC to Core Extra
            #if 0
            do
            {
                pEntry = (void*)HalIpcc_RequestProducerQueueEntry(gAdminIpccSqMgr[cAdEx_SqSyncCmd], sizeof(MsgSync_t));
            } while (pEntry == NULL);
            Mrvl_MemCopyU32((void*)pEntry, (uint32_t*)&vendorCmd, sizeof(MsgSync_t) / 4);
            HalIpcc_UpdateProducerQueueWrPtr(gAdminIpccSqMgr[cAdEx_SqSyncCmd], sizeof(MsgSync_t));
            #else
            MEM_COPY((void *)&msg, (void *)&vendorCmd, sizeof(MsgVsc_t));
            HostAdmin_SendIpcMessage(cAdEx_SqAdminStatus, (IpcAdminCmdEntry_t *)&msg);
            #endif

            while (cmplt != TRUE)
            {
                if ((pEntry = (IpcAdminStatusEntry_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cExAd_CqSyncCmd], sizeof(MsgSync_t))) != NULL)
                {
                    //Debug_Log(cLogCommon, cLogAllLevels,("Admin get Other CQ %d Msg=%X Plp|%d\n", cDa12Ad_CqAdminStatus, pEntry, pEntry->plpTest));

                    if (pEntry->plpTest)
                    {
                        D_PRINTF("[ADMN] Plp vendor test done Health|%d%%\n", pEntry->param1);
                        //SYSINFO->d.AgingData.d.PLPInfo.Station[0] = pEntry->param1;
                        cmplt = TRUE;
                    }


                    // Update read pointer
                    HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cExAd_CqSyncCmd], sizeof(MsgSync_t)); // Buffer should be operate before pointer is updated
                    //Debug_Log(cLogCommon, cLogAllLevels,("Admin update Other CQ %d pointer\n", cDa12Ad_CqAdminStatus));
                }
                else
                {
                    HalTimer_DelayUsec(1);
                }
            }
            //SyIn_Synchronize(SI_AREA_AGING, SYSINFO_WRITE, SI_SYNC_BY_AGING);

            break;
        }
        #endif

        case VSC_HW_CHECK_PLP_PCCNT:
        case VSC_HW_VPD_INITIAL:
        case VSC_HW_VPD_READ:
        case VSC_HW_NOR_TEST:
        case VSC_HW_NAND_TEST:
            pHostCmd->ctx.error = cEcError;
            break;

        case VSC_HW_DRAM_VENDOR:
            *((U32 *)pVscInternalInfo->pVenBuffer) = (U32) ((HalApb_GetGpioInputValue(4) << 1) | (HalApb_GetGpioInputValue(5)));//(U32)Dram_GetVendor();
            pVscInternalInfo->xferSize = pVscInternalInfo->pCdb->NDT << 2;
            break;
        case VSC_HW_DRAM_ECC_TEST:
        case VSC_HW_DRAM_ECC_CHECK:
        default:
            pHostCmd->ctx.error = cEcError;
            break;
        }
    }
    else if (pVscInternalInfo->pCdb->DW9_0.OPC == 0xFD)
    {
        //if (pVscInternalInfo->pCdb->VscDW12.VscMode == VSC_HW_VPD_WRTIE)
        pHostCmd->ctx.error = cEcError;
    }
    else if (pVscInternalInfo->pCdb->DW9_0.OPC == 0xFC)
    {
        //if (pVscInternalInfo->pCdb->VscDW12.VscMode == VSC_HW_VPD_WRTIE)
        //if (pVscInternalInfo->pCdb->VscDW12.VscMode == VSC_HW_NOR_TEST)
        pHostCmd->ctx.error = cEcError;
    }
    return pHostCmd->ctx.error;
}

//-----------------------------------------------------------------------------
/**
    VSC : Device FW Check               [FE]
    DW12(BYTE 0)  Function    0x11      Device FW Check
    DW12(BYTE 1)  Mode        0x00      Check Model
    DW12(BYTE 1)  Mode        0x40      Read FW Version
    DW13                                FW Version OP.
    DW14                                reserved
**/
//-----------------------------------------------------------------------------
Error_t VscDeviceFWCheck(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo)
{
    uint8_t fwSlot = 0;

    MEM_CLR(&pVscInternalInfo->pVenBuffer[0], gAdminCmdResMgr.cAdminXferBuffSize);
    switch (pVscInternalInfo->pCdb->VscDW12.VscMode)
    {
    case VSC_FW_READFWCONFIG:
    {
        FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(false);
        VscFwConfig_t *pFwConfig = (VscFwConfig_t*) pVscInternalInfo->pVenBuffer;
        U8 VSC_StrLen;
        DeviceProperty_t* pDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;

        for (VSC_StrLen = 0; VSC_StrLen < pMenu.nItems; VSC_StrLen++)
        {
            MEM_COPY(pVscInternalInfo->pVenBuffer + pMenu.pMenuItems[VSC_StrLen].Info_Add,
                     pMenu.pMenuItems[VSC_StrLen].ModelInfo,
                     sizeof(pMenu.pMenuItems[VSC_StrLen].ModelInfo));
        }

        *((U32 *)pFwConfig->VscBufferSizeInByte)     = cNvmeScratchBufferSize;
        *((U32 *)pFwConfig->SysinfoBufferSizeInByte) = SYSINFO_CACHE_SIZE;

        MEM_COPY(pFwConfig->PcbaSn, (void*)pDeviceproperty->productInfo.pcbSN.pcbSerialNumber, sizeof(pFwConfig->PcbaSn));
        MEM_COPY(pFwConfig->DriveSn, (void*)pDeviceproperty->productInfo.serialNumber.serialNumber, sizeof(pFwConfig->DriveSn));

        // MEM_COPY(pFwConfig->FwSvnRevision, &FwVersion[0], 16);
        MEM_COPY(pFwConfig->FwSvnRevision, _SRC_REV_, 16);

        pFwConfig->FatalError.AsicErrorCode      = 0;
        pFwConfig->FatalError.NandErrorCode      = 0;
        pFwConfig->FatalError.DramErrorCode      = 0;
        pFwConfig->FatalError.SpiErrorCode       = 0;
        pFwConfig->FatalError.OthersErrorCode    = 0;

        pFwConfig->Cluster.ClusterType           = 0;
        pFwConfig->Cluster.ClusterUnitSizeInMB   = gNfInfo.numDie * gNfInfo.sizePage * gNfInfo.numPlane * (gNfInfo.numPage - gNfInfo.numProgUnit) >> MBYTE_BIT;
        //pFwConfig->Cluster.ClusterCountIntrinsic = (SYSINFO->d.FtlData.d.EndIdx - SYSINFO->d.FtlData.d.StartIdx) + 1;
        // pFwConfig->Cluster.ClusterCountCurrent   = pFwConfig->Cluster.ClusterCountIntrinsic - smBadPoolBlkCnt;
        pFwConfig->Cluster.ClusterCountMinimum   = (JEDEC_GB_TO_LBA_512B(gNfInfo.userCapacity) / 2 / KBYTE) / (pFwConfig->Cluster.ClusterUnitSizeInMB);
        pFwConfig->Cluster.EraseCountEntrySize   = ERASE_COUNT;
        pFwConfig->Cluster.ValidCountEntrySize   = VALID_COUNT;

        MEM_COPY(pFwConfig->NandInfo.NandFlashId, gNfInfo.id, 6);
        pFwConfig->NandInfo.ChCnt                = gNfInfo.numCh;
        pFwConfig->NandInfo.CeCnt                = gNfInfo.numCe;
        pFwConfig->NandInfo.LunCnt               = gNfInfo.numLun;
        pFwConfig->NandInfo.DieCnt               = gNfInfo.numDie;

        pFwConfig->NandInfo.PlaneWrite           = gNfInfo.numPlane;
        pFwConfig->NandInfo.PlaneRead            = gNfInfo.numPlane;
        pFwConfig->NandInfo.LaaSizeByte          = MBU_SIZE;
        pFwConfig->NandInfo.PageSizeInByte       = gNfInfo.sizeFullPage >> KBYTE_BIT;
        pFwConfig->NandInfo.PageCntInBlk         = gNfInfo.numPage;
        pFwConfig->NandInfo.UnitWriteSizeInKByte = gNfInfo.numCh *
                                                  gNfInfo.numPlane *
                                                  gNfInfo.numProgUnit *
                                                 (gNfInfo.sizePage >> KBYTE_BIT);
        pFwConfig->DramInfo.DramSizeInMB         = pFwCfg->ddrInfo.size;
        pFwConfig->DramInfo.DramNumberOfCs       = pFwCfg->ddrInfo.numCS; 

        pVscInternalInfo->xferSize = pVscInternalInfo->pCdb->NDT << 2;
        //pHostCmd->ctx.error = cEcError;
        break;
    }
    case VSC_FW_READ_FW_VERSION:
        if (SYSINFO->d.MiscData.d.FwSlot.bootFwSlot) 
        {
            fwSlot = (uint8_t)SYSINFO->d.MiscData.d.FwSlot.bootFwSlot - 1;
        }

        //Main Version
        if (pVscInternalInfo->pCdb->VscDW13 == 0)
        {
            // MEM_COPY((uint8_t *)pVscInternalInfo->pVenBuffer, SYSINFO->d.MiscData.d.FwSlot.slotCfg[fwSlot].FW_ID_L, 7);
            MEM_COPY((uint8_t *)pVscInternalInfo->pVenBuffer, SYSINFO->d.MiscData.d.FwSlot.slotCfg[fwSlot].internalFWRev, 7);
            pVscInternalInfo->xferSize = pVscInternalInfo->pCdb->NDT << 2;
        }
        else if(pVscInternalInfo->pCdb->VscDW13 == 1)
        {
            // MEM_COPY((uint8_t *)pVscInternalInfo->pVenBuffer, SYSINFO->d.MiscData.d.FwSlot.slotCfg[fwSlot].FW_ID_L, 8);
            MEM_COPY((uint8_t *)pVscInternalInfo->pVenBuffer, SYSINFO->d.MiscData.d.FwSlot.slotCfg[fwSlot].internalFWRev, 8);
            pVscInternalInfo->xferSize = pVscInternalInfo->pCdb->NDT << 2;
        }
        else
        {
            pHostCmd->ctx.error = cEcError;
        }
        break;

    case VSC_FW_READ_BOOT_VERSION:
    {
        #if 0
        SfDeviceIndex_t            deviceId = cSfDeviceIndex0;
        SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
        TimHeader_t   TimHdr;
        ImageHeader_t ImageHdr;

        // Boot Code Version
        // Get IceLoader version
        HalSflash_Read(deviceId, (void*)&TimHdr, SFH_ADDR(LOADER), sizeof(TimHeader_t), pSfDevices);
        MEM_COPY((uint8_t *)pVscInternalInfo->pVenBuffer, (void*)&TimHdr.softwareProtVersion, sizeof(U32));

        // Get SBL version
        HalSflash_Read(deviceId, (void*)&TimHdr, SFH_ADDR(SBL), sizeof(TimHeader_t), pSfDevices);
        MEM_COPY((uint8_t *)pVscInternalInfo->pVenBuffer + 8, (void*)&TimHdr.softwareProtVersion, sizeof(U32));

        // Get Main version
        HalSflash_Read(deviceId, (void*)&ImageHdr, SFH_ADDR(FW), sizeof(ImageHeader_t), pSfDevices);
        MEM_COPY((uint8_t *)pVscInternalInfo->pVenBuffer + 8, (void*)&ImageHdr.firmwareInformation.firmwareRevision, 8);

        pVscInternalInfo->xferSize = pVscInternalInfo->pCdb->NDT << 2;
        // pHostCmd->ctx.error = cEcError;
        #else

        //Boot Version
        MEM_COPY((uint8_t *)pVscInternalInfo->pVenBuffer, FW_REVISION, 8);
        if (SYSINFO->d.MiscData.d.FwSlot.bootFwSlot)
        {
            if (SYSINFO->d.MiscData.d.FwSlot.slotCfg[0].tag == TAG_FW_CONFIGURATION)
            {
                //Main(Slot 1) Version
                MEM_COPY((uint8_t *)pVscInternalInfo->pVenBuffer + 16, SYSINFO->d.MiscData.d.FwSlot.slotCfg[0].fwRevision, 8);
                *((U8 *)pVscInternalInfo->pVenBuffer+0x17) = ' ';
            }
            if (SYSINFO->d.MiscData.d.FwSlot.slotCfg[1].tag == TAG_FW_CONFIGURATION)
            {
                //Main(Slot 2) Version
                MEM_COPY((uint8_t *)pVscInternalInfo->pVenBuffer + 24, SYSINFO->d.MiscData.d.FwSlot.slotCfg[1].fwRevision, 8);
                *((U8 *)pVscInternalInfo->pVenBuffer+0x1F) = ' ';
            }
        }
        else
        {
            //Main(Slot 1) Version
            MEM_COPY((uint8_t *)pVscInternalInfo->pVenBuffer + 16, FW_REVISION, 8);
            *((U8 *)pVscInternalInfo->pVenBuffer+0x17) = ' ';
            if (SYSINFO->d.MiscData.d.FwSlot.activeFwSlot == 2)
            {
                //Main(Slot 2) Version
                MEM_COPY((uint8_t *)pVscInternalInfo->pVenBuffer + 24, SYSINFO->d.MiscData.d.FwSlot.slotCfg[1].fwRevision, 8);
                *((U8 *)pVscInternalInfo->pVenBuffer+0x1F) = ' ';
            }
        }
        #endif
        break;
    }
    default:
        pHostCmd->ctx.error = cEcError;
        break;
    }
    pVscInternalInfo->xferSize = pVscInternalInfo->pCdb->NDT << 2;
    return pHostCmd->ctx.error;
}

//-----------------------------------------------------------------------------
/**
    VSC : SysInfo Read / Write Operation   [FE,FD]
    DW12(BYTE 0)  Function      0x12    SI Operation
    DW12(BYTE 1)  Mode          0x00    SI Read
                                0x01    SI Write
    DW13                                Offset
    DW14                                OP. Length
**/
//-----------------------------------------------------------------------------
Error_t VscSysInfoOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo)
{
    VscSubData_t*   pDwData;
    U32             opAddr = 0, opAddrEnd;
    U8              header = 0;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    gDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;
    pDwData = (VscSubData_t*)&pVscInternalInfo->pCdb->VscDW13;

    if ((pDwData->si.VscSiOffset + pVscInternalInfo->xferSize > SYSINFO_CACHE_SIZE) || (pDwData->si.VscSiOpLen > pVscInternalInfo->xferSize))
    {
        Debug_Log(cLogAdminVendor, cLogWarning, ("boundary check failure\n"));
        Debug_Log(cLogAdminVendor, cLogWarning, ("offset.size|0x%x.0x%x > 0x%x or length:0x%x > xferSize:0x%x\n",
                                                pDwData->si.VscSiOffset, pVscInternalInfo->xferSize, SYSINFO_CACHE_SIZE,
                                                pDwData->si.VscSiOpLen, pVscInternalInfo->xferSize));
        pHostCmd->ctx.error = cEcError;
        return pHostCmd->ctx.error;
    }

    // Finf Area
    opAddr     = pDwData->si.VscSiOffset;
    opAddrEnd  = pDwData->si.VscSiOffset;
    opAddrEnd += (pVscInternalInfo->pCdb->VscDW12.VscMode == VSC_SI_READ) ? (pVscInternalInfo->xferSize - 1) : pDwData->si.VscSiOpLen - 1;
    Debug_Log(cLogAdminVendor, cLogDebug, ("SysInfo %s 0x%x 0x%x\n", (pVscInternalInfo->pCdb->VscDW12.VscMode == VSC_SI_READ) ? "Read" : "Write", pDwData->si.VscSiOffset, pVscInternalInfo->xferSize));
    for (header = 0; header < cSiNumberOfArea; header++)
    {
        if (opAddr >= SYSINFO->d.Header.d.SubHeader[header].d.dwDataOffset &&
            opAddr < (SYSINFO->d.Header.d.SubHeader[header].d.dwDataOffset + SYSINFO->d.Header.d.SubHeader[header].d.dwDataSize))
        {
            // out of boundary
            if (opAddrEnd >= (SYSINFO->d.Header.d.SubHeader[header].d.dwDataOffset + SYSINFO->d.Header.d.SubHeader[header].d.dwDataSize))
            {
                Debug_Log(cLogAdminVendor, cLogWarning, ("Out Of boundary\n"));
                pHostCmd->ctx.error = cEcError;
                return pHostCmd->ctx.error;
            }
            break;
        }
    }

    if ((pVscInternalInfo->pCdb->DW9_0.OPC == 0xFE) &&
        (pVscInternalInfo->pCdb->VscDW12.VscMode == VSC_SI_READ))
    {
        if ((SYSINFO->d.Header.d.SubHeader[header].d.accessCap.d.vscR) || (pDwData->si.VscSiOffset == 0))
        {
            MEM_COPY(pVscInternalInfo->pVenBuffer, &SYSINFO->all[pDwData->si.VscSiOffset], pVscInternalInfo->xferSize);
        }
        else
        {
            Debug_Log(cLogAdminVendor, cLogWarning, ("Area|%d can not read\n", header));
            pHostCmd->ctx.error = cEcError;
        }
    }
    else if ((pVscInternalInfo->pCdb->DW9_0.OPC == 0xFD) &&
             (pVscInternalInfo->pCdb->VscDW12.VscMode == VSC_SI_WIRTE))
    {
        if (SYSINFO->d.Header.d.SubHeader[header].d.accessCap.d.vscW)
        {
            uint8_t defaultSN[4] = {AscToNum('0'), AscToNum('0'), AscToNum('2'), AscToNum('4')};
            uint8_t defaultEUI64[3];

            defaultEUI64[0] = (AscToNum('3') << 4) | AscToNum('8');
            defaultEUI64[1] = (AscToNum('F') << 4) | AscToNum('6');
            defaultEUI64[2] = (AscToNum('0') << 4) | AscToNum('1');
            if (pDwData->si.VscSiOffset == MPINFO_SN_OFFSET)
            {
                if (MEM_CMP((void*)&defaultSN[0], (void*)&pVscInternalInfo->pVenBuffer[0], sizeof(defaultSN)))
                {
                    MEM_COPY((void*)&SYSINFO->d.MPInfo.d.SerialNumberDrive[0], (void*)&pVscInternalInfo->pVenBuffer[0], 12);
                    MEM_COPY((void*)&gDeviceproperty->productInfo.serialNumber.serialNumber[0], (void*)&pVscInternalInfo->pVenBuffer[0], 12);
                    D_PRINTF("SYSINFO SN|");
                    for (uint8_t i = 0; i < 12; i++)
                    {
                        D_PRINTF("%02X ", SYSINFO->d.MPInfo.d.SerialNumberDrive[i]);
                    }
                    D_PRINTF("\n");
                }
                UpdateIdentifyControllerData();
                devProp_Write(deviceId, (uint32_t)gDeviceproperty, sizeof(DeviceProperty_t), pSfDevices);
            }
            if (pDwData->si.VscSiOffset == MPINFO_EUI64_OFFSET)
            {
                if (defaultEUI64[0] == pVscInternalInfo->pVenBuffer[0] && defaultEUI64[1] == pVscInternalInfo->pVenBuffer[1] && defaultEUI64[2] == pVscInternalInfo->pVenBuffer[2])
                {
                    MEM_COPY((void*)&SYSINFO->d.MPInfo.d.EUI64[0], (void*)&pVscInternalInfo->pVenBuffer[0], 8);
                    MEM_COPY((void*)&gDeviceproperty->productInfo.eui64.eui_64[0], (void*)&pVscInternalInfo->pVenBuffer[0], 8);
                    D_PRINTF("SYSINFO EUI64|");
                    for (uint8_t i = 0; i < 8; i++)
                    {
                        D_PRINTF("%02X ", SYSINFO->d.MPInfo.d.EUI64[i]);
                    }
                    D_PRINTF("\n");
                }
                UpdateIdentifyControllerData();
                devProp_Write(deviceId, (uint32_t)gDeviceproperty, sizeof(DeviceProperty_t), pSfDevices);
            }
            
            if(pDwData->si.VscSiOffset == MPINFO_FC_OFFSET)
            {
                MEM_COPY((void*)&SYSINFO->d.MPInfo.d.StationCode[0].FunctionFC, (void*)&pVscInternalInfo->pVenBuffer[0], 0x02);
                D_PRINTF("SYSINFO FunctionFC status|0x%2x\n", SYSINFO->d.MPInfo.d.StationCode[0].FunctionFC);
            }
            else
            {
                D_PRINTF("Copy SYsinfo\n");
                MEM_COPY(&SYSINFO->all[pDwData->si.VscSiOffset], pVscInternalInfo->pVenBuffer, pDwData->si.VscSiOpLen);
            }
            SyIn_Synchronize(BIT(header), SYSINFO_WRITE, SI_SYNC_BY_SYSINFO, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
        }
        else
        {
            Debug_Log(cLogAdminVendor, cLogWarning, ("Area can not write\n"));
            pHostCmd->ctx.error = cEcError;
        }
    }
    else
    {
        pHostCmd->ctx.error = cEcError;
    }
    return pHostCmd->ctx.error;
}

//-----------------------------------------------------------------------------
/**
    VSC : Purge Operation               [FC]
    DW12(BYTE 0)  Function    0x13      Purge Operation
    DW12(BYTE 1)  Mode        0x00      MP Preformat
    DW13                                Purge OP.
    DW14                                reserved
**/
//-----------------------------------------------------------------------------
Error_t VscPurgeOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo)
{
    VscSubData_t* pDwData;
    pDwData = (VscSubData_t*)&pVscInternalInfo->pCdb->VscDW13;

    switch (pVscInternalInfo->pCdb->VscDW12.VscMode)
    {
        case VSC_PG_VUC_DISABLE:
            if (pVscInternalInfo->pCdb->VscDW12.Dw12Byte2 == 0x01)
            {
                SYSINFO->d.MPInfo.d.VUCDisable = 1;
                SyIn_Synchronize(SI_AREA_MPINFO, SYSINFO_WRITE, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
            }
            else if (pVscInternalInfo->pCdb->VscDW12.Dw12Byte2 == 0x00)
            {
                SYSINFO->d.MPInfo.d.VUCDisable = 0;
                SyIn_Synchronize(SI_AREA_MPINFO, SYSINFO_WRITE, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
            }
            else
            {
                pHostCmd->ctx.error = cEcError;
            }
            break;

        case VSC_PG_FORMAT_MP:
        #if (!(CHK_FW_TYPE(FW_AGING)))
            if (Purge_MP_Preformat(pHostCmd) != cEcNoError)
            {
                pHostCmd->ctx.error = cEcError;
                SYSINFO->d.MPInfo.d.StationCode[0].FunctionFC = PREFORMAT_ERROR;
            }
            else
            {
                pHostCmd->ctx.error = cEcNoError;
                SYSINFO->d.MPInfo.d.StationCode[0].FunctionFC = cEcNoError;
            }
            SyIn_Synchronize(SI_AREA_MPINFO, SYSINFO_WRITE, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
            break;
        #endif
        default:
            pHostCmd->ctx.error = cEcError;
            break;
    }
    return pHostCmd->ctx.error;
}

//-----------------------------------------------------------------------------
/**
    VSC : VscAgingOnly Operation      [FC]
    DW12(BYTE 0)  Function    0x14    Aging Operation
    DW12(BYTE 1)  Mode        0x00    Erase NAND Flash
                              0x01    Scandefect
                              0x02    Aging Batch
                              0x03    PList Operation
    DW13                              Ag-Plist OP.
    DW14                              reserved
**/
//-----------------------------------------------------------------------------
Error_t VscAgingOnlyOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo)
{
    VscSubData_t* pDwData;
    //MsgSeq_t*     msg;
    U8            loop;

    pDwData = (VscSubData_t*)&pVscInternalInfo->pCdb->VscDW13;

    switch (pVscInternalInfo->pCdb->VscDW12.VscMode)
    {
    case VSC_AG_ERASE_NANDFLASH:
        /*msg                 = (MsgSeq_t*)pVscInternalInfo->pVscMsg;
        msg->opcode         = VSC_COREDBG_CMD_ERASEALL;
        msg->paa.all32      = 0;
        msg->paa.b.block    = (SYSINFO_NAND_SBLK_BEGIN + SYSINFO_NAND_SBLK_COUNT);
        Host_IpcSendCoreVsc(pVscInternalInfo->pVscMsg, cSfnVscSeq, pVscInternalInfo->pVenBuffer, TRUE);
        */
        break;

    case VSC_AG_SCAN_DEFECT:
        /*if ((SYSINFO->d.Header.d.SubHeader[cSiAreaPlist2].d.dwValidTag     != SI_TAG_PLIST2)  ||
            (SYSINFO->d.Header.d.SubHeader[cSiAreaPlistCount].d.dwValidTag != SI_TAG_PLSTCNT))
        {
            msg         = (MsgSeq_t*)pVscInternalInfo->pVscMsg;
            msg->opcode = VSC_NANDDBG_CMD_SCANDEFECT;
            msg->mode   = VSC_NANDDBG_MODE_NOSAVEPLIST;
            Host_IpcSendCoreVsc(pVscInternalInfo->pVscMsg, cSfnVscSeq, pVscInternalInfo->pVenBuffer, TRUE);
        }
        else
        {
            D_PRINTF("PList2 already valid\n");
        }*/
        break;

    case VSC_AG_AGING_BATCH:
        //Debug_Log(cLogAdminVendor, cLogInfo, ("AgLoop[%d], AgEnable[%d]\n", pDwData->ag.VscAgLoop, pDwData->ag.VscAgEn));

        // SYSINFO->d.AgingData.d.AgIdentify = DISABLE;

        // if (pDwData->ag.VscAgMode != 1)
        // {
        //     MEM_CLR(SYSINFO->d.AgingData.all, sizeof(tSI_PAYLOAD_AGING));
        //     SYSINFO->d.AgingData.d.AgMode = pDwData->ag.VscAgMode;
        // }

        // SYSINFO->d.Header.d.SubHeader[cSiAreaAgingData].d.dwValidTag  = SI_TAG_AGING;
        // SYSINFO->d.Header.d.SubHeader[cSiAreaMPInfo].d.dwValidTag     = SI_TAG_MPINFO;

        // SYSINFO->d.AgingData.d.AgEnable                               = pDwData->ag.VscAgEn; // enable
        // SYSINFO->d.MPInfo.d.AgingMode                                 = pDwData->ag.VscAgEn;

        // SYSINFO->d.AgingData.d.RerunInfo.Count                        = 0x00;
        // SYSINFO->d.AgingData.d.RerunInfo.RecordError                  = U16_MAX;
        // SYSINFO->d.AgingData.d.AgErrorCode                            = U16_MAX;
        // SYSINFO->d.AgingData.d.LoopInfo.Target                        = pDwData->ag.VscAgLoop;// loop
        // SYSINFO->d.AgingData.d.LoopInfo.GLevel                        = pDwData->ag.VscAgGLevelLoop;
        // SYSINFO->d.AgingData.d.LoopInfo.OdtSetting                    = pDwData->ag.VscAgSettingOdt;
        // SYSINFO->d.AgingData.d.LoopInfo.DataCycle                     = pDwData->ag.VscAgDataCycle;
        // SYSINFO->d.AgingData.d.ErrInfo.LoopDieCheck                   = pDwData->ag.VscAgDieCheck;
        // SYSINFO->d.MPInfo.d.LoopTarget                                = pDwData->ag.VscAgLoop;
        // SYSINFO->d.MPInfo.d.AgingLED                                  = 0x4C;


        // D_PRINTF("AgIdentify Flag|0x%x AgEnable|%d\n", SYSINFO->d.AgingData.d.AgIdentify, SYSINFO->d.AgingData.d.AgEnable);

        // SyIn_Synchronize(SI_AREA_MISC|SI_AREA_MPINFO|SI_AREA_AGING, SYSINFO_WRITE, SI_SYNC_BY_AGING, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
        break;

    case VSC_AG_THRESHOLD:
        // SYSINFO->d.AgingData.d.SbkInfo.OpThreshold     = pDwData->thshd.VscThresholdSbkOp;
        // SYSINFO->d.AgingData.d.ErrInfo.MaxRRCnt        = pDwData->thshd.VscThresholdMaxRRC;
        // SYSINFO->d.AgingData.d.LoopInfo.SuspendWlCycle = pDwData->thshd.VscSuspendWlCycle;
        // SyIn_Synchronize(SI_AREA_AGING, SYSINFO_WRITE, SI_SYNC_BY_AGING, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
        break;
    case VSC_AG_CLEARTCG:
        #if 0 //CHK_FW_TYPE(FW_AGING)
            MEM_CLR(&SYSINFO->d.Security.d.Misc.d.TcgMisc, sizeof(tSI_TCG_MISC));
            SyIn_Synchronize(SI_AREA_SECURITY, SYSINFO_WRITE, SI_SYNC_BY_AGING, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
        #endif
        break;

    case VSC_AG_PLPTHRESHOLD:
        //SYSINFO->d.AgingData.d.PLPInfo.FailThreshold = pDwData->plp.VscThresholdCnt;
        //SyIn_Synchronize(SI_AREA_AGING, SYSINFO_WRITE, SI_SYNC_BY_AGING);
        break;

    case VSC_AG_ERDT_BATCH :
        #if 0 //AGING_ERDT_EN == ENABLE
        if ((pDwData->erdt.VscErdtRatio >= 100) || (pDwData->erdt.VscErdtRatio <= 0))
        {
            pHcmdQ->error = cEcError;
        }
        else
        {
            SYSINFO->d.AgingEI.d.RandomBlkList.Ratio = pDwData->erdt.VscErdtRatio;
            SyIn_Synchronize(SI_AREA_AGINGEI, SYSINFO_WRITE, SI_SYNC_BY_AGING, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
        }
        #endif
        break;

    default:
        pHostCmd->ctx.error = cEcError;
        break;
    }
    return pHostCmd->ctx.error;
}

//-----------------------------------------------------------------------------
/**
    VSC : FTL-Related Operation         [FC,FE]
    DW12(BYTE 0)  Function      0x15    FTL Operation
    DW12(BYTE 1)  Mode          0x00    Disk Lock (Read Only)
                                0x01    Read NAND Flush Count
                                0x10    ECC Insert
                                0x11    ECC Delete
                                0x12    ECC Delete
    DW13                                reserved
    DW14                                reserved
**/
//-----------------------------------------------------------------------------
Error_t VscFtlRelatedOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo)
{
    return pHostCmd->ctx.error;
}

//-----------------------------------------------------------------------------
/**
    VSC : Internal Table Operation    [FE]
    DW12(BYTE 0)  Function    0x16    Internal Table Operation
    DW12(BYTE 1)  Mode        0x00    Read Erase Count Table
                              0x01    Read Valid Count Table
                              0x02    Read GList
                              0x03    Read ECC Table
    DW13                              Offset/Laa
    DW14                              reserved/Len
**/
//-----------------------------------------------------------------------------
Error_t VscInternalTableOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo)
{
    IpcAdminStatusEntry_t* pEntry;
    VscSubData_t* pDwData;
    uint8_t cmplt = FALSE;
    pDwData = (VscSubData_t*)&pVscInternalInfo->pCdb->VscDW13; // 13 14
    MEM_CLR(&pVscInternalInfo->pVenBuffer[0], gAdminCmdResMgr.cAdminXferBuffSize);

    do
    {
        pEntry = (void*)HalIpcc_RequestProducerQueueEntry(gAdminIpccSqMgr[cAdBuff_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));
    } while (pEntry == NULL);

    pEntry->opcode = cBufferOpVUC;
    pEntry->param3 = ((uint32_t)(pVscInternalInfo->pVenBuffer - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR)); // change to cpu addr

    switch (pVscInternalInfo->pCdb->VscDW12.VscMode)
    {
        case VSC_TB_READ_ERASE_CNT:
        {
            if (pDwData->tb.VscTbHeadTag == 0x01) // header form
            {
                pEntry->param1 = VSC_TB_READ_ERASE_CNT;
                pEntry->param2 = pDwData->tb.VscTbHeadTag;
            }
            #if (0)
            else if (pDwData->tb.VscTbHeadTag == 0x00) // payload form
            {
                /* code */
            }
            #endif
            break;
        }
        case VSC_TB_READ_GLIST:
        {
            if (pDwData->tb.VscTbHeadTag == 0x01) // header form
            {
                pEntry->param1 = VSC_TB_READ_GLIST;
                pEntry->param2 = pDwData->tb.VscTbHeadTag;

            }
            else if (pDwData->tb.VscTbHeadTag == 0x00) // payload form
            {
                pEntry->param1 = VSC_TB_READ_GLIST;
                pEntry->param2 = pDwData->tb.VscTbHeadTag;
            }
            break;
        }
        case VSC_TB_READ_VAILD_CNT:
        {
            if (pDwData->tb.VscTbHeadTag == 0x01) // header form
            {
                pEntry->param1 = VSC_TB_READ_VAILD_CNT;
                pEntry->param2 = pDwData->tb.VscTbHeadTag;

            }
            else if (pDwData->tb.VscTbHeadTag == 0x00) // payload form
            {
                pEntry->param1 = VSC_TB_READ_VAILD_CNT;
                pEntry->param2 = pDwData->tb.VscTbHeadTag;
            }
            break;
        }
        default:
            pHostCmd->ctx.error = cEcError;
            break;
    }
    HalIpcc_UpdateProducerQueueWrPtr(gAdminIpccSqMgr[cAdBuff_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));

    while (cmplt != TRUE)
    {
        if ((pEntry = (IpcAdminStatusEntry_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cBuf2Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t))) != NULL)
        {
            if (pEntry->opcode == cBufferOpVUC)
            {
                Debug_Log(cLogAdminVendor, cLogInfo, ("[ADMN] mode|%d head|%d addr|0x%x\n", pEntry->param1, pEntry->param2, pEntry->param3));
                Debug_Log(cLogAdminVendor, cLogInfo, ("[ADMN] buffer[0]|%x buffer[1]|%x\n", pVscInternalInfo->pVenBuffer[0], pVscInternalInfo->pVenBuffer[1]));
                cmplt = TRUE;
            }
            HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cBuf2Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t));
        }
    }
    Debug_Log(cLogAdminVendor, cLogInfo, ("[ADMN] cmplt|%d\n", cmplt));

    return pHostCmd->ctx.error;
}

//-----------------------------------------------------------------------------
/**
    VSC : Debuge Table Operation    [FE]
    DW12(BYTE 0)  Function    0x17    Debug Operation
    DW12(BYTE 1)  Mode        0x00
                              0x01
                              0x02
                              0x03
    DW13
    DW14                              reserved/Len
**/
//-----------------------------------------------------------------------------
Error_t VscDebugOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo)
{

    switch (pVscInternalInfo->pCdb->VscDW12.VscMode)
    {
        case 0x01:
            smSrsVucInfo.operationMode = (pVscInternalInfo->pCdb->VscDW13) ? 1:0;
            HalNvme_ControllerSetCstsCfs(0);
            break;

        default:
            pHostCmd->ctx.error = cEcError;
            break;
    }
    return pHostCmd->ctx.error;
}
//-----------------------------------------------------------------------------
/**
    VSC : VscAgingSwpSetting Operation
    DW12(BYTE 0)  Function    0x19    Aging Dram Operation
    DW12(BYTE 1)  Mode        0x00    Dram Dll Interval
                              0x01    Dram Sweep Dll
                              0x02    Clear Deploy
                              0x03    Dram Dll Default
                              0x04    Clear Dll
    DW13                              Dll Value.
    DW14                              reserved
**/
//-----------------------------------------------------------------------------
Error_t VscAgingSwpSetting(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo)
{
    return pHostCmd->ctx.error;
}

//-----------------------------------------------------------------------------
/**
    VSC : VscSecurityOperation
    DW12(BYTE 0)  Function    0x1A    Security Operation
    DW12(BYTE 1)  Mode        0x20    Secure Boot Enable
                              0x21    Secure Boot State Check
    DW13                              LCS selection
    DW14                              reserved
    DEPLOY state needs to satisfy: secure_boot_lock, encrypted_boot_lock, measured_boot_lock, and rkek_lock are provisioned
             Shadow register read: 19000118[10]      19000118[11]         19000118[12]            1900011C[5]
**/
//-----------------------------------------------------------------------------
Error_t VscSecurityOperation(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo)
{
    uint32_t lifeCycleStatus;
    switch (pVscInternalInfo->pCdb->VscDW12.VscMode)
    {
        case VSC_SECUREBOOTENABLE:
            if (pVscInternalInfo->pCdb->VscDW13 == SECURE_PROVISION)
            {
                D_PRINTF("[VUC] Life cycle advanced: PROVISION\n");
                pHostCmd->ctx.error = Ehsm_LcsAdvance(cLifeCycleStateProvisioned);
                if (pHostCmd->ctx.error) D_PRINTF("Check life cycle status!\n");
                pHostCmd->ctx.error = Ehsm_SecureBootProvision(cSecureBoot, cPkcsPssSha256_3K, 64, (void *)HalCpu_GetAxiAddr((uint64_t)&RSA_KEY_Zero), (void *)HalCpu_GetAxiAddr((uint64_t)&RSA_KEY_One), (void *)HalCpu_GetAxiAddr((uint64_t)&RSA_KEY_Two), (void *)HalCpu_GetAxiAddr((uint64_t)&RSA_KEY_Three));
            }
            else if (pVscInternalInfo->pCdb->VscDW13 == SECURE_DEPLOY)
            {
                D_PRINTF("[VUC] Burning not supporting field: encrypted_boot_lock, easured_boot_lock, and rkek_lock...\n");
                pHostCmd->ctx.error = Ehsm_EncryptedBootProvision(cNonEncryptedBoot, cAesGcm256, 0, NULL, NULL, NULL, NULL);
                if (pHostCmd->ctx.error) break;
                pHostCmd->ctx.error = Ehsm_MeasuredBootProvision(cNonMeasuredBoot, cSp80090Drbg, NULL);
                if (pHostCmd->ctx.error) break;
                pHostCmd->ctx.error = Ehsm_RkekProvision(cSp80090Drbg, NULL);
                D_PRINTF("[VUC] Life cycle advanced: DEPLOY\n");
                if (pHostCmd->ctx.error) break;
                pHostCmd->ctx.error = Ehsm_LcsAdvance(cLifeCycleStateDeployed);
            }
            else
            {
                pHostCmd->ctx.error = cEcError;
            }
            break;

        case VSC_SECUREBOOTSTATE:
            // VUC checking secure boot should include LIFE_CYCLE_STATE and SECURE_BOOT_LOCK
            lifeCycleStatus = rBiu.deviceLcsAndDebugPortAccessStatus.b.LIFE_CYCLE_STATE;
            if (lifeCycleStatus == 1)
            {
                if (!rBiu.bootromCfgStatus.b.SECURE_BOOT_LOCK)
                    lifeCycleStatus = 0;
            }
            D_PRINTF("[VUC] Secure boot state check|%X\n", lifeCycleStatus);
            *((uint32_t *)pVscInternalInfo->pVenBuffer) = lifeCycleStatus;
            break;

        default:
            pHostCmd->ctx.error = cEcError;
            break;
    }
    return pHostCmd->ctx.error;
}
//-----------------------------------------------------------------------------
/**
    VSC : VscAsynchronousEventTriger Operation
    DW12(BYTE 0)  Function    0x1B    Asynchronous Event Triger Operation
    DW12(BYTE 1)  Mode        Asynchronous Event Type
                              0x00    Error status
                              0x01    SMART / Health status
                              0x02    Notice
                              0x06    I/O Command Set specific status
                              0x07    Vendor specific
    DW12(BYTE 2)  Other       0xXX    Error Status/SMART Health Status/Notice/NVM Command Set Specific Status/Vendor specific
    DW13                              reserved
    DW14                              reserved
**/
//-----------------------------------------------------------------------------
Error_t VscAsynchronousEventTriger(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo)
{
    Debug_Log(cLogHost, cLogInfo, ("%s\n", __FUNCTION__));

    if (pVscInternalInfo->pCdb->VscDW12.VscMode == 0x00)
    {
        uint32_t errInfo;
        errInfo = COMPOSE_HOST_ERROR_CODE(2, pVscInternalInfo->pCdb->VscDW12.Dw12Byte2);
        if (errInfo == cEcAerPersistentInternalError)
            NotifyPersistentInternalError(errInfo);
        else
            AsynchronousEventErrorStatus(pHostCmd->ctx.cmdId, errInfo);
    }
    else
    {
        NvmeCmd_AsynchronousEventPeek(pHostCmd->ctx.cmdId, pVscInternalInfo->pCdb->VscDW12.VscMode, pVscInternalInfo->pCdb->VscDW12.Dw12Byte2);
    }
    return pHostCmd->ctx.error;
}

//-----------------------------------------------------------------------------
/**
   @brief Setup the device capacity after Admin Core get device capacity

   @param[in]   pIpcEntry    pointer to Ipc entry

   @return      N/A
 **/
//-----------------------------------------------------------------------------
/*void TransFlashIDVsc(void* pIpcEntry)
{
    IpcAdminStatusEntry_t* pIpcAdminStatusEntry = (IpcAdminStatusEntry_t*)pIpcEntry;
    HostAdminCmdCtx_t *pHostAdminCtx = &gHostAdminCmd[pIpcAdminStatusEntry->hostCmdId];
    VscAdminCommand_t *pVscCdb = REINTERPRET_CAST(VscAdminCommand_t*, &pHostAdminCtx->adminCmd);

    D_PRINTF("TransFlashIDVsc id:%x, NDT:%X\n", pIpcAdminStatusEntry->hostCmdId, pVscCdb->NDT);
    //Debug_DumpMemU8((uint32_t)gAdminCmdResMgr.pAdminXferBuff, 128);

    NvmeCmd_TransferWholeData(pHostAdminCtx, (U8*)gAdminCmdResMgr.pAdminXferBuff, pVscCdb->NDT * 4, NULL);
}*/

//-----------------------------------------------------------------------------
/**
 * @Brief Read Flash ID
 *
 * @param[in ]  N/A
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------
Error_t ReadFlashIDVsc(HostAdminCmdCtx_t* pHostCmd, VscInternalInfo_t* pVscInternalInfo)
{
    Error_t result = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminCmdEntry;

    MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));
    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly = 1,
        //.pCallBack    = TransFlashIDVsc,
        .internal.opc = cIpcOpcBeNandInfo,
        .internal.buffer = ((void*)pVscInternalInfo->pVenBuffer - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR)
    };

    D_PRINTF("ReadFlashIDVsc\n");
    result = HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);

    if (!result)
    {
        IpcAdminStatusEntry_t* pEntry;

        while ((pEntry = (IpcAdminStatusEntry_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cB02Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t))) == NULL)
        HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cB02Ad_CqAdminStatus], sizeof(IpcAdminStatusEntry_t)); // Buffer should be operate before pointer is updated
    }
    return result;
}
#if (!(CHK_FW_TYPE(FW_AGING)))
Error_t Purge_MP_Preformat(HostAdminCmdCtx_t* pHostCmd)
{
    Error_t error = cEcNoError;

    SYSINFO->d.Header.d.SubHeader[cSiAreaPersEvtLog].d.dwValidTag = 0;
    InitPersistentEventLogList();

    // Send to other Cores (Buf, Lut, Extra)
    error |= Purge_MP_SendMsg(pHostCmd);
    
    // Clear SMART
    error |= Send_Smart_Ipcc(SMART_CLEAR, 1);

    if (!gPurgeMpCoreBitmap) 
    {
        error |= NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);
    }
    else
    {
        pHostCmd->ctx.attr.b.overlapped |= TRUE;
        ADMIN_OVERLAP_REQ();
    }
    return error;
}

Error_t Purge_MP_SendMsg (HostAdminCmdCtx_t* pHostCmd)
{
    Error_t error = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    gPurgeMpCoreBitmap         = 0;
    ipcAdminCmdEntry.hostCmdId = pHostCmd->intCmdId;
    ipcAdminCmdEntry.pCallBack = (IpcCallback_t)(&Purge_MP_Completion);

    // Send to Lut
    ipcAdminCmdEntry.opCode    = cLutOpPurgeMp;
    error = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    if(error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogError, ("Error %d\n", error));
        return error;
    }
    gPurgeMpCoreBitmap |= (1 << CPU_FUNC_LUT_MAIN);

    // Send to Buffer
    ipcAdminCmdEntry.opCode    = cBufferOpPurgeMp;
    error = HostAdmin_SendIpcMessage(cAdBuff_SqAdminStatus,  (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    if(error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogError, ("Error %d\n", error));
        return error;
    }
    gPurgeMpCoreBitmap |= (1 << CPU_FUNC_BUFF_MAIN);

    // Send to Extra
    ipcAdminCmdEntry.opCode    = cExtraOpPurgeMp;
    error = HostAdmin_SendIpcMessage(cAdEx_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    if(error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogError, ("Error %d\n", error));
        return error;
    }
    gPurgeMpCoreBitmap |= (1 << CPU_FUNC_EXTRA_MAIN);
    return error;
}

void Purge_MP_Completion (IpcAdminStatusEntry_t* pMsg)
{
    uint32_t cpuId = 0;
    IpcAdminStatusEntry_t *pVucMsg = (IpcAdminStatusEntry_t *)pMsg;

    cpuId               = (pVucMsg->clusterId * 4) + pVucMsg->coreId;
    gPurgeMpCoreBitmap &= ~(1 << cpuId);
    Debug_Log(cLogHost, cLogInfo, ("[VUC]MP CoreBitmap %x\n", gPurgeMpCoreBitmap));

    if (gPurgeMpCoreBitmap != 0)
    {
        return;
    }

    HostAdminCmdCtx_t* pHostCmd = &gHostAdminCmd[pMsg->hostCmdId];
    
    pHostCmd->ctx.attr.b.overlapped &= ~TRUE;
    ADMIN_OVERLAP_DONE();

    NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);
}
#endif
#endif //CO_SUPPORT_SRS_KIOXIA_VUC == FALSE