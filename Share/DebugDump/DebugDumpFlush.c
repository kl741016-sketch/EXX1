/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

//=============================================================================
//
//! @file
//! @brief debug dump code 
//!
//=============================================================================
/***********************************************************************************
*                                                                                  *
* Include files                                                        *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "MessageTypes.h"
#include "Debug.h"
#include "MemIo.h"
#include "FirmwareConfig.h"
#include "DebugDumpFlush.h"
#include "MemoryMapShared.h"
#include "HalNvmeController.h"
#include "LutMain.h"
#include "LutMsg.h"
#include "LutMsgProc.h"
#include "Fio.h"
#include "HalSflash.h"
#include "SerialFlash.h"
#include "TraceLogRecord.h"
/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define DD_NAND_DEBUG       (false)
#define FD_PAA_PER_PL       ((uint32_t)(gNfInfo.numFrag))
#define FD_PAGE_PER_BLK     (gNfInfo.numWl)
#define FD_ERASE_PAA_CNT    (0x01)
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
FullDumpInfo_t gFullDumpInfo;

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
void DebugDumpFlush_SaveDump       (void);
void DebugDumpFlush_NandErase      (void);
void DebugDumpFlush_InfoNorWrite   (void);
void DebugDumpFlush_NandEraseInit  (void);
void DebugDumpFlush_JumpOverBadBlk (void);
void DebugDumpFlush_ProcNandPage   (FullDumpNandMode_t mode, uint64_t bufAddr);
void DebugDumpFlush_NandInit       (FullDumpNandMode_t mode, uint32_t offset);
void DebugDumpFlush_ProcNand       (FullDumpNandMode_t mode, uint64_t bufAddr, uint32_t offset);
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Debug dump flush one time Init.

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpFlush_OneTimeInit (void)
{
    MEM_CLR((void*)&gFullDumpInfo, sizeof(FullDumpInfo_t));
    
    gFullDumpInfo.status = FD_S_IDLE;

    DebugDumpRecord_OneTimeInit();

    DebugDumpFlush_SaveDump();

    Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Flush Init\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief Debug Dump process data 

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpFlush_ProcData (FullDumpNandMode_t mode, uint64_t bufAddr, uint32_t offset)
{    
    if (mode == cDD_Write) 
    {   
        // Reference SRS_NVMeSpec
        // Error Injection Flow: Host send Set feature(E1h) --> Debug Dump Trigger --> Erase Dump --> Save Dump --> Set CSTS.CFS = 1
        // Recovery Flow:        Host send controller reset --> send Get Log Page(option) --> send NVMe format

        // Write Mini Dump to NOR
        Debug_Log(cLogDebugDump, cLogInfo, ("[MD] Write start...\n"));
        DebugDump_MiniDumpNorWrite ((uint32_t)MINIDUMP, SFH_ADDR(MINIDUMP), HW_DDR_MINIDUMP_SIZE, MD_SECTOR_COUNT, smDebugDumpInfo.lastMiniDumpIdx * HW_DDR_MINIDUMP_SIZE);
        DebugDumpFlush_InfoNorWrite();
        Debug_Log(cLogDebugDump, cLogInfo, ("[MD] Write Finish\n"));
        
        // Write Full Dump to NAND
        #if (FULLDUMP_ENABLE)
        if (FULLDUMPBITMAP & BIT(MINIDUMP->header.symbol))
        {
            if (smDebugDumpInfo.fullDumpExist == false)
            {
                DebugDumpFlush_ProcNand(mode, bufAddr, offset);
                Debug_Log(cLogDebugDump, cLogInfo, ("[FD] Write Finish\n"));
            }
        }
        #endif

        // Set CSTS.CFS = 1
        HalNvme_ControllerSetCstsCfs(0);
        
        smTrCloseIpcFlag = false;
    }
    else if (mode == cDD_Read)  
    {
        // Read Debug Dump Information from NOR
        DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);
        
        // Read The Latest Mini Dump from NOR
        DebugDump_MiniDumpNorRead((uint32_t)MINIDUMP, SFH_ADDR(MINIDUMP), HW_DDR_MINIDUMP_SIZE, smDebugDumpInfo.rdMiniDumpIdx * HW_DDR_MINIDUMP_SIZE);
        
        // Check Mini Dump
        if (MINIDUMP->header.signature != MINIDUMP_SIGNATURE)
        {
            MEM_CLR((uint8_t*)MINIDUMP, HW_DDR_MINIDUMP_SIZE);
            Debug_Log(cLogDebugDump, cLogError, ("[DD] No data\n"));
        }
        #if (FULLDUMP_ENABLE)   
        else if((FULLDUMPBITMAP & BIT(MINIDUMP->header.symbol)) && (smDebugDumpInfo.fullDumpExist))
        {
            if (bufAddr == NULL) 
            {
                Debug_Log(cLogDebugDump, cLogError, ("[DD] Buffer Null\n"));
                return;
            }

            // Flush Full Dump to NAND
            DebugDumpFlush_ProcNand(mode, bufAddr, offset);
        }
        #endif
    }                 
}

//-----------------------------------------------------------------------------
/**
    @brief Debug Dump Erase dump 

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpFlush_EraseDump (void)
{
    Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Erase Start\n"));
    
    //Erase MiniDump
    HalSflash_EraseSector(cSfDeviceIndex0, SFH_ADDR(MINIDUMP), SFH_SECTOR_CNT(MINIDUMP), 3, SerailFlash_GetDeviceTable());
    Debug_Log(cLogDebugDump, cLogInfo, ("[MD] Erase Finish\n"));

    #if (FULLDUMP_ENABLE)
    //Erase Fulldump
    DebugDumpFlush_NandEraseInit();
    while(gFullDumpInfo.eraseFlow != SI_PARTITION_FULLDUMP_COUNT)
    {
        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 0)
        {          
            DebugDumpFlush_NandErase();
        }
        else 
        {
            Lut_ProcMediaReq();
            Lut_ProcMediaDone();
        }
    }
    while(gFullDumpInfo.eraseDone != SI_PARTITION_FULLDUMP_COUNT)
    {
        Lut_ProcMediaReq();
        Lut_ProcMediaDone();
    }   
    #endif

    DebugDump_InfoClear();
    
    Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Erase Finish\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief Debug Dump Record NAND information 

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpFlush_RecordNandInfo (void)
{
    DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);

    smDebugDumpInfo.fullDumpExist               = true;
    smDebugDumpInfo.fullDumpInfo.b.endBlkIdx    = gFullDumpInfo.endBlkIdx;
    smDebugDumpInfo.fullDumpInfo.b.endPage      = gFullDumpInfo.endPaa.b.page;
    smDebugDumpInfo.fullDumpInfo.b.badBlockCnt  = gFullDumpInfo.badBlockCnt;
    DD_COPY_BUFFER(smDebugDumpInfo.badBlock, gFullDumpInfo.badBlock, SI_PARTITION_FULLDUMP_COUNT);

    DebugDump_MiniDumpNorWrite((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 1, 0);
}

//-----------------------------------------------------------------------------
/**
    @brief Debug Dump dump information 

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpFlush_DumpInfo (void)
{
    Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Debug Dump Information\n"));
    Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Tele ofset %x|%x\n", TELHI_TRACELOG_DRAM_OFFSET, TELCI_AREA3_OFFSET));
    Debug_Log(cLogDebugDump, cLogInfo, ("[DD] FA|%d Occur|%d Trigger|%d notify|%d\n", smDebugFeature.FAMode, smDebugFeature.occurred, smDebugFeature.trigger, smDebugFeature.notifyLut));
    Debug_Log(cLogDebugDump, cLogInfo, ("[DD] bootBmp|%x finishBmp|%x|%d\n", smDebugFeature.bootFinishBitMap, smDebugFeature.finishRecord, sizeof(PoolInfo_t)));
    Debug_Log(cLogDebugDump, cLogInfo, ("[MD] IPC TOTAL NUM SQ:%d CQ:%d\n", TOTAL_SQ_NUM, TOTAL_CQ_NUM));
    Debug_Log(cLogDebugDump, cLogInfo, ("[MD] D0 Size:%d|%d|%d \n", sizeof(MINIDUMP->PoolInfo.Data0MsgPoolCnt), sizeof(MINIDUMP->PoolInfo.Data0MsgData), sizeof(MINIDUMP->PoolInfo.Data0FioData)));
    Debug_Log(cLogDebugDump, cLogInfo, ("[MD] D1 Size:%d|%d|%d \n", sizeof(MINIDUMP->PoolInfo.Data1MsgPoolCnt), sizeof(MINIDUMP->PoolInfo.Data1MsgData), sizeof(MINIDUMP->PoolInfo.Data1FioData)));
    Debug_Log(cLogDebugDump, cLogInfo, ("[MD] Buf Size:%d|%d|%d \n", sizeof(MINIDUMP->PoolInfo.BufMsgPoolCnt), sizeof(MINIDUMP->PoolInfo.BufMsgData), sizeof(MINIDUMP->PoolInfo.BufFioData)));
    Debug_Log(cLogDebugDump, cLogInfo, ("[MD] Lut Size:%d|%d|%d \n", sizeof(MINIDUMP->PoolInfo.LutMsgPoolCnt), sizeof(MINIDUMP->PoolInfo.LutMsgData), sizeof(MINIDUMP->PoolInfo.LutFioData)));
    Debug_Log(cLogDebugDump, cLogInfo, ("[MD] BE Size:%d|%d|%d \n", sizeof(MINIDUMP->PoolInfo.Be0FioJobPoolCnt), sizeof(MINIDUMP->PoolInfo.Be0FioJobData), sizeof(PoolInfo_t)));
    Debug_Log(cLogDebugDump, cLogInfo, ("[MD] Buf %x|%x|%x|%x \n", MINIDUMP->PoolInfo.BufMsgPoolCnt, MINIDUMP->PoolInfo.BufMsgData, MINIDUMP->PoolInfo.BufFioReqCnt, MINIDUMP->PoolInfo.BufFioData));
    Debug_Log(cLogDebugDump, cLogInfo, ("[MD] Lut %x|%x|%x|%x \n", MINIDUMP->PoolInfo.LutMsgPoolCnt, MINIDUMP->PoolInfo.LutMsgData, MINIDUMP->PoolInfo.LutFioReqCnt, MINIDUMP->PoolInfo.LutFioData));
    Debug_Log(cLogDebugDump, cLogInfo, ("[MD] Be %x|%x|%x|%x|%x|%x \n", MINIDUMP->PoolInfo.Be0FioJobPoolCnt, MINIDUMP->PoolInfo.Be0FioJobData, MINIDUMP->PoolInfo.Be1FioJobPoolCnt, MINIDUMP->PoolInfo.Be1FioJobData, MINIDUMP->PoolInfo.Be3FioJobPoolCnt, MINIDUMP->PoolInfo.Be3FioJobData));
}
/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                    *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Debug dump save data.

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpFlush_SaveDump (void)
{
    FirmwareConfig_t *pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
    
    if (pFwCfg->bootMode == cInitBootColdFAMode)
    {
        if (DebugDumpFlush_CheckLoaderFlush() != true)
        {
            DebugDumpFlush_ProcData(cDD_Write, smDramC0FtlFragTblAddr, 0);
            Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Flush Finish\n"));
        }
        else
        {
            DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);
            smDebugDumpInfo.loaderFlush = 0;
            DebugDump_MiniDumpNorWrite((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 1, 0);
            Debug_Log(cLogDebugDump, cLogInfo, ("[DD] Already Flush\n"));
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Debug Dump Process NAND 

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpFlush_ProcNand (FullDumpNandMode_t mode, uint64_t bufAddr, uint32_t offset)
{
    if (mode == cDD_Write)
    {
        DebugDumpFlush_NandEraseInit();
    
        while(gFullDumpInfo.eraseFlow != SI_PARTITION_FULLDUMP_COUNT)
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 0)
            {          
                DebugDumpFlush_NandErase();
            }
            else 
            {
                Lut_ProcMediaReq();
                Lut_ProcMediaDone();
            }
        }

        while(gFullDumpInfo.eraseDone != SI_PARTITION_FULLDUMP_COUNT)
        {
            Lut_ProcMediaReq();
            Lut_ProcMediaDone();
        }   
    }
   
    DebugDumpFlush_NandInit(mode, offset);
    
    if (gFullDumpInfo.badBlockCnt < SI_PARTITION_FULLDUMP_COUNT)
    {
        while(gFullDumpInfo.dataStep < gFullDumpInfo.maxStepCnt)
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 0)
            {
                //Error handle
                if ((gFullDumpInfo.status & FD_S_WRITE_FAIL) == true)
                {
                    DebugDumpFlush_JumpOverBadBlk();
                    if (gFullDumpInfo.doneBlkIdx == SI_PARTITION_FULLDUMP_COUNT) break;
                }

                if ((gFullDumpInfo.dataStep - gFullDumpInfo.doneJob) < FD_JOB_LIMIT)
                {
                    DebugDumpFlush_ProcNandPage(mode, bufAddr);
                    if (gFullDumpInfo.doneBlkIdx == SI_PARTITION_FULLDUMP_COUNT) break;
                }
                else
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
        
        while ((gFullDumpInfo.dataStep - gFullDumpInfo.doneJob) > 0)
        {
            Lut_ProcMediaReq();
            Lut_ProcMediaDone();
        }
    }
}

//-----------------------------------------------------------------------------
//  ########################### Erase NAND #############################
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Full dump Nand Erase Init

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpFlush_NandEraseInit (void)
{
    BIT_CLR(gFullDumpInfo.status, FD_S_ERASE_FAIL);

    gFullDumpInfo.eraseBlock   = SI_PARTITION_FULLDUMP_COUNT;
    gFullDumpInfo.eraseDone    = 0;
    gFullDumpInfo.eraseFlow    = 0;
    gFullDumpInfo.eraseFailCnt = 0;

    MEM_CLR(gFullDumpInfo.badBlock, SI_PARTITION_FULLDUMP_COUNT);
    gFullDumpInfo.badBlockCnt  = 0;
    gFullDumpInfo.endBlkIdx    = 0;
    gFullDumpInfo.endPaa.all   = 0;

    Debug_Log(cLogDebugDump, cLogInfo, ("[FD] Erase Start!\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief Full dump Nand Erase

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpFlush_NandErase (void)
{
    FioReq_t   *pReq;
    uint32_t    waitPool;

    if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 0) && (gFullDumpInfo.eraseFlow != SI_PARTITION_FULLDUMP_COUNT))
    {
        pReq                = FIO_PopReqHead(FIO_REQ_POOL_FREE);                           
        pReq->reqHdr.op     = cReqMediaEraseSlc;                                            
        pReq->reqHdr.cpuId  = _CPU_FUNC_;
        pReq->reqHdr.die    = gRu2BlkTable->d.pList[SI_PARTITION_FULLDUMP_START + gFullDumpInfo.eraseFlow].die;         
        pReq->sq.cmdIdx     = gFullDumpInfo.eraseFlow;

        Paa_t    paa;

        paa.all     = 0;
        paa.b.ch    = DIE_TO_CH(pReq->reqHdr.die);
        paa.b.ce    = DIE_TO_CE(pReq->reqHdr.die);
        paa.b.lun   = DIE_TO_LN(pReq->reqHdr.die);
        paa.b.block = gRu2BlkTable->d.pList[SI_PARTITION_FULLDUMP_START + gFullDumpInfo.eraseFlow].block;
        paa.b.plane = gRu2BlkTable->d.pList[SI_PARTITION_FULLDUMP_START + gFullDumpInfo.eraseFlow].plane;
        MEM_COPY(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)], &paa, sizeof(Paa_t));

        #if (DD_NAND_DEBUG)
        Debug_Log(cLogSystem, cLogInfo, ("[FD E] D:%d F:%d CH:%x CE:%x L:%x Pl:%x B:%x\n", pReq->reqHdr.die, gFullDumpInfo.eraseFlow, paa.b.ch, paa.b.ce, paa.b.lun, paa.b.plane, paa.b.block));
        #endif

        pReq->sq.paaCnt     = FD_ERASE_PAA_CNT;
        #if (DEBUGDUMP_ENABLE == TRUE) && (FULLDUMP_ENABLE == TRUE)
        pReq->sq.css        = BE_REQ_FD;
        #endif                                                   
        pReq->sq.flag       = FIO_F_NO_MKERR | FIO_F_MUTE;                                              
        pReq->reqHdr.auFmt  = 0;                                                            
        pReq->sq.paaAddr    = (uint32_t)(&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)]);

        waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
        FIO_PushReq(waitPool, pReq);

        gFullDumpInfo.eraseFlow++;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Full dump jump over bad block

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpFlush_JumpOverBadBlk (void)
{
    uint8_t blkCnt = 1;
    if (gFullDumpInfo.badBlock[gFullDumpInfo.doneBlkIdx] != true)
    {
        if (gFullDumpInfo.badBlock[gFullDumpInfo.doneBlkIdx - 1])
        {
            gFullDumpInfo.badBlock[gFullDumpInfo.doneBlkIdx] = true;
            if (gFullDumpInfo.doneBlkCnt > 0) 
            {
                gFullDumpInfo.doneBlkCnt--;
            }
            blkCnt++;
        }
    }
    
    gFullDumpInfo.dataStep  = gFullDumpInfo.doneBlkCnt * FD_PAGE_PER_BLK;
    gFullDumpInfo.doneJob   = gFullDumpInfo.dataStep;
    gFullDumpInfo.donePage  = 0;
    gFullDumpInfo.doneBlkIdx++;
    
    while(gFullDumpInfo.badBlock[gFullDumpInfo.doneBlkIdx])
    {
        if(++gFullDumpInfo.doneBlkIdx == SI_PARTITION_FULLDUMP_COUNT) break;
    }
    BIT_CLR(gFullDumpInfo.status, FD_S_WRITE_FAIL);

    Debug_Log(cLogDebugDump, cLogWarning, ("[FD] Jump Cnt:%d\n", blkCnt));
}

//-----------------------------------------------------------------------------
//  ########################### Write/Read NAND #############################
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Full dump Nand Init

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpFlush_NandInit (FullDumpNandMode_t mode, uint32_t offset)
{
    gFullDumpInfo.dataStep   = 0;
    gFullDumpInfo.doneJob    = 0;
    gFullDumpInfo.doneBlkIdx = 0;
    gFullDumpInfo.doneBlkCnt = 0;
    gFullDumpInfo.donePage   = 0;
    gFullDumpInfo.maxStepCnt = FD_TOTAL_JOB;

    while(gFullDumpInfo.badBlock[gFullDumpInfo.doneBlkIdx])
    {
        Debug_Log(cLogDebugDump, cLogWarning, ("[FD] Jump over Idx:%d\n",  gFullDumpInfo.doneBlkIdx));
        gFullDumpInfo.doneBlkIdx++;
    }

    if (mode == cDD_Read) 
    {
        DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);
        MEM_COPY(gFullDumpInfo.badBlock, smDebugDumpInfo.badBlock, SI_PARTITION_FULLDUMP_COUNT);
        gFullDumpInfo.badBlockCnt = smDebugDumpInfo.fullDumpInfo.b.badBlockCnt;
        gFullDumpInfo.maxStepCnt  = FD_TELEMETRY_READ_JOB;
        gFullDumpInfo.doneBlkIdx  = ((offset - TELCI_FULLDUMP_OFFSET) / (gNfInfo.sizePage)) / (uint32_t)(gNfInfo.numWl);
        gFullDumpInfo.donePage    = ((offset - TELCI_FULLDUMP_OFFSET) / (gNfInfo.sizePage)) % (uint32_t)(gNfInfo.numWl);
        
        if (gFullDumpInfo.badBlockCnt)
        {
            while(gFullDumpInfo.badBlock[gFullDumpInfo.doneBlkIdx])
            {
                gFullDumpInfo.doneBlkIdx++;
                if (gFullDumpInfo.doneBlkIdx == SI_PARTITION_FULLDUMP_COUNT)
                {
                    Debug_Log(cLogDebugDump, cLogError, ("[FD] No Blks\n"));
                    break;
                }
            }
        }
    }

    Debug_Log(cLogDebugDump, cLogInfo, ("[FD] %s Start...\n", (mode == 0) ? "Write" : "Read"));
}

//-----------------------------------------------------------------------------
/**
    @brief Full dump Process Nand page 

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpFlush_ProcNandPage (FullDumpNandMode_t mode, uint64_t bufAddr)
{
    uint32_t   size, waitPool;
    uint64_t   dest;
    FioReq_t  *pReq;
    
    //Req//
    pReq                          = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pReq->pMsgHost                = NULL;
    pReq->reqHdr.op               = cReqMediaWriteSlc;
    pReq->reqHdr.cpuId            = (_CPU_FUNC_);

    #if (DEBUGDUMP_ENABLE == TRUE) && (FULLDUMP_ENABLE == TRUE)
    pReq->sq.css                  = BE_REQ_FD;
    #endif
    pReq->sq.flag                 = FIO_F_NO_MKERR | FIO_F_MUTE;
    pReq->sq.paaCnt               = FD_PAA_PER_PL;
    pReq->reqHdr.auFmt            = cMediaAuFmtE2e4KB;
    pReq->reqHdr.die              = gRu2BlkTable->d.pList[SI_PARTITION_FULLDUMP_START + gFullDumpInfo.doneBlkIdx].die;
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    pReq->sq.raidCmd              = 0;//RAID_CMD_NON;
    #endif
    Paa_t   paa;

    paa.all     = 0;
    paa.b.ch    = DIE_TO_CH(pReq->reqHdr.die);
    paa.b.ce    = DIE_TO_CE(pReq->reqHdr.die);
    paa.b.lun   = DIE_TO_LN(pReq->reqHdr.die);
    paa.b.block = gRu2BlkTable->d.pList[SI_PARTITION_FULLDUMP_START + gFullDumpInfo.doneBlkIdx].block;
    paa.b.plane = gRu2BlkTable->d.pList[SI_PARTITION_FULLDUMP_START + gFullDumpInfo.doneBlkIdx].plane;
    paa.b.page  = gFullDumpInfo.donePage; 

    // one page
    for (uint8_t paaIdx = 0; paaIdx < FD_PAA_PER_PL; paaIdx++)
    {
        gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid) + paaIdx].all = paa.all;
    }

    pReq->sq.paaAddr = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)];
    
    size  = pReq->sq.paaCnt * gNfInfo.sizeFrag;
    dest  = bufAddr + (gFullDumpInfo.dataStep * size);
    
    pReq->sq.bufAddr = (dest >> SSD_ADDR_SHIFT);
    pReq->sq.cmdIdx  = gFullDumpInfo.doneBlkIdx; 
    
    //Read
    if (mode == cDD_Read)
    {
        pReq->reqHdr.op               = cReqMediaReadSlc;
        pReq->reqHdr.readFlowCtrl     = cXferFwll;
        pReq->sq.paaAddr              = paa.all;
    }

    #if (DD_NAND_DEBUG)
    Debug_Log(cLogSystem, cLogInfo, ("[FD] D:%d P:%d CH:%x CE:%x L:%x Pl:%x B:%x\n", pReq->reqHdr.die, paa.b.page, paa.b.ch, paa.b.ce, paa.b.lun, paa.b.plane, paa.b.block));
    Debug_Log(cLogSystem, cLogInfo, ("[FD] Done:%d D:%d B:%x Pl:%x\n", gFullDumpInfo.doneBlkIdx, gRu2BlkTable->d.pList[SI_PARTITION_FULLDUMP_START + gFullDumpInfo.doneBlkIdx].die, gRu2BlkTable->d.pList[SI_PARTITION_FULLDUMP_START + gFullDumpInfo.doneBlkIdx].block, gRu2BlkTable->d.pList[SI_PARTITION_FULLDUMP_START + gFullDumpInfo.doneBlkIdx].plane));
    #endif

    waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);    
    FIO_PushReq(waitPool, pReq);
    
    if (++gFullDumpInfo.dataStep == FD_TOTAL_JOB)
    {
        gFullDumpInfo.endBlkIdx  = gFullDumpInfo.doneBlkIdx;
        gFullDumpInfo.endPaa.all = paa.all;
    } 
    else 
    {
        if (++gFullDumpInfo.donePage == FD_PAGE_PER_BLK)
        {
            gFullDumpInfo.doneBlkIdx++;
            gFullDumpInfo.doneBlkCnt++;
            while(gFullDumpInfo.badBlock[gFullDumpInfo.doneBlkIdx])
            {
                Debug_Log(cLogDebugDump, cLogWarning, ("[FD] Mode:%d Jump over blk|%d\n", mode, gFullDumpInfo.doneBlkIdx));
                if(++gFullDumpInfo.doneBlkIdx == SI_PARTITION_FULLDUMP_COUNT) break; 
            }

            gFullDumpInfo.donePage = 0;
        }
    }
}

//-----------------------------------------------------------------------------
//  ########################### Debug Dump Information ########################
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Debug Dump Info NOR write 

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
void DebugDumpFlush_InfoNorWrite (void)
{
    DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);
    
    smDebugDumpInfo.symbol         = MINIDUMP->header.symbol;
    smDebugDumpInfo.adminMode      = true;
    smDebugDumpInfo.noFailOccurred = false;
    smDebugDumpInfo.rdMiniDumpIdx  = smDebugDumpInfo.lastMiniDumpIdx;
    if (++smDebugDumpInfo.lastMiniDumpIdx >= MD_MAX_NUM) smDebugDumpInfo.lastMiniDumpIdx = (MD_MAX_NUM - 1);

    DebugDump_MiniDumpNorWrite((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 1, 0);
}

//-----------------------------------------------------------------------------
/**
    @brief Check Loader Flush

    @param[in] none     

    @return   none
**/
//-----------------------------------------------------------------------------
bool DebugDumpFlush_CheckLoaderFlush (void)
{
    DebugDump_MiniDumpNorRead((uint32_t)&smDebugDumpInfo, SFH_ADDR(MINIDUMPINFO), sizeof(DebugDumpInfo_t), 0);

    return smDebugDumpInfo.loaderFlush;
}