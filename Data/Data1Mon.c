/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file
//! @brief Data1 Core Monitor Service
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

#include "Taa.h"
#include "Fio.h"
#include "Cache.h"

#include "DataMsg.h"
#include "DataProcessorIpc.h"

// #include "SysInfo.h"
// #include "SysInfoTypes.h"
#include "HalSflash.h"
#include "SerialFlash.h"


#include "RegPmu.h"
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
static void  Data1Mon_MonHandler(MsgMon_t* pMsg);
static void  Data1Mon_ProcMonMsg(void);
static void  Data1Mon_DumpInfo(MsgMon_t* pMsg);
       void  Data1Mon_StartTask(void);
static void  Data1Mon_ServiceLoop(void);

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
static void Data1Mon_IpcCmdInIsr(uint32_t param)
{
    HalIpcc_ClearIrq(_CLUSTER_, _CORE_, IPCC_IRQ_CMDCOMPTLT);
    // Kernel_SetEventFlags(EVENT_OBJ_MON_DATA1, EVENT_SCHEDULER_WAKEUP_MON_CPU3);
    Kernel_SetEventFlags(EVENT_OBJ_MON_DATA1, BIT(_CPU_FUNC_));
}

//-----------------------------------------------------------------------------
/**
    @brief Engine Core Send IPCC Msg Function

    @param[in]  localQID                Ipc User queue ID

    @return     void
**/
//-----------------------------------------------------------------------------
extern uint8_t pServiceCnt;

void Data1Mon_MonHandler(MsgMon_t* pMsg)
{
    // Todo: Use Func Pointer
    switch (((MsgMon_t*)pMsg)->hdr.b.opCode)
    {
        case cIpcOpcDataDumpIPCC:
        {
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
            Data1Mon_DumpInfo(pMsg);
            if (pMsg->param[1] < 2) FIO_DumpReqInfo(0);

            break;
        }

        case cIpcOpcDataDumpReqInfo:
        {
            D_PRINTF("[DATA1]\n");
            FIO_DumpReqInfo(pMsg->param[0]);
            break;
        }

        case cIpcOpcFwUpdtOTF:
        {
            Debug_Log(cLogFwImage, cLogInfo, ("cIpcOpcFwUpdtOTF...%x\n", rPmu.socRomSafemodeSetting[0]));
            // HalCpu_DisableIrq();
            // Debug_DumpMemU8(HW_IDS_R8_MINI_CODE_ADDR, 0x100);
            HalIpcc_UpdateConsumerQueueRdPtr(gDa1IpccCqMgr[cHpDa1_CqMonCmd], sizeof(MsgMon_t));
            HalIrqGic_DistributorControl(DISABLE);
            HalIrqGic_CpuInterfaceControl(DISABLE);
            HalCpu_WaitForFwUpdated(_CPU_FUNC_, &rPmu.socRomSafemodeSetting[0]);
            break;
        }
        case cIpcOpcAllPlpExceptionDump:
        {
            #if (PLP_FAIL_FACTOR)
            DebugDump_PlpExDump();
            #endif
            // D_PRINTF("[DATA1] cIpcOpcAllPlpExceptionDump\n");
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
            D_PRINTF("[DATA1]OP|%d\n", pMsg->hdr.b.opCode);
            break;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Engine Mon Cmd Handler
**/
//-----------------------------------------------------------------------------
void Data1Mon_ProcMonMsg(void)
{
    MsgMon_t* pMsg;

    pMsg = (MsgMon_t*)HalIpcc_PopConsumerQueueEntry(gDa1IpccCqMgr[cHpDa1_CqMonCmd], sizeof(MsgMon_t));

    if (pMsg != NULL)
    {
        Data1Mon_MonHandler(pMsg);
    }

    HalIpcc_UpdateConsumerQueueRdPtr(gDa1IpccCqMgr[cHpDa1_CqMonCmd], sizeof(MsgMon_t));
}

//-----------------------------------------------------------------------------
/**
    Dump Engine information.

    @param[in]  param    parameter for dump level
**/
//-----------------------------------------------------------------------------
static void Data1Mon_DumpInfo(MsgMon_t* pMsg)
{
    uint32_t Debug_level = 1;

    Kernel_DumpInfo();

    M_PRINTF("\n[DATA1]\n");

    M_PRINTF("[ITCM] ");
    DumpAllocatorAo(&itcmAllocatorAo);

    M_PRINTF("[DTCM] ");
    DumpAllocatorAo(&dtcmAllocatorAo);

    M_PRINTF("[SPM ] ");
    M_PRINTF("NOT Support\n");
    //DumpAllocatorAo(&smSspmAllocatorAo);

    M_PRINTF("[IDS ] ");
    DumpAllocatorAo(&IDS_ALLOCATOR);

    //Set Debug level
    if(pMsg->param[1] == 0);
    else
    {
        Debug_level = pMsg->param[1];
    }

    DataMsg_DumpInfo(Debug_level);
    // Cache_DumpInfo(1);
}


//-----------------------------------------------------------------------------
/**
    Engine Monitor - Create task.\n

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void Data1Mon_StartTask(void)
{
    // HalIrqGic_SetTargetsAndPriority(cIrqIpccInt7, cIrqTargetCore3, cIrqPriorityLevel3);
    // HalIrqGic_RegisterHandler(cIrqIpccInt7, Data1Mon_IpcCmdInIsr, ENABLE);
    HalIrqGic_SetTargetsAndPriority((cIrqIpccInt4 + _CPU_FUNC_), BIT(_CORE_), cIrqPriorityLevel3);
    HalIrqGic_RegisterHandler((cIrqIpccInt4 + _CPU_FUNC_), Data1Mon_IpcCmdInIsr, ENABLE);

    Kernel_InitEventFlags(EVENT_OBJ_MON_DATA1, KERNEL_NO_SPINLOCK);

    Data1Mon_ServiceLoop();
}

//-----------------------------------------------------------------------------
/**
    Engine Monitor - Monitor Service loop.
**/
//-----------------------------------------------------------------------------
static void Data1Mon_ServiceLoop(void)
{
    KernelEventFlags_t events;

    Debug_Log(cLogCommon, cLogInfo, ("[DATA] MonServiceLoop\n"));

    while (TRUE)
    {
        // events = Kernel_WaitEventFlags(EVENT_OBJ_MON_DATA1, EVENT_SCHEDULER_WAKEUP_MON_CPU3, KERNEL_NO_TIMEOUT);
        events = Kernel_WaitEventFlags(EVENT_OBJ_MON_DATA1, BIT(_CPU_FUNC_), KERNEL_NO_TIMEOUT);

        // if (events & EVENT_SCHEDULER_WAKEUP_MON_CPU3)
        if (events & BIT(_CPU_FUNC_))
        {
            Data1Mon_ProcMonMsg();
        }
    }
}
