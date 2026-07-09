// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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

//=============================================================================
//
//! @file
//! @brief NVMe Command handler implementation
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "MemoryMapR8.h"
#include "MemIo.h"

#include "HalIpcc.h"
#include "HalTimer.h"
#include "HalNvme.h"
#include "HalNvmeCsrm.h"
#include "HalNvmeDatm.h"
#include "HalNvmeBsrm.h"
#include "HalNvmeFwia.h"
#include "HalNvmeController.h"
#include "HalMcod.h"

#include "Ipc.h"
#include "Host.h"
#include "DeviceDataFormat.h"
#include "SharedVarsSoc.h"
#include "Timer.h"

#include "NvmeStatusCodes.h"
#include "NvmeIoCommands.h"
#include "NvmeCmds.h"
#include "NvmeFetchCmd.h"
#include "NvmeFwia.h"
#include "NvmeMrq.h"
//#include "NvmeDirective.h"

#include "ProtocolProcessorIpc.h"
#include "Mcod.h"
#include "HostProtocol.h"
#include "HostIpc.h"
#include "HostCmd.h"
#include "Cache.h"
#include "FirmwareConfig.h"
#include "NvmeDirective.h"
#include "NvmeSanitize.h"
#include "HostMain.h"
#include "IdlePowerDown.h"
#include "RegCounterTimer.h"
#include "reclainUnitManager.h"
#include "BufMgr.h"
#include "SharedVarsApi.h"
#if (HOST_TRACELOG_ENABLE)
#include "TraceLogRecord.h"
#endif
#include "SysInfoInit.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
const uint32_t gSLaaBitMask[32] = {0xFFFFFFFF & CACHE_BMP_ALL_VALID, 0xFFFFFFFE & CACHE_BMP_ALL_VALID,
                                   0xFFFFFFFC & CACHE_BMP_ALL_VALID, 0xFFFFFFF8 & CACHE_BMP_ALL_VALID,
                                   0xFFFFFFF0 & CACHE_BMP_ALL_VALID, 0xFFFFFFE0 & CACHE_BMP_ALL_VALID,
                                   0xFFFFFFC0 & CACHE_BMP_ALL_VALID, 0xFFFFFF80 & CACHE_BMP_ALL_VALID,
                                   0xFFFFFF00 & CACHE_BMP_ALL_VALID, 0xFFFFFE00 & CACHE_BMP_ALL_VALID,
                                   0xFFFFFC00 & CACHE_BMP_ALL_VALID, 0xFFFFF800 & CACHE_BMP_ALL_VALID,
                                   0xFFFFF000 & CACHE_BMP_ALL_VALID, 0xFFFFE000 & CACHE_BMP_ALL_VALID,
                                   0xFFFFC000 & CACHE_BMP_ALL_VALID, 0xFFFF8000 & CACHE_BMP_ALL_VALID,
                                   0xFFFF0000 & CACHE_BMP_ALL_VALID, 0xFFFE0000 & CACHE_BMP_ALL_VALID,
                                   0xFFFC0000 & CACHE_BMP_ALL_VALID, 0xFFF80000 & CACHE_BMP_ALL_VALID,
                                   0xFFF00000 & CACHE_BMP_ALL_VALID, 0xFFE00000 & CACHE_BMP_ALL_VALID,
                                   0xFFC00000 & CACHE_BMP_ALL_VALID, 0xFF800000 & CACHE_BMP_ALL_VALID,
                                   0xFF000000 & CACHE_BMP_ALL_VALID, 0xFE000000 & CACHE_BMP_ALL_VALID,
                                   0xFC000000 & CACHE_BMP_ALL_VALID, 0xF8000000 & CACHE_BMP_ALL_VALID,
                                   0xF0000000 & CACHE_BMP_ALL_VALID, 0xE0000000 & CACHE_BMP_ALL_VALID,
                                   0xC0000000 & CACHE_BMP_ALL_VALID, 0x80000000 & CACHE_BMP_ALL_VALID};

const uint32_t gELaaBitMask[32] = {0x00000001 & CACHE_BMP_ALL_VALID, 0x00000003 & CACHE_BMP_ALL_VALID,
                                   0x00000007 & CACHE_BMP_ALL_VALID, 0x0000000F & CACHE_BMP_ALL_VALID,
                                   0x0000001F & CACHE_BMP_ALL_VALID, 0x0000003F & CACHE_BMP_ALL_VALID,
                                   0x0000007F & CACHE_BMP_ALL_VALID, 0x000000FF & CACHE_BMP_ALL_VALID,
                                   0x000001FF & CACHE_BMP_ALL_VALID, 0x000003FF & CACHE_BMP_ALL_VALID,
                                   0x000007FF & CACHE_BMP_ALL_VALID, 0x00000FFF & CACHE_BMP_ALL_VALID,
                                   0x00001FFF & CACHE_BMP_ALL_VALID, 0x00003FFF & CACHE_BMP_ALL_VALID,
                                   0x00007FFF & CACHE_BMP_ALL_VALID, 0x0000FFFF & CACHE_BMP_ALL_VALID,
                                   0x0001FFFF & CACHE_BMP_ALL_VALID, 0x0003FFFF & CACHE_BMP_ALL_VALID,
                                   0x0007FFFF & CACHE_BMP_ALL_VALID, 0x000FFFFF & CACHE_BMP_ALL_VALID,
                                   0x001FFFFF & CACHE_BMP_ALL_VALID, 0x003FFFFF & CACHE_BMP_ALL_VALID,
                                   0x007FFFFF & CACHE_BMP_ALL_VALID, 0x00FFFFFF & CACHE_BMP_ALL_VALID,
                                   0x01FFFFFF & CACHE_BMP_ALL_VALID, 0x03FFFFFF & CACHE_BMP_ALL_VALID,
                                   0x07FFFFFF & CACHE_BMP_ALL_VALID, 0x0FFFFFFF & CACHE_BMP_ALL_VALID,
                                   0x1FFFFFFF & CACHE_BMP_ALL_VALID, 0x3FFFFFFF & CACHE_BMP_ALL_VALID,
                                   0x7FFFFFFF & CACHE_BMP_ALL_VALID, 0xFFFFFFFF & CACHE_BMP_ALL_VALID};

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
/*--------------------------NVMe IO Command OP Code--------------------------*/
/// @brief Opcodes for I/O commands
#define NVM_FLUSH                                           0x00
#define NVM_WRITE                                           0x01
#define NVM_READ                                            0x02
#define NVM_WRITE_UNCORRECTABLE                             0x04
#define NVM_COMPARE                                         0x05
#define NVM_WRITE_ZEROES                                    0x08
#define NVM_DATA_SET_MANAGEMENT                             0x09
#define NVM_VERIFY                                          0x0C
#define NVM_RESERVATION_REGISTER                            0x0D
#define NVM_RESERVATION_REPORT                              0x0E
#define NVM_RESERVATION_ACQUIRE                             0x11
#define NVM_RESERVATION_RELEASE                             0x15

#define _RC_D(C, F, A)                                                                                  \
    {                                                                                                   \
        extern void F(void *pHostCmd);                                                                  \
        COMPILE_ASSERT(((uint16_t)C) < NVME_IO_CMD_TBL_SIZE, "command code is larger than table size"); \
        pHcmdTbl[C].cmdCode = (C);                                                                      \
        pHcmdTbl[C].attr = (uint16_t)(A);                                                               \
        pHcmdTbl[C].fptr = (HcmdHandler_t)(F);                                                          \
    }

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static void DecodeIoCommand(HostCmd_t *pHostCmd);
#if (TCG_ENABLE)
static Error_t TcgLockingRangeCheck(NvmeFwIoCmdFmtExt_t *pCmdInfo, HostCmd_t *pCmd);
#endif
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
NvmeIoCmdMgr_t sNvmeIoMgr;
FwiaCmdBufferEntry_t gHostFwiaCmdEntry[HOST_MAX_ACTIVATED_CMD_NUM] = {0};
NvmeNamespaceInfoReg_t gNvmeNsInfo[NVME_NUM_OF_NAMESPACES] = {0};
//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
extern HalFwQueueMgr_t *gNvmeFwiaCq[];
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
extern uint64_t LatencyMonTimer;
#endif
//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------
uint8_t GetLbafId(uint32_t nsid);
ATTR_ALWAYS_INLINE void NvmeCmd_SetupIoEntry(NvmeFwIoCmdFmtExt_t *pCmdInfo, NvmeCqFwIoCmdMode0Dw0_t cmdDw0, HostCmd_t *pCmd);

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Register NVMe I/O commands , setup supported commands and attributes

    @param[in]  None

    @return        None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_RegisterIo(void)
{
    uint32_t i;
    NvmeCmdTbl_t* pHcmdTbl = &(sNvmeIoMgr.sIoCmdTbl[0]);

    // At first, all commands are invalid
    for (i = 0; i < NVME_IO_CMD_TBL_SIZE; i++)
    {
        pHcmdTbl[i].fptr = NULL;
        pHcmdTbl[i].attr = 0;
    }

    // Set NVMe I/O command attribute and bind handler function (use direct mode for performance)
    _RC_D(NVM_FLUSH                 , NvmeCmd_Flush,    ATTR_EOC_MANUAL| ATTR_OVERLAPPED | ATTR_NSID);
    _RC_D(NVM_WRITE                 , NvmeCmd_Write,    ATTR_PERF_CMD | ((WRITE_CACHE == ON)? ATTR_EOC_IMMEDIATE : ATTR_EOC_MANUAL) |ATTR_XFER_H2D | ATTR_OVERLAPPED | ATTR_NSID | ATTR_WRITE_PROTECT);
    _RC_D(NVM_READ                  , NvmeCmd_Read,     ATTR_PERF_CMD | ATTR_EOC_IMMEDIATE | ATTR_OVERLAPPED | ATTR_XFER_D2H | ATTR_NSID);

#if CO_SUPPORT_WRITE_UNCORRECTABLE
    _RC_D(NVM_WRITE_UNCORRECTABLE   , NvmeCmd_WriteUncorrectable, ATTR_LBA64 | ATTR_NSID | ATTR_WRITE_PROTECT);
#endif

#if CO_SUPPORT_COMPARE
    _RC_D(NVM_COMPARE               , NvmeCmd_Default,  ATTR_XFER_H2D | ATTR_LBA64 | ATTR_NSID);
#endif

#if CO_SUPPORT_WRITE_ZEROES
    _RC_D(NVM_WRITE_ZEROES          , NvmeCmd_Default,  ATTR_LBA64 | ATTR_NSID | ATTR_OVERLAPPED | ATTR_XFER_NONE);
#endif

#if CO_SUPPORT_DATASET_MANAGEMENT
    _RC_D(NVM_DATA_SET_MANAGEMENT   , NvmeCmd_DatasetManagement,  ATTR_XFER_H2D | ATTR_XFER_DWORD | ATTR_NSID | ATTR_WRITE_PROTECT);
#endif

#if CO_SUPPORT_VERIFY
    _RC_D(NVM_VERIFY                , NvmeCmd_Verify,  ATTR_NSID | ATTR_EOC_MANUAL);
#endif

#if CO_SUPPORT_RESERVATIONS
    _RC_D(NVM_RESERVATION_REGISTER  , NvmeCmd_Default,  ATTR_NSID);
    _RC_D(NVM_RESERVATION_REPORT    , NvmeCmd_Default,  ATTR_NSID);
    _RC_D(NVM_RESERVATION_ACQUIRE   , NvmeCmd_Default,  ATTR_NSID);
    _RC_D(NVM_RESERVATION_RELEASE   , NvmeCmd_Default,  ATTR_NSID);
#endif
}

//-----------------------------------------------------------------------------
/**
    @brief Response supported I/O command bitmap from Protocol core to Admin Core

    @param[in]  unSynchronizedGroupBitmap    unSynchronized IO cmd Group Bitmap

    @return     None
**/
//-----------------------------------------------------------------------------
void ResponseSupportedIoCmdBitmap(IpcAdminCmdEntry_t *pIpcAdminCmdEntry)
{
    uint32_t ioCmdGroupBitmapNum = NVME_IO_CMD_TBL_SIZE / 32;

    // Get M7 Io cmd in use bitmap address in R8
    uint32_t m7IoCmdInUseBitmapAddr = *(uint32_t*)(&pIpcAdminCmdEntry->internal.msg[0]);
    // Fill M7 memory in R8 for sync up
    MEM_COPY((void*)m7IoCmdInUseBitmapAddr, (void*)sNvmeIoMgr.ioCmdInUseBmp, ioCmdGroupBitmapNum * sizeof(uint32_t));
}

//-----------------------------------------------------------------------------
/**
    @brief Dispatch the parsed command to appropriate command queue

    @param[out]  pEntry     parsed command entry

    @return                         true: dispatch success
                                    false: dispatch failed

**/
//-----------------------------------------------------------------------------
/*bool NvmeCmd_DispatchCommand(SlinkEntry_t *pEntry)
{
    uint32_t queueUserId;
    CmdXfer_t dpIpcFwEntry = (REINTERPRET_CAST(HostCmd_t*, pEntry))->xferEntry;

    //queueUserId = (cPpIpcIoReqToDp0) : (cPpIpcIoReqToDp1);
    //Dispatch Command to selected Ipc queue
    void* pIpcEntry = HalIpcc_RequestProducerQueueEntry(gPpIpccSqMgr[queueUserId], sizeof(IpcIoCmdEntry_t));
    if (cIpccQueueFull != pIpcEntry)
    {
        MEM_COPY(pIpcEntry, (void *)&dpIpcFwEntry, sizeof(IpcIoCmdEntry_t));
        //Update the write pointer
        HalIpcc_UpdateProducerQueueWrPtr(gPpIpccSqMgr[queueUserId], sizeof(IpcIoCmdEntry_t));
    }
    else
    {
        Debug_Log(cLogHost, cLogInfo, ("Find no avaliable IPC entry for dispatch I/O command for seleted DP-Core%d!\n", queueUserId));
    }
    return true;
}*/

/**
 * Validates the namespace ID of a command.
 * In case the namespace ID is invalid, the pHostCmd->error field will be updated accordingly.
 *
 * @param[in|out] pHostCmd    command to be validated
 */
void NvmeCmds_ValidateNamespaceId(HostCmd_t *pHostCmd)
{
}
//-----------------------------------------------------------------------------
/**
    @brief Get NVMe SRAM FW IO Command pointer for last command

    @param[in]  None

    @return     NVMe SRAM FW IO Command pointer for last command
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE NvmeFwIoCmdFmtExt_t *NvmeCmd_GetFwIoCmdPointer(void)
{
    return sNvmeIoMgr.sFwIoCmd;
}

//-----------------------------------------------------------------------------
/**
    @brief Get NVMe NS Management clear all namespace LBA Format

    @param[in]  None

**/
//-----------------------------------------------------------------------------
void NvmeCmd_ClrNsLbaf(void)
{
    for(uint8_t nsid0 = 0; nsid0 < SUP_NUM_OF_NAMESPACES; nsid0++)
    {
        sNvmeIoMgr.nsInfo.ns[nsid0].LBAF = 0xFF;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Init NVMe NS LBAF Information

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_InitNsLbaf(void)
{
    uint8_t bitpos = 0;
    //TODO Init namespace table from Admin
    MEM_CLR(&sNvmeIoMgr.nsInfo.ns[0], sizeof(NvmeNsMgrNamespace_t) * NVME_NUM_OF_NAMESPACES);
    sNvmeIoMgr.nsInfo.ns[0].LBAF = (0xF0 | DEFAULT_DEVICEDATA_FORMAT);
    sNvmeIoMgr.nsInfo.ns[0].Create = TRUE;
    sNvmeIoMgr.nsInfo.ns[0].Attach = TRUE;
    sNvmeIoMgr.nsInfo.ns[0].hau_shift = 0;//LOG2(_deviceDataFormatList[DEFAULT_DEVICEDATA_FORMAT].auRatio);
    sNvmeIoMgr.nsInfo.ns[0].cau_shift = LOG2(CAU_SIZE /_deviceDataFormatList[DEFAULT_DEVICEDATA_FORMAT].lbaDataSize);
    sNvmeIoMgr.nsInfo.ns[0].cau_mask = (CAU_SIZE/_deviceDataFormatList[DEFAULT_DEVICEDATA_FORMAT].lbaDataSize- 1);
    // MEM_COPY(&gNvmeNsInfo[0], (NvmeNamespaceInfoReg_t *)&rNvmeController.namespaceInfo[0], sizeof(NvmeNamespaceInfoReg_t) * NVME_NUM_OF_NAMESPACES);

    while (bitpos++ < (CAU_SIZE / _deviceDataFormatList[DEFAULT_DEVICEDATA_FORMAT].lbaDataSize))
    {
        sNvmeIoMgr.nsInfo.ns[0].cache_bmp |= BIT(bitpos);
    }
}

void NvmeCmd_InitNsAttr(void)
{
    MEM_CLR(&sNvmeIoMgr.nsInfo.ns[0].NsAttr, sizeof(NsAttr_t));
}

void NvmeCmd_InitIoMgr(void)
{
    MEM_CLR(&sNvmeIoMgr.fmtNsBmp, sizeof(uint32_t));
    sNvmeIoMgr.sstatus = SAN_STATUS_INIT;
}

void NvmeCmd_InitNsInfo(void)
{
    NvmeCmd_InitNsLbaf();
    NvmeCmd_InitNsAttr();
}

void NvmeCmd_InitIoInUseBmp(void)
{
    // Init ioCmd In Use Bitmap
    for (uint32_t opCode = 0; opCode < NVME_IO_CMD_TBL_SIZE; opCode++)
    {
        if ((sNvmeIoMgr.sIoCmdTbl[opCode].fptr != NvmeCmd_Default) && (sNvmeIoMgr.sIoCmdTbl[opCode].fptr != NULL))
        {
            BA_SET_U32_L2M(sNvmeIoMgr.ioCmdInUseBmp, opCode);
        }
    }
}


void NvmeCmd_UpdateNsInfo(IpcAdminCmdEntry_t* pIpcAdminCmdEntry)
{
    uint32_t nsid = pIpcAdminCmdEntry->internal.msg[0];
    NvmeNsMgrNamespace_t* m7NsTableAddr = (NvmeNsMgrNamespace_t *)(pIpcAdminCmdEntry->internal.msg[1]);

    if(nsid == 0xFFFFFFFF)
    {
        MEM_CLR(&(sNvmeIoMgr.nsInfo.ns[0]), sizeof(NvmeNsMgrNamespace_t) * NVME_NUM_OF_NAMESPACES);
        // MEM_CLR(&gNvmeNsInfo[0], sizeof(NvmeNamespaceInfoReg_t) * NVME_NUM_OF_NAMESPACES);
        // MEM_COPY(&gNvmeNsInfo[nsid], (NvmeNamespaceInfoReg_t *)&rNvmeController.namespaceInfo[nsid], sizeof(NvmeNamespaceInfoReg_t) * NVME_NUM_OF_NAMESPACES);
    }
    else
    {
        MEM_COPY(&(sNvmeIoMgr.nsInfo.ns[nsid]), m7NsTableAddr, sizeof(NvmeNsMgrNamespace_t));
        // MEM_COPY(&gNvmeNsInfo[nsid], (NvmeNamespaceInfoReg_t *)&rNvmeController.namespaceInfo[nsid], sizeof(NvmeNamespaceInfoReg_t));
    }

    Debug_Log(cLogHost, cLogInfo, ("Update NS INFO From IPC request, nsid(%d), lbaf(%d) hau_shift(%d)  Addr:%x.\n", nsid, sNvmeIoMgr.nsInfo.ns[nsid].LBAF, sNvmeIoMgr.nsInfo.ns[nsid].hau_shift, m7NsTableAddr));

    switch(pIpcAdminCmdEntry->internal.reqSubOpc)
    {
        case cNsMgrOpcClrAllNsLbaf:
        Debug_Log(cLogCommon, cLogDebug,("Clear all NS LBAFs.\n"));
        //Clear the NS LBAF
        NvmeCmd_ClrNsLbaf();
        break;

        default:
        break;

    }
}

void NvmeCmd_UpdateNsAttr(IpcAdminCmdEntry_t* pIpcAdminCmdEntry)
{
    uint32_t nsid = pIpcAdminCmdEntry->internal.msg[0];
    sNvmeIoMgr.nsInfo.ns[nsid].NsAttr.all = pIpcAdminCmdEntry->internal.msg[1];
    // MEM_COPY(&gNvmeNsInfo[nsid], (NvmeNamespaceInfoReg_t *)&rNvmeController.namespaceInfo[nsid], sizeof(NvmeNamespaceInfoReg_t));
}

ATTR_ALWAYS_INLINE bool NvmeCmd_IsNsWriteProtected(uint32_t nsid)
{
    if ((nsid <= SUP_NUM_OF_NAMESPACES) && (0 != nsid))
    {
        return (sNvmeIoMgr.nsInfo.ns[nsid - 1].NsAttr.enable);
    }
    return false;
}

uint32_t *NvmeCmd_GetWriteCacheBitmap(void)
{
    return &sNvmeIoMgr.writeCacheEnBitmap[0];
}

bool NvmeCmd_GetWriteCacheInfo(uint32_t fid)
{
    if (fid < NUMBER_OF_HW_FUNC)
    {
        /*if (fid < 32)
        {
            return sNvmeIoMgr.writeCacheEnBitmap[0] & BIT(fid);
        }
        else
        {
            return sNvmeIoMgr.writeCacheEnBitmap[1] & BIT(fid - 32);
        }*/
        // currently write cache on/off only can control in function 0 due to HW design.
        return sNvmeIoMgr.writeCacheEnBitmap[0] & BIT(0);
    }
    return false;
}

void NvmeCmd_InitNsMgr(bool enable)
{
    sNvmeIoMgr.nsInfo.enNsMgr = (enable) ? 1 : 0;
}

bool NvmeCmd_IsNsMgrEnable(void)
{
    return sNvmeIoMgr.nsInfo.enNsMgr;
}

void NvmeCmd_EnableNsMgr(bool enable)
{
    uint32_t enValue = (enable) ? 1 : 0;
    if (enValue != sNvmeIoMgr.nsInfo.enNsMgr)
    {
        Debug_Log(cLogHost, cLogInfo, ("Init NS MGR PP core (%X).\n", enable));
        NvmeCmd_InitNsMgr(enable);
    }
}
#if CO_SUPPORT_STREAM_DIRECTIVE
ATTR_ALWAYS_INLINE void Directive_WriteHandling(NvmeFwIoCmdFmtExt_t *pCmdInfo, HostCmd_t *pCmd)
{
    //TODO : Host need a Directive mgr
    uint8_t  cmfDtype = (pCmdInfo->DW12.all & CMDF_MASK_DTYPE) >> CMDF_SHIFT_DTYPE;
    uint16_t cmfDspec = (pCmdInfo->DW13.all & CMDF_MASK_DSPEC) >> CMDF_SHIFT_DSPEC;
    IpcIoCmdEntry_t *ioEntry = GetHcmdXferEntryPtr(pCmd);
    uint32_t directiveMode = gDirectiveMgr.directiveMode;

    Debug_Log(cLogHost, cLogDebug, ("[DRTV] cmdID|%d cmfDtype(%d) cmfDspec(%d)\n", pCmd->xferEntry.hostCmdId, cmfDtype, cmfDspec));

    switch(cmfDtype)
    {
        case DIRE_TYPE_NORMAL:
        {
            ioEntry->ioWt.dType = cmfDtype;
            ioEntry->ioWt.dspec = cmfDspec;
            ioEntry->ioWt.pstream = 0;
            ioEntry->ioWt.stream  = 0;
            return;
        }
    #if CO_SUPPORT_STREAM_DIRECTIVE
        case DIRE_TYPE_STREAMS:
        {
            uint8_t  streamx = SUP_NUM_OF_stream;
            uint32_t nsid0 = pCmdInfo->NSID - 1;
            uint32_t idx, sortIdx;

            /// Dtype = 0
            if ((cmfDtype == DIRE_TYPE_NORMAL) || (!cmfDspec) || (!gDirectiveMgr.streamInfo[nsid0].allocCnt))
            {
                ioEntry->ioWt.dspec = cmfDspec;

                if (gDirectiveMgr.streamInfo[nsid0].allocCnt)  //set feature 0xD4
                {
                    for (idx = 0; idx < gDirectiveMgr.streamInfo[nsid0].openCnt; idx++)
                    {
                        if (gDirectiveMgr.streamInfo[nsid0].idTable[idx] == gDirectiveMgr.defaultstream[nsid0])
                        {
                            ioEntry->ioWt.stream = gDirectiveMgr.streamInfo[nsid0].stream[idx];
                            break;
                        }
                    }
                }
                ioEntry->ioWt.dType    = DIRE_TYPE_STREAMS;
                return;

            }

            /// Dtype 1
            for (idx = 0; idx < gDirectiveMgr.streamInfo[nsid0].openCnt; idx++)
            {
                if (gDirectiveMgr.streamInfo[nsid0].idTable[idx] == cmfDspec)
                {
                    streamx = gDirectiveMgr.streamInfo[nsid0].stream[idx];

                    if (gDirectiveMgr.streamManage[streamx].pstream != cmfDspec%16)
                    {
                        gDirectiveMgr.streamManage[streamx].pstream = cmfDspec%16;
                    }
                    break;
                }
            }

            if (idx == gDirectiveMgr.streamInfo[nsid0].openCnt)
            {
                if (gDirectiveMgr.streamInfo[nsid0].openCnt < gDirectiveMgr.streamInfo[nsid0].allocCnt)
                {
                    for (idx = 0; idx < gDirectiveMgr.streamInfo[nsid0].openCnt; idx++)     // Lowlest ID need to be the first one
                    {
                        if (cmfDspec < gDirectiveMgr.streamInfo[nsid0].idTable[idx])
                        {
                            for (sortIdx = gDirectiveMgr.streamInfo[nsid0].openCnt; sortIdx > idx; sortIdx--)
                            {
                                gDirectiveMgr.streamInfo[nsid0].idTable[sortIdx]  = gDirectiveMgr.streamInfo[nsid0].idTable[(sortIdx - 1)];
                                gDirectiveMgr.streamInfo[nsid0].stream[sortIdx] = gDirectiveMgr.streamInfo[nsid0].stream[(sortIdx - 1)];
                            }
                            break;
                        }
                    }
                    streamx = (uint8_t)(FFS(~gDirectiveMgr.streamBmap));
                    BIT_SET(gDirectiveMgr.streamBmap, BIT(streamx));

                    gDirectiveMgr.streamInfo[nsid0].openCnt++;
                    gDirectiveMgr.streamInfo[nsid0].idTable[idx]    = cmfDspec;
                    gDirectiveMgr.streamInfo[nsid0].stream[idx]   = streamx;
                }
                else  // openCnt == allocCnt
                {
                    for (idx = 0; idx < gDirectiveMgr.streamInfo[nsid0].openCnt; idx++)     // Lowlest ID need to be the first one
                    {
                        if (cmfDspec < gDirectiveMgr.streamInfo[nsid0].idTable[idx])
                        {
                            break;
                        }
                    }
                    if (idx == gDirectiveMgr.streamInfo[nsid0].openCnt) idx--;
                    streamx = gDirectiveMgr.streamInfo[nsid0].stream[idx];

                    gDirectiveMgr.streamInfo[nsid0].idTable[idx] = cmfDspec;

                    // ioEntry->ioWt.pstream = gDirectiveMgr.streamManage[streamx].pstream;
                    ioEntry->ioWt.close = TRUE;
                }
                gDirectiveMgr.streamManage[streamx].attribute = pCmdInfo->NSID;
                gDirectiveMgr.streamManage[streamx].nsid      = pCmdInfo->NSID;
                gDirectiveMgr.streamManage[streamx].dspec     = cmfDspec;
                gDirectiveMgr.streamManage[streamx].pstream = cmfDspec%16;

                MEM_COPY(&smDirectiveMgr, &gDirectiveMgr, sizeof(NvmeDirectiveMgr_t));
            }
            ioEntry->ioWt.dType     = DIRE_TYPE_STREAMS;
            ioEntry->ioWt.stream  = streamx;
            ioEntry->ioWt.pstream = gDirectiveMgr.streamManage[streamx].pstream;
            return;
        }
    #endif
        default:
            pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
    }
}
#endif

void NvmeCmd_ProcessNonPerfCmd(NvmeFwIoCmdFmtExt_t *pCmdInfo, HostCmd_t *pCmd)
{
    uint32_t nsId = pCmdInfo->NSID;
    // uint32_t sLbaH = pCmdInfo->SLBA_HI_CDW11 - rNvmeController.namespaceInfo[nsId - 1].BLBAH;
    uint32_t sLbaH = pCmdInfo->SLBA_HI_CDW11 - gNvmeNsInfo[nsId - 1].BLBAH;
    uint64_t SLBA = MAKE_U64(sLbaH, pCmdInfo->SLBA_LO_CDW10);
    // uint32_t owner = HalNvme_ControllerGetNamespaceOwner(pCmdInfo->NSID - 1);
    // uint64_t nsze  = HalNvme_ControllerGetNamespaceSize(pCmdInfo->NSID - 1);
    uint32_t owner = gNvmeNsInfo[nsId - 1].Owner;
    uint64_t nsze  = gNvmeNsInfo[nsId - 1].NSZE;
    bool     checkType = TRUE;

    if (pCmd->attr.b.xferEoC == ATTR_EOC_MANUAL)
    {
        rNvmeHwIoCmd[pCmd->xferEntry.hostCmdId].dw0.b.CD = 1; //Change to MCQ..
    }

    switch(pCmdInfo->DW0.OPC)
    {
        case NVM_DATA_SET_MANAGEMENT:
        {
            if ((nsId == 0xffffffff) || (!nsId) || (nsId > SUP_NUM_OF_NAMESPACES))
            {
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
            if (!(owner & BIT(pCmdInfo->DW1.FID)))
            {
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
            if (NvmeCmd_IsNsWriteProtected(pCmdInfo->NSID))
            {
                if (sNvmeIoMgr.sIoCmdTbl[pCmdInfo->DW0.OPC].attr & ATTR_WRITE_PROTECT)
                {
                    pCmd->error = Nvme_MakeGenericCommandErrorCode(cNamespaceIsWriteProtected, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
            }
            if ((pCmdInfo->DW0.FUSE))
            {
                Debug_Log(cLogHost, cLogInfo,("[CMD] FUSH:%1x PSDT:%1x\n", pCmdInfo->DW0.FUSE, pCmdInfo->DW1.PSDT));
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }

            #if (TCG_ENABLE)
            if (gTcgStatus & TCG_ACTIVATED)
            {
                if (TcgLockingRangeCheck(pCmdInfo,NULL))
                {
                    Debug_Log(cLogTcg, cLogInfo, ("[TCG] OPC|%d, nsid0|%d, lock LBA|%x %x len|%x\n\n", pCmdInfo->DW0.OPC, pCmdInfo->NSID - 1, pCmdInfo->SLBA_HI_CDW11, pCmdInfo->SLBA_LO_CDW10, pCmdInfo->DW4.NLB));
                    pCmd->error = Nvme_MakeMediaErrorCode(cAccessDenied, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
            }
            #endif

            pCmd->xferEntry.opCode                  = cHostOpTrim;
            pCmd->miscInfo.ioTrim.trimInfo.dw10.all = pCmdInfo->SLBA_LO_CDW10;
            pCmd->miscInfo.ioTrim.trimInfo.dw11.all = pCmdInfo->SLBA_HI_CDW11;
            pCmd->xferEntry.nsId = pCmdInfo->NSID - 1;
            pCmd->xferEntry.dataFormat = rNvmeHwIoCmd[pCmd->xferEntry.hostCmdId].dw0.b.LBAF;
            break;
        }

        case NVM_FLUSH:
        {
            #if CO_SUPPORT_PLACEMENT_DIRECTIVE
            uint16_t directiveMode = gDirectiveMgr.directiveMode;
            uint16_t cmfDtype  = pCmdInfo->DW12.DTYPE;
            Dspec_t  cmfDspec  = {.all = pCmdInfo->DW13.DSPEC};
            #endif
            uint16_t nsid0     = nsId - 1;
            uint32_t plmtID = 0, cnt = 0;

            if ((pCmdInfo->DW0.FUSE) || (pCmdInfo->DW1.PSDT == 3))
            {
                Debug_Log(cLogHost, cLogInfo,("[CMD] FUSH:%1x PSDT:%1x\n", pCmdInfo->DW0.FUSE, pCmdInfo->DW1.PSDT));
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
            if (nsId != 0xffffffff)
            {
                if ((!pCmdInfo->NSID) || ((pCmdInfo->NSID > SUP_NUM_OF_NAMESPACES)))
                {
                    pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                else if (!(owner & BIT(pCmdInfo->DW1.FID)))
                {
                    pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
            }

            // Case 1: All Flush
            #if CO_SUPPORT_PLACEMENT_DIRECTIVE
            if (nsId == 0xffffffff || cmfDtype != directiveMode)
            #else
            if (nsId == 0xffffffff)
            #endif
            {
                for (uint8_t i = 1; i <= SUP_NUM_OF_NAMESPACES; i++)
                {
                    if ((HalNvme_ControllerGetNamespaceOwner(i - 1) & BIT(pCmdInfo->DW1.FID)))
                    {
                        break;
                    }
                    if (i == SUP_NUM_OF_NAMESPACES)
                    {
                        pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                        return;
                    }
                }

                #if (CO_SUPPORT_STREAM_DIRECTIVE)
                switch (directiveMode)
                {
                    case DIRE_TYPE_NORMAL:
                        plmtID = PLMTID(CURR_PLMT_PU_ID, HOST_STREAM_ID_TODO);
                        cnt    = 1;
                        break;

                    case DIRE_TYPE_STREAMS:
                        plmtID = PLMTID(CURR_PLMT_PU_ID, HOST_STREAM_ID_TODO);
                        cnt    = MAX_STREAM_NUM;
                        break;
                    default:
                        ASSERT(FALSE);
                }
                #else
                plmtID = PLMTID(CURR_PLMT_PU_ID, HOST_STREAM_ID_START);
                cnt    = NORMAL_STREAM_COUNT;
                #endif
            }
            // Case 2: cmfDtype and directiveMode are Match
            else
            {
                #if (CO_SUPPORT_STREAM_DIRECTIVE)
                switch (directiveMode)
                {
                    case DIRE_TYPE_NORMAL:
                        plmtID = PLMTID(CURR_PLMT_PU_ID, HOST_STREAM_ID_TODO);
                        cnt    = 1;
                    case DIRE_TYPE_STREAMS:
                        {
                            uint32_t idx = 0, streamx = 0;
                            uint32_t openCnt = gDirectiveMgr.streamInfo[nsid0].openCnt;
                            for (idx = 0; idx < openCnt; idx++)
                            {
                                if (gDirectiveMgr.streamInfo[nsid0].idTable[idx] == cmfDspec.all)
                                {
                                    streamx = gDirectiveMgr.streamInfo[nsid0].stream[idx];
                                    plmtID = PLMTID(SRU_PU_ID, streamx);
                                    cnt    = 1;
                                    break;
                                }
                            }
                            if (idx == openCnt)
                            {
                                plmtID = PLMTID(SRU_PU_ID, 0);
                                cnt    = MAX_STREAM_NUM;
                            }
                            break;
                        }

                    default:
                        ASSERT(FALSE);
                }
                #else

                uint32_t stream, lbaf = sNvmeIoMgr.nsInfo.ns[nsid0].LBAF;

                if ((lbaf == cDeviceDataFormatHost512B) || (lbaf == cDeviceDataFormatHost4K))
                {
                    stream = 0;
                }
                else if (lbaf == cDeviceDataFormatHost4KMeta8B)
                {
                    stream = 1;
                }
                else if ((lbaf == cDeviceDataFormatHost512BMeta8B) || (lbaf == cDeviceDataFormatHost4KMeta64B))
                {
                    stream = 2;
                }

                plmtID = PLMTID(CURR_PLMT_PU_ID, stream);
                cnt    = 1;
                #endif
            }
            // MEM_CLR(&pCmd->xferEntry.ioFlush, sizeof(pCmd->xferEntry.ioFlush));

            pCmd->xferEntry.ioFlush.plmtID  = plmtID;
            pCmd->xferEntry.ioFlush.cnt     = cnt;

            Debug_Log(cLogHostFlush, cLogInfo,("[F] NonPerfCmd plmtID|%d cnt|%d\n", plmtID, cnt));
            break;
        }

        case NVM_WRITE_UNCORRECTABLE :
        {
            if (pCmdInfo->DW1.PSDT == 3)
            {
                Debug_Log(cLogHost, cLogInfo,("[CMD] FUSH:%1x PSDT:%1x\n", pCmdInfo->DW0.FUSE, pCmdInfo->DW1.PSDT));
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }

            if ((nsId == 0xffffffff) || (!pCmdInfo->NSID) || (pCmdInfo->NSID > SUP_NUM_OF_NAMESPACES))
            {
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
            else if (!(owner & BIT(pCmdInfo->DW1.FID)))
            {
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }

            if (NvmeCmd_IsNsWriteProtected(pCmdInfo->NSID))
            {
                if (sNvmeIoMgr.sIoCmdTbl[pCmdInfo->DW0.OPC].attr & ATTR_WRITE_PROTECT)
                {
                    pCmd->error = Nvme_MakeGenericCommandErrorCode(cNamespaceIsWriteProtected, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
            }

            pCmd->miscInfo.dw[0] = LOW32(SLBA);
            pCmd->miscInfo.dw[1] = HIGH32(SLBA);
            pCmd->totalNlb = pCmdInfo->DW12.NLB+1;
            pCmd->xferEntry.nsId = pCmdInfo->NSID-1;
            if (((SLBA + pCmd->totalNlb) > nsze) || (SLBA >= nsze))
            {
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cLbaOutOfRange, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }

            #if (CO_SUPPORT_WUNC_SIZE)
            if (pCmd->totalNlb > (HOST_MDTS >> (sNvmeIoMgr.nsInfo.ns[pCmd->xferEntry.nsId].cau_shift? 9:12)))
            {
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
            #endif

            if (pCmdInfo->DW0.FUSE)
            {
                Debug_Log(cLogHost, cLogInfo,("[CMD] FUSH:%1x PSDT:%1x\n", pCmdInfo->DW0.FUSE, pCmdInfo->DW1.PSDT));
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }

            #if (TCG_ENABLE)
            if (gTcgStatus & TCG_ACTIVATED)
            {
                if (TcgLockingRangeCheck(pCmdInfo, NULL))
                {
                    Debug_Log(cLogTcg, cLogInfo, ("[TCG] OPC|%d, nsid0|%d, lock LBA|%x %x len|%x\n\n", pCmdInfo->DW0.OPC, pCmdInfo->NSID - 1, pCmdInfo->SLBA_HI_CDW11, pCmdInfo->SLBA_LO_CDW10, pCmdInfo->DW4.NLB));
                    pCmd->error = Nvme_MakeMediaErrorCode(cAccessDenied, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
            }
            #endif

            break;
        }
        case NVM_VERIFY:
        {
            if ((nsId == 0xffffffff) || (!pCmdInfo->NSID) || (pCmdInfo->NSID > SUP_NUM_OF_NAMESPACES))
            {
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
            else if (!(owner & BIT(pCmdInfo->DW1.FID)))
            {
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }

            if (((SLBA + pCmdInfo->DW12.NLB+1) > nsze) || (SLBA >= nsze))
            {
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cLbaOutOfRange, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }

            #if (CO_SUPPORT_VERIFY_SIZE)
            if ((pCmdInfo->DW12.NLB+1) > (HOST_MDTS >> (sNvmeIoMgr.nsInfo.ns[pCmd->xferEntry.nsId].cau_shift? 9:12)))
            {
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
            #endif

            if (pCmdInfo->DW0.FUSE)
            {
                Debug_Log(cLogHost, cLogInfo,("[CMD] FUSH:%1x PSDT:%1x\n", pCmdInfo->DW0.FUSE, pCmdInfo->DW1.PSDT));
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }

            Host_ChkVerifyInfo(pCmdInfo, pCmd, nsId);

            if(pCmd->error == cEcNoError)
            {
                NvmeCqFwIoCmdMode0Dw0_t cmdDw0 = pCmdInfo->DW0;

                NvmeCmd_SetupIoEntry(pCmdInfo, cmdDw0, pCmd);
                pCmd->xferEntry.opCode = cMcVerify;
                pCmd->miscInfo.ioVerify.verifyInfo.ILBRT     = pCmdInfo->ILBRT;
                pCmd->miscInfo.ioVerify.verifyInfo.ELBAT.all = pCmdInfo->DW15.all;
            }

            checkType = FALSE;
            break;
        }
        
        #if CO_SUPPORT_WRITE_ZEROES
        #if (TCG_ENABLE)
        case NVM_WRITE_ZEROES:
        {
            if (gTcgStatus & TCG_ACTIVATED)
            {
                if (TcgLockingRangeCheck(pCmdInfo, NULL))
                {
                    Debug_Log(cLogTcg, cLogInfo, ("[TCG] OPC|%d, nsid0|%d, lock LBA|%x %x len|%x\n\n", pCmdInfo->DW0.OPC, pCmdInfo->NSID - 1, pCmdInfo->SLBA_HI_CDW11, pCmdInfo->SLBA_LO_CDW10, pCmdInfo->DW4.NLB));
                    pCmd->error = Nvme_MakeMediaErrorCode(cAccessDenied, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
            }
            break;
        }
        #endif
        #endif
        
        default:
            Debug_Log(cLogHost, cLogInfo, ("Invalid Non Perf Cmd OP Code:%x\n", pCmdInfo->DW0.OPC));
            break;
    }

    #if (SUPPORT_READ_ONLY_MODE)
    if ((gReadOnlyMode) && (checkType))
    {
        if (smReadOnly == FALSE)
        {
            gReadOnlyMode = FALSE;
            Debug_Log(cLogCommon, cLogInfo, ("[HOST] Disable Read only mode\n"));
        }
        else
        {
            pCmd->error = Nvme_MakeMediaErrorCode(cVendorSpecificC0, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
    }
    #endif
}


//-----------------------------------------------------------------------------
/**
    @brief Get NVMe NS attribute pointer for update NS attribute

    @param[in]  None

    @return     NVMe NS attribute pointer
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void NvmeCmd_SetupIoEntry(NvmeFwIoCmdFmtExt_t *pCmdInfo, NvmeCqFwIoCmdMode0Dw0_t cmdDw0, HostCmd_t *pCmd)
{
    uint64_t HcmdLba;
    uint32_t HcmdNb, nsId = pCmdInfo->NSID;
    NvmeHwIoCmdDw0_t HwCmdDw0;
    // NvmeNamespaceBaseLba_t* pBlba = (NvmeNamespaceBaseLba_t *)(&HcmdLba);
    HwCmdDw0.all = rNvmeHwIoCmd[cmdDw0.CID].dw0.all;
    #if (METADATA_FUNC_SUPPORT == TRUE)
        uint32_t lbaf_Idx = HwCmdDw0.b.LBAF;   // so that lbafmt can easily change by tool
    #else
        uint32_t lbaf_Idx = GetLbafId(nsId);
    #endif

    uint32_t nsid0    = nsId - 1;
    uint32_t cauShift = sNvmeIoMgr.nsInfo.ns[nsid0].cau_shift, prinfo;
    IpcIoCmdEntry_t *ioEntry = GetHcmdXferEntryPtr(pCmd);
    uint32_t pi       = HwCmdDw0.b.PI;
    uint32_t uncflag  = gUnctSyncFlag[nsid0];
    /*-------------------------------------------------------------------------
    Used LBAF 512B/4K to calculate LAA, LAA count, StartBmp, EndBmp..
    --------------------------------------------------------------------------*/
    HcmdLba = MAKE_U64(pCmdInfo->SLBA_HI_CDW11, pCmdInfo->SLBA_LO_CDW10);
    HcmdNb  = (pCmdInfo->DW4.NLB + 1);


    pCmd->attr.b.type = (uint16_t)pCmdInfo->DW1.CT;

    if (cmdDw0.OPC == NVM_WRITE)
    {
        prinfo = pCmdInfo->DW12.PRINFO;


        if (NvmeCmd_IsNsWriteProtected(nsId))
        {
            if (sNvmeIoMgr.sIoCmdTbl[cmdDw0.OPC].attr & ATTR_WRITE_PROTECT)
            {
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cNamespaceIsWriteProtected, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
        }
        else if ((cmdDw0.FUSE) || (pCmdInfo->DW13.DSM.Access_Freq >= 7))
        {
            pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
        // LBAF : 512B
        // TODO: need testing when E2e flow ready!!
        //if (sNvmeIoMgr.nsInfo.ns[nsid0].cau_shift == 3) // LBAF 512B
        if (cauShift == 3)
        {
            uint32_t lba_end, sLaaofst, eLaaofst, laa, totalNlb;

            laa                     = (uint32_t)(HcmdLba >> 3);
            ioEntry->laa            = laa;
            ioEntry->ioWt.lbaNb     = HcmdNb;
            sLaaofst                = HcmdLba & 7;
            lba_end                 = (sLaaofst + HcmdNb) & 7;
            eLaaofst                = (lba_end == 0) ? 0 : (8 - lba_end);
            totalNlb                = ((HcmdLba + HcmdNb + 7) >> cauShift) - laa;
            ioEntry->ioWt.sLaaofst  = sLaaofst;
            ioEntry->ioWt.eLaaofst  = eLaaofst;
            ioEntry->totalNlb       = totalNlb;
            ioEntry->nb             = totalNlb;
            if ((sLaaofst == 0) && (eLaaofst == 0) && (totalNlb == 1))
            {
                ioEntry->rand4k = 1;
            }
            else
            {
                ioEntry->rand4k = 0;
            }
        }
        else
        {
            ioEntry->laa           = U64_TO_U32_L(HcmdLba);
            ioEntry->totalNlb      = HcmdNb;

            ioEntry->ioWt.lbaNb    = HcmdNb;
            ioEntry->ioWt.sLaaofst = 0;
            ioEntry->ioWt.eLaaofst = 0;
            ioEntry->nb            = HcmdNb;

            // Need to decide Puid information
            #if (CO_SUPPORT_STREAM_DIRECTIVE)
            ioEntry->ioWt.dspec    = pCmdInfo->DW13.DSPEC;
            #endif
            if (HcmdNb == 1)
            {
                ioEntry->rand4k = 1;
            }
            else
            {
                ioEntry->rand4k = 0;
            }
        }

        ioEntry->fua  = pCmdInfo->DW4.FUA;

        if ((lbaf_Idx == cDeviceDataFormatHost512B) || (lbaf_Idx == cDeviceDataFormatHost4K))
        {
            ioEntry->ioWt.stream = HOST_STREAM_ID_4K;
        }
        else if (lbaf_Idx == cDeviceDataFormatHost4KMeta8B)
        {
            ioEntry->ioWt.stream = HOST_STREAM_ID_4K8;
        }
        else if ((lbaf_Idx == cDeviceDataFormatHost512BMeta8B) || (lbaf_Idx == cDeviceDataFormatHost4KMeta64B))
        {
            ioEntry->ioWt.stream = HOST_STREAM_ID_4K64;
        }

        #if (TEST_RANDOM_STREAM == TRUE)
        ioEntry->ioWt.stream = RANDOM(NORMAL_STREAM_COUNT);
        #endif

        #if (CO_SUPPORT_STREAM_DIRECTIVE)
        Directive_WriteHandling(pCmdInfo, pCmd);
        #endif

        #if (SUPPORT_READ_ONLY_MODE)
        if (gReadOnlyMode)
        {
            if (smReadOnly == FALSE)
            {
                gReadOnlyMode = FALSE;
                Debug_Log(cLogCommon, cLogInfo, ("[HOST] Disable Read only mode\n"));
            }
            else
            {
                pCmd->error = Nvme_MakeMediaErrorCode(cVendorSpecificC0, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
        }
        #endif

        #if (UNC_TABLE_ENABLE)
        if(uncflag)
        {
            UNCT_CHECK_DO_DELETE(HcmdLba, HcmdNb, sNvmeIoMgr.nsInfo.ns[nsid0].laa_start, nsid0, lbaf_Idx);
            // if(UNCT_CHECK_DO_DELETE(HcmdLba, HcmdNb, sNvmeIoMgr.nsInfo.ns[nsid0].laa_start, nsid0, lbaf_Idx) == UNCT_NO_ERROR);
            // else
            // {
            // }
        }
        #endif

        if (pi)
        {
        #if (SOC_WORKAROUND_SWAP_APP_TAG_MASK_SSDD21648 == ENABLE)
            HalNvme_SwapHwIoSramElbatm(cmdDw0.CID);
        #endif
        }
    }
    else
    {
        if ((cmdDw0.FUSE) || (pCmdInfo->DW13.DSM.Access_Freq >= 9))
        {
            pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }

        // if (sNvmeIoMgr.nsInfo.ns[nsid0].cau_shift == 3) // LBAF 512B
        if (cauShift == 3)
        {
            ioEntry->laa = (uint32_t)(HcmdLba >> 3);

            ioEntry->ioRd.lbaNb    = HcmdNb;
            ioEntry->ioRd.sLaaofst = HcmdLba & 7;
            uint32_t lba_end = (ioEntry->ioRd.sLaaofst + ioEntry->ioRd.lbaNb) & 7;
            ioEntry->ioRd.eLaaofst = (lba_end == 0) ? 0 : (8 - lba_end);

            ioEntry->totalNlb      = ((HcmdLba + HcmdNb + 7) >> cauShift) - ioEntry->laa;
            ioEntry->nb            = ioEntry->totalNlb;
            #if (WORKAROUND_SSDD_23326 == TRUE)
            if ((ioEntry->ioRd.sLaaofst) || (ioEntry->ioRd.eLaaofst))
            {
                ioEntry->ioRd.unaligned = TRUE;
            }
            else
            {
                ioEntry->ioRd.unaligned = FALSE;
            }
            #endif
        }
        else
        {
            ioEntry->laa           = U64_TO_U32_L(HcmdLba);
            ioEntry->totalNlb      = HcmdNb;
            ioEntry->nb            = HcmdNb;
            ioEntry->ioRd.lbaNb    = HcmdNb;
            ioEntry->ioRd.sLaaofst = 0;
            ioEntry->ioRd.eLaaofst = 0;
            ioEntry->ioRd.unaligned = 0;
        }

        #if (UNC_TABLE_ENABLE)
        if(uncflag)
        {
            if(UNCT_CHECK_DO_SEARCH(HcmdLba, HcmdNb, sNvmeIoMgr.nsInfo.ns[nsid0].laa_start, 0, nsid0, lbaf_Idx, UNCT_NDTP_WUNC))
            {
                pCmd->error = Nvme_MakeMediaErrorCode(cUnrecoveredReadError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
        }
        #endif

        #if 0//CO_SUPPORT_AES
        pBlba->b.nsId1 = nsid0 + 1;
        rNvmeHwIoCmd[pCmd->cmdId].SLBA_LO_CDW10 = U64_TO_U32_L(pBlba->all);
        rNvmeHwIoCmd[pCmd->cmdId].SLBA_HI_CDW11 = U64_TO_U32_H(pBlba->all);
        #endif

        if (pi)
        {
            uint32_t Ms    = HwCmdDw0.b.MS;
            uint32_t pract = pCmdInfo->DW12.PRINFO & PRINFO_PRACT;
            if ((Ms == cNvmeMetaDataDif) && (pract))
            {
                uint32_t metaSize = DeviceDataFormat_GetLbaMetaDataSize((DeviceDataFormatId_t)lbaf_Idx);
                if (metaSize != HOST_META_SIZE_64B)//skip metadata = 64
                {
                    if (((pCmdInfo->PRP1_LOW & PRP_OFFSET_MASK) == 0) && (((cauShift == 0) && (ioEntry->ioRd.lbaNb <= 2)) || ((cauShift == 3) && (ioEntry->ioRd.lbaNb <= 16)))) //8K read
                    {
                        rNvmeHwIoCmd[cmdDw0.CID].dw11.b.CT = 0;
                    }
                }
                // else
                // {
                //     if (((pCmdInfo->PRP1_LOW & PRP_OFFSET_MASK) == 0) && (ioEntry->totalNlb <= 2)) //8K read
                //     {
                //         D_PRINTF("[DBG] CID|%3d 64B Meta 8K Read MS=1 Hit tot|%d CT|%d\n", cmdDw0.CID, ioEntry->totalNlb, rNvmeHwIoCmd[cmdDw0.CID].dw11.b.CT);
                //     }
                // }
            }
        }
    }

    // if (pi)
    // {
    // #if (SOC_WORKAROUND_SWAP_APP_TAG_MASK_SSDD21648 == ENABLE)
    //     HalNvme_SwapHwIoSramElbatm(cmdDw0.CID);
    // #endif
    // }

    // #if CO_SUPPORT_AES
    // pBlba->b.nsId1 = nsid0 + 1;
    // rNvmeHwIoCmd[pCmd->cmdId].SLBA_LO_CDW10 = U64_TO_U32_L(pBlba->all);
    // rNvmeHwIoCmd[pCmd->cmdId].SLBA_HI_CDW11 = U64_TO_U32_H(pBlba->all);
    // #endif
    // ioEntry->nb         = ioEntry->totalNlb;
    pCmd->totalNlb      = ioEntry->totalNlb;
    // ioEntry->fua        = pCmdInfo->DW4.FUA;
    ioEntry->nsId       = nsid0;
    ioEntry->dataFormat = lbaf_Idx;
}

void NvmeUpdateNsFormat(IpcAdminCmdEntry_t* pIpcAdminCmdEntry)
{
    uint32_t nsid0 = pIpcAdminCmdEntry->internal.formatMsg.toHost.nsId0;

    //BIT_SET(sNvmeIoMgr.fmtNsBmp, BIT(nsid0));
    sNvmeIoMgr.nsInfo.ns[nsid0].PI   = pIpcAdminCmdEntry->internal.formatMsg.toHost.pi;
    sNvmeIoMgr.nsInfo.ns[nsid0].PIL  = pIpcAdminCmdEntry->internal.formatMsg.toHost.pil;
    sNvmeIoMgr.nsInfo.ns[nsid0].MS   = pIpcAdminCmdEntry->internal.formatMsg.toHost.ms;
    sNvmeIoMgr.nsInfo.ns[nsid0].LBAF = pIpcAdminCmdEntry->internal.formatMsg.toHost.lbaf;
    sNvmeIoMgr.nsInfo.ns[nsid0].cau_mask   = _deviceDataFormatList[sNvmeIoMgr.nsInfo.ns[nsid0].LBAF].cau_mask;
    sNvmeIoMgr.nsInfo.ns[nsid0].cau_shift  = _deviceDataFormatList[sNvmeIoMgr.nsInfo.ns[nsid0].LBAF].cau_shift;

    // MEM_COPY(&gNvmeNsInfo[nsid0], (NvmeNamespaceInfoReg_t *)&rNvmeController.namespaceInfo[nsid0], sizeof(NvmeNamespaceInfoReg_t));

    //TODO Abort I/O CMD
}

void NvmeClrFmtBmp(IpcAdminCmdEntry_t* pIpcAdminCmdEntry)
{
    uint32_t nsid0 = pIpcAdminCmdEntry->internal.formatMsg.toHost.nsId0;

    MEM_CLR(&sNvmeIoMgr.fmtNsBmp, sizeof(uint32_t));

    // SharedVarApi_SetLedPattern(c50ms);
    // MEM_COPY(&gNvmeNsInfo[nsid0], (NvmeNamespaceInfoReg_t *)&rNvmeController.namespaceInfo[nsid0], sizeof(NvmeNamespaceInfoReg_t));
}

void NvmeSetFmtBmp(IpcAdminCmdEntry_t* pIpcAdminCmdEntry)
{
    uint32_t nsid0 = pIpcAdminCmdEntry->internal.formatMsg.toHost.nsId0;

    if (nsid0 == SUP_NUM_OF_NAMESPACES)
    {
        sNvmeIoMgr.fmtNsBmp = 0xFFFFFFFF;
    }
    else
    {
        BIT_SET(sNvmeIoMgr.fmtNsBmp, BIT(nsid0));
    }
}

//-----------------------------------------------------------------------------
/**
    @ brief Update sanitize status

    @param[in] pIpcAdminCmdEntry Admin Cmd Request

    @return        None
**/
//-----------------------------------------------------------------------------
#if CO_SUPPORT_SANITIZE
void NvmeUpdateSanitizeSts(IpcAdminCmdEntry_t* pIpcAdminCmdEntry)
{
    uint32_t opc  = pIpcAdminCmdEntry->internal.reqOpc;
    uint8_t  type = pIpcAdminCmdEntry->internal.sanitizeReq.type;
    // IpcAdminStatusEntry_t adminStsEntry;
    sNvmeIoMgr.sstatus = pIpcAdminCmdEntry->internal.sanitizeReq.sstatus;
    
    #if(UNC_TABLE_ENABLE)
    if(type != SANITIZE_TYPE_LOG)
    {
        UNCT_Backend_Init(SUP_NUM_OF_NAMESPACES);
    }
    #endif

    if(pIpcAdminCmdEntry->internal.sanitizeReq.sstatus == SAN_STATUS_OPERATION)
    {
        // MEM_CLR((void *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
        // adminStsEntry.pCallBackState = pIpcAdminCmdEntry->pCallBackState;
        // adminStsEntry.hostCmdId      = pIpcAdminCmdEntry->hostCmdId;
        // adminStsEntry.state          = TRUE;
        // HostProtocol_SendIpccMsg(cHpAd_SqAdminStatus, (IpcAdminStatusEntry_t *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
        uint32_t sqId = cHpAd_SqAdminStatus;
        if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_FREE])
        {
            HostMisc_t *pMiscCMD = (HostMisc_t *)HostCmd_PopHead(HCMD_POOL_MISC_FREE);
            MEM_CLR((void *)&pMiscCMD->dw[0], sizeof(HostMisc_t) - sizeof(DlinkEntry_t));

            pMiscCMD->opCode = cMiscOpWaitIpccAdmin;
            pMiscCMD->error = cEcNoError;
            pMiscCMD->qid = (U8)(sqId);
            pMiscCMD->fid = (U8)(sqId >> 8);
            pMiscCMD->wIpcc.hostCmdId = pIpcAdminCmdEntry->hostCmdId;
            pMiscCMD->wIpcc.state     = TRUE;
            pMiscCMD->wIpcc.isMiCmd   = pIpcAdminCmdEntry->isMiCmd;
            pMiscCMD->wIpcc.pCallBack = (uint32_t)pIpcAdminCmdEntry->pCallBackState;
            pMiscCMD->wIpcc.param[0] = (uint32_t)HalCpu_GetAxiAddr((uint32_t)gHostProMgr.funcEnFlagBitmap);
            pMiscCMD->MiscCmdTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
            HostCmd_PushHead(HCMD_POOL_MISC_WAIT_PROC, (HostCmd_t *)pMiscCMD);
            return;
        }
        else
        {
            Debug_Log(cLogFwImage, cLogError, ("[HMOD] Err Misc Msg Null\n"));
            ASSERT(0);
        }
    }

}
#endif

//-----------------------------------------------------------------------------
/**
    @ brief Parse IO command and save command info to the related command info array

    @param[in] pCmdInfo     IO command info pointer to sFwIoCmd updated by fetch command module

    @return                            true : parse success; false : parse failed
**/
//-----------------------------------------------------------------------------
static void ParseIoCommand(HostCmd_t *pCmd)
{
    IpcIoCmdEntry_t *ioEntry = GetHcmdXferEntryPtr(pCmd);
    NvmeFwIoCmdFmtExt_t *pFwIoCmd = NvmeCmd_GetFwIoCmdPointer();
    // Debug_Log(cLogHost, cLogDebug, ("IO %X (%X %X %X %X)NS(%X)\n", ioEntry->hostCmdId, pFwIoCmd->DW0.all, pFwIoCmd->SLBA_LO_CDW10, pFwIoCmd->SLBA_HI_CDW11, pFwIoCmd->DW4.all, pFwIoCmd->NSID));
    // Debug_DumpMemU32((uint32_t)pFwIoCmd, sizeof(NvmeFwIoCmdFmtExt_t));
    if (pFwIoCmd->DW1.EC == 1)
    {
        pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        if (NVM_WRITE == pFwIoCmd->DW0.OPC)
        {
            if (NvmeCmd_IsNsWriteProtected(pFwIoCmd->NSID))
            {
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cNamespaceIsWriteProtected, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
        }
        return;
    }
    pCmd->attr.b.type = (uint16_t)pFwIoCmd->DW1.CT;
    ioEntry->totalNlb = pFwIoCmd->DW4.NLB + 1;
    //pCmd->leftNlb = pCmd->totalNlb;
    pCmd->lba_L = pFwIoCmd->SLBA_LO_CDW10;
    ioEntry->nb = pFwIoCmd->DW4.NLB + 1;
    ioEntry->fua = pFwIoCmd->DW4.FUA;
    ioEntry->nsId = pFwIoCmd->NSID;
    // ioEntry->cmdType = pCmd->attr.b.type;
    ioEntry->dataFormat = GetLbafId(pFwIoCmd->NSID);
    Debug_Log(cLogHost, cLogDebug, ("IO %X (%X %X %X %X)NS(%X)NSF(0x%X)EC(0x%X)\n", ioEntry->hostCmdId, pFwIoCmd->DW0.all, pFwIoCmd->SLBA_LO_CDW10, pFwIoCmd->SLBA_HI_CDW11, pFwIoCmd->DW4.all, pFwIoCmd->NSID, ioEntry->dataFormat, pFwIoCmd->DW1.EC));
}

//-----------------------------------------------------------------------------
/**
    @ brief Process one command
                 Fetch the command from FW sram, parse the command and dispatch it to the appropriate command queue,
                 If dispatch failed, the command will add to command dispatch pending queue waiting for the further process.

    @param[in]  None

    @return        None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void NvmeCmd_ProcessCommands(void)
{
    HalFwAvailBufAddr_t fwiaBufferInfo = {0};
    uint32_t cmdCount, totalCnt;
#if (HOST_DATASETMANAGEMENT_QD1 == TRUE)
    uint32_t trimflag = gTrimQD1;
    if (trimflag == TRUE) return;
#endif
    BEGIN_HOST_PERF_COUNTER();


    uint32_t cmdByteCount = HalNvme_FwiaPopStandaloneCqEntries(gNvmeFwiaCq[cNvmeFwiaIoCmdCq], &fwiaBufferInfo, MAX_CMD_COUNT_ONE_SHOT * CMD_FMT_SIZE);
    totalCnt = cmdCount = cmdByteCount / CMD_FMT_SIZE;
    if ((cmdCount > 0) && gIdleFlag)
    {
        gIdleFlag = FALSE;
    }
    bool LatencyMonitorFeatureEnable = HostLatencyMonitor.LatencyMonitorStatus.LatencyMonitorFeatureEnable;
    // uint32_t ioLedCmdCnt = 0;
    gCurrIOcnt += totalCnt;

    while (cmdCount--)
    {
        // 1.Fetch command
        NvmeFwIoCmdFmtExt_t *pCmdInfo = (NvmeFwIoCmdFmtExt_t *)fwiaBufferInfo.pBufAddr0;
        NvmeCqFwIoCmdMode0Dw0_t   cmdDw0 = pCmdInfo->DW0;
        NvmeFifoFwIoCmdMode0Dw1_t cmdDw1 = pCmdInfo->DW1;

        HostCmd_t *pCmd = (HostCmd_t *)&gHostProMgr.gHostIoCmd[cmdDw0.CID]; // HostProtocol_GetHostCmd(cmdIndex);
    #if (HOST_DATASETMANAGEMENT_QD1 == TRUE)
        if (((volatile uint32_t)(pCmd->busy) != cMsgReleased) || (trimflag == TRUE))
    #else
        if ((volatile uint32_t)(pCmd->busy) != cMsgReleased)
    #endif
        {
            if (((volatile uint32_t)(pCmd->busy) == cMsgCmdAbort) && (BA_TESTB_U32_L2M(gCABMRecord, cmdDw0.CID) == 0))
            {
                // D_PRINTF("Abort clear %d\n", cmdDw0.CID);
                pCmd->busy = cMsgReleased;
            }
            //D_PRINTF("no release\n");
            cmdCount++;
            totalCnt = totalCnt - cmdCount;
            HalNvme_FwiaAbortCqEntries(gNvmeFwiaCq[cNvmeFwiaIoCmdCq], cmdCount * CMD_FMT_SIZE);
            break;
        }

        SetHcmdId(pCmd, ((cmdDw1.FQID << cFunctionQueueIndexShiftBit) | (cmdDw1.FID << cFunctionIndexShiftBit) | cmdDw0.CID));
        SetIoHcmdXferEntryId(pCmd, cmdDw0.CID);
        pCmd->cid = pCmdInfo->CDW0 >> 16;

        // TODO: need consider 512B/4K
        // D_PRINTF(" s\n");
        bool queueNotExist = !BA_TESTB_U32_L2M(gHostProMgr.queueStatusBitmap[cmdDw1.FID], cmdDw1.FQID) ||
                             BA_TESTB_U32_L2M(gHostProMgr.funcEnFlagBitmap, cmdDw1.FID);

        if(queueNotExist)
        {
            HalNvme_ReleaseCommand(TRUE, cmdDw0.CID);
            pCmd->busy  = cMsgReleased;
            pCmd->error = cEcNoError;
            fwiaBufferInfo.bufLen0 -= CMD_FMT_SIZE;
            if (fwiaBufferInfo.bufLen0 == 0)
            {
                fwiaBufferInfo.pBufAddr0 = fwiaBufferInfo.pBufAddr1;
            }
            else
            {
                fwiaBufferInfo.pBufAddr0 += CMD_FMT_SIZE;
            }
            // cmdCount--;
            continue;
        }


        // 3.Decode command
        // NvmeCmd_GetCommandHandlerDirect(sNvmeIoMgr.sIoCmdTbl, pCmd, pCmdInfo->DW0.OPC, NVME_IO_CMD_TBL_SIZE);
        GetCommandHandlerDirect(sNvmeIoMgr.sIoCmdTbl, pCmd, cmdDw0.OPC, NVME_IO_CMD_TBL_SIZE);

        // if((sNvmeIoMgr.fmtNsBmp) & BIT(pCmdInfo->NSID-1))
        // {
        //     //Format In progress
        //     Debug_Log(cLogHost, cLogDebug, ("NS%X Format In progress\n", pCmdInfo->NSID-1));
        //     pCmd->error = Nvme_MakeGenericCommandErrorCode(cFormatInProgress, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        // }

        //4.Command Structure Check
        if (pCmd->error == cEcNoError)
        {
            // AES range check error
            // if (pCmdInfo->DW1.EA)
            // {
            //     // OPC: NVM_WRITE = 1, NVM_READ = 2
            //     Debug_Log(cLogTcg, cLogInfo, ("[AES] OPC|%d, nsid0|%d, lock LBA|%x %x len|%x\n\n", pCmdInfo->DW0.OPC, pCmdInfo->NSID - 1, pCmdInfo->SLBA_HI_CDW11, pCmdInfo->SLBA_LO_CDW10, pCmdInfo->DW4.NLB));
            //     pCmd->error = Nvme_MakeMediaErrorCode(cAccessDenied, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            // }

#if (TCG_ENABLE)
        if (gTcgStatus & TCG_ACTIVATED)
        {
            if(TcgLockingRangeCheck(pCmdInfo, pCmd))
            {
                Debug_Log(cLogTcg, cLogInfo, ("[TCG] Lock OPC|%d, lock LBA|%x %x len|%x\n\n", pCmdInfo->DW0.OPC, pCmdInfo->SLBA_HI_CDW11, pCmdInfo->SLBA_LO_CDW10, pCmdInfo->DW4.NLB));
                pCmd->error = Nvme_MakeMediaErrorCode(cAccessDenied, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
        }    
#endif
            NvmeCmd_CmdStructChk(pCmdInfo, pCmd);
        }

        if (pCmd->error == cEcNoError)
        {
            if (pCmd->attr.b.perfCmd)
            { // TODO: need consider 512B/4K
                // ioLedCmdCnt++;
                NvmeCmd_SetupIoEntry(pCmdInfo, cmdDw0, pCmd);
            }
            else
            {
                gCurrIOcnt--;
                NvmeCmd_ProcessNonPerfCmd(pCmdInfo, pCmd);
            }

            if (HOST_CHK_CMD_ABT(pCmd->xferEntry.hostCmdId))
            {
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cCommandAbortRequested, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
        }

        //  6. Complete Command
        if (pCmd->error == cEcNoError)
        {
            // D_PRINTF(" s1\n");
            #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
            if (LatencyMonitorFeatureEnable)
            {
                if (cmdDw0.OPC == NVM_WRITE)
                {
                    gWriteStartTimerms[cmdDw0.CID] = LatencyMonTimer;
                }
                else if (cmdDw0.OPC == NVM_DATA_SET_MANAGEMENT)
                {
                    gTrimStartTimerms[cmdDw0.CID] = LatencyMonTimer;
                    #if (HOST_DATASETMANAGEMENT_QD1 == TRUE)
                    trimflag = TRUE;
                    #endif
                }
                else if (cmdDw0.OPC == NVM_FLUSH)
                {
                    gFlushStartTimerms[cmdDw0.CID] = LatencyMonTimer;
                }
            }
            #elif (HOST_DATASETMANAGEMENT_QD1 == TRUE)
            if (cmdDw0.OPC == NVM_DATA_SET_MANAGEMENT)
            {
                trimflag = TRUE;
            }
            #endif
            pCmd->fptr(pCmd);
        }
        else
        {
            bool timeout;
            #if 0
            if ((pCmdInfo->NSID) && (pCmdInfo->NSID <= SUP_NUM_OF_NAMESPACES))
            {
                if (cmdDw0.OPC == cNvme_Read)
                {
                    gNvmeTeleIOlog.IOStat[pCmdInfo->NSID-1].num_Read_FailCmd++;
                }
                else if (cmdDw0.OPC == NVM_WRITE)
                {
                    gNvmeTeleIOlog.IOStat[pCmdInfo->NSID-1].num_Write_FailCmd++;
                }
                else if (cmdDw0.OPC == NVM_DATA_SET_MANAGEMENT)
                {
                    gNvmeTeleIOlog.IOStat[pCmdInfo->NSID-1].num_Trim_FailCmd++;
                }
            }
            #endif
            Debug_Log(cLogHost, cLogInfo, ("I/O|%d OPC|%d NSID|%x Cmd error|%x\n", cmdDw0.CID, cmdDw0.OPC, pCmdInfo->NSID, pCmd->error));
            Mrvl_WaitUntil((Host_CompleteCmd(GetIoHcmdXferEntryId(pCmd), pCmd->error) == cEcNoError), 10000, &timeout);

            #if (HOST_TRACELOG_ENABLE == TRUE)
            TraceLogIoErrInfo_t IoErrInfo;
            IoErrInfo.errCode = pCmd->error;
            IoErrInfo.opCode  = cmdDw0.OPC;
            IoErrInfo.cmdId   = pCmd->xferEntry.hostCmdId;
            TRACELOG_RECORD_INFO(cTrHostErrInfo, &IoErrInfo, sizeof(TraceLogIoErrInfo_t));
            #endif

            if (timeout)
            {
                ASSERT(FALSE);
            }
            HalNvme_ReleaseCommand(true, GetIoHcmdXferEntryId(pCmd));
            pCmd->busy = 0;
            pCmd->error = cEcNoError;
        }

        fwiaBufferInfo.bufLen0 -= CMD_FMT_SIZE;
        if (fwiaBufferInfo.bufLen0 == 0)
        {
            fwiaBufferInfo.pBufAddr0 = fwiaBufferInfo.pBufAddr1;
        }
        else
        {
            fwiaBufferInfo.pBufAddr0 += CMD_FMT_SIZE;
        }
    }

    HalNvme_FwiaUpdateCqReadPointer(gNvmeFwiaCq[cNvmeFwiaIoCmdCq], totalCnt * CMD_FMT_SIZE);

    STAGE_HOST_PERF_COUNTER(cHc_HostCommandInFiber);
}


//-----------------------------------------------------------------------------
/**
    @ brief Decode parsed command from command parsed array

    @param[in] pHostCmd     Parsed command info saved in the command parsed array
    @param[in] cmdType        cAdminCommand or cIoCommand

    @return       None
**/
//-----------------------------------------------------------------------------
static void DecodeIoCommand(HostCmd_t *pHostCmd)
{
    uint32_t cmdCode = NvmeCmd_GetFwIoCmdPointer()->DW0.OPC;

    NvmeCmd_GetCommandHandlerDirect(sNvmeIoMgr.sIoCmdTbl, pHostCmd, cmdCode, NVME_IO_CMD_TBL_SIZE);
}

ATTR_ALWAYS_INLINE uint8_t GetLbafId(uint32_t nsid)
{
    ASSERT(nsid <= NUMBER_OF_HW_NS);

    return sNvmeIoMgr.nsInfo.ns[nsid - 1].LBAF;
}

#if (TCG_ENABLE)
static Error_t TcgLockingRangeCheck(NvmeFwIoCmdFmtExt_t *pCmdInfo, HostCmd_t *pCmd)
{
    uint64_t mbrEndLba = (TCG_MBR_LAA_CNT << sNvmeIoMgr.nsInfo.ns[0].cau_shift);
    uint64_t startLba  = (((uint64_t)pCmdInfo->SLBA_HI_CDW11) << 32) | (uint64_t)pCmdInfo->SLBA_LO_CDW10;
    uint64_t endLba;
    uint64_t tableStart;
    uint64_t tableEnd;
    BOOL     writeMode = (pCmdInfo->DW0.OPC == NVM_WRITE) ? TRUE : FALSE;
    
    // sEnabledLockingTable* pLockingRangeTable = (sEnabledLockingTable*)((uint32_t)tcgSiShVar.pLockingRangeTable - 0x40000000);

    startLba &= 0x007FFFFFFFFFFFFF;
    endLba    = startLba + pCmdInfo->DW4.NLB;
    
    if (pCmdInfo->NSID == 1)
    {
        if (gTcgStatus & MBR_SHADOW_MODE)
        {
            if (!writeMode)
            {    
                if (endLba < mbrEndLba)
                {
                    Debug_Log(cLogTcg, cLogInfo, ("[TCG] H Read SMBR\n"));
                    pCmd->tcgMbrRead = TRUE;
                    return cEcNoError; 
                }
                else if (startLba < mbrEndLba)
                {
                    Debug_Log(cLogTcg, cLogInfo, ("[TCG] H Cross RNG 1\n"));
                    return cEcError;
                }
                else // Access out of SMBR LBA range
                {
                    for (uint32_t rangeId = 0; rangeId <= tcgSiShVar.rangeCnt; rangeId++)
                    {
                        tableStart = gLockingRangeTable[rangeId].rangeStart;
                        tableEnd = gLockingRangeTable[rangeId].rangeEnd;

                        if (gLockingRangeTable[rangeId].readLocked)
                        {
                            if (startLba >= tableStart && endLba <= tableEnd)
                            {
                                Debug_Log(cLogTcg, cLogInfo, ("[TCG] H Read zero\n"));
                                pCmd->tcgMbrRead = TRUE;
                                pCmd->tcgZeroRead = TRUE;
                                return cEcNoError; 
                            }
                            // check cross range
                            if (startLba <= tableStart && endLba >= tableStart)
                            {
                                Debug_Log(cLogTcg, cLogInfo, ("[TCG] H Cross RNG 2\n"));
                                return cEcError;
                            }
                            else if (startLba <= tableEnd && endLba >= tableEnd)
                            {
                                Debug_Log(cLogTcg, cLogInfo, ("[TCG] H Cross RNG 3\n"));
                                return cEcError;
                            }
                        }
                    }

                    // Debug_Log(cLogTcg, cLogInfo, ("[TCG] H Read normal\n"));
                    return cEcNoError; 
                }
            }
            else // SMBR check write cmd 
            {
                if (endLba >= mbrEndLba)
                {
                    if (startLba < mbrEndLba)
                    {
                        TCG_PRINTF("H W SMBR\n");
                        return cEcError;
                    }
                }
                else //<128M
                {
                    return cEcError;
                }
            }
        }
         // check locking range when SMBR disable
        {   
            // Debug_Log(cLogTcg, cLogInfo, ("[TCG] RBmp|%x WBmp|%x \n", gTcgRdLckBmp, gTcgWrLckBmp));

            if (gTcgRdLckBmp || gTcgWrLckBmp)
            {
                for (uint32_t rangeId = 0; rangeId < tcgSiShVar.rangeCnt; rangeId++) 
                {
                    tableStart = gLockingRangeTable[rangeId].rangeStart;
                    tableEnd = gLockingRangeTable[rangeId].rangeEnd;

                    if ((gLockingRangeTable[rangeId].writeLocked && writeMode) || 
                        (gLockingRangeTable[rangeId].readLocked && !writeMode))      
                    {
                        
                        if ((startLba >= tableStart && startLba <= tableEnd) ||  
                            (endLba >= tableStart && endLba <= tableEnd) ||      
                            (startLba <= tableStart && endLba >= tableEnd))      
                        {
                            Debug_Log(cLogTcg, cLogInfo, ("[TCG] H RNG Overlap\n"));
                            return cEcError;
                        }
                        // length = 0 case
                        if (startLba == tableStart || startLba == tableEnd)
                        {
                            Debug_Log(cLogTcg, cLogInfo, ("[TCG] H Single LBA Overlap\n"));
                            return cEcError;
                        }
                        // Debug_Log(cLogTcg, cLogInfo, ("[TCG] R|%d Wlck|%4x Rlck|%4x\n", rangeId, gLockingRangeTable[rangeId].writeLocked, gLockingRangeTable[rangeId].readLocked));
                    } 
                    // If a read or write operation is entirely within a local range and is unlocked, 
                    // the global range check should be skipped.
                    else if ((!gLockingRangeTable[rangeId].writeLocked && writeMode) || 
                        (!gLockingRangeTable[rangeId].readLocked && !writeMode)) 
                    {
                        if (startLba >= tableStart && endLba <= tableEnd) return cEcNoError; 
                    }
                }
                
                // check global
                if (writeMode) 
                {
                    if (gLockingRangeTable[LOCKING_RANGE_CNT].writeLocked) 
                    {
                        Debug_Log(cLogTcg, cLogInfo, ("[TCG] G WrLck\n"));
                        return cEcError;
                    }
                } 
                else 
                {
                    if (gLockingRangeTable[LOCKING_RANGE_CNT].readLocked) 
                    {
                        Debug_Log(cLogTcg, cLogInfo, ("[TCG] G RdLck \n"));
                        return cEcError; 
                    }
                }
            } 
        }
    }

    return cEcNoError;     
}
#endif