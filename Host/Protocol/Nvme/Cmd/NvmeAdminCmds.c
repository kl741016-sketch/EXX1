// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This file contains information that is confidential and proprietary to Marvell
//  International Ltd. Commercial use of this code is subject to licensing terms
//  and is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates. Distribution subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//
//! @file
//! @brief NVMe Command handler implementation
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "HalIpcc.h"
#include "MemIo.h"
#include "NvmeCmds.h"
#include "HostProtocol.h"
#include "NvmeStatusCodes.h"
#include "Ipc.h"
#include "Fio.h"
#include "Mathematics.h"
#include "Host.h"

#include "HalNvmeCsrm.h"
#include "HalNvme.h"
#include "MemAlloc.h"
#include "HalNvmeDatm.h"
#include "NvmeAdminCommands.h"
#include "DeviceDataFormat.h"

#include "MemoryMapM7.h"
#include "NvmeVendorUnique.h"
#include "HalNvmeFwia.h"
#include "NvmeFetchCmd.h"
#include "HalFwQueueMgr.h"
#include "NvmeMrq.h"

#include "HalPcieLink.h"
#include "NvmeIdentify.h"
#include "HalNvmeController.h"
#include "FirmwareConfig.h"
#include "NvmeIrq.h"
#include "HalNvmeCent.h"
#include "NvmeAdminDataTransfer.h"
#include "NvmeAdminInc.h"
#include "HostAdminVar.h"
#include "NvmeFwia.h"
#include "NvmeGetLogPage.h"
#include "NvmeSanitize.h"

#include "SharedVarsSoc.h"
#include "RegPcie.h"
#include "TraceLogRecord.h"
#include "DebugDump.h"

#include "IdlePowerDown.h"
#include "NvmeSecurity.h"
#include "TcgCommon.h"
#include "SysInfo.h"
#include "SysInfoCommon.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
/*-------------------------NVMe Admin Command OP Code------------------------*/
/// @brief Opcodes for admin commands
#define DELETE_IO_SUBMISSION_QUEUE                          (0x00)
#define CREATE_IO_SUBMISSION_QUEUE                          (0x01)
#define GET_LOG_PAGE                                        (0x02)
#define DELETE_IO_COMPLETION_QUEUE                          (0x04)
#define CREATE_IO_COMPLETION_QUEUE                          (0x05)
#define IDENTIFY                                            (0x06)
#define ABORT                                               (0x08)
#define SET_FEATURE                                         (0x09)
#define GET_FEATURE                                         (0x0A)
#define ASYNCHRONOUS_EVENT_REQUEST                          (0x0C)
#define NAMESPACE_MANAGEMENT                                (0x0D)
#define FIRMWARE_COMMIT                                     (0x10)
#define FIRMWARE_IMAGE_DOWNLOAD                             (0x11)
#define DEVICE_SELF_TEST                                    (0x14)
#define NAMESPACE_ATTACHMENT                                (0x15)

#define DIRECTIVE_SEND                                      (0x19)
#define DIRECTIVE_RECEIVE                                   (0x1A)
#define VIRTUALIZATION_MANAGEMENT                           (0x1C)
#define NVME_MI_SEND                                        (0x1D)
#define NVME_MI_RECEIVE                                     (0x1E)

#define FORMAT_NVM                                          (0x80)
#define SECURITY_SEND                                       (0x81)
#define SECURITY_RECEIVE                                    (0x82)
#define SANITIZE                                            (0x84)
#define GET_LBA_STATUS                                      (0x86)

#if (NVME_RECOVERY_ENABLE == ENABLE)
#define RECOVERY                                            (0xE0)
#endif
#define VENDOR_SPECIFIC_NODATA                              (0xFC)
#define SECURITY_RECEIVE                    				(0x82)
#define VENDOR_SPECIFIC_H2DCMD                              (0xFD)
#define VENDOR_SPECIFIC_D2HCMD                              (0xFE)

#define ADMIN_CMD_CQ_ENTRY_SIZE                             (17)
#define TCM_ADMIN_CMD_NUM                                   (8)
#define ADMIN_CMD_POINTER_POSTING_MODE                      (TRUE)
#define ADMIN_CMD_INTERRUPT_MODE                            (FALSE)
#define TCM_ADMIN_BUF_IRQ_THRESHOLD                         (0)
#define TCM_ADMIN_BUF_IRQ_TIME                              (0)
#define TCM_ADMIN_BUF_PP_THRESHOLD                          (0)
#define TCM_ADMIN_BUF_PP_TIME                               (0)

/// @brief Opcodes for admin commands - NVM Command Set Specific
#define _RC_D(C,F,A)                            \
{                                               \
    extern void F(void* pHostCmd);              \
    COMPILE_ASSERT(((uint16_t)(C)) < NVME_ADMIN_CMD_TBL_SIZE, "command code is larger than table size");\
    pHcmdTbl[C].cmdCode = (C);                  \
    pHcmdTbl[C].attr    = (uint32_t)(A);        \
    pHcmdTbl[C].fptr    = (HcmdHandler_t)(F);   \
}

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct
{
    NvmeCmdTbl_t sAdminCmdTbl[NVME_ADMIN_CMD_TBL_SIZE];             ///< NVMe Admin command handler table
    IpcAdminCmdEntry_t sAdminCmdEntry[NUMBER_OF_HW_ADMIN_CMD];      ///< Admin command IPC context entry
    uint32_t sApIoCmdInUseBitmap[NVME_IO_CMD_TBL_SIZE / 32];          ///< Admin Processor Nvme I/O command in use bitmap
    uint32_t adminOverlapCnt;                                        /// admin overlap count for QD1
    NvmeFwAdmCmd_t* sFwAdminCmd;                                    ///< FW Admin command pointer
    LinkHeadTail_t adminActList;                                    ///< Admin Activated List
    LinkHeadTail_t adminPendingList;                                ///< Admin Pending List
    LinkHeadTail_t completePendingList;                             ///< Completion pending List

    uint32_t writeCacheEnBitmap[2];                                 ///< Write cache enable bitmap.(Per function)
    uint32_t enNsMgr : 1;
    uint32_t enSriov : 1;
    uint32_t rsvd    : 30;
} NvmeAdminCmdsMgr_t;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static HostAdminCmdCtx_t* FetchAdminCommand(void);
static void HandleAdminTransferDone(HostAdminCmdCtx_t* pHostCmd);
static uint16_t GetAdminTransferDoneCommand(void);
static void DecodeAdminLba64(HostCmd_t* pHostCmd);
static void NvmeCmd_ProcessPendingList(void);
static void NvmeCmd_ProcessOneAdminCommand(void);
//static void NvmeCmd_ProcessCommandTransferDone(void);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
static NvmeAdminCmdsMgr_t sNvmeAdminCmdsMgr;
HostInfo_t gHostInfo;                           ///< Host infomation

/// @brief  The bitmap uses to record the SQs associated with a CQ
#if SUPPORT_SQ_DELETE_BITMAP
uint32_t (*gSqDeleteBitmap)[MAX_SQ_BITMAP_SIZE];
#endif
// Cmd Resource
HostAdminCmdCtx_t       *gHostAdminCmd;
//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
extern uint32_t cNumberOfSsd;
extern HalFwQueueMgr_t* gNvmeFwiaCq[];
extern void UpdateNextPcieFeatureSelect(PcieInfo_t pcieFeature);
extern uint32_t Nvme_GetNumberOfSupportFunc(void);

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Register NVMe Admin commands - setup supported commands and attributes

    @param[out] pHcmdTbl    NVMe command decoding table pointer

    @return None
**/
//-----------------------------------------------------------------------------
DRAM_CODE
void NvmeCmd_RegisterAdmin(void)
{
    uint32_t i = 0;
    NvmeCmdTbl_t* pHcmdTbl = &(sNvmeAdminCmdsMgr.sAdminCmdTbl[0]);

    for (i = 0; i < NVME_ADMIN_CMD_TBL_SIZE; i++)
    {
        pHcmdTbl[i].fptr = NULL;
        pHcmdTbl[i].attr = 0;
    }

    // Set NVMe command attribute and bind hanlder function (use indirect mode to save memory)
    _RC_D(DELETE_IO_SUBMISSION_QUEUE    , NvmeCmd_DeleteIoSubmissionQueue , ATTR_OVERLAPPED | ATTR_SUP_ADMIN_MODE);
    _RC_D(CREATE_IO_SUBMISSION_QUEUE    , NvmeCmd_CreateIoSubmissionQueue , ATTR_SUP_ADMIN_MODE);
    _RC_D(GET_LOG_PAGE                  , NvmeCmd_GetLogPage              , ATTR_XFER_DWORD | ATTR_XFER_D2H | ATTR_SUP_ADMIN_MODE);
    _RC_D(DELETE_IO_COMPLETION_QUEUE    , NvmeCmd_DeleteIoCompletionQueue , ATTR_SUP_ADMIN_MODE);
    _RC_D(CREATE_IO_COMPLETION_QUEUE    , NvmeCmd_CreateIoCompletionQueue , ATTR_SUP_ADMIN_MODE);
    _RC_D(IDENTIFY                      , NvmeCmd_Identify                , ATTR_XFER_DWORD | ATTR_XFER_D2H | ATTR_SUP_ADMIN_MODE);
    _RC_D(ABORT                         , NvmeCmd_Abort                   , ATTR_SUP_ADMIN_MODE);
    _RC_D(SET_FEATURE                   , NvmeCmd_SetFeatures             , ATTR_XFER_DWORD | ATTR_SUP_ADMIN_MODE);
    _RC_D(GET_FEATURE                   , NvmeCmd_GetFeatures             , ATTR_XFER_DWORD | ATTR_XFER_D2H | ATTR_SUP_ADMIN_MODE);
    _RC_D(ASYNCHRONOUS_EVENT_REQUEST    , NvmeCmd_AsynchronousEventRequest, ATTR_OVERLAPPED | ATTR_SUP_ADMIN_MODE);

#if CO_SUPPORT_NAMESPACE_MANAGEMENT
    _RC_D(NAMESPACE_MANAGEMENT          , NvmeCmd_NamespaceManagement    , ATTR_XFER_DWORD | ATTR_XFER_H2D | ATTR_WRITE_PROTECT | ATTR_SAN_INPROGRESS | ATTR_NOT_READY | ATTR_FMT_INPROGRESS);
    _RC_D(NAMESPACE_ATTACHMENT          , NvmeCmd_NamespaceAttachment    , ATTR_XFER_DWORD | ATTR_XFER_H2D | ATTR_SAN_INPROGRESS | ATTR_NOT_READY | ATTR_FMT_INPROGRESS);
#endif
#if CO_SUPPORT_FW_DOWNLOAD
    _RC_D(FIRMWARE_COMMIT               , NvmeCmd_FW_Commit              , ATTR_SUP_ADMIN_MODE | ATTR_SAN_INPROGRESS | ATTR_NOT_READY | ATTR_FMT_INPROGRESS);
    _RC_D(FIRMWARE_IMAGE_DOWNLOAD       , NvmeCmd_FW_Download            , ATTR_XFER_DWORD | ATTR_XFER_H2D | ATTR_SUP_ADMIN_MODE | ATTR_SAN_INPROGRESS | ATTR_FMT_INPROGRESS);
#endif
#if CO_SUPPORT_DEVICE_SELF_TEST
    _RC_D(DEVICE_SELF_TEST              , NvmeCmd_DeviceSelftest         , ATTR_SAN_INPROGRESS);
#endif
#if CO_SUPPORT_DIRECTIVES
    _RC_D(DIRECTIVE_SEND                , NvmeCmd_DirectiveSend          , ATTR_SAN_INPROGRESS | ATTR_FMT_INPROGRESS);
    _RC_D(DIRECTIVE_RECEIVE             , NvmeCmd_DirectiveReceive       , ATTR_XFER_DWORD | ATTR_XFER_D2H | ATTR_SAN_INPROGRESS | ATTR_FMT_INPROGRESS);
#endif
#if CO_SUPPORT_VIRTUALIZATION
    _RC_D(VIRTUALIZATION_MANAGEMENT     , NvmeCmd_Virtualization         , ATTR_SAN_INPROGRESS | ATTR_NOT_READY | ATTR_FMT_INPROGRESS);
#endif
#if CO_SUPPORT_NVME_MI
    _RC_D(NVME_MI_SEND                  , NvmeCmd_NvmeMiSend             , ATTR_XFER_DWORD | ATTR_XFER_H2D);
    _RC_D(NVME_MI_RECEIVE               , NvmeCmd_NvmeMiReceive          , ATTR_XFER_DWORD | ATTR_XFER_D2H);
#endif
#if CO_SUPPORT_FORMAT
    _RC_D(FORMAT_NVM                    , NvmeCmd_Format                 , ATTR_WRITE_PROTECT | ATTR_SUP_ADMIN_MODE | ATTR_SAN_INPROGRESS | ATTR_NOT_READY);
#endif
#if CO_SUPPORT_SECURITY
    _RC_D(SECURITY_SEND                 , NvmeCmd_SecuritySend           ,  ATTR_XFER_DWORD | ATTR_SAN_INPROGRESS | ATTR_FMT_INPROGRESS);
    _RC_D(SECURITY_RECEIVE              , NvmeCmd_SecurityReceive        ,  ATTR_XFER_DWORD | ATTR_SAN_INPROGRESS | ATTR_FMT_INPROGRESS);
#endif
#if CO_SUPPORT_SANITIZE
    _RC_D(SANITIZE                      , NvmeCmd_Sanitize               , ATTR_WRITE_PROTECT | ATTR_SUP_ADMIN_MODE | ATTR_NOT_READY);
#endif
#if CO_SUPPORT_GET_LBA_STATUS
    _RC_D(GET_LBA_STATUS                , NvmeCmd_GetLbaStatus           , ATTR_WRITE_PROTECT | ATTR_XFER_DWORD|ATTR_XFER_D2H | ATTR_FMT_INPROGRESS);
#endif
#if CO_SUPPORT_VENDORCMD
    #if CO_SUPPORT_SRS_KIOXIA_VUC
	_RC_D(VENDOR_SPECIFIC_NODATA        , NvmeCmd_KicVucNoData           , ATTR_SUP_ADMIN_MODE);
    _RC_D(VENDOR_SPECIFIC_H2DCMD        , NvmeCmd_KicVucH2D              , ATTR_XFER_DWORD|ATTR_XFER_H2D);
    _RC_D(VENDOR_SPECIFIC_D2HCMD        , NvmeCmd_KicVucD2H              , ATTR_XFER_DWORD|ATTR_XFER_D2H);
    #else
	_RC_D(VENDOR_SPECIFIC_NODATA        , NvmeCmd_VscNoData              , ATTR_SUP_ADMIN_MODE);
    _RC_D(VENDOR_SPECIFIC_H2DCMD        , NvmeCmd_VscWrite               , ATTR_XFER_DWORD|ATTR_XFER_H2D);
    _RC_D(VENDOR_SPECIFIC_D2HCMD        , NvmeCmd_VscRead                , ATTR_XFER_DWORD|ATTR_XFER_D2H);
    #endif
#endif
    #if (NVME_RECOVERY_ENABLE == ENABLE)
    _RC_D(RECOVERY                      , NvmeCmd_Recovery               , ATTR_SUP_ADMIN_MODE);
    #endif
    //ASSERT(i < NVME_ADMIN_CMD_TBL_SIZE);
}

void NvmeCmd_EnableRegisterNsMgrCmd(bool enable)
{
    NvmeCmdTbl_t* pHcmdTbl = &(sNvmeAdminCmdsMgr.sAdminCmdTbl[0]);

    if (enable)
    {
        _RC_D(NAMESPACE_MANAGEMENT          , NvmeCmd_NamespaceManagement,  ATTR_XFER_DWORD);
        _RC_D(NAMESPACE_ATTACHMENT          , NvmeCmd_NamespaceAttachment,  ATTR_XFER_DWORD);
    }
    else
    {
        _RC_D(NAMESPACE_MANAGEMENT          , NvmeCmd_Default,  0);
        _RC_D(NAMESPACE_ATTACHMENT          , NvmeCmd_Default,  0);
    }
}

uint32_t *NvmeCmd_GetWriteCacheBitmap(void)
{
    return &sNvmeAdminCmdsMgr.writeCacheEnBitmap[0];
}

bool NvmeCmd_GetWriteCacheInfo(uint32_t fid)
{
    if (fid < NUMBER_OF_HW_FUNC)
    {
        /*if (fid < 32)
        {
            return sNvmeAdminCmdsMgr.writeCacheEnBitmap[0] & BIT(fid);
        }
        else
        {
            return sNvmeAdminCmdsMgr.writeCacheEnBitmap[1] & BIT(fid - 32);
        }*/
        //currently write cache on/off only can control in function 0 due to HW design.
        return sNvmeAdminCmdsMgr.writeCacheEnBitmap[0] & BIT(0);
    }
    return false;
}

void NvmeAdminCmd_SetPrp(uint16_t hwAdminId, uint64_t prp1, uint64_t prp2)
{
    volatile NvmeHwAdmCmd_t* pHwAcmd = NULL;

    pHwAcmd = HalNvme_CsrmGetHwAdminCmdEntry(hwAdminId);
    ASSERT(pHwAcmd != NULL);

    pHwAcmd->PRP1_LO = GET_B31_00(prp1);
    pHwAcmd->PRP1_HI = GET_B63_32(prp1);
    pHwAcmd->PRP2_LO = GET_B31_00(prp2);
    pHwAcmd->PRP2_HI = GET_B63_32(prp2);
}

//-----------------------------------------------------------------------------
/**
    @brief check if I/O command is supported

    @param[in] pIpcEntry   pointer to Ipc status entry

    @return  none
**/
//-----------------------------------------------------------------------------
bool IsIoCommandSupported(uint32_t ioCmdOpcode)
{
    ASSERT(ioCmdOpcode < NVME_IO_CMD_TBL_SIZE);
    return (BA_TESTB_U32_L2M(sNvmeAdminCmdsMgr.sApIoCmdInUseBitmap, ioCmdOpcode) != 0);
}

//-----------------------------------------------------------------------------
/**
    @brief check if admin command is supported

    @param[in] adminCmdCode    admin command opc code

    @return  none
**/
//-----------------------------------------------------------------------------
bool IsAdminCommandSupported(uint32_t adminCmdCode)
{
    NvmeCmdTbl_t* pHcmdTbl = (NvmeCmdTbl_t*)(sNvmeAdminCmdsMgr.sAdminCmdTbl);
    bool isSupport = false;

    if ((pHcmdTbl[adminCmdCode].fptr != NvmeCmd_Default) && (pHcmdTbl[adminCmdCode].fptr != NULL))
    {
        isSupport = true;
    }

    return isSupport;
}

//-----------------------------------------------------------------------------
/**
    @ brief Decode parsed command from command parsed array

    @param[in] pParsedCmd     Parsed command info saved in the command parsed array

    @return    None
**/
//-----------------------------------------------------------------------------
static void DecodeCommand(void* pAdminCmd)
{
    HostAdminCmdCtx_t* pParsedCmd = (HostAdminCmdCtx_t*)pAdminCmd;
    NvmeAdminCmd_t* pFwAdCmd = (NvmeAdminCmd_t*)pParsedCmd->adminCmd.ADW;

    NvmeCmd_GetCommandHandlerDirect(sNvmeAdminCmdsMgr.sAdminCmdTbl, &pParsedCmd->ctx, pFwAdCmd->OPC, NVME_ADMIN_CMD_TBL_SIZE);

    if (pParsedCmd->ctx.error != cEcNoError)
    {
        Debug_Log(cLogNvme, cLogWarning,("[CMD ] Admin not support or invalid opCode\n"));
        return;
    }

    if (gIdleFlag) gIdleFlag = false;

    Debug_Log(cLogNvme, cLogDebug,("[CMD ] %s CID:%X OPC:%x\n", "AdCmd", pFwAdCmd->CID, pFwAdCmd->OPC));

    #if ((_TCG_ != TCG_NONE) && (TCG_ENABLE))
    pParsedCmd->ctx.error = NvmeCmd_TcgChkAdminCmd(pFwAdCmd);
    #endif

    if (smSrsVucInfo.operationMode == ADMIN_MODE)
    {
        Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s DW0:%X AdminMode Fail:%x\n", "AdCmd", pFwAdCmd->DW0, smDebugFeature.symbol));

        if (pParsedCmd->ctx.attr.b.adminMode == 0)
        {
            pParsedCmd->ctx.error = Nvme_MakeMediaErrorCode(cVendorSpecificC2, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }

#if CO_SUPPORT_NAMESPACE_WRITE_PROTECTION
    //TODO : Need to consider not namespace specific command case
    if(pFwAdCmd->NSID == 0xFFFFFFFF)
    {
        Debug_Log(cLogNvme, cLogInfo,("[CMD ] Global Namespace ID, Need to check write protect status indivisually\n"));
    }
    else if(NvmeCmd_IsNsWriteProtected(pFwAdCmd->NSID))
    {
        if (sNvmeAdminCmdsMgr.sAdminCmdTbl[pFwAdCmd->OPC].attr & ATTR_WRITE_PROTECT)
        {
            pParsedCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cNamespaceIsWriteProtected, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }
#endif

    if(gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
    {
        if(sNvmeAdminCmdsMgr.sAdminCmdTbl[pFwAdCmd->OPC].attr & ATTR_SAN_INPROGRESS)
        {
            pParsedCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
            return;
        }
    }

    if((gFormatBitMap != 0) || (gFormatCnt != 0))
    {
        if(sNvmeAdminCmdsMgr.sAdminCmdTbl[pFwAdCmd->OPC].attr & ATTR_FMT_INPROGRESS)
        {
            pParsedCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cFormatInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
            return;
        }
    }

    // Debug_Log(cLogHost, cLogAllLevels,("NvmeCmds ATTR|%X\n", pParsedCmd->ctx.attr.all));
    if (pParsedCmd->ctx.attr.all & ATTR_NSID)
    {
        NvmeCmds_ValidateNamespaceId(&pParsedCmd->ctx);
    }

    if ((pParsedCmd->ctx.attr.all & ATTR_LBA64) && (pParsedCmd->ctx.error == cEcNoError))
    {
        DecodeAdminLba64(&pParsedCmd->ctx);
    }
    //TODO : Check ATTR_XFER_DWORD and ATTR_XFER_BLOCK usage
    if ((pParsedCmd->ctx.attr.all & ATTR_XFER_DWORD) || (pParsedCmd->ctx.attr.all & ATTR_XFER_BLOCK))
    {
        uint16_t hwAdminSlot = HalNvme_DatmGetAvailableAdminCommandIndex();
        if (hwAdminSlot >= NUMBER_OF_HW_ADMIN_CMD)
        {
            //Add to pending list
            pParsedCmd->ctx.fptr = DecodeCommand;
            pParsedCmd->ctx.error = cEcOutOfResources;
            DlAddToTail(&sNvmeAdminCmdsMgr.adminPendingList, &pParsedCmd->ctx.entry);
            return;
        }
        // Debug_Log(cLogHost, cLogAllLevels,("%s admin slot = %X\n", __FUNCTION__, hwAdminSlot));

        pParsedCmd->ctx.cmdId &= ~INVALID_NVME_CID;
        pParsedCmd->ctx.cmdId |= (uint32_t)hwAdminSlot;
        HalNvme_DatmSetAdminCommandCiabm(hwAdminSlot);// Lock the bitmap for the admin command index
        NvmeAdminCmd_SetPrp(hwAdminSlot, pFwAdCmd->PRP1_SGL, pFwAdCmd->PRP2_SGL);
    }

    if (NVME_GET_FUNCTION_INDEX(pParsedCmd->ctx.cmdId)) // _nvmeIdentifyVF_OACS
    {
        if ((((pFwAdCmd->OPC == SECURITY_SEND)           || (pFwAdCmd->OPC == SECURITY_RECEIVE))     && !_nvmeIdentifyVF_OACS.SECURITY) ||
            (((pFwAdCmd->OPC == FIRMWARE_IMAGE_DOWNLOAD) || (pFwAdCmd->OPC == FIRMWARE_COMMIT))      && !_nvmeIdentifyVF_OACS.FW_DOWNLOAD)  ||
            (((pFwAdCmd->OPC == NAMESPACE_MANAGEMENT)    || (pFwAdCmd->OPC == NAMESPACE_ATTACHMENT)) && !_nvmeIdentifyVF_OACS.NAMESPACE_MA_AT) ||
            (((pFwAdCmd->OPC == DIRECTIVE_SEND)          || (pFwAdCmd->OPC == DIRECTIVE_RECEIVE))    && !_nvmeIdentifyVF_OACS.DIRECTIVES) ||
            (((pFwAdCmd->OPC == NVME_MI_SEND)            || (pFwAdCmd->OPC == NVME_MI_RECEIVE))      && !_nvmeIdentifyVF_OACS.NVME_MI) ||

             ((pFwAdCmd->OPC == DEVICE_SELF_TEST)          && !_nvmeIdentifyVF_OACS.DEVICE_ST) ||
             ((pFwAdCmd->OPC == VIRTUALIZATION_MANAGEMENT) && !_nvmeIdentifyVF_OACS.VIRTUALIZATION)
           )
        {
            pParsedCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }

    if (!CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone))
    {
        if (pParsedCmd->ctx.attr.all & ATTR_NOT_READY)
        {
            pParsedCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cNamespaceNotReady, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }

    if ((pFwAdCmd->FUSE != 0) || (pFwAdCmd->PSDT != 0))
    {
        Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s DW0:%X OPC:%X FUSE=%2X PSDT=%2X NSID=%X \n", "AdCmd",
            pFwAdCmd->DW0, pFwAdCmd->OPC, pFwAdCmd->FUSE, pFwAdCmd->PSDT, pFwAdCmd->NSID));
        pParsedCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
}

//-----------------------------------------------------------------------------
/**
    @ brief Nvme Command context one time init

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
IDS_CODE
void NvmeCmd_AdminCtxOneTimeInit(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);   // sriov
    //NvmeCmdId_t cmdId = ADMIN_MAX_CMD_CNT - 1;
    //HostAdminCmdCtx_t* pHostAdminCtx = NULL;
    // Initialize Context
    MEM_CLR((void*)sNvmeAdminCmdsMgr.sAdminCmdEntry, sizeof(IpcAdminCmdEntry_t) * NUMBER_OF_HW_ADMIN_CMD);
    DlInit(&(sNvmeAdminCmdsMgr.adminActList));
    DlInit(&(sNvmeAdminCmdsMgr.adminPendingList));
    DlInit(&(sNvmeAdminCmdsMgr.completePendingList));

    //init lbaf data structure for ns mgr
    sNvmeAdminCmdsMgr.writeCacheEnBitmap[0] = 0;
    sNvmeAdminCmdsMgr.writeCacheEnBitmap[1] = 0;
    NvmeCmd_InitNsMgr(true);
    if(pFwCfg->pcieFeatureSelect==cSriov){                              // sriov
        NvmeCmd_InitSriov(true);
    }else{
        NvmeCmd_InitSriov(false);
    }

    gHostAdminCmd = (HostAdminCmdCtx_t*)DDR_AllocBuffer("gHostAdminCmd", ADMIN_MAX_INT_CMD_CNT*sizeof(HostAdminCmdCtx_t), 8);
    MEM_CLR(gHostAdminCmd, ALIGN_CEIL(ADMIN_MAX_INT_CMD_CNT*sizeof(HostAdminCmdCtx_t), 8));

    //Preserve last cmdId for Trim cmd
    /*pHostAdminCtx = &gHostAdminCmd[cmdId];
    SetHcmdId(((HostCmd_t*)&pHostAdminCtx->ctx), cmdId);
    pHostAdminCtx->ctx.attr.b.xferDir = cXferH2d;
    pHostAdminCtx->ctx.attr.b.xferMode = cNvmeDwordTransferMode;
    pHostAdminCtx->ctx.attr.b.xferEoC   = cXferEocInvalid;

    HalNvme_DatmSetAdminCommandCiabm(cmdId);// Lock the bitmap for the admin command index
    pHostAdminCtx->ctx.error = cEcNoError;*/
}

IDS_CODE
bool NvmeCmd_IsNsWriteProtected(uint32_t nsid)
{
    if ((nsid <= SUP_NUM_OF_NAMESPACES) && (0 != nsid))
    {
        return (gNvmeIfMgr.NsMgr.ns[nsid - 1].NsAttr.enable);
    }

    return false;
}

IDS_CODE
bool NvmeCmd_IsNsMgrEnable(void)
{
    return sNvmeAdminCmdsMgr.enNsMgr;
}

IDS_CODE
bool Pcie_IsSriovEnable(void)
{
    return sNvmeAdminCmdsMgr.enSriov;
}

IDS_CODE
bool Pcie_IsVfEnable(void)
{
    return rPciePfX4.statusControl.b.SRIOV_VF_ENABLE;
}

IDS_CODE
void NvmeCmd_InitSriov(bool enable)
{
    sNvmeAdminCmdsMgr.enSriov = (enable) ? 1: 0;
}

IDS_CODE
void NvmeCmd_InitNsMgr(bool enable)
{
    sNvmeAdminCmdsMgr.enNsMgr = (enable) ? 1 : 0;
}

IDS_CODE
void NvmeCmd_EnableNsMgr(bool enable)
{
    uint32_t enValue = (enable) ? 1 : 0;
    uint32_t numberOfSupportFunction = Nvme_GetNumberOfSupportFunc();

    if (enValue != sNvmeAdminCmdsMgr.enNsMgr)
    {
        NvmeCmdfCmdCheckInfo_t checkInfo;

        Debug_Log(cLogHost, cLogInfo, ("preNsMgr(0x%X), curNsMgr(0x%X).\n", sNvmeAdminCmdsMgr.enNsMgr, enable));

        if (enable)
        {
            //delete ns
            Debug_Log(cLogHost, cLogInfo, ("Delete default ns\n"));
            gNvmeIfMgr.NsMgr.uNVMCap = gNvmeIfMgr.NsMgr.tNVMCap;
            gNvmeIfMgr.NsMgr.allocatedNsCnt = 0;

            for (uint32_t funIndex = 0; funIndex < numberOfSupportFunction; funIndex++)
            {
                HalNvme_ControllerSetNamespaceOwner(0, funIndex, false);
            }
            HalNvme_ControllerEnableNamespace(0, false);
        }
        else
        {
            //create ns
            Debug_Log(cLogHost, cLogInfo, ("Create default ns\n"));
            gNvmeIfMgr.NsMgr.uNVMCap = 0;
            gNvmeIfMgr.NsMgr.allocatedNsCnt = 1;
            NvmeCmd_CreateDefaultNs(gHostInfo.capacityInBytes);
            NvmeCmd_PresetDefaultNs();
        }

        checkInfo = HalNvme_CmdfGetCmdCheckInfo();
        checkInfo.b.NSOWNCheck = (enable) ? 1 : 0;
        HalNvme_CmdfEnableCmdCheck(checkInfo);
        NvmeCmd_EnableRegisterNsMgrCmd(enable);

        NvmeCmd_InitNsMgr(enable);
        UpdateIdentifyControllerData();
    }
}

IDS_CODE
void NvmeCmd_EnableSriov(bool enable)
{
    uint32_t enValue = (enable) ? 1 : 0;
    if (enValue != sNvmeAdminCmdsMgr.enSriov)
    {
        Debug_Log(cLogHost, cLogInfo, ("preSriov(0x%x), curSriov(0x%x).\n", sNvmeAdminCmdsMgr.enSriov, enable));
        NvmeCmd_InitSriov(enable);
        if (enable)
        {
            UpdateNextPcieFeatureSelect(cSriov);
        }
        else
        {
            UpdateNextPcieFeatureSelect(cSinglePf);
        }
    }
}
Error_t NvmeCmd_AdminComplete(HostAdminCmdCtx_t* pHostCmd, uint32_t cmdId, NvmeSdb_t *pSdb, Error_t cmdError)
{
    HostAdminCmdCtx_t* pParsedCmd = (HostAdminCmdCtx_t*)pHostCmd;
    NvmeAdminCmd_t*    pFwAdCmd   = (NvmeAdminCmd_t*)pParsedCmd->adminCmd.ADW;
    //if (cmdId != INVALID_NVME_CID)
    if ((cmdId & INVALID_NVME_CID) != INVALID_NVME_CID)
    {
        //release admin command id if the command have ATTR_XFER_DWORD attr
        HalNvme_ReleaseCommand(false, (cmdId & INVALID_NVME_CID));
    }

    if (pSdb != NULL)
    {
        Error_t result = cEcNoError;

#if 0
        IpcAdminCmdEntry_t ipcAdminCmdEntry;

        MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));

        ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
        {
         .hostCmdId = cmdId,
         .internalOnly     = 1,
         .internal.opc = cIpcOpcAdminMcq
        };
        MEM_COPY((void*)(&ipcAdminCmdEntry.internal.msg[0]), (void *)pSdb, sizeof(NvmeSdb_t));
        ipcAdminCmdEntry.internal.msg[4] = cmdError;

        result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
#else
        //Debug_Log(cLogHost, cLogAllLevels, ("Admin CMD comp |%d\n", cmdId));
        if ((pHostCmd != NULL) && (cmdError))
        {
            Debug_Log(cLogHost, cLogAllLevels, ("[CMD ] CmdErr:%x Id:%d ADW[0]:%X ADW[10]:%X\n", cmdError, cmdId,
                pHostCmd->adminCmd.ADW[0], pHostCmd->adminCmd.ADW[10]));
        }

        bool bTimeout = false;
        Mrvl_WaitUntil(((result = NvmeCmd_Complete(cmdId, pSdb, cmdError, false, false)) == cEcNoError), 10000 * 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogHost, cLogAllLevels, ("[ADMI] CPL timeout\n"));
            TRACELOG_RECORD_ERROR(cTrAdminCplTimeout,pSdb, 16);
        }
        else
        {
            TRACELOG_RECORD_INFO(cTrAdminCmdCompletion, pSdb, 16);
        }


        if (pHostCmd != NULL)
        {
            if ((pFwAdCmd->OPC != SANITIZE) || ((pFwAdCmd->OPC == SANITIZE) && (cmdError != cEcNoError))) BA_CLR_U32_L2M(gNvmeIfMgr.intCmdId, pHostCmd->intCmdId);

            BEGIN_CS
            {
                if (0 != gNvmeIfMgr.adminCmdCnt[pSdb->FID])
                {
                    gNvmeIfMgr.adminCmdCnt[pSdb->FID]--;
                    gADCmdCnt--;
                }
            }
            END_CS
        }

        #endif
        return result;
    }
    return cEcError;
}
//-----------------------------------------------------------------------------
/**
    @brief Process NVMe Admin command interrupt.

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
IDS_CODE void NvmeCmd_AdminCmdProcess(void)
{
    uint32_t centralCtrlModuleIntr;

    if ((gAdminIfMgr.perfReqCnt == 0) && (gAdminIfMgr.adminOverlapCnt == 0))
    {
        NvmeCmd_ProcessPendingList();
    }

        do
        {
            centralCtrlModuleIntr = HalNvme_CentralControlGetInterruptStatus(); // & NVME_ADMIN_CMD_INTR;
            // if (centralCtrlModuleIntr != 0)
            // {
            if((centralCtrlModuleIntr & (cNvmeIntrAdminXferDone /*| cNvmeIntrCsrmDtdFifo*/)))
            {
                HalNvme_CentralControlClearInterrupt(cNvmeIntrAdminXferDone);
                // D_PRINTF("NvmeCmd_AdminCmdProcess  Process Call Back Function\n");
                NvmeCmd_ProcessCommandTransferDone();
            }
            else
            {
                break;
            }
        } while (TRUE);
        if (gAdminIfMgr.adminOverlapCnt)
        {
            return;
        }


        if (rNvmeController.controller[0].CSTS.b.PP)
        {
            return;
        }
        if (gAdminIfMgr.perfReqCnt < 4)
        {
            #if FWIA_EN
            if (centralCtrlModuleIntr & cNvmeIntrAdminCmdQueue)
            #else
            if (centralCtrlModuleIntr & cNvmeIntrCsramNewAdminCmd)
            #endif
            {
                NvmeCmd_ProcessOneAdminCommand();
            }
        }
    // }
}

//-----------------------------------------------------------------------------
/**
    @ brief Process one admin command
                 Fetch the command from FW sram, parse the command and handle it

    @param[in]  None

    @return        None
**/
//-----------------------------------------------------------------------------
DTCM_CODE void NvmeCmd_ProcessOneAdminCommand(void)
{
    // 1. Fetch command
    HostAdminCmdCtx_t* pCmd = FetchAdminCommand();
    if (pCmd == NULL)
    {
        //Debug_Log(cLogHost, cLogAllLevels, ("fetch CMD NULL\n"));
        return;
    }

    // 2. Decode command
    DecodeCommand(pCmd);

    // 3. Handle command
    if (pCmd->ctx.error == cEcNoError)
    {
        pCmd->ctx.fptr(pCmd);
    }

    if (FWIA_EN)
    {
        HalNvme_FwiaUpdateCqReadPointer(gNvmeFwiaCq[cNvmeFwiaAdminCmdCq], sizeof(NvmeFwAdmCmd_t) / 4);
    }

    if (((!pCmd->ctx.attr.b.overlapped) || ((pCmd->ctx.error != cEcNoError) && (pCmd->ctx.error != cEcOutOfResources)))/*&&(pCmd->ctx.attr.b.rsrv!= 0xaa)*/)
    {
        NvmeCmd_AdminComplete(pCmd, pCmd->ctx.cmdId, &pCmd->sdb, pCmd->ctx.error);
        //MEM_FreeBuffer(pCmd);
        return;
    }
}

DTCM_CODE uint32_t NvmeCmd_SendIoDone2Host(IPCCHp2Ad_t* pMsg)
{
    uint32_t *pEntry;
    if((pEntry = HalIpcc_RequestProducerQueueEntry(gAdminIpccSqMgr[cAdHp_SqIoStatus], sizeof(uint32_t))) != NULL)
    {
        // Send Complete
        MsgTrimCmd_t *pTrim = (MsgTrimCmd_t *)pMsg;
        *pEntry = (pTrim->hdr.b.opCode | (NVME_GET_HOST_COMMAND_INDEX(pTrim->hostCmdId) << 8));
        // D_PRINTF("[AD2H]Trim|%d OP|%d\n", pTrim->hostCmdId, pTrim->hdr.b.opCode);
        HalIpcc_UpdateProducerQueueWrPtr(gAdminIpccSqMgr[cAdHp_SqIoStatus], sizeof(uint32_t));
        ADMIN_FREE_MSG(pMsg);
        return cEcNoError;
    }
    else
    {
        return cEcError;
    }
}
//-----------------------------------------------------------------------------
/**
    @brief Process one transfer done command in ATDBM or CSRM DTD FIFO.

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
DTCM_CODE void NvmeCmd_ProcessCommandTransferDone(void)
{
    uint16_t adminCommandIndex = GetAdminTransferDoneCommand();
    HostAdminCmdCtx_t* pHcmdQ;

    if (adminCommandIndex != INVALID_NVME_CID)
    {
        DlinkEntry_t* pEntry = NULL;

        // Check Io First
        if(ADMIN_CHK_XFER(adminCommandIndex))
        {
            IPCCHp2Ad_t* pMsg = ADMIN_GET_XFER_MSG(adminCommandIndex);
            // D_PRINTF("[AD] XD|%d Q|%d C|%d \n", adminCommandIndex, gAdminQcnt[cAdmQueueWait], gXferCount);

            if ((pMsg->hdr.b.opCode == cHostOpTrim) || (pMsg->hdr.b.opCode == cHostOpReWrite))
            {
                if ((gAdminQcnt[cAdmQueueXferDone]) || (NvmeCmd_SendIoDone2Host(pMsg) != cEcNoError)) ADMIN_PUSH_IPCC_QUEUE(cAdmQueueXferDone, ADMIN_MSG2INDEX(pMsg));
            }
            ADMIN_CLR_XFER_MSG(adminCommandIndex);
            //release admin command id if the command have ATTR_XFER_DWORD attr
            HalNvme_ReleaseCommand(false, adminCommandIndex);
        }
        else
        {
            DL_FOR_EACH(pEntry, &sNvmeAdminCmdsMgr.adminActList)
            //pEntry = (DlinkEntry_t*)DL_FIRST_ENTRY(&sNvmeAdminCmdsMgr.adminActList);  //test
            {
                if (pEntry != NULL)
                {
                    pHcmdQ = (HostAdminCmdCtx_t*)STR_PTR_FROM_MEMBER(pEntry, HostCmd_t, entry);
                    if ((pHcmdQ->ctx.cmdId & INVALID_NVME_CID) == adminCommandIndex)  //mark test
                    {
                        DlRemove(pEntry);
                        HandleAdminTransferDone(pHcmdQ);
                    }
                }
                else
                {
                    return;
                }
            }
        }
    }
}
//-----------------------------------------------------------------------------
/**
    @ brief Process one Pending command

    @param[in]  None

    @return        None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_ProcessPendingList(void)
{
    LinkHeadTail_t tmpList;
    DlinkEntry_t* pEntry;
    HostAdminCmdCtx_t *pAdminCmd = NULL;
    //TimerTick_t tick;

    BEGIN_CS
    if (DlIsEmpty(&sNvmeAdminCmdsMgr.adminPendingList))
    {
        END_CS
        return;
    }
    DlMove(&tmpList, &sNvmeAdminCmdsMgr.adminPendingList);
    END_CS

    while ((pEntry = (DlinkEntry_t*)DlPopFromHead(&tmpList)) != NULL)
    {
        pAdminCmd = (HostAdminCmdCtx_t*)STR_PTR_FROM_MEMBER(pEntry, HostCmd_t, entry);

        if (pAdminCmd->ctx.fptr != NULL)
        {
            /// Drop the Admin command of the Controller is reset.
            if (BA_TESTB_U32_L2M(gNvmeIfMgr.funcEnFlag, pAdminCmd->adminCmd.DW0.b.FID) && (0 != gNvmeIfMgr.adminCmdCnt[pAdminCmd->adminCmd.DW0.b.FID]))
            {
                BEGIN_CS
                gNvmeIfMgr.adminCmdCnt[pAdminCmd->adminCmd.DW0.b.FID]--;
                gADCmdCnt--;
                //MEM_FreeBuffer(pAdminCmd);
                END_CS
                return;
            }

            /// Decoding
            pAdminCmd->ctx.fptr(pAdminCmd);
            if (pAdminCmd->ctx.error == cEcNoError)
            {
                pAdminCmd->ctx.fptr(pAdminCmd);
                if ((!pAdminCmd->ctx.attr.b.overlapped) || ((pAdminCmd->ctx.error != cEcNoError) && (pAdminCmd->ctx.error != cEcOutOfResources)))
                {
                    NvmeCmd_AdminComplete(pAdminCmd ,pAdminCmd->ctx.cmdId, &pAdminCmd->sdb, pAdminCmd->ctx.error);
                    //MEM_FreeBuffer(pAdminCmd);
                    return;
                }
            }
            else
            {
                DlAddToTail(&sNvmeAdminCmdsMgr.adminPendingList, &pAdminCmd->ctx.entry);
            }
        }
    }
}


//-----------------------------------------------------------------------------
/**
    @ brief Admin Process Misc Event

    @param[in]  None

    @return        None
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeCmd_AdminHandleMiscEvent(void)
{
    if ((smDebugFeature.bootFinishBitMap == ALL_CPU_BOOT_FINISH) && (rNvmeController.controller[0].CSTS.b.RDY == TRUE) && (gSanitizeMgr.powerCycle == SANITIZE_PC_DETECT))
    {
        HostAdminCmdCtx_t* pAdminCmd = &gHostAdminCmd[NUMBER_OF_HW_ADMIN_CMD - 1];
        SanitizePowerCycleEvent(pAdminCmd);
    }

    // Todo Handle Timer Event
    if(gSanitizeMgr.timerTrigger)
    {
        Debug_Log(cLogCommon, cLogDebug, ("Sanitize Timer Event start\n"));
        HostAdminCmdCtx_t* pAdminCmd = &gHostAdminCmd[NUMBER_OF_HW_ADMIN_CMD - 1];
        UpdateSanitizeTimerEvent(pAdminCmd);
    }
}
//-----------------------------------------------------------------------------
/**
    @brief Get NVMe Command data block pointer for last command

    @param[in]  None

    @return        Command data block pointer for last command
**/
//-----------------------------------------------------------------------------
NvmeAdminCmd_t* NvmeCmd_GetAdminCmdPointer(void)
{
    return REINTERPRET_CAST(NvmeAdminCmd_t*, sNvmeAdminCmdsMgr.sFwAdminCmd->ADW);
}

/**
 * Validates the namespace ID of a command.
 * In case the namespace ID is invalid, the pHostCmd->error field will be updated accordingly.
 *
 * @param[in|out] pHostCmd    command to be validated
 */
void NvmeCmds_ValidateNamespaceId(HostCmd_t* pHostCmd)
{
    NvmeAdminCmd_t* pAdminCmd = NvmeCmd_GetAdminCmdPointer();

    //if ((((uint32_t)pAdminCmd->NSID - 1) >= gNvmeIfMgr.numberOfNamespaces) && ((pAdminCmd->NSID != (NVME_GLOBAL_NAMESPACE_ID & 0xFF)) || (pHostCmd->attr.all & ATTR_LBA64)))
    if ((((uint32_t)pAdminCmd->NSID - 1) >= NUMBER_OF_SUPPORTED_NS) && ((pAdminCmd->NSID != (NVME_GLOBAL_NAMESPACE_ID)) || (pHostCmd->attr.all & ATTR_LBA64)))
    {
        // Invalid namespace.
        pHostCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    //else if ((gNvmeIfMgr.ns[pAdminCmd->NSID - 1].status != cNvmeNamespaceStatusReady) && (pAdminCmd->NSID != (NVME_GLOBAL_NAMESPACE_ID & 0xFF)))
    //else if (pAdminCmd->NSID != NVME_GLOBAL_NAMESPACE_ID)
    {
        //pHostCmd->error = Nvme_MakeGenericCommandErrorCode(cNamespaceNotReady, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
}

void* NvmeDatasetLbaSorting(void* pBuffer, uint32_t entryCnt)
{
    NvmeIoDsmRangeDefinition_t    tempEntry;
    NvmeIoDsmRangeDefinition_t*   pDataset = (NvmeIoDsmRangeDefinition_t*)pBuffer;
    uint8_t         needSwap = TRUE;
    uint8_t         i,j;

    for (i = 0; (i < entryCnt - 1) && needSwap; i++)
    {
        needSwap = FALSE;
        for (j = 0; j < entryCnt - 1 - i; j++)
        {
            if (pDataset[j].startingLba > pDataset[j + 1].startingLba)
            {
                tempEntry = pDataset[i];
                pDataset[i] = pDataset[j];
                pDataset[j] = tempEntry;
                needSwap = TRUE;
            }
        }
    }
    return (void*)pDataset;
}

//-----------------------------------------------------------------------------
/**
 * @Brief Transfer whole data from or to host.
 *   - Non-streaming whole data transfer. (no bus disconnection)
 *
 * @param[in]       pHostCmd          host command queue pointer
 * @param[in|out]   pBuffer         buffer pointer to transfer (non-scattered buffer only)
 * @param[in]       xferCount       transfer count
 * @param[in]       sizeMode        size mode, the unit of xferCount
 * @param[in]       autoFreeBuffer  when true, deallocate the buffer before command completion
 * @param[in]       handlerFptr     transfer complete call-back, may be NULL

 * @return      N/A
  */
 //-----------------------------------------------------------------------------
static void TransferWholeData(HostAdminCmdCtx_t* pAdminCmd, void* pBuffer, uint32_t xferCount, uint32_t sizeMode, AutoFreeBuffer_t autoFreeBuffer, HcmdHandler_t handlerFptr)
{
    uint32_t centralCtrlModuleIntr;
    HostCmd_t* pHostCmd = &pAdminCmd->ctx;

    if (pHostCmd->attr.b.xferDir != cXferH2d && (pAdminCmd->miFlag))
    {
        // MI admin command flow
        if (sizeMode == cNvmeAdminDwordSizeMode)
            TransferMiResp(pAdminCmd, pBuffer, xferCount*sizeof(uint32_t));
        else
            TransferMiResp(pAdminCmd, pBuffer, xferCount);
        return;
    }

    if (!xferCount) return;



    DlAddToTail(&sNvmeAdminCmdsMgr.adminActList, &pAdminCmd->ctx.entry);

    Debug_Log(cLogCommon, cLogDebug, ("%s(pHostCmd=0x%x, pBuffer=0x%x, xferCount=0x%x %s, autoFreeBuffer=%d, handlerFptr=0x%x)\n",
              __FUNCTION__, pHostCmd, pBuffer, xferCount, (sizeMode ? "Bytes" : "DWs"), autoFreeBuffer, handlerFptr));

    pHostCmd->attr.b.overlapped     = true;
    pHostCmd->attr.b.autoFreeBuffer = cNoAutoFreeBuffer;
    pHostCmd->bufferStartAddr       = (uint32_t)pBuffer;

    SetHcmdHandler(pHostCmd, handlerFptr);

    XferRequest_t xferRequest = { .attr = (XferAttr_t) { .b = { .cmdId     = NVME_GET_HOST_COMMAND_INDEX(pHostCmd->cmdId),
                                                                .fid       = NVME_GET_FUNCTION_INDEX(pHostCmd->cmdId),
                                                                .direction = (pHostCmd->attr.b.xferDir == cXferH2d),
                                                                .mode      = pHostCmd->attr.b.xferMode,
                                                                .flowCtrl  = cXferFwll,
                                                                .sizeMode  = sizeMode} },
                                  .xferDoneParam  = (uint32_t)pHostCmd,
                                  .xferCount      = xferCount};

    xferRequest.bufDesc.bufferAddress = (uint32_t)HalCpu_GetAxiAddr((uint32_t)pBuffer);
    //xferRequest.bufDesc.ssdIndex = (uint16_t)(NVME_GET_HOST_COMMAND_INDEX(pHostCmd->cmdId) + cNumberOfSsd - NUMBER_OF_HW_ADMIN_CMD);  //SDK
	xferRequest.bufDesc.ssdIndex      = (uint16_t)gAdminCmdResMgr.cAdminSSDIdx;

    // Debug_Log(cLogCommon, cLogAllLevels, ("[ADMI]   TransferWholeData addr:%x Size|%x\n", xferRequest.bufDesc.bufferAddress, xferRequest.xferCount));

    // HostSsdMgr_SetSsdStartAddress(xferRequest.bufDesc.ssdIndex, HalCpu_GetAxiAddr((uint32_t)pBuffer));  //SDK

	NvmeSsd_t* pssdTbl = gAdminCmdResMgr.ssdTbl;
    pssdTbl[xferRequest.bufDesc.ssdIndex].startAddress = DATM_ADDRESS_FW2HW(xferRequest.bufDesc.bufferAddress);
    HalNvme_TransferAdminCmdData(&xferRequest);

    //wait specific command done (ex:Trim)

    if(pHostCmd->cmdId == ADMIN_MAX_CMD_CNT - 1)
    {
        do
        {

            #if (DEBUG_DSM_TIMING == ENABLE)
                Debug_Log(cLogCommon, cLogAllLevels, ("[TRIM] Stuck in while loop 0\n"));
            #endif

            centralCtrlModuleIntr = HalNvme_CentralControlGetInterruptStatus();
            if (centralCtrlModuleIntr != 0)
            {
                if(centralCtrlModuleIntr & (cNvmeIntrAdminXferDone | cNvmeIntrCsrmDtdFifo))
                {
                    #if (DEBUG_DSM_TIMING == ENABLE)
                        Debug_Log(cLogCommon, cLogAllLevels, ("[TRIM] Stuck in while loop 1\n"));
                    #endif
                    HalNvme_CentralControlClearInterrupt(cNvmeIntrAdminXferDone);
                    NvmeCmd_ProcessCommandTransferDone();
                    break;
                }
            }
        }while(TRUE);
    }
}

//-----------------------------------------------------------------------------
/**
 * @Brief Transfer Dword aligned whole data from or to host.
 *   - Non-streaming whole data transfer. (no bus disconnection)
 *
 * @param[in]       pHostCmd          host command queue pointer
 * @param[in|out]   pBuffer         buffer pointer to transfer (non-scattered buffer only)
 * @param[in]       xferCount       Dword aligned transfer count
 * @param[in]       autoFreeBuffer  when true, deallocate the buffer before command completion
 * @param[in]       handlerFptr     transfer complete call-back, may be NULL

 * @return      N/A
  */
 //-----------------------------------------------------------------------------
void NvmeCmd_TransferDwordAlignedWholeData(HostAdminCmdCtx_t* pAdminCmd, void* pBuffer, uint32_t xferCount, AutoFreeBuffer_t autoFreeBuffer, HcmdHandler_t handlerFptr)
{
    TransferWholeData(pAdminCmd, pBuffer, xferCount / sizeof(uint32_t), cNvmeAdminDwordSizeMode, autoFreeBuffer, handlerFptr);
}

//-----------------------------------------------------------------------------
/**
 * @Brief Transfer Non-Dword aligned whole data from or to host.
 *   - Non-streaming whole data transfer. (no bus disconnection)
 *
 * @param[in]       pHostCmd          host command queue pointer
 * @param[in|out]   pBuffer         buffer pointer to transfer (non-scattered buffer only)
 * @param[in]       xferCount       Non-Dword aligned transfer count
 * @param[in]       autoFreeBuffer  when true, deallocate the buffer before command completion
 * @param[in]       handlerFptr     transfer complete call-back, may be NULL

 * @return      N/A
  */
 //-----------------------------------------------------------------------------
void NvmeCmd_TransferNonDwordAlignedWholeData(HostAdminCmdCtx_t* pAdminCmd, void* pBuffer, uint32_t xferCount, AutoFreeBuffer_t autoFreeBuffer, HcmdHandler_t handlerFptr)
{
    TransferWholeData(pAdminCmd, pBuffer, xferCount, cNvmeAdminByteSizeMode, autoFreeBuffer, handlerFptr);
}

/**
 * Handles a data transfer completion for the specified command.
 *
 * @param[in ]  pHostCmd  command for which the data transfer completed
 */
void HandleAdminTransferDone(HostAdminCmdCtx_t* pHostCmd)
{
    // call transfer done callback function
    if (pHostCmd->ctx.fptr != NULL)
    {
        pHostCmd->ctx.fptr(pHostCmd);
    }

    if (pHostCmd->ctx.attr.b.xferEoC == cXferEocAfterNotification)
    {
        // Debug_Log(cLogHost, cLogAllLevels, ("Admin CMD XferDone comp |%u\n", pHostCmd->ctx.cmdId));
        NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);
    }
    //else
        //Debug_Log(cLogHost, cLogAllLevels, ("[Admin] Xfer Done\n"));

}

//-----------------------------------------------------------------------------
/**
    @brief Get Io cmd In use bitmap address
    This function is used to send sApIoCmdInUseBitmap array address to R8
    through IPC to sync up Io Cmd in Use Bitmap

    @param[in]  None

    @return     Io Cmd In Use Bitmap Addr
**/
//-----------------------------------------------------------------------------
void* NvmeCmd_GetIoCmdInUseBitmapAddr(void)
{
    return sNvmeAdminCmdsMgr.sApIoCmdInUseBitmap;
}

//-----------------------------------------------------------------------------
/** @breif  Push a command to admin pending list

    @param[in]  pEntry      command entry

    @return     void
**/
//-----------------------------------------------------------------------------
void NvmeCmd_PushAdminPendingList(DlinkEntry_t* pEntry)
{
    DlAddToTail(&sNvmeAdminCmdsMgr.adminPendingList, pEntry);
}

//-----------------------------------------------------------------------------
/** @breif  Push a command completion checking to pending list

    @param[in]  pEntry      command entry

    @return     void
**/
//-----------------------------------------------------------------------------
void NvmeCmd_PushCompletePendingList(DlinkEntry_t* pEntry)
{
    DlAddToTail(&sNvmeAdminCmdsMgr.completePendingList, pEntry);
}

//-----------------------------------------------------------------------------
/** @breif  Pop a command completion checking from pending list

    @param[in]  void

    @return     HostAdminCmdCtx_t*
**/
//-----------------------------------------------------------------------------
DRAM_CODE HostAdminCmdCtx_t* NvmeCmd_PopCompletePendingList(void)
{
    DlinkEntry_t* plistEntry;
    HostAdminCmdCtx_t *pAdminCmd = NULL;

    if (DlIsEmpty(&sNvmeAdminCmdsMgr.completePendingList))
    {
        return NULL;
    }

    plistEntry = (DlinkEntry_t*)DlPopFromHead(&sNvmeAdminCmdsMgr.completePendingList);
    if(plistEntry != NULL)
    {
        pAdminCmd = (HostAdminCmdCtx_t*)STR_PTR_FROM_MEMBER(plistEntry, HostCmd_t, entry);
    }

    return pAdminCmd;
}

/***********************************************************************************
* *                                                                                *
* Private Function Definitions *                                                   *
* *                                                                                *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @ brief Save Admin command ID info

    @param[in] pHcmdQ   host command

    @return None
**/
//-----------------------------------------------------------------------------
static void SaveAdminIdInfo(HostAdminCmdCtx_t* pHcmdQ)
{
    NvmeSdb_t *pSdb = &pHcmdQ->sdb;

    MEM_CLR((void *)pSdb, sizeof(NvmeSdb_t));
    pSdb->SQID = ((NvmeFwAdmCmdDw0_t)sNvmeAdminCmdsMgr.sFwAdminCmd->DW0).b.FQID;
    pSdb->FID = ((NvmeFwAdmCmdDw0_t)sNvmeAdminCmdsMgr.sFwAdminCmd->DW0).b.FID;
    pSdb->CID = HIGH16(sNvmeAdminCmdsMgr.sFwAdminCmd->ADW[0]);
    pSdb->PID = ((NvmeFwAdmCmdDw0_t)sNvmeAdminCmdsMgr.sFwAdminCmd->DW0).b.PID;
}

//-----------------------------------------------------------------------------
/**
    @ brief Fetch Admin command from FW Sram

    @param[in]  fetchMode   fetchFromTcm for normal flow
                            fetchFromFifo for dma error handle

    @return The command info pointer to sFwAdminCmd or sFwIoCmd based on the command type
**/
//-----------------------------------------------------------------------------
static HostAdminCmdCtx_t* FetchAdminCommand(void)
{
    NvmeCmdId_t cmdId;
    HostAdminCmdCtx_t* pHostAdminCtx = NULL;

    /// If no command is fetched, return false
    BEGIN_CS
    cmdId = Nvme_PopAdminCommand(&sNvmeAdminCmdsMgr.sFwAdminCmd);
    if (cmdId != INVALID_NVME_CID)
    {
        gNvmeIfMgr.adminCmdCnt[sNvmeAdminCmdsMgr.sFwAdminCmd->DW0.b.FID]++;
        gADCmdCnt++;
    }
    END_CS
    if (cmdId != INVALID_NVME_CID)
    {
        //Debug_Log(cLogHost, cLogInfo, ("Admin 0x%x 0x%x \n", sNvmeAdminCmdsMgr.sFwAdminCmd->ADW[0],
        //                                                     sNvmeAdminCmdsMgr.sFwAdminCmd->DW0));
        //Debug_DumpMemU32((uint32_t)sNvmeAdminCmdsMgr.sFwAdminCmd, sizeof(NvmeFwAdmCmd_t));

        /// Drop the Admin command of the Controller is reset.
        if (BA_TESTB_U32_L2M(gNvmeIfMgr.funcEnFlag, sNvmeAdminCmdsMgr.sFwAdminCmd->DW0.b.FID) && (0 != gNvmeIfMgr.adminCmdCnt[sNvmeAdminCmdsMgr.sFwAdminCmd->DW0.b.FID]))
        {
            BEGIN_CS
            if (FWIA_EN)
            {
                HalNvme_FwiaUpdateCqReadPointer(gNvmeFwiaCq[cNvmeFwiaAdminCmdCq], sizeof(NvmeFwAdmCmd_t)/4);
                gNvmeIfMgr.adminCmdCnt[sNvmeAdminCmdsMgr.sFwAdminCmd->DW0.b.FID]--;
                gADCmdCnt--;
            }
            END_CS
            return NULL;
        }
        uint32_t intCmdId;
        for (intCmdId = 0; intCmdId < ADMIN_MAX_INT_CMD_CNT; intCmdId++)
        {
            if (!BA_TESTB_U32_L2M(gNvmeIfMgr.intCmdId, intCmdId))
            //if (!((gNvmeIfMgr.intCmdId)[(intCmdId) / 32] & ((uint32_t)1 << ((intCmdId) % 32))))
            {
               BA_SET_U32_L2M(gNvmeIfMgr.intCmdId, intCmdId);
               break;
            }
        }
        //Debug_Log(cLogHost, cLogAllLevels, ("Admin CID 0x%X, intCmdId:%x\n", cmdId, intCmdId));
        ASSERT(intCmdId < ADMIN_MAX_INT_CMD_CNT);

        pHostAdminCtx = &gHostAdminCmd[intCmdId];
        MEM_CLR(pHostAdminCtx, sizeof(HostAdminCmdCtx_t));
        pHostAdminCtx->intCmdId = intCmdId;

        cmdId |= INVALID_NVME_CID;
        SetHcmdId(((HostCmd_t*)&pHostAdminCtx->ctx), cmdId);
        pHostAdminCtx->ctx.error = cEcNoError;

        /// Save admin id info
        SaveAdminIdInfo(pHostAdminCtx);
        /// Save admin command
        Mrvl_MemCopy(&pHostAdminCtx->adminCmd, (void*)sNvmeAdminCmdsMgr.sFwAdminCmd, sizeof(NvmeFwAdmCmd_t));
        TRACELOG_RECORD_INFO(cTrAdminCmdSubmission, &pHostAdminCtx->adminCmd, 64);
    }

    return pHostAdminCtx;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Namespace Table address
    This function is used to send Namespace Table address to R8
    through IPC to sync up Namespace settings

    @param[in]  None

    @return     Namespace Table Addr
**/
//-----------------------------------------------------------------------------
void* NvmeCmd_GetNsTableAddr(uint32_t nsid0)
{
    return &gNvmeIfMgr.NsMgr.ns[nsid0];
}

//-----------------------------------------------------------------------------
/**
    @brief Get a pending Transfer Done admin command Id

    @param[in]  None

    @return     admin command data transfer done command Index
**/
//-----------------------------------------------------------------------------
static ATTR_ALWAYS_INLINE uint16_t GetAdminTransferDoneCommand(void)
{
    /// Get a pending admin command id which is transferred.
    uint16_t adminCommandIndex = HalNvme_DatmGetAdminTransferDoneCommand();

    if (adminCommandIndex != INVALID_NVME_CID)
    {
        /// Clear admin transfer done bitmap in advance because it is level-triggered.
        HalNvme_DatmClearAdminTransferDoneBitmap(adminCommandIndex);
    }
    return adminCommandIndex;
}

//-----------------------------------------------------------------------------
/**
    @brief: NvmeCmd::Decode Admin command and parameters.

    @param[in]  pHostCmd     Host command queue pointer

    @param[out] None.
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DecodeAdminLba64(HostCmd_t* pHostCmd)
{
    NvmeAdminCmd_t* pNvmeAdminCmd = NvmeCmd_GetAdminCmdPointer();
    uint32_t        nsid0       = pNvmeAdminCmd->NSID - 1;

    if ((pHostCmd->xferEntry.nb == 0) && !(pHostCmd->attr.b.xferDir == cXferNone))    // check transfer size
    {
        pHostCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        Debug_Log(cLogHost, cLogWarning, ("NLB[%X] not support\n", pHostCmd->xferEntry.nb));
    }
    else if ((pNvmeAdminCmd->DW10 + pNvmeAdminCmd->DW12) >= HalNvme_GetNamespaceRange((uint16_t)nsid0))      // Check HLBA range
    {
        pHostCmd->error = Nvme_MakeGenericCommandErrorCode(cLbaOutOfRange, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    /*else if (pNvmeAdminCmd->EC)
    {
        {
            pHostCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);

            Debug_Log(cLogHost, cLogWarning, ("Some Errors happen, pCdb->EC=1\n"));
        }
    }*/
}

void NvmeCmd_AllocXferInfoBuff(void)
{
    uint32_t bufferSize = (2 * MBYTE) / (4 * KBYTE) * sizeof(uint64_t);

    gAdminCmdXferMgr.pAdminXferPRP2Buff = DDR_AllocBuffer("AdminXferPRP2Buff", bufferSize, 8);
    MEM_CLR((void *)gAdminCmdXferMgr.pAdminXferPRP2Buff, ALIGN_CEIL(bufferSize, 8));

    gAdminCmdXferMgr.pAdminXferInfo = (AdminDataTransferInfo_t *)DDR_AllocBuffer("AdminXferInfo", (sizeof(AdminDataTransferInfo_t) + 4), 8);
    MEM_CLR((void *)gAdminCmdXferMgr.pAdminXferInfo, ALIGN_CEIL((sizeof(AdminDataTransferInfo_t) + 4), 8));

    gAdminCmdXferMgr.pAdminXferLastBuff = DDR_AllocBuffer("AdminXferLastBuff", (sizeof(uint32_t) + 4), 8);
    MEM_CLR((void *)gAdminCmdXferMgr.pAdminXferLastBuff, ALIGN_CEIL(sizeof(uint32_t) + 4, 8));
}

#if 0
//-----------------------------------------------------------------------------
/**
    @brief notify pp core data transfer have been completed

    @param[in] cmdIndex        IO command command index in pp core
    @param[in] error           data transfer result
    @param[in] bufferAddress   allocate memory address in the pp core

    @return    Error code
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void AdminForIoDataTransferNotifyPpcore(uint32_t hostCmdId,Error_t error ,uint32_t bufferAddress)
{
    IpcAdminCmdEntry_t ipcAdminCmdEntry;

    MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .hostCmdId = hostCmdId,
        .internalOnly = 1,
        .internal.opc = cIpcOpcIoCmdDataTransferDone,
    };

    ipcAdminCmdEntry.internal.msg[0] = error;
    ipcAdminCmdEntry.internal.msg[1] = bufferAddress;

    HostAdmin_SendIpcMessage(cAdminC0IpcToPp, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
}

//-----------------------------------------------------------------------------
/**
    @brief data transfer doned callback

    @param[in] pHostCmd    command for which the data transfer completed

    @return    Error code
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void  AdminForIoDataTransferDone(HostAdminCmdCtx_t* pHostCmd)
{
    AdminForIoDataTransferInfo_t* pAdminForIoDataTransferInfo = (AdminForIoDataTransferInfo_t *)pHostCmd->xferInfo;

    Debug_Log(cLogHost, cLogDebug, ("hostcmdid=%d admincmdid=%d bufferaddress = 0x%x \n",
     pAdminForIoDataTransferInfo->hostCmdId,pHostCmd->ctx.cmdId, pAdminForIoDataTransferInfo->bufferAddress));

    AdminForIoDataTransferNotifyPpcore(pAdminForIoDataTransferInfo->hostCmdId,cEcNoError,pAdminForIoDataTransferInfo->bufferAddress);

    HalNvme_DatmReleaseAdminCommand(pHostCmd->ctx.cmdId);
    HalNvme_DatmClrAdminCommandCiabm(pHostCmd->ctx.cmdId);
    // MEM_FreeBuffer(pAdminForIoDataTransferInfo);
    // MEM_FreeBuffer(pHostCmd);
}

//-----------------------------------------------------------------------------
/**
    @brief process Io command data transfer data request from pp core

    @param[in] pEntry    IO command data transfer pp core data

    @return    N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void ProcessIoCmdDataTransferRequest(IpcIoDataTransferCmdEntry_t* pEntry)
{
    HostAdminCmdCtx_t* pHostAdminCtx = NULL;

    pHostAdminCtx = (HostAdminCmdCtx_t*)MEM_AllocBuffer(sizeof(HostAdminCmdCtx_t), 4);
    ASSERT(pHostAdminCtx != NULL);
    MEM_CLR((void *)pHostAdminCtx, sizeof(HostAdminCmdCtx_t));

    pHostAdminCtx->ctx.error = cEcNoError;

    AdminForIoDataTransferInfo_t* pAdminForIoDataTransferInfo = (AdminForIoDataTransferInfo_t *)MEM_AllocBuffer(sizeof(AdminForIoDataTransferInfo_t), 4);
    ASSERT(pAdminForIoDataTransferInfo != NULL);
    //xferinfo and cid record info transfered from pp core.
    pAdminForIoDataTransferInfo->bufferAddress = pEntry->bufferAddress;
    pAdminForIoDataTransferInfo->hostCmdId =  pEntry->hostCmdId;
    pHostAdminCtx->xferInfo = (void*)pAdminForIoDataTransferInfo;

    HostCmd_t* pHostCmd = &pHostAdminCtx->ctx;

    uint16_t hwAdminSlot = HalNvme_DatmGetAvailableAdminCommandIndex();
    if (hwAdminSlot >= NUMBER_OF_HW_ADMIN_CMD)
    {
        AdminForIoDataTransferNotifyPpcore(pEntry->hostCmdId,cEcOutOfResources,pEntry->bufferAddress);
        return;
    }

    Debug_Log(cLogHost, cLogDebug, ("hostcmdid=%d admincmdid=%d  bufferaddress = 0x%x funid =%d numberdword =%d PRP1_LO =0x%x PRP1_HI =0x%x\n",
     pEntry->hostCmdId,hwAdminSlot,pEntry->bufferAddress,pEntry->funId, pEntry->numberofDword,pEntry->Prp1Lo,pEntry->Prp1Hi));

    SetHcmdId(pHostCmd, ((pEntry->funId << cFunctionIndexShiftBit) | hwAdminSlot));
    HalNvme_DatmSetAdminCommandCiabm(hwAdminSlot);// Lock the bitmap for the admin command index

    pHostCmd->attr.b.xferEoC = cXferEocInvalid;
    pHostCmd->attr.b.xferDir = cXferD2h;

    volatile NvmeHwAdmCmd_t* pHwAdmCmd = HalNvme_CsrmGetHwAdminCmdEntry(hwAdminSlot);
    pHwAdmCmd->PRP1_LO = pEntry->Prp1Lo;
    pHwAdmCmd->PRP1_HI = pEntry->Prp1Hi;

    NvmeCmd_TransferDwordAlignedWholeData(pHostAdminCtx, (void*)pEntry->bufferAddress, pEntry->numberofDword * sizeof(uint32_t), cNoAutoFreeBuffer, (void*)&AdminForIoDataTransferDone);
}
#endif
