//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief NVMe abort command handle
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "Host.h"
#include "MemIo.h"
#include "ErrorCodes.h"
#include "NvmeError.h"
#include "NvmeSramData.h"
#include "HalNvmeController.h"
#include "HalNvmeQArb.h"
#include "HalNvmeCreg.h"
#include "HalNvmeCent.h"
#include "HalNvmeCmdf.h"
#include "HalNvmeCsrm.h"
#include "HalNvmeStsm.h"
#include "HalNvmeBsrm.h"
#include "HalNvmeFwia.h"
#include "HalNvmeError.h"
#include "SharedVarsSoc.h"
#include "Debug.h"
#include "AdminProcessorIpc.h"
#include "HalNvmePktm.h"
#include "Pcie.h"
#include "NvmeIrq.h"
#include "FirmwareConfig.h"
#include "HalNvmeHwll.h"
#include "NvmeStatusCodes.h"
#include "NvmeAsynchronousEventRequest.h"
#include "ErrorInformationLog.h"
#include "Telemetry.h"
#include "TraceLogRecord.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#define STSM_INVALID_CQ             (0)
#define STSM_INVALID_SQ             (1)
#define STSM_QUEUE_ERROR            (0)
#define STSM_QUEUE_NOT_CREATED      (1)
#define STSM_AUTO_CQ_POSTING        (0)
#define STSM_MANUAL_CQ_POSTING      (1)

#define DATM_CI_UNCORRECTABLE       (0)
#define DATM_CI_CORRECTABLE         (1)

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define NVME_INVALID_ERROR_CODE     (0xFF)
#define MAX_CQ_BITMAP_SIZE          ((NUMBER_OF_HW_QUEUE + 31) / 32)

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct
{
    uint32_t error4CMsgCnt; //DATM (PRP Fetcher) - PRP entry illegal
    uint32_t error4BMsgCnt; //DATM (PRP Fetcher) - Packet Manager Error
    uint32_t error83MsgCnt; //DATM (Write Engine) - Packet Manager Interface Error
    uint32_t error8CMsgCnt; //DATM (Write Engine) - PRP offset
    uint32_t error13MsgCnt; //STSM - Invalid Queue
    uint32_t error14MsgCnt; //STSM - CQ Full
    uint32_t error05MsgCnt; //CREG - Doorbell on non-exist Queue NVMe CSRM Parity Error
    uint32_t errorA1MsgCnt; //PKTM - PCIe Error
    uint32_t error10MsgCnt; //STSM - Aborted Command
    uint32_t error6DMsgCnt; //DATM - End-to-end / Data Path Protection Errors (AES)
    uint32_t error6EMsgCnt; //DATM - CMD SRAM Parity Error
    uint32_t error87MsgCnt; //DATM - AXI Error from UMC
} NvmeResetErrorCnt_t;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static void NvmeErrorStsmErrorHandler(void);
static void NvmeErrorDatmErrorHandler(void);
static void NvmeErrorReleaseMcqId(uint16_t cmdIndex);
static void NvmeErrorRepostMcqId(uint8_t mcqId);
static void NvmeErrorAbortIoCmd(uint32_t cmdId, uint32_t errorCode);
static void NvmeErrorCmdfErrorHandler(void);
static void NvmeErrorPktmErrorHandler(void);
static void NvmeErrorQArbErrorHandler(void);
static void NvmeErrorFwiaErrorHandler(void);
static void NvmeErrorCtrlRegErrorHandler(void);
static void HandleStsmAbortDone(uint16_t cmdIndex);
static void NvmeErrorIsr(uint32_t centralCtrlModuleIntr);
static void IncreaseErrorCntDuringReset(NvmeControllerError_t errMsg);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
NvmeDatmErrorMsg_t gNvmeDatmErrorMsg[NUMBER_OF_HW_IO_CMD];
static uint32_t gFullCqBitmap[MAX_CQ_BITMAP_SIZE] = {0};
NvmeResetErrorCnt_t gNvmeResetErrCnt = {0};
volatile uint32_t gLogReset = cLogDebug;

uint32_t DppErrorMsg[NVME_BITMAP_ENTRY_COUNT] = {0};
uint32_t Error4BMsg[NVME_BITMAP_ENTRY_COUNT] = {0};
uint32_t Error6DMsg[NVME_BITMAP_ENTRY_COUNT] = {0};
uint32_t Error6EMsg[NVME_BITMAP_ENTRY_COUNT] = {0};
uint32_t Error83Msg[NVME_BITMAP_ENTRY_COUNT] = {0};
uint32_t Error87Msg[NVME_BITMAP_ENTRY_COUNT] = {0};
uint32_t Error8CMsg[NVME_BITMAP_ENTRY_COUNT] = {0};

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
    @brief Polling Nvme error interrupt status to process error interrupt

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void NvmeError_Handling(void)
{
    uint32_t centralCtrlModuleIntr;

    while ((centralCtrlModuleIntr = (HalNvme_CentralControlGetInterruptStatus() & NVME_ERROR_INTR)) != 0)
    {
        NvmeErrorIsr(centralCtrlModuleIntr);
    }
}

#if (PLP_NVME_ERROR_HANDLE)
void NvmeError_PLPHandling(void)
{
    uint32_t centralCtrlModuleIntr;

    while ((centralCtrlModuleIntr = (HalNvme_CentralControlGetInterruptStatus() & cNvmeIntrDatmError)) != 0)
    {
        NvmeErrorDatmErrorHandler();
    }
}
#endif

void NvmeError_ResetFullCqBitmap(void)
{
    for (uint32_t i = 0; i < MAX_CQ_BITMAP_SIZE; i++)
    {
        gFullCqBitmap[i] = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Nvme Error ISR.

    @param[in]  centralCtrlModuleIntr        NVMe module interrupt status

    @return     N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeErrorIsr(uint32_t centralCtrlModuleIntr)
{
    Debug_Log(cLogNvme, cLogDebug,("NVMe Error Interrupt %x\n", centralCtrlModuleIntr));
    if(centralCtrlModuleIntr & cNvmeIntrPktmError)
    {
        NvmeErrorPktmErrorHandler();
    }

    if(centralCtrlModuleIntr & cNvmeIntrQarbError)
    {
        NvmeErrorQArbErrorHandler();
    }

    if(centralCtrlModuleIntr & cNvmeIntrCregError)
    {
        NvmeErrorCtrlRegErrorHandler();
    }

    if(centralCtrlModuleIntr & cNvmeIntrCmdfError)
    {
        NvmeErrorCmdfErrorHandler();
    }

    if(centralCtrlModuleIntr & cNvmeIntrDatmError)
    {
        NvmeErrorDatmErrorHandler();
    }

    if(centralCtrlModuleIntr & cNvmeIntrStsmError)
    {
        NvmeErrorStsmErrorHandler();
    }

    NvmeErrorFwiaErrorHandler();
}

//-----------------------------------------------------------------------------
/**
    @brief Nvme Error handling to release unfinished CMD..

    @param[in]  ioCmdIdx        IO command index

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HandleStsmInvalidQueueError(NvmeStsmErrorMsg_t errMsg)
{
    if(errMsg.invalidQueue.CQ_ENTRY_SQ == 0)
    {
        Debug_Log(cLogNvme, cLogError, ("%s invalid admin queue\n", __FUNCTION__));
        // Admin queue error, set CFS.
        if(!BA_TESTB_U32_L2M(gNvmeIfMgr.funcEnFlag, 0))
        {
            HalNvme_ControllerSetCstsCfs(0);
        }
    }
    else
    {
        uint16_t ioCmdIdx = errMsg.invalidQueue.CMD_INDEX;
        if(HalNvme_BsrmIsCabmSet(ioCmdIdx))
        {
            #if (PLP_LOG_MUTE == FALSE)
            Debug_Log(cLogNvme, cLogInfo, ("CABM set|%x\n", ioCmdIdx));
            #endif
            //1.When Auto Cabm clear is enabled, if firmware does not post cq entry or SQ/CQ is not created.
            //  CQ entry will not post success, then CCBM will not be cleared by status manager. Need to clear CABM ,CCBM DTDBM
            //2.When Auto cabm clear is diabled, CABM , CCBM DTDBM should be cleared manually
            HalNvme_BsrmClrDtdbm(ioCmdIdx);
            HalNvme_BsrmClrCcbm(ioCmdIdx);
            HalNvme_BsrmClrCabm0(ioCmdIdx);
            HalNvme_BsrmClrRdrbm0(ioCmdIdx);
        }
        else
        {
            if(HalNvme_BsrmIsCiabmSet(ioCmdIdx))
            {
                #if (PLP_LOG_MUTE == FALSE)
                Debug_Log(cLogNvme, cLogInfo, ("CIABM set|%x\n", ioCmdIdx));
                #endif
                HalNvme_BsrmClrCiabm(ioCmdIdx);
            }
        }

        if (errMsg.invalidQueue.MAN_REQ_FLAG == STSM_MANUAL_CQ_POSTING)
        {
            Debug_Log(cLogNvme, cLogInfo, ("RELEASE set|%x\n", ioCmdIdx));
            NvmeErrorReleaseMcqId(ioCmdIdx);
        }

        // set CFS and AEN if QT = 0, QStatus = 1; QT = 1, QStatus = 0; QT = 0, QStatus = 0.
        if((errMsg.invalidQueue.QSTATUS != STSM_QUEUE_NOT_CREATED) || (errMsg.invalidQueue.QT != STSM_INVALID_SQ))  // Queue Has Error
        {
            Debug_Log(cLogNvme, cLogInfo, ("%s set CFS\n", __FUNCTION__));
            NotifyPersistentInternalError(errMsg.invalidQueue.ERROR_CODE);
            // AEN
        }
    }
}

void HandleStsmCqFullError(NvmeStsmErrorMsg_t errMsg)
{
    if(errMsg.cqFull.MAN_REQ_FLAG == STSM_AUTO_CQ_POSTING)
    {
        uint8_t cqId = errMsg.cqFull.PAIR_CQ_ID;
        //Debug_Log(cLogNvme, cLogInfo, ("%s auto CQ full. CQ id %d\n", __FUNCTION__, cqId));
        // cq id is already in fullcqbitmap, AEN
        if (BA_TESTB_U32_L2M(gFullCqBitmap, cqId))
        {
            //Debug_Log(cLogNvme, cLogInfo, ("%s full again. CQ id %d\n", __FUNCTION__, cqId));
            // AEN
            //AsynchronousEventErrorStatus(0, cEcAerTransientInternalError);
        }
        else
        {
            //Debug_Log(cLogNvme, cLogInfo, ("%s set full cq bitmap. CQ id %d\n", __FUNCTION__, cqId));
            // set cq id in fullcqbitmap.
            BA_SET_U32_L2M(gFullCqBitmap, cqId);
        }
    }
    else
    {
        uint8_t mcqId = errMsg.cqFull.MAN_REQ_ID;
        //Debug_Log(cLogNvme, cLogInfo, ("%s Manual CQ full. MR id %x\n", __FUNCTION__, mcqId));
        // manual cq full, handle in CC core
        NvmeErrorRepostMcqId(mcqId);
        //if (mcqId) //If the CQ is an I/O CQ
        //    AsynchronousEventErrorStatus(0, cEcAerTransientInternalError);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Handle Stsm Abort command(Error Code 10h) Error

    @param[in]  cmdIndex    command identifier

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void HandleStsmAbortDone(uint16_t cmdIndex)
{
#if 1//0
    Error_t status;
    IpcAdminCmdEntry_t ipcAdminCmdEntry;
    AdIpcSqId_t qId;
    uint32_t dw0 = HalNvme_CsrmGetHwIoCmdDw(cmdIndex, 0);

    MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));

    HalNvme_BsrmClrAbbm(cmdIndex);


    D_PRINTF("ERR:0x%x\n", gNvmeDatmErrorMsg[cmdIndex].b.ERROR_CODE);
    if(gNvmeDatmErrorMsg[cmdIndex].b.ERROR_CODE == cDatmWePrpfPrpOffsetError)
    {
        gNvmeDatmErrorMsg[cmdIndex].b.ERROR_CODE = NVME_INVALID_ERROR_CODE;
    }
    else if (gNvmeDatmErrorMsg[cmdIndex].b.ERROR_CODE == cDatmPrpfPrpEntryIllegalError)
    {
        int loop = 0;
        const int maxLoops = 500;
        bool dumpInfo = false;

        uint32_t val = HalNvme_HwllGetHtTableEntry(cmdIndex);
        while (((val & 0xFFFF) != 0xFFFF) && (loop < maxLoops))
        {
            if (dumpInfo == false)
            {
                Debug_Log(cLogCommon, cLogInfo,("HandleStsmAbortDone HWLL val:%x, command index=%x\n", val, cmdIndex));
                dumpInfo = true;
            }

            HalNvme_HwllClearHwCommand(cmdIndex);
            loop++;
            val = HalNvme_HwllGetHtTableEntry(cmdIndex);
        }

        if(loop >= maxLoops)
        {
            Debug_Log(cLogCommon, cLogError,("Failed to Clean up HWLL HT Table\n"));
        }
    }
#if 0
    //send abort done msg to DP core, need to clean up wirte Cmd w/o DTDFIFO
    if(((NvmeHwIoCmdDw0_t)dw0).b.RWMODE == 1)
    {
        ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
        {
         .hostCmdId = cmdIndex,
         .internalOnly     = 1,
         .internal.opc = cIpcOpcHwAbortCmdDone
        };

        if ((DP_CORE_NUM == 2) && ((cmdIndex % 2) == 1))
        {
            qId = cAdminC0IpcToDp1;
        }
        else
        {
            qId = cAdminC0IpcToDp0;
        }

        do
        {
            status = HostAdmin_SendIpcMessage(qId, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        } while (cEcError == status);
    }
#endif
    // send the abort done msg to PP core
    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
     .hostCmdId = cmdIndex,
     .internalOnly    = 1,
     .internal.opc    = cIpcOpcHwAbortCmdDone,
     .internal.msg[0] = gNvmeDatmErrorMsg[cmdIndex].b.ERROR_CODE
    };

    if ((gNvmeDatmErrorMsg[cmdIndex].b.ERROR_CODE == cDatmReE2eDppErrors) || (gNvmeDatmErrorMsg[cmdIndex].b.ERROR_CODE == cDatmWeE2eDppAesErrors))
    {
        ipcAdminCmdEntry.internal.msg[1] = gNvmeDatmErrorMsg[cmdIndex].dw[1];
        gNvmeDatmErrorMsg[cmdIndex].b.ERROR_CODE = 0xFF; // NVME_INVALID_ERROR_CODE;
    }

    do
    {
        status = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    } while (cEcError == status);
#endif
}

//-----------------------------------------------------------------------------
/**
    @brief Handle NVMe command resource clean up

    @param[in]  cmdIndex    command identifier

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void NvmeErrorReleaseMcqId(uint16_t cmdIndex)
{
#if 0
    IpcAdminCmdEntry_t ipcAdminCmdEntry;
    Error_t status;

    MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));
    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .hostCmdId        = cmdIndex,
        .internalOnly     = 1,
        .internal.opc = cIpcOpcNvmeReleaseMcqId
    };

    do
    {
        status = HostAdmin_SendIpcMessage(cAdminC0IpcToQos, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    } while (cEcError == status);
#endif
}

static void NvmeErrorRepostMcqId(uint8_t mcqId)
{
#if 0
    IpcAdminCmdEntry_t ipcAdminCmdEntry;
    Error_t status;

    MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));
    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly     = 1,
        .internal.opc     = cIpcOpcNvmeRepostMcq,
        .internal.msg[0]  = mcqId
    };

    do
    {
        status = HostAdmin_SendIpcMessage(cAdminC0IpcToQos, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    } while (cEcError == status);
#endif
}

//-----------------------------------------------------------------------------
/**
    @brief Nvme Datm Error handler

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void NvmeErrorDatmErrorHandler(void)
{
    uint32_t errorCount = 0;
    uint32_t errorCode = 0;
    uint32_t i = 0;
    NvmeDatmErrorMsg_t nvmeDatmErrorMsg;
    uint32_t cmdIndex = NVME_INVALID_CMD_INDEX;

    MEM_CLR((void*)&DppErrorMsg[0], NVME_BITMAP_ENTRY_COUNT * 4 );
    MEM_CLR((void*)&Error4BMsg[0], NVME_BITMAP_ENTRY_COUNT * 4 );
    MEM_CLR((void*)&Error6DMsg[0], NVME_BITMAP_ENTRY_COUNT * 4 );
    MEM_CLR((void*)&Error6EMsg[0], NVME_BITMAP_ENTRY_COUNT * 4 );
    MEM_CLR((void*)&Error83Msg[0], NVME_BITMAP_ENTRY_COUNT * 4 );
    MEM_CLR((void*)&Error87Msg[0], NVME_BITMAP_ENTRY_COUNT * 4 );
    MEM_CLR((void*)&Error8CMsg[0], NVME_BITMAP_ENTRY_COUNT * 4 );

    while (1)
    {
        errorCount = HalNvme_DatmGetDataManagerErrorCount();
        Debug_Log(cLogNvme, cLogInfo, ("[DATM_ERR Fifo Count: %X]\n", errorCount));
        if (errorCount == 0)
        {
            for (i = 0; i < NUMBER_OF_HW_IO_CMD; i++)
            {
                if (BA_TESTB_U32_L2M(DppErrorMsg, i))
                {
                    BA_CLR_U32_L2M(DppErrorMsg, i);
                    errorCode = gNvmeDatmErrorMsg[i].b.ERROR_CODE;

                    //present ramdrive not support 6c error handling
                    if (_BE_CORES_ != 0) //E2E
                    {
                        NvmeErrorAbortIoCmd(i, errorCode);
                    }
                }
                if (BA_TESTB_U32_L2M(Error83Msg, i) && BA_TESTB_U32_L2M(Error8CMsg, i))
                {
                    BA_CLR_U32_L2M(Error83Msg, i);
                    BA_CLR_U32_L2M(Error8CMsg, i);
                    errorCode =  gNvmeDatmErrorMsg[i].b.ERROR_CODE;
                    //present ramdrive not support 6c error handling
                    if (_BE_CORES_ != 0) //E2E
                    {
                        NvmeErrorAbortIoCmd(i, errorCode);
                    }
                }
                else if(BA_TESTB_U32_L2M(Error83Msg, i))
                {
                    BA_CLR_U32_L2M(Error83Msg, i);
                    errorCode =  cDatmWePacketManagerIfError;
                    if (_BE_CORES_ != 0) //E2E
                    {
                        NvmeErrorAbortIoCmd(i, errorCode);
                    }
                }
                else if(BA_TESTB_U32_L2M(Error8CMsg, i))
                {
                    BA_CLR_U32_L2M(Error8CMsg, i);
                    errorCode =  gNvmeDatmErrorMsg[i].b.ERROR_CODE;
                    //present ramdrive not support 6c error handling
                    if (_BE_CORES_ != 0) //E2E
                    {
                        NvmeErrorAbortIoCmd(i, errorCode);
                    }
                }
                else if(BA_TESTB_U32_L2M(Error4BMsg, i))
                {
                    BA_CLR_U32_L2M(Error4BMsg, i);
                    errorCode =  cDatmPrpfPacketManagerError;
                    //present ramdrive not support 6c error handling
                    if (_BE_CORES_ != 0) //E2E
                    {
                        NvmeErrorAbortIoCmd(i, errorCode);
                    }
                }
            }

            break;
        }

        while (errorCount--)
        {
            HalNvme_DatmGetErrorInfoDword(&nvmeDatmErrorMsg);
            Debug_Log(cLogNvme, cLogInfo,("[%x] [%x]\n", nvmeDatmErrorMsg.dw[0], nvmeDatmErrorMsg.dw[1]));
            TRACELOG_RECORD_INFO(cTrDatmError, nvmeDatmErrorMsg.dw, 8);
            IncreaseErrorCntDuringReset(nvmeDatmErrorMsg.b.ERROR_CODE);

            switch (nvmeDatmErrorMsg.b.ERROR_CODE)
            {
                case cDatmPrpfPrpEntryIllegalError:
                    gNvmeDatmErrorMsg[nvmeDatmErrorMsg.prpfInvalidPrp.b.CMD_INDEX] = nvmeDatmErrorMsg;
                    NvmeErrorAbortIoCmd(nvmeDatmErrorMsg.prpfInvalidPrp.b.CMD_INDEX, nvmeDatmErrorMsg.b.ERROR_CODE);
                    break;
                case cDatmWePrpfPrpOffsetError:
                    gNvmeDatmErrorMsg[nvmeDatmErrorMsg.wePrpInvalidOffset.b.CMD_INDEX] = nvmeDatmErrorMsg;
                    BA_SET_U32_L2M(Error8CMsg, nvmeDatmErrorMsg.wePrpInvalidOffset.b.CMD_INDEX);
                   break;
                case cDatmReE2eDppErrors:
                    cmdIndex = nvmeDatmErrorMsg.reE2eDpp.b.CMD_INDEX;
                    BA_SET_U32_L2M(DppErrorMsg, cmdIndex);
                    gNvmeDatmErrorMsg[nvmeDatmErrorMsg.reE2eDpp.b.CMD_INDEX] = nvmeDatmErrorMsg;
                    break;
                case cDatmWeE2eDppAesErrors:
                    if (nvmeDatmErrorMsg.weE2eDpp.b.CI == DATM_CI_CORRECTABLE)
                    {
                        Debug_Log(cLogNvme, cLogInfo,("Correctable Write E2E PI error cmdId %x\n", nvmeDatmErrorMsg.weE2eDpp.b.CMD_INDEX));
                    }
                    else
                    {
                        Debug_Log(cLogNvme, cLogInfo,("uncorrectable wr dpp error cmdId %x\n", nvmeDatmErrorMsg.weE2eDpp.b.CMD_INDEX));
                    }

                    cmdIndex = nvmeDatmErrorMsg.weE2eDpp.b.CMD_INDEX;
                    BA_SET_U32_L2M(DppErrorMsg, cmdIndex);
                    gNvmeDatmErrorMsg[nvmeDatmErrorMsg.weE2eDpp.b.CMD_INDEX] = nvmeDatmErrorMsg;
                    break;
                case cDatmPrpfPacketManagerError:
                    //gNvmeDatmErrorMsg[nvmeDatmErrorMsg.wePrpInvalidOffset.b.CMD_INDEX] = nvmeDatmErrorMsg;
                    BA_SET_U32_L2M(Error4BMsg, nvmeDatmErrorMsg.prpfInvalidPrp.b.CMD_INDEX);
                    //NvmeErrorAbortIoCmd(nvmeDatmErrorMsg.prpfInvalidPrp.b.CMD_INDEX, nvmeDatmErrorMsg.b.ERROR_CODE);
                    break;
                case cDatmReE2eDppAesErrors:
                    if(nvmeDatmErrorMsg.reE2eDppAes.b.IDS_DAB_MEM_ECC_ERROR == 1)
                    {
                        Debug_Log(cLogNvme, cLogInfo,("IDS dab memory ecc error 0x%x,cmdId 0x%x\n",cDatmReE2eDppAesErrors, nvmeDatmErrorMsg.reE2eDppAes.b.CMD_INDEX));
                    }
                    else if (nvmeDatmErrorMsg.reE2eDppAes.b.DDR_DAB_MEM_ECC_ERROR == 1)
                    {
                        Debug_Log(cLogNvme, cLogInfo,("DDR dab memory ecc error 0x%x,cmdId 0x%x\n", cDatmReE2eDppAesErrors,nvmeDatmErrorMsg.reE2eDppAes.b.CMD_INDEX));
                    }

                    BA_SET_U32_L2M(Error6DMsg, nvmeDatmErrorMsg.reE2eDppAes.b.CMD_INDEX);
                    break;
                case cDatmRePacketManagerIfError:
                    if((nvmeDatmErrorMsg.reCmdParity.b.PKTMSTAT == 1) && (nvmeDatmErrorMsg.reCmdParity.b.SUBMODULE == 5))
                    {
                        Debug_Log(cLogNvme, cLogInfo,("PKTM Data sram error 0x%x,cmdId 0x%x\n", cDatmRePacketManagerIfError,nvmeDatmErrorMsg.reCmdParity.b.CMD_INDEX));
                        HalNvme_PktmClrWriteError();
                    }

                    BA_SET_U32_L2M(Error6EMsg, nvmeDatmErrorMsg.reCmdParity.b.CMD_INDEX);
                    break;
                case cDatmWePacketManagerIfError:
                    if(nvmeDatmErrorMsg.wePktMngrIf.b.PKTMSTAT == 1)
                    {
                        Debug_Log(cLogNvme, cLogInfo,("PKTM Data sram error 0x%x,cmdId 0x%x\n", cDatmWePacketManagerIfError,nvmeDatmErrorMsg.wePktMngrIf.b.CMD_INDEX));
                    }

                    BA_SET_U32_L2M(Error83Msg, nvmeDatmErrorMsg.wePktMngrIf.b.CMD_INDEX);
                    break;
                case cDatmWeAxiErrorFromUmc:
                    if(nvmeDatmErrorMsg.weAxiFromSocMem.b.DDR_DAB_MEM_ECC_ERROR == 1)
                    {
                        Debug_Log(cLogNvme, cLogInfo,("DDR dab memory ecc error 0x%x,cmdId 0x%x\n", cDatmWeAxiErrorFromUmc,nvmeDatmErrorMsg.weAxiFromSocMem.b.CMD_INDEX));
                    }

                    BA_SET_U32_L2M(Error87Msg, nvmeDatmErrorMsg.weAxiFromSocMem.b.CMD_INDEX);
                    break;
                default: // persitent internal error for all others
                    NotifyPersistentInternalError(nvmeDatmErrorMsg.b.ERROR_CODE);
                    break;
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Nvme PKTM Error handler

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void NvmeErrorPktmErrorHandler(void)
{
    uint32_t errorCount = HalNvme_PktmGetErrorFifoCnt();
    #if (PLP_LOG_MUTE == FALSE)
    Debug_Log(cLogNvme, cLogInfo, ("[PKTM_ERR Fifo Count: %X]\n", errorCount));
    #endif
    while (errorCount--)
    {
        NvmePktmErrorMsg_t nvmePktmErrorMsg = HalNvme_PktmRetrieveErrorMsg();
        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogNvme, cLogInfo,("NVMe PKTM_ERR: [%x] [%x]\n", nvmePktmErrorMsg.dw[0], nvmePktmErrorMsg.dw[1]));
        #endif
        TRACELOG_RECORD_INFO(cTrPktmError, nvmePktmErrorMsg.dw, 8);
        IncreaseErrorCntDuringReset(nvmePktmErrorMsg.b.ERROR_CODE);
        if(nvmePktmErrorMsg.b.ERROR_CODE == cPktmPcieError)
        {
            HalPcieErr_DumpErrorCounter(cPciePort0);
            //HalPcieErr_DumpErrorCounter(cPciePort1);
        }

        /*if(nvmePktmErrorMsg.b.ERROR_CODE)
        {
            NotifyPersistentInternalError(nvmePktmErrorMsg.b.ERROR_CODE);
        }*/
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Nvme QArb Error handler

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void NvmeErrorQArbErrorHandler(void)
{
    uint32_t errorCount  = HalNvme_QArbGetErrorCount();
    Debug_Log(cLogNvme, cLogInfo, ("[QARB_ERR Fifo Count: %X]\n", errorCount));
    while (errorCount--)
    {
        NvmeQArbErrorMsg_t nvmeQarbErrorMsg = HalNvme_QArbGetErrorInfo();
        Debug_Log(cLogNvme, cLogInfo,("NVMe QARB_ERR: [%x] [%x]\n", nvmeQarbErrorMsg.dw[0], nvmeQarbErrorMsg.dw[1]));
        TRACELOG_RECORD_INFO(cTrQarbError, nvmeQarbErrorMsg.dw, 8);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Nvme CMDF Error handler

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void NvmeErrorCmdfErrorHandler(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    uint32_t errorCount = HalNvme_CmdfGetErrorFifoCnt();
    static uint8_t cmdfTimeOutCount = 0;
    Debug_Log(cLogNvme, cLogDebug, ("[CMDF_ERR Fifo Count: %X]\n", errorCount));
    #if (PLP_SERVICE_LOOP_TEST)
    D_PRINTF("sSFP TRUE\n");
    // smStopFakePlp = TRUE;
    #endif

    while (errorCount--)
    {
        NvmeCmdfErrorMsg_t nvmeCmdfErrorMsg = HalNvme_CmdfRetrieveErrorMsg();

        Debug_Log(cLogNvme, cLogDebug,("NVMe CMDF_ERR: [%x] [%x]\n", nvmeCmdfErrorMsg.dw[0], nvmeCmdfErrorMsg.dw[1]));
        TRACELOG_RECORD_INFO(cTrCmdfError, nvmeCmdfErrorMsg.dw, 8);
        switch (nvmeCmdfErrorMsg.b.ERROR_CODE)
        {
            case cCmdfPcieTransferError:
                HalPcieErr_DumpErrorCounter(cPciePort0);
                if (pFwCfg->pcieFeatureSelect == cDualPort)
                {
                    HalPcieErr_DumpErrorCounter(cPciePort1);
                }
                break;

            case cCmdfTimeOut:
            case cCmdfTimeoutDueToNoResource:
                cmdfTimeOutCount++;
                if (cmdfTimeOutCount  == 1)
                {
                    //For the first occurrence of this error code, firmware can log the event and continue
                    BuildErrorInfoLogEntry(FALSE, FALSE, 0, NULL, cEcAerTransientInternalError);

                    // HalNvme_DebugDumpBsrm(Debug_Printf, cDumpCabm);
                }
                else
                {
                    //For subsequent occurrences, the firmware should report an Asynchronous notification to the host
                    cmdfTimeOutCount = 0;
                    AsynchronousEventErrorStatus(0, cEcAerTransientInternalError);
                    if (nvmeCmdfErrorMsg.b.ERROR_CODE == cCmdfTimeoutDueToNoResource)
                        HalNvme_ControllerSetCstsCfs(0); // set controller fatal error
                }
                break;

            default: // persitent internal error for all others
                NotifyPersistentInternalError(nvmeCmdfErrorMsg.b.ERROR_CODE);
                break;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Nvme CtrlReg Error handler

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void NvmeErrorCtrlRegErrorHandler(void)
{
    uint32_t errorCount = HalNvme_CtrlRegGetErrorFifoCount();
    Debug_Log(cLogNvme, cLogInfo, ("[CtrlReg_ERR Fifo Count: %X]\n", errorCount));
    while (errorCount--)
    {
        CtrlRegErrMsg_t nvmeCtrlRegErrorMsg = HalNvme_CtrlRegGetErrorFifoMessage();
        IncreaseErrorCntDuringReset(nvmeCtrlRegErrorMsg.b.ERROR_CODE);

        switch (nvmeCtrlRegErrorMsg.b.ERROR_CODE)
        {
            case cCregCmdfQarbQueueStatusParity: //To pass IOL #24, ignore this error because it will generate the cCregDbOnNonExistQueue immediately.
                break;
            case cCregDbOnNonExistQueue:
                AsynchronousEventErrorStatus(NVME_GET_COMMAND_INDEX(nvmeCtrlRegErrorMsg.b.FID, 0), cEcAerWriteToInvalidDoorbell);
                break;
            case cCregInvalidDoorbell:
                AsynchronousEventErrorStatus(NVME_GET_COMMAND_INDEX(nvmeCtrlRegErrorMsg.b.FID, 0), cEcAerInvalidDoorbellWriteValue);
                break;
            default: // persitent internal error for all others
                NotifyPersistentInternalError(nvmeCtrlRegErrorMsg.b.ERROR_CODE);
                break;
        }
        Debug_Log(cLogNvme, cLogAllLevels,("NVMe CtrlReg_ERR: [%x] [%x]\n", nvmeCtrlRegErrorMsg.dw[0], nvmeCtrlRegErrorMsg.dw[1]));
        TRACELOG_RECORD_INFO(cTrCtrlError, nvmeCtrlRegErrorMsg.dw, 8);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Nvme Fwia Error handler

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
static void NvmeErrorFwiaErrorHandler(void)
{
    uint32_t errorCount = HalNvme_FwiaGetErrorCount();
    if(errorCount !=0)
    {
        Debug_Log(cLogNvme, cLogInfo, ("[FWIA_ERR Fifo Count: %X]\n", errorCount));
        while (errorCount--)
        {
            QueueErrorMsg_t nvmeFwiaErrorMsg = HalNvme_FwiaGetErrorMessage();
            Debug_Log(cLogNvme, cLogInfo,("NVMe FWIA_ERR: [%x] [%x]\n", GET_B31_00(nvmeFwiaErrorMsg.all),  GET_B63_32(nvmeFwiaErrorMsg.all)));
            TRACELOG_RECORD_INFO(cTrFwiaError, nvmeFwiaErrorMsg.all, 8);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Nvme Stsm Error handler

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void NvmeErrorStsmErrorHandler(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    uint16_t cmdIndex;
    NvmeStsmErrorMsg_t errMsg;
    uint32_t errCount;

    errCount = HalNvme_StsmGetErrorFifoCount();
    #if (PLP_LOG_MUTE == FALSE)
    Debug_Log(cLogNvme, cLogInfo, ("[STSM_ERR C:%d] \n", errCount));
    #endif

    while (errCount--)
    {
        errMsg = HalNvme_StsmGetErrorFifo();
        if (errMsg.b.ERROR_CODE != cStsmCqFull)
        {
            #if (PLP_LOG_MUTE == FALSE)
            Debug_Log(cLogNvme, cLogInfo, ("EC=%2X %08X %08X \n", errMsg.b.ERROR_CODE, errMsg.dw[0], errMsg.dw[1]));
            #endif
            TRACELOG_RECORD_INFO(cTrStsmError, errMsg.dw, 8);
        }

        IncreaseErrorCntDuringReset(errMsg.b.ERROR_CODE);
        switch (errMsg.b.ERROR_CODE)
        {
            case cStsmAbortedCommand:
                cmdIndex = errMsg.abortedCommand.CMD_INDEX;
                if (BA_TESTB_U32_L2M(rNvmeBitmap.ABBM, cmdIndex))
                {
                    HandleStsmAbortDone(cmdIndex);
                }
                break;
            case cStsmInvalidQueue:
                cmdIndex = errMsg.invalidQueue.CMD_INDEX;
                HandleStsmInvalidQueueError(errMsg);
                break;
            case cStsmCqFull:

                //Debug_Log(cLogNvme, cLogInfo, ("MAN_REQ_ID %X MAN_REQ_FLAG %X MAN_REQ_ID %X\n",
                //    errMsg.cqFull.MAN_REQ_ID, errMsg.cqFull.MAN_REQ_FLAG, errMsg.cqFull.PAIR_CQ_ID));
                //Debug_Log(cLogNvme, cLogInfo, ("cq:%X sq:%X \n",
                //    rNvmeController.queueStatus[errMsg.cqFull.PAIR_CQ_ID].cq.headTailPtr,
                //    rNvmeController.queueStatus[errMsg.cqFull.PAIR_CQ_ID].sq.headTailPtr));

                HandleStsmCqFullError(errMsg);
                break;
            case cStsmPcieReadError:
            case cStsmPcieWriteError:
                /*HalPcieErr_DumpErrorCounter(cPciePort0);
                if (pFwCfg->pcieFeatureSelect == cDualPort)
                {
                    HalPcieErr_DumpErrorCounter(cPciePort1);
                }*/
                break;
            default: // persitent internal error for all others
                NotifyPersistentInternalError(errMsg.b.ERROR_CODE);
                break;
        }
    }
}

//-----------------------------------------------------------------------------
/**
 * @Brief request abort the Cmd on DP Core.
 *
 * @param[in ]  N/A
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------
static void NvmeErrorAbortIoCmd(uint32_t cmdId, uint32_t errorCode)
{
    #if (PLP_NVME_ERROR_HANDLE)
    if (smPlpCoreStat[CPU_FUNC_ADMIN_MAIN] == TRUE && PLP_CHECK_STATUS(PLP_DISCHARGE)) // in PLP serviceLoop
    {
        uint8_t pauseClearSetting = 0;
        if ((HalNvme_BsrmIsCiabmSet(cmdId))&&(HalNvme_BsrmIsCabmSet(cmdId)))
        {
            if (errorCode == cDatmWePrpfPrpOffsetError)
            {
                pauseClearSetting  = gNvmeDatmErrorMsg[cmdId].wePrpInvalidOffset.b.PAUSE_CLR_SETTING;
            }
            else if ((errorCode == cDatmWePacketManagerIfError) || (errorCode == cDatmPrpfPacketManagerError))
            {
                pauseClearSetting = 0;
            }

            if(cmdId < NUMBER_OF_HW_IO_CMD)
            {
                HalNvme_AbortCommand(cmdId, pauseClearSetting); //Handle Activated command
            }
            else
            {
                ASSERT(0);
                //Note: This case is found when all the data has been transferred and cq auto posted, and Be still return a abort status to Data processor core.
            }

            Debug_Log(cLogHost, cLogInfo, ("Abort: %x, Error Code: %x\n", cmdId, errorCode));
        }
    }
    else // Normal case
    #endif
    {
        Error_t result = cEcNoError;
        IpcAdminCmdEntry_t ipcAdminCmdEntry;

        MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));

        if (errorCode == cDatmWePrpfPrpOffsetError)
        {
            ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
            {
                .hostCmdId                   = cmdId,
                .internalOnly                = 1,
                .internal.opc                = cIpcOpcDtamErrAbortIoCmd,
                .internal.pauseClearSetting  = gNvmeDatmErrorMsg[cmdId].wePrpInvalidOffset.b.PAUSE_CLR_SETTING,
                .internal.hwErrAbort.errCode = errorCode
            };
        }
        else
        {
            ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
            {
                .hostCmdId                   = cmdId,
                .internalOnly                = 1,
                .internal.opc                = cIpcOpcDtamErrAbortIoCmd,
                .internal.hwErrAbort.errCode = errorCode
            };
        }

        do
        {
            result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        } while (cEcError == result);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Increase error msg count during reset
           Error msg include 0x4c, 0x4B, 0x83, 0x8C, 0x13, 0x14, 0x05, 0xA1

    @param[in]  errMsg (0x4c, 0x4B, 0x83, 0x8C, 0x13, 0x14, 0x05, 0xA1)

    @return     N/A
**/
//-----------------------------------------------------------------------------
void IncreaseErrorCntDuringReset(NvmeControllerError_t errMsg)
{
    switch (errMsg)
    {
        case cDatmPrpfPrpEntryIllegalError:
            gNvmeResetErrCnt.error4CMsgCnt++;
            break;
        case cDatmPrpfPacketManagerError:
            gNvmeResetErrCnt.error4BMsgCnt++;
            break;
        case cDatmWePacketManagerIfError:
            gNvmeResetErrCnt.error83MsgCnt++;
            break;
        case cDatmWePrpfPrpOffsetError:
            gNvmeResetErrCnt.error8CMsgCnt++;
            break;
        case cStsmInvalidQueue:
            gNvmeResetErrCnt.error13MsgCnt++;
            break;
        case cStsmCqFull:
            gNvmeResetErrCnt.error14MsgCnt++;
            break;
        case cCregDbOnNonExistQueue:
            gNvmeResetErrCnt.error05MsgCnt++;
            break;
        case cPktmPcieError:
            gNvmeResetErrCnt.errorA1MsgCnt++;
            break;
        case cStsmAbortedCommand:
            gNvmeResetErrCnt.error10MsgCnt++;
            break;
        case cDatmReE2eDppAesErrors:
            gNvmeResetErrCnt.error6DMsgCnt++;
            break;
        case cDatmRePacketManagerIfError:
            gNvmeResetErrCnt.error6EMsgCnt++;
            break;
        case cDatmWeAxiErrorFromUmc:
            gNvmeResetErrCnt.error87MsgCnt++;
            break;
        default:
            Debug_Log(cLogCommon, cLogInfo,("Nvme EC = 0x%x no record.\n", errMsg));
            break;
    }
}

void NvmeErrorPrintResetDebugInfo(void)
{
    Debug_Log(cLogCommon, cLogInfo,("Rst errCnt 4C=%x 4B=%x 83=%x 8C=%x 13=%x 14=%x 05=%x A1=%x 10=%x\n",
    gNvmeResetErrCnt.error4CMsgCnt, gNvmeResetErrCnt.error4BMsgCnt, gNvmeResetErrCnt.error83MsgCnt, gNvmeResetErrCnt.error8CMsgCnt,
    gNvmeResetErrCnt.error13MsgCnt, gNvmeResetErrCnt.error14MsgCnt, gNvmeResetErrCnt.error05MsgCnt, gNvmeResetErrCnt.errorA1MsgCnt, gNvmeResetErrCnt.error10MsgCnt));
}

void NvmeErrorClearResetDebugInfo(void)
{
    MEM_CLR((void *)&gNvmeResetErrCnt, sizeof(gNvmeResetErrCnt));
}
