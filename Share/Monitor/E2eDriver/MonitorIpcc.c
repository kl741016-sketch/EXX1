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

//=============================================================================
//
//! @file ProtocolProcessorIpc.c
//! @brief Source file for Host Protocol core(R8-1-Core0) IPC.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "MonitorIpcc.h"
#include "Debug.h"
#include "MemIo.h"
#include "Monitor.h"
//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef enum
{
    cNvmeTestCmdAbort = 0,
    cNvmeTestInvalidOpcode
} NvmeTestOpCode_t;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
static void TestAbortCommand(uint32_t testTimeInMs);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
HalFwQueueMgr64B_t* gMonitorIpccSqMgr[cNumberOfBe0IpcSqId];

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Monitor module allocate the IPC queue buffer and configure the IPC queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Monitor_IpcInitQueue(void)
{
    void* pQueueBuf;
    IpccQueueInfo_t qInfo;
    Error_t error;
    uint32_t idx;

    qInfo.qLoc      = Ipc_GetLocation();
    qInfo.qSize     = 128;
    qInfo.ptrPostEn = 1;
    qInfo.qType     = cIpccProducerQueue;
    qInfo.entrySize = sizeof(IpcAdminCmdEntry_t);

    // Setup  Setup IPC Sq, backend Core0 -> others Core0 to submit Admin command
    for (idx = 0; idx < cNumberOfBe0IpcSqId; idx++)
    {
        qInfo.qId = cIpcBe0ToAdminCmdQueue + idx;
        pQueueBuf = (HalFwQueueMgr64B_t*)MEM_AllocDtcm(sizeof(HalFwQueueMgr64B_t) + qInfo.qSize, IPCC_QUEUE_ALIGN);
        ASSERT(pQueueBuf != NULL);

        error = HalIpcc_InitQueue(qInfo, pQueueBuf);
        if (error != cEcNoError)
        {
            Debug_Log(cLogHost, cLogError, ("PP Core IPC(%d) init EC=%X\n", qInfo.qId, error));
            ASSERT(FALSE);
        }
        else
        {
            gMonitorIpccSqMgr[idx] = pQueueBuf;
            Ipc_SetQueueBmp(qInfo.qType, qInfo.qId);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Send Admin message thru Ipc from monitor module to protocol core

    @param[in]  pCmdStr                 command string buffer pointer
    @param[in]  pEntry                  argument count
    @param[in]  size                    argument values list pointer
                                        argv[0] : operation
    @return     Execute Error code
                cEcNoError: execute success
                cEcError:   execute failed
**/
//-----------------------------------------------------------------------------
void CmdMcod(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (argc > 0)
    {
        //Error_t result = cEcNoError;
        IpcAdminCmdEntry_t* pEntry = NULL;
        Debug_Log(cLogHost, cLogInfo, ("\n[UartCmdToPp] %d\n", argv[0]));
        pEntry = (IpcAdminCmdEntry_t*)HalIpcc_RequestProducerQueueEntry(gMonitorIpccSqMgr[cBeC0IpcToPp], sizeof(IpcAdminCmdEntry_t));
        if (pEntry == NULL)
        {
            Debug_Log(cLogHost, cLogInfo, ("\n no availble SQ entry to submit admin Cmd.\n"));
            return;
        }
        pEntry->internalOnly = 1;
        pEntry->internal.opc = cIpcOpcBeMonitorCmdInfo;
        pEntry->internal.msg[0] = cMonCmdOpcMcod;
        pEntry->internal.msg[1] = argv[0];
        HalIpcc_UpdateProducerQueueWrPtr(gMonitorIpccSqMgr[cBeC0IpcToPp], sizeof(IpcAdminCmdEntry_t));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Send Admin message thru Ipc from monitor module to protocol core

    @param[in]  pCmdStr                 command string buffer pointer
    @param[in]  pEntry                  argument count
    @param[in]  size                    argument values list pointer
                                        argv[0] : operation
    @return     Execute Error code
                cEcNoError: execute success
                cEcError:   execute failed
**/
//-----------------------------------------------------------------------------
void CmdNsMgr(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (argc > 0)
    {
        //Error_t result = cEcNoError;
        IpcAdminCmdEntry_t* pEntry = NULL;
        Debug_Log(cLogHost, cLogInfo, ("\n[CmdNsMgr] %d\n", argv[0]));
        if (argv[0] > 1)
        {
            Debug_Log(cLogHost, cLogInfo, ("Invalid parameter %d\n", argv[0]));
            return;
        }

        //Send to admin core
        pEntry = (IpcAdminCmdEntry_t*)HalIpcc_RequestProducerQueueEntry(gMonitorIpccSqMgr[cBeC0IpcToAdmin], sizeof(IpcAdminCmdEntry_t));
        if (pEntry == NULL)
        {
            Debug_Log(cLogHost, cLogInfo, ("\n no availble SQ entry to submit admin Cmd.\n"));
            return;
        }
        pEntry->internalOnly = 1;
        pEntry->internal.opc = cIpcOpcBeMonitorCmdInfo;
        pEntry->internal.msg[0] = cMonCmdOpcNsMgr;
        pEntry->internal.msg[1] = argv[0];
        HalIpcc_UpdateProducerQueueWrPtr(gMonitorIpccSqMgr[cBeC0IpcToAdmin], sizeof(IpcAdminCmdEntry_t));

        //Send to pp core
        pEntry = (IpcAdminCmdEntry_t*)HalIpcc_RequestProducerQueueEntry(gMonitorIpccSqMgr[cBeC0IpcToPp], sizeof(IpcAdminCmdEntry_t));
        if (pEntry == NULL)
        {
            Debug_Log(cLogHost, cLogInfo, ("\n no availble SQ entry to submit admin Cmd.\n"));
            return;
        }
        pEntry->internalOnly = 1;
        pEntry->internal.opc = cIpcOpcBeMonitorCmdInfo;
        pEntry->internal.msg[0] = cMonCmdOpcNsMgr;
        pEntry->internal.msg[1] = argv[0];
        HalIpcc_UpdateProducerQueueWrPtr(gMonitorIpccSqMgr[cBeC0IpcToPp], sizeof(IpcAdminCmdEntry_t));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Send Admin message thru Ipc from monitor module to protocol core

    @param[in]  pCmdStr                 command string buffer pointer
    @param[in]  pEntry                  argument count
    @param[in]  size                    argument values list pointer
                                        argv[0] : operation
    @return     Execute Error code
                cEcNoError: execute success
                cEcError:   execute failed
**/
//-----------------------------------------------------------------------------
void CmdSriov(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (argc > 0)
    {
        //Error_t result = cEcNoError;
        IpcAdminCmdEntry_t* pEntry = NULL;
        Debug_Log(cLogHost, cLogInfo, ("\n[CmdSriov] %d\n", argv[0]));
        if (argv[0] > 1)
        {
            Debug_Log(cLogHost, cLogInfo, ("Invalid parameter %d\n", argv[0]));
            return;
        }

        //Send to admin core
        pEntry = (IpcAdminCmdEntry_t*)HalIpcc_RequestProducerQueueEntry(gMonitorIpccSqMgr[cBeC0IpcToAdmin], sizeof(IpcAdminCmdEntry_t));
        if (pEntry == NULL)
        {
            Debug_Log(cLogHost, cLogInfo, ("\n no availble SQ entry to submit admin Cmd.\n"));
            return;
        }
        pEntry->internalOnly = 1;
        pEntry->internal.opc = cIpcOpcBeMonitorCmdInfo;
        pEntry->internal.msg[0] = cMonCmdOpcSriov;
        pEntry->internal.msg[1] = argv[0];
        HalIpcc_UpdateProducerQueueWrPtr(gMonitorIpccSqMgr[cBeC0IpcToAdmin], sizeof(IpcAdminCmdEntry_t));
    }
}

/**
 *  @brief Monitor command handler - NVMETEST
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : operation
 *                          argv[1] : parameter
 */
void CmdNvmeTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[])
{
    if (argc > 0)
    {
        Debug_Log(cLogHost, cLogInfo, ("\n[CmdNvmeTest] %d %d\n", argv[0], argv[1]));
        NvmeTestOpCode_t opCode = argv[0];

        switch (opCode)
        {
            case cNvmeTestCmdAbort:
                TestAbortCommand(argv[1]);
            default:
                break;
        }
    }
}

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
/**
 *  @brief Start command abort test
 *
 *  @param[in]  testTimeInMs    test duration in millisecond
 */
static void TestAbortCommand(uint32_t testTimeInMs)
{
    Debug_Log(cLogHost, cLogInfo, ("\n Test Cmd Abort for %d ms\n", testTimeInMs));

    IpcAdminCmdEntry_t* pEntry = NULL;

    pEntry = (IpcAdminCmdEntry_t*)HalIpcc_RequestProducerQueueEntry(gMonitorIpccSqMgr[cBeC0IpcToAdmin], sizeof(IpcAdminCmdEntry_t));
    if (pEntry == NULL)
    {
        Debug_Log(cLogHost, cLogInfo, ("\n no availble SQ entry to submit admin Cmd.\n"));
        return;
    }
    pEntry->internalOnly = 1;
    pEntry->internal.opc = cIpcOpcBeMonitorCmdInfo;
    pEntry->internal.msg[0] = cMonCmdOpcCmdAbort;
    pEntry->internal.msg[1] = testTimeInMs;
    HalIpcc_UpdateProducerQueueWrPtr(gMonitorIpccSqMgr[cBeC0IpcToAdmin], sizeof(IpcAdminCmdEntry_t));
}
