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
#include "BuildPkg.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"
#include "NvmeFetchCmd.h"
#include "HostCmd.h"
#include "SharedVarsSoc.h"
#include "HostMain.h"
#include "Host.h"
#include "HostProtocol.h"
#include "HalNvmeController.h"
//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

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
tHCMD_INFO gHostCmdInfo;
extern NvmeIoCmdMgr_t sNvmeIoMgr;
//-----------------------------------------------------------------------------
/**
    @brief Protocol core allocate the IPC queue buffer and configure the IPC queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Host_CmdInitQueue(void)
{
    HostCmd_t* pHcmdQ;
    uint32_t idx;
    //
    // if (gEngiMsgPool == NULL) ASSERT(FALSE);
    //
  #if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
    MEM_CLR(&gHostCmdInfo, sizeof(tHCMD_INFO));

    MEM_CLR((void*)&gHostProMgr.gHostMiscCmd[0], sizeof(HostMisc_t) * HOST_MAX_MISC_CMD_NUM);
    for (uint32_t idx = 0; idx < HOST_MAX_MISC_CMD_NUM; idx++)
    {
        HostCmd_PushTail(HCMD_POOL_MISC_FREE, (HostCmd_t*)&gHostProMgr.gHostMiscCmd[idx]);
    }
  #endif
}

//-----------------------------------------------------------------------------
/**
    Get engine core pool msg cnt

    @param[in]  msg pool
    @param[in]  pointer of msg
**/
//-----------------------------------------------------------------------------
inline uint32_t HostCmd_FastPeek(tHCMD_POOL pool)
{
    return gHostCmdInfo.cmdCnt[pool];
}

//-----------------------------------------------------------------------------
/**
    Push engine core msg into tail

    @param[in]  msg pool
    @param[in]  pointer of msg
**/
//-----------------------------------------------------------------------------
inline void HostCmd_PushTail(tHCMD_POOL pool, HostCmd_t* pHcmdQ)
{
    if (gHostCmdInfo.tail[pool] == NULL)
    {
        pHcmdQ->entry.prev = pHcmdQ->entry.next = NULL;
        gHostCmdInfo.head[pool] = gHostCmdInfo.tail[pool] = pHcmdQ;
    }
    else
    {
        gHostCmdInfo.tail[pool]->entry.next = pHcmdQ;
        pHcmdQ->entry.prev                  = gHostCmdInfo.tail[pool];
        pHcmdQ->entry.next                  = NULL;
        gHostCmdInfo.tail[pool]             = pHcmdQ;
    }

    gHostCmdInfo.cmdCnt[pool]++;

    BIT_SET(gHostCmdInfo.miscReqBmp, BIT(pool));
}

//-----------------------------------------------------------------------------
/**
    push engine core msg into head

    @param[in]  msg pool
    @param[in]  pointer of msg
**/
//-----------------------------------------------------------------------------
inline void HostCmd_PushHead(tHCMD_POOL pool, HostCmd_t* pHcmdQ)
{
    if (gHostCmdInfo.head[pool] == NULL)
    {
        pHcmdQ->entry.next = pHcmdQ->entry.prev = NULL;
        gHostCmdInfo.head[pool] = gHostCmdInfo.tail[pool] = pHcmdQ;
    }
    else
    {
        pHcmdQ->entry.next                  = gHostCmdInfo.head[pool];
        gHostCmdInfo.head[pool]->entry.prev = pHcmdQ;
        pHcmdQ->entry.prev                  = NULL;
        gHostCmdInfo.head[pool]             = pHcmdQ;
    }

    gHostCmdInfo.cmdCnt[pool]++;

    BIT_SET(gHostCmdInfo.miscReqBmp, BIT(pool));

}

//-----------------------------------------------------------------------------
/**
    pop engine core msg from head

    @param[in]  msg pool

    @return pointer of msg
**/
//-----------------------------------------------------------------------------
inline HostCmd_t* HostCmd_PopHead(tHCMD_POOL pool)
{
    HostCmd_t* pHcmdQ = NULL;

    if (gHostCmdInfo.cmdCnt[pool])
    {
        pHcmdQ = gHostCmdInfo.head[pool];

        if (pHcmdQ == gHostCmdInfo.tail[pool])
        {
            gHostCmdInfo.head[pool] = gHostCmdInfo.tail[pool] = NULL;
        }
        else
        {
            gHostCmdInfo.head[pool] = pHcmdQ->entry.next;
        }

        pHcmdQ->entry.next = pHcmdQ->entry.prev = NULL;
        gHostCmdInfo.cmdCnt[pool]--;
    }

    if (gHostCmdInfo.cmdCnt[pool] == 0)
    {
        BIT_CLR(gHostCmdInfo.miscReqBmp, BIT(pool));
    }

    return pHcmdQ;
}

inline HostCmd_t* HostCmd_PopSpecific(tHCMD_POOL pool, HostCmd_t* pHcmdQ)
{
    ASSERT(pHcmdQ != NULL);
    ASSERT(gHostCmdInfo.cmdCnt[pool]);
    uint32_t   prevIdx, nextIdx;

    if (pHcmdQ == gHostCmdInfo.head[pool] && pHcmdQ == gHostCmdInfo.tail[pool])
    {
        gHostCmdInfo.head[pool] = gHostCmdInfo.tail[pool] = NULL;
    }
    else if (pHcmdQ == gHostCmdInfo.tail[pool])
    {
        gHostCmdInfo.tail[pool]              = pHcmdQ->entry.prev;
        gHostCmdInfo.tail[pool]->entry.next = NULL;
    }
    else if (pHcmdQ == gHostCmdInfo.head[pool])
    {
        gHostCmdInfo.head[pool]              = pHcmdQ->entry.next;
        gHostCmdInfo.head[pool]->entry.prev = NULL;
    }
    else
    {

        HostCmd_t* pHcmdQPrev = pHcmdQ->entry.prev;
        HostCmd_t* pHcmdQNext = pHcmdQ->entry.next;
        prevIdx               = pHcmdQPrev - &gHostProMgr.gHostIoCmd[0];
        nextIdx               = pHcmdQNext - &gHostProMgr.gHostIoCmd[0];
        gHostProMgr.gHostIoCmd[prevIdx].entry.next = pHcmdQ->entry.next;
        gHostProMgr.gHostIoCmd[nextIdx].entry.prev = pHcmdQ->entry.prev;
        //D_PRINTF("Prev|(%x, %x) Next|(%x, %x) Curr|%x\n", &gHostProMgr.gHostIoCmd[prevIdx], pHcmdQ->entry.prev, pHcmdQ->entry.next, &gHostProMgr.gHostIoCmd[nextIdx], pHcmdQ);
    }

    pHcmdQ->entry.next = pHcmdQ->entry.prev = NULL;

    gHostCmdInfo.cmdCnt[pool]--;

    if (gHostCmdInfo.cmdCnt[pool] == 0)
    {
        BIT_CLR(gHostCmdInfo.miscReqBmp, BIT(pool));
    }

    return pHcmdQ;
}

inline uint32_t   HostCmd_Exist(tHCMD_POOL pool, HostCmd_t* pHcmdQ)
{
    HostCmd_t* pHcmdQExist;
    pHcmdQExist = gHostCmdInfo.head[pool];
    uint32_t    status = FALSE;
    while (pHcmdQExist != NULL)
    {
        if (pHcmdQExist == pHcmdQ)
        {
            status = TRUE;
            break;
        }
        else
        {
            if (pHcmdQExist->entry.next == NULL)
            {
                D_PRINTF("Not Exist in List|%x %x %d\n", pHcmdQExist, pHcmdQ, pool);
                ASSERT(0);
            }
        }
        pHcmdQExist = pHcmdQExist->entry.next;
    }

    return status;
}

extern uint32_t mcqInUseBitmap;
extern uint16_t gHostCqQueue[cHcqTypeCount][512];
extern uint16_t gHostCqHead[cHcqTypeCount];
extern uint16_t gHostCqTail[cHcqTypeCount];
extern uint16_t gHostCount[cHcqTypeCount];
//-----------------------------------------------------------------------------
/**
    Dump Engine Msg Info

    @param[in]  N/A

    @return N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE
void HostCmd_DumpInfo(uint32_t level)
{
    HostCmd_t*   pHcmdQ;
    uint16_t pool, idx, busyCnt;

                //Dump host core info according to Debug level
    for(pool = 0; pool < cHcqTypeCount; pool++)
    {
        D_PRINTF("Pool[%d] Mp|%x H.T.C|%d.%d.%d\n", pool, mcqInUseBitmap, gHostCqHead[pool], gHostCqTail[pool], gHostCount[pool]);
        if (level)
        {
            for(idx = gHostCqHead[pool]; idx < gHostCqTail[pool]; idx++)
            {
                D_PRINTF("  [%d] CID|%d\n", idx, gHostCqQueue[pool][idx]);
            }
        }
    }
    D_PRINTF("===============CORE 0 (Host Protocol)===============\n");
    D_PRINTF("\n[Host Cmd Info] %d\n");
    D_PRINTF("[HOST] HostReqD0Cnt.D1Cnt|%d.%d\n", gHostProMgr.hostProcReqCnt[cData0Command], gHostProMgr.hostProcReqCnt[cData1Command]);
    D_PRINTF("[HOST] HostReqCnt\n");
    for(pool = 0; pool < cCommandCount; pool++)
    {
        D_PRINTF("[%d] %d\n", pool, gHostProMgr.hostProcReqCnt[pool]);
    }

    D_PRINTF("\ngHostCmdInfo.mcodCnt|%d Insert|%X Delete|%X\n", gHostCmdInfo.mcodCnt, gHostCmdInfo.mcodInsertCnt, gHostCmdInfo.mcodDeleteCnt);
    D_PRINTF("\n[HCMD Pool status]\n");
    for (pool = HCMD_POOL_FREE; pool < HCMD_POOL_COUNT; pool++)
    {
        D_PRINTF("P[%d] C[%d]\n", pool, gHostCmdInfo.cmdCnt[pool]);
        if ((pool == HCMD_POOL_MISC_WAIT_PROC) || (pool == HCMD_POOL_MISC_WORKLOADLOG))
        {
            for (uint32_t index = 0; index < gHostCmdInfo.cmdCnt[pool]; index++)
            {
                HostMisc_t *pMiscCMD = (HostMisc_t *)HostCmd_PopHead(pool);
                D_PRINTF("[Misc] OP|%d Q.F|%d.%d S.PS|%d.%d E|0x%x DW|%x.%x.%x.%x\n",
                         pMiscCMD->opCode,
                         pMiscCMD->qid, pMiscCMD->fid,
                         pMiscCMD->state, pMiscCMD->prevState, pMiscCMD->error,
                         pMiscCMD->DW2_7[0], pMiscCMD->DW2_7[1], pMiscCMD->DW2_7[2], pMiscCMD->DW2_7[3]);
                HostCmd_PushTail(pool, (HostCmd_t *)pMiscCMD);
            }
        }
    }
    //D_PRINTF("Process Cmd C[%d]\n", HOST_MAX_ACTIVATED_CMD_NUM - gHostCmdInfo.CmdCnt[HCMD_POOL_FREE]);
    uint8_t CmdState[cNumberOfcHcmdState] = {0};
    HostCmd_t *pHcmd = gHostProMgr.gHostIoCmd;
    for(idx = 0; idx < NUMBER_OF_HW_IO_CMD; idx++)
    {
        if(pHcmd[idx].state < cNumberOfcHcmdState)
        {
            CmdState[pHcmd[idx].state]++;
        }
        else
        {
            D_PRINTF("[%d] Err State %d\n", idx, pHcmd[idx].state);
        }
    }
    for(idx = 0; idx < cNumberOfcHcmdState; idx++)
    {
        D_PRINTF("[HCMD] State[%d] Cnt|%d\n", idx, CmdState[idx]);
    }

    for(idx = 0; idx < NUMBER_OF_HW_IO_CMD; idx++)
    {
        if (pHcmd[idx].busy)
        {
            D_PRINTF("[HCMD] busyId[%d]FID.QID|%x.%x OP[%d]St|%d\n",
                idx, GET_IO_FID_FROM_INDEX(idx), GET_IO_SQID_FROM_INDEX(idx), pHcmd[idx].xferEntry.opCode, pHcmd[idx].state);
        }
    }

    if (level == 2)
    {
        HostCmd_t*   pNext;
        HostCmd_t*   pBase;

        pBase   = &gHostProMgr.gHostIoCmd[0];

        D_PRINTF("\n[HCMD Pool status - detail]\n");

        for (pool = HCMD_POOL_WAIT_IPCC_ALLOC_BUF_DA0; pool < HCMD_POOL_COUNT; pool++)
        {
            pHcmdQ = gHostCmdInfo.head[pool];
            for (idx = 0; idx < gHostCmdInfo.cmdCnt[pool]; idx++)
            {
                pNext   = pHcmdQ->entry.next;
                D_PRINTF("pool[%d] ID[%3d] OP[%d] DIR[%d] state[%d] Lba[%X] totNlb[%3d] Next|%3d\n"
                , pool
                , pHcmdQ->xferEntry.hostCmdId
                , pHcmdQ->xferEntry.opCode
                , pHcmdQ->attr.b.xferDir
                , pHcmdQ->busy
                , pHcmdQ->xferEntry.laa
                , pHcmdQ->xferEntry.totalNlb
                , (pNext != NULL)? (pNext - pBase) : (512)
                );

                pHcmdQ = pNext;
            }
        }
    }

    extern volatile NvmeBitmapSramData_t rNvmeBitmap;    ///< 0x1543E000-0x1543E1BF : NvmeBitmapSramData_t MODULE
    uint32_t testBmp[NVME_BITMAP_ENTRY_COUNT] = {0};

    MEM_COPY(&testBmp[0], (void*)&rNvmeBitmap.CIABM[0], sizeof(uint32_t) * NVME_BITMAP_ENTRY_COUNT);
    D_PRINTF("\nCIABM|%3d\n", CountNumberOfOnesInArray(&testBmp[0], NVME_BITMAP_ENTRY_COUNT));
    MEM_COPY(&testBmp[0], (void*)&rNvmeBitmap.CABM0[0], sizeof(uint32_t) * NVME_BITMAP_ENTRY_COUNT);
    D_PRINTF("CABM0|%3d\n", CountNumberOfOnesInArray(&testBmp[0], NVME_BITMAP_ENTRY_COUNT));
    MEM_COPY(&testBmp[0], (void*)&rNvmeBitmap.CABM1MSK[0], sizeof(uint32_t) * NVME_BITMAP_ENTRY_COUNT);
    D_PRINTF("CABM1MSK|%3d\n", CountNumberOfOnesInArray(&testBmp[0], NVME_BITMAP_ENTRY_COUNT));
    MEM_COPY(&testBmp[0], (void*)&rNvmeBitmap.DTDBM[0], sizeof(uint32_t) * NVME_BITMAP_ENTRY_COUNT);
    D_PRINTF("DTDBM|%3d\n", CountNumberOfOnesInArray(&testBmp[0], NVME_BITMAP_ENTRY_COUNT));

    extern HalFwQueueMgr_t* gNvmeFwiaCq[2];
    D_PRINTF("\nFWIA IO CMD|%3d\n", HalNvme_FwiaGetCqAvailableSize(gNvmeFwiaCq[0])/CMD_FMT_SIZE);

#if (HOST_DATASETMANAGEMENT_QD1 == TRUE)
    D_PRINTF("gTrimQD1|%d\n", gTrimQD1);
#endif

    D_PRINTF("smDebugInfo|%d\n", smDebugInfo);

    for (uint32_t funcBMP = 0; funcBMP < FUNCEN_FLAG_ARRAY_SIZE; funcBMP++)
    {
        D_PRINTF("funcEnFlagBitmap[0x%x]=0x%x\n", funcBMP, gHostProMgr.funcEnFlagBitmap[funcBMP]);
        for (uint32_t fid = funcBMP * 32; fid < MAX_SUPPORT_FUNCTION; fid++)
        {
            if(!BA_TESTB_U32_L2M(gHostProMgr.funcEnFlagBitmap, fid))
            {
                for (uint32_t qid = 0; qid < ((NUMBER_OF_HW_QUEUE / 32) + 1); qid++)
                {
                    if(gHostProMgr.queueStatusBitmap[fid][qid])
                    {
                        D_PRINTF("FID|0x%x queueStatusBitmap|%x\n", fid, gHostProMgr.queueStatusBitmap[fid][qid]);
                    }
                }
            }
        }
    }

    #if (SUPPORT_READ_ONLY_MODE)
    D_PRINTF("[HOST] RO|%d\n", gReadOnlyMode);
    #endif

    D_PRINTF("\n\n");
    for (idx = 0; idx < SUP_NUM_OF_NAMESPACES; idx++)
    {
        D_PRINTF("[HOST UNCTBL] LBAF|%d CREATE|%d ATTACH|%d  HAU_SHIFT|%x CAU_SHIFT|%x CAU_MASK|%x\n",    
        sNvmeIoMgr.nsInfo.ns[idx].LBAF,
        sNvmeIoMgr.nsInfo.ns[idx].Create,
        sNvmeIoMgr.nsInfo.ns[idx].Attach,
        sNvmeIoMgr.nsInfo.ns[idx].hau_shift,
        sNvmeIoMgr.nsInfo.ns[idx].cau_shift,
        sNvmeIoMgr.nsInfo.ns[idx].cau_mask);
    }
    
    DUMP_HOST_PERF_COUNTER();
}

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
