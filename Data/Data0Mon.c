/*
�   **********************************************************
�   (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
�   Confidential.
�   **********************************************************
*/

//=============================================================================
//
//! @file
//! @brief Xfer Core Monitor Service
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "KernelUser.h"
#include "MemIo.h"
#include "HalIpcc.h"
#include "HalIrqGic.h"
#include "HalTimer.h"

#include "SharedVarsSoc.h"
#include "MonCmdXfer.h"
#include "Fio.h"
#include "DataMsg.h"
#include "DataProcessorIpc.h"

#include "RegPmu.h"
#include "Cache.h"
#include "DebugDump.h"

#include "HalUart.h"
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
static void  Data0Mon_MonHandler(MsgMon_t* pMsg);
static void  Data0Mon_ProcMonMsg(void);
       void  Data0Mon_StartTask(void);
static void  Data0Mon_ServiceLoop(void);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    IPC command in Interrupt service routine

    @param[in]  param   parameter
**/
//-----------------------------------------------------------------------------
static void Data0Mon_IpcCmdInIsr(uint32_t param)
{
    HalIpcc_ClearIrq(_CLUSTER_, _CORE_, IPCC_IRQ_CMDCOMPTLT);
    // Kernel_SetEventFlags(EVENT_OBJ_MON_DATA0, EVENT_SCHEDULER_WAKEUP_MON_CPU1);
    Kernel_SetEventFlags(EVENT_OBJ_MON_DATA0, BIT(_CPU_FUNC_));
}

//-----------------------------------------------------------------------------
/**
    @brief Dump data processor Performance related Info

    @param[in]  pMsg           Msg with debug level

    @return     N/A
**/
//-----------------------------------------------------------------------------

void Data0Mon_DumpPerfInfo(MsgMon_t* pMsg)
{
    uint32_t Debug_level = 1;

    D_PRINTF("\n===============CORE 1 (Data Processor)===============\n");
    Kernel_DumpInfo();

    M_PRINTF("[ITCM] ");
    DumpAllocatorAo(&itcmAllocatorAo);

    M_PRINTF("[DTCM] ");
    DumpAllocatorAo(&dtcmAllocatorAo);

    //Set Debug level
    if(pMsg->param[1] == 0);
    else
    {
        Debug_level = pMsg->param[1];
    }

    DataMsg_DumpInfo(Debug_level);
}
//-----------------------------------------------------------------------------
/**
    @brief Xfer Core Send IPCC Msg Function

    @param[in]  localQID                Ipc User queue ID

    @return     void
**/
//-----------------------------------------------------------------------------
extern uint8_t pServiceCnt;
void Data0Mon_MonHandler(MsgMon_t *pMsg)
{
    // Todo: Use Func Pointer
    switch (((MsgMon_t*)pMsg)->hdr.b.opCode)
    {
        case cIpcOpcDataDumpIPCC:
        {
            // HostProtocol_DataDumpIpccInfo();
            break;
        }

        case cIpcOpcDataDumpPerfInfo:
        {
            if (pMsg->param[2])
            {
                pServiceCnt = pMsg->param[2];
                D_PRINTF("Data Service|%d\n", pServiceCnt);
                break;
            }
            Data0Mon_DumpPerfInfo(pMsg);
            if (pMsg->param[1] < 2) FIO_DumpReqInfo(0);
            break;
        }

        case cIpcOpcDataDumpReqInfo:
        {
            D_PRINTF("[DATA0]\n");
            FIO_DumpReqInfo(pMsg->param[0]);
            break;
        }
        case cIpcOpcFwUpdtOTF:
        {
        #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
            Debug_Log(cLogFwImage, cLogInfo, ("cIpcOpcFwUpdtOTF...%x\n", rPmu.socRomSafemodeSetting[0]));
            // HalCpu_DisableIrq();
            // Debug_DumpMemU8(HW_IDS_R8_MINI_CODE_ADDR, 0x100);
            HalIpcc_UpdateConsumerQueueRdPtr(gDa0IpccCqMgr[cHpDa0_CqMonCmd], sizeof(MsgMon_t));
            HalIrqGic_DistributorControl(DISABLE);
            HalIrqGic_CpuInterfaceControl(DISABLE);
            HalCpu_WaitForFwUpdated(_CPU_FUNC_, &rPmu.socRomSafemodeSetting[0]);
        #endif
            break;
        }
        case cIpcOpcAllPlpExceptionDump:
        {
            #if (PLP_FAIL_FACTOR)
            DebugDump_PlpExDump();
            #endif
            // D_PRINTF("[DATA0] cIpcOpcAllPlpExceptionDump\n");
            BEGIN_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
            smPlpExceptionDumpBmp |= BIT(_CPU_FUNC_);
            END_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
            break;
        }
        case cIpcOpcDataUartSwitch:
        {
            Debug_BufferOutCtrl(pMsg->param[0]);
            uartEN = pMsg->param[0];
            break;
        }
        default:
        {
            D_PRINTF("[DATA0]OP|%d\n", pMsg->hdr.b.opCode);
            break;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Xfer Mon Cmd Handler
**/
//-----------------------------------------------------------------------------
void Data0Mon_ProcMonMsg(void)
{
    MsgMon_t* pMsg;
    pMsg = (MsgMon_t*)HalIpcc_PopConsumerQueueEntry(gDa0IpccCqMgr[cHpDa0_CqMonCmd], sizeof(MsgMon_t));

    if (pMsg != NULL)
    {
        Data0Mon_MonHandler(pMsg);
    }
    HalIpcc_UpdateConsumerQueueRdPtr(gDa0IpccCqMgr[cHpDa0_CqMonCmd], sizeof(MsgMon_t));
}

//-----------------------------------------------------------------------------
/**
    Xfer Monitor - Create task.\n

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void Data0Mon_StartTask(void)
{
    // HalIrqGic_SetTargetsAndPriority(cIrqIpccInt5, cIrqTargetCore1, cIrqPriorityLevel3);
    // HalIrqGic_RegisterHandler(cIrqIpccInt5, Data0Mon_IpcCmdInIsr, ENABLE);
    HalIrqGic_SetTargetsAndPriority((cIrqIpccInt4 + _CPU_FUNC_), BIT(_CORE_), cIrqPriorityLevel3);
    HalIrqGic_RegisterHandler((cIrqIpccInt4 + _CPU_FUNC_), Data0Mon_IpcCmdInIsr, ENABLE);

    Kernel_InitEventFlags(EVENT_OBJ_MON_DATA0, KERNEL_NO_SPINLOCK);

    Data0Mon_ServiceLoop();
}

//-----------------------------------------------------------------------------
/**
    Xfer Monitor - Monitor Service loop.
**/
//-----------------------------------------------------------------------------
static void Data0Mon_ServiceLoop(void)
{
    KernelEventFlags_t events;

    Debug_Log(cLogCommon, cLogInfo, ("[DATA] MonServiceLoop\n"));

    while (TRUE)
    {
        // events = Kernel_WaitEventFlags(EVENT_OBJ_MON_DATA0, EVENT_SCHEDULER_WAKEUP_MON_CPU1, KERNEL_NO_TIMEOUT);
        events = Kernel_WaitEventFlags(EVENT_OBJ_MON_DATA0, BIT(_CPU_FUNC_), KERNEL_NO_TIMEOUT);

        // if (events & EVENT_SCHEDULER_WAKEUP_MON_CPU1)
        if (events & BIT(_CPU_FUNC_))
        {
            Data0Mon_ProcMonMsg();
        }
    }
}
