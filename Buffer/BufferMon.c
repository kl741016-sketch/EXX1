/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file
//! @brief Ftl Core Monitor Service
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "BuildPkg.h"
#include "KernelUser.h"
#include "MemIo.h"
#include "HalIpcc.h"
#include "HalIrqGic.h"
#include "HalTimer.h"
#include "SharedVarsSoc.h"

#include "Fio.h"
#include "BufferMain.h"

#include "BufferProcessorIpc.h"

#include "BufferMsg.h"
#include "reclainUnitManager.h"
#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "BufMgr.h"
#include "BufferMain.h"
#include "P2L.h"
#include "Raid.h"
#include "RMWrite.h"
#include "SerialFlash.h"
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDump.h"
#endif

#include "FtlSpor.h"
#if (ENABLE_GC == TRUE)
#include "Gc.h"
#endif
#include "WarmBootStatistics.h"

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
static void  BufferMon_MonHandler(MsgMon_t* pMsg);
static void  BufferMon_ProcMonMsg(void);
void  BufferMon_DumpInfo(uint32_t* param);
void  BufferMon_ServiceLoop(void);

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
static void BufferMon_IpcCmdInIsr(uint32_t param)
{
    HalIpcc_ClearIrq(_CLUSTER_, _CORE_, IPCC_IRQ_CMDCOMPTLT);
    Kernel_SetEventFlags(EVENT_OBJ_MON_BUFFER, EVENT_SCHEDULER_WAKEUP_MON_CPU2);
}

//-----------------------------------------------------------------------------
/**
    @brief Engine Core Send IPCC Msg Function

    @param[in]  localQID                Ipc User queue ID

    @return     void
**/
//-----------------------------------------------------------------------------
extern uint16_t            gMediaReqCnt[BE_CPU_NUM];

#include "RegPmu.h"
// extern void PlmtCtrl_ProcSlcErase(void);
DRAM_CODE void BufferMon_MonHandler(MsgMon_t* pMsg)
{
    // Todo: Use Func Pointer
    switch (((MsgMon_t*)pMsg)->hdr.b.opCode)
    {
        case cIpcOpcBufferDumpInfo:
        {
            if(pMsg->param[0] == 1)
            {
                BufferMsg_DumpInfo(pMsg->param[1]);
            }
            else if(pMsg->param[0] == 2) // dbinfo 2
            {
                uint8_t idx;
                FIO_DumpReqInfo(pMsg->param[1]);
                D_PRINTF("===\n");
                for (idx = 0; idx < BE_CPU_NUM; idx++)
                {
                    D_PRINTF(" gMediaReqCnt idx[%d] Cnt[%d]\n", idx, gMediaReqCnt[idx]);
                }
                D_PRINTF("gPlpRaidIssue|%x\n", gPlpRaidIssue);
            }
            else if(pMsg->param[0] == 3)
            {
                BufferMon_DumpInfo(&pMsg->param[0]);
                Debug_Log(cLogCommon, cLogInfo, ("\n"));

                DUMP_BUFF_PERF_COUNTER();
            }
            else if(pMsg->param[0] == 4)
            {
                // PlmtCtrl_ProcSlcErase(void);
                pServiceCnt = pMsg->param[1];
                D_PRINTF("pServiceCnt|%d\n", pServiceCnt);
            }
            else if(pMsg->param[0] == 5) // dbinfo 5;
            {
                D_PRINTF("[BufM ] SD start!\n");

                if (gBufferMsgInfo.msgCnt[BMSG_POOL_FREE])
                {
                    LutAdminCmdMsg_t* pMsg = (LutAdminCmdMsg_t*)BufferMsg_PopHead(BMSG_POOL_FREE);

                    pMsg->xferEntry.opCode      = cBufferOpShutdown; // admin shutdown
                    pMsg->sts.shutdown.stage    = cShutDownStage_Start;
                    pMsg->xferEntry.lut.uartSD  = TRUE;

                    BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t*)pMsg);
                }
                else
                {
                    Debug_Log(cLogFtl, cLogDebug, ("[BufM ] No Free MSG\n"));
                }
            }
            else if(pMsg->param[0] == 6) // dbinfo 6;
            {
                P2L_DumpInfo(&pMsg->param[0]);
            }
            else if(pMsg->param[0] == 7)
            {
                BufMgr_DumpInfo(pMsg->param[1], pMsg->param[2]);
            }
            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
            else if(pMsg->param[0] == 8) // dbinfo 8
            {
                Raid_DumpInfo();
            }
            #endif
            #if(RMW_ENABLE)
            else if (pMsg->param[0] == 9)
            {
                RMWrite_DumpInfo();
            }
            #endif
            else if(pMsg->param[0] == 10)
            {
                FtlSpor_DumpInfo(pMsg->param);
            }
            else if (pMsg->param[0] == 0xB)
            {
                PlmtCtrl_DumpBadBlock();
            }
            else if (pMsg->param[0] == 0xC)
            {
                uint32_t stream, pu, plmtID;

                for (stream = 0; stream < MAX_STREAM_NUM; stream++)
                {
                    plmtID = PLMTID(CURR_PLMT_PU_ID, stream);

                    Debug_Log(cLogMediaFtlLut, cLogInfo, ("    Plmt |%4d St|%02d: PU|%3x RU|0x%4x pg|%3x ofst|%x\n"
                        ,plmtID
                        ,stream
                        ,gPlmtMgr[plmtID].puIdx
                        ,gPlmtMgr[plmtID].paaL.ru
                        ,gPlmtMgr[plmtID].paaL.page
                        ,gPlmtMgr[plmtID].paaL.ofst));
                }
            }
            else if (pMsg->param[0] == 0xD)
            {
                PlmtCtrl_DumpEraseInfo();
            }
            #if (SUPPORT_READ_ONLY_MODE)
            else if (pMsg->param[0] == 0x87)
            {
                Debug_Log(cLogCommon, cLogError, ("\n"));
                Debug_Log(cLogCommon, cLogError, ("[BUFF] Uart Enter read only mode\n"));
                Buffer_EnterReadOnlyMode(TRUE);
            }
            #endif
            else if (pMsg->param[0] == 0xAA)
            {
                Debug_Log(cLogCommon, cLogError, ("[BUFF] FWIA|%x\n", cNvmeFwiaBufferFwllXferQueue));
                HalNvme_DebugDump(Debug_Printf, cDumpFwia);
                HalNvme_FwiaSqEnable(cNvmeFwiaBufferFwllXferQueue, TRUE);
            }
            break;
            
        }
        case cIpcOpcBufferDumpIPCC:
        {
            BufferCore_DumpAllQueue();
            break;
        }
        #if (ENABLE_GC == TRUE)
        case cIpcOpcGcDumpInfo:
        {
            GC_DumpInfo(pMsg->param[0], pMsg->param[1], pMsg->param[2], pMsg->param[3]);
            break;
        }
        #endif
        case cIpcOpcBuffDumpXor:
        {
            HalXor_DumpXor(pMsg->param[0]);
            break;
        }
        case cIpcOpcRuMgrDumpInfo:
        {
            RU_DumpManager(pMsg->param);
            // dumpPlmtMgr();
            break;
        }
        case cIpcOpcFwUpdtOTF:
        {
            // FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
            // Debug_Log(cLogFwImage, cLogInfo, ("cIpcOpcFwUpdtOTF...%x\n", rPmu.socRomSafemodeSetting[0]));
            // // HalCpu_DisableIrq();
            // WarmBoot_StoreStaticArea(_CPU_FUNC_, (uint8_t)pFwCfg->bootMode);
            // HalIpcc_UpdateConsumerQueueRdPtr(gBufferIpccCqMgr[cHpBuffer_CqMonCmd], sizeof(MsgMon_t));
            // HalCpu_WaitForFwUpdated(_CPU_FUNC_, &rPmu.socRomSafemodeSetting[0]);
            break;
        }
        #if (PLP_SERVICE_TEST)
        case cIpcOpcPlpTest:
        {
            Buffer_PlpTest(pMsg->param);
            break;
        }
        #endif
        case cIpcOpcAllPlpExceptionDump:
        {
            #if (PLP_FAIL_FACTOR)
            DebugDump_PlpExDump();
            #endif
            // D_PRINTF("[BUFF ] cIpcOpcAllPlpExceptionDump\n");
            BEGIN_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
            smPlpExceptionDumpBmp |= BIT(_CPU_FUNC_);
            END_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
            break;
        }
        // case cIpcOpcBufferDbgCenter:
        // {
        //     uint32_t mode, die, plane, block, page;
        //     uint16_t opCode;
        //
        //     opCode = pMsg->param[0];
        //     mode   = pMsg->param[1];
        //     die    = pMsg->param[2];
        //     plane  = pMsg->param[3];
        //     block  = pMsg->param[4];
        //     page   = pMsg->param[5];
        //
        //     if ((opCode == DATADBG_CMD_WRITE) && (!(mode & DATA_DBG_MODE_SLC)))
        //     {
        //         page = page * gNfInfo.numProgUnit;
        //     }
        //
        //     D_PRINTF("DBG OP|%x.MOD|%x.DIE|%x.PL|%x.BK|%x.PG|%x\n", opCode, mode, die, plane, block, page);
        //
        //     if ((mode & DATA_DBG_MODE_MULTI_PLANE) && (plane != 0))
        //     {
        //         D_PRINTF("Plane must be 0 in Multi-plane oPeration \n");
        //         break;
        //     }
        //
        //     if (mode & DATA_DBG_MODE_MULTI_PLANE)
        //     {
        //         D_PRINTF("Warning: Uart Slc Mode cann't use (TEMP).\n");
        //         break;
        //     }
        //
        //     BufferDbg_Center(opCode, mode, die, plane, block, page);
        //
        //     D_PRINTF("Buffer NAND DBG DONE\n");
        //     break;
        // }
        case cIpcOpcBufferUartSwitch:
        {
            Debug_BufferOutCtrl(pMsg->param[0]);
            uartEN = pMsg->param[0];
            break;
        }
        default:
        {
            D_PRINTF("[C%dC%d] OP|%d\n",_CLUSTER_, _CORE_, pMsg->hdr.b.opCode);
            break;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Engine Mon Cmd Handler
**/
//-----------------------------------------------------------------------------
void BufferMon_ProcMonMsg(void)
{
    MsgMon_t* pMsg;
    //D_PRINTF("BufferMon_MonHandler|%x\n", HalIpcc_PopConsumerQueueEntry);

    pMsg = (MsgMon_t*)HalIpcc_PopConsumerQueueEntry(gBufferIpccCqMgr[cHpBuffer_CqMonCmd], sizeof(MsgMon_t));

    if (pMsg != NULL)
    {
        //D_PRINTF("BufferMon_MonHandler|%x\n", BufferMon_MonHandler);
        BufferMon_MonHandler(pMsg);
    }

    HalIpcc_UpdateConsumerQueueRdPtr(gBufferIpccCqMgr[cHpBuffer_CqMonCmd], sizeof(MsgMon_t));
}

//-----------------------------------------------------------------------------
/**
    Dump Engine information.

    @param[in]  param    parameter for dump level
**/
//-----------------------------------------------------------------------------
DRAM_CODE void BufferMon_DumpInfo(uint32_t* param)
{
    M_PRINTF("\n[BUFF]\n");

    Kernel_DumpInfo();

    M_PRINTF("[ITCM] ");
    DumpAllocatorAo(&itcmAllocatorAo);

    M_PRINTF("[DTCM] ");
    DumpAllocatorAo(&dtcmAllocatorAo);

    //M_PRINTF("[SPM ] ");
    //M_PRINTF("NOT Support\n");
    //DumpAllocatorAo(&smSspmAllocatorAo);

    M_PRINTF("[IDS ] ");
    DumpAllocatorAo(&IDS_ALLOCATOR);

    // D_PRINTF("[LPFTL]DumpInfo p0|%2d p1|0x%8X p2|%2d \n:", param[0], param[1], param[2]);


    //BufferCore_DumpAllQueue();//IPCC
}

//-----------------------------------------------------------------------------
/**
    Engine Monitor - Create task.\n

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void BufferMon_StartTask(void)
{
    // HalIrqGic_SetTargetsAndPriority(cIrqIpccInt6, cIrqTargetCore2, cIrqPriorityLevel3);
    // HalIrqGic_RegisterHandler(cIrqIpccInt6, BufferMon_IpcCmdInIsr, ENABLE);

    HalIrqGic_SetTargetsAndPriority((cIrqIpccInt4 + _CPU_FUNC_), BIT(_CORE_), cIrqPriorityLevel3);
    HalIrqGic_RegisterHandler((cIrqIpccInt4 + _CPU_FUNC_), BufferMon_IpcCmdInIsr, ENABLE);

    Kernel_InitEventFlags(EVENT_OBJ_MON_BUFFER, KERNEL_NO_SPINLOCK);

    BufferMon_ServiceLoop();
}

//-----------------------------------------------------------------------------
/**
    Engine Monitor - Monitor Service loop.
**/
//-----------------------------------------------------------------------------
DRAM_CODE void BufferMon_ServiceLoop(void)
{
    KernelEventFlags_t events;

    Debug_Log(cLogCommon, cLogInfo, ("[BUFF] MonServiceLoop\n"));

    while (TRUE)
    {
        // events = Kernel_WaitEventFlags(EVENT_OBJ_MON_BUFFER, EVENT_SCHEDULER_WAKEUP_MON_CPU2, KERNEL_NO_TIMEOUT);
        events = Kernel_WaitEventFlags(EVENT_OBJ_MON_BUFFER, BIT(_CPU_FUNC_), KERNEL_NO_TIMEOUT);
        // D_PRINTF("events|%x\n", events);
        // if (events & EVENT_SCHEDULER_WAKEUP_MON_CPU2)
        if (events & BIT(_CPU_FUNC_))
        {
            //D_PRINTF("BufferMon_ProcMonMsg|%x\n", BufferMon_ProcMonMsg);

            BufferMon_ProcMonMsg();
        }
    }
}
