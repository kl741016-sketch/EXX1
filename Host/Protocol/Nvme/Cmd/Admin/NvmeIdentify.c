//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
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
#include "HalPcieLink.h"
#include "HalTimer.h"
#include "HostProtocol.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "NvmeAdminCommands.h"
#include "NvmeCmds.h"
#include "NvmeIdentify.h"
#include "NvmeStatusCodes.h"
#include "NvmeSramData.h"
#include "MemoryMapM7.h"
#include "DeviceDataFormat.h"
#include "HalCpu.h"
#include "Host.h"
#include "HalNvmeController.h"
#include "NvmeAdminCommands.h"
#include "NvmeNamespaceAttachment.h"
#include "NvmeNamespaceManagement.h"
#include "CharIo.h"
#include <stdlib.h>

#include "MemoryMapM7.h"
#include "HostAdminVar.h"
#include "CacheInc.h"
#include "FirmwareConfig.h"
#include "SharedVarsSoc.h"
#include "AdminProcessorIpc.h"

#include "NvmePmCommands.h"
#include "NamingRule.h"
#include "DeviceProperty.h"

#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
#include "PersistentEventLog.h"
#endif
#include "SharedVarsSoc.h"
#include "NvmeMrq.h"
#include "NvmeSanitize.h"
#include "TraceLogRecord.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//static const uint32_t IDENTIFY_DATA_BUFFER_SIZE = 4 * KBYTE;
typedef enum
{
    cIdentifyNamespace = 0,
    cIdentifyControllerData,
    cIdentifyActiveNamespaceIds,
    cIdentifyNamespaceIdentificationDesc,
    cIdentifyAnNVMSetList,
    cIdentifyIOCmdSetNamespaceCSI,
    cIdentifyIOCmdSetController,
    cIdentifyActiveNamespaceID,
    cIdentifyIOCmdSetIndependent,

    cIdentifyAllocatedNamespaceIds=0x10,
    cIdentifyAllocatedNamespace,
    cIdentifyAttachedControllerList,
    cIdentifyControllerList,
    cIdentifyPrimaryControllerCaps,
    cIdentifySecondaryControllerList,
    cIdentifyNamespaceGranularityList,

    cIdentifyIOCmdSetAllocated=0x1A,
    cIdentifyIOCmdSetNamespace,
    
} NvmeIdentifyCns_t;

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define SERIAL_NUM          "MV" __DATE__ __TIME__
#define MODEL_NAME          _MODEL_NAME_ 
#define SPEC_VERSION        (NVME_MAJOR_VER_NUM << 16 | NVME_MINOR_VER_NUM << 8)



#define NVME_IEEE_OUI_ID    (0x38F601) //(0x002303) //(0x8CE38E)
#define NVME_EUI64          (0x000000010001F638) //(0x032300) 

#define NVME_RTD3R          (0x01312D00)   //TBD    ///< 20.0 s  Function Test
#define NVME_RTD3E          (0x00989680)   //TBD    ///< 10.0 s

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe Admin Command structure - Identify
typedef  struct
{
    AdminCommandCommon_t DW9_0; ///< DW9..0
    uint32_t CNS:8;             ///< Controller or Namespace Structure (DW10 bits[7:0])
    uint32_t reserved10:8;      ///< Reserved (DW10 bits[15:8])
    uint32_t CNTID:16;          ///< Controller Identifier (DW10 bits[31:16])
    uint32_t CNS_Specific:16;   ///< DW11
    uint32_t reserved11_16:8;
    uint32_t CSI:8;
    uint32_t reserved12[4];     ///< DW15..12

} NvmeAdminIdentifyCommand_t;

extern uint8_t gFormatNsAll;
//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
//static Error_t IdentifyNamespace(NvmeIdentifyNamespace_t* pIdfy, uint32_t* transferSize, uint32_t funId, uint32_t nsId);
static Error_t IdentifyActiveNamespaceIds(NvmeIdentifyActiveNamespaceIds_t* pIdfy, uint32_t* transferSize, uint32_t funId, uint32_t nsId);
//static Error_t IdentifyControllerData(NvmeIdentifyController_t* pIdfy, uint32_t nsid, uint32_t* transferSize, uint32_t funId);
static Error_t IdentifyNamespaceIdfDesc(void* pIdfy, uint32_t* transferSize, uint32_t funId, uint32_t nsId);

static Error_t IdentifyAllocatedNamespaceIds(NvmeIdentifyAllocatedNamespaceIds_t* pIdfy, uint32_t nsid, uint32_t* transferSize);
static Error_t IdentifyAllocatedNamespace(NvmeIdentifyNamespace_t* pIdfy, uint32_t nsid, uint32_t* transferSize);
static Error_t IdentifyAttachedControllerList(NvmeIdentifyControllerList_t* pIdfy, uint32_t nsId, uint32_t cntId, uint32_t* transferSize);
static Error_t IdentifyControllerList(NvmeIdentifyControllerList_t* pIdfy, uint32_t cntId, uint32_t* transferSize);

#if CO_SUPPORT_VIRTUALIZATION
static Error_t IdentifyPrimaryControllerCaps(NvmeIdentifyPrimaryControllerCaps_t* pIdfy, uint32_t* transferSize);
static Error_t IdentifySecondaryControllerList(NvmeIdentifySecondaryControllerList_t* pIdfy, uint32_t* transferSize);
#endif

#if (NVME_MAJOR_VER_NUM == 2)
static Error_t IdentifyIOCmdSetNamespaceCSI(NvmeIdentifyIOCmdSetNamespaceCSI_t* pIdfy, uint32_t funId, uint32_t nsId, uint32_t csi, uint32_t* transferSize);
static Error_t IdentifyIOCmdSetControllerCSI0(NvmeIdentifyControlCSI0_t* pIdfy, uint32_t csi, uint32_t* transferSize);
static Error_t IdentifyIOCmdSetIndependent(NvmeIdentifyIOCmdSetIndependent_t* pIdfy, uint32_t funId, uint32_t nsid, uint32_t* transferSize);
static Error_t IdentifyIOCmdSetNamespaceAllocated(NvmeIdentifyIOCmdSetNamespaceCSI_t* pIdfy, uint32_t nsId, uint32_t csi, uint32_t* transferSize);
#endif
static Error_t IdentifyNG(NvmeIdentifyNG_t* pIdfy, uint32_t nsId, uint32_t csi, uint32_t* transferSize);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DRAM_DATA
NvmeIdentifyController_t _nvmeIdentifyController =
{
    .VID                                = PCI_VENDOR_ID,
    .SSVID                              = PCI_SUBSYS_VENDOR_ID,
    .SN                                 = 0, //default value, update at func
    .MN                                 = MODEL_NAME,
    .FR                                 = 0, //default value, update at func
    .RAB                                = 0,
    .IEEE                               = NVME_IEEE_OUI_ID,

    .CMIC_TWO_OR_MORE_PCIE_PORTS        = 0,
    .CMIC_TWO_OR_MORE_PCIE_CONTROLLERS  = 0,
    .CMIC_SR_IOV_ASSOCIATED             = 1,
    .CMIC_ASYMMETRIC_NAMESPACE_ACCESS_REPORTING = 0,
    .reserved76                         = 0,

    .MDTS                               = 9,  // default value, update at func,
    .CNTLID                             = 0,
    .VER                                = SPEC_VERSION,
    .RTD3R                              = NVME_RTD3R,
    .RTD3E                              = NVME_RTD3E,

    .OAES_NAMESPACE_ATTRIBUTE_NOTICES   = CO_SUPPORT_NAMESPACE_ATTRIBUTE,
    .OAES_LBA_STATUS_INFORMATION_NOTICES = CO_SUPPORT_GET_LBA_STATUS,

    .CTRATT_NG                          = 1,
    .CNTRLTYPE                          = 1,

    .NVMSR_NVMESD                       = 1,
    .VWCR                               = 0,
    .VWCRV                              = 0,
    .MEC_PCIEME                         = 1,
    .MEC_SMBUSME                        = 1,
    .OACS.SECURITY                      = CO_SUPPORT_SECURITY,
    .OACS.FORMAT                        = CO_SUPPORT_FORMAT,
    .OACS.FW_DOWNLOAD                   = CO_SUPPORT_FW_DOWNLOAD,
    .OACS.NAMESPACE_MA_AT               = CO_SUPPORT_NAMESPACE_MANAGEMENT,
    .OACS.DEVICE_ST                     = CO_SUPPORT_DEVICE_SELF_TEST,
    .OACS.DIRECTIVES                    = CO_SUPPORT_DIRECTIVES,
    .OACS.NVME_MI                       = CO_SUPPORT_NVME_MI,
    .OACS.VIRTUALIZATION                = CO_SUPPORT_VIRTUALIZATION,
    .OACS.DOORBELL                      = 0,
    .OACS.GET_LBA_STATUS                = CO_SUPPORT_GET_LBA_STATUS,
    .OACS.reserved256                   = 0,

    .ACL                                = NVME_ABORT_COMMAND_LIMIT - 1,
    .AERL                               = NVME_ASYNC_EVENT_LIMIT - 1,

    .FRMW_FIRST_FIRMWARE_SLOT_RD_ONLY   = 0, //IsFirstFirmwareSlotReadOnly(),
    .FRMW_NUM_OF_DEVICE_SUPPORTED       = NVME_NUM_OF_FW_SLOTS,
    .FRMW_WITHOUT_RESET_SUPPORTED       = 1,

    .LPA_SUP_SMART                      = CO_SUPPORT_LOGPAGE_PER_NAMESPACE,
    .LPA_SUP_COMMAND_EFFECTS            = CO_SUPPORT_LOGPAGE_COMMAND_EFFECTS,
    .LPA_SUP_LOGPAGE_EXTENDED           = 1,
    .LPA_SUP_LOGPAGE_TELEMETRY          = CO_SUPPORT_LOGPAGE_TELEMETRY,
    .LPA_SUP_LOGPAGE_PERSISTENT         = CO_SUPPORT_LOGPAGE_PERSISTENTLOG,
    .LPA_SUP_LOGPAGE_0                  = 0,
    .LPA_SUP_LOGPAGE_TELEMETRY_DATAAREA4 = CO_SUPPORT_LOGPAGE_TELEMETRY,
    .reserved261_7                      = 0,

    .ELPE                               = NVME_ERROR_LOG_ENTIRIES - 1,
    .NPSS                               = 0, //default value, update at func,

    .AVSCC                              = 0, //CO_SUPPORT_VENDORCMD, //1,
    .reserved264                        = 0,

    .APSTA                              = 0, //default value, update at func,
    .reserved265                        = 0,

    .WCTEMP                             = 77 + 273,
    .CCTEMP                             = 83 + 273,
    .MTFA                               = 0xC8,  // 0 or 0xC8 (20sec)

    .HMPRE                              = 0, //0x8000,
    .HMMIN                              = 0, //0x800,
    .TNVMCAP                            = 0, //default value, update at func,
    .UNVMCAP                            = 0, //default value, update at func,
    .reserved312                        = 0,

    .EDSTT                              = 1,
    .DSTO                               = 1,
    .FWUG                               = 1,

    .HCTMA                              = CO_SUPPORT_THERMAL_MANAGEMENT,
    .MNTMT                              = CO_SUPPORT_THERMAL_MANAGEMENT ? THERMAL_MNTMT+273 : 0,
    .MXTMT                              = CO_SUPPORT_THERMAL_MANAGEMENT ? THERMAL_THROTTLING_THRESHOLD_2+273 : 0,

    .SANICAP                            = NVME_SANITIZE_CAP,
    .reserved332                        = 0,

#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    .PELS                               = ((SI_PAYLOAD_SIZE_PELS) % (64*KBYTE)) ? (((SI_PAYLOAD_SIZE_PELS) / (64*KBYTE)) + 1) : ((SI_PAYLOAD_SIZE_PELS) / (64*KBYTE)), //in 64 KiB units
#else
    .PELS                               = 0,
#endif

    .SQES_REQUIRED                      = 6,
    .SQES_MAXIMUM                       = 6,

    .CQES_REQUIRED                      = 4,
    .CQES_MAXIMUM                       = 4,

    .reserved514                        = 0,

    .NN                                 = SUP_NUM_OF_NAMESPACES, //default value, update at func,

    .ONCS_COMPARE                       = CO_SUPPORT_COMPARE, 
    .ONCS_WRITE_UNC                     = CO_SUPPORT_WUNC_SIZE ? 0:CO_SUPPORT_WRITE_UNCORRECTABLE, 
    .ONCS_DATASET_MANAGEMENT            = CO_SUPPORT_DATASET_MANAGEMENT, 
    .ONCS_WRITE_ZEROES                  = CO_SUPPORT_WRITE_ZEROES, 
    .ONCS_FEATURES_SAVE                 = 1,
    .ONCS_RESERVATIONS                  = CO_SUPPORT_RESERVATIONS, 
    .ONCS_TIMESTAMP                     = CO_SUPPORT_FEATURE_TIMESTAMP,
    .ONCS_VERIFY                        = CO_SUPPORT_VERIFY_SIZE ? 0:CO_SUPPORT_VERIFY,
    .reserved520                        = 0,

    .FUSES                              = 0,
    .reserved522                        = 0,

    .FNA_FORMAT_TO_ALL_NAMESPACES       = 0,
    .FNA_ERASE_TO_ALL_NAMESPACES        = 0,
    .FNA_CRYPTOGRAPHIC_ERASE_SUPPORT    = 1,
    .reserved524                        = 0,

    .VWC                                = 0, //default value, update at func,
    .VWC_FLUSH                          = 3,
    .reserved525                        = 0,

    .AWUN                               = 0, //default value, update at func,
    .AWUPF                              = 0, //default value, update at func,
    .NVSCC                              = 0,

    .reserved530                        = 0,

    .NWPC_NAMESPACE_WRITE_PROTECTION    = CO_SUPPORT_NAMESPACE_WRITE_PROTECTION,
    .NWPC_WRITE_PROTECT_UNTIL_POWER_CYCLE_STATE = CO_SUPPORT_NAMESPACE_WRITE_PROTECTION,
    .NWPC_PERMANENT_WRITE_PROTEC_STATE  = CO_SUPPORT_NAMESPACE_WRITE_PROTECTION,
    .reserved531                        = 0,
    .ACWU                               = 0,
    .reserved534                        = 0,
/*
    .CTR_SGL_SUPPORT                    = 1,
    .CTR_SGL_SUPPORT_KEYED_SGL_DATA_BLOCK = 1,
    .reserved536                        = 0,
    .SGL_BIT_BUCKET_SUPPORT             = 1,
    .SGL_PHYSICAL_BUFFER_METADATA       = 1,
    .SGL_LENGTH                         = 1,
    .SGL_MPTR                           = 1,
    .SGL_ADDRESS_FIELD                  = 1,
    .SGL_CONTROLLER_SUP_TRANS           = 1,
    .reserved538                        = 0,
*/
    .MNAN                               = 0,  //SUP_NUM_OF_NAMESPACES, 
    .reserved544                        = 0,          ///< Reserved (bytes[767:544])
    //.SUBNQN                             = "nqn.2019-10.com.ssstc:mmmmmm:ssssssss",
    .reserved1024                       = 0,         ///< Reserved (bytes[2047:1024])

    .PSD                                = 0, //default value, update at func,

    //.NUMBER_OF_SCHEDULING_DOMAINS       = 4,
    .VS                                 = 0,
};

NvmeIdentifyOACS_t _nvmeIdentifyVF_OACS =
{
    .SECURITY                      = CO_SUPPORT_SECURITY,
    .FORMAT                        = CO_SUPPORT_FORMAT,
    .FW_DOWNLOAD                   = 0,  //CO_SUPPORT_FW_DOWNLOAD,
    .NAMESPACE_MA_AT               = 0,  //CO_SUPPORT_NAMESPACE_MANAGEMENT,
    .DEVICE_ST                     = 0,  //CO_SUPPORT_DEVICE_SELF_TEST,
    .DIRECTIVES                    = 0,  //CO_SUPPORT_DIRECTIVES,
    .NVME_MI                       = 0,  //CO_SUPPORT_NVME_MI,
    .VIRTUALIZATION                = 0,  //CO_SUPPORT_VIRTUALIZATION,
    .DOORBELL                      = 0,
    .GET_LBA_STATUS                = CO_SUPPORT_GET_LBA_STATUS,
    .reserved256                   = 0,
};

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
void UpdateIdentifyControllerData(void)
{
    NvmeIdentifyController_t* pIdfy;
    DeviceProperty_t* pDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;
    uint8_t offset;

    pIdfy = &_nvmeIdentifyController;


    MEM_COPY(pIdfy->SN, SERIAL_NUM, MIN(sizeof(SERIAL_NUM), sizeof(pIdfy->SN))); // needs space character padding
    //pIdfy->SN[19] = '0';

    MEM_COPY(pIdfy->FR, FW_REVISION, FWREV_PRINT_BYTES); //only needs to print 7 bytes
    pIdfy->FR[7] = ' ';

    pIdfy->MDTS = LOG2(HOST_MDTS) - 12;  // assume MPSMIN is 4KB(2^12)

    pIdfy->NN   = SUP_NUM_OF_NAMESPACES;
    pIdfy->VWC  = 0;

    //uint32_t lbaDataSize = DeviceDataFormat_GetLbaDataSize((DeviceDataFormatId_t)DEFAULT_DEVICEDATA_FORMAT);//((DeviceDataFormatId_t)gNvmeIfMgr.ns[0].LBAF);
    //pIdfy->AWUN  = (uint16_t)(((128 * KBYTE) / lbaDataSize) - 1); // 128KB Atomic Write Unit Normal
    //pIdfy->AWUPF = (uint16_t)(((  4 * KBYTE) / lbaDataSize) - 1); //   4KB Atomic Write Unit Power Fail


    //pIdfy->OACS_NAMESPACE_MANAGEMENT = (NvmeCmd_IsNsMgrEnable()) ? 1 : 0; 
    pIdfy->CMIC_TWO_OR_MORE_PCIE_CONTROLLERS = (Pcie_IsSriovEnable())? 1 : 0;//(SRIOV_SUPPORT)? 1 : 0;   // more than one controller.

    // Power Management
    //pIdfy->NPSS = NvmePm_GetMaxPowerStateDesc();
    //pIdfy->APSTA = NvmePm_GetAutonomousPmAttribute();

#if (CO_SUPPORT_NAMESPACE_MANAGEMENT == FEATURE_SUPPORTED)
    pIdfy->TNVMCAP[0] = gNvmeIfMgr.NsMgr.tNVMCap;
    pIdfy->UNVMCAP[0] = gNvmeIfMgr.NsMgr.uNVMCap;
#endif

//#if (PM_IDLE_STATE_POWER_DOWN == FEATURE_SUPPORTED)
    //NvmePm_InquirePowerStateDescriptorInfo(REINTERPRET_CAST(PowerStateDescriptor_t*, &pIdfy->PSD));
    //Debug_DumpMemU32((uint32_t)pIdfy->PSD, sizeof(PowerStateDescriptor_t)*32);
//#endif
    //Nvme_SetAbortingCmdLimit(NVME_ABORT_COMMAND_LIMIT);


#if (NVME_MAJOR_VER_NUM == 2)
    pIdfy->LPA_SUP_LOGPAGE_0 = 1;
    pIdfy->SANICAP_NODMMAS = 1;  //iol 20.0d
    pIdfy->SANICAP_NDI = 1;
#endif

#if 1  // Device property
    //pIdfy->VID = pDeviceproperty->productInfo.massStoragePcieVendorID.pcieVendorID;
    //pIdfy->SSVID = pDeviceproperty->productInfo.massStoragePcieSubsystemVendorID.pcieSubsystemVendorID;
    if (pDeviceproperty->productInfo.serialNumber.serialNumber[0])
    { 
        MEM_COPY((void*)pIdfy->SN, (void*)pDeviceproperty->productInfo.serialNumber.serialNumber, sizeof(pIdfy->SN)); 
        for (offset=0; offset < 20; offset++)
        {
            if (pIdfy->SN[offset] == 0)  pIdfy->SN[offset] = ' ';
        }
    }
    //MEM_COPY((void*)pIdfy->MN, _MODEL_NAME_, strlen(_MODEL_NAME_));
    /*if (pDeviceproperty->productInfo.controlModelNumber.controlModelNumber[0])
    { 
        MEM_COPY((void*)pIdfy->MN, (void*)pDeviceproperty->productInfo.controlModelNumber.controlModelNumber, sizeof(pIdfy->MN)); 
    }*/
    offset = strlen(MODEL_NAME);
    MEM_SET((U8*)&pIdfy->MN+offset, ' ', sizeof(pIdfy->MN) - offset);

    /*if (pDeviceproperty->productInfo.eui64.eui_64[0])
    {
        pIdfy->IEEE    = (pDeviceproperty->productInfo.eui64.eui_64[0] << 16) +
                         (pDeviceproperty->productInfo.eui64.eui_64[1] << 8) +
                         (pDeviceproperty->productInfo.eui64.eui_64[2]);
    }*/

    pIdfy->WCTEMP      = pDeviceproperty->thermalManager.warningCompositeTemperatureThreshold + 273;
    pIdfy->CCTEMP      = pDeviceproperty->thermalManager.criticalCompositeTemperatureThreshold + 273;

    // Power State
    pIdfy->NPSS = CO_SUPPORT_POWER_STATE - 1;
    for (uint8_t i = 0; i < CO_SUPPORT_POWER_STATE; i++)
    {
        pIdfy->PSD[i] = PSD[i];
    }
    //pIdfy->PSD[0].MP   = (pDeviceproperty->nVMePowerManagement.powerState0MaxPower);
    //pIdfy->PSD[0].IDLP = (pDeviceproperty->nVMePowerManagement.powerState0IdlePower);
    //pIdfy->PSD[0].ACTP = (pDeviceproperty->nVMePowerManagement.powerState0MaxPower);


    char* subnqn = (char*)pIdfy->SUBNQN;
    strcpy(subnqn, "nqn.2020-09.com.ssstc:");
    offset = strlen(subnqn);
    MEM_COPY((U8*)&pIdfy->SUBNQN+offset, (void*)pIdfy->MN, strlen(MODEL_NAME)); 
    offset = strlen(subnqn);
    strcpy(subnqn+offset, ":");
    offset = strlen(subnqn);
    MEM_COPY((U8*)&pIdfy->SUBNQN+offset, (void*)pIdfy->SN, sizeof(pIdfy->SN)); 

#endif
    Debug_Log(cLogNvme, cLogAllLevels, ("UpdateIdentifyControllerData Done !!!\n"));
}

//-----------------------------------------------------------------------------
/**
    Identify command handler - Admin 06h

    @param[in]  pHostCmd   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_Identify(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminIdentifyCommand_t * pFwCmd;
    void*                        pIdentifyData   = (void*)gAdminCmdResMgr.pAdminXferBuff;
    uint32_t                     transferSize    = 0;
    uint32_t                     funId;
    uint32_t                     nsId;
    MsgMi_t                      pMsg;
    NvmeSdb_t*                   miSdb;

    if (pHostCmd->miFlag)
    {
        uint8_t bufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pFwCmd = (NvmeAdminIdentifyCommand_t *)&smMiAdmin64Byte[bufIndex];
        pHostCmd->ctx.error = cEcNoError;
        pHostCmd->miAdminRespSize = 0;
    }
    else
    {
        pFwCmd = REINTERPRET_CAST(NvmeAdminIdentifyCommand_t *, NvmeCmd_GetAdminCmdPointer());
    }

    funId = NVME_GET_FUNCTION_INDEX(pHostCmd->ctx.cmdId);
    nsId  = pFwCmd->DW9_0.NSID; //pCdb->DW9_0.NSID;

    //Debug_Log(cLogHost, cLogAllLevels,("%s pIdentifyData =%X\n", __FUNCTION__, pIdentifyData));
    if (pIdentifyData == NULL)
    {
        Debug_Log(cLogHost, cLogAllLevels, ("%s pIdentifyData =%X\n", __FUNCTION__, pIdentifyData));
        ASSERT(0);
    }
    MEM_CLR(pIdentifyData, IDENTIFY_DATA_BUFFER_SIZE);
    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s FID=0x%2X CNS=0x%2X CNTID=0x%4X nsId=0x%X csi=0x%X\n", "Identify  ", funId, pFwCmd->CNS, pFwCmd->CNTID, nsId, pFwCmd->CSI));

    switch (pFwCmd->CNS)
    {
        case cIdentifyNamespace:
            if (!NvmeCmd_IsNsMgrEnable())
            {
                if (pFwCmd->CNTID != 0)
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    break;
                }
            }
            
            if (pHostCmd->ctx.error == cEcNoError)
            {
                pHostCmd->ctx.error = IdentifyNamespace((NvmeIdentifyNamespace_t *)pIdentifyData, &transferSize, funId, nsId);
            }
            break;

        case cIdentifyControllerData:
            if ((pFwCmd->DW9_0.NSID != 0) && (pFwCmd->DW9_0.NSID != 0xFFFFFFFF))
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                break;
            }
            pHostCmd->ctx.error = IdentifyControllerData((NvmeIdentifyController_t *)pIdentifyData, pFwCmd->DW9_0.NSID, &transferSize, funId);
            break;

        case cIdentifyActiveNamespaceIds:
            pHostCmd->ctx.error = IdentifyActiveNamespaceIds((NvmeIdentifyActiveNamespaceIds_t *)pIdentifyData, &transferSize, funId, nsId);
            break;

        case cIdentifyNamespaceIdentificationDesc:
            if (pHostCmd->ctx.error == cEcNoError)
            {
                pHostCmd->ctx.error = IdentifyNamespaceIdfDesc(pIdentifyData, &transferSize, funId, nsId);
            }
            break;
        
        #if (CO_SUPPORT_NAMESPACE_MANAGEMENT)
        case cIdentifyAllocatedNamespaceIds:
            pHostCmd->ctx.error = IdentifyAllocatedNamespaceIds((NvmeIdentifyAllocatedNamespaceIds_t *)pIdentifyData, pFwCmd->DW9_0.NSID, &transferSize);
            break;

        case cIdentifyAllocatedNamespace:
            pHostCmd->ctx.error = IdentifyAllocatedNamespace((NvmeIdentifyNamespace_t *)pIdentifyData, pFwCmd->DW9_0.NSID, &transferSize);
            break;

        case cIdentifyAttachedControllerList:
            pHostCmd->ctx.error = IdentifyAttachedControllerList((NvmeIdentifyControllerList_t *)pIdentifyData, pFwCmd->DW9_0.NSID, pFwCmd->CNTID, &transferSize);
            break;

        case cIdentifyControllerList:
            //if (((pFwCmd->DW9_0.NSID)!=0xFFFFFFFF)&&((pFwCmd->DW9_0.NSID)!=0))
            if ((pFwCmd->DW9_0.NSID) != 0)  //DM 6.0
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            else
                pHostCmd->ctx.error = IdentifyControllerList((NvmeIdentifyControllerList_t *)pIdentifyData, pFwCmd->CNTID, &transferSize);
            break;
        #endif

        #if CO_SUPPORT_VIRTUALIZATION
        case cIdentifyPrimaryControllerCaps:
            if (((pFwCmd->DW9_0.NSID)!=0xFFFFFFFF)&&((pFwCmd->DW9_0.NSID)!=0))
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            else
                pHostCmd->ctx.error = IdentifyPrimaryControllerCaps((NvmeIdentifyPrimaryControllerCaps_t *)pIdentifyData, &transferSize);
            break;
        
        case cIdentifySecondaryControllerList:
            if (((pFwCmd->DW9_0.NSID)!=0xFFFFFFFF)&&((pFwCmd->DW9_0.NSID)!=0))
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            else
                pHostCmd->ctx.error = IdentifySecondaryControllerList((NvmeIdentifySecondaryControllerList_t *)pIdentifyData, &transferSize);
            break;
        #endif

        #if (NVME_MAJOR_VER_NUM == 2)
        case cIdentifyIOCmdSetNamespaceCSI:
            if (pFwCmd->CSI != cCSI0_NvmCmdSet)
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            else
                pHostCmd->ctx.error = IdentifyIOCmdSetNamespaceCSI((NvmeIdentifyIOCmdSetNamespaceCSI_t *)pIdentifyData, funId, pFwCmd->DW9_0.NSID, pFwCmd->CSI, &transferSize);
            break;

        case cIdentifyIOCmdSetController:
            if ((pFwCmd->DW9_0.NSID != 0) && (pFwCmd->DW9_0.NSID != 0xFFFFFFFF))  //NVMe-PTC 6.0
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                break;
            }
            if (pFwCmd->CSI != cCSI0_NvmCmdSet)
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            else
                pHostCmd->ctx.error = IdentifyIOCmdSetControllerCSI0((NvmeIdentifyControlCSI0_t *)pIdentifyData, pFwCmd->CSI, &transferSize);
            break;

        case cIdentifyActiveNamespaceID:
            if (pFwCmd->CSI != cCSI0_NvmCmdSet)
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            else
                pHostCmd->ctx.error = IdentifyActiveNamespaceIds((NvmeIdentifyActiveNamespaceIds_t *)pIdentifyData, &transferSize, funId, nsId);
            break;

        case cIdentifyIOCmdSetIndependent:
            pHostCmd->ctx.error = IdentifyIOCmdSetIndependent((NvmeIdentifyIOCmdSetIndependent_t *)pIdentifyData, funId, pFwCmd->DW9_0.NSID, &transferSize);
            break;
        case cIdentifyIOCmdSetAllocated:
            if (pFwCmd->CSI != cCSI0_NvmCmdSet)
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            else
                pHostCmd->ctx.error = IdentifyAllocatedNamespaceIds((NvmeIdentifyAllocatedNamespaceIds_t *)pIdentifyData, pFwCmd->DW9_0.NSID, &transferSize);
            break;

        case cIdentifyIOCmdSetNamespace:
            if (pFwCmd->CSI != cCSI0_NvmCmdSet)
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            else
                pHostCmd->ctx.error = IdentifyIOCmdSetNamespaceAllocated((NvmeIdentifyIOCmdSetNamespaceCSI_t *)pIdentifyData, pFwCmd->DW9_0.NSID, pFwCmd->CSI, &transferSize);
            break;
       
        #endif

        case cIdentifyNamespaceGranularityList:
            if ((pFwCmd->DW9_0.NSID != 0) && (pFwCmd->DW9_0.NSID != 0xFFFFFFFF))
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                break;
            }
            pHostCmd->ctx.error = IdentifyNG((NvmeIdentifyNG_t *)pIdentifyData, pFwCmd->DW9_0.NSID, pFwCmd->CSI, &transferSize);
            break;

        default:
            //D_PRINTF("Invalid cmd!\n");
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
    }

    //ASSERT(transferSize <= IDENTIFY_DATA_BUFFER_SIZE);
    //Debug_Log(cLogHost, cLogAllLevels,("%s identify error = %X\n", __FUNCTION__, pHostCmd->ctx.error));

    if (pHostCmd->ctx.error == cEcNoError)
    {
        HostProtocol_TransferAdminData(pHostCmd, pIdentifyData, transferSize, cNoAutoFreeBuffer, NULL);
    }
}

//-----------------------------------------------------------------------------
/**
    Set Identify - Namespace Data

    @param[in]  pIdfy   identify namespace pointer
    @param[in]  nsid    namespace id (one based number)

    @return transfer size in byte count, zero if any error
**/
//-----------------------------------------------------------------------------
static Error_t SetIdentifyNamespaceData(NvmeIdentifyNamespace_t* pIdfy, uint32_t nsId)
{
    uint8_t lbafIndex;
    //uint32_t owner;
    DeviceProperty_t* pDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;
    uint64_t euiTemp;
    uint8_t  Index;

    // size and capacity
    pIdfy->NSZE = HalNvme_ControllerGetNamespaceSize(nsId - 1);
    pIdfy->NCAP = pIdfy->NSZE; 
    pIdfy->NUSE = pIdfy->NCAP; // if do not support the thin provisoning, NUSE == NCAP

    //Namepspace Features
    pIdfy->NSFEAT_NSABP = TRUE;
    pIdfy->NLBAF = cMaxNumberOfDeviceDataFormats - 1;            // Number of lba formats, 0 based
    pIdfy->FLBAS = gNvmeIfMgr.NsMgr.ns[nsId - 1].LBAF;

    // Meta data - Setting
    pIdfy->FLBAS_METADATA_LBA_END = gNvmeIfMgr.NsMgr.ns[nsId - 1].MS;

    #if METADATA_FUNC_SUPPORT == TRUE
    // Meta data - Capabilities
    pIdfy->MC.b.metadataTransferredExtendedLba    = CO_SUPPORT_META_EXTENDED_MODE;              // MC.b[0] = 1 (DIF is supported)
    pIdfy->MC.b.metadataTransferredSeperateBuffer = CO_SUPPORT_META_SEPERATE_MODE;               // MC.b[1] = 1 (DIX is supported w/ Meatadata pointer)
    
    // E2e Data protection - Capabilities(DPC)
    pIdfy->DPC_INFO_TYPE1 = CO_SUPPORT_META_P1_MODE;                      // namespace supports Protection Information Type 1.
    pIdfy->DPC_INFO_TYPE2 = CO_SUPPORT_META_P2_MODE;                      // namespace supports Protection Information Type 2.
    pIdfy->DPC_INFO_TYPE3 = CO_SUPPORT_META_P3_MODE;                      // namespace supports Protection Information Type 3.
    pIdfy->DPC_INFO_LAST_EIGHT_BYTES = CO_SUPPORT_META_LAST8_BYTES;           // the namespace supports protection information transferred as the last eight bytes of metadata.
    pIdfy->DPC_INFO_FIRST_EIGHT_BYTES = CO_SUPPORT_META_FIRST_BYTES;          // the namespace supports protection information transferred as the first eight bytes of metadata.
    #endif

    // E2e Data Protection - Setting (DPS)
    if (pIdfy->DPC_INFO_TYPE1 || pIdfy->DPC_INFO_TYPE2 || pIdfy->DPC_INFO_TYPE3)
    {
        pIdfy->PI  = gNvmeIfMgr.NsMgr.ns[nsId - 1].PI;
        pIdfy->PIL = gNvmeIfMgr.NsMgr.ns[nsId - 1].PIL;
    }


    pIdfy->NMIC = gNvmeIfMgr.NsMgr.ns[nsId - 1].Nmic;

    // FPI
    pIdfy->FPI.b.support    = 1;
    pIdfy->FPI.b.Percentage = 100 - (smIdentifyFpi & 0x7F);

    if (gFormatNsAll)  pIdfy->FPI.b.Percentage = 0;

    #if SUPPORT_IOL_TEST
    pIdfy->DLFEAT.b.ReadBehavior = 0x00;
    #else
    pIdfy->DLFEAT.b.ReadBehavior = 0x01;
    #endif

    pIdfy->NVMCAP[0] = gNvmeIfMgr.NsMgr.ns[nsId - 1].NSZE << LOG2(DeviceDataFormat_GetLbaDataSize((DeviceDataFormatId_t)pIdfy->FLBAS));

    if(gNvmeIfMgr.NsMgr.ns[nsId - 1].NsAttr.state)
    {
        pIdfy->NSATTR.b.WP = TRUE;
    }
    

    // eui64
    if (!pDeviceproperty->productInfo.eui64.eui_64[0])
    {
        pIdfy->EUI64 = NVME_EUI64;
        for (Index = 0; Index < 8; Index++)
        {
            memcpy((U8*)&euiTemp+Index, (U8*)&pIdfy->EUI64+(7-Index), 1);
        }
    }
    else
    {
        pIdfy->EUI64 = pDeviceproperty->productInfo.eui64.eui64;
        for (Index = 0; Index < 8; Index++)
        {
            memcpy((U8*)&euiTemp+Index, &pDeviceproperty->productInfo.eui64.eui_64[7-Index], 1);
        }
    }

    euiTemp += (nsId - 1);                       // sriov, last byte of eui64 different on each ns
    for (Index = 0; Index < 8; Index++)
    {
        memcpy((U8*)&pIdfy->EUI64+Index, (U8*)&euiTemp+7-Index, 1);
    }
    pIdfy->NGUID[1] = pIdfy->EUI64;

    // LBA format
    for (lbafIndex = 0; lbafIndex < cMaxNumberOfDeviceDataFormats; lbafIndex++)
    {
        pIdfy->LBAF[lbafIndex].LBADS = LOG2(DeviceDataFormat_GetLbaDataSize((DeviceDataFormatId_t)lbafIndex));
        pIdfy->LBAF[lbafIndex].MS    = DeviceDataFormat_GetLbaMetaDataSize((DeviceDataFormatId_t)lbafIndex);
        pIdfy->LBAF[lbafIndex].RP    = DeviceDataFormat_GetPerfLevel((DeviceDataFormatId_t)lbafIndex);
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Identify - Namespace

    @param[in]  pIdfy   identify namespace pointer
    @param[in]  nsid    namespace id (one based number)

    @return transfer size in byte count, zero if any error
**/
//-----------------------------------------------------------------------------
Error_t IdentifyNamespace(NvmeIdentifyNamespace_t* pIdfy, uint32_t* transferSize, uint32_t funId, uint32_t nsId)
{
    uint8_t lbafIndex;
    DeviceProperty_t* pDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;
    uint8_t  Index;

    if (nsId != 0xFFFFFFFF)
    {
        if ((nsId > SUP_NUM_OF_NAMESPACES) ||(0 == nsId))
        {
            return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }

        if (!gNvmeIfMgr.NsMgr.ns[nsId - 1].Create)
        {
            if(transferSize != NULL)
            {
                *transferSize = sizeof(NvmeIdentifyNamespace_t);
            }
            return cEcNoError;
        }

        if ((!gNvmeIfMgr.NsMgr.ns[nsId - 1].Attach) || (!(Nvme_IsAttached(HalNvme_ControllerGetNamespaceOwner(nsId - 1), funId))))  //sriov
        {
            if(transferSize != NULL)
            {
                *transferSize = sizeof(NvmeIdentifyNamespace_t);
            }
            return cEcNoError;
        }

    }


    // returns an identify namespace data struct that specifies capabilities that are common across namespaces for this controller
    if (nsId == 0xFFFFFFFF)
    {
        #if (CO_SUPPORT_NAMESPACE_MANAGEMENT == FALSE)
        return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        #else
	    //TODO : NMIC FLBAS Need to consider as specifies capabilities that are common across namespaces for the controller.
        /*           
        for (Index = 1; Index <= SUP_NUM_OF_NAMESPACES; Index++)
        {
            if (gNvmeIfMgr.NsMgr.ns[Index - 1].Create)
            {
                pIdfy->NSZE += HalNvme_ControllerGetNamespaceSize(Index - 1);
            }
        }
        */
        pIdfy->NCAP = pIdfy->NSZE;
        pIdfy->NUSE = pIdfy->NCAP; // if do not support the thin provisoning, NUSE == NCAP

        //Namepspace Features
        pIdfy->NSFEAT_NSABP = TRUE;
        pIdfy->NLBAF        = cMaxNumberOfDeviceDataFormats - 1;
        
        // Meta data - Capabilities
        #if METADATA_FUNC_SUPPORT == TRUE
        pIdfy->MC.b.metadataTransferredExtendedLba    = CO_SUPPORT_META_EXTENDED_MODE;              // MC.b[0] = 1 (DIF is supported)
        pIdfy->MC.b.metadataTransferredSeperateBuffer = CO_SUPPORT_META_SEPERATE_MODE;               // MC.b[1] = 1 (DIX is supported w/ Meatadata pointer)

        // E2e Data protection - Capabilities(DPC)
        pIdfy->DPC_INFO_TYPE1 = CO_SUPPORT_META_P1_MODE;                      // namespace supports Protection Information Type 1.
        pIdfy->DPC_INFO_TYPE2 = CO_SUPPORT_META_P2_MODE;                      // namespace supports Protection Information Type 2.
        pIdfy->DPC_INFO_TYPE3 = CO_SUPPORT_META_P3_MODE;                      // namespace supports Protection Information Type 3.
        pIdfy->DPC_INFO_LAST_EIGHT_BYTES = CO_SUPPORT_META_LAST8_BYTES;           // the namespace supports protection information transferred as the last eight bytes of metadata.
        pIdfy->DPC_INFO_FIRST_EIGHT_BYTES = CO_SUPPORT_META_FIRST_BYTES;          // the namespace supports protection information transferred as the first eight bytes of metadata.
        #endif

        // FPI
        pIdfy->FPI.b.support = 0;

        #if SUPPORT_IOL_TEST
        pIdfy->DLFEAT.b.ReadBehavior = 0x00;
        #else
        pIdfy->DLFEAT.b.ReadBehavior = 0x01;
        #endif

        pIdfy->NVMCAP[0] = pIdfy->NSZE << LOG2(4096);

        // LBA format example
        // TODO : Need to sync SRS_Identify
        for (lbafIndex = 0; lbafIndex < cMaxNumberOfDeviceDataFormats; lbafIndex++)
        {
            // Each name space can use four lba formats supported by Data Manager.
            pIdfy->LBAF[lbafIndex].LBADS = LOG2(DeviceDataFormat_GetLbaDataSize((DeviceDataFormatId_t)lbafIndex));
            pIdfy->LBAF[lbafIndex].MS    = DeviceDataFormat_GetLbaMetaDataSize((DeviceDataFormatId_t)lbafIndex);
            pIdfy->LBAF[lbafIndex].RP    = DeviceDataFormat_GetPerfLevel((DeviceDataFormatId_t)lbafIndex);
        }
        #endif
    }
    else
    {
        SetIdentifyNamespaceData(pIdfy, nsId);
    }

    if (transferSize != NULL)
    {
        *transferSize = sizeof(NvmeIdentifyNamespace_t);
    }
    
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Identify - Controller data

    @param[in]  pIdfy   identify controller data pointer

    @return transfer size in byte count, zero if any error
**/
//-----------------------------------------------------------------------------
Error_t IdentifyControllerData(NvmeIdentifyController_t* pIdfy, uint32_t nsid, uint32_t* transferSize, uint32_t funId)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);

    MEM_COPY(pIdfy, &_nvmeIdentifyController, sizeof(NvmeIdentifyController_t));

    signed char subqnqAttach[3];  // @SDK5.2 Need to Sync Later

    pIdfy->CMIC_TWO_OR_MORE_PCIE_CONTROLLERS = (Pcie_IsSriovEnable())? 1 : 0;//(SRIOV_SUPPORT)? 1 : 0;   // more than one controller.
    pIdfy->CMIC_SR_IOV_ASSOCIATED = ((Pcie_IsSriovEnable()) && (funId > 0)) ? 1 : 0;//(SRIOV_SUPPORT && funId > 0) ? 1 : 0;   // function 0 is PF, others are VF.

    pIdfy->CMIC_TWO_OR_MORE_PCIE_PORTS = 0;//(PCIE_DUAL_PORT == FEATURE_SUPPORTED) ? 1 : 0;

    //Itoa(funId, subqnqAttach);
    //CharCohesion((signed char*)(pIdfy->SUBNQN), subqnqAttach);  // @SDK5.2 Need to Sync Later

    pIdfy->CNTLID = (uint16_t)funId + PF_CNTID;

    if (funId)
    {
        #if SUPPORT_SRIOV_FOR_UBUNTU
        //pIdfy->SN[12] = funId+'A'-1;      //        just for ubuntu Disks app to show multiple node
        pIdfy->SUBNQN[46] = funId+'A'-1;    //        avoid char other than number and alphabet
        #endif
        
        pIdfy->OACS = _nvmeIdentifyVF_OACS;
    }

#if CO_SUPPORT_PLACEMENT_DIRECTIVE
    //if (smDirectiveMgr.directiveMode == 0x02)
    {
        pIdfy->NUMBER_OF_SCHEDULING_DOMAINS = 4;
    }
#endif   
    #if (CO_SUPPORT_NAMESPACE_MANAGEMENT == FEATURE_SUPPORTED)
    pIdfy->TNVMCAP[0] = gNvmeIfMgr.NsMgr.tNVMCap;
    pIdfy->UNVMCAP[0] = gNvmeIfMgr.NsMgr.uNVMCap;
    #endif

    typedef struct 
    {
        uint64_t unvmcap;
        uint8_t FR[8];

    } IdentifyInfo_t;
    
    IdentifyInfo_t idenInfo;
    idenInfo.unvmcap = pIdfy->UNVMCAP[0];
    MEM_COPY(idenInfo.FR, pIdfy->FR, 8);
    
    TRACELOG_RECORD_INFO(cTrUNVMCap, &idenInfo, 16);

    Debug_Log(cLogCommon, cLogAllLevels, ("[ADMI]   tNVMCap:%x %x uNVMCap:%x %x\n",  
        HIGH32(pIdfy->TNVMCAP[0]), LOW32(pIdfy->TNVMCAP[0]),
        HIGH32(pIdfy->UNVMCAP[0]), LOW32(pIdfy->UNVMCAP[0])));
    // TRACELOG_RECORD_INFO(cTrUNVMCap, pIdfy->UNVMCAP, 8);

    // Debug_DumpMemU32PerLine((uint32_t)pIdfy, sizeof(NvmeIdentifyController_t), 32);
    // Debug_Log(cLogCommon, cLogAllLevels, ("\n"));

    if(transferSize != NULL)
    {
        *transferSize = sizeof(NvmeIdentifyController_t);
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Identify - Active namespace Ids (CNS 02h) (CNS 07h)

    @param[in]  pIdfy   identify active namespace ids pointer
    @param[in]  nsid    namespace id

    @return transfer size in byte count, zero if any error
**/
//--------------------------------------------------------------------------
static Error_t IdentifyActiveNamespaceIds(NvmeIdentifyActiveNamespaceIds_t* pIdfy, uint32_t* transferSize, uint32_t funId, uint32_t nsId)
{
    uint32_t index;

    if ((nsId == 0xFFFFFFFE) || (nsId == 0xFFFFFFFF))
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if (nsId > SUP_NUM_OF_NAMESPACES)  //MVMe-PTC 6.0
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    index = 0;

    nsId++; // containing active NSIDs in increasing order that are greater than NSID value;

    // return the active nsid that are greater than the value nsid
    while (nsId <= SUP_NUM_OF_NAMESPACES)
    {
        if (gNvmeIfMgr.NsMgr.ns[nsId - 1].Attach && (gNvmeIfMgr.NsMgr.ns[nsId - 1].Owner & (((uint64_t)1) << (funId))))     // sriov
        {
            pIdfy->ACTIVE_NSID[index++] = nsId;
            Debug_Log(cLogHost, cLogInfo,("[ID  ]  Active nsId:%2x\n", nsId));
        }
        nsId++;
    }

    // Debug_DumpMemU32PerLine((uint32_t)pIdfy, sizeof(NvmeIdentifyActiveNamespaceIds_t), 32);

    *transferSize = sizeof(NvmeIdentifyActiveNamespaceIds_t);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Identify - namespace Identifier descriptor

    @param[in]  pIdfy   identify namespace ids pointer
    @param[in]  nsid    namespace id

    @return transfer size in byte count, zero if any error
**/
//--------------------------------------------------------------------------
static Error_t IdentifyNamespaceIdfDesc(void* pIdfy, uint32_t* transferSize, uint32_t funId, uint32_t nsId)
{
    NvmeIdentifyNamespaceIdfDesc_t* pBuffer = (NvmeIdentifyNamespaceIdfDesc_t*)pIdfy;
    uint32_t nsid0 = nsId - 1;  // convert to zero based id

    DeviceProperty_t* pDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;
    uint64_t euiTemp;
    uint8_t  index;

    if (nsId == 0xFFFFFFFF)
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else if ((nsId == 0) || (nsId > SUP_NUM_OF_NAMESPACES))
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else if (!(Nvme_IsAttached(HalNvme_ControllerGetNamespaceOwner(nsid0), funId)))   //sriov
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    
    pBuffer->NIDT1 = cIdentifierTypeEUI64;  //EUI64
    pBuffer->NIDL1 = cIdentifierLengthEUI64;

    if (!pDeviceproperty->productInfo.eui64.eui_64[0])
    {
        uint64_t NID1_64 = NVME_EUI64;
        for (index = 0; index < 8; index++)
        {
            memcpy((U8*)&euiTemp+index, (U8*)&NID1_64+(7-index), 1);
        }
    }
    else
    {
        for (index = 0; index < 8; index++)
        {
            memcpy((U8*)&euiTemp+index, &pDeviceproperty->productInfo.eui64.eui_64[7-index], 1);
        }
    }

    euiTemp += (nsId - 1);
    for (index = 0; index < 8; index++)
    {
        memcpy(&pBuffer->NID1[index], (U8*)&euiTemp+7-index, 1);
    }

    pBuffer->NIDT2 = cIdentifierTypeNGUID;
    pBuffer->NIDL2 = cIdentifierLengthNGUID;

    for (index = 0; index < 8; index++)
    {
        memcpy(&pBuffer->NID2[8+index], (U8*)&euiTemp+7-index, 1);
    }

    *transferSize = IDENTIFY_DATA_BUFFER_SIZE;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Identify - Allocated namespace Ids  (CNS 10h) (CNS 1Ah)

    @param[in]  pIdfy   identify allocated namespace ids pointer
    @param[in]  nsid    namespace id

    @return transfer size in byte count, zero if any error
**/
//--------------------------------------------------------------------------
static Error_t IdentifyAllocatedNamespaceIds(NvmeIdentifyAllocatedNamespaceIds_t* pIdfy, uint32_t nsid, uint32_t* transferSize)
{
    uint32_t index = 0;
    uint32_t i;

    if ((nsid == 0xFFFFFFFE) || (nsid == 0xFFFFFFFF) || (nsid > SUP_NUM_OF_NAMESPACES))  //DM 6.0
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    nsid++;
    
    // fill all allocated namespace Ids which is greater than nsId.
    for (i = nsid; i <= SUP_NUM_OF_NAMESPACES; i++)
    {
        if (HalNvme_ControllerIsNsEnabled(i - 1))
        {
            pIdfy->ALLOCATED_NSID[index] = i;
            index++;
            Debug_Log(cLogHost, cLogDebug,("---Allocated NSID[0x%X]\n", nsid));
        }
    }

    *transferSize = sizeof(NvmeIdentifyAllocatedNamespaceIds_t);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Identify -Allocated Namespace  (CNS 11h)

    @param[in]  pIdfy   identify namespace pointer
    @param[in]  nsid    namespace id (one based number)

    @return transfer size in byte count, zero if any error
**/
//-----------------------------------------------------------------------------
static Error_t IdentifyAllocatedNamespace(NvmeIdentifyNamespace_t* pIdfy, uint32_t nsid, uint32_t* transferSize)
{
    uint8_t lbafIndex;

    if ((nsid > SUP_NUM_OF_NAMESPACES) || (0 == nsid)) //invalid nsid
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if (!gNvmeIfMgr.NsMgr.ns[nsid - 1].Create)  //unallocated nsid
    {
        MEM_CLR(pIdfy, sizeof(NvmeIdentifyNamespace_t)); // return a zero filled data structure
    }
    else
    {
        SetIdentifyNamespaceData(pIdfy, nsid);
    }

    *transferSize = sizeof(NvmeIdentifyNamespace_t);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Identify - Controller list which contains controller ids that are attached to the specified namespace  (CNS 12h)

    @param[in]  pIdfy   identify controller list pointer
    @param[in]  nsId    namespace id
    @param[in]  cntId   controller id

    @return transfer size in byte count, zero if any error
**/
//--------------------------------------------------------------------------
static Error_t IdentifyAttachedControllerList(NvmeIdentifyControllerList_t* pIdfy, uint32_t nsId, uint32_t cntId, uint32_t* transferSize)
{
    uint16_t index;
    uint16_t listIndex = 0;
    uint16_t fid;
    uint64_t owner;

    if (nsId == 0xFFFFFFFF)
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else if((nsId == 0) || ((nsId != 0xFFFFFFFF)&&(nsId > SUP_NUM_OF_NAMESPACES)))
        return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    else if(!gNvmeIfMgr.NsMgr.ns[nsId - 1].Create)
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);

    if (!cntId) cntId = PF_CNTID;

    if ((nsId) && (nsId <= SUP_NUM_OF_NAMESPACES))
    {
        owner = HalNvme_ControllerGetNamespaceOwner(nsId - 1);

        for (fid = (cntId - PF_CNTID); fid < NUMBER_OF_HW_FUNC; fid++)
        {
            if (Nvme_IsAttached(owner, fid))
            {
                pIdfy->CNTID[listIndex] = fid + PF_CNTID;
                listIndex++;
            }

        }
        pIdfy->NUM_CNTID = listIndex;
    }
    *transferSize = sizeof(NvmeIdentifyControllerList_t);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Identify - Controller list which contains controller ids  (CNS 13h)

    @param[in]  pIdfy   identify controller list pointer
    @param[in]  cntId   controller id

    @return transfer size in byte count, zero if any error
**/
//--------------------------------------------------------------------------
static Error_t IdentifyControllerList(NvmeIdentifyControllerList_t* pIdfy, uint32_t cntId, uint32_t* transferSize)
{
    uint16_t index;
    uint16_t listIndex = 0;
    uint16_t fid;

    if (!cntId) cntId = PF_CNTID;

    // fill all controller ids which is greater than or equal to cntId
    for (fid = (cntId - PF_CNTID); fid < NUMBER_OF_HW_FUNC; fid++)
    {
        if (BA_TESTB_U32_L2M(gNvmeIfMgr.ctrlReady, fid))
        {
            pIdfy->CNTID[listIndex] = fid + PF_CNTID;
            listIndex++;
            Debug_Log(cLogNvme, cLogInfo,("[CMD ] Iden(13) CtrLst %2X\n", fid));
            TRACELOG_RECORD_INFO(cTrIdenCtrLst, &fid, 1);

        }
    }

    pIdfy->NUM_CNTID = listIndex;
    *transferSize = sizeof(NvmeIdentifyControllerList_t);

    return cEcNoError;
}

#if CO_SUPPORT_VIRTUALIZATION
//-----------------------------------------------------------------------------
/**
    Identify - Primary Controller  (CNS 14h)

    @param[in]  pIdfy   identify controller list pointer
    @param[in]  cntId   controller id

    @return transfer size in byte count, zero if any error
**/
//--------------------------------------------------------------------------
static Error_t IdentifyPrimaryControllerCaps(NvmeIdentifyPrimaryControllerCaps_t* pIdfy, uint32_t* transferSize)
{
    MEM_COPY((&pIdfy->PC_Cap), (&SYSINFO->d.NVMeData.d.VM.primaryControllerCap), sizeof(NvmePrimaryControllerCaps_t));

    *transferSize = sizeof(NvmeIdentifyPrimaryControllerCaps_t);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Identify - Secondary Controller  (CNS 15h)

    @param[in]  pIdfy   identify controller list pointer
    @param[in]  cntId   controller id

    @return transfer size in byte count, zero if any error
**/
//--------------------------------------------------------------------------
static Error_t IdentifySecondaryControllerList(NvmeIdentifySecondaryControllerList_t* pIdfy, uint32_t* transferSize)
{
    pIdfy->Num_Identifiers = NUMBER_OF_HW_PCIE_VF;
    MEM_COPY((pIdfy->SC_Entry), (SYSINFO->d.NVMeData.d.VM.secondaryController), sizeof(NvmeSecondaryControllerEntry_t) * NUMBER_OF_HW_PCIE_VF);
    *transferSize = sizeof(NvmeIdentifySecondaryControllerList_t);

    return cEcNoError;
}
#endif

#if (NVME_MAJOR_VER_NUM == 2)
//-----------------------------------------------------------------------------
/**
    Identify - IO Cmd Set Specific Identify Namespace data structure (CNS 05h)

    @param[in]  pIdfy   identify controller list pointer
    @param[in]  cntId   controller id

    @return transfer size in byte count, zero if any error
**/
//--------------------------------------------------------------------------
static Error_t IdentifyIOCmdSetNamespaceCSI(NvmeIdentifyIOCmdSetNamespaceCSI_t* pIdfy, uint32_t funId, uint32_t nsId, uint32_t csi, uint32_t* transferSize)
{
    if (nsId != 0xFFFFFFFF)
    {
        if ((nsId > SUP_NUM_OF_NAMESPACES) || (nsId == 0))
        {
            return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        if(!gNvmeIfMgr.NsMgr.ns[nsId - 1].Create)
        {
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }

        if ((Nvme_IsAttached(HalNvme_ControllerGetNamespaceOwner(nsId - 1), funId)))
        {

        }
    }
    else
    {
        //return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    *transferSize = sizeof(NvmeIdentifyIOCmdSetNamespaceCSI_t);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Identify - IO Cmd Set specific Identify Controller data structure CSI0  (CNS 06h)

    @param[in]  pIdfy   identify controller list pointer
    @param[in]  cntId   controller id

    @return transfer size in byte count, zero if any error
**/
//--------------------------------------------------------------------------
static Error_t IdentifyIOCmdSetControllerCSI0(NvmeIdentifyControlCSI0_t* pIdfy, uint32_t csi, uint32_t* transferSize)
{
    #if CO_SUPPORT_VERIFY
    pIdfy->VerifySizeLimit = _nvmeIdentifyController.MDTS;
    #endif
    #if CO_SUPPORT_WRITE_ZEROES
    pIdfy->WriteZeroesSizeLimit = _nvmeIdentifyController.MDTS;
    #endif
    #if CO_SUPPORT_WRITE_UNCORRECTABLE
    pIdfy->WriteUncSizeLimit = _nvmeIdentifyController.MDTS;
    #endif
    #if CO_SUPPORT_DATASET_MANAGEMENT
    //pIdfy->DatasetManagementRangesLimit
    //pIdfy->DatasetManagementRangeSizeLimit
    //pIdfy->DatasetManagementSizeLimit
    #endif

    *transferSize = sizeof(NvmeIdentifyControlCSI0_t);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Identify - IO Cmd Set Independen Identify Namespace data structure (CNS 08h)

    @param[in]  pIdfy   identify allocated namespace ids pointer
    @param[in]  nsid    namespace id

    @return transfer size in byte count, zero if any error
**/
//--------------------------------------------------------------------------
static Error_t IdentifyIOCmdSetIndependent(NvmeIdentifyIOCmdSetIndependent_t* pIdfy, uint32_t funId, uint32_t nsId, uint32_t* transferSize)
{
    uint32_t index = 0;
    uint32_t i;

    if (nsId != 0xFFFFFFFF)
    {
        if ((nsId > SUP_NUM_OF_NAMESPACES) || (nsId == 0))
        {
            return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        if(!gNvmeIfMgr.NsMgr.ns[nsId - 1].Create)
        {
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }

        if ((Nvme_IsAttached(HalNvme_ControllerGetNamespaceOwner(nsId - 1), funId))) 
        {
            pIdfy->NMIC = gNvmeIfMgr.NsMgr.ns[nsId - 1].Nmic;
            pIdfy->FPI.b.support    = 1;
            pIdfy->FPI.b.Percentage = 100 - (smIdentifyFpi & 0x7F);

            if (gFormatNsAll) pIdfy->FPI.b.Percentage = 0;

            pIdfy->NSATTR = gNvmeIfMgr.NsMgr.ns[nsId - 1].NsAttr.state ? 1 : 0;
            pIdfy->NSTAT = 0x01;
        }
    }
    else
    {
        //pIdfy->UIDREUSE = 0x01; 
    }

    *transferSize = sizeof(NvmeIdentifyIOCmdSetIndependent_t);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Identify - I/O Command Set specific Identify Namespace data structure for an Allocated Namespace ID (CNS 1Bh)

    @param[in]  pIdfy   identify allocated namespace ids pointer
    @param[in]  nsid    namespace id

    @return transfer size in byte count, zero if any error
**/
//--------------------------------------------------------------------------
static Error_t IdentifyIOCmdSetNamespaceAllocated(NvmeIdentifyIOCmdSetNamespaceCSI_t* pIdfy, uint32_t nsId, uint32_t csi, uint32_t* transferSize)
{
    if (nsId != 0xFFFFFFFF)
    {
        if ((nsId > SUP_NUM_OF_NAMESPACES) || (nsId == 0))
        {
            return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        if (gNvmeIfMgr.NsMgr.ns[nsId - 1].Create) 
        {

        }
    }
    else
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    *transferSize = sizeof(NvmeIdentifyIOCmdSetNamespaceCSI_t);
    return cEcNoError;
}
#endif

//-----------------------------------------------------------------------------
/**
    Identify - Identify Namespace Granularity (CNS 16h)

    @param[in]  pIdfy   identify allocated namespace ids pointer
    @param[in]  nsid    namespace id

    @return transfer size in byte count, zero if any error
**/
//--------------------------------------------------------------------------
static Error_t IdentifyNG(NvmeIdentifyNG_t* pIdfy, uint32_t nsId, uint32_t csi, uint32_t* transferSize)
{
    pIdfy->NgDesc[0].NSZE = pIdfy->NgDesc[0].NCAP = 4096;

    *transferSize = sizeof(NvmeIdentifyNG_t);
    return cEcNoError;
}
