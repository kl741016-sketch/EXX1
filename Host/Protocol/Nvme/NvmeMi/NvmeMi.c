// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file mi.c
*
* The MCTP module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "Debug.h"
#include "SysTypes.h"
#include "SharedVarsSoc.h"
#include "HalI2c.h"
#include "HalNvmeMi.h"
#include "WarmBootStatistics.h"
#include "NvmeMi.h"
#include "Mathematics.h"
#include "NvmeAdminCommands.h"
#include "NvmeIdentify.h"
#include "MctpOps.h"
#include "Mctp.h"
#include "MctpCmdList.h"
#include "HalTimer.h"
#include "SysInfoTypes.h"
#include "DeviceProperty.h"
#include "NvmeGetLogPage.h"
#include "IdlePowerDown.h"
#include "NvmeMiError.h"
#include "NvmeIrq.h"
#include "PcieVdmIrq.h"
#include "RegPcieX4Assist.h"
#include "RegPcie.h"
#include "DeviceProperty.h"
#include "NvmeCmds.h"
#include "FirmwareConfig.h"
#include "NvmeIdentify.h"
#include "HalNvmeCent.h"

#if (_CLUSTER_ == _EX_CLUSTER_)
#include "HalIrqNvic.h"
#include "MemoryMapM7.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#else
#include "HalIrqGic.h"
#include "FirmwareImage.h"
#endif

#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
#include "ExtraProcessorIpc.h"
#include "TraceLogRecord.h"
#endif

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define NVME_MI_MESSAGE_CRC_LENGTH    (0x4)
#define NVME_MI_MESSAGE_NMIMT         (0x01)
#define NVME_MI_MESSAGE_ROR_MASK      (0x80)
#define NVME_MI_MCTP_HEADER_SIZE      (0x04)
#define NVME_MI_MESSAGE_TYPE_MASK     (0x87)
#define NVME_MI_CONFIG_GET_PORTID_BIT (0x18)
#define NVME_MI_ADMIN_CMD_MAX_LENGTH  (0x1000)
#define NVME_MI_BUF_OFFST_CSI0        (0)
#define NVME_MI_BUF_OFFST_CSI1        (1)
#define NVME_MI_BUF_OFFST_MCTP        (2)

#define GET_LOG_PAGE                  (0x02)
#define IDENTIFY                      (0x06)
#define SET_FEATURE                   (0x09)
#define GET_FEATURE                   (0x0A)
#define NAMESPACE_MANAGEMENT          (0x0D)
#define FIRMWARE_COMMIT               (0x10)
#define FIRMWARE_IMAGE_DOWNLOAD       (0x11)
#define DEVICE_SELF_TEST              (0x14)
#define NAMESPACE_ATTACHMENT          (0x15)
#define VIRTUALIZATION_MANAGEMENT     (0x1C)
#define FORMAT_NVM                    (0x80)
#define SECURITY_SEND                 (0x81)
#define SECURITY_RECEIVE              (0x82)
#define SANITIZE                      (0x84)
#define RECOVERY                      (0xE0)

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1)) || (_CLUSTER_ == _FE_CLUSTER_)
NvmeMiInfo_t gNvmeMiInfo[cMaxPortType*cCmdSlotCount] = {0};
DRAM_DATA NvmeMiSSTA_t gPrevSSTA[cMaxPortType*cCmdSlotCount] = {MI_SSTA_IDLE};
NvmeMiCtx_t gMiSendRespBuf[cMaxPortType];
NvmeMiCtx_t gMiRecvBuf[cMaxPortType*(cCmdSlotCount+1)] = {0}; // +1 for mctp control command
NvmeMiCtx_t gMiErrRecvBuf = {0};
uint32_t gRespMsgSize[cMaxPortType*cCmdSlotCount] = {0};
uint8_t  gCurrCmdSlot = 0;
uint32_t gMiCounter = 0;
// uint8_t  gMiErrMsgBuf[NVME_MI_LOADER_BUF_SIZE] = {NULL};
DRAM_DATA uint8_t  gMiClearStatus[cMaxPortType] = {FALSE};
DRAM_DATA uint32_t gAdminDataLength = 0x00;
DRAM_DATA uint32_t gAdminDataOffset = 0x00;

#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1)) || LOADER_MI_SUPPORT_CP_CMD
static NvmeMiCtx_t gNvmeMiReplayResp[cMaxPortType*cCmdSlotCount] = {0};
NvmeMiCtx_t gReplaySendBuf[cMaxPortType];
#endif

#endif
DRAM_CODE const MIAdminCommandSet MIAdminCmdsupportedFeatureCapability[] =
{
    //      reserved,        supportMI
    {       FALSE,            FALSE                     }, // DeleteIoSubmissionQueue / Abrot   = 0x00;
    {       FALSE,            FALSE                     }, // CreateIoSubmissionQueue           = 0x01;
    {       FALSE,            TRUE                      }, // GetLogpage                        = 0x02;
    [cDeleteIoCompletionQueue]= 
    {       FALSE,            FALSE                     }, // DeleteIoCompletionQueue           = 0x04;
    {       FALSE,            FALSE                     }, // CreateIoCompletionQueue           = 0x05;
    {       FALSE,            TRUE                      }, // Identify                          = 0x06;
    [cSetFeatures]=
    {       FALSE,            TRUE                      }, // SetFeatures                       = 0x09;
    {       FALSE,            TRUE                      }, // GetFeatures                       = 0x0A;
    [cAsynchronousEventRequest]=
    {       FALSE,            FALSE                     }, // AsynchronousEventRequest          = 0x0C;
    {       FALSE,            TRUE                      }, // NamespaceManagement               = 0x0D;
    [cFirmwareCommit]=
    {       FALSE,            TRUE                      }, // FirmwareCommit                    = 0x10;
    {       FALSE,            TRUE                      }, // FirmwareImageDownload             = 0x11;
    [cSelfTest]=
    {       FALSE,            TRUE                      }, // SelfTest                          = 0x14;
    {       FALSE,            TRUE                      }, // NamespaceAttachment               = 0x15;
    {       FALSE,            FALSE                     }, // keep Alive                         = 0x16;
    [cDirectiveSend]=
    {       FALSE,            FALSE                     }, // DirectiveSend                     = 0x19;
    {       FALSE,            FALSE                     }, // DirectiveReceive                  = 0x1A;
    [cVirtualManagement]=
    {       FALSE,            TRUE                      }, // VirtualManagement                 = 0x1C;
    {       FALSE,            FALSE                     }, // NVMeMISend                        = 0x1D;
    {       FALSE,            FALSE                     }, // NVMeMIReceive                     = 0x1E;
    // Fabric and Doorbell Buffer Config both prohibited, so didn't list
    [cFormatNvm]=
    {       FALSE,            TRUE                      }, // FormatNvm                         = 0x80;
    {       FALSE,            TRUE                      }, // SecurityReceive                   = 0x81;
    {       FALSE,            TRUE                      }, // SecuritySend                      = 0x82;
    [cSanitize]=
    {       FALSE,            TRUE                      }, // Sanitize                          = 0x84;
    [cGetLBAStatus]=
    {       FALSE,            TRUE                      }, // GetLBAStatus                      = 0x86;
    [cRecovery]=
    {       FALSE,            TRUE                      }, // Recovery                          = 0xE0;
};

DRAM_CODE const MIFeatureCapability_t MIsupportedFeatureCapability[(uint32_t)cNumberOfSupportedFeatureIds] =
{
    // getSetSkip based NVMe spec 5.27.1 Figure 316
    //      reserved,       supportMI                               getSetSkip    checkInMI
    {         FALSE,          FALSE,                                 TRUE,                                   FALSE},
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=1,  Arbitration burst AB=3, LPW=2, MPW=2, HPW=2
    {         FALSE,           TRUE,                                 TRUE,                                   TRUE},     // FID=2,  Power management
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=3,  LBA Range Type
    {         FALSE,           TRUE,                                 TRUE,                                   TRUE},     // FID=4,  Temperature threshold
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=5,  Error Recovery
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=6,  Volatile write cache
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=7,  Number of queues
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=8,  Interrupt Coalescing
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=9,  Interrupt Vector Configuration
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=A,  Write Atomicity
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=B,  Asynchronous Event Configuration
    {         FALSE,           TRUE,                                FALSE,                                   TRUE},     // FID=C,  Autonomous Power State Transition
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=D,  Host Memory Buffer
    {         FALSE,           TRUE,                                FALSE,                                   TRUE},     // FID=E,  Timestamp
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=F,  Keep Alive Timer
    {         FALSE,          CO_SUPPORT_THERMAL_MANAGEMENT,        CO_SUPPORT_THERMAL_MANAGEMENT,           TRUE},     // FID=10, Host Controlled Thermal Management
    {         FALSE,           TRUE,                                 TRUE,                                   TRUE},     // FID=11, Non-Operational Power State Config
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=12, Read Recovery Level Config
    {         FALSE,          FALSE,                                FALSE,                                   TRUE},     // FID=13, Predictable Latency Mode Config
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=14, Predictable Latency Mode Window
    [cLbaStatusInformationAttributes]=
    {         FALSE,          CO_SUPPORT_GET_LBA_STATUS,             TRUE,                                   TRUE},     // FID=15, LBA Status Information Attributes
    {         FALSE,          FALSE,                                FALSE,                                   TRUE},     // FID=16, Host Behavior Support
    {         FALSE,           TRUE,                                 TRUE,                                   TRUE},     // FID=17, Sanitize Config
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=18, Endurance Group Event Configuration
    {         FALSE,           TRUE,                                 TRUE,                                   TRUE},     // FID=19, I/O Command Set Profile
    {         FALSE,           TRUE,                                 TRUE,                                   TRUE},     // FID=1A, Spinup Control
    [cKeyValueConfiguratiuon]=
    {         FALSE,           TRUE,                                 TRUE,                                   TRUE},     // FID=20, Key Value Configuratiuon
#if (NVME_MAJOR_VER_NUM > 1) // NVMe spec revision 2.0 or later
    [cEnhancedControllerMetadata]=
    {         FALSE,           TRUE,                                FALSE,                                   TRUE},     // FID=0x7D, Enhanced Controller Metadata
#else
    [cEnhancedControllerMetadata]=
    {         FALSE,          FALSE,                                FALSE,                                   TRUE},     // FID=0x7D, Enhanced Controller Metadata
#endif
    [cControllerMetadata]=
    {         FALSE,           TRUE,                                FALSE,                                   TRUE},     // FID=0x7E, Controller Metadata
    [cNamespaceMetadata]=
    {         FALSE,           TRUE,                                FALSE,                                   TRUE},     // FID=0x7F, Namespace Metadata
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=0x80, Software Progres Marker
    {         FALSE,          FALSE,                                FALSE,                                   TRUE},     // FID=0x81, Host Identifier
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=0x82, Reservation Notification Mask
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=0x83, Reservation Persistance
    {         FALSE,          FALSE,                                 TRUE,                                   TRUE},     // FID=0x84, Namespace Write Protection Config
};
/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1)) || (_CLUSTER_ == _FE_CLUSTER_)
Error_t NvmeMiReadMsg(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx, uint16_t cmdPoolIndex);
static Error_t NvmeMiProcessCmd(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx);
static Error_t NvmeMiPcieCmdHandler(NvmeMiMgr_t* pMiMgr, void* pMiCtx);
static Error_t NvmeMiAdminReqCmdHandler(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx);
static bool NvmeMiChkMsgValid(void* pMiCtxMsg, uint32_t msgSize);
static Error_t NVMeMiSendResponse(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiRecvCtx, NvmeMiCtx_t* pRespCmd, uint32_t respMsgSize);
static void NvmeMiReinitCSI(uint8_t portType, uint8_t commandSlot);
static Error_t NvmeMiSetMoreProcessRequiredResp(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx);
#endif

#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1)) || (_CLUSTER_ == _FE_CLUSTER_) && LOADER_MI_SUPPORT_CP_CMD
static Error_t NvmeMiCtrlPrimCmdHandler(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx);
#endif

#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1)) || ((_CLUSTER_ == _FE_CLUSTER_) && LOADER_MI_SUPPORT_MI_CMD)
static Error_t NvmeMiCmdHandler(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx);
static Error_t NvmeMiConfigGet(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx);
static Error_t NvmeMiConfigSet(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx);
static Error_t NvmeMiReadDataStructure(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx);
static Error_t NvmeMiSubsysHealthPoll(NvmeMiMgr_t *pMiMgr, NvmeMiCtx_t* pMiCtx);
static Error_t NvmeMiControlHealthPoll(NvmeMiMgr_t *pMiMgr, NvmeMiCtx_t* pMiCtx);
static Error_t NvmeMiVpdRead(NvmeMiMgr_t *pMiMgr, NvmeMiCtx_t* pMiCtx);
#if NVME_MI_SUPPORT_VPDWRITE_CMD
static Error_t NvmeMiVpdWrite(NvmeMiMgr_t *pMiMgr, NvmeMiCtx_t* pMiCtx);
#endif
static Error_t NvmeMiResetCmd(NvmeMiMgr_t *pMiMgr, NvmeMiCtx_t* pMiCtx);
#endif

Error_t NvmeMiSetParamErr(uint8_t portType, void* pRespMsg, uint8_t bitAddr, uint8_t byteAddr);
Error_t NvmeMiSetOpCodeErr(uint8_t portType, void* pRespMsg);
Error_t GetSmbusFreq(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd);
Error_t SetSmbusFreq(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd);
Error_t GetHealthStatusChange(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd);
Error_t SetHealthStatusChange(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd);
Error_t GetMctpTransUnitSize(uint8_t portType, MctpMsgHandler_t* pMctpOps, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd);
Error_t SetMctpTransUnitSize(uint8_t portType, MctpMsgHandler_t* pMctpOps, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd);
Error_t ReadSubSystemInformation(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *pRespDataSize);
Error_t ReadPortInformation(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *pRespDataSize);
Error_t ReadControllerList(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *pRespDataSize);
Error_t ReadControllerInfo(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *pRespDataSize);
Error_t ReadOptionalSupportCmdList(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *pRespDataSize);
#if NVME_MI_SUPPORT_VPDWRITE_CMD
void    VPD_UpdateContent(uint8_t* pData, uint32_t length, uint16_t offset);
#endif

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
NvmeMiMgr_t gMiMgr[cMaxPortType+1] = {0};
DRAM_DATA uint8_t gImplicitPauseState = FALSE;
extern uint8_t gImplicitPauseFlag;
DRAM_DATA uint8_t gSecurityFailFlag = 0x0;

DRAM_DATA MctpMsgInfo_t gMctpXferInfo[cMaxPortType] = {0};

#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1)) || (_CLUSTER_ == _FE_CLUSTER_)
DRAM_DATA uint8_t gSmbMiMsgBuf0[NVME_MI_LOADER_BUF_SIZE] = {0};
DRAM_DATA uint8_t gSmbMiMsgBuf1[NVME_MI_LOADER_BUF_SIZE] = {0};
DRAM_DATA uint8_t gSmbMctpMsgBuf[0x20] = {0};
NvmeMiCmdState_t gCmdState[cMaxPortType*cCommandCnt] = {cIdle};
// DRAM_DATA uint8_t gLastSSTA = 0x00; // For debugging servicing state of MI

#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
DRAM_DATA uint8_t gVdmMiMsgBuf0[NVME_MI_LOADER_BUF_SIZE] = {0};
DRAM_DATA uint8_t gVdmMiMsgBuf1[NVME_MI_LOADER_BUF_SIZE] = {0};
DRAM_DATA uint8_t gVdmMctpMsgBuf[0x20];
#endif

#if (_CLUSTER_ == _FE_CLUSTER_)
static uint8_t gMiRespBuf[NVME_MI_LOADER_BUF_SIZE] = {0};
static uint32_t gFwImageSize = 0;
#if LOADER_MI_SUPPORT_CP_CMD
static uint8_t gMiReplayRespBuf_CS0[NVME_MI_LOADER_BUF_SIZE] = {0};
static uint8_t gMiReplayRespBuf_CS1[NVME_MI_LOADER_BUF_SIZE] = {0};
static uint8_t gMiReplaySendBuf[NVME_MI_LOADER_BUF_SIZE] = {0};
#endif
#endif
NvmeMiXferPortType_t gMiProccesingPort = cMaxPortType;
/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief Receive command and process command.

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]

    @return     Error_t    cEcNoError   : success to handle received message
                           cEcError     : normal error, no received message
                           cEcInvalidCommand: invalid mi command
                           cEcInvalidParameter: Input parameter is valid
**/
//-----------------------------------------------------------------------------
Error_t NvmeMi_RecvMsgHandler(uint16_t portId, NvmeMiMgr_t* pMiMgr)
{
    Error_t error = cEcNoError;
    NvmeMiXferPortType_t portType;
    uint16_t poolOffset = 0;
    uint8_t bufIndex    = 0;
    uint8_t currCmdType = 0;
    uint8_t stateIndex  = 0;
    uint8_t infoIndex   = 0;
    uint8_t poolIndex   = 0;

    gMiCounter++;

    if (NULL == pMiMgr)
    {
        return cEcInvalidParameter;
    }

    portType     = pMiMgr->miMctpOps.xferPortType;
    poolOffset   = (portType)*MCTP_CMD_POOL_CNT;
    bufIndex     = (portType*3)+cCmdSlotCount+NVME_MI_BUF_OFFST_MCTP;

    /// Receive MCTP Packet
    error = Mctp_MsgRecvHandler(&pMiMgr->miMctpOps, &pMiMgr->mctpMsgList);
    if (error == cEcInvalidParameter)
    {
        Debug_Log(cLogNvmeMI, cLogError, ("[MI] PktDrop!\n"));
        #if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
        if (portType == cPcieVdm)
        {
            // Debug_Log(cLogNvmeMI, cLogError, ("Clear VMD recvBuf0\n"));
            gRecvMsgCtx.msg.recvBuf.buf0Size = 0x0;
            MEM_CLR((void *)gRecvMsgCtx.msg.recvBuf.pBuf0, NVME_MI_VAIL_VDM_MAX_UNIT_SIZE);
            MEM_CLR((void *)&gRecvMsgCtx.xferInfo, sizeof(PcieVdmXferInfo_t));
        }
        #endif
    }

    #if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1)) || LOADER_MI_SUPPORT_MCTPCTRL_CMD
    if (MctpCmdList_GetPoolCnt(MCTP_VDM_CMD_POOL_MCTP_CTRL+poolOffset))
    {
        /// Parse MI command message from packet list
        error = Mctp_ReconstructCmdFromLinkList(&pMiMgr->miMctpOps, &pMiMgr->mctpMsgList, (MctpMsgCtx_t *)&gMiRecvBuf[bufIndex], MCTP_VDM_CMD_POOL_MCTP_CTRL+poolOffset);
        if (cEcNoError != error)
        {
            return error;
        }
        if (cEcNoError == error)
        {
            if (gIdleFlag) gIdleFlag = FALSE;
            error = Mctp_ProcessCtrlMsg(&pMiMgr->miMctpOps, (MctpMsgCtx_t *)&gMiRecvBuf[bufIndex]);
            return error;
        }
    }
    #endif

    for (gCurrCmdSlot=0; gCurrCmdSlot<cCmdSlotCount; gCurrCmdSlot++)
    {
        infoIndex = (portType*cMaxPortType)+gCurrCmdSlot;
        if (gNvmeMiInfo[infoIndex].flag.abort)
        {
            NvmeMiReinitCSI(portType, gCurrCmdSlot);
        }
        uint32_t cmdTypeCnt = 2;
        for (currCmdType=0; currCmdType<cmdTypeCnt; currCmdType++)
        {
            // currCmdType:0 : Process Control Primitive
            // currCmdType:1 : Process command message
            stateIndex = (portType*cCommandCnt) + (gCurrCmdSlot*2 + currCmdType);
            /* stateIndex 0~3 is vdm and 4~7 is smb  */

            if (gCmdState[stateIndex].svcStateLast != gCmdState[stateIndex].svcState)
            {
                gCmdState[stateIndex].svcStateLast = gCmdState[stateIndex].svcState;
                Debug_Log(cLogNvmeMI, cLogInfo, ("[MI] gCmdState[%d]: %d\n", stateIndex, gCmdState[stateIndex].svcState));
            }

            if (gPrevSSTA[(portType*cMaxPortType) + gCurrCmdSlot] != gNvmeMiInfo[(portType*cMaxPortType) + gCurrCmdSlot].state.SSTA)
            {
                gPrevSSTA[(portType*cMaxPortType) + gCurrCmdSlot] = gNvmeMiInfo[(portType*cMaxPortType) + gCurrCmdSlot].state.SSTA;
                Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] SSTA[%d]: %02x\n", (portType*cMaxPortType) + gCurrCmdSlot, gPrevSSTA[(portType*cMaxPortType) + gCurrCmdSlot]));
            }

            if (currCmdType && ((gNvmeMiInfo[infoIndex].state.PFLG) || gImplicitPauseFlag))
            {
                if (gImplicitPauseFlag)
                {
                    extern void MI_TraceLogMiSvcMsg(uint8_t cmdType, uint8_t implicitPauseFlag, uint8_t stateIndex, uint8_t svcState);
                    MI_TraceLogMiSvcMsg(currCmdType, gImplicitPauseFlag, stateIndex, gCmdState[stateIndex].svcState);
                    // By MI spec 2.2  The Management Endpoint treats a STOP condition due to
                    // excessive SMBus NACKs as an implicit Pause Control Primitive
                    Debug_Log(cLogNvmeMI, cLogInfo, ("[MI] ImplicitPause!\n"));
                    gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state.PFLG = TRUE;
                    gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot1].state.PFLG = TRUE;
                    gImplicitPauseState = TRUE;
                    gImplicitPauseFlag = FALSE;
                }
                //Suspend service command message
                return error;
            }

            if (gMiProccesingPort != portType && gMiProccesingPort != cMaxPortType)
                continue;

            poolIndex = (portType*MCTP_CMD_POOL_CNT) + (gCurrCmdSlot*cCmdSlotCount) + currCmdType;
            bufIndex = (portType*3) + gCurrCmdSlot;
            switch (gCmdState[stateIndex].svcState)
            {
                case cIdle:
                {
                    if (MctpCmdList_GetPoolCnt(poolIndex))
                    {
                        Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] infoIndex|%d, poolIndex|%d\n", infoIndex, poolIndex));
                        gCmdState[stateIndex].svcState = cProcess;
                        gMiProccesingPort = portType;
                    }
                }
                break;

                case cProcess:
                {
                    gCmdState[stateIndex].cmdTick = HalTimer_ReadGlobalTimerTick();

                    /// Read MI command context
                    error = NvmeMiReadMsg(pMiMgr, &gMiRecvBuf[bufIndex], poolIndex);
                    if (error != cEcNoError)
                    {
                        // Wrong message integrity check, dropped silently
                        Debug_Log(cLogNvmeMI, cLogError, ("[MI] CRC failed, drop packet.\n"));
                        gCmdState[stateIndex].svcState = cIdle;
                        gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state.BMICE = TRUE;
                        gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot1].state.BMICE = TRUE;
                        break;
                    }

                    if (gNvmeMiInfo[infoIndex].flag.isReadyTransmit)
                        gCmdState[stateIndex].svcState = cTransmit;
                    else
                        gCmdState[stateIndex].svcState = cWait;

                    gNvmeMiInfo[infoIndex].flag.moreProcessRequired = FALSE;
                }
                break;

                case cWait:
                {
                    if(!(gNvmeMiInfo[infoIndex].state.PFLG) && !(gNvmeMiInfo[infoIndex].flag.moreProcessRequired))
                    {
                        if (gNvmeMiInfo[infoIndex].flag.isReadyTransmit)
                        {
                            gNvmeMiInfo[infoIndex].flag.moreProcessRequired = FALSE;
                            gCmdState[stateIndex].svcState = cTransmit;
                        }
                        else if (HalTimer_GetElapsedTimeMsec(gCmdState[stateIndex].cmdTick) > NVME_MI_CMDTIMEOUT_MSEC)
                        {
                            Debug_Log(cLogNvmeMI, cLogError, ("[MI] Cmd Timeout! (MPR)\n"));
                            NvmeMiSetMoreProcessRequiredResp(pMiMgr, &gMiRecvBuf[bufIndex]);
                            gNvmeMiInfo[infoIndex].flag.moreProcessRequired = TRUE;
                        }
                    }
                    else
                    {
                        if (gNvmeMiInfo[infoIndex].flag.isReadyTransmit)
                        {
                            gCmdState[stateIndex].svcState = cTransmit;
                        }
                    }
                }
                break;

                case cTransmit:
                {
                    NVMeMiSendResponse(pMiMgr, &gMiRecvBuf[bufIndex], &gMiSendRespBuf[portType], gRespMsgSize[infoIndex]);
                    gCmdState[stateIndex].svcState = cIdle;
                    gMiProccesingPort = cMaxPortType;
                }
                break;

                default:
                    break;
            }
        }
    }
    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief NvmeMi Admin response command message handler,
           it will be called when Admin send ipcc back

    @param[in]  pMsg     NVMe-MI message of ipcc
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeMiAdminRespCmdHandler(MsgMi_t* pMsg)
{
    NvmeMiMsgHdr_t* pReqCmdHdr  = NULL;
    NvmeMiAdminRespMsg_t* pRespCmd = NULL;
    uint16_t adminOpcode;
    uint8_t cmdSlot  = pMsg->miCmdSlot;
    uint8_t portType = pMsg->miPortType;
    uint8_t index    = 0;

    pReqCmdHdr = (NvmeMiMsgHdr_t *)(gMiRecvBuf[(portType*3)+cmdSlot].msg.payload);
    index = (portType*cMaxPortType)+cmdSlot;

    D_PRINTF("[MI] s|%d, p|%d, i|%d, NMIMT|%d\n", cmdSlot, portType, index, pReqCmdHdr->NMP.Byte1.NMIMT);

    pRespCmd = (NvmeMiAdminRespMsg_t *)gMiSendRespBuf[portType].msg.payload;
    pRespCmd->msgHdr.all = pReqCmdHdr->all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;
    pRespCmd->cqedw0 = pMsg->miAdminCQ_DW0;
    pRespCmd->cqedw1 = 0x00;    // By NVMe Spec, Dword 1 is reserved.
    pRespCmd->cqedw3 = pMsg->miAdminCQ_DW3;
    pRespCmd->cmdID  = 0x00;    // By MI Spec, the Command ID field shall be cleared to 0h.

    Debug_Log(cLogNvmeMI, cLogInfo, ("[MI] RespSz|%d, adminSt|0x%X, DW3|0x%X\n", pMsg->miAdminRespSize, pRespCmd->SC, pRespCmd->cqedw3));

    #if (_CLUSTER_ == _EX_CLUSTER_) // Extra Mi
    adminOpcode = smMiAdmin64Byte[index].sqedw0.opcode;

    switch (adminOpcode)
    {
    case FIRMWARE_IMAGE_DOWNLOAD:
        if (pRespCmd->cqedw3 == cEcNoError)
        {
            Debug_Log(cLogNvmeMI, cLogInfo, ("Copy FW, ofst|%d, len|%d\n", gAdminDataOffset, gAdminDataLength));
            MEM_COPY((void*)(HW_DDR_M7OTFDATA_ADDR + gAdminDataOffset), (void*)gMiRecvBuf[(portType * 3) + cmdSlot].msg.payload + sizeof(NvmeMiMsgHdr_t) + sizeof(NvmeMiAdminReqData_t), gAdminDataLength);
        }
        break;
    case GET_LOG_PAGE:
    case IDENTIFY:
    case GET_FEATURE:
        if (pMsg->miAdminRespSize)
        {
            MEM_COPY(gMiSendRespBuf[portType].msg.payload + sizeof(NvmeMiAdminRespMsg_t), (void *)&smMiAdminXferBuf.respData[0] + gAdminDataOffset , gAdminDataLength);
            MEM_CLR((void *)&smMiAdminXferBuf, sizeof(NvmeMiAdminRespData_t));
        }
        break;

    default:
        break;
    }
    #endif

    if (pMsg->miAdminRespSize)
        gRespMsgSize[index] = sizeof(NvmeMiAdminRespMsg_t) + gAdminDataLength + NVME_MI_CRC_LENGTH;
    else
        gRespMsgSize[index] = sizeof(NvmeMiAdminRespMsg_t) + NVME_MI_CRC_LENGTH;
    gAdminDataOffset = 0x00;
    gAdminDataLength = 0x00;

    /// Send response message
    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
}

#if (_CLUSTER_ == _EX_CLUSTER_)
//-----------------------------------------------------------------------------
/**
    @brief NvmeMi SubsysHealthPoll response command message handler,
           it will be called when Admin send ipcc back
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeMiSubsysHealthPollRespCmdHandler(MsgMi_t* pMsg)
{
    NvmeMiMsgHdr_t* pReqCmdHdr  = NULL;
    NvmeMiCmdRespMsg_t* pRespCmd = NULL;
    uint32_t respDataSize = 0;
    uint8_t cmdSlot  = pMsg->miCmdSlot;
    uint8_t portType = pMsg->miPortType;
    uint8_t index    = 0;

    pReqCmdHdr = (NvmeMiMsgHdr_t *)(gMiRecvBuf[(portType*3)+cmdSlot].msg.payload);
    pRespCmd   = (NvmeMiCmdRespMsg_t *)gMiSendRespBuf[portType].msg.payload;
    index      = (portType*cMaxPortType)+cmdSlot;

    Debug_Log(cLogNvmeMI, cLogDebug, ("[MiSHSP RespHandler] %d, %d, %d\n", portType, cmdSlot, index));

    pRespCmd->msgHdr.all = pReqCmdHdr->all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;
    MEM_COPY((void *)&pRespCmd->respData.subsysHDS, &smMiOutBandSHDS, sizeof(NvmeMiSubsysHealthDataStruct_t));
    respDataSize = sizeof(NvmeMiSubsysHealthDataStruct_t);

    if (gMiClearStatus[portType])
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("Clear Composite Controller Status\n"));
        MEM_CLR(&smMiOutBandSHDS.CCS.all, sizeof(uint16_t));
    }

    // MI header + (status & Mi response field) + response data + CRC
    gRespMsgSize[index] = sizeof(NvmeMiMsgHdr_t) + sizeof(uint32_t) + respDataSize + NVME_MI_CRC_LENGTH;
    // Send response message
    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
}

//-----------------------------------------------------------------------------
/**
    @brief NvmeMi ControllerHealthPoll response command message handler,
           it will be called when Admin send ipcc back
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeMiControllerHealthPollRespCmdHandler(MsgMi_t* pMsg)
{
    NvmeMiCmdReqMsg_t* pReqCmd  = NULL;
    NvmeMiCmdRespMsg_t* pRespCmd = NULL;
    uint32_t respDataSize = 0;
    uint16_t ctlId, fid, filterOffst = 0;
    uint32_t numberOfSupportFunction = NUMBER_OF_HW_PCIE_VF + MIN_SUPPORT_FUNCTION;
    uint8_t cmdSlot  = pMsg->miCmdSlot;
    uint8_t portType = pMsg->miPortType;
    uint8_t index = 0;

    pReqCmd = (NvmeMiCmdReqMsg_t *)(gMiRecvBuf[(portType*3)+cmdSlot].msg.payload);
    pRespCmd = (NvmeMiCmdRespMsg_t *)gMiSendRespBuf[portType].msg.payload;
    ctlId = pReqCmd->NMDW0_1.ctrlHSP.DW0.b.SCTLID;
    index = (portType*cMaxPortType)+cmdSlot;

    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;
    pRespCmd->miResponse.ctrlerHSP.RENT = 0;  //Response Entries (RENT)

    Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] CHS req SCTLID:%01x, MAXRENT:%01x, INCF:%01x, INCPF:%01x, INCVF:%01x, ALL:%01x, CSTS:%01x, CTEMP:%01x, PDLU:%01x, SPARE:%01x, CWARN:%01x, CCF:%01x\n",
     pReqCmd->NMDW0_1.ctrlHSP.DW0.b.SCTLID,
     pReqCmd->NMDW0_1.ctrlHSP.DW0.b.MAXRENT,
     pReqCmd->NMDW0_1.ctrlHSP.DW0.b.INCF,
     pReqCmd->NMDW0_1.ctrlHSP.DW0.b.INCPF,
     pReqCmd->NMDW0_1.ctrlHSP.DW0.b.INCVF,
     pReqCmd->NMDW0_1.ctrlHSP.DW0.b.ALL,
     pReqCmd->NMDW0_1.ctrlHSP.DW1.b.CSTS,
     pReqCmd->NMDW0_1.ctrlHSP.DW1.b.CTEMP,
     pReqCmd->NMDW0_1.ctrlHSP.DW1.b.PDLU,
     pReqCmd->NMDW0_1.ctrlHSP.DW1.b.SPARE,
     pReqCmd->NMDW0_1.ctrlHSP.DW1.b.CWARN,
     pReqCmd->NMDW0_1.ctrlHSP.DW1.b.CCF));

    if (!ctlId) ctlId = PF_CNTID;

    for (fid = (ctlId - PF_CNTID); fid < numberOfSupportFunction; fid++)  //ctlId : 0=> port id = 0 ; PF, 1=> port id = 1, PF ; others=> VF
    {
        // Filtering by Controller Type
        #if SUPPORT_SRIOV
        // PCI Functions not supprot when enable SRIOV
        if (fid == 0)
        {
            // Filtering SR-IOV PF
            if (!(pReqCmd->NMDW0_1.ctrlHSP.DW0.b.INCPF || pReqCmd->NMDW0_1.ctrlHSP.DW0.b.INCF)) continue;
        }
        else
        {
            // Filtering SR-IOV VF
            if (!pReqCmd->NMDW0_1.ctrlHSP.DW0.b.INCVF) continue;
        }
        #else
        if (pReqCmd->NMDW0_1.ctrlHSP.DW0.b.INCF)  // Include PCI Functions
        {
            if (fid != 0) continue;
        }
        #endif
        smMiOutBandCHDS[fid].CTLID = fid + PF_CNTID;

        //Filtering by Controller Health Status Changed Flags
        if (!pReqCmd->NMDW0_1.ctrlHSP.DW0.b.ALL)
        {
            if (pReqCmd->NMDW0_1.ctrlHSP.DW1.b.CSTS || pReqCmd->NMDW0_1.ctrlHSP.DW1.b.CTEMP || pReqCmd->NMDW0_1.ctrlHSP.DW1.b.PDLU || pReqCmd->NMDW0_1.ctrlHSP.DW1.b.SPARE || pReqCmd->NMDW0_1.ctrlHSP.DW1.b.CWARN)
            {
                if ((!smMiOutBandCHSCF[fid].b.CSTS) && (!smMiOutBandCHSCF[fid].b.CTEMP) && (!smMiOutBandCHSCF[fid].b.PDLU) && (!smMiOutBandCHSCF[fid].b.SPARE) && (!smMiOutBandCHSCF[fid].b.CWARN))
                    continue;

                // Memory copy controller ID
                MEM_COPY((void *)&pRespCmd->respData.ctrlerHDS[pRespCmd->miResponse.ctrlerHSP.RENT], (void *)&(smMiOutBandCHDS[fid].CTLID), sizeof(uint16_t));
                filterOffst += sizeof(uint16_t);

                if (pReqCmd->NMDW0_1.ctrlHSP.DW1.b.CSTS)
                {
                    if (smMiOutBandCHSCF[fid].b.CSTS)
                    {
                        // Memory copy Controller Status field
                        MEM_COPY((void *)&pRespCmd->respData.ctrlerHDS[pRespCmd->miResponse.ctrlerHSP.RENT] + filterOffst, (void *)&(smMiOutBandCHDS[fid].CSTS), sizeof(uint16_t));
                    }
                }
                filterOffst += sizeof(uint16_t);

                if (pReqCmd->NMDW0_1.ctrlHSP.DW1.b.CTEMP)
                {
                    if (smMiOutBandCHSCF[fid].b.CTEMP)
                    {
                        // Memory copy Composite Temperature field
                        MEM_COPY((void *)&pRespCmd->respData.ctrlerHDS[pRespCmd->miResponse.ctrlerHSP.RENT] + filterOffst, (void *)&(smMiOutBandCHDS[fid].CTEMP), sizeof(uint16_t));
                    }
                }
                filterOffst += sizeof(uint16_t);

                if (pReqCmd->NMDW0_1.ctrlHSP.DW1.b.PDLU)
                {
                    if (smMiOutBandCHSCF[fid].b.PDLU)
                    {
                        // Memory copy Percentage Used field
                        MEM_COPY((void *)&pRespCmd->respData.ctrlerHDS[pRespCmd->miResponse.ctrlerHSP.RENT] + filterOffst, (void *)&(smMiOutBandCHDS[fid].PDLU), sizeof(uint8_t));
                    }
                }
                filterOffst += sizeof(uint8_t);

                if (pReqCmd->NMDW0_1.ctrlHSP.DW1.b.SPARE)
                {
                    if (smMiOutBandCHSCF[fid].b.SPARE)
                    {
                        // Memory copy Available Spare field
                        MEM_COPY((void *)&pRespCmd->respData.ctrlerHDS[pRespCmd->miResponse.ctrlerHSP.RENT] + filterOffst, (void *)&(smMiOutBandCHDS[fid].SPARE), sizeof(uint8_t));
                    }
                }
                filterOffst += sizeof(uint8_t);

                if (pReqCmd->NMDW0_1.ctrlHSP.DW1.b.CWARN)
                {
                    if (smMiOutBandCHSCF[fid].b.CWARN)
                    {
                        // Memory copy Critical Warning field
                        MEM_COPY((void *)&pRespCmd->respData.ctrlerHDS[pRespCmd->miResponse.ctrlerHSP.RENT] + filterOffst, (void *)&(smMiOutBandCHDS[fid].CWARN), sizeof(uint8_t));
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
            MEM_COPY((void *)&pRespCmd->respData.ctrlerHDS[pRespCmd->miResponse.ctrlerHSP.RENT] ,(void *)&(smMiOutBandCHDS[fid]), sizeof(NvmeMiCtrlerHealthDataStruct_t));
        }

        if (pReqCmd->NMDW0_1.ctrlHSP.DW1.b.CCF)
        {
            smMiOutBandCHSCF[fid].all     = 0;
            smMiOutBandCHDS[fid].CSTS.all = 0;
        }

        pRespCmd->miResponse.ctrlerHSP.RENT++;
        respDataSize += sizeof(NvmeMiCtrlerHealthDataStruct_t);

        Debug_Log(cLogNvmeMI, cLogDebug,("[MiCHSP Resp] CHS fid: %d, CSTS:%04x, CHSCF:%04X, CWARN:%02X, RENT:%d\n",
         fid, smMiOutBandCHDS[fid].CSTS.all, smMiOutBandCHSCF[fid].all, smMiOutBandCHDS[fid].CWARN.all, pRespCmd->miResponse.ctrlerHSP.RENT));

        if (pRespCmd->miResponse.ctrlerHSP.RENT > pReqCmd->NMDW0_1.ctrlHSP.DW0.b.MAXRENT)
        {
            Debug_Log(cLogNvmeMI, cLogError, ("MAXRENT=%d\n", pReqCmd->NMDW0_1.ctrlHSP.DW0.b.MAXRENT));
            break;
        }
    }

    // MI header + (status & Mi response field) + response data + CRC
    gRespMsgSize[index] = sizeof(NvmeMiMsgHdr_t) + sizeof(uint32_t) + respDataSize + NVME_MI_CRC_LENGTH;
    // Send response message
    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
}
#endif  // (_CLUSTER_ == _EX_CLUSTER_)

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/*
 * NvmeMi Reinitialize Command Slot
 */
DRAM_CODE static void NvmeMiReinitCSI(uint8_t portType, uint8_t commandSlot)
{
    MctpCmdJob_t* pEntry = NULL;
    uint8_t index = (portType*cMaxPortType) + commandSlot;
    uint8_t cmdPool = (portType*cCommandCnt)+(commandSlot*2+1);
    Debug_Log(cLogNvmeMI, cLogDebug, ("MI Port_%d Slot[%d] Abort !\n", portType, commandSlot));

    gNvmeMiInfo[index].flag.abort = FALSE;
    gNvmeMiInfo[index].flag.isReadyProcess = FALSE;
    gNvmeMiInfo[index].flag.isReadyTransmit = FALSE;
    gNvmeMiInfo[index].state.PFLG = FALSE;
    gNvmeMiInfo[index].state.SSTA = MI_SSTA_IDLE;
    gPrevSSTA[index] = MI_SSTA_IDLE;
    gCmdState[cmdPool].svcState = cIdle;

    switch (cmdPool)
    {
    case 1:
        while(MctpCmdList_GetPoolCnt(MCTP_VDM_CMD_POOL_MiCmd0))
        {
            pEntry = MctpCmd_PopJob(MCTP_VDM_CMD_POOL_MiCmd0);
            MctpCmd_PushJob(MCTP_CMD_POOL_IDLE, pEntry);
        }
        break;
    case 3:
        while(MctpCmdList_GetPoolCnt(MCTP_VDM_CMD_POOL_MiCmd1))
        {
            pEntry = MctpCmd_PopJob(MCTP_VDM_CMD_POOL_MiCmd1);
            MctpCmd_PushJob(MCTP_CMD_POOL_IDLE, pEntry);
        }
        break;
    case 5:
        while(MctpCmdList_GetPoolCnt(MCTP_SMBUS_CMD_POOL_MiCmd0))
        {
            pEntry = MctpCmd_PopJob(MCTP_SMBUS_CMD_POOL_MiCmd0);
            MctpCmd_PushJob(MCTP_CMD_POOL_IDLE, pEntry);
        }
        break;
    case 7:
        while(MctpCmdList_GetPoolCnt(MCTP_SMBUS_CMD_POOL_MiCmd1))
        {
            pEntry = MctpCmd_PopJob(MCTP_SMBUS_CMD_POOL_MiCmd1);
            MctpCmd_PushJob(MCTP_CMD_POOL_IDLE, pEntry);
        }
        break;

    default:
        Debug_Log(cLogNvmeMI, cLogError, ("Invalid cmdPool:%d !\n", cmdPool));
        break;
    }
}

/*
 * NvmeMiReset
 */
DRAM_CODE void NvmeMiReset()
{
    Error_t error = cEcNoError;

    Debug_Log(cLogNvmeMI, cLogInfo, ("MI Reset!\n"));

    for (uint8_t portType=0; portType<cMaxPortType; portType++)
    {
        for (uint8_t cmdSlotIndex=0; cmdSlotIndex<cCmdSlotCount; cmdSlotIndex++)
        {
            NvmeMiReinitCSI(portType, cmdSlotIndex);
            #if (_CLUSTER_ == _EX_CLUSTER_) || LOADER_MI_SUPPORT_CP_CMD
            MEM_CLR(gNvmeMiReplayResp[(portType*cMaxPortType)+cmdSlotIndex].msg.payload, NVME_MI_MSG_MAX_UNIT_SIZE);
            #endif
        }
        MEM_CLR(gMiSendRespBuf[portType].msg.payload, NVME_MI_MSG_MAX_UNIT_SIZE);
        #if (_CLUSTER_ == _EX_CLUSTER_) || LOADER_MI_SUPPORT_CP_CMD
        MEM_CLR(gReplaySendBuf[portType].msg.payload, NVME_MI_MSG_MAX_UNIT_SIZE);
        #endif
        gMiMgr[portType].miMctpOps.xferUnitSize = NVME_MI_MCTP_TRANS_DEFAULT_SIZE;
    }

    extern SmbusI2cInfo_t gSmbusI2cInfo;
    while(gSmbusI2cInfo.bufCnt[SMBUS_I2C_POOL_RECV])
    {
        SmbusI2cBuf_t* pBuf = NULL;
        pBuf   = SmbusI2c_PopHead(SMBUS_I2C_POOL_RECV);
        MEM_CLR(pBuf, sizeof(SmbusI2cBuf_t));
        SmbusI2c_PushTail(SMBUS_I2C_POOL_FREE, pBuf);
    }

    while(gSmbusI2cInfo.bufCnt[SMBUS_I2C_POOL_SEND])
    {
        SmbusI2cBuf_t* pBuf = NULL;
        pBuf   = SmbusI2c_PopHead(SMBUS_I2C_POOL_SEND);
        MEM_CLR(pBuf, sizeof(SmbusI2cBuf_t));
        SmbusI2c_PushTail(SMBUS_I2C_POOL_FREE, pBuf);
    }

    error = HalI2c_ConfigureSpeed(cI2cPort1, cI2cPortSpeed100k);
    if (error != cEcNoError)
    {
        Debug_Log(cLogNvmeMI, cLogError, ("Set SmbFreq fail! error: %d\n", error));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief NvmeMi Control Primitive command message handler.

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]  pMiCtx      received mi message

    @return    Error_t       cEcNoError   : send response success
                             cEcOutOfMemory: not enough space for message send
                             cEcInvalidParameter: Input parameter is valid
**/
//-----------------------------------------------------------------------------
#if (_CLUSTER_ == _EX_CLUSTER_) || LOADER_MI_SUPPORT_CP_CMD
DRAM_CODE static Error_t NvmeMiCtrlPrimCmdHandler(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcNoError;
    NvmeMiCtrlPrimMsg_t* pReqCmd  = NULL;
    NvmeMiCtrlPrimMsg_t* pRespCmd = NULL;
    NvmeMiCtrlPrimOpcode_t cmdCode = cCtrlPrimOpcodeReserved;
    MctpCmdJob_t* pEntry = NULL;
    uint32_t SlotIdx=0;
    uint8_t cmdSlot;
    uint8_t portType = pMiMgr->miMctpOps.xferPortType;
    uint8_t index = 0;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    pReqCmd = (NvmeMiCtrlPrimMsg_t *)(pMiCtx->msg.payload);
    pRespCmd = (NvmeMiCtrlPrimMsg_t *)gMiSendRespBuf[portType].msg.payload;
    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->b.c.Status = cInteralError;
    pRespCmd->b.Tag = pReqCmd->b.Tag;
    cmdSlot  = pReqCmd->msgHdr.NMP.Byte1.CSI;
    cmdCode  = pReqCmd->b.c.CPO;
    index    = (portType*cMaxPortType)+cmdSlot;
    gRespMsgSize[index] = sizeof(NvmeMiCtrlPrimMsg_t) + NVME_MI_CRC_LENGTH;

    Debug_Log(cLogNvmeMI, cLogDebug, ("cmdcode= 0x%02x, SSTA:0x%x, Tag= %x\n", cmdCode, gNvmeMiInfo[index].state.SSTA, pReqCmd->b.Tag));
    // Record TraceLog
    TRACELOG_RECORD_INFO(cTrOobMiControlPriReqMsg, pReqCmd, 8);

    switch (cmdCode)
    {
        case cCtrlPrimPause:
            if (cmdSlot == cCmdSlot1)
            {
                // By Spec 4.2.1.1
                // The CSI bit in a Pause Control Primitive is not used and shall be cleared to 0h.
                // Debug_Log(cLogNvmeMI, cLogError, ("CSI bit shall be 0h\n"));

                // If the CSI bit is set to ‘1’, then the Management Endpoint should transmit an Invalid Parameter Error Response with the PEL field indicating the CSI bit.
                // return 1 to indicate CSI = 1.
                error = NvmeMiSetParamErr(portType, pRespCmd, 0, cCmdSlot1);
                return error;
            }
            else if (pReqCmd->b.d.CPSP != 0)
            {
                error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCtrlPrimMsg_t, b.d.CPSP));
                return error;
            }
            else
            {
                for (SlotIdx=0; SlotIdx < cCmdSlotCount; SlotIdx++)
                {
                    switch (gNvmeMiInfo[(portType*cMaxPortType)+SlotIdx].state.SSTA)
                    {
                    case MI_SSTA_IDLE:
                        // The Pause primitive has no effect, and the Pause Flag is not changed
                        Debug_Log(cLogNvmeMI, cLogDebug, ("CSI_%x Idle state, No effect!\n", SlotIdx));
                        break;
                    case MI_SSTA_RECEIVE:
                    case MI_SSTA_PROCESS:
                    case MI_SSTA_TRANSMIT:
                        gNvmeMiInfo[(portType*cMaxPortType)+SlotIdx].state.PFLG = TRUE;
                        Debug_Log(cLogNvmeMI, cLogInfo, ("CSI%x Pause!\n", SlotIdx));
                        break;
                    default:
                        break;
                    }
                }
                pRespCmd->b.c.Status = cSuccessful;
                pRespCmd->b.d.PauseCPSR.PFSS0 = gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state.PFLG;
                pRespCmd->b.d.PauseCPSR.PFSS1 = gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot1].state.PFLG;
            }
            break;

        case cCtrlPrimResume:
            if (cmdSlot == cCmdSlot1)
            // By Spec 4.2.1.2
            // CSI bit in a Resume Control Primitive shall be cleared to ‘0’.
            {
                error = NvmeMiSetParamErr(portType, pRespCmd, 0, cCmdSlot1);
                return error;
            }
            else if (pReqCmd->b.d.CPSP != 0)
            {
                error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCtrlPrimMsg_t, b.d.CPSP));
                return error;
            }
            else
            {
                if (gImplicitPauseState)
                {
                    gImplicitPauseState = FALSE;
                    Debug_Log(cLogNvmeMI, cLogDebug, ("Implicit Pause State is TRUE, process the corresponding Resume\n"));
                    gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot0].state.PFLG = FALSE;
                    gNvmeMiInfo[(portType*cMaxPortType)+cCmdSlot1].state.PFLG = FALSE;
                }
                else
                {
                    for (SlotIdx=0; SlotIdx < cCmdSlotCount; SlotIdx++)
                    {
                        if (gNvmeMiInfo[(portType*cMaxPortType)+SlotIdx].state.PFLG)
                        {
                            switch (gNvmeMiInfo[(portType*cMaxPortType)+SlotIdx].state.SSTA)
                            {
                            case MI_SSTA_IDLE:
                                //The Resume Control Primitive has no effect.
                                break;
                            case MI_SSTA_RECEIVE:
                            case MI_SSTA_PROCESS:
                            case MI_SSTA_TRANSMIT:
                                gNvmeMiInfo[(portType*cMaxPortType)+SlotIdx].state.PFLG = FALSE;
                                Debug_Log(cLogNvmeMI, cLogInfo, ("CSI_%x Resume!\n", SlotIdx));
                                break;
                            default:
                                break;
                            }
                            gCmdState[(portType*cCommandCnt)+(SlotIdx*2)+1].cmdTick = HalTimer_ReadGlobalTimerTick();
                        }
                    }
                }
                pRespCmd->b.c.Status = cSuccessful;
            }
            break;

        case cCtrlPrimAbort:
            if (pReqCmd->b.d.CPSP != 0)
            {
                error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCtrlPrimMsg_t, b.d.CPSP));
                return error;
            }
            else
            {
                switch (gNvmeMiInfo[index].state.SSTA)
                {
                case MI_SSTA_IDLE:
                    //Abort Control Primitive has no effect.
                    pRespCmd->b.d.AbortCPSR.CPAS = 0x00;
                    break;
                case MI_SSTA_RECEIVE:
                    //Command aborted before processing began.
                    gNvmeMiInfo[index].flag.abort = TRUE;
                    pRespCmd->b.d.AbortCPSR.CPAS = 0x01;
                    break;
                case MI_SSTA_PROCESS:
                    if (gNvmeMiInfo[index].flag.isReadyProcess)
                    {
                        if (gNvmeMiInfo[index].flag.isReadyTransmit)
                        {
                            //Command processing completed.
                            gNvmeMiInfo[index].flag.abort = TRUE;
                            pRespCmd->b.d.AbortCPSR.CPAS = 0x01;
                        }
                        else
                        {
                            //Management Endpoint is not able to abort the command.
                            gNvmeMiInfo[index].flag.abort = TRUE;
                            pRespCmd->b.d.AbortCPSR.CPAS = 0x02;
                        }
                    }
                    else
                    {
                        //Command aborted before processing began.
                        gNvmeMiInfo[index].flag.abort = TRUE;
                        pRespCmd->b.d.AbortCPSR.CPAS = 0x01;
                    }
                    break;
                case MI_SSTA_TRANSMIT:
                    //Command aborted after processing completed or no command to abort.
                    gNvmeMiInfo[index].flag.abort = TRUE;
                    pRespCmd->b.d.AbortCPSR.CPAS = 0x00;
                    break;
                default:
                    break;
                }
                Debug_Log(cLogNvmeMI, cLogDebug, ("[CP Abort]CSI_%d, 0x%02x, 0x%02x\n", index, gNvmeMiInfo[index].flag.abort, pRespCmd->b.d.AbortCPSR.CPAS));
                pRespCmd->b.c.Status = cSuccessful;
            }
            break;

        case cCtrlPrimGetState:
            if (pReqCmd->b.d.state.reserved != 0)
            {
                error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCtrlPrimMsg_t, b.d.state));
                return error;
            }
            else
            {
                // Debug_Log(cLogNvmeMI, cLogDebug, ("CSI_%01x State: 0x%8x\n", cmdSlot, gNvmeMiInfo[index].state.all));
                pRespCmd->b.d.GetStateCPSR.all = gNvmeMiInfo[index].state.all;
                pRespCmd->b.c.Status = cSuccessful;
            }
            if (pReqCmd->b.d.state.CESF)
            {
                // Debug_Log(cLogNvmeMI, cLogDebug, ("CESF bit is TRUE, need to clear the error state\n"));
                gNvmeMiInfo[index].state.all = 0;
                // MEM_CLR(&gNvmeMiInfo[index].state, sizeof(NvmeMiCSIState_t));
            }
            break;

        case cCtrlPrimReplay:
            if (pReqCmd->b.d.replay.reserved != 0)
            {
                error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCtrlPrimMsg_t, b.d.replay));
                return error;
            }
            else
            {
                if (MctpCmdList_GetPoolCnt((portType*MCTP_CMD_POOL_CNT) + MCTP_VDM_CMD_POOL_REPLAY_CSI0 + cmdSlot))
                {
                    pEntry = MctpCmd_PopJob((portType*MCTP_CMD_POOL_CNT) + MCTP_VDM_CMD_POOL_REPLAY_CSI0 + cmdSlot);
                    if (pEntry != NULL)
                    {
                        uint32_t mctpPacketSize = pMiMgr->miMctpOps.xferUnitSize - sizeof(MctpHdr_t);
                        if ((pReqCmd->b.d.replay.RRO * mctpPacketSize) > gNvmeMiReplayResp[index].msg.ploadSize)
                        {
                            error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCtrlPrimMsg_t, b.d.replay));
                            return error;
                        }
                        else
                        {
                            switch (gNvmeMiInfo[index].state.SSTA)
                            {
                            case MI_SSTA_IDLE:
                                gNvmeMiInfo[index].flag.replay = TRUE;
                                pRespCmd->b.d.ReplayCPSR.RR = TRUE;
                                break;
                            case MI_SSTA_RECEIVE:
                                //No effect
                                pRespCmd->b.d.ReplayCPSR.RR = FALSE;
                                break;
                            case MI_SSTA_PROCESS:
                                if (gNvmeMiInfo[index].flag.isReadyTransmit)
                                {
                                    gNvmeMiInfo[index].flag.replay = TRUE;
                                    pRespCmd->b.d.ReplayCPSR.RR = TRUE;
                                }
                                pRespCmd->b.d.ReplayCPSR.RR = FALSE;
                                break;
                            case MI_SSTA_TRANSMIT:
                                gNvmeMiInfo[index].flag.replay = TRUE;
                                pRespCmd->b.d.ReplayCPSR.RR = TRUE;
                                break;

                            default:
                                break;
                            }
                        }
                        gNvmeMiInfo[index].flag.RRO = pReqCmd->b.d.replay.RRO;
                        MctpCmd_PushJob((portType*MCTP_CMD_POOL_CNT) + MCTP_VDM_CMD_POOL_REPLAY_CSI0 + cmdSlot, pEntry);
                    }
                    else
                    {
                        // There is no Response Message available to retransmit.
                        Debug_Log(cLogNvmeMI, cLogError, ("pEntry is Null\n"));
                        pRespCmd->b.d.ReplayCPSR.RR = FALSE;
                    }
                }
                else
                {
                    //There is no Response Message available to retransmit.
                    //RR bit cleared to '0'.
                    // Debug_Log(cLogNvmeMI, cLogInfo, ("There is no Response Message available to retransmit.\n"));
                    pRespCmd->b.d.ReplayCPSR.RR = FALSE;
                }
                pRespCmd->b.c.Status = cSuccessful;
            }
            break;

        default:
            Debug_Log(cLogNvmeMI, cLogDebug, ("NVMeMI: CP Unsupported Cmd !\n"));
            pRespCmd->b.c.Status = cInvalidCmdOpcode;
            pRespCmd->b.Tag = 0x00;
            gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
            gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
            return error;
            break;
    }
    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;

    return error;
}
#endif  // (_CLUSTER_ == _EX_CLUSTER_) || LOADER_MI_SUPPORT_CP_CMD

bool isLengthValueMismatch(NvmeMiAdminReqMsg_t *pReqCmd)
{
    Debug_Log(cLogNvmeMI, cLogDebug, ("CmdFlgs.bit0[0x%01x], DLEN[0x%x]\n", pReqCmd->msgData.sqedw0.cFlgs.lenValue, pReqCmd->msgData.dlen));
    // Command Flags: Bit 0, if set to ‘1’, then the command contains a length value in bytes 32-35.
    // If cleared to ‘0’, then the DLEN field shall be cleared to 0h.
    if (!(pReqCmd->msgData.sqedw0.cFlgs.lenValue))
    {
        if (pReqCmd->msgData.dlen)
        {
            return cEcInvalidParameter;
        }
    }
    return cEcNoError;
}

bool isOffsetValueMismatch(NvmeMiAdminReqMsg_t *pReqCmd)
{
    // Command Flags: Bit 1, if set to ‘1’, then the command contains an offset value in bytes 28-31.
    // If cleared to ‘0’, then the DOFST field shall be cleared to 0h.
    Debug_Log(cLogNvmeMI, cLogDebug, ("CmdFlgs.bit1[0x%01x], DOFST[0x%x]\n", pReqCmd->msgData.sqedw0.cFlgs.ofstValue, pReqCmd->msgData.dofst));
    if (!(pReqCmd->msgData.sqedw0.cFlgs.ofstValue))
    {
        if (pReqCmd->msgData.dofst)
        {
            return cEcInvalidParameter;
        }
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief NvmeMi Admin request command message handler.

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]  pMiCtx      received mi message

    @return     Error_t    cEcNoError:process successful
**/
//-----------------------------------------------------------------------------
#if (_CLUSTER_ == _EX_CLUSTER_) // Extra Mi
DRAM_CODE static Error_t NvmeMiAdminReqCmdHandler(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcError;
    MsgMi_t pMiMsg = {0};
    NvmeMiAdminReqMsg_t* pReqCmd = NULL;
    NvmeMiAdminRespMsg_t* pRespCmd = NULL;
    uint8_t  cmdSlot;
    uint8_t  adminOpcode;
    uint8_t  portType = pMiMgr->miMctpOps.xferPortType;
    uint8_t  index = 0;
    uint8_t  dataTransferBit = 0;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    pReqCmd = (NvmeMiAdminReqMsg_t *)(pMiCtx->msg.payload);
    cmdSlot = pReqCmd->msgHdr.NMP.Byte1.CSI;
    index = (portType*cMaxPortType)+cmdSlot;
    adminOpcode = pReqCmd->msgData.sqedw0.opcode;
    dataTransferBit = adminOpcode & 0x3;

    Debug_Log(cLogNvmeMI, cLogInfo, ("[MI] Admin opCode|0x%02X, dlen|0x%X, dofst|0x%X, cflag|0x%X, DTB|0x%02X\n",
        adminOpcode, pReqCmd->msgData.dlen, pReqCmd->msgData.dofst, pReqCmd->msgData.sqedw0.cFlgs, dataTransferBit));

    // Record TraceLog
    TRACELOG_RECORD_INFO(cTrOobMiAdminCmdReqMsg, pReqCmd, 68);

    pRespCmd = (NvmeMiAdminRespMsg_t *)gMiSendRespBuf[portType].msg.payload;
    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    
    if (!MIAdminCmdsupportedFeatureCapability[adminOpcode].supportMI)
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] Prohibited Admin Command|%x \n", adminOpcode));
        return NvmeMiSetOpCodeErr(portType, pRespCmd);
    }

    // P = Prohibited for Set Features/Optional for Get Features.
    if((adminOpcode == SET_FEATURE) && pReqCmd->msgData.sqedw10.Fea.FID < cNumberOfSupportedFeatureIds && (MIsupportedFeatureCapability[pReqCmd->msgData.sqedw10.Fea.FID].checkInMI))
    {
        // Prohibited Feature ID return invalid parameter
        if ((!MIsupportedFeatureCapability[pReqCmd->msgData.sqedw10.Fea.FID].supportMI))
        {
            Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] Prohibited Feature ID\n"));
            //return NvmeMiSetOpCodeErr(portType, pRespCmd);
            D_PRINTF("[ERR08] NvmeMiSetParamErr called at %s:%d\n", __FILE__, __LINE__);
            return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.sqedw10.Fea));
        }
    }

    // By MI spec Chap 6 Figure 112,
    // dofst and dlen shall be 4-byte aligned
    if (pReqCmd->msgData.dofst % 0x04)
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 1\n"));
        return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dofst));
    }
    if (pReqCmd->msgData.dlen % 0x04)
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 2\n"));
        return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
    }

    if ((NVME_MI_DS_MJR<=1) && (NVME_MI_DS_MNR<=1))
    {
        if (isLengthValueMismatch(pReqCmd))
        {
            Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 3\n"));
            return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
        }
        if (isOffsetValueMismatch(pReqCmd))
        {
            Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 4\n"));
            return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dofst));
        }
    }

    if (pReqCmd->msgData.sqedw0.cFlgs.rsvd)
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 5\n"));
        return NvmeMiSetParamErr(portType, pRespCmd, 2, offsetof(NvmeMiAdminReqMsg_t, msgData.sqedw0.cFlgs));
    }
    if ((pReqCmd->msgData.dlen) > NVME_MI_ADMIN_CMD_MAX_LENGTH) /// Req data shall be less than or equal to 4,096 bytes
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 6\n"));
        return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
    }
    /*
        dataTransferBit + DLEN

        ***
        special case:
        1. Namespace management - Delete.
            - opCode:0x0D, SEL:0x1
        2. Get/Set feature -
            - Except FID: 0x0C, 0x0E, 0x13, 0x16, 0x7D, 0x7E, 0x7F
    */
    if ((((dataTransferBit == 0x0) && (pReqCmd->msgData.dlen != 0x0)) || ((dataTransferBit != 0x0) && (pReqCmd->msgData.dlen == 0x0))) &&
        !(adminOpcode == NAMESPACE_MANAGEMENT && pReqCmd->msgData.sqedw10.NM.SEL == 1) &&
        !((pReqCmd->msgData.dlen == 0x0 && pReqCmd->msgData.dofst == 0x0) && ((adminOpcode == GET_FEATURE) || (adminOpcode == SET_FEATURE)))&&
        (MIsupportedFeatureCapability[pReqCmd->msgData.sqedw10.Fea.FID].getSetFeatSkip) &&
            !(((adminOpcode == GET_FEATURE) || (adminOpcode == SET_FEATURE)) && !(MIsupportedFeatureCapability[pReqCmd->msgData.sqedw10.Fea.FID].checkInMI)))
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 7\n"));
        if (pReqCmd->msgData.dlen == 0x0)
        {
            if (adminOpcode == GET_LOG_PAGE || adminOpcode == IDENTIFY)
            {
                Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 7-1\n"));
                return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
            }
            if (pReqCmd->msgData.dofst != 0)
            {
                Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 7-2\n"));
                return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dofst));
            }
        }
        Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 7-2\n"));
        return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
    }

    /*
        dataTransferBit + DOFST

        ***supportMI
        special case:
        1. Get/Set feature -
            - Except FID: 0x0C, 0x0E, 0x13, 0x16, 0x7D, 0x7E, 0x7F
    */
    if (((dataTransferBit == 0x0) || (dataTransferBit == 0x1)) && (pReqCmd->msgData.dofst != 0x0) &&
        !((pReqCmd->msgData.dofst == 0x0 && pReqCmd->msgData.dlen == 0x0) && (((adminOpcode == GET_FEATURE) || (adminOpcode == SET_FEATURE)) &&
        (MIsupportedFeatureCapability[pReqCmd->msgData.sqedw10.Fea.FID].getSetFeatSkip))) &&
        !(((adminOpcode == GET_FEATURE) || (adminOpcode == SET_FEATURE)) && !(MIsupportedFeatureCapability[pReqCmd->msgData.sqedw10.Fea.FID].checkInMI)))
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 8\n"));
        return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dofst));
    }

    pMiMsg.msgType    = 0x01;
    pMiMsg.miCmdSlot  = cmdSlot;
    pMiMsg.miPortType = portType;
    pMiMsg.bufIndex   = index;
    MEM_CLR((void *)&smMiAdmin64Byte[index], sizeof(NvmeMiAdminReqData_t));

    #if 1
    {
        void MI_MEM_COPY(void* dscAddr, void* srcAddr, uint32_t len, void* dscInitAddr, uint32_t dscInitMaxLen, char* funcName, uint32_t lineNum);
        void MI_MEM_CLR(void* dscAddr, uint32_t len, void* dscInitAddr, uint32_t dscInitMaxLen, char* funcName, uint32_t lineNum);
        MI_MEM_COPY((void *)&smMiAdmin64Byte[index], pMiCtx->msg.payload + sizeof(NvmeMiMsgHdr_t), 64, smMiAdmin64Byte, 4*sizeof(NvmeMiAdminReqData_t), __FILE__, __LINE__);
    }
    #else
        MEM_COPY((void *)&smMiAdmin64Byte[index], pMiCtx->msg.payload + sizeof(NvmeMiMsgHdr_t), 64);
    #endif

    switch (adminOpcode)
    {
        case GET_LOG_PAGE:
        case IDENTIFY:
        case GET_FEATURE:
    #if (NVME_MI_DOWNFW_SUPPORT == TRUE)
        case FIRMWARE_COMMIT:
    #endif
        case VIRTUALIZATION_MANAGEMENT:
        case DEVICE_SELF_TEST:
        case FORMAT_NVM:
        //case SECURITY_RECEIVE:
        case SANITIZE:
        #if (NVME_RECOVERY_ENABLE == ENABLE)
        case RECOVERY:
        #endif
            if ((pReqCmd->msgData.dofst) >= NVME_MI_ADMIN_CMD_MAX_LENGTH)
            {
                Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 9-1\n"));
                return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dofst));
            }
            else if (((pReqCmd->msgData.dofst)+(pReqCmd->msgData.dlen)) > NVME_MI_ADMIN_CMD_MAX_LENGTH)
            {
                Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 9-2\n"));
                return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
            }

            if (pMiCtx->msg.ploadSize != (sizeof(NvmeMiAdminReqMsg_t) + NVME_MI_CRC_LENGTH))
            {
                Debug_Log(cLogNvmeMI, cLogError, ("Mi plsize: %d\n", pMiCtx->msg.ploadSize));
                pRespCmd->status = cInvalidCmdSize;
                gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
                gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
                return cEcError;
            }

            if (adminOpcode == GET_FEATURE)
            {
                if (pReqCmd->msgData.sqedw10.Fea.FID == 0x0E)
                {
                    if (pReqCmd->msgData.dlen == 0)
                    {
                        Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 10-0 (DLEN=0)\n"));
                        return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
                    }
                    if (((pReqCmd->msgData.dofst)+(pReqCmd->msgData.dlen)) > 0x08)
                    {
                        // Data Structure of Timestamp is 8 bytes
                        if (pReqCmd->msgData.dofst >= 0x08)
                        {
                            Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 10-1\n"));
                            return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dofst));
                        }
                        else
                        {
                            Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 10-2\n"));
                            return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
                        }
                    }
                }
                else if (pReqCmd->msgData.sqedw10.Fea.FID == 0x04)
                {
                    if (pReqCmd->msgData.dlen != 0)
                    {
                        Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] admin fail 11-1\n"));
                        return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
                    }
                }
            }

            if (adminOpcode == GET_LOG_PAGE)
            {
                // MI v1.2, The Management Endpoint shall ignore the Retain Asynchronous Event (RAE) bit in the Get Log Page command
                if ((NVME_MI_DS_MJR<=1) && (NVME_MI_DS_MNR>=2))
                {
                    pReqCmd->msgData.sqedw10.LP.RAE = 0;
                }
            }

            gAdminDataOffset = pReqCmd->msgData.dofst;
            gAdminDataLength = pReqCmd->msgData.dlen;

            do
            {
                error = Extra_SendSyncMsg(cExAd_SqSyncCmd, &pMiMsg, sizeof(MsgMi_t));
            } while (error != cEcNoError);
            break;

        case SET_FEATURE:
        // FX1 VDM Limitation:
        // By IOL 10.3/10.4 test result.
        // If MI packet size greater than 4095, FX1 is forced to pop out 4168 bytes for processing from VMD queue
        //case SECURITY_SEND:
        case NAMESPACE_MANAGEMENT:
        case NAMESPACE_ATTACHMENT:
            if (pMiCtx->msg.ploadSize != (sizeof(NvmeMiAdminReqMsg_t) + NVME_MI_CRC_LENGTH + (pReqCmd->msgData.dlen)))
            {
                Debug_Log(cLogNvmeMI, cLogError, ("Mi plsize: %d, dlen: %d\n", pMiCtx->msg.ploadSize, pReqCmd->msgData.dlen));
                return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
            }
            MEM_CLR((void *)&smMiAdminXferBuf, sizeof(NvmeMiAdminRespData_t));
            MEM_COPY((void*)&smMiAdminXferBuf, (void*)pMiCtx->msg.payload + sizeof(NvmeMiMsgHdr_t) + sizeof(NvmeMiAdminReqData_t), pReqCmd->msgData.dlen);

            do
            {
                error = Extra_SendSyncMsg(cExAd_SqSyncCmd, &pMiMsg, sizeof(MsgMi_t));
            } while (error != cEcNoError);
            break;

        #if (NVME_MI_DOWNFW_SUPPORT == TRUE)
        case FIRMWARE_IMAGE_DOWNLOAD:
            if (pMiCtx->msg.ploadSize != (sizeof(NvmeMiAdminReqMsg_t) + NVME_MI_CRC_LENGTH + (pReqCmd->msgData.dlen)))
            {
                Debug_Log(cLogNvmeMI, cLogError, ("Mi plsize: %d, dlen: %d\n", pMiCtx->msg.ploadSize, pReqCmd->msgData.dlen));
                return NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
            }

            gAdminDataOffset = (pReqCmd->msgData.sqedw11)*sizeof(uint32_t);
            gAdminDataLength = pReqCmd->msgData.dlen;

            do
            {
                error = Extra_SendSyncMsg(cExAd_SqSyncCmd, &pMiMsg, sizeof(MsgMi_t));
            } while (error != cEcNoError);
            break;
        #endif
        // In chap 6., If an NVMe Admin Command is issued in a Request Message that is a prohibited command
        // in Figure 116, the Management Endpoint shall return an Invalid Command Opcode Error Response.
        default:
            Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] Unsupported cmd! 0x%X\n", adminOpcode));
            pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
            pRespCmd->status = cInvalidCmdOpcode;
            gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
            gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
            break;
    }

    return error;
}

#else   // Loader Mi
DRAM_CODE static Error_t NvmeMiAdminReqCmdHandler(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcNoError;
    NvmeMiAdminReqMsg_t* pReqCmd = NULL;
    NvmeMiAdminRespMsg_t* pRespCmd = NULL;
    uint8_t  cmdSlot;
    uint8_t  adminOpcode;
    uint32_t fwOffset;
    uint32_t fwTransferLength;
    DfwActFlag_t  fwActFlag;
    uint8_t  portType = pMiMgr->miMctpOps.xferPortType;
    uint8_t  index = 0;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    pReqCmd = (NvmeMiAdminReqMsg_t *)(pMiCtx->msg.payload);
    cmdSlot = pReqCmd->msgHdr.NMP.Byte1.CSI;
    index = (portType*cMaxPortType)+cmdSlot;
    adminOpcode = pReqCmd->msgData.sqedw0.opcode;

    pRespCmd = (NvmeMiAdminRespMsg_t *)gMiSendRespBuf[portType].msg.payload;
    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;

    // By MI spec Chap 6 Figure 112,
    // dofst and dlen shall be 4-byte aligned
    if (pReqCmd->msgData.dofst % 0x04)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dofst));
        return error;
    }
    if (pReqCmd->msgData.dlen % 0x04)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
        return error;
    }
    if (isLengthValueMismatch(pReqCmd))
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
        return error;
    }
    if (isOffsetValueMismatch(pReqCmd))
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dofst));
        return error;
    }
    if (pReqCmd->msgData.sqedw0.cFlgs.rsvd)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 2, offsetof(NvmeMiAdminReqMsg_t, msgData.sqedw0.cFlgs));
        return error;
    }
    if ((pReqCmd->msgData.dlen) > NVME_MI_ADMIN_CMD_MAX_LENGTH) /// Req data shall be less than or equal to 4,096 bytes
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.dlen));
        return error;
    }

    switch (adminOpcode)
    {
        case FIRMWARE_COMMIT:
        {
            BEGIN_MULTI_CS(cSpinLockFwDramMemory)
            fwActFlag.b.slot        = DFW_NVME_SLOT1;
            fwActFlag.b.nandProgram = DISABLE;
            fwActFlag.b.forceUpdate = ENABLE;
            fwActFlag.b.download    = ENABLE;
            fwActFlag.b.bootNewFw   = ENABLE;
            fwActFlag.b.fwSignCheck = ENABLE;
            fwActFlag.b.allUpdate   = ENABLE;

            uint8_t* pBuffer = (uint8_t*) HW_DDR_R8DWFW_ADDR;
            // uint8_t* pBuffer = (uint8_t*) HW_DDR_R8OTFDATA_ADDR;
            // Debug_Log(cLogNvmeMI, cLogDebug, ("Commit FW: %x\n", gFwImageSize));

            error = FirmwareImage_Download(pBuffer, gFwImageSize, &fwActFlag, NULL);
            // error = FirmwareImage_Download_1Bin(pBuffer, gFwImageSize, &fwActFlag, NULL);
            if (error != cEcNoError)
            {
                Debug_Log(cLogFwImage, cLogError, ("[MI] Fail|%X o_O\n", error));
            }

            END_MULTI_CS(cSpinLockFwDramMemory)
            break;
        }
        case FIRMWARE_IMAGE_DOWNLOAD:
            fwOffset = (pReqCmd->msgData.sqedw11)*sizeof(uint32_t);
            fwTransferLength = pReqCmd->msgData.dlen;

            // Debug_Log(cLogNvmeMI, cLogDebug, ("Copy FW: %d, %d\n", fwOffset, fwTransferLength));
            if ((fwTransferLength % 4096) || (fwOffset % 4096) || (fwTransferLength > 4096))
            {
                error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.sqedw0.opcode));
                return error;
            }

            if (fwOffset == 0)
            {
                gFwImageSize = 0;
            }

            gFwImageSize += fwTransferLength;

            MEM_COPY((void*)(HW_DDR_R8DWFW_ADDR + fwOffset), (void*)pMiCtx->msg.payload + sizeof(NvmeMiMsgHdr_t) + sizeof(NvmeMiAdminReqData_t), fwTransferLength);
            break;

        default:
            // Debug_Log(cLogNvmeMI, cLogDebug, ("Unsupported cmd! %x\n", adminOpcode));
            error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiAdminReqMsg_t, msgData.sqedw0.opcode));
            return error;
    }

    pRespCmd->status = cSuccessful;
    pRespCmd->cqedw0 = 0x00;
    pRespCmd->cqedw1 = 0x00;
    pRespCmd->cqedw3 = 0x00;
    pRespCmd->cmdID  = 0x00;    // By MI Spec, the Command ID field shall be cleared to 0h.
    gRespMsgSize[index] = sizeof(NvmeMiAdminRespMsg_t) + NVME_MI_CRC_LENGTH;
    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;

    return error;
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief NvmeMi PCIE command message handler.

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]  pMiCtx      received mi message

    @return     Error_t    cEcNoError:process successful
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t NvmeMiPcieCmdHandler(NvmeMiMgr_t* pMiMgr, void* pMiCtx)
{
    Error_t error = cEcNoError;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Process NvmeMi command

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]  pMiCtx     received nvmemi message

    @return     Error_t    cEcNoError   : success to handle received message
                           cEcError     : normal error, no received message
                           cEcInvalidCommand: invalid mi command
                           cEcInvalidParameter: Input parameter is valid
**/
//-----------------------------------------------------------------------------
#if (_CLUSTER_ == _EX_CLUSTER_) || LOADER_MI_SUPPORT_MI_CMD
DRAM_CODE static Error_t NvmeMiCmdHandler(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcNoError;
    NvmeMiCmdReqMsg_t* pReqMsg = NULL;
    NvmeMiParamErrRespMsg_t* pErrRespCmd = NULL;
    uint8_t CmdSlot;
    uint8_t portType = pMiMgr->miMctpOps.xferPortType;
    uint8_t index = 0;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    pReqMsg = (NvmeMiCmdReqMsg_t *)(pMiCtx->msg.payload);
    pErrRespCmd = (NvmeMiParamErrRespMsg_t *)gMiSendRespBuf[portType].msg.payload;
    pErrRespCmd->msgHdr.all = pReqMsg->msgHdr.all;
    pErrRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    CmdSlot = pReqMsg->msgHdr.NMP.Byte1.CSI;
    index = (portType*cMaxPortType)+CmdSlot;

    // Record TraceLog
    TRACELOG_RECORD_INFO(cTrOobMiCmdReqMsg, pReqMsg, 16);

    switch(pReqMsg->opCode)
    {
        case cGetMiDataStruct:
            if (pMiCtx->msg.ploadSize != (sizeof(NvmeMiCmdReqMsg_t) + NVME_MI_CRC_LENGTH))
            {
                pErrRespCmd->status = cInvalidCmdSize;
                gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
                gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
                break;
            }
            error = NvmeMiReadDataStructure(pMiMgr, pMiCtx);
            break;

        case cNvmeSubsystemHealthStsPoll:
            if (pMiCtx->msg.ploadSize != (sizeof(NvmeMiCmdReqMsg_t) + NVME_MI_CRC_LENGTH))
            {
                pErrRespCmd->status = cInvalidCmdSize;
                gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
                gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
                break;
            }
            error = NvmeMiSubsysHealthPoll(pMiMgr, pMiCtx);
            break;

        case cControllerHealthStsPoll:
            if (pMiCtx->msg.ploadSize != (sizeof(NvmeMiCmdReqMsg_t) + NVME_MI_CRC_LENGTH))
            {
                pErrRespCmd->status = cInvalidCmdSize;
                gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
                gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
                break;
            }
            error = NvmeMiControlHealthPoll(pMiMgr, pMiCtx);
            break;

        case cConfigurationSet:
            if (pMiCtx->msg.ploadSize != (sizeof(NvmeMiCmdReqMsg_t) + NVME_MI_CRC_LENGTH))
            {
                pErrRespCmd->status = cInvalidCmdSize;
                gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
                gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
                break;
            }
            error = NvmeMiConfigSet(pMiMgr, pMiCtx);
            break;

        case cConfigurationGet:
            if (pMiCtx->msg.ploadSize != (sizeof(NvmeMiCmdReqMsg_t) + NVME_MI_CRC_LENGTH))
            {
                pErrRespCmd->status = cInvalidCmdSize;
                gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
                gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
                break;
            }
            error = NvmeMiConfigGet(pMiMgr, pMiCtx);
            break;

        case cVpdRead:
            if (pMiCtx->msg.ploadSize != (sizeof(NvmeMiCmdReqMsg_t) + NVME_MI_CRC_LENGTH))
            {
                pErrRespCmd->status = cInvalidCmdSize;
                gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
                gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
                break;
            }
            error = NvmeMiVpdRead(pMiMgr, pMiCtx);
            break;

        #if NVME_MI_SUPPORT_VPDWRITE_CMD
        case cVpdWrite:
            error = NvmeMiVpdWrite(pMiMgr, pMiCtx);
            break;
        #endif

        case cSubsysReset:
            if (pMiCtx->msg.ploadSize != (sizeof(NvmeMiCmdReqMsg_t) + NVME_MI_CRC_LENGTH))
            {
                pErrRespCmd->status = cInvalidCmdSize;
                gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
                gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
                break;
            }
            error = NvmeMiResetCmd(pMiMgr, pMiCtx);
            break;

        default:
            // Debug_Log(cLogNvmeMI, cLogDebug, ("Invalid OP code!\n"));
            pErrRespCmd->status = cInvalidCmdOpcode;
            gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
            gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
            break;
    }

    return error;
}
#endif

//-----------------------------------------------------------------------------
/**
    @brief Process NvmeMi received command

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]  pMiCtx     NvmeMi received message

    @return     Error_t    cEcNoError   : Configure successful
                           cEcError     : Configure time out
                           cEcOutOfRange: Parameters out of range
                           cEcInvalidParameter: Input parameter is valid
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t NvmeMiProcessCmd(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcNoError;
    NvmeMiCtrlPrimMsg_t *pReqMsg = NULL;
    NvmeMiParamErrRespMsg_t *pRespMsg = NULL;
    uint8_t CmdSlot;
    bool bTimeout = FALSE;
    uint8_t portType = pMiMgr->miMctpOps.xferPortType;
    uint8_t index = 0;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    /// Init xfer information
    MEM_CLR((void *)&gMiSendRespBuf[portType].msgInfo, sizeof(MctpMsgInfo_t));
    MEM_COPY((void *)&gMiSendRespBuf[portType].msgInfo, (void *)&pMiCtx->msgInfo, sizeof(MctpMsgInfo_t));

    pReqMsg = (NvmeMiCtrlPrimMsg_t *)(pMiCtx->msg.payload);
    pRespMsg = (NvmeMiParamErrRespMsg_t *)gMiSendRespBuf[portType].msg.payload;
    pRespMsg->msgHdr.all = pReqMsg->msgHdr.all;
    pRespMsg->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    CmdSlot = pReqMsg->msgHdr.NMP.Byte1.CSI;
    index = (portType*cMaxPortType)+CmdSlot;

    gNvmeMiInfo[index].flag.isReadyProcess = FALSE;

    #if 0
    //#if NVME_MI_PRINT_RECVHANDLER_RAWDATA
    D_PRINTF("Mi Raw data:\n");
    for (uint32_t i=0;i<pMiCtx->msg.ploadSize;i++)
    {
        D_PRINTF("%02X ", *((uint8_t*)pMiCtx->msg.payload + i));
        if (i%8 == 7)
        {
            D_PRINTF("\n");
        }
    }
    D_PRINTF("\n");
    #endif

    Debug_Log(cLogNvmeMI, cLogInfo, ("[MI] MsgSize|%d, MsgHdr|0x%8x, CSI|0x%1x, MsgType|0x%2x, OPcode|0x%2x\n",
    pMiCtx->msg.ploadSize, pReqMsg->msgHdr.all, CmdSlot, pReqMsg->msgHdr.NMP.Byte1.NMIMT, pReqMsg->b.c.CPO));

    if (gNvmeMiInfo[index].state.PFLG == TRUE)
    {
        #if (_CLUSTER_ == _EX_CLUSTER_) || LOADER_MI_SUPPORT_CP_CMD
        if (pReqMsg->msgHdr.NMP.Byte1.NMIMT != cControlPrimitive)
        {
            // Drop
            Debug_Log(cLogNvmeMI, cLogError, ("CSI Pause!\n"));
            return error;
        }
        #else
        Debug_Log(cLogNvmeMI, cLogError, ("CSI Pause!\n"));
        return error;
        #endif
    }

    //Check request message
    if (!(pReqMsg->msgHdr.NMP.Byte0.IC))
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("IC error: 0x%x\n", pReqMsg->msgHdr.NMP.Byte0.IC));
        gNvmeMiInfo[index].state.BMICE = TRUE;
        error = NvmeMiSetParamErr(portType, pRespMsg, 7, offsetof(NvmeMiMsgHdr_t, NMP.Byte0.all));
        return error;
    }
    else if (CmdSlot >= cCmdSlotCount)
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("CSI error: 0x%x\n", CmdSlot));
        error = NvmeMiSetParamErr(portType, pRespMsg, 0, offsetof(NvmeMiMsgHdr_t, NMP.Byte1.all));
        return error;
    }
    else if (pReqMsg->msgHdr.NMP.Byte1.ROR != cMiRequestCmd)
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("ROR error: 0x%x\n", pReqMsg->msgHdr.NMP.Byte1.ROR));
        error = NvmeMiSetParamErr(portType, pRespMsg, 7, offsetof(NvmeMiMsgHdr_t, NMP.Byte1.all));
        return error;
    }
    else if (pReqMsg->msgHdr.NMP.Byte2.MEB)
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("MEB error: 0x%x\n", pReqMsg->msgHdr.NMP.Byte2.MEB));
        error = NvmeMiSetParamErr(portType, pRespMsg, 0, offsetof(NvmeMiMsgHdr_t, NMP.Byte2.all));
        return error;
    }
    else if (pReqMsg->msgHdr.NMP.Byte2.Reserved)
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("Byte2 Reserved bit error: 0x%x\n", pReqMsg->msgHdr.NMP.Byte2.Reserved));
        error = NvmeMiSetParamErr(portType, pRespMsg, 1, offsetof(NvmeMiMsgHdr_t, NMP.Byte2.all));
        return error;
    }
    else if (pReqMsg->msgHdr.NMP.Byte3.all)
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("Byte3 Reserved bit error: 0x%x\n", pReqMsg->msgHdr.NMP.Byte3));
        error = NvmeMiSetParamErr(portType, pRespMsg, 0, offsetof(NvmeMiMsgHdr_t, NMP.Byte3));
        return error;
    }
    else if (gNvmeMiInfo[index].state.PFLG == TRUE)
    {
        #if (_CLUSTER_ == _EX_CLUSTER_) || LOADER_MI_SUPPORT_CP_CMD
        if (pReqMsg->msgHdr.NMP.Byte1.NMIMT == cControlPrimitive)
        {
            if (pMiCtx->msg.ploadSize != (sizeof(NvmeMiCtrlPrimMsg_t) + NVME_MI_CRC_LENGTH))
            {
                pRespMsg->status = cInvalidCmdSize;
                gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
                gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
            }
            else
            {
                // Control Primitive Command
                error = NvmeMiCtrlPrimCmdHandler(pMiMgr, pMiCtx);
            }
        }
        else
        {
            // Drop
            Debug_Log(cLogNvmeMI, cLogError, ("Drop Cmd Message While Pause!\n"));
            return error;
        }
        #else
        Debug_Log(cLogNvmeMI, cLogError, ("Loader MI do not supprt CP cmd!\n"));
        return error;
        #endif
    }
    else
    {
        switch (pReqMsg->msgHdr.NMP.Byte1.NMIMT)
        {
            // Check size of command before process each command
            #if (_CLUSTER_ == _EX_CLUSTER_) || LOADER_MI_SUPPORT_CP_CMD
            case cControlPrimitive:
                if (pMiCtx->msg.ploadSize != (sizeof(NvmeMiCtrlPrimMsg_t) + NVME_MI_CRC_LENGTH))
                {
                    pRespMsg->status = cInvalidCmdSize;
                    gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
                    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
                    break;
                }
                else
                {
                    error = NvmeMiCtrlPrimCmdHandler(pMiMgr, pMiCtx);
                }
                break;
            #endif

            #if (_CLUSTER_ == _EX_CLUSTER_) || LOADER_MI_SUPPORT_MI_CMD
            case cNvmeMiCmd:
                error = NvmeMiCmdHandler(pMiMgr, pMiCtx);
                break;
            #endif

            case cNvmeAdmCmd:
                #if 0
                //#if ((SMBUS_MCTP_TEST == FALSE) && (_CLUSTER_ == _EX_CLUSTER_))
                if ((rNvmeController.controller[0].CSTS.b.RDY) || (smSrsVucInfo.operationMode == ADMIN_MODE))
                {
                    error = NvmeMiAdminReqCmdHandler(pMiMgr, pMiCtx);
                }
                else
                {
                    NvmeMiSetMoreProcessRequiredResp(pMiMgr, pMiCtx);
                    Debug_Log(cLogNvmeMI, cLogError, ("[MI] CSTS.RDY != 1\n"));
                    Mrvl_WaitUntil((rNvmeController.controller[0].CSTS.b.RDY == TRUE), 5000*1000, &bTimeout);
                    if (bTimeout)
                    {
                        Debug_Log(cLogNvmeMI, cLogError,("[MI] CSTS.RDY != 1 timeout!\n"));
                        NvmeMiReset();
                        return cEcError;
                    }

                    error = NvmeMiAdminReqCmdHandler(pMiMgr, pMiCtx);
                }
                #else
                error = NvmeMiAdminReqCmdHandler(pMiMgr, pMiCtx);
                #endif
                break;

            default:
            {
                NvmeMiAdminReqMsg_t* pReqCmd = (NvmeMiAdminReqMsg_t *)(pMiCtx->msg.payload);
                NvmeMiAdminRespMsg_t* pRespCmd = (NvmeMiAdminRespMsg_t *)gMiSendRespBuf[portType].msg.payload;

                Debug_Log(cLogNvmeMI, cLogInfo, ("[MI] Unsupported cmd type! 0x%X\n", pReqMsg->msgHdr.NMP.Byte1.NMIMT));
                pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
                pRespCmd->status = cInvalidCmdOpcode;
                gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
                gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
            }
                break;
        }
    }
    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Read NVMeMi message and check message valid

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]  pMiCtx     NvmeMi received message

    @return     Error_t    cEcNoError   : Success to read message
                           cEcInvalidCommand: Fail read message
                           cEcInvalidParameter: Input parameter is valid
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t NvmeMiReadMsg(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx, uint16_t cmdPoolIndex)
{
    Error_t error = cEcError;
    NvmeMiMsgHdr_t *pReqMsg = (NvmeMiMsgHdr_t *)(pMiCtx->msg.payload);
    uint8_t cmdSlot;
    uint8_t portType = pMiMgr->miMctpOps.xferPortType;
    uint8_t index;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    /// Parse MI command message from packet list
    error = Mctp_ReconstructCmdFromLinkList(&pMiMgr->miMctpOps, &pMiMgr->mctpMsgList, (MctpMsgCtx_t *)pMiCtx, cmdPoolIndex);
    if (cEcNoError != error)
    {
        return error;
    }

    // Get cmd slot, use to switch SSTA
    cmdSlot  = pReqMsg->NMP.Byte1.CSI;
    index    = (portType*cMaxPortType)+cmdSlot;

    if (pMiCtx->msg.ploadSize > NVME_MI_MSG_MAX_UNIT_SIZE)
    {
        Debug_Log(cLogNvmeMI, cLogError, ("Exceed Mi MaxMsgSize!\n"));
        gNvmeMiInfo[index].state.SSTA = MI_SSTA_IDLE;
        return cEcInvalidCommand;
    }

    /// MI message CRC check
    bool isValidMsg = NvmeMiChkMsgValid(pMiCtx->msg.payload, pMiCtx->msg.ploadSize);
    if (!isValidMsg)
    {
        if (pReqMsg->NMP.Byte1.NMIMT)
        {
            gNvmeMiInfo[index].state.SSTA = MI_SSTA_IDLE;
        }
        return cEcInvalidCommand;
    }

    if (pReqMsg->NMP.Byte1.NMIMT)
    {
        gNvmeMiInfo[index].state.SSTA = MI_SSTA_PROCESS;
    }

    /// MI command handle
    error = NvmeMiProcessCmd(pMiMgr, pMiCtx);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check NVMeMi message valid

    @param[in]  pMiCtxMsg    received NVMe Mi message
    @param[in]  msgSize      message length

    @return     bool         TRUE:valid message
                             FALSE:invalid message
**/
//-----------------------------------------------------------------------------
DRAM_CODE static bool NvmeMiChkMsgValid(void* pMiCtxMsg, uint32_t msgSize)
{
    uint32_t crcCalCode = 0x0;
    uint32_t crcChkCode = 0x0;
    uint8_t  errTraceLogBuf[12] = {NULL};

    crcCalCode= CalcCrc32(pMiCtxMsg, msgSize - NVME_MI_MESSAGE_CRC_LENGTH);
    crcChkCode = *(uint32_t *)(pMiCtxMsg + msgSize - NVME_MI_MESSAGE_CRC_LENGTH);
    if (crcCalCode != crcChkCode)
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("[MI] CRC failed, crcChkCode|0x%x, crcCalCode|0x%x, msgSize|%d\n", crcChkCode, crcCalCode, msgSize));
        #if (_CLUSTER_ == _EX_CLUSTER_)
        // Record Error TraceLog
        errTraceLogBuf[1] = TRUE;
        MEM_COPY((void *)&(errTraceLogBuf[4]), (void *)&crcChkCode, sizeof(uint32_t));
        MEM_COPY((void *)&(errTraceLogBuf[8]), (void *)&msgSize, sizeof(uint32_t));
        TRACELOG_RECORD_ERROR(cTrMiCrcError, &errTraceLogBuf, 12);
        #endif
        return FALSE;
    }

    return TRUE;
}

//-----------------------------------------------------------------------------
/**
    @brief send NVMe-MI response message

    @param[in]  pMiMgr             NVMe-MI message manager
    @param[in]  pMiRecvCtx         Response Data Size
    @param[in]  pRespCmd           Response command
    @param[in]  respMsgSize        received message

    @return   Error_t              cEcInvalidParameter: Input parameter is valid
                                   cEcNoError         : Write successful
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t NVMeMiSendResponse(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiRecvCtx, NvmeMiCtx_t* pRespCmd, uint32_t respMsgSize)
{
    Error_t error = cEcNoError;
    NvmeMiCtrlPrimMsg_t* pRespMsg;
    uint32_t crcCode = 0x0;
    MctpCmdJob_t* pEntry = NULL;
    NvmeMiCtx_t ReplayMsg;
    uint8_t  cmdSlot;
    uint8_t  NMIMT;
    uint32_t mctpPacketSize = 0x0;
    uint32_t replayOffset = 0x0;
    uint8_t  portType = pMiMgr->miMctpOps.xferPortType;
    uint8_t  index = 0;
    MctpMsgInfo_t *pMsgInfo = (MctpMsgInfo_t *)(pMiMgr->miMctpOps.xferInfo);

    if (NULL == pMiMgr || NULL == pMiRecvCtx)
    {
        ASSERT(0);
        return cEcInvalidParameter;
    }

    pRespMsg = (NvmeMiCtrlPrimMsg_t*)pRespCmd->msg.payload;
    cmdSlot  = pRespMsg->msgHdr.NMP.Byte1.CSI;
    index    = (portType*cMaxPortType)+cmdSlot;
    NMIMT    = pRespMsg->msgHdr.NMP.Byte1.NMIMT;
    gNvmeMiInfo[index].flag.isReadyTransmit = FALSE;

    if (NMIMT)
    {
        gNvmeMiInfo[index].state.SSTA = MI_SSTA_TRANSMIT;
    }

    #if (_CLUSTER_ == _EX_CLUSTER_)
    // Record TraceLog
    switch (NMIMT)
    {
        case cControlPrimitive:
            TRACELOG_RECORD_INFO(cTrOobMiControlPriResMsg, pRespMsg, 8);
            break;
        case cNvmeMiCmd:
            TRACELOG_RECORD_INFO(cTrOobMiCmdResMsg, pRespMsg, 8);
            break;
        case cNvmeAdmCmd:
            TRACELOG_RECORD_INFO(cTrOobMiAdminCmdResMsg, pRespMsg, 20);
            break;
        default:
            break;
    }
    #endif

    pRespCmd->msg.ploadSize = respMsgSize;
    crcCode = CalcCrc32(pRespCmd->msg.payload, respMsgSize - sizeof(uint32_t));
    *(uint32_t *)(pRespCmd->msg.payload + respMsgSize - sizeof(uint32_t)) = crcCode;

    Debug_Log(cLogNvmeMI, cLogInfo, ("Resp Hdr|0x%X, respMsgSize|%d, NMIMT|%d, Status|0x%X, Slot|%d\n",
    pRespMsg->msgHdr.all, respMsgSize, NMIMT, pRespMsg->b.c.Status, cmdSlot));

    if (portType == cPcieVdm)
    {
        pMsgInfo->pcieVdm.portId    = pRespCmd->msgInfo.pcieVdm.portId;
        pMsgInfo->pcieVdm.targetPId = pRespCmd->msgInfo.pcieVdm.targetPId;
    }
    else if (portType == cSmbus)
    {
        pMsgInfo->smbus.srcSlAddr = pRespCmd->msgInfo.smbus.srcSlAddr;
        pMsgInfo->smbus.dstSlAddr = pRespCmd->msgInfo.smbus.dstSlAddr;
    }

    #if NVME_MI_PRINT_RECVHANDLER_RAWDATA
    D_PRINTF("Mi Response Raw data:\n");
    for (uint32_t i=0;i<pRespCmd->.msg.ploadSize;i++)
    {
        D_PRINTF("0X%02x ", *((uint8_t*)pRespCmd->msg.payload + i));
        if (i%8 == 7)
        {
            D_PRINTF("\n");
        }
    }
    D_PRINTF("\n");
    #endif

    /// Send message
    error = Mctp_SendMsg(&pMiMgr->miMctpOps, (MctpMsgCtx_t *)pRespCmd, cCP_Mi_Cmd);
    if (error != cEcNoError)
    {
        return error;
    }

    Debug_Log(cLogNvmeMI, cLogInfo, ("[MI] NVMeMiSendResponse\n"));

    #if (_CLUSTER_ == _EX_CLUSTER_) || LOADER_MI_SUPPORT_CP_CMD
    //Replay previous Response Message
    if (gNvmeMiInfo[index].flag.replay)
    {
        pEntry = MctpCmd_PopJob(MCTP_VDM_CMD_POOL_REPLAY_CSI0 + portType*MCTP_CMD_POOL_CNT + cmdSlot);
        MEM_CLR(gReplaySendBuf[portType].msg.payload, NVME_MI_MSG_MAX_UNIT_SIZE);
        MEM_CLR((void *)&gReplaySendBuf[portType].msgInfo, sizeof(MctpMsgInfo_t));
        MEM_COPY((void *)&(gReplaySendBuf[portType].msgInfo), (void *)&gNvmeMiReplayResp[index].msgInfo, sizeof(MctpMsgInfo_t));
        if (gNvmeMiInfo[index].flag.RRO)
        {
            mctpPacketSize = pMiMgr->miMctpOps.xferUnitSize - sizeof(MctpHdr_t);
            replayOffset = gNvmeMiInfo[index].flag.RRO*mctpPacketSize;

            gReplaySendBuf[portType].msg.ploadSize = gNvmeMiReplayResp[index].msg.ploadSize - replayOffset + sizeof(NvmeMiMsgHdr_t);
            // Copy header to buffer+0
            MEM_COPY(gReplaySendBuf[portType].msg.payload, gNvmeMiReplayResp[index].msg.payload, sizeof(NvmeMiMsgHdr_t));
            // Copy shift data to buffer+4
            MEM_COPY(gReplaySendBuf[portType].msg.payload+sizeof(NvmeMiMsgHdr_t), gNvmeMiReplayResp[index].msg.payload+replayOffset, gReplaySendBuf[portType].msg.ploadSize - sizeof(NvmeMiMsgHdr_t));
        }
        else
        {
            gReplaySendBuf[portType].msg.ploadSize = gNvmeMiReplayResp[index].msg.ploadSize;
            MEM_COPY(gReplaySendBuf[portType].msg.payload, gNvmeMiReplayResp[index].msg.payload, gReplaySendBuf[portType].msg.ploadSize);
        }

        Debug_Log(cLogNvmeMI, cLogDebug, ("Send replay message, Msg size: %d, replayOfst: %d\n", gReplaySendBuf[portType].msg.ploadSize, replayOffset));

        error = Mctp_SendMsg(&pMiMgr->miMctpOps, (MctpMsgCtx_t *)&gReplaySendBuf[portType], cCP_Mi_Cmd);
        if (error != cEcNoError)
        {
            return error;
        }
        gNvmeMiInfo[index].flag.replay = FALSE;
        gNvmeMiInfo[index].flag.RRO = 0;

        // By MI spec 4.2.1.5,
        // After successful completion of the Replay primitive, neither Command Slot is paused.
        gNvmeMiInfo[(portType*cMaxPortType)+cmdSlot].state.PFLG = FALSE;
        gNvmeMiInfo[(portType*cMaxPortType)+cmdSlot].state.PFLG = FALSE;

        MctpCmd_PushJob(MCTP_VDM_CMD_POOL_REPLAY_CSI0 + portType*MCTP_CMD_POOL_CNT + cmdSlot, pEntry);
    }

    if (NMIMT != cControlPrimitive && !(gNvmeMiInfo[index].flag.isMPRResp))
    {
        //Discard the previous response message and store latest response message
        while (MctpCmdList_GetPoolCnt(MCTP_VDM_CMD_POOL_REPLAY_CSI0 + portType*MCTP_CMD_POOL_CNT + cmdSlot))
        {
            pEntry = MctpCmd_PopJob(MCTP_VDM_CMD_POOL_REPLAY_CSI0 + portType*MCTP_CMD_POOL_CNT + cmdSlot);
            MctpCmd_PushJob(MCTP_CMD_POOL_IDLE, pEntry);
        }

        pEntry = MctpCmd_PopJob(MCTP_CMD_POOL_IDLE);
        MctpCmd_PushJob(MCTP_VDM_CMD_POOL_REPLAY_CSI0 + portType*MCTP_CMD_POOL_CNT + cmdSlot, pEntry);

        gNvmeMiReplayResp[index].msg.ploadSize = pRespCmd->msg.ploadSize;
        MEM_CLR((void *)&gNvmeMiReplayResp[index].msgInfo, sizeof(MctpMsgInfo_t));
        #if (_CLUSTER_ == _EX_CLUSTER_)
        MEM_CLR(gNvmeMiReplayResp[index].msg.payload, NVME_MI_MSG_MAX_UNIT_SIZE);
        #else
        MEM_CLR(gNvmeMiReplayResp[index].msg.payload, NVME_MI_LOADER_BUF_SIZE);
        #endif
        MEM_COPY((void *)&(gNvmeMiReplayResp[index].msgInfo), (void *)&pRespCmd->msgInfo, sizeof(MctpMsgInfo_t));
        MEM_COPY(gNvmeMiReplayResp[index].msg.payload, pRespCmd->msg.payload, pRespCmd->msg.ploadSize);

        //Command servicing transitions from Transmit to the Idle state
        gNvmeMiInfo[index].state.SSTA = MI_SSTA_IDLE;
    }
    #else
    gNvmeMiInfo[index].state.SSTA = MI_SSTA_IDLE;
    #endif

    //Clear NvmeMi Response Buffer
    MEM_CLR(gMiSendRespBuf[portType].msg.payload, NVME_MI_MSG_MAX_UNIT_SIZE);

    gNvmeMiInfo[index].flag.isMPRResp = FALSE;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Process NVMeMi ConfigureGet command

    @param[in]  pMiMgr             NVMe-MI message manager
    @param[in]  pMiCtx     received NVMeMi message

    @return     Error_t    cEcNoError   : success to handle received message
                           cEcError     : normal error, no received message
                           cEcInvalidCommand: invalid mi command
                           cEcInvalidParameter: invalid parameter
**/
//-----------------------------------------------------------------------------
#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1)) || ((_CLUSTER_ == _FE_CLUSTER_) && LOADER_MI_SUPPORT_MI_CMD)
DRAM_CODE static Error_t NvmeMiConfigSet(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcNoError;
    NvmeMiCmdReqMsg_t* pReqCmd  = NULL;
    NvmeMiCmdRespMsg_t* pRespCmd = NULL;
    NvmeMiCfgIdentifier_t  cfgIdentifier = cNvmeMiCfgIdReserved;
    uint8_t portType = pMiMgr->miMctpOps.xferPortType;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    pReqCmd = (NvmeMiCmdReqMsg_t *)(pMiCtx->msg.payload);
    pRespCmd = (NvmeMiCmdRespMsg_t *)gMiSendRespBuf[portType].msg.payload;

    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    cfgIdentifier = (NvmeMiCfgIdentifier_t)(pReqCmd->NMDW0_1.cfgSet.smbusFreq.cfgID);

    Debug_Log(cLogNvmeMI, cLogDebug, ("cfgId= 0x%x\n", cfgIdentifier));

    switch(cfgIdentifier)
    {
        case cSmbusFreq:
            SetSmbusFreq(portType, pRespCmd, pReqCmd);
            break;

        case cHealthStatChange:
            SetHealthStatusChange(portType, pRespCmd, pReqCmd);
            break;

        case cMctpTransUnitSize:
            SetMctpTransUnitSize(portType, &pMiMgr->miMctpOps, pRespCmd, pReqCmd);
            break;

        default:
            error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgSet.smbusFreq.cfgID));
            return error;
            break;
    }
    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Process NVMeMi ConfigureSet command

    @param[in]  pMiMgr             NVMe-MI message manager
    @param[in]  pMiCtx     received NVMeMi message

    @return     Error_t    cEcNoError   : success to handle received message
                           cEcError     : normal error, no received message
                           cEcInvalidCommand: invalid mi command
                           cEcInvalidParameter: invalid parameter
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t NvmeMiConfigGet(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcNoError;
    NvmeMiCmdReqMsg_t* pReqCmd  = NULL;
    NvmeMiCmdRespMsg_t* pRespCmd = NULL;
    NvmeMiCfgIdentifier_t  cfgIdentifier = cNvmeMiCfgIdReserved;
    uint8_t portType = pMiMgr->miMctpOps.xferPortType;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    pReqCmd = (NvmeMiCmdReqMsg_t *)(pMiCtx->msg.payload);
    pRespCmd = (NvmeMiCmdRespMsg_t *)gMiSendRespBuf[portType].msg.payload;

    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    cfgIdentifier = (NvmeMiCfgIdentifier_t)(pReqCmd->NMDW0_1.cfgGet.DW0.b.cfgID);

    Debug_Log(cLogNvmeMI, cLogDebug, ("cfgId= 0x%x\n", cfgIdentifier));

    switch(cfgIdentifier)
    {
        case cSmbusFreq:
            GetSmbusFreq(portType, pRespCmd, pReqCmd);
            break;

        case cHealthStatChange:
            GetHealthStatusChange(portType, pRespCmd, pReqCmd);
            break;

        case cMctpTransUnitSize:
            GetMctpTransUnitSize(portType, &pMiMgr->miMctpOps, pRespCmd, pReqCmd);
            break;

        default:
            error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgGet.DW0.b.cfgID));
            return error;
            break;
    }
    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Process MI command-Read Data Structure

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]  pMiCtx     request message

    @return     Error_t    cEcNoError   : Get Data Structure info successful
                           cEcError     : Fail to get Data structure info
                           cEcInvalidCommand: Invalid Command
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t NvmeMiReadDataStructure(NvmeMiMgr_t *pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcNoError;
    uint32_t respDataSize = 0x0;
    NvmeMiCmdReqMsg_t* pReqCmd  = NULL;
    NvmeMiCmdRespMsg_t* pRespCmd = NULL;
    NvmeMiDataStructureType_t dataType = cNvmeSubSysInfo;
    uint8_t portType = pMiMgr->miMctpOps.xferPortType;
    uint8_t cmdSlot = 0;
    uint8_t index = 0;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    portType = pMiMgr->miMctpOps.xferPortType;
    pReqCmd = (NvmeMiCmdReqMsg_t *)(pMiCtx->msg.payload);
    dataType = (NvmeMiDataStructureType_t)(pReqCmd->NMDW0_1.readDS.DW0.b.dtype);
    pRespCmd = (NvmeMiCmdRespMsg_t *)gMiSendRespBuf[portType].msg.payload;
    cmdSlot = pReqCmd->msgHdr.NMP.Byte1.CSI;
    index = (portType*cMaxPortType)+cmdSlot;

    Debug_Log(cLogNvmeMI, cLogDebug, ("[ReadDs] dataType= 0x%x\n", dataType));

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
            error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW0.b.dtype));
            return error;
            break;
    }

    /// Send response message
    gRespMsgSize[index] = sizeof(NvmeMiMsgHdr_t) + sizeof(uint32_t) + respDataSize + NVME_MI_CRC_LENGTH;
    //MI header + (status&MI response) + response data + CRC

    if (NULL != pRespCmd)
    {
        gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Process MI command-Subsystem Health Status Poll

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]  pMiCtx     request message

    @return     Error_t    cEcNoError   : Get Data Structure info successful
                           cEcError     : Fail to get Data structure info
                           cEcInvalidCommand: Invalid Command
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t NvmeMiSubsysHealthPoll(NvmeMiMgr_t *pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcNoError;
    NvmeMiCmdReqMsg_t* pReqCmd  = NULL;
    NvmeMiCmdRespMsg_t* pRespCmd = NULL;
    MsgMi_t pMiMsg = {0};
    uint8_t portType = pMiMgr->miMctpOps.xferPortType;
    uint8_t cmdSlot = 0;
    uint8_t index = 0;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    Debug_Log(cLogNvmeMI, cLogDebug, ("[ReadSubsysHealth] CS bit= %x\n", pReqCmd->NMDW0_1.subHSP.DW1.b.CS));

    pReqCmd = (NvmeMiCmdReqMsg_t *)(pMiCtx->msg.payload);
    pRespCmd = (NvmeMiCmdRespMsg_t *)gMiSendRespBuf[portType].msg.payload;
    gMiClearStatus[portType] = pReqCmd->NMDW0_1.subHSP.DW1.b.CS;
    cmdSlot = pReqCmd->msgHdr.NMP.Byte1.CSI;
    index = (portType*cMaxPortType)+cmdSlot;

    if (pReqCmd->NMDW0_1.subHSP.DW0)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.subHSP.DW0));
        return error;
    }
    else if (pReqCmd->NMDW0_1.subHSP.DW1.b.rsvd0)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.subHSP.DW1.byte12_15));
        return error;
    }
    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;

    pMiMsg.miCmdSlot = pReqCmd->msgHdr.NMP.Byte1.CSI;
    pMiMsg.msgType = 0x03; // Update Mi OutBand subsystem health status
    pMiMsg.miPortType = portType;
    do
    {
        error = Extra_SendSyncMsg(cExAd_SqSyncCmd, &pMiMsg, sizeof(MsgMi_t));
    } while (error != cEcNoError);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Process MI command-Controller Health Status Poll

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]  pMiCtx     request message

    @return     Error_t    cEcNoError   : Get Data Structure info successful
                           cEcError     : Fail to get Data structure info
                           cEcInvalidCommand: Invalid Command
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t NvmeMiControlHealthPoll(NvmeMiMgr_t *pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcNoError;
    NvmeMiCmdReqMsg_t* pReqCmd  = NULL;
    NvmeMiCmdRespMsg_t* pRespCmd = NULL;
    uint8_t clearFlags;
    uint32_t ctrlerIdIndex;
    uint32_t ctrlHSCfilter;
    uint32_t ctrlHSCflag;
    uint8_t index = 0;
    MsgMi_t pMiMsg = {0};
    uint8_t portType = pMiMgr->miMctpOps.xferPortType;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    pReqCmd = (NvmeMiCmdReqMsg_t *)(pMiCtx->msg.payload);
    pRespCmd = (NvmeMiCmdRespMsg_t *)gMiSendRespBuf[portType].msg.payload;
    clearFlags = pReqCmd->NMDW0_1.ctrlHSP.DW1.b.CCF;
    ctrlerIdIndex = pReqCmd->NMDW0_1.ctrlHSP.DW0.b.SCTLID;

    Debug_Log(cLogNvmeMI, cLogDebug, ("[ReadCtrlerHealth] clearFlags= 0x%01x, SCTLID = 0x%04x, ALL= 0x%01x, MAXRENT= 0x%02x\n",
     clearFlags, ctrlerIdIndex, pReqCmd->NMDW0_1.ctrlHSP.DW0.b.ALL, pReqCmd->NMDW0_1.ctrlHSP.DW0.b.MAXRENT));

    if (pReqCmd->NMDW0_1.ctrlHSP.DW0.b.MAXRENT >= 0xFF)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.ctrlHSP.DW0.b.MAXRENT));
        return error;
    }
    else if (ctrlerIdIndex >= 0xFFFF)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.ctrlHSP.DW0.b.SCTLID));
        return error;
    }
    else if (pReqCmd->NMDW0_1.ctrlHSP.DW0.b.MAXRENT + ctrlerIdIndex >= 0xFFFF)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.ctrlHSP.DW0.b.SCTLID));
        return error;
    }
    else if (pReqCmd->NMDW0_1.ctrlHSP.DW0.b.rsvd27_30)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 4, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.ctrlHSP.DW0.b.MAXRENT)+1);
        return error;
    }
    else if (pReqCmd->NMDW0_1.ctrlHSP.DW1.b.rsvd5_30)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 5, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.ctrlHSP.DW1.byte12_15));
        return error;
    }

    pMiMsg.miCmdSlot = pReqCmd->msgHdr.NMP.Byte1.CSI;
    pMiMsg.msgType = 0x04; // Update Mi OutBand controller health status
    pMiMsg.miPortType = portType;
    do
    {
        error = Extra_SendSyncMsg(cExAd_SqSyncCmd, &pMiMsg, sizeof(MsgMi_t));
    } while (error != cEcNoError);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Process MI command-VPD Read

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]  pMiCtx     request message

    @return     Error_t    cEcNoError   : Get Data Structure info successful
                           cEcError     : Fail to get Data structure info
                           cEcInvalidCommand: Invalid Command
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t NvmeMiVpdRead(NvmeMiMgr_t *pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcNoError;
    uint32_t respDataSize = 0x0;
    NvmeMiCmdReqMsg_t* pReqCmd  = NULL;
    NvmeMiCmdRespMsg_t* pRespCmd = NULL;
    uint16_t dataOffset;
    uint16_t dataLength;
    void* pRespDataBufAddr;
    uint8_t cmdSlot  = 0;
    uint8_t portType = pMiMgr->miMctpOps.xferPortType;
    uint8_t index    = 0;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    pReqCmd = (NvmeMiCmdReqMsg_t *)(pMiCtx->msg.payload);
    pRespCmd = (NvmeMiCmdRespMsg_t *)gMiSendRespBuf[portType].msg.payload;
    dataOffset = pReqCmd->NMDW0_1.vpdRW.DW0.b.DOFST;
    dataLength = pReqCmd->NMDW0_1.vpdRW.DW1.b.DLEN;
    cmdSlot    = pReqCmd->msgHdr.NMP.Byte1.CSI;
    index      = (portType*cMaxPortType)+cmdSlot;

    Debug_Log(cLogNvmeMI, cLogDebug, ("[VpdRead] dataOffset= %d, dataLength= %d\n", dataOffset, dataLength));

    if (pReqCmd->NMDW0_1.vpdRW.DW0.b.rsvd16_31)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW0.b.rsvd16_31));
        return error;
    }
    else if (pReqCmd->NMDW0_1.vpdRW.DW1.b.rsvd16_31)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW1.b.rsvd16_31));
        return error;
    }
    else if (dataOffset > NVME_MI_VPD_SIZE)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW0.b.DOFST));
        return error;
    }
    else if ((dataOffset+dataLength) > NVME_MI_VPD_SIZE)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW1.b.DLEN));
        return error;
    }

    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;
    pRespDataBufAddr = gMiSendRespBuf[portType].msg.payload+sizeof(NvmeMiMsgHdr_t)+sizeof(uint32_t);

    VPD_OneTimeInit();

    MEM_COPY(pRespDataBufAddr, SYSINFO->d.MiscData.d.vpdInfo.vpdData, dataLength);

    respDataSize = dataLength;
    /// Send response message
    gRespMsgSize[index] = sizeof(NvmeMiMsgHdr_t) + sizeof(uint32_t) + respDataSize + NVME_MI_CRC_LENGTH;
    //MI header + (status&MI response) + response data + CRC

    if (NULL != pRespCmd)
    {
        gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
    }
    return error;
}

#if NVME_MI_SUPPORT_VPDWRITE_CMD
//-----------------------------------------------------------------------------
/**
    @brief Process MI command-VPD Write

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]  pMiCtx     request message

    @return     Error_t    cEcNoError   : Set VPD data Structure successful
                           cEcError     : Fail to set VPD data Structure
                           cEcInvalidCommand: Invalid Command
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t NvmeMiVpdWrite(NvmeMiMgr_t *pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcNoError;
    NvmeMiCmdReqMsg_t* pReqCmd  = NULL;
    NvmeMiCmdRespMsg_t* pRespCmd = NULL;
    uint16_t dataOffset;
    uint16_t dataLength;
    uint8_t* pWriteData;
    uint8_t portType = pMiMgr->miMctpOps.xferPortType;
    uint8_t cmdSlot  = 0;
    uint8_t index    = 0;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    pReqCmd = (NvmeMiCmdReqMsg_t *)(pMiCtx->msg.payload);
    pRespCmd = (NvmeMiCmdRespMsg_t *)gMiSendRespBuf[portType].msg.payload;
    dataOffset = pReqCmd->NMDW0_1.vpdRW.DW0.b.DOFST;
    dataLength = pReqCmd->NMDW0_1.vpdRW.DW1.b.DLEN;
    pWriteData = pMiCtx->msg.payload + sizeof(NvmeMiCmdReqMsg_t);
    cmdSlot    = pReqCmd->msgHdr.NMP.Byte1.CSI;
    index      = (portType*cMaxPortType)+cmdSlot;

    // Debug_Log(cLogNvmeMI, cLogDebug, ("dataOffset= %d, dataLength= %d\n", dataOffset, dataLength));

    if (pMiCtx->msg.ploadSize != (sizeof(NvmeMiCmdReqMsg_t) + dataLength + NVME_MI_CRC_LENGTH))
    {
        pRespCmd->status = cInvalidCmdSize;
        gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
        gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
        return cEcFileWriteSizeMisMatch;
    }

    if (pReqCmd->NMDW0_1.vpdRW.DW0.b.rsvd16_31)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW0.b.rsvd16_31));
        return error;
    }
    else if (pReqCmd->NMDW0_1.vpdRW.DW1.b.rsvd16_31)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW1.b.rsvd16_31));
        return error;
    }
    else if (dataOffset >= NVME_MI_VPD_SIZE)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW0.b.DOFST));
        return error;
    }
    else if ((dataOffset+dataLength) > NVME_MI_VPD_SIZE)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.vpdRW.DW1.b.DLEN));
        return error;
    }

    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;

    VPD_OneTimeInit();

    if (dataLength)
    {
        VPD_UpdateContent(pWriteData, dataLength, dataOffset);
        SYSINFO->d.MiscData.d.vpdInfo.vpdWriteTime++;
    }

    /// Send response message
    gRespMsgSize[index] = sizeof(NvmeMiMsgHdr_t) + sizeof(uint32_t) + NVME_MI_CRC_LENGTH;
    //MI header + (status&MI response) + response data + CRC

    if (NULL != pRespCmd)
    {
        gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
    }
    return error;
}
#endif

//-----------------------------------------------------------------------------
/**
    @brief Process MI command-Reset

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]  pMiCtx     request message

    @return     Error_t    cEcNoError   : Get Data Structure info successful
                           cEcError     : Fail to get Data structure info
                           cEcInvalidCommand: Invalid Command
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t NvmeMiResetCmd(NvmeMiMgr_t *pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcNoError;
    uint32_t respDataSize = 0x0;
    NvmeMiCmdReqMsg_t* pReqCmd = NULL;
    NvmeMiCmdRespMsg_t* pRespCmd = NULL;
    MsgMi_t pMiMsg = {0};
    uint8_t CmdSlot;
    uint8_t portType = pMiMgr->miMctpOps.xferPortType;

    if (NULL == pMiMgr || NULL == pMiCtx)
    {
        return cEcInvalidParameter;
    }

    pReqCmd = (NvmeMiCmdReqMsg_t *)(pMiCtx->msg.payload);
    pRespCmd = (NvmeMiCmdRespMsg_t *)gMiSendRespBuf[portType].msg.payload;
    CmdSlot = pReqCmd->msgHdr.NMP.Byte1.CSI;
    if (pReqCmd->NMDW0_1.reset.DW0.b.rsvd0_23)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.reset.DW0.byte8_11));
        return error;
    }
    else if (pReqCmd->NMDW0_1.reset.DW0.b.resetType != 0x00) // Only support Reset NVM Subsystem(0h)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.reset.DW0.b.resetType));
        return error;
    }
    else if (pReqCmd->NMDW0_1.reset.DW1)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.reset.DW1));
        return error;
    }

    //Send a IPCC to Admin to call subsystem reset function
    pMiMsg.msgType = 0x02; // 0x02: reset
    pMiMsg.miPortType = portType;
    do
    {
        error = Extra_SendSyncMsg(cExAd_SqSyncCmd, &pMiMsg, sizeof(MsgMi_t));
    } while (error != cEcNoError);

    NvmeMiReset();

    return error;
}
#endif // Echo with line 2113 - NvmeMiConfigSet()
#endif // Echo with line 219


#if (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN) || (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
#if NVME_MI_SUPPORT_VPDWRITE_CMD
DRAM_CODE void VPD_UpdateContent(uint8_t* pData, uint32_t length, uint16_t offset)
{
    uint16_t chkSumOffset = 0x00;
    NvmeMiVPD_t* pVPD = (NvmeMiVPD_t*)SYSINFO->d.MiscData.d.vpdInfo.vpdData;

    MEM_COPY(&SYSINFO->d.MiscData.d.vpdInfo.vpdData[offset], (void *)pData, length);

    chkSumOffset = offsetof(NvmeMiVPD_t, CommonHeader);
    pVPD->CommonHeader.CHCHK           = MiCheckSumCalculator(chkSumOffset, chkSumOffset+sizeof(pVPD->CommonHeader)-1);  // -1 means not including checksum byte

    chkSumOffset = offsetof(NvmeMiVPD_t, ProductInfo);
    pVPD->ProductInfo.PICHK            = MiCheckSumCalculator(chkSumOffset, chkSumOffset+sizeof(pVPD->ProductInfo)-1);

    chkSumOffset = offsetof(NvmeMiVPD_t, MultiRecord);
    pVPD->MultiRecord.RecordChecksum   = MiCheckSumCalculator(chkSumOffset+5, chkSumOffset+sizeof(pVPD->MultiRecord)-1);
    pVPD->MultiRecord.HeaderChecksum   = MiCheckSumCalculator(chkSumOffset, chkSumOffset+4);

    chkSumOffset = offsetof(NvmeMiVPD_t, PCIePortMulti);
    pVPD->PCIePortMulti.RecordChecksum = MiCheckSumCalculator(chkSumOffset+5, chkSumOffset+sizeof(pVPD->PCIePortMulti)-1);
    pVPD->PCIePortMulti.HeaderChecksum = MiCheckSumCalculator(chkSumOffset, chkSumOffset+4);

    chkSumOffset = offsetof(NvmeMiVPD_t, TopologyMulti);
    pVPD->TopologyMulti.RecordChecksum = MiCheckSumCalculator(chkSumOffset+5, chkSumOffset+sizeof(pVPD->TopologyMulti)-1);
    pVPD->TopologyMulti.HeaderChecksum = MiCheckSumCalculator(chkSumOffset, chkSumOffset+4);

    SmbusI2c_SetVPDBuf(SYSINFO->d.MiscData.d.vpdInfo.vpdData);
}
#endif
#endif

DRAM_CODE Error_t NvmeMiSetOpCodeErr(uint8_t portType, void* pRespMsg)
{
    NvmeMiParamErrRespMsg_t* pRespCmd = (NvmeMiParamErrRespMsg_t*)pRespMsg;
    Error_t error = cEcNoError;
    uint32_t index = 0;
    uint32_t cmdSlot = 0;


    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cInvalidCmdOpcode;
    cmdSlot    = pRespCmd->msgHdr.NMP.Byte1.CSI;
    index      = (portType*cMaxPortType)+cmdSlot;
    #if (_CORE_ == 1) || (_CLUSTER_ == _FE_CLUSTER_)

    gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;
    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
    #endif
    return error;
}
/*
 * NvmeMiSetParamErr
 */
DRAM_CODE Error_t NvmeMiSetParamErr(uint8_t portType, void* pRespMsg, uint8_t bitAddr, uint8_t byteAddr)
{
    Error_t error = cEcNoError;
    NvmeMiParamErrRespMsg_t* pRespCmd = (NvmeMiParamErrRespMsg_t*)pRespMsg;
    NvmeMiMsgHdr_t* pReqCmd = NULL;
    uint8_t cmdSlot  = 0;
    uint8_t index    = 0;

    Debug_Log(cLogNvmeMI, cLogInfo, ("Mi ParamErr! bitAddr: %d, byteAddr: %d\n", bitAddr, byteAddr));

    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cInvalidParameter;
    pRespCmd->bitAddr = bitAddr;
    pRespCmd->byteAddr = byteAddr;
    cmdSlot    = pRespCmd->msgHdr.NMP.Byte1.CSI;
    index      = (portType*cMaxPortType)+cmdSlot;

    #if (_CORE_ == 1) || (_CLUSTER_ == _FE_CLUSTER_)
    gRespMsgSize[index] = sizeof(NvmeMiParamErrRespMsg_t) + NVME_MI_CRC_LENGTH;

    if (pRespCmd->msgHdr.NMP.Byte1.NMIMT)
    {
        gNvmeMiInfo[index].state.SSTA = MI_SSTA_TRANSMIT;
    }
    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
    #endif

    return error;
}

#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1)) || (_CLUSTER_ == _FE_CLUSTER_)
/*
 * NvmeMiSetMoreProcessRequiredResp
 */
DRAM_CODE static Error_t NvmeMiSetMoreProcessRequiredResp(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx)
{
    Error_t error = cEcNoError;
    NvmeMiMoreProcessRequiredRespMsg_t* pRespCmd = NULL;
    uint32_t sendMsgSize = sizeof(NvmeMiMoreProcessRequiredRespMsg_t) + NVME_MI_CRC_LENGTH;  ///< add CRC length
    uint8_t portType = pMiMgr->miMctpOps.xferPortType;
    uint8_t cmdSlot  = 0;
    uint8_t index    = 0;

    pRespCmd = (NvmeMiMoreProcessRequiredRespMsg_t *)pMiCtx->msg.payload;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status       = cMoreProcessRequierd;
    pRespCmd->reserved     = 0x0;
    pRespCmd->MPRT         = 0xFFFF;
    cmdSlot = pRespCmd->msgHdr.NMP.Byte1.CSI;
    index   = (portType*cMaxPortType)+cmdSlot;

    gNvmeMiInfo[index].state.SSTA = MI_SSTA_PROCESS; //MI_SSTA_TRANSMIT;
    gNvmeMiInfo[index].flag.isMPRResp = TRUE;
    gNvmeMiInfo[index].flag.moreProcessRequired = TRUE;

    error = NVMeMiSendResponse(pMiMgr, pMiCtx, pMiCtx, sendMsgSize);
    return error;
}
#endif

#if ((_CLUSTER_ == _EX_CLUSTER_) && ((_CORE_ == 0) || (_CORE_ == 1))) || ((_CLUSTER_ == _FE_CLUSTER_) && LOADER_MI_SUPPORT_MI_CMD)
//-----------------------------------------------------------------------------
/**
    @brief ConfigGet - smbus/i2c frequency

    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return   Error_t              cEcInvalidParameter: Input parameter is valid
                                   cEcNoError         : Write successful
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t GetSmbusFreq(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;
    I2cPortSpeed_t smbusFreq;
    uint8_t cmdSlot  = pRespCmd->msgHdr.NMP.Byte1.CSI;
    uint8_t index   = (portType*cMaxPortType)+cmdSlot;

    if (NULL == pRespCmd || NULL == pReqCmd)
    {
        return cEcInvalidParameter;
    }

    error = HalI2c_GetPortSpeed(cI2cPort1, &smbusFreq);
    if (error != cEcNoError)
    {
        return error;
    }

    Debug_Log(cLogNvmeMI, cLogDebug, ("[GetSmbFreq] PortID: %d, smbusFreq= %x\n", pReqCmd->NMDW0_1.cfgGet.DW0.b.portID, smbusFreq));

    if (pReqCmd->NMDW0_1.cfgGet.DW0.b.rsvd8_23)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgGet.DW0.b.rsvd8_23));
        return error;
    }
    else if ((pReqCmd->NMDW0_1.cfgGet.DW0.b.portID) > cSmbus)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgGet.DW0.b.portID));
        return error;
    }
    else if (pReqCmd->NMDW0_1.cfgGet.DW1)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgGet.DW1));
        return error;
    }

    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;
    if (pReqCmd->NMDW0_1.cfgGet.DW0.b.portID == cPcieVdm)
    {
        pRespCmd->miResponse.byte5_7[0] = 0x00; // SMBus is not supported
    }
    else if (pReqCmd->NMDW0_1.cfgGet.DW0.b.portID == cSmbus)
    {
        pRespCmd->miResponse.byte5_7[0] = smbusFreq;
    }

    #if (_CORE_ == 1) || (_CLUSTER_ == _FE_CLUSTER_)
    gRespMsgSize[index] = sizeof(NvmeMiMsgHdr_t) + sizeof(uint32_t) + NVME_MI_CRC_LENGTH;
    //MI header + (status&MI response) + CRC
    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
    #endif

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief ConfigSet - smbus/i2c frequency

    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return   Error_t              cEcInvalidParameter: Input parameter is valid
                                   cEcNoError         : Write successful
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t SetSmbusFreq(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;
    I2cPortSpeed_t setFreq;
    uint8_t cmdSlot  = pRespCmd->msgHdr.NMP.Byte1.CSI;
    uint8_t index   = (portType*cMaxPortType)+cmdSlot;

    if (NULL == pRespCmd || NULL == pReqCmd)
    {
        return cEcInvalidParameter;
    }
    setFreq = pReqCmd->NMDW0_1.cfgSet.smbusFreq.setFreq;;

    Debug_Log(cLogNvmeMI, cLogDebug, ("[SetSmbFreq] setFreq: %x, PortID: %x\n", setFreq, pReqCmd->NMDW0_1.cfgSet.smbusFreq.portID));

    if (pReqCmd->NMDW0_1.cfgSet.smbusFreq.rsvd12_23)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 4, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgSet.smbusFreq.cfgID)+1);
        return error;
    }
    else if (pReqCmd->NMDW0_1.cfgSet.smbusFreq.portID != cSmbus)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgSet.smbusFreq.portID));
        return error;
    }

    else if ((setFreq == 0x0) || (setFreq > cI2cPortSpeed1000k)) //Value 0h and 4h~Fh is reserved
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgSet.smbusFreq.cfgID)+1);
        return error;
    }
    else if (pReqCmd->NMDW0_1.cfgSet.smbusFreq.reserved)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgSet.smbusFreq.reserved));
        return error;
    }

    error = HalI2c_ConfigureSpeed(cI2cPort1, setFreq);
    if (error != cEcNoError)
    {
        Debug_Log(cLogNvmeMI, cLogError, ("Set SmbFreq fail! error: %d\n", error));
        return error;
    }

    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;

    #if (_CORE_ == 1) || (_CLUSTER_ == _FE_CLUSTER_)
    gRespMsgSize[index] = sizeof(NvmeMiMsgHdr_t) + sizeof(uint32_t) + NVME_MI_CRC_LENGTH;
    //MI header + (status&MI response) + CRC
    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
    #endif

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief ConfigGet - health status change

    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return   Error_t              cEcInvalidParameter: Input parameter is valid
                                   cEcNoError         : Write successful
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t GetHealthStatusChange(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;
    uint8_t cmdSlot  = pRespCmd->msgHdr.NMP.Byte1.CSI;
    uint8_t index   = (portType*cMaxPortType)+cmdSlot;

    if (NULL == pRespCmd || NULL == pReqCmd)
    {
        return cEcInvalidParameter;
    }

    Debug_Log(cLogNvmeMI, cLogDebug, ("[GetHealth]\n"));

    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;
    //The NVMe Management Response field is reserved and there is no Response Data.

    #if (_CORE_ == 1) || (_CLUSTER_ == _FE_CLUSTER_)
    gRespMsgSize[index] = sizeof(NvmeMiMsgHdr_t) + sizeof(uint32_t) + NVME_MI_CRC_LENGTH;
    //MI header + (status&MI response) + CRC
    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
    #endif

    return error;
}


//-----------------------------------------------------------------------------
/**
    @brief ConfigSet - health status change

    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return   Error_t              cEcInvalidParameter: Input parameter is valid
                                   cEcNoError         : Write successful
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t SetHealthStatusChange(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;
    uint8_t cmdSlot  = pRespCmd->msgHdr.NMP.Byte1.CSI;
    uint8_t index   = (portType*cMaxPortType)+cmdSlot;

    if (NULL == pRespCmd || NULL == pReqCmd)
    {
        return cEcInvalidParameter;
    }

    Debug_Log(cLogNvmeMI, cLogDebug, ("[SetHealth] DW1: %x\n", pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.byte12_15));

    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.rsvd8_31[0])
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgSet.changeHealth.rsvd8_31[0]));
        return error;
    }
    else if (pReqCmd->NMDW0_1.cfgSet.changeHealth.rsvd8_31[1])
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgSet.changeHealth.rsvd8_31[1]));
        return error;
    }
    else if (pReqCmd->NMDW0_1.cfgSet.changeHealth.rsvd8_31[2])
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgSet.changeHealth.rsvd8_31[2]));
        return error;
    }

    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;
    // pRespCmd->miResponse.byte5_7 = 0x00;

    #if (_CORE_ == 1) || (_CLUSTER_ == _FE_CLUSTER_)
    //Use to clear smMiOutBandSHDS bit
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.CWARN)
        smMiOutBandSHDS.CCS.b.CWARN = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.SPARE)
        smMiOutBandSHDS.CCS.b.SPARE = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.PDLU)
        smMiOutBandSHDS.CCS.b.PDLU = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.CTEMP)
        smMiOutBandSHDS.CCS.b.CTEMP = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.CSCHNG)
        smMiOutBandSHDS.CCS.b.CSTS = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.FA)
        smMiOutBandSHDS.CCS.b.FA = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.NAC)
        smMiOutBandSHDS.CCS.b.NAC = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.CECO)
        smMiOutBandSHDS.CCS.b.CECO = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.NSSRO)
        smMiOutBandSHDS.CCS.b.NSSRO = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.SHST)
        smMiOutBandSHDS.CCS.b.SHST = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.CFS)
        smMiOutBandSHDS.CCS.b.CFS = 0;
    if (pReqCmd->NMDW0_1.cfgSet.changeHealth.DW1.b.RDY)
        smMiOutBandSHDS.CCS.b.RDY = 0;

    gRespMsgSize[index] = sizeof(NvmeMiMsgHdr_t) + sizeof(uint32_t) + NVME_MI_CRC_LENGTH;
    //MI header + (status&MI response) + CRC
    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
    #endif

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief ConfigGet - mctp transmit unit size

    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return   Error_t              cEcInvalidParameter: Input parameter is valid
                                   cEcNoError         : Write successful
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t GetMctpTransUnitSize(uint8_t portType, MctpMsgHandler_t* pMctpOps, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;
    uint8_t portId = pReqCmd->NMDW0_1.cfgGet.DW0.b.portID;
    uint8_t cmdSlot  = pRespCmd->msgHdr.NMP.Byte1.CSI;
    uint8_t index   = (portType*cMaxPortType)+cmdSlot;

    if (NULL == pRespCmd || NULL == pReqCmd)
    {
        return cEcInvalidParameter;
    }

    Debug_Log(cLogNvmeMI, cLogDebug, ("[GetMctpSize] portID= %x\n", portId));

    if (pReqCmd->NMDW0_1.cfgGet.DW0.b.rsvd8_23)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgGet.DW0.b.rsvd8_23));
        return error;
    }
    else if (portId >= cMaxPortType)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgGet.DW0.b.portID));
        return error;
    }
    else if (pReqCmd->NMDW0_1.cfgGet.DW1)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgGet.DW1));
        return error;
    }
    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;


    #if (_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 0)
    {
        NvmeMiMgr_t* pMiMgr = (NvmeMiMgr_t*)(M7_CORE1_DTCM_ADDR + smMiMgrAddr);
        pMiMgr = pMiMgr + portId;
        pRespCmd->miResponse.getMctpTransUnitSize.size = pMiMgr->miMctpOps.xferUnitSize;
    }
    #else
    pRespCmd->miResponse.getMctpTransUnitSize.size = gMiMgr[portId].miMctpOps.xferUnitSize;

    gRespMsgSize[index] = sizeof(NvmeMiMsgHdr_t) + sizeof(uint32_t) + NVME_MI_CRC_LENGTH;
    //MI header + (status&MI response) + CRC
    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
    #endif

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief ConfigSet - mctp transmit unit size

    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command

    @return   Error_t              cEcInvalidParameter: Input parameter is valid
                                   cEcNoError         : Write successful
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t SetMctpTransUnitSize(uint8_t portType, MctpMsgHandler_t* pMctpOps, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd)
{
    Error_t error = cEcNoError;
    uint8_t portId   = pReqCmd->NMDW0_1.cfgSet.setMctp.portID;
    uint16_t setSize = pReqCmd->NMDW0_1.cfgSet.setMctp.size;
    uint8_t cmdSlot  = pRespCmd->msgHdr.NMP.Byte1.CSI;
    uint8_t index    = (portType*cMaxPortType)+cmdSlot;

    if (NULL == pRespCmd || NULL == pReqCmd)
    {
        return cEcInvalidParameter;
    }

    Debug_Log(cLogNvmeMI, cLogDebug, ("[SetMctpSize] portId: %x, setSize: %d, maxSize: %x\n", portId, setSize, pMctpOps->xferUnitMaxSize));

    if (pReqCmd->NMDW0_1.cfgSet.setMctp.rsvd8_23)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgSet.setMctp.rsvd8_23));
        return error;
    }
    else if (pReqCmd->NMDW0_1.cfgSet.setMctp.rsvd16_31)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgSet.setMctp.rsvd16_31));
        return error;
    }
    else if (portId >= cMaxPortType)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgSet.setMctp.portID));
        return error;
    }
    else if (setSize < NVME_MI_MCTP_TRANS_MIN_SIZE || setSize > pMctpOps->xferUnitMaxSize)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.cfgSet.setMctp.size));
        return error;
    }

    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;

    #if (_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 0)
    {
        NvmeMiMgr_t* pMiMgr = (NvmeMiMgr_t*)(M7_CORE1_DTCM_ADDR + smMiMgrAddr);
        pMiMgr = pMiMgr + portId;
        pMiMgr->miMctpOps.xferUnitSize = setSize;
    }
    #else
    gMiMgr[portId].miMctpOps.xferUnitSize = setSize;

    gRespMsgSize[index] = sizeof(NvmeMiMsgHdr_t) + sizeof(uint32_t) + NVME_MI_CRC_LENGTH;
    //MI header + (status&MI response) + CRC
    gNvmeMiInfo[index].flag.isReadyTransmit = TRUE;
    #endif

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Read Data Structure - read sub system information

    @param[in]  portType              Port type, smbus or pcie vdm
    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command
    @param[in]  pRespDataSize         Response data size

    @return     Error_t               cEcNoError:Success to read
                                      cEcInvalidParameter: invalid parameter
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t ReadSubSystemInformation(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *pRespDataSize)
{
    Error_t error = cEcNoError;
    uint8_t portNum = 0x0;

    if (NULL == pRespCmd || NULL == pReqCmd)
    {
        pRespCmd->status = cInteralError;
        return cEcError;
    }

    Debug_Log(cLogNvmeMI, cLogDebug, ("[ReadSyInfo] portType= 0x%x\n", portType));
#if (_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1)
    if (pReqCmd->NMDW0_1.readDS.DW0.b.ctrlId)
    {
        // error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW0.b.ctrlId));
        // return error;
    }
    else if (pReqCmd->NMDW0_1.readDS.DW0.b.portId)
    {
        // error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW0.b.portId));
        // return error;
    }
    else if (pReqCmd->NMDW0_1.readDS.DW1.b.rsvd8_31)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW1.b.rsvd));
        return error;
    }
#endif
    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;
    pRespCmd->miResponse.readDS.dataLength = NVME_MI_DS_SUBSYSTEM_INFO_DATA_SIZE;

    portNum = cMaxPortType-1;
    pRespCmd->respData.nvmeInfo.NUMP = portNum;
    pRespCmd->respData.nvmeInfo.MJR  = NVME_MI_DS_MJR;
    pRespCmd->respData.nvmeInfo.MNR  = NVME_MI_DS_MNR;

    *pRespDataSize = (uint32_t)NVME_MI_DS_SUBSYSTEM_INFO_DATA_SIZE;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Read Data Structure- read port information

    @param[in]  portType              Port type, smbus or pcie vdm
    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command
    @param[in]  pRespDataSize         Response data size
    @param[in]  portId                port Id

    @return     Error_t               cEcNoError:Success to read
                                      cEcInvalidParameter: invalid parameter
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t ReadPortInformation(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *pRespDataSize)
{
    Error_t error = cEcNoError;
    NvmeMiDataStructurePortInfo_t *pPortInfo = NULL;

    if (NULL == pRespCmd || NULL == pReqCmd)
    {
        pRespCmd->status = cInteralError;
        return cEcError;
    }

    Debug_Log(cLogNvmeMI, cLogDebug, ("[Read PortInfo] portID= 0x%x\n", pReqCmd->NMDW0_1.readDS.DW0.b.portId));

#if (_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1)
    if (pReqCmd->NMDW0_1.readDS.DW0.b.ctrlId)
    {
        // error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW0.b.ctrlId));
        // return error;
    }
    else if (pReqCmd->NMDW0_1.readDS.DW0.b.portId > cSmbus || pReqCmd->NMDW0_1.readDS.DW0.b.portId < cPcieVdm)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW0.b.portId));
        return error;
    }
    else if (pReqCmd->NMDW0_1.readDS.DW1.b.rsvd8_31)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW1.b.rsvd));
        return error;
    }
#elif (_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 0)
    if (portType > 1)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW0.b.portId));
        return error;
    }
#endif

    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;

    if (pReqCmd->NMDW0_1.readDS.DW0.b.portId == cSmbus)
    {
        /// Init smbus port spec
        pRespCmd->respData.portInfo.portType = cDsSmbus;
        pRespCmd->respData.portInfo.Byte1.CIAPS = FALSE;
        pRespCmd->respData.portInfo.maxMctpTransUnit = NVME_MI_SMBUS_TRANS_UINT_MAX_SIZE;
        // If the port type is SMBus and the port supports MCTP,
        // then this field shall be set to a value between 64 bytes and 250 bytes.
        pRespCmd->respData.portInfo.mebSize = 0x00;

        pRespCmd->respData.portInfo.portTypeSpec.smbusPortSpec.vpdSmbusAddr = SMBUS_VPD_ADDRESS << 1;
        pRespCmd->respData.portInfo.portTypeSpec.smbusPortSpec.vpdAccessMaxFreq = cI2cPortSpeed1000k;
        pRespCmd->respData.portInfo.portTypeSpec.smbusPortSpec.endptSmbusAddr = SMBUS_MI_ADDRESS << 1;
        pRespCmd->respData.portInfo.portTypeSpec.smbusPortSpec.endptAccessMaxFreq = cI2cPortSpeed1000k;
        pRespCmd->respData.portInfo.portTypeSpec.smbusPortSpec.basicMagSupport = 0x01;

        *pRespDataSize = sizeof(NvmeMiDataStructurePortInfo_t);
    }
    else
    {
        pRespCmd->respData.portInfo.portType = cDsPcie;
        pRespCmd->respData.portInfo.maxMctpTransUnit = NVME_MI_VDM_TRANS_UINT_MAX_SIZE;
        // If the port type is PCIe and the port supports MCTP,
        // then this field shall be set to a value between 64 bytes and the PCIe Max Payload Size supported minus 4.

        pRespCmd->respData.portInfo.portTypeSpec.pciePortSpec.maxPayloadSize     = rPciePfX4.pciePfX4DeviceCapabilities.b.PCIE_CAP_MAX_PAYLOAD_SIZE;
        pRespCmd->respData.portInfo.portTypeSpec.pciePortSpec.supportLkSpeedsVec = 0x1F;
        pRespCmd->respData.portInfo.portTypeSpec.pciePortSpec.currentLkSpeed     = rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_LINK_SPEED;
        pRespCmd->respData.portInfo.portTypeSpec.pciePortSpec.maxLinkWidth       = 0x04;
        pRespCmd->respData.portInfo.portTypeSpec.pciePortSpec.negotiatedLkWidth  = rPciePfX4.pciePfX4LinkControlLinkStatus.b.PCIE_CAP_NEGO_LINK_WIDTH;
        pRespCmd->respData.portInfo.portTypeSpec.pciePortSpec.portNum            = 0x00;

        *pRespDataSize = sizeof(NvmeMiDataStructurePortInfo_t);
    }
    pRespCmd->miResponse.readDS.dataLength = *pRespDataSize;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Read Data Structure - read controller list

    @param[in]  portType              Port type, smbus or pcie vdm
    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command
    @param[in]  pRespDataSize         Response data size

    @return     Error_t               cEcNoError:Success to read
                                      cEcInvalidParameter: invalid parameter
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t ReadControllerList(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *pRespDataSize)
{
    Error_t error = cEcNoError;
    uint32_t cntId = 0x0;
    NvmeIdentifyControllerList_t *pIdfyCtrlList = NULL;
    uint16_t fid;

    if (NULL == pRespCmd || NULL == pReqCmd)
    {
        pRespCmd->status = cInteralError;
        return cEcError;
    }

    Debug_Log(cLogNvmeMI, cLogDebug, ("[Read CtrlerList] ctrlID= 0x%x\n", pReqCmd->NMDW0_1.readDS.DW0.b.ctrlId));
#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
    if (pReqCmd->NMDW0_1.readDS.DW0.b.portId)
    {
        // error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW0.b.portId));
        // return error;
    }
    else if (pReqCmd->NMDW0_1.readDS.DW1.b.rsvd8_31)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW1.b.rsvd));
        return error;
    }
#endif
    /// Init response message header
    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;

    pRespCmd->respData.ctrlList.NOD = 0;
    cntId = (pReqCmd->NMDW0_1.readDS.DW0.b.ctrlId) ? pReqCmd->NMDW0_1.readDS.DW0.b.ctrlId:PF_CNTID;

    for (fid = (cntId - PF_CNTID); fid < NUMBER_OF_HW_FUNC; fid++)
    {
        #if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 0))
        if (BA_TESTB_U32_L2M(gNvmeIfMgr.ctrlReady, fid))
        #else
        if (fid == 0)
        #endif
        {
            pRespCmd->respData.ctrlList.ID[pRespCmd->respData.ctrlList.NOD] = fid + PF_CNTID;
            pRespCmd->respData.ctrlList.NOD++;
        }
    }

    pRespCmd->miResponse.readDS.dataLength = (pRespCmd->respData.ctrlList.NOD+1)*sizeof(uint16_t);

    *pRespDataSize = (pRespCmd->respData.ctrlList.NOD+1)*sizeof(uint16_t);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Read Data Structure - read controller information

    @param[in]  portType              Port type, smbus or pcie vdm
    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command
    @param[in]  pRespDataSize         Response data size

    @return     Error_t               cEcNoError:Success to read
                                      cEcInvalidParameter: invalid parameter
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t ReadControllerInfo(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *pRespDataSize)
{
    Error_t error = cEcNoError;
    NvmeIdentifyControllerList_t *pIdfyCtrlList = NULL;
    DeviceProperty_t* pDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;

    if (NULL == pRespCmd || NULL == pReqCmd)
    {
        pRespCmd->status = cInteralError;
        return cEcError;
    }

    Debug_Log(cLogNvmeMI, cLogDebug, ("[ReadCtrlerInfo] ctrlID= 0x%x\n", pReqCmd->NMDW0_1.readDS.DW0.b.ctrlId));
#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
    if (pReqCmd->NMDW0_1.readDS.DW0.b.portId)
    {
        // error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW0.b.portId));
        // return error;
    }
    else if (pReqCmd->NMDW0_1.readDS.DW1.b.rsvd8_31)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW1.b.rsvd));
        return error;
    }
    else if ((pReqCmd->NMDW0_1.readDS.DW0.b.ctrlId) == 0x0)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW0.b.ctrlId));
        return error;
    }
#endif
    /// Init response message header
    pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
    pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
    pRespCmd->status = cSuccessful;

    if (pReqCmd->NMDW0_1.readDS.DW0.b.ctrlId == PF_CNTID)
    {
        pRespCmd->respData.ctrlInfo.portId     = 0;
        pRespCmd->respData.ctrlInfo.PRII.PRIDV = 1;

        pRespCmd->respData.ctrlInfo.PRI.PFN = 0;
        pRespCmd->respData.ctrlInfo.PRI.PDN = rPcieAssistX4.pcieX4AssistPcieCoreGeneralCfg.b.CFG_PBUS_DEV_NUM;
        pRespCmd->respData.ctrlInfo.PRI.PBN = rPcieAssistX4.pcieX4AssistPcieCoreGeneralCfg.b.CFG_PBUS_NUM;

        pRespCmd->respData.ctrlInfo.PVI  = pDeviceproperty->productInfo.massStoragePcieVendorID.pcieVendorID;
        pRespCmd->respData.ctrlInfo.PDI  = pDeviceproperty->productInfo.massStoragePcieDeviceID.pcieDeviceID;
        pRespCmd->respData.ctrlInfo.PSVI = pDeviceproperty->productInfo.massStoragePcieSubsystemVendorID.pcieSubsystemVendorID;
        pRespCmd->respData.ctrlInfo.PSDI = pDeviceproperty->productInfo.massStoragePcieSubsystemID.pcieSubsystemID;
    }

    /// Init response data
    pRespCmd->miResponse.readDS.dataLength = sizeof(NvmeMiCtrlInfoDataStructure_t);

    *pRespDataSize = sizeof(NvmeMiCtrlInfoDataStructure_t);
    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Read Data Structure - read optionally supported command list

    @param[in]  portType              Port type, smbus or pcie vdm
    @param[in]  pRespCmd              Response command
    @param[in]  pReqCmd               Request command
    @param[in]  pRespDataSize         Response data size

    @return     Error_t               cEcNoError:Success to read
                                      cEcInvalidParameter: invalid parameter
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t ReadOptionalSupportCmdList(uint8_t portType, NvmeMiCmdRespMsg_t* pRespCmd, NvmeMiCmdReqMsg_t* pReqCmd, uint32_t *pRespDataSize)
{
    Error_t error = cEcNoError;
    NvmeIdentifyControllerList_t *pIdfyCtrlList = NULL;
    uint32_t cmdIdx = 0;

    if (NULL == pRespCmd || NULL == pReqCmd)
    {
        return cEcInvalidParameter;
    }

    Debug_Log(cLogNvmeMI, cLogDebug, ("[ReadSprtList] ctrlID= 0x%x\n", pReqCmd->NMDW0_1.readDS.DW0.b.ctrlId));

    if (pReqCmd->NMDW0_1.readDS.DW0.b.portId)
    {
        // error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW0.b.portId));
        // return error;
    }
    else if(pReqCmd->NMDW0_1.readDS.DW1.b.rsvd8_31)
    {
        error = NvmeMiSetParamErr(portType, pRespCmd, 0, offsetof(NvmeMiCmdReqMsg_t, NMDW0_1.readDS.DW1.b.rsvd));
        return error;
    }

    if(pReqCmd->NMDW0_1.readDS.DW1.b.ioCSI == cCSI0_NvmCmdSet)
    {
        /// Init response message header
        pRespCmd->msgHdr.all = pReqCmd->msgHdr.all;
        pRespCmd->msgHdr.NMP.Byte1.ROR = cMiResponseCmd;
        pRespCmd->status = cSuccessful;

        /// Init response data
        pRespCmd->respData.listInfo.CMD[cmdIdx].NMIMT  = cNvmeAdmCmd;
        pRespCmd->respData.listInfo.CMD[cmdIdx].opCode = SET_FEATURE;
        cmdIdx++;

        pRespCmd->respData.listInfo.CMD[cmdIdx].NMIMT  = cNvmeAdmCmd;
        pRespCmd->respData.listInfo.CMD[cmdIdx].opCode = NAMESPACE_MANAGEMENT;
        cmdIdx++;

        #if (NVME_MI_DOWNFW_SUPPORT == TRUE)
        pRespCmd->respData.listInfo.CMD[cmdIdx].NMIMT  = cNvmeAdmCmd;
        pRespCmd->respData.listInfo.CMD[cmdIdx].opCode = FIRMWARE_COMMIT;
        cmdIdx++;

        pRespCmd->respData.listInfo.CMD[cmdIdx].NMIMT  = cNvmeAdmCmd;
        pRespCmd->respData.listInfo.CMD[cmdIdx].opCode = FIRMWARE_IMAGE_DOWNLOAD;
        cmdIdx++;
        #endif

        pRespCmd->respData.listInfo.CMD[cmdIdx].NMIMT  = cNvmeAdmCmd;
        pRespCmd->respData.listInfo.CMD[cmdIdx].opCode = DEVICE_SELF_TEST;
        cmdIdx++;

        pRespCmd->respData.listInfo.CMD[cmdIdx].NMIMT  = cNvmeAdmCmd;
        pRespCmd->respData.listInfo.CMD[cmdIdx].opCode = NAMESPACE_ATTACHMENT;
        cmdIdx++;

        pRespCmd->respData.listInfo.CMD[cmdIdx].NMIMT  = cNvmeAdmCmd;
        pRespCmd->respData.listInfo.CMD[cmdIdx].opCode = VIRTUALIZATION_MANAGEMENT;
        cmdIdx++;

        pRespCmd->respData.listInfo.CMD[cmdIdx].NMIMT  = cNvmeAdmCmd;
        pRespCmd->respData.listInfo.CMD[cmdIdx].opCode = FORMAT_NVM;
        cmdIdx++;

    #if 0
        pRespCmd->respData.listInfo.CMD[cmdIdx].NMIMT  = cNvmeAdmCmd;
        pRespCmd->respData.listInfo.CMD[cmdIdx].opCode = SECURITY_SEND;
        cmdIdx++;

        pRespCmd->respData.listInfo.CMD[cmdIdx].NMIMT  = cNvmeAdmCmd;
        pRespCmd->respData.listInfo.CMD[cmdIdx].opCode = SECURITY_RECEIVE;
        cmdIdx++;
    #endif

        pRespCmd->respData.listInfo.CMD[cmdIdx].NMIMT = cNvmeAdmCmd;
        pRespCmd->respData.listInfo.CMD[cmdIdx].opCode= SANITIZE;
        cmdIdx++;
    }
    else
    {
        cmdIdx = 0;
    }
    pRespCmd->respData.listInfo.NUMCMD = cmdIdx;
    pRespCmd->miResponse.readDS.dataLength = cmdIdx*2 + 2; // (NMIMT+opCode)*cmdIdx + NUMCMD

    *pRespDataSize = cmdIdx*2 + 2; // (NMIMT+opCode)*cmdIdx + NUMCMD

    return error;
}
#endif


//-----------------------------------------------------------------------------
/**
    @brief Init NVMe-MI parameters

    @param[in]
    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1))
DRAM_CODE void NvmeMi_ExtraOneTimeInit(void)
{
    //Debug_Log(cLogNvmeMI, cLogInfo, ("[MI] init start\n"));

    // Init NVMe-MI PCIe VDM Irq
    HalNvme_CentralControlModuleReset(NVME_MI_RST);

    PcieVdmIrq_Init();
    Nvme_RegisterIsr(cNvmeIntrMi, NvmeMiError_IrqHandling);
    HalIrqNvic_Enable(cIrqNvmeInt0);

    BEGIN_MULTI_CS((uint32_t)(int)cSpinLockNvmeMi);
    /// Init MCTP SMBus Message Handler
    MctpSmbus_OneTimeInit(&gMiMgr[cSmbus].miMctpOps);

    /// Init MCTP PCIe VDM Message Handler
    MctpPcieVdm_OneTimeInit(&gMiMgr[cPcieVdm].miMctpOps);

    /// Init MCTP PCIe VDM Error Message Handler
    MctpPcieVdmError_OneTimeInit(&gMiMgr[cMaxPortType].miMctpOps);

    // Stored memory address of gMiMgr into shared memory, and used for C2C1
    smMiMgrAddr = (((uint32_t)&gMiMgr) & 0xffff);

    END_MULTI_CS((uint32_t)(int)cSpinLockNvmeMi);

    // Init Mctp linklist
    MctpPktList_OneTimeInit(cInitBootCold);
    MctpCmdList_OneTimeInit(cInitBootCold);

    for (uint8_t portType=0; portType<cMaxPortType; portType++)
    {
        switch (portType)
        {
        case cPcieVdm:
            /// Allocate receive command buffer
            gMiRecvBuf[0].msg.payload = gVdmMiMsgBuf0;
            ASSERT(NULL != gMiRecvBuf[0].msg.payload);
            gMiRecvBuf[1].msg.payload = gVdmMiMsgBuf1;
            ASSERT(NULL != gMiRecvBuf[1].msg.payload);
            gMiRecvBuf[2].msg.payload = gVdmMctpMsgBuf;
            ASSERT(NULL != gMiRecvBuf[2].msg.payload);

            // Init NvmeMi Response Buffer
            gMiSendRespBuf[portType].msg.payload = (void *)DDR_AllocBuffer("VdmMiSendRespBuf", NVME_MI_MSG_MAX_UNIT_SIZE, 8);

            ASSERT(gMiSendRespBuf[portType].msg.payload != NULL);
            MEM_CLR(gMiSendRespBuf[portType].msg.payload, ALIGN_CEIL(NVME_MI_MSG_MAX_UNIT_SIZE, 8));

            // Init NvmeMi Replay Response Buffer
            for (uint32_t i=0; i<cCmdSlotCount; i++)
            {
                gNvmeMiReplayResp[(portType*cMaxPortType)+i].msg.payload = (void *)DDR_AllocBuffer("VdmMiReplayResp", NVME_MI_MSG_MAX_UNIT_SIZE, 8);
                ASSERT(gNvmeMiReplayResp[(portType*cMaxPortType)+i].msg.payload != NULL);
                MEM_CLR(gNvmeMiReplayResp[(portType*cMaxPortType)+i].msg.payload, ALIGN_CEIL(NVME_MI_MSG_MAX_UNIT_SIZE, 8));
            }

            // Init replay send buffer
            gReplaySendBuf[portType].msg.payload = (void *)DDR_AllocBuffer("VdmReplaySendBuf", NVME_MI_MSG_MAX_UNIT_SIZE, 8);
            ASSERT(gReplaySendBuf[portType].msg.payload != NULL);
            MEM_CLR(gReplaySendBuf[portType].msg.payload, ALIGN_CEIL(NVME_MI_MSG_MAX_UNIT_SIZE, 8));
            break;

        case cSmbus:
            /// Allocate receive command buffer
            gMiRecvBuf[3].msg.payload = gSmbMiMsgBuf0;
            ASSERT(NULL != gMiRecvBuf[cCmdSlot0].msg.payload);
            gMiRecvBuf[4].msg.payload = gSmbMiMsgBuf1;
            ASSERT(NULL != gMiRecvBuf[cCmdSlot1].msg.payload);
            gMiRecvBuf[5].msg.payload = gSmbMctpMsgBuf;
            ASSERT(NULL != gMiRecvBuf[cCmdSlotCount].msg.payload);

            // Init NvmeMi Response Buffer
            gMiSendRespBuf[portType].msg.payload = (void *)DDR_AllocBuffer("SmbMiSendRespBuf", NVME_MI_MSG_MAX_UNIT_SIZE, 8);

            ASSERT(gMiSendRespBuf[portType].msg.payload != NULL);
            MEM_CLR(gMiSendRespBuf[portType].msg.payload, ALIGN_CEIL(NVME_MI_MSG_MAX_UNIT_SIZE, 8));

            // Init NvmeMi Replay Response Buffer
            for (uint32_t i=0; i<cCmdSlotCount; i++)
            {
                gNvmeMiReplayResp[(portType*cMaxPortType)+i].msg.payload = (void *)DDR_AllocBuffer("SmbMiReplayResp", NVME_MI_MSG_MAX_UNIT_SIZE, 8);
                ASSERT(gNvmeMiReplayResp[(portType*cMaxPortType)+i].msg.payload != NULL);
                MEM_CLR(gNvmeMiReplayResp[(portType*cMaxPortType)+i].msg.payload, ALIGN_CEIL(NVME_MI_MSG_MAX_UNIT_SIZE, 8));
            }

            // Init replay send buffer
            gReplaySendBuf[portType].msg.payload = (void *)DDR_AllocBuffer("SmbReplaySendBuf", NVME_MI_MSG_MAX_UNIT_SIZE, 8);
            ASSERT(gReplaySendBuf[portType].msg.payload != NULL);
            MEM_CLR(gReplaySendBuf[portType].msg.payload, ALIGN_CEIL(NVME_MI_MSG_MAX_UNIT_SIZE, 8));
            break;

        default:
            break;
        }
    }

    // Init NvmeMi Subsystem/Controler Health Data Structure
    MEM_CLR(&smMiOutBandSHDS, sizeof(NvmeMiSubsysHealthDataStruct_t));
    MEM_CLR(&smMiOutBandCHDS[0], sizeof(NvmeMiCtrlerHealthDataStruct_t));

    /// Set init done flag
    HalNvmeMi_InitDone();

    Debug_Log(cLogNvmeMI, cLogInfo, ("[MI] init Done\n"));
}
#endif

#if (_CLUSTER_ == _FE_CLUSTER_)
void NvmeMi_LoaderOneTimeInit(void)
{
    /// Init MCTP SMBus Message Handler
    MctpSmbus_OneTimeInit(&gMiMgr[cSmbus].miMctpOps);

    /// Init Mctp linklist
    MctpPktList_OneTimeInit(cInitBootCold);
    MctpCmdList_OneTimeInit(cInitBootCold);

    /// Allocate receive command buffer
    gMiRecvBuf[3].msg.payload = gSmbMiMsgBuf0;
    ASSERT(NULL != gMiRecvBuf[3].msg.payload);
    gMiRecvBuf[4].msg.payload = gSmbMiMsgBuf1;
    ASSERT(NULL != gMiRecvBuf[4].msg.payload);

    // Init NvmeMi Response Buffer
    gMiSendRespBuf[cSmbus].msg.payload = gMiRespBuf;
    ASSERT(gMiSendRespBuf[cSmbus].msg.payload != NULL);
    MEM_CLR(gMiSendRespBuf[cSmbus].msg.payload, ALIGN_CEIL(NVME_MI_LOADER_BUF_SIZE, 8));

    #if LOADER_MI_SUPPORT_CP_CMD
    // Init NvmeMi Replay Response Buffer
    gNvmeMiReplayResp[2].msg.payload = gMiReplayRespBuf_CS0;
    ASSERT(gNvmeMiReplayResp[2].msg.payload != NULL);
    MEM_CLR(gNvmeMiReplayResp[2].msg.payload, ALIGN_CEIL(NVME_MI_LOADER_BUF_SIZE, 8));
    gNvmeMiReplayResp[3].msg.payload = gMiReplayRespBuf_CS1;
    ASSERT(gNvmeMiReplayResp[3].msg.payload != NULL);
    MEM_CLR(gNvmeMiReplayResp[3].msg.payload, ALIGN_CEIL(NVME_MI_LOADER_BUF_SIZE, 8));

    // Init replay send buffer
    gReplaySendBuf[cSmbus].msg.payload = gMiReplaySendBuf;
    ASSERT(gReplaySendBuf[cSmbus].msg.payload != NULL);
    MEM_CLR(gReplaySendBuf[cSmbus].msg.payload, ALIGN_CEIL(NVME_MI_LOADER_BUF_SIZE, 8));

    #endif

    // Debug_Log(cLogNvmeMI, cLogDebug, ("Loader Mi init Done\n"));
}
#endif


#if (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
DRAM_CODE void NvmeMi_Dump(uint32_t para0, uint32_t para1)
{
    if (para0 == 0x0)
    {
        D_PRINTF("[MI] NvmeMi_Dump\n");

        D_PRINTF("VMD Irq status|0x%X\n", HalNvmeMi_GetIntrStatus());

        D_PRINTF("gCmdState:");
        for (uint8_t idx=0; idx<cMaxPortType*cCommandCnt ; idx++)
            D_PRINTF("[%d]%d, ", idx, gCmdState[idx].svcState);
        D_PRINTF("\n");

        D_PRINTF("gNvmeMiInfo:\n");
        for (uint8_t idx=0; idx<cMaxPortType*cCmdSlotCount; idx++)
        {
            D_PRINTF("[%d] state|0x%X, flag|0x%X\n",
                idx, gNvmeMiInfo[idx].state.all, idx, gNvmeMiInfo[idx].flag.all);
        }

        D_PRINTF("gMiSendRespBuf:\n");
        D_PRINTF("[0] 0x%X, payload|0x%X\n", &gMiSendRespBuf[0], gMiSendRespBuf[0].msg.payload);
        D_PRINTF("[1] 0x%X, payload|0x%X\n", &gMiSendRespBuf[1], gMiSendRespBuf[1].msg.payload);


        D_PRINTF("gMiRecvBuf:\n");
        for (uint8_t i=0; i<cMaxPortType*(cCmdSlotCount+1); i++)
        {
            D_PRINTF("[%d] 0x%X, payload|0x%X\n", i, &gMiRecvBuf[i], gMiRecvBuf[i].msg.payload);
        }

        extern SmbusMsgQueue_t gSmbusRecvBuffer;
        D_PRINTF("SMBus rd|%d, wr|%d\n", gSmbusRecvBuffer.rdPtr, gSmbusRecvBuffer.wrPtr);

        extern SmbusI2cInfo_t gSmbusI2cInfo;
        D_PRINTF("SMBus pool:");
        for (SmbusI2cPool_t idx=0; idx<SMBUS_I2C_POOL_COUNT; idx++)
            D_PRINTF("[%d]|%d, ", idx, gSmbusI2cInfo.bufCnt[idx]);
        D_PRINTF("\n");

        D_PRINTF("MCTP pool:");
        for (MctpCmdPool_t idx=0; idx<MCTP_CMD_POOL_COUNT; idx++)
            D_PRINTF("[%d]|%d, ", idx, gMctpCmdJobInfo->jobCnt[idx]);
        D_PRINTF("\n");

        extern MiQueueMgr_t gPcieVdmQueueMgr[cNumberOfMiQueue];
        Debug_Log(cLogNvmeMI, cLogInfo, ("Vdm In  fwPtr|%d, hwPtr|%d, 0x%X, 0x%X\n",
            gPcieVdmQueueMgr[cInbound0].fwPtr,
            gPcieVdmQueueMgr[cInbound0].hwPtr,
            gPcieVdmQueueMgr[cInbound0].pHwHeadPtr,
            gPcieVdmQueueMgr[cInbound0].pHwTailPtr));

        Debug_Log(cLogNvmeMI, cLogInfo, ("Vdm Out fwPtr|%d, hwPtr|%d, 0x%X, 0x%X\n",
            gPcieVdmQueueMgr[cOutbound].fwPtr,
            gPcieVdmQueueMgr[cOutbound].hwPtr,
            gPcieVdmQueueMgr[cOutbound].pHwHeadPtr,
            gPcieVdmQueueMgr[cOutbound].pHwTailPtr));

        Debug_DumpMemU32((uint32_t)(HalI2c_GetI2cPortAddress(cI2cPort1)), 0x160);

        if (para1)
            Debug_DumpMemU32((uint32_t)(HalI2c_GetI2cPortAddress(cI2cPort0)), 0x160);

    }
    else if (para0 == 0x1)
    {
        NvmeMi_ExtraOneTimeInit();
    }
    else if (para0 == 0x2)
    {
        extern SmbusMsgQueue_t gSmbusRecvBuffer;
        /*
            mi 3 20F8   => 8440
            mi 3 20F9
            mi 3 20FA
            mi 3 20FB
            mi 3 20FC
            mi 3 20FD
            mi 3 20FE
            mi 3 20FF   => 8447
        */
        gSmbusRecvBuffer.rdPtr = para1;
        gSmbusRecvBuffer.wrPtr = para1;
        D_PRINTF("SMBus rd|%d, wr|%d\n", gSmbusRecvBuffer.rdPtr, gSmbusRecvBuffer.wrPtr);
    }
    else if (para0 == 0x3)
    {
    }
    else if (para0 == 0x4)
    {
    }
    else if (para0 == 0x5)
    {

    }
}
#endif

DRAM_CODE void MI_MEM_COPY(void* dscAddr, void* srcAddr, uint32_t len, void* dscInitAddr, uint32_t dscInitMaxLen, char* funcName, uint32_t lineNum)
{
    if ((dscAddr >= dscInitAddr)     && (dscAddr <= (dscInitAddr+dscInitMaxLen)) &&
        (dscAddr+len >= dscInitAddr) && (dscAddr+len <= (dscInitAddr+dscInitMaxLen)))
    {
        MEM_COPY((void *) dscAddr, srcAddr, len);
    }
    else
    {
        D_PRINTF("[MI] CPY, 0x%X, 0x%X, len|%d, Init| 0x%X, %d, %s, %d\n",
            dscAddr, srcAddr, len, dscInitAddr, dscInitMaxLen, funcName, lineNum);
        ASSERT(0);
    }
}

DRAM_CODE void MI_MEM_CLR(void* dscAddr, uint32_t len, void* dscInitAddr, uint32_t dscInitMaxLen, char* funcName, uint32_t lineNum)
{
    if ((dscAddr >= dscInitAddr)     && (dscAddr <= (dscInitAddr+dscInitMaxLen)) &&
        (dscAddr+len >= dscInitAddr) && (dscAddr+len <= (dscInitAddr+dscInitMaxLen)))
    {
        MEM_CLR((void *) dscAddr, len);
    }
    else
    {
        D_PRINTF("[MI] CLR, 0x%X, 0x%X, len|%d, Init| 0x%X, %d, %s, %d\n",
            dscAddr, len, dscInitAddr, dscInitMaxLen, funcName, lineNum);
        ASSERT(0);
    }
}

DRAM_CODE void MI_TraceLogMiSvcMsg(uint8_t currCmdType, uint8_t ImplicitPauseFlag, uint8_t stateIndex, uint8_t svcState)
{
    TraceLogMiSvcMsg_t traceLogMiSvcMsg_t = {0};
    traceLogMiSvcMsg_t.currCmdType = currCmdType;
    traceLogMiSvcMsg_t.ImplicitPauseFlag = ImplicitPauseFlag;
    traceLogMiSvcMsg_t.stateIndex = stateIndex;
    traceLogMiSvcMsg_t.svcState = svcState;

    TRACELOG_RECORD_INFO(cTrOobMiSvcMsg, &traceLogMiSvcMsg_t, sizeof(TraceLogMiSvcMsg_t));
}
