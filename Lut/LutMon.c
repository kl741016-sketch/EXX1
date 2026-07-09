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
#include "BuildPkg.h"
#include "KernelUser.h"
#include "MemIo.h"
#include "HalIpcc.h"
#include "HalIrqGic.h"
#include "HalTimer.h"
#include "SharedVarsSoc.h"

#include "Taa.h"
#include "Fio.h"
#include "LutMain.h"

#include "LutProcessorIpc.h"
#include "Ftl.h"
#include "LutMsg.h"
// #include "miniReclainUnitManager.h"
#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "WarmBootStatistics.h"
#include "SysInfo.h"
#include "LutDbg.h"
#include "IdlePowerDown.h"
// #include "BufMgr.h"
#include "LutMain.h"
#if (ENABLE_GC == TRUE)
#include "Gc.h"
#endif
#include "WarmBootStatistics.h"
#if (NPD_FEATURE_ENABLE)
#include "Npd.h"
#endif
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDumpFlush.h"
#endif
#if (WORKLOADLOG_ENABLE == TRUE)
#include "WorkLoadLogFlush.h"
#endif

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
static void  LutMon_MonHandler(MsgMon_t* pMsg);
static void  LutMon_ProcMonMsg(void);
static void  LutMon_DumpInfo(uint32_t* param);
static void  LutMon_ServiceLoop(void);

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
static void LutMon_IpcCmdInIsr(uint32_t param)
{
    HalIpcc_ClearIrq(_CLUSTER_, _CORE_, IPCC_IRQ_CMDCOMPTLT);
    // Kernel_SetEventFlags(EVENT_OBJ_MON_FTL, EVENT_SCHEDULER_WAKEUP_MON_CPU7);
    Kernel_SetEventFlags(EVENT_OBJ_MON_FTL, BIT(_CPU_FUNC_));
}

//-----------------------------------------------------------------------------
/**
    @brief Engine Core Send IPCC Msg Function

    @param[in]  localQID                Ipc User queue ID

    @return     void
**/
//-----------------------------------------------------------------------------

#include "RegPmu.h"
// extern void PlmtCtrl_ProcSlcErase(void);
DRAM_CODE void LutMon_MonHandler(MsgMon_t* pMsg)
{
    // Todo: Use Func Pointer
    if (gIdleFlag) gIdleFlag = FALSE;
    switch (((MsgMon_t*)pMsg)->hdr.b.opCode)
    {
        case cIpcOpcLutDumpFtlInfo:
        {
            FTL_DumpInfo(&pMsg->param[0]);
            break;
        }
        case cIpcOpcLutDumpInfo:
        {
            LutMon_DumpInfo(&pMsg->param[0]);
            if(pMsg->param[0] == 1)
            {
                LutMsg_DumpInfo(pMsg->param[1]); // dlinfo 1 1, dlinfo 1 2
            }
            else if(pMsg->param[0] == 2)
            {
                FIO_DumpReqInfo(pMsg->param[1]); // dlinfo 2 0, dlinfo 2 a
            }
            else if(pMsg->param[0] == 3)
            {
                DUMP_LUT_PERF_COUNTER();
            }
            else if(pMsg->param[0] == 4)
            {
                pServiceCnt = pMsg->param[1];
                D_PRINTF("Lut pServiceCnt|%d\n", pServiceCnt);
            }
            else if (pMsg->param[0] == 5)
            {
                uint32_t status;
                status = HalTimer_GetInterruptStatus(_CLUSTER_, _CORE_);
                D_PRINTF("\nInter Status|0x%x\n", status);
            }
            #if (RAID_FEATURE_ENABLE == ENABLE)
            else if (pMsg->param[0] == 8)
            {
                Raid_DumpInfo();
            }
            #endif
            else if (pMsg->param[0] == 6)
            {
                D_PRINTF("[LUT ] PlpSPORInfo blk|%04x page|%04x die|%04x plane|%04x\n", gPlpSPORInfo.blk, gPlpSPORInfo.page, gPlpSPORInfo.die, gPlpSPORInfo.plane);
                D_PRINTF("[LUT ] PlpSateInfo miniSru|%04x plpType|%02x RaidDie|%02x RaidWl|%04x\n", gPlpStateInfo.miniSru, gPlpStateInfo.plpType, gPlpStateInfo.plpLastRaidDie, gPlpStateInfo.plpLastRaidWl);
                PlpAreaInfo_t* areaInfo = (PlpAreaInfo_t*)(((uint32_t)&gPlpStateInfo) + PLP_HEADER_AREA_SIZE); // move to first areaInfo
                for(uint8_t idx = 0; idx < (2 + (MAX_STREAM_NUM * 3) + 6); idx++)
                {
                    if(areaInfo[idx].tag != DWORD_MASK)
                    {
                        Debug_Log(cLogSpor, cLogInfo, ("[LUT ] Area[%02x] Tag|%x aucnt|%04x Paa|%x\n", idx, areaInfo[idx].tag,
                        areaInfo[idx].auCnt,  areaInfo[idx].startPaa));
                    }
                }
            }
            // else
                // BufMgr_DumpInfo(pMsg->param[0]);
            break;
        }
        case cIpcOpcLutDumpIPCC:
        {
            LutCore_DumpAllQueue();
            break;
        }
        #if (CHK_FW_TYPE(FW_NORMAL))
        #if (XOR_CQ_ENABLE_CPU == TRUE)
        case cIpcOpcFtlTestXor :
        {
            if (XOR_CQ_ACT)
            {
                xorTrkInfo.forceUpdCQ = TRUE;
                HalXor_UpdateJobStatus(pXorQueueMgr);
            }

            HalXor_ProcReq(pMsg->param[0], pMsg->param[1], pMsg->param[2], pMsg->param[3], pMsg->param[4], pMsg->param[5],
                           pMsg->param[6], pMsg->param[7], pMsg->param[8], pMsg->param[9], pMsg->param[10], 0, Lut_ProcXorCb);
            break;
        }
        case cIpcOpcFtlDumpXor :
        {
            HalXor_DumpXor(pMsg->param[0]);
            break;
        }
        #endif
        #endif
        // case cIpcOpcRuMgrDumpInfo:
        // {
        //     RU_DumpManager(pMsg->param);
        //     // dumpPlmtMgr();
        //     break;
        // }
        case cIpcOpcMiniRuMgrDumpInfo:
        {
            MiniRU_DumpManager(&pMsg->param[0]);
            break;
        }
        case cIpcOpcLutSysInfo:
        {
            if(SyIn_Synchronize(pMsg->param[0], (U8)pMsg->param[1], (U8)pMsg->param[2], SI_REQUEST_DEFAULT_ID, NULL, TRUE))
            {
                D_PRINTF("NULL Msg skip\n");
            }
            break;
        }
        case cIpcOpcLutDumpSysInfo:
        {
            // dumpinfo     level  argv[0] argv[1]
            // cSiDumpMain  level  argv[0] argv[1]
            SyIn_Dump(pMsg->param[0], pMsg->param[1], pMsg->param[2], pMsg->param[3]);
            break;
        }
        case cIpcOpcFwUpdtOTF:
        {
            // FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
            // WarmBoot_StoreStaticArea(_CPU_FUNC_, (uint8_t)pFwCfg->bootMode);
            // Debug_Log(cLogFwImage, cLogInfo, ("cIpcOpcFwUpdtOTF...%x\n", rPmu.socRomSafemodeSetting[0]));
            // HalIpcc_UpdateConsumerQueueRdPtr(gLutIpccCqMgr[cHp2Lut_CqMonCmd], sizeof(MsgMon_t));
            // HalCpu_WaitForFwUpdated(_CPU_FUNC_, &rPmu.socRomSafemodeSetting[0]);
            break;
        }
        case cIpcOpcLutDbgCenter:
        {
            uint32_t mode, die, plane, block, page;
            uint16_t opCode;

            opCode = pMsg->param[0];
            mode   = pMsg->param[1];
            die    = pMsg->param[2];
            plane  = pMsg->param[3];
            block  = pMsg->param[4];
            page   = pMsg->param[5];

            if ((opCode == DATADBG_CMD_WRITE) && (!(mode & DATA_DBG_MODE_SLC)))
            {
                page = page * gNfInfo.numProgUnit;
            }

            D_PRINTF("DBG OP|%x.MOD|%x.DIE|%x.PL|%x.BK|%x.PG|%x\n", opCode, mode, die, plane, block, page);

            if ((mode & DATA_DBG_MODE_MULTI_PLANE) && (plane != 0))
            {
                D_PRINTF("Plane must be 0 in Multi-plane oPeration \n");
                break;
            }

            // if (mode & DATA_DBG_MODE_MULTI_PLANE)
            // {
            //     D_PRINTF("Warning: Uart Slc Mode cann't use (TEMP).\n");
            //     break;
            // }

            LutDbg_Center(opCode, mode, die, plane, block, page);

            D_PRINTF("LUT NAND DBG DONE\n");
            break;
        }
        #if (ENABLE_GC == TRUE)
        case cIpcOpcGcDumpInfo:
        {
            GC_DumpInfo(pMsg->param[0], pMsg->param[1], pMsg->param[2], pMsg->param[3]);
            break;
        }
        #endif
        #if (NPD_FEATURE_ENABLE)
        case cIpcOpcNpdInfo:
        {
            if (pMsg->param[0] == cNpdOp_PatrolRead)
            {
                #if (NPD_FEATURE_PATROL_READ_ENABLE)
                Npd_LutPatrolInfo(&pMsg->param[1]);
                #else
                D_PRINTF("[NPD] Patrol read is disable\n");
                #endif
            }
            else if (pMsg->param[0] == cNpdOp_ReadBack)
            {
                #if (NPD_FEATURE_REFRESH_CRITERIA_ENABLE)
                Npd_LutRefreshQueueInfo();
                #else
                D_PRINTF("[NPD] Refresh Criteria is disable\n");
                #endif
            }
            else if (pMsg->param[0] == cNpdOp_ScanRead)
            {
                #if (NPD_FEATURE_READ_DISTURB_ENABLE)
                Npd_LutReadDisturbInfo(pMsg->param[1], pMsg->param[2], pMsg->param[3]);
                #else
                D_PRINTF("[NPD] Read Disturb is disable\n");
                #endif
            }
            else
            {
                D_PRINTF("[NPD] No this NPD feature[%x] in LUT\n", pMsg->param[0]);
            }
            break;
        }
        #endif
        case cIpcOpcLutProcDebugFeature:
        {
            // Debug dump
            if (pMsg->param[0] == 0)
            {
                #if (DEBUGDUMP_ENABLE == TRUE)
                if (pMsg->param[1] == 0) //write
                {
                    D_PRINTF("Debug Dump write\n");
                    DebugDumpFlush_ProcData(cDD_Write, (smDramC0FtlFragTblAddr & FD_PAE_64BIT_MASK), 0);
                    D_PRINTF("Debug Dump write Finsh\n");
                }
                else if (pMsg->param[1] == 1) //Read Mini Dump
                {
                    DebugDump_MiniDumpNorRead((uint32_t)MINIDUMP, SFH_ADDR(MINIDUMP), HW_DDR_MINIDUMP_SIZE, smDebugDumpInfo.rdMiniDumpIdx * HW_DDR_MINIDUMP_SIZE);
                    D_PRINTF("[MD]CPU:%d Reason:%s Pos:%d\n", MINIDUMP->header.cpuId, MINIDUMP->header.reason, (uint32_t)MINIDUMP->header.pos);
                    D_PRINTF("[MD]File:%s line:%d\n", MINIDUMP->header.file, MINIDUMP->header.line);
                    D_PRINTF("[MD]1-bit err:0x%02X_%X\n", MINIDUMP->StaticInfo.oneBitErrAddrH, MINIDUMP->StaticInfo.oneBitErrAddrL);
                    D_PRINTF("[MD]2-bit err:0x%02X_%X\n", MINIDUMP->StaticInfo.twoBitErrAddrH, MINIDUMP->StaticInfo.twoBitErrAddrL);
                }
                else if (pMsg->param[1] == 2) //trigger
                {
                    DebugDump_Trigger(MAIN_STOP_ENTER_ADMIN_MOD, 0, 0, __FILE__, __LINE__);
                    D_PRINTF("%s\n", (smSrsVucInfo.operationMode == ADMIN_MODE) ? "Admin mode" : "Debug Dump finish");
                }
                else if (pMsg->param[1] == 3) //recovery
                {
                    DebugDump_Recovery(false);
                }
                else if (pMsg->param[1] == 4)
                {
                    DebugDumpFlush_DumpInfo();
                }
                else if (pMsg->param[1] == 5)
                {
                    DebugDumpFlush_EraseDump();
                }
                else if (pMsg->param[1] == 6)
                {
                    #if (WORKLOADLOG_ENABLE == TRUE)
                    WorkLoadLogFlush_EraseAll();
                    #endif
                }
                #endif
            }
            // work load log
            else if (pMsg->param[0] == 1)
            {
                #if (WORKLOADLOG_ENABLE == TRUE)
                if (pMsg->param[1] == 0)
                {
                    WorkLoadLogFlush_DumpInfo();
                }
                else if (pMsg->param[1] == 1) //read
                {
                    WorkLoadLogFlush_DumpBuf(pMsg->param[2]);
                }
                #endif
            }
            break;
        }
        case cIpcOpcAllPlpExceptionDump:
        {
            #if (PLP_FAIL_FACTOR)
            DebugDump_PlpExDump();
            #endif
            // D_PRINTF("[LUT  ] cIpcOpcAllPlpExceptionDump\n");
            BEGIN_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
            smPlpExceptionDumpBmp |= BIT(_CPU_FUNC_);
            END_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
            break;
        }
        case cIpcOpCLutUartSwitch:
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
void LutMon_ProcMonMsg(void)
{
    MsgMon_t* pMsg;

    pMsg = (MsgMon_t*)HalIpcc_PopConsumerQueueEntry(gLutIpccCqMgr[cHp2Lut_CqMonCmd], sizeof(MsgMon_t));

    if (pMsg != NULL)
    {
        LutMon_MonHandler(pMsg);
    }

    HalIpcc_UpdateConsumerQueueRdPtr(gLutIpccCqMgr[cHp2Lut_CqMonCmd], sizeof(MsgMon_t));
}

//-----------------------------------------------------------------------------
/**
    Dump Engine information.

    @param[in]  param    parameter for dump level
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void LutMon_DumpInfo(uint32_t* param)
{
    M_PRINTF("\n[LUT ]\n");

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
    //LutCore_DumpAllQueue();//IPCC
}

//-----------------------------------------------------------------------------
/**
    Engine Monitor - Create task.\n

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void LutMon_StartTask(void)
{
    // HalIrqGic_SetTargetsAndPriority(cIrqIpccInt11, cIrqTargetCore3, cIrqPriorityLevel3);
    // HalIrqGic_RegisterHandler(cIrqIpccInt11, LutMon_IpcCmdInIsr, ENABLE);

    HalIrqGic_SetTargetsAndPriority((cIrqIpccInt4 + _CPU_FUNC_), BIT(_CORE_), cIrqPriorityLevel3);
    HalIrqGic_RegisterHandler((cIrqIpccInt4 + _CPU_FUNC_), LutMon_IpcCmdInIsr, ENABLE);


    Kernel_InitEventFlags(EVENT_OBJ_MON_FTL, KERNEL_NO_SPINLOCK);

    LutMon_ServiceLoop();
}

//-----------------------------------------------------------------------------
/**
    Engine Monitor - Monitor Service loop.
**/
//-----------------------------------------------------------------------------
static void LutMon_ServiceLoop(void)
{
    KernelEventFlags_t events;

    Debug_Log(cLogCommon, cLogInfo, ("[FTL ] MonServiceLoop\n"));

    while (TRUE)
    {
        // events = Kernel_WaitEventFlags(EVENT_OBJ_MON_FTL, EVENT_SCHEDULER_WAKEUP_MON_CPU7, KERNEL_NO_TIMEOUT);
        events = Kernel_WaitEventFlags(EVENT_OBJ_MON_FTL, BIT(_CPU_FUNC_), KERNEL_NO_TIMEOUT);

        // if (events & EVENT_SCHEDULER_WAKEUP_MON_CPU7)
        if (events & BIT(_CPU_FUNC_))
        {
            LutMon_ProcMonMsg();
        }
    }
}
