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
//! @file MediaMain.c
//! @brief Source file for Media Main.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_IDS

#include "BuildPkg.h"
#include "KernelUser.h"
#include "SharedVarsSoc.h"
#include "HalCpu.h"
#include "HalIrqGic.h"
#include "Timer.h"
#include "Monitor.h"
#include "FclFio.h"
#include "Fio.h"
#include "CacheInc.h"

#include "Media.h"
#include "MediaIpc.h"
#include "MediaTest.h"
#include "MediaSsdMgr.h"
#include "MediaProcessorIpc.h"
#include "DRR.h"
#include "MediaCalibration.h"
#include "RegPmu.h"

#if (MEDIA_READRETRY == TRUE)
#include "ReadRetry.h"
#endif

#if ((LOADER == DISABLE) && (NPD_FEATURE_ENABLE))
#include "Npd.h"
#endif
#include "DebugDump.h"

#include "HalUart.h"
//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------
static  void  MediaMon_MonHandler(MsgMon_t* pMsg);
static  void  MediaMon_ProcMonMsg(void);
static  void  MediaMon_DumpInfo(uint32_t param);
        void  MediaMon_StartTask(void);
static  void  MediaMon_ServiceLoop(void);

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------
/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
static void MediaMon_IpcCmdInIsr(uint32_t param)
{
    uint32_t eventFlag;

    // #if (_CORE_ == 0)
    // eventFlag = EVENT_SCHEDULER_WAKEUP_MON_CPU4;
    // #elif (_CORE_ == 1)
    // eventFlag = EVENT_SCHEDULER_WAKEUP_MON_CPU5;
    // #elif (_CORE_ == 2)
    // eventFlag = EVENT_SCHEDULER_WAKEUP_MON_CPU6;
    // #elif (_CORE_ == 3)
    // eventFlag = EVENT_SCHEDULER_WAKEUP_MON_CPU7;
    // #endif
    eventFlag = BIT(_CPU_FUNC_);

    HalIpcc_ClearIrq(_CLUSTER_, _CORE_, IPCC_IRQ_CMDCOMPTLT);
    Kernel_SetEventFlags(EVENT_OBJ_MON_MEDIA, eventFlag);
}

//-----------------------------------------------------------------------------
/**
    @brief Engine Core Send IPCC Msg Function

    @param[in]  localQID                Ipc User queue ID

    @return     void
**/
//-----------------------------------------------------------------------------
static void MediaMon_MonHandler(MsgMon_t* pMsg)
{
    // Todo: use func pointer
    switch (((MsgMon_t*)pMsg)->hdr.b.opCode)
    {
        case cIpcOpcMediaDumpInfo:
        {
            if (pMsg->param[0] == 0)
            {
                MediaMon_DumpInfo(pMsg->param[1]);
            }
            else if (pMsg->param[0] == 1)
            {
                #if (LOADER == DISABLE) && (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
                Debug_Log(cLogMedia, cLogInfo, ("Scan NAND Margin\n"));
                InitCalBuffer();
                BoundaryScanDll();
                #else
                Debug_Log(cLogMedia, cLogInfo, ("Msg:No Scan NAND Margin API is handled by this core!\n"));
                #endif
            }
            else if (pMsg->param[0] == 2)
            {
                AplReadRetry_DumpInfo(pMsg->param[1], pMsg->param[2]);
            }

            break;
        }

        case cIpcOpcMediaDirectAccess:
        {
            #if (_MEDIA_ == MEDIA_NAND)
            FclTestCmd_t *pCmd = (FclTestCmd_t *)&pMsg->param[0];

            //D_PRINTF("\nMDA_R: cmd[%2Xh] pls[%d] ch[%d] ce[%d] lun[%d] pl[%d] block[%4Xh] wl[%d] subPage[%d] offset[%d] slc[%d]\n",
            //    pCmd->field.cmd, pCmd->field.planes, pCmd->field.channel, pCmd->field.ce, pCmd->field.lun, pCmd->field.plane,
            //    pCmd->field.block, pCmd->field.wl, pCmd->field.subPage, pCmd->field.startOffset, pCmd->field.attribute.dw);

            MediaTest_ProcessFclTestCmd(pCmd);

            #endif
            break;
        }
        case cIpcOpcMediaDumpFctInfo:
        {
            //D_PRINTF("FCTInfo_R %X %X\n", (FctDumpModuleType_t)pMsg->param[0], pMsg->param[1]);
            HalFct_DumpFctInfo(Debug_Printf, (FctDumpModuleType_t)pMsg->param[0], pMsg->param[1]);
            break;
        }
        case cIpcOpcMediaDumpJobInfo:
        {
            Fio_DumpJobInfo(pMsg->param[0]);
            break;
        }
        case cIpcOpcMediaDumpFclInfo:
        {
            Fio_DumpFclInfo(pMsg->param[0]);
            break;
        }
        case cIpcOpcMediaLockCPU:
        {
            while ((volatile uint32_t)smHoldCpuX == TRUE) {__nop();/* Wait Till Unlock*/};
            break;
        }
        case cIpcOpcMediaEccScan:
        {
            #if (_MEDIA_ == MEDIA_NAND)
            D_PRINTF("EccScan\n");

            FclTestCmd_t *pCmd = (FclTestCmd_t *)&pMsg->param[0];

            MediaTest_ProcessFclTestCmd(pCmd);
            Media_EccScanDump(pCmd);
            #endif

            break;
        }
        #if (XOR_CQ_ENABLE_CPU == TRUE)
        case cIpcOpcMediaTestXor :
        {
            if (XOR_CQ_ACT)
            {
                xorTrkInfo.forceUpdCQ = TRUE;
                HalXor_UpdateJobStatus(pXorQueueMgr);
            }

            HalXor_ProcReq(pMsg->param[0], pMsg->param[1], pMsg->param[2], pMsg->param[3], pMsg->param[4], pMsg->param[5],
                           pMsg->param[6], pMsg->param[7], pMsg->param[8], pMsg->param[9], pMsg->param[10], 0, Media_ProcXorCb);
            break;
        }
        case cIpcOpcMediaDumpXor :
        {
            HalXor_DumpXor(pMsg->param[0]);
            break;
        }
        case cIpcOpcMediaXorCopy :
        {
            /*
                fde b     => setup range
                fde c     => dump range settting

                xcopy 0 nsid lba isDec(1: Decrypt 0: Encrypt)
            */
            XorAesEncrypt_t fdeXorDec = XOR_AES_DISABLE;
            uint32_t fdeHlba, nsid;
            MEM_CLR(gXorCopyTest, 0x100);

            if (XOR_CQ_ACT)
            {
                xorTrkInfo.forceUpdCQ = TRUE;
                HalXor_UpdateJobStatus(pXorQueueMgr);
            }
            nsid      = pMsg->param[0];
            fdeHlba   = pMsg->param[1];
            MEM_CLR(gXorCopyTest, 256);
            if (pMsg->param[2])
            {
                fdeXorDec = XOR_AES_DECRYPT;
                MEM_COPY(gXorCopyTest, gXorCopyTestOutput, 256);
            }
            else
            {
                fdeXorDec = XOR_AES_ENCRYPT;
            }

            Debug_DumpMemU8((uint32_t)(gXorCopyTest), 0x100);

            D_PRINTF("fdeHlba|0x%08X, fdeXorDec|%d\n", fdeHlba, fdeXorDec);

            HalXor_ProcCopyCmd(pXorQueueMgr, HalCpu_GetAxiAddr((uint64_t)gXorCopyTest), HalCpu_GetAxiAddr((uint64_t)gXorCopyTestOutput), 0x100, 1, 0, 1, 0, fdeHlba, cXorLinearAddressMode, 0, NULL, 0, fdeXorDec, nsid);

            D_PRINTF("-----\n");
            Debug_DumpMemU8((uint32_t)(gXorCopyTestOutput), 0x100);
            break;
        }
        case cIpcOpcMediaMdaDeXorCopy:
        {
            Media_MdaAesDecryptionTest(pMsg->param[0], pMsg->param[1], pMsg->param[2]);
            break;
        }
        #endif
        #if (LOADER == DISABLE && MEDIA_DRR_ENABLE)
        case cIpcOpcMediaDrrDumpInfo:
        {
            Drr_Debug(pMsg->param[0], pMsg->param[1], pMsg->param[2], pMsg->param[3]);
            break;
        }
        #endif
        #if (LOADER == DISABLE)
        case cIpcOpcSchInfo:
        {
            #if (MEDIA_DRR_ENABLE == FALSE)
            Scheduler_Dump(pMsg->param[1]);
            #endif
            break;
        }
        #endif
        case cIpcOpcMediaFctPowerCredit:
        {
            #if (_MEDIA_ == MEDIA_NAND)
            FclTestCmd_t *pCmd = (FclTestCmd_t *)&pMsg->param[0];
            Media_FctPowerCreditTest(pCmd);
            #endif
            break;
        }
        #ifdef MEDIA_IPC_SOFT_TEST
        case cIpcOpMediaIPCSoftTest:
        {
            MediaIPCSoftTest(pMsg->param[0]);
            break;
        }
        #endif
        case cIpcOpcFwUpdtOTF:
        {
            Debug_Log(cLogFwImage, cLogInfo, ("cIpcOpcFwUpdtOTF...%x\n", rPmu.socRomSafemodeSetting[0]));
            // HalCpu_DisableIrq();
            HalIpcc_UpdateConsumerQueueRdPtr(gBeIpccCqMgr[cHpBe_CqMonCmd], sizeof(MsgMon_t));
            HalIrqGic_DistributorControl(DISABLE);
            HalIrqGic_CpuInterfaceControl(DISABLE);
            HalCpu_WaitForFwUpdated(_CPU_FUNC_, &rPmu.socRomSafemodeSetting[0]);
            break;
        }
        #if (NPD_FEATURE_ENABLE)
        case cIpcOpcNpdInfo:
        {
            if (pMsg->param[1] == cNpdOp_PatrolRead)
            {
                #if (NPD_FEATURE_PATROL_READ_ENABLE)
                D_PRINTF("[NPD] Patrol read is enable\n");
                Npd_PatrolRead_DumpBufInfo();
                #else
                D_PRINTF("[NPD] Patrol read is disable\n");
                #endif
            }
            else if (pMsg->param[1] == cNpdOp_ReadBack)
            {
                #if (NPD_FEATURE_REFRESH_CRITERIA_ENABLE)
                Npd_ReadBack_DumpBufInfo();
                #else
                D_PRINTF("[NPD] Refresh Criteria(cNpdOp_ReadBack) is disable\n");
                #endif
            }
            else if (pMsg->param[1] == cNpdOp_ScanRead)
            {
                #if (NPD_FEATURE_READ_DISTURB_ENABLE)
                D_PRINTF("[NPD] Read Disturb is enable\n");
                Npd_ScanRead_DumpBufInfo(pMsg->param[2]);
                #else
                D_PRINTF("[NPD] Read Disturb is disable\n");
                #endif
            }
            else if (pMsg->param[1] == cNpdOp_TouchRead)
            {
                #if (NPD_FEATURE_TOUCH_READ_ENABLE)
                D_PRINTF("[NPD] Touch Read is enable\n");
                Npd_TouchRead_DumpInfo(pMsg->param[2]);
                #else
                D_PRINTF("[NPD] Touch Read is disable\n");
                #endif
            }
            else
            {
                #if (NPD_FEATURE_REFRESH_CRITERIA_ENABLE)
                D_PRINTF("[NPD] Refresh Criteria is enable\n");
                if (pMsg->param[2] == 0)
                    Npd_Refresh_DumpInfo();
                else if (pMsg->param[2] == 1)
                {
                    Npd_DumpBlockBmp(cNpdBlkBmpType_Weak, ((NpdPga_t)NPD_PGA_GET_ADDRESS(0, pMsg->param[6], pMsg->param[4], pMsg->param[5])),pMsg->param[3]);
                }
                else if (pMsg->param[2] == 2)
                {
                    Npd_DumpBlockBmp(cNpdBlkBmpType_ReadBack, ((NpdPga_t)NPD_PGA_GET_ADDRESS(0, pMsg->param[6], pMsg->param[4], pMsg->param[5])),FALSE);
                }
                #else
                D_PRINTF("[NPD] Refresh Criteria is disable\n");
                #endif
            }
            break;
        }
        #endif
        case cIpcOpcAllPlpExceptionDump:
        {
            #if (PLP_FAIL_FACTOR)
            DebugDump_PlpExDump();
            #endif
            // D_PRINTF("[MEDA%01d] cIpcOpcAllPlpExceptionDump\n", _CORE_);
            BEGIN_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
            smPlpExceptionDumpBmp |= BIT(_CPU_FUNC_);
            END_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
            break;
        }
        case cIpcOpcMediaUartSwitch:
        {
            Debug_BufferOutCtrl(pMsg->param[0]);
            uartEN = pMsg->param[0];
            break;
        }
        default:
        {
            D_PRINTF("[MEDIA]OP|%d\n", pMsg->hdr.b.opCode);
            break;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Media recv msg (dep on sq & cq local QID is mapping.)

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void MediaMon_ProcMonMsg(void)
{
    MsgMon_t* pMsg;

    pMsg = (MsgMon_t*)HalIpcc_PopConsumerQueueEntry(gBeIpccCqMgr[cHpBe_CqMonCmd], sizeof(MsgMon_t));

    if (pMsg != NULL)
    {
        MediaMon_MonHandler(pMsg);
    }

    HalIpcc_UpdateConsumerQueueRdPtr(gBeIpccCqMgr[cHpBe_CqMonCmd], sizeof(MsgMon_t));
}

//-----------------------------------------------------------------------------
/**
    Dump media information.

    @param[in]  param    parameter for dump level
**/
//-----------------------------------------------------------------------------
static void MediaMon_DumpInfo(uint32_t param)
{
    D_PRINTF("Media Dump p:%d\n", param);

    Kernel_DumpInfo();

    M_PRINTF("[ITCM] ");
    DumpAllocatorAo(&itcmAllocatorAo);

    M_PRINTF("[DTCM] ");
    DumpAllocatorAo(&dtcmAllocatorAo);

    M_PRINTF("[IDS ] ");
    DumpAllocatorAo(&IDS_ALLOCATOR);

    AplNfif_DumpInfo();
    #if 0
    #if (_SOC_ == SOC_1098)
    M_PRINTF("[RAID] ");
    MemAlloc_DumpAo(&smRtcmAllocatorAo);
    #endif

    M_PRINTF("\n");

    if (param)
    {
        AplNfif_DumpInfo();
        HalEcu_DumpInfo();
    }

    if (param > 1)
    {
        AplSeq_DumpInfo();
        HalNfif_DumpInfo();
        HalSeq_DumpInfo();
        HalEcu_DumpInfo();
        HalSeq_DumpGenDescriptor();
        #if (MEDIA_DBG_DUMP_MARVELL == TRUE)
        if (param > 2) DBG_DumpFct(6);
        #endif
    }
    #endif
    Media_DumpPlp();

    DUMP_MEDIA_PERF_COUNTER();
    D_PRINTF("Media Dump End\n");
}

//-----------------------------------------------------------------------------
/**
    Media - Start Task

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void MediaMon_StartTask(void)
{
    //InitBootMode_t initMode = HalSys_GetInitBootMode();
    ///< Update CPU status
    //pSmCpuStatus[cCluster1].field.initialized = cCpuInitialized;

    //HalIrq_SetTargetsAndPriority(cIrqIpccInt8, cIrqTargetCore0, cIrqPriorityLevel3);
    // HalIrqGic_SetTargetsAndPriority((cIrqIpccInt8 + _CORE_), BIT(_CORE_), cIrqPriorityLevel3);
    // HalIrqGic_RegisterHandler((cIrqIpccInt8 + _CORE_), MediaMon_IpcCmdInIsr, ENABLE);
    HalIrqGic_SetTargetsAndPriority((cIrqIpccInt4 + _CPU_FUNC_), BIT(_CORE_), cIrqPriorityLevel3);
    HalIrqGic_RegisterHandler((cIrqIpccInt4 + _CPU_FUNC_), MediaMon_IpcCmdInIsr, ENABLE);
    D_PRINTF ("CPU|%d INIT MON \n", _CORE_);

    Kernel_InitEventFlags(EVENT_OBJ_MON_MEDIA, KERNEL_NO_SPINLOCK);

    MediaMon_ServiceLoop();
}

//-----------------------------------------------------------------------------
/**
    Media - Service loop.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
static void MediaMon_ServiceLoop(void)
{
    KernelEventFlags_t events;
    uint32_t eventFlag;

    Debug_Log(cLogCommon, cLogInfo, ("[MEDA] MonServiceLoop\n"));

    while (TRUE)
    {
    // #if (_CORE_ == 0)
    //     eventFlag = EVENT_SCHEDULER_WAKEUP_MON_CPU4;
    // #elif (_CORE_ == 1)
    //     eventFlag = EVENT_SCHEDULER_WAKEUP_MON_CPU5;
    // #elif (_CORE_ == 2)
    //     eventFlag = EVENT_SCHEDULER_WAKEUP_MON_CPU6;
    // #elif (_CORE_ == 3)
    //     eventFlag = EVENT_SCHEDULER_WAKEUP_MON_CPU7;
    // #endif

        // events = Kernel_WaitEventFlags(EVENT_OBJ_MON_MEDIA, eventFlag, KERNEL_NO_TIMEOUT);
        events = Kernel_WaitEventFlags(EVENT_OBJ_MON_MEDIA, BIT(_CPU_FUNC_), KERNEL_NO_TIMEOUT);

        // if (events & eventFlag)
        if (events & BIT(_CPU_FUNC_))
        {
            // D_PRINTF("\n[BE%d ] Receive Mon\n", HalCpu_GetCoreId());
            MediaMon_ProcMonMsg();
        }
    }
}
