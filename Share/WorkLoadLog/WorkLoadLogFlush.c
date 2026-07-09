/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

//=============================================================================
//
//! @file
//! @brief work load log flush code 
//!
//=============================================================================
/***********************************************************************************
*                                                                                  *
* Include files                                                        *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "WorkLoadLogFlush.h"
#include "Debug.h"
#include "SystemTimers.h"
#include "MemIo.h"
#include "SysTypes.h"
#include "SysInfo.h"
#include "DeviceTypes.h"
#include "HalSflash.h"
#include "SerialFlash.h"
#include "LutMain.h"
/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define WLL_WAIT_BUF_CNT        (5) 
#define WLL_ERASE_CNT           (0x01)
#define WLL_JOB_LIMIT           (2)

//WLL NAND Information
#define WLL_PAA_PER_PL          ((uint32_t)(gNfInfo.numFrag))
#define WLL_PAGE_PER_BLK        ((uint32_t)(gNfInfo.numWl))
#define WLL_DEBUG_LOG           (FALSE)
#define WLL_DUMP_BUF            (FALSE)
#define WLL_TELEMETRY_ENTRY     (720)
#define WLL_READ_FIRST_PAGE_CNT (8)
#define WLL_READ_PAGE_CNT       (9)
#define WLL_ENTRY_PER_PAGE      (WLL_FLUSH_SIZE / WLL_ENTRY_SIZE)

COMPILE_ASSERT(WLL_MAX_BAD_BLK_COUNT >= SI_PARTITION_WLL_COUNT, "WLL_MAX_BAD_BLK_COUNT ERROR!");
/***********************************************************************************
 *                                                                                  *
 * Public Data Type Definitions                                                     *
 *                                                                                  *
 ***********************************************************************************/
WLLInfo_t gWLLInfo;

extern Paa_t*   gFioPaaBuf;
extern NfInfo_t gNfInfo;
/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Work load log one time Init.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogFlush_OneTimeInit (void)
{
    MEM_CLR((void*)&gWLLInfo, sizeof(WLLInfo_t));

    gWLLInfo.wrBuf   = (uint8_t*)HW_DDR_R8WORKLOADLOG_ADDR;
    gWLLInfo.waitBuf = (uint8_t*)DDR_AllocBuffer("WLLWaitBuf", WLL_FLUSH_SIZE * WLL_WAIT_BUF_CNT, 8);
    #if (WLL_DUMP_BUF == TRUE)
    gWLLInfo.dumpBuf = (uint8_t*)DDR_AllocBuffer("WLLLogBuf",  WLL_FLUSH_SIZE,                    8);
    #endif

    MEM_CLR((void*)gWLLInfo.waitBuf, ALIGN_CEIL(WLL_FLUSH_SIZE * WLL_WAIT_BUF_CNT,     8));
    #if (WLL_DUMP_BUF == TRUE)
    MEM_CLR((void*)gWLLInfo.dumpBuf, ALIGN_CEIL(WLL_FLUSH_SIZE,                        8));
    #endif

    #if (WORKLOADLOG_ENABLE == TRUE)
    gWLLInfo.eraseDoneBlkId = SYSINFO->d.MiscData.d.wllInfo.eraseDoneBlkId;
    gWLLInfo.eraseBmp       = SYSINFO->d.MiscData.d.wllInfo.eraseBmp;
    gWLLInfo.wrDoneBlkCnt   = SYSINFO->d.MiscData.d.wllInfo.wrDoneBlkCnt;
    gWLLInfo.wrDoneBlkIdx   = SYSINFO->d.MiscData.d.wllInfo.wrDoneBlkIdx;
    gWLLInfo.wrDonePage     = SYSINFO->d.MiscData.d.wllInfo.wrDonePage;
    MEM_COPY((void*)gWLLInfo.badBlk, (void*)SYSINFO->d.MiscData.d.wllInfo.badBlk, SI_PARTITION_WLL_COUNT);
    #endif

    WorkLoadLogRecord_OneTimeInit();
    
    Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Flush Init\n"));
}

//-----------------------------------------------------------------------------
//  ########################### WLL NAND Process #############################
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief WLL Process wait job.

    @param[in] buf
    @param[in] flag Normal/wait Process

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogFlush_ProcWait (uint32_t pBuf, uint8_t flag)
{
    if ((gWLLInfo.close != true) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 0))
    {
        gWLLInfo.wrProcFlag = flag;
        gWLLInfo.wrPorcBuf  = pBuf;
        if ((gWLLInfo.eraseBmp & BIT(gWLLInfo.wrDoneBlkCnt)) == 0)
        {
            if (gWLLInfo.eraseDoneBlkId == SI_PARTITION_WLL_COUNT)
            {
                Debug_Log(cLogWorkLoadLog, cLogWarning, ("[WLL] No block\n"));
                gWLLInfo.close         = true;
                gWLLInfo.wrWaitCnt = 0;
                return;
            }
            WorkLoadLogFlush_NandErase(false);
        }
        else
        {
            ASSERT(pBuf != NULL);
            WorkLoadLogFlush_NandWrite(pBuf, flag);
        }
        gWLLInfo.wrWaitCnt--;
        gWLLInfo.close = true;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief WLL Telemetry Read.

    @param[in] 

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogFlush_TeleReadFirst (uint32_t bufAddr)
{
    WLLReadInfo_t wllRdInfo = {0};
    wllRdInfo.numPage       = WLL_READ_FIRST_PAGE_CNT;

    WorkLoadLogFlush_ProcNand(WLL_READ_START, (bufAddr + TELHI_WLL_FIRST_OFFSET), 0, &wllRdInfo);
}

//-----------------------------------------------------------------------------
/**
    @brief WLL Telemetry Read.

    @param[in] 

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogFlush_TeleRead (uint32_t offset, uint32_t bufAddr)
{
    WLLReadInfo_t wllRdInfo = {0}; 

    wllRdInfo.numPage    = WLL_READ_PAGE_CNT;
    wllRdInfo.startBlk   = ((offset - TELHI_WLL_NAND_OFFSET) / (gNfInfo.sizePage)) / (uint32_t)(gNfInfo.numWl);
    wllRdInfo.startPage  = ((offset - TELHI_WLL_NAND_OFFSET) / (gNfInfo.sizePage)) % (uint32_t)(gNfInfo.numWl);

    WorkLoadLogFlush_ProcNand(WLL_READ_START, (bufAddr + TELHI_COPY_BUF_OFFSET), 0, &wllRdInfo);

    //Copy WLL
    uint8_t* src = (uint8_t *)bufAddr + TELHI_COPY_BUF_OFFSET + ((offset - TELHI_WLL_NAND_OFFSET) % (gNfInfo.sizePage));
    uint8_t* dst = (uint8_t *)bufAddr + TELHI_REMAIN_OFFSET;
    MEM_COPY(dst, src, TELHI_MAX_TRANSFER_SIZE);

    //Enable Finish flag
    smDebugFeature.wllRdFinish = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief WLL Process NAND.

    @param[in] mode write/read

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogFlush_ProcNand (uint8_t mode, uint32_t bufAddr, uint8_t flag, WLLReadInfo_t* pWllRdInfo)
{   
    if (mode == WLL_WRITE_START)
    {
        if (gWLLInfo.wrDoneBlkIdx != SI_PARTITION_WLL_COUNT)
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 0)
            {
                gWLLInfo.wrProcFlag = flag;
                gWLLInfo.wrPorcBuf  = bufAddr;
                if ((gWLLInfo.eraseBmp & BIT(gWLLInfo.wrDoneBlkCnt)) == 0)
                {
                    if (gWLLInfo.eraseDoneBlkId == SI_PARTITION_WLL_COUNT)
                    {
                        Debug_Log(cLogWorkLoadLog, cLogWarning, ("[WLL] No block\n"));
                        return;
                    }
                    WorkLoadLogFlush_NandErase(false);
                }
                else
                {
                    ASSERT(bufAddr != NULL);
                    WorkLoadLogFlush_NandWrite(bufAddr, flag);
                }
            }
            else
            {
                if (gWLLInfo.wrWaitCnt == WLL_WAIT_BUF_CNT)
                {
                    Debug_Log(cLogWorkLoadLog, cLogWarning, ("[WLL] No Wait buffer\n"));
                    return;
                }
                MEM_COPY((void*)(gWLLInfo.waitBuf + (gWLLInfo.wrWaitCnt * WLL_FLUSH_SIZE)), (void*)gWLLInfo.wrBuf, WLL_FLUSH_SIZE);
                gWLLInfo.wrWaitCnt++;
                Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Push Wait buffer|Cnt %d\n", gWLLInfo.wrWaitCnt));
            }
        }
    }
    else if (mode == WLL_READ_START)
    {
        WorkLoadLogFlush_NandReadInit(bufAddr, pWllRdInfo);

        #if 0
        while (gWLLInfo.rdDonePage != WLL_READ_PAGE_CNT)
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 0)
            {
                WorkLoadLogFlush_NandRead();
                while(gWLLInfo.rdComRqCnt < gWLLInfo.rdSendRqCnt)
                {
                    Lut_ProcMediaReq();
                    Lut_ProcMediaDone();
                }
            }
            else
            {
                Lut_ProcMediaReq();
                Lut_ProcMediaDone();
            }
        }
        #else

        while (gWLLInfo.rdSendRqCnt != gWLLInfo.rdNumPage)
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 0)
            {
                WorkLoadLogFlush_NandRead();
            }
            else
            {
                Lut_ProcMediaReq();
                Lut_ProcMediaDone();
            }
        }

        //Proc Media done
        while (gWLLInfo.rdComRqCnt < gWLLInfo.rdSendRqCnt)
        {
            Lut_ProcMediaReq();
            Lut_ProcMediaDone();
        }
        #endif

        Debug_Log(cLogWorkLoadLog, cLogDebug, ("[WLL] Finish Read\n"));
    }

}

//-----------------------------------------------------------------------------
/**
    @brief WLL NAND erase all.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogFlush_EraseAll (void)
{
    gWLLInfo.eraseAllEnd    = 0;
    gWLLInfo.eraseDoneBlkId = 0;

    while(gWLLInfo.eraseDoneBlkId != SI_PARTITION_WLL_COUNT)
    {
        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 0)
        {
            WorkLoadLogFlush_NandErase(true);
            gWLLInfo.eraseDoneBlkId++;
        }
        else
        {
            Lut_ProcMediaReq();
            Lut_ProcMediaDone();
        }
    }

    while(!gWLLInfo.eraseAllEnd)
    {
        Lut_ProcMediaReq();
        Lut_ProcMediaDone();
    }

    MEM_CLR((void *)&gWLLInfo, sizeof(WLLInfo_t));
    #if (WORKLOADLOG_ENABLE == TRUE)
    MEM_CLR((void *)(&SYSINFO->d.MiscData.d.wllInfo.badBlk[0]), sizeof(tSI_WLL_INFO));
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief WLL NAND erase.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogFlush_NandErase (bool isEarseAll)
{
    FioReq_t   *pReq;
    uint32_t    waitPool;

    if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 0))
    {
        pReq                = FIO_PopReqHead(FIO_REQ_POOL_FREE);
        pReq->reqHdr.op     = cReqMediaEraseSlc;
        pReq->reqHdr.cpuId  = _CPU_FUNC_;
        pReq->reqHdr.die    = gRu2BlkTable->d.pList[SI_PARTITION_WLL_START + gWLLInfo.eraseDoneBlkId].die;
        if(isEarseAll)
        {
            pReq->sq.cmdIdx = WLL_ERASE_ALL;
            if (gWLLInfo.eraseDoneBlkId == (SI_PARTITION_WLL_COUNT - 1))
            {
                pReq->sq.cmdIdx = WLL_ERASE_ALL_END;
            } 
        }
        else
        {
            pReq->sq.cmdIdx = gWLLInfo.eraseDoneBlkId;
        }

        Paa_t paa;
        paa.all             = 0;
        paa.b.ch            = DIE_TO_CH(pReq->reqHdr.die);
        paa.b.ce            = DIE_TO_CE(pReq->reqHdr.die);
        paa.b.lun           = DIE_TO_LN(pReq->reqHdr.die);
        paa.b.block         = gRu2BlkTable->d.pList[SI_PARTITION_WLL_START + gWLLInfo.eraseDoneBlkId].block;
        paa.b.plane         = gRu2BlkTable->d.pList[SI_PARTITION_WLL_START + gWLLInfo.eraseDoneBlkId].plane;
        MEM_COPY(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)], &paa, sizeof(Paa_t));

        #if (WLL_DEBUG_LOG)
            Debug_Log(cLogSystem, cLogInfo, ("[WLL E] D:%d CH:%x CE:%x L:%x Pl:%x B:%x\n", pReq->reqHdr.die, paa.b.ch, paa.b.ce, paa.b.lun, paa.b.plane, paa.b.block));
            Debug_Log(cLogSystem, cLogInfo, ("[WLL E] Done:%x\n", gWLLInfo.eraseDoneBlkId));
        #endif

        pReq->sq.paaCnt     = WLL_ERASE_CNT;
        #if (WORKLOADLOG_ENABLE == TRUE)
        pReq->sq.css        = BE_REQ_WLL;
        #endif
        pReq->sq.flag       = FIO_F_NO_MKERR;
        pReq->reqHdr.auFmt  = 0;
        pReq->sq.paaAddr    = (uint32_t)(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)]);

        waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
        FIO_PushReq(waitPool, pReq);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief WLL NAND write.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogFlush_NandWrite(uint32_t buf, uint8_t flag)
{
    uint32_t   waitPool;
    FioReq_t  *pReq;

    if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 0)
    {
        //Req//
        pReq                   = FIO_PopReqHead(FIO_REQ_POOL_FREE);
        pReq->pMsgHost         = NULL;
        pReq->reqHdr.op        = cReqMediaWriteSlc;
        pReq->reqHdr.cpuId     = (_CPU_FUNC_);

        #if (WORKLOADLOG_ENABLE == TRUE)
        pReq->sq.css           = BE_REQ_WLL;
        #endif
        pReq->sq.flag          = FIO_F_NO_MKERR | FIO_F_MUTE;
        pReq->sq.paaCnt        = WLL_PAA_PER_PL;
        pReq->reqHdr.auFmt     = cMediaAuFmtE2e4KB;
        pReq->reqHdr.die       = gRu2BlkTable->d.pList[SI_PARTITION_WLL_START + gWLLInfo.wrDoneBlkIdx].die;
        pReq->sq.cmdIdx        = flag;
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        pReq->sq.raidCmd       = 0;//RAID_CMD_NON;
        #endif

        Paa_t paa;
        paa.all                = 0;
        paa.b.ch               = DIE_TO_CH(pReq->reqHdr.die);
        paa.b.ce               = DIE_TO_CE(pReq->reqHdr.die);
        paa.b.lun              = DIE_TO_LN(pReq->reqHdr.die);
        paa.b.block            = gRu2BlkTable->d.pList[SI_PARTITION_WLL_START + gWLLInfo.wrDoneBlkIdx].block;
        paa.b.plane            = gRu2BlkTable->d.pList[SI_PARTITION_WLL_START + gWLLInfo.wrDoneBlkIdx].plane;
        paa.b.page             = gWLLInfo.wrDonePage;

        // one page
        for (uint8_t paaIdx = 0; paaIdx < WLL_PAA_PER_PL; paaIdx++)
        {
            gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid) + paaIdx].all = paa.all;
        }

        pReq->sq.paaAddr   = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)];
        pReq->sq.bufAddr   = (buf >> SSD_ADDR_SHIFT);

        waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
        FIO_PushReq(waitPool, pReq);

        #if (WLL_DEBUG_LOG)
            Debug_Log(cLogSystem, cLogInfo, ("[WLL W] D:%d CH:%x CE:%x L:%x Pl:%x B:%x\n", pReq->reqHdr.die, paa.b.ch, paa.b.ce, paa.b.lun, paa.b.plane, paa.b.block));
            Debug_Log(cLogSystem, cLogInfo, ("[WLL W] Page:%x done:%x id:%x\n", gWLLInfo.wrDonePage, gWLLInfo.wrDoneBlkCnt, gWLLInfo.wrDoneBlkIdx));
        #endif

        if (++gWLLInfo.wrDonePage == WLL_PAGE_PER_BLK)
        {
            gWLLInfo.wrDonePage = 0;
            gWLLInfo.wrDoneBlkCnt++;
            gWLLInfo.wrDoneBlkIdx++;
            while(gWLLInfo.badBlk[gWLLInfo.wrDoneBlkIdx])
            {
                Debug_Log(cLogWorkLoadLog, cLogWarning, ("[WLL] Jump over blk|%d\n", gWLLInfo.wrDoneBlkIdx));
                if (++gWLLInfo.wrDoneBlkIdx == SI_PARTITION_WLL_COUNT)
                {
                    #if (WORKLOADLOG_ENABLE == TRUE)
                    BEGIN_MULTI_CS(cSpinLockWorkLoadLog);
                    SYSINFO->d.MiscData.d.wllInfo.wrDonePage   = gWLLInfo.wrDonePage;
                    SYSINFO->d.MiscData.d.wllInfo.wrDoneBlkCnt = gWLLInfo.wrDoneBlkCnt;
                    SYSINFO->d.MiscData.d.wllInfo.wrDoneBlkIdx = gWLLInfo.wrDoneBlkIdx;
                    END_MULTI_CS(cSpinLockWorkLoadLog);
                    #endif
                    break;
                }
            }
        }
        #if (WORKLOADLOG_ENABLE == TRUE)
        BEGIN_MULTI_CS(cSpinLockWorkLoadLog);
        SYSINFO->d.MiscData.d.wllInfo.wrDonePage   = gWLLInfo.wrDonePage;
        SYSINFO->d.MiscData.d.wllInfo.wrDoneBlkCnt = gWLLInfo.wrDoneBlkCnt;
        SYSINFO->d.MiscData.d.wllInfo.wrDoneBlkIdx = gWLLInfo.wrDoneBlkIdx;
        END_MULTI_CS(cSpinLockWorkLoadLog);
        #endif
    }
}

//-----------------------------------------------------------------------------
/**
    @brief WLL NAND read init.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogFlush_NandReadInit(uint32_t bufAddr, WLLReadInfo_t* pWllRdInfo)
{
    //Check read buffer
    ASSERT(bufAddr != NULL);

    //Check read number of pages
    ASSERT(pWllRdInfo->numPage != 0);

    gWLLInfo.rdDoneBlkIdx = pWllRdInfo->startBlk;
    gWLLInfo.rdStepPage   = pWllRdInfo->startPage;
    gWLLInfo.rdNumPage    = pWllRdInfo->numPage;
    gWLLInfo.rdSendRqCnt  = 0;
    gWLLInfo.rdComRqCnt   = 0;
    gWLLInfo.rdBuf        = (uint8_t*)bufAddr;
}

//-----------------------------------------------------------------------------
/**
    @brief WLL NAND read.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogFlush_NandRead(void)
{
    uint32_t   waitPool, dest, size;
    FioReq_t  *pReq;

    if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 0)
    {
        //Req//
        pReq                        = FIO_PopReqHead(FIO_REQ_POOL_FREE);
        pReq->pMsgHost              = NULL;
        pReq->reqHdr.op             = cReqMediaReadSlc;
        pReq->reqHdr.cpuId          = (_CPU_FUNC_);
        pReq->reqHdr.readFlowCtrl   = cXferFwll;

        #if (WORKLOADLOG_ENABLE == TRUE)
        pReq->sq.css                = BE_REQ_WLL;
        #endif
        pReq->sq.flag               = FIO_F_NO_MKERR | FIO_F_MUTE | FIO_F_NO_TRACELOG;
        pReq->sq.paaCnt             = WLL_PAA_PER_PL;
        pReq->reqHdr.auFmt          = cMediaAuFmtE2e4KB;
        pReq->reqHdr.die            = gRu2BlkTable->d.pList[SI_PARTITION_WLL_START + gWLLInfo.rdDoneBlkIdx].die;
        pReq->sq.cmdIdx             = gWLLInfo.rdSendRqCnt;
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        pReq->sq.raidCmd            = 0;//RAID_CMD_NON;
        #endif
        Paa_t paa;
        paa.all                     = 0;
        paa.b.ch                    = DIE_TO_CH(pReq->reqHdr.die);
        paa.b.ce                    = DIE_TO_CE(pReq->reqHdr.die);
        paa.b.lun                   = DIE_TO_LN(pReq->reqHdr.die);
        paa.b.block                 = gRu2BlkTable->d.pList[SI_PARTITION_WLL_START + gWLLInfo.rdDoneBlkIdx].block;
        paa.b.plane                 = gRu2BlkTable->d.pList[SI_PARTITION_WLL_START + gWLLInfo.rdDoneBlkIdx].plane;
        paa.b.page                  = gWLLInfo.rdStepPage;

        // one page
        for (uint8_t paaIdx = 0; paaIdx < WLL_PAA_PER_PL; paaIdx++)
        {
            gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid) + paaIdx].all = paa.all;
        }

        size             = pReq->sq.paaCnt * gNfInfo.sizeFrag;
        #if 0
        dest             = (uint32_t)gWLLInfo.rdBuf + (gWLLInfo.rdDonePage * size);
        #else
        dest             = (uint32_t)gWLLInfo.rdBuf + (gWLLInfo.rdSendRqCnt * size);
        #endif
        pReq->sq.paaAddr = paa.all;
        pReq->sq.bufAddr = (dest >> SSD_ADDR_SHIFT);

        waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
        FIO_PushReq(waitPool, pReq);

        #if (WLL_DEBUG_LOG)
            Debug_Log(cLogSystem, cLogInfo, ("[WLL R] D:%d CH:%x CE:%x L:%x Pl:%x B:%x\n", pReq->reqHdr.die, paa.b.ch, paa.b.ce, paa.b.lun, paa.b.plane, paa.b.block));
            #if 0
            Debug_Log(cLogSystem, cLogInfo, ("[WLL R] Page:%x doneP:%x id:%x\n", gWLLInfo.rdStepPage, gWLLInfo.rdDonePage, gWLLInfo.rdDoneBlkIdx));
            #else
            Debug_Log(cLogSystem, cLogInfo, ("[WLL R] Page:%x doneP:%x id:%x\n", gWLLInfo.rdStepPage, gWLLInfo.rdSendRqCnt, gWLLInfo.rdDoneBlkIdx));
            #endif
        #endif
        
        gWLLInfo.rdSendRqCnt++;
        if (++gWLLInfo.rdStepPage == WLL_PAGE_PER_BLK)
        {
            gWLLInfo.rdStepPage = 0;
            gWLLInfo.rdDoneBlkIdx++;
            while(gWLLInfo.badBlk[gWLLInfo.rdDoneBlkIdx])
            {
                Debug_Log(cLogWorkLoadLog, cLogWarning, ("[WLL] Jump over blk|%d\n", gWLLInfo.rdDoneBlkIdx));
                if (++gWLLInfo.rdDoneBlkIdx == SI_PARTITION_WLL_COUNT) break;
            }
        }
    }
}

//-----------------------------------------------------------------------------
//  ########################### WLL UART ##################################
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Dump WLL information.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogFlush_DumpInfo (void)
{
    Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL E] Blk|%d Bmp|%x\n", gWLLInfo.eraseDoneBlkId, gWLLInfo.eraseBmp));
    Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL W] Blk|%d BlkCnt|%d Page|%d\n", gWLLInfo.wrDoneBlkIdx, gWLLInfo.wrDoneBlkCnt, gWLLInfo.wrDonePage));
    Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL R] Blk|%d PageCnt|%d step|%d done|%d\n", gWLLInfo.rdDoneBlkIdx, gWLLInfo.rdNumPage, gWLLInfo.rdStepPage, gWLLInfo.rdDonePage));
}

//-----------------------------------------------------------------------------
/**
    @brief Dump WLL write and read buffer.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void WorkLoadLogFlush_DumpBuf (uint8_t entryId)
{
    Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL W-Buf] entry|%d\n", entryId));
    Debug_DumpMemU32((uint32_t)gWLLInfo.wrBuf + (entryId * KBYTE), 4 * KBYTE);

    #if (WLL_DUMP_BUF == TRUE)
        Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL NOR-Buf]\n"));
        HalSflash_Read(cSfDeviceIndex0, (void*)gWLLInfo.dumpBuf, SFH_ADDR(WORKLOADLOG), WLL_FLUSH_SIZE, SerailFlash_GetDeviceTable());
        Debug_DumpMemU32((uint32_t)gWLLInfo.dumpBuf, 16 * KBYTE);
    #endif

    Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL Prev-Buf]\n"));
    Debug_DumpMemU32((uint32_t)HW_DDR_R8WLLPREV_ADDR, 4 * KBYTE);
    
}