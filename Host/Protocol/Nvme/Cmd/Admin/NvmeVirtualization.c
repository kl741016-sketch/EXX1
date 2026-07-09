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

#include "CacheInc.h"
#include "HostProtocol.h"
#include "MemAlloc.h"
#include "NvmeCmds.h"
#include "NvmeIoCommands.h"
#include "NvmeStatusCodes.h"
#include "NvmeAdminCommands.h"
#include "NvmeVirtualization.h"
#include "HalNvmeController.h"
#include "SharedVarsSoc.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "FirmwareConfig.h"
#include "NvmeAdminDataTransfer.h"
#include "HalNvmeCreg.h"
#include "RegPcie.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe Admin Command structure - Virtualization Management
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    uint32_t ACT:4;              ///< Action (DW10 bits[3:0])
    uint32_t reserved10_4:4;     ///< Reserved (DW10 bits[7:4])
    uint32_t RT:3;               ///< Resource Type (DW10 bits[10:8])
    uint32_t reserved10_11:5;    ///< Reserved (DW10 bits[15:11])
    uint32_t CNTLID:16;          ///< Controller Identifier (DW10 bits[31:16])
    uint32_t NR:16;              ///< Number of Controller Resources (DW11 bits[15:0])
    uint32_t reserved11_16:16;   ///< Reserved (DW11 bits[31:16])
    uint32_t reserved12[4];      ///< DW15..12

} NvmeAdminVirtualizationCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminVirtualizationCommand_t)==64, "NVMe command size shall be 64");

/// @brief Virtualization Management – Completion Queue Entry Dword 0
typedef struct
{
    uint32_t NRM:16;         ///< Number of Controller Resources Modified bits[15:00]
    uint32_t reserved:16;    ///< Reserved bits[31:16]

} Dw0NumberOfResourcesModified_t;
COMPILE_ASSERT(sizeof(Dw0NumberOfResourcesModified_t) == 4, "Dw0NumberOfResourcesModified_t size shall be 4");

//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DRAM_DATA uint32_t funcVQChangeFlag[FUNCEN_FLAG_ARRAY_SIZE] = {0};
DRAM_DATA uint32_t funcVIChangeFlag[FUNCEN_FLAG_ARRAY_SIZE] = {0};
DRAM_DATA uint16_t VQRFAPTemp = 0;
DRAM_DATA uint16_t VIRFAPTemp = 0;

//-----------------------------------------------------------------------------
//  Imported data prototype
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    Virtualization Init
**/
//-----------------------------------------------------------------------------
#if CO_SUPPORT_VIRTUALIZATION
void NvmeVirtualizationInit(void)
{
    if (SYSINFO->d.NVMeData.d.VM.TAG != VM_TAG)
    {
        // Initialize the Primary Controller Capabilities
        SYSINFO->d.NVMeData.d.VM.TAG = VM_TAG;
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.CNTLID = PF_CNTID;
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.PORTID = 0;
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.CRT    = 3;
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQFRT  = VQ_VI_FRT;
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFA  = 0;
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFAP = VQ_VI_FRT;
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQPRT  = ((1 + NUMBER_OF_FW_IO_QUEUE) - VQ_VI_FRT);
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQFRSM = VQ_VI_FRSM;
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQGRAN = 1;
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIFRT  = VQ_VI_FRT;
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFA  = 0;
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFAP = VQ_VI_FRT;
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIPRT  = ((1 + NUMBER_OF_FW_IO_QUEUE) - VQ_VI_FRT);
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIFRSM = VQ_VI_FRSM;
        SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIGRAN = 1;

        // Initialize the Secondary Controller Entry List
        for(int i = 0; i < NUMBER_OF_HW_PCIE_VF; i++)
        {
            SYSINFO->d.NVMeData.d.VM.secondaryController[i].SCID = i + 1 + PF_CNTID;
            SYSINFO->d.NVMeData.d.VM.secondaryController[i].PCID = PF_CNTID;
            SYSINFO->d.NVMeData.d.VM.secondaryController[i].SCS  = 0;
            SYSINFO->d.NVMeData.d.VM.secondaryController[i].VFN  = i + 1;
            SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVQ  = 0;
            SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVI  = 0;
        }
    }

    for(int i = 0; i < NUMBER_OF_HW_PCIE_VF; i++)
    {
        if (SYSINFO->d.NVMeData.d.VM.secondaryController[i].SCS == 0)
        {
            HalNvme_ControllerSetCstsCfs(SYSINFO->d.NVMeData.d.VM.secondaryController[i].VFN);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Virtualization command handler (1Ch)

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_Virtualization(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminVirtualizationCommand_t* pNvmeAdminCmd;
    Dw0NumberOfResourcesModified_t* pNRM = (Dw0NumberOfResourcesModified_t*)(&pHostCmd->sdb.DW0);
    uint16_t funId = NVME_GET_FUNCTION_INDEX(pHostCmd->ctx.cmdId);
    int i = 0;

    if (pHostCmd->miFlag)
    {
        uint8_t bufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pNvmeAdminCmd = (NvmeAdminVirtualizationCommand_t *)&smMiAdmin64Byte[bufIndex];
        pNvmeAdminCmd->DW9_0.FUSE = 0x0;
        pNvmeAdminCmd->DW9_0.PSDT = 0x0;
        if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
            return;
        }
    }
    else
        pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminVirtualizationCommand_t *, NvmeCmd_GetAdminCmdPointer());

    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s ACT=0x%x RT=0x%x CNTLID=0x%x NR=0x%x\n", __FUNCTION__, pNvmeAdminCmd->ACT, pNvmeAdminCmd->RT, pNvmeAdminCmd->CNTLID, pNvmeAdminCmd->NR));
    Debug_Log(cLogNvme, cLogInfo,("funId=0x%x FUSE=0x%x PSDT=0x%x NSID=0x%x\n", funId, pNvmeAdminCmd->DW9_0.FUSE, pNvmeAdminCmd->DW9_0.PSDT, pNvmeAdminCmd->DW9_0.NSID));

    if ((funId) || (pNvmeAdminCmd->DW9_0.FUSE != 0) || (pNvmeAdminCmd->DW9_0.PSDT != 0) ||
        ((pNvmeAdminCmd->DW9_0.NSID != 0) && (pNvmeAdminCmd->DW9_0.NSID != 0xFFFFFFFF)) ||
        (((pNvmeAdminCmd->ACT == cPrimaryControllerFlexibleAllocation) || (pNvmeAdminCmd->ACT == cSecondaryControllerAssign)) && ((pNvmeAdminCmd->RT != cVQResources) && (pNvmeAdminCmd->RT != cVIResources))) ||
        ((pNvmeAdminCmd->ACT != cPrimaryControllerFlexibleAllocation) && (pNvmeAdminCmd->ACT != cSecondaryControllerOffline) &&
        (pNvmeAdminCmd->ACT != cSecondaryControllerAssign) && (pNvmeAdminCmd->ACT != cSecondaryControllerOnline)))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    switch (pNvmeAdminCmd->ACT)
    {
        case cPrimaryControllerFlexibleAllocation:
            if (pNvmeAdminCmd->CNTLID != SYSINFO->d.NVMeData.d.VM.primaryControllerCap.CNTLID)
            {
                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidControllerIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }

            if (pNvmeAdminCmd->RT == cVQResources)
            {
                if (pNvmeAdminCmd->NR > SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQFRT)
                {
                    pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidNumberOfcontrollerResources, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                else if (pNvmeAdminCmd->NR > (SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQFRT - SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFA))
                {
                    pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidResourceIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                else
                {
                    if (SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFAP != pNvmeAdminCmd->NR)
                    {
                        VQRFAPTemp = pNvmeAdminCmd->NR;
                        BA_SET_U32_L2M((uint32_t*)funcVQChangeFlag, pNvmeAdminCmd->CNTLID-PF_CNTID);
                    }
                }
            }
            else if (pNvmeAdminCmd->RT == cVIResources)
            {
                if (pNvmeAdminCmd->NR > SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIFRT)
                {
                    pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidNumberOfcontrollerResources, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                else if (pNvmeAdminCmd->NR > (SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIFRT - SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFA))
                {
                    pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidResourceIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                else
                {
                    if (SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFAP != pNvmeAdminCmd->NR)
                    {
                        VIRFAPTemp = pNvmeAdminCmd->NR;
                        BA_SET_U32_L2M((uint32_t*)funcVIChangeFlag, pNvmeAdminCmd->CNTLID-PF_CNTID);
                    }
                }
            }
            else
            {
                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidResourceIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
            pNRM->NRM = pNvmeAdminCmd->NR;
            break;
        case cSecondaryControllerOffline:
        case cSecondaryControllerAssign:
        case cSecondaryControllerOnline:
            for(i = 0; i < NUMBER_OF_HW_PCIE_VF; i++)
            {
                if (SYSINFO->d.NVMeData.d.VM.secondaryController[i].SCID == pNvmeAdminCmd->CNTLID)
                    break;
            }

            // If the Controller Identifier field does not correspond to a secondary controller associated with this primary controller, then an error of Invalid Controller Identifier is returned.
            if ((i == NUMBER_OF_HW_PCIE_VF) || (SYSINFO->d.NVMeData.d.VM.secondaryController[i].PCID != SYSINFO->d.NVMeData.d.VM.primaryControllerCap.CNTLID))
            {
                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidControllerIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
            else
            {
                if (pNvmeAdminCmd->ACT == cSecondaryControllerOffline)
                {
                    // Place the secondary controller in the Offline state
                    SYSINFO->d.NVMeData.d.VM.secondaryController[i].SCS = 0;
                    
                    // Remove all Flexible Resources
                    SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFA -= SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVQ;
                    SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFA -= SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVI;
                    SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVQ = 0;
                    SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVI = 0;

                    BA_SET_U32_L2M((uint32_t*)funcVQChangeFlag, SYSINFO->d.NVMeData.d.VM.secondaryController[i].VFN);
                    BA_SET_U32_L2M((uint32_t*)funcVIChangeFlag, SYSINFO->d.NVMeData.d.VM.secondaryController[i].VFN);

                    // Offline: The secondary controller may not be used by a host. CSTS.CFS shall be set to 1. Controller registers other than CSTS are undefined in this state.
                    HalNvme_ControllerSetCstsCfs(SYSINFO->d.NVMeData.d.VM.secondaryController[i].VFN);  //Update for JIRA-332
                }
                else if (pNvmeAdminCmd->ACT == cSecondaryControllerAssign)
                {
                    if (SYSINFO->d.NVMeData.d.VM.secondaryController[i].SCS)
                    {
                        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidSecondaryControllerState, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                        return;
                    }
                    else
                    {
                        // Assign the number of controller resources specified in Number of Controller Resources to the secondary controller.
                        if (pNvmeAdminCmd->RT == cVQResources)
                        {
                            if ((pNvmeAdminCmd->NR > SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQFRT) || (pNvmeAdminCmd->NR > SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQFRSM))
                            {
                                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidNumberOfcontrollerResources, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                                return;
                            }
                            else if ((BA_TESTB_U32_L2M(funcVQChangeFlag, 0)) &&  (pNvmeAdminCmd->NR > (SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQFRT - VQRFAPTemp - (SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFA - SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVQ))))
                            {
                                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidResourceIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                                return;
                            }
                            else if ((!BA_TESTB_U32_L2M(funcVQChangeFlag, 0)) &&  (pNvmeAdminCmd->NR > (SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQFRT - SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFAP - (SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFA - SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVQ))))
                            {
                                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidResourceIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                                return;
                            }
                            else
                            {
                                if (SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVQ != pNvmeAdminCmd->NR)
                                {
                                    SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFA = SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFA - SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVQ + pNvmeAdminCmd->NR;
                                    SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVQ = pNvmeAdminCmd->NR;
                                    BA_SET_U32_L2M((uint32_t*)funcVQChangeFlag, SYSINFO->d.NVMeData.d.VM.secondaryController[i].VFN);
                                }
                            }
                            Debug_Log(cLogNvme, cLogInfo,("i=0x%x NVQ=0x%x VQFRT=0x%x VQRFAP=0x%x VQRFA=0x%x\n", i, SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVQ, SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQFRT, SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFAP, SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VQRFA));
                        }
                        else if (pNvmeAdminCmd->RT == cVIResources)
                        {
                            if ((pNvmeAdminCmd->NR > SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIFRT) || (pNvmeAdminCmd->NR > SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIFRSM))
                            {
                                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidNumberOfcontrollerResources, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                                return;
                            }
                            else if ((BA_TESTB_U32_L2M(funcVIChangeFlag, 0)) &&  (pNvmeAdminCmd->NR > (SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIFRT - VIRFAPTemp - (SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFA - SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVI))))
                            {
                                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidResourceIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                                return;
                            }
                            else if ((!BA_TESTB_U32_L2M(funcVIChangeFlag, 0)) &&  (pNvmeAdminCmd->NR > (SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIFRT - SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFAP - (SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFA - SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVI))))
                            {
                                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidResourceIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                                return;
                            }
                            else
                            {
                                if (SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVI != pNvmeAdminCmd->NR)
                                {
                                    SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFA = SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFA - SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVI + pNvmeAdminCmd->NR;
                                    SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVI = pNvmeAdminCmd->NR;
                                    BA_SET_U32_L2M((uint32_t*)funcVIChangeFlag, SYSINFO->d.NVMeData.d.VM.secondaryController[i].VFN);
                                }
                            }
                            Debug_Log(cLogNvme, cLogInfo,("i=0x%x NVI=0x%x VIFRT=0x%x VIRFAP=0x%x VIRFA=0x%x\n", i, SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVI, SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIFRT, SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFAP, SYSINFO->d.NVMeData.d.VM.primaryControllerCap.VIRFA));
                        }
                        else
                        {
                            pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidResourceIdentifier, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                            return;
                        }
                        pNRM->NRM = pNvmeAdminCmd->NR;
                    }
                }
                else
                {
                    // If the secondary controller is not configured appropriately or the primary controller is not enabled, then an error of Invalid Secondary Controller State is returned.
                    if ((!rNvmeController.controller[SYSINFO->d.NVMeData.d.VM.primaryControllerCap.CNTLID-PF_CNTID].CC.b.EN) || 
                        (SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVQ < 2) || (SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVI < 1))
                    {
                        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidSecondaryControllerState, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                        return;
                    }
                    else
                    {
                        uint32_t index,ivId,numIv;
                        // Place the secondary controller in the Online state
                        SYSINFO->d.NVMeData.d.VM.secondaryController[i].SCS = 1;
                        rNvmeController.controller[SYSINFO->d.NVMeData.d.VM.secondaryController[i].VFN].CSTS.b.CFS = 0;

                        // VI config
                        numIv = SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVI;
                        for(ivId=0;ivId<numIv;ivId++)
                        {
                            index = HalNvme_CtrlRegCamSearchExist(cVectorCam, i+1, ivId);
                            if (index == INVALID_CAM_INDEX)
                            {
                                index = HalNvme_CtrlRegCamSearchAlloc(cVectorCam);
                                HalNvme_ControllerSetIvCamEntry(index, i+1, ivId, TRUE);
                                //D_PRINTF("new %d\n",index);
                            }else{
                                //D_PRINTF("old %d\n",index);
                            }
                        }
                        rNvmeController.fidMapping[i+1].MSIXTS = numIv;
                        // VQ config
                        HalNvme_CtrlRegSetQueueAllocteInfo(i+1,SYSINFO->d.NVMeData.d.VM.secondaryController[i].NVQ);
                    }
                }
            }
            break;
        default:
            break;
    }

    SyIn_Synchronize(SI_AREA_NVME, SYSINFO_WRITE, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, NULL, TRUE);

    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s pNRM->NRM=0x%x\n", __FUNCTION__, pNRM->NRM));

    if ((pHostCmd->miFlag) && (pHostCmd->ctx.error == cEcNoError))
    {
        TransferMiResp(pHostCmd, NULL, 0x0);
    }
}
#endif


