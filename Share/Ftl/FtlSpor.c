/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
//=============================================================================
//
//! Flash Translation Layer
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "KernelUser.h"
#include "MemIo.h"
#include "HalIpcc.h"
#include "HalIrq.h"
#include "HalTimer.h"
#include "SharedVarsSoc.h"
#include "Ftl.h"

#include "Taa.h"
#include "miniReclainUnitManager.h"
#include "reclainUnitManager.h"
#include "FirmwareConfig.h"
//#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
//#include "Multichunk.h"
#include "Fio.h"
//#include "Cache.h"

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "LutMsgProc.h"
#include "LutProcessorIpc.h"
#include "LutMain.h"
#endif
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#include "BufferProcessorIpc.h"
#include "PlacementCtrl.h"
#include "BufferMain.h"
#endif
#include "FtlSpor.h"
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
#include "Raid.h"
#endif
#if (LUT_TRACELOG_ENABLE == TRUE)
#include "TraceLogRecord.h"
#endif
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDump.h"
#endif
#include "SerialFlash.h"

//#define _CPU_FUNC_ CPU_FUNC_LUT_MAIN
//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN || _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)

static void               FtlSpor_GlobalVarAlloc(void);
static void               FtlSpor_GlobalVarInit(void);

void                      SsLog_DbgProcDmaL2PCmp(uint32_t startIdx , uint32_t cnt , uint32_t dg);
//void                      SsLog_DumpLogPbaDetail(FtlFragPba4B_t logPba , uint8_t ce);
void                      SsLog_DumpLog(uint32_t idx , FtlLog_t* pLog);
void                      SsLog_DumpTraceLog(uint32_t idx , FtlLog_t* pLog);
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

FtlSporInfo_t*      gSmLutSporInfo;
FtlLogInfo_t        gSporLogInfo;

FtlLogRebuildInfo_t gLogRbBuffer;
SporDebugMgr_t      gDbgSporMgr;
AUXFtl_t*           gSporAuxBufAddr;
uint32_t*           gSporDummyBufAddr;
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
uint8_t             gDebug;
FtlFragLink_t*      gFtlLink;
SlcBadBlock_t*      gSlcBadBlk;
#endif
uint32_t            gCpuIdx;
uint32_t            gSporRaidIssue;
uint32_t            gSporRaidTrigger;
FtlFragLink_t*      gSporTmpLinkAddr;
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
DRAM_CODE Error_t FtlSpor_OneTimeInit(void)
{
    FtlSpor_GlobalVarAlloc();
    FtlSpor_GlobalVarInit();
    return cEcNoError;
}

DRAM_CODE static void FtlSpor_GlobalVarAlloc(void)
{
     #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    gSporAuxBufAddr            = (AUXFtl_t *)          DDR_AllocBuffer("gSporAuxBufAddrLut"    , sizeof(AUXFtl_t) *  FTL_PLANE_NUM * FTL_PAGE_TYPE_NUM * FTL_FRAG_NUM    , 8);
    gSporDummyBufAddr          = (uint32_t *)          DDR_AllocBuffer("gSporDummyBufAddrLut"  , FTL_DUMMY_BUF_SIZE                  , 8); // must >= FLUSH_SIZE
    gSporTmpLinkAddr           = (FtlFragLink_t *)     DDR_AllocBuffer("gSporTmpLinkAddrLut"   , FTL_TMP_LINK_BUF_SIZE               , 8); // must >= FLUSH_SIZE
    #endif

    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    gSporAuxBufAddr            = (AUXFtl_t *)          DDR_AllocBuffer("gSporAuxBufAddrBuf"     , sizeof(AUXFtl_t) *  FTL_PLANE_NUM * FTL_PAGE_TYPE_NUM * FTL_FRAG_NUM    , 8);
    gSporDummyBufAddr          = (uint32_t *)          DDR_AllocBuffer("gSporDummyBufAddrBuf"   ,FTL_DUMMY_BUF_SIZE                   , 8); // must >= FLUSH_SIZE
    gSporTmpLinkAddr           = (FtlFragLink_t *)     DDR_AllocBuffer("gSporTmpLinkAddrBuf"    ,FTL_TMP_LINK_BUF_SIZE                , 8); // must >= FLUSH_SIZE && LINK_SIZE
    #endif
    #if (FTL_SPOR_DEBUG == TRUE)
    gDbgSporMgr.ddrRB          = (FtlFrag_t*)          DDR_AllocBuffer("ddrRB"             , sizeof(FtlFrag_t)                                                     , 8);
    gDbgSporMgr.ddrORI         = (FtlFrag_t*)          DDR_AllocBuffer("ddrORI"            , sizeof(FtlFrag_t)                                                     , 8);
    gDbgSporMgr.dgLink         = (FtlFragLink_t*)      DDR_AllocBuffer("gdgFtlLink"        , FTL_LINK_SIZE                                                         , 8);
    gDbgSporMgr.dgTable        = (uint32_t*)           DDR_AllocBuffer("gdgFtlTable"       , FTL_TABLE_SIZE                                                        , 8);
    #endif
    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    gCpuIdx = 1;
    #endif

    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    gCpuIdx = 0;
    #endif
}

DRAM_CODE static void FtlSpor_GlobalVarInit(void)
{
    uint8_t *ftlRbStartAddr;
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)

    if(FTL_TAA_BUFFER_SIZE < FTL_LOG_SIZE) Debug_Log( cLogFtl,cLogError, ("[SSLOG] rb logBuffer not enough %d < 64K!\n",FTL_TAA_BUFFER_SIZE));
    ftlRbStartAddr              = (uint8_t *)gFtlWritePba;
    gLogRbBuffer.logBuffer      = (FtlLog_t*)&ftlRbStartAddr[0];//64K

    ftlRbStartAddr              = (uint8_t *)gFtlReadPba;
    gLogRbBuffer.dtcmLogBuffer  = (FtlLog_t*)&ftlRbStartAddr[0];//16K
    gLogRbBuffer.pbaBuffer      = (FtlFragPba4B_t*)&ftlRbStartAddr[FTL_READ_SIZE];//32k = 4B(pba) * 32(taacnt) * 256(maxLogSize)

    uint32_t    maxLogCnt       =  (FTL_TAA_BUFFER_SIZE - FTL_READ_SIZE) / (FTL_TAA_MAX_XFER_COUNT * sizeof(FtlFragPba4B_t));
    Debug_Log( cLogFtl,cLogDebug, ("[SSLOG] bufferLogCnt %4d >= %4d\n",maxLogCnt, FTL_RB_BUFFER_CNT));

    if (maxLogCnt < FTL_RB_BUFFER_CNT)
    {
        #if (DEBUGDUMP_ENABLE == TRUE)
        DebugDump_Trigger(MAIN_STOP_SPOR_INIT_FAILED, 0, 0, __FILE__, __LINE__);
        #endif
    }
    #endif
    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    uint32_t bufferIdsBytes =
        WBUFFER_ENTRY_COUNT * sizeof(BuffEntry_t) +
        WBUFFER_AU_COUNT    * sizeof(uint32_t) +
        BUFFER_HASH_COUNT   * sizeof(uint16_t);
    //Debug_Log( cLogFtl,cLogError, ("[SSLOG] BUFF IDS SIZE :%d\n",bufferIdsBytes));

    #if (SUPPORT_FAST_WRITE_BUF)
    ftlRbStartAddr                  = (uint8_t*)gWFastBufferStartAddr;//smBuffEntry;
    #else
    ftlRbStartAddr                  = (uint8_t*)gGCBuffer;//smBuffEntry;
    #endif
    gLogRbBuffer.logBuffer          = (FtlLog_t*)          &ftlRbStartAddr[0];//64K
    ftlRbStartAddr                  = &ftlRbStartAddr[FTL_LOG_SIZE];
    gLogRbBuffer.dtcmLogBuffer      = (FtlLog_t*)          &ftlRbStartAddr[0];//16K
    gLogRbBuffer.pbaBuffer          = (FtlFragPba4B_t*)    &ftlRbStartAddr[FTL_READ_SIZE];//32K
    gSlcBadBlk                      = (SlcBadBlock_t*)      smDramC0SlcBadBlkAddr;

    //if (bufferIdsBytes < FTL_SPOR_IDS_SIZE) ASSERT(0); //TODO : Need to check
    #endif
    MEM_CLR(gLogRbBuffer.dtcmLogBuffer     ,            FTL_READ_SIZE);
    MEM_CLR(gLogRbBuffer.logBuffer         ,            FTL_LOG_SIZE);
    MEM_CLR(gLogRbBuffer.pbaBuffer         ,            sizeof(FtlFragPba4B_t) * FTL_RB_BUFFER_CNT * FTL_TAA_MAX_XFER_COUNT);
    MEM_CLR(gSporDummyBufAddr              , ALIGN_CEIL(FTL_DUMMY_BUF_SIZE                                                         , 8));
    MEM_CLR(gSporAuxBufAddr                , ALIGN_CEIL(sizeof(AUXFtl_t)       * FTL_PLANE_NUM * FTL_PAGE_TYPE_NUM * FTL_FRAG_NUM   , 8));
    #if (FTL_SPOR_DEBUG == TRUE)
    MEM_CLR(gDbgSporMgr.ddrRB              , ALIGN_CEIL(sizeof(FtlFrag_t)                                                           , 8));
    MEM_CLR(gDbgSporMgr.ddrORI             , ALIGN_CEIL(sizeof(FtlFrag_t)                                                           , 8));
    MEM_CLR(gDbgSporMgr.dgLink             , ALIGN_CEIL(FTL_LINK_SIZE                                                               , 8));
    MEM_CLR(gDbgSporMgr.dgTable            , ALIGN_CEIL(FTL_TABLE_SIZE                                                              , 8));
    #endif
    //MEM_CLR(gDbgSporMgr.logPageBuffer , ALIGN_CEIL(sizeof(FtlFrag_t) * 4 , 8));
    MEM_CLR(gSporTmpLinkAddr               , ALIGN_CEIL(FTL_TMP_LINK_BUF_SIZE                                                       , 8));
    gDbgSporMgr.dgFlushDone = gDbgSporMgr.dgFlushIssue = 0;
    gDbgSporMgr.dbgFormatSkipCnt = gDbgSporMgr.dbgFormatClearCnt = 0;
    gSporRaidIssue = 0;
    gSporRaidTrigger = 0;
}
DRAM_CODE static void FtlSpor_Done()
{
    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    MEM_CLR(smBuffEntry, sizeof(BuffEntry_t) * WBUFFER_ENTRY_COUNT);
    #endif
}
DRAM_CODE static void FtlSpor_RebuildReadLutSporInfo(void)
{
    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();
    uint32_t timer;
    do
    {
        timer = HalTimer_GetElapsedTimeMsec(lastTick);
        if (timer > 20000) //10000
        {
            Debug_Log(cLogFtl, cLogInfo, ("[SPOR] Addr Timeout!! Timer:%X  Info|%8X \n", timer, smLutDramSporInfo));
            break;
        }

        if ((smLutDramSporInfo != 0))
        {
            Debug_Log(cLogFtl, cLogDebug, ("[SPOR] Addr Get!! Timer:%X  Info|%8X \n", timer,smLutDramSporInfo));
            FTL_SPOR_TRACELOG3(21 , timer,smLutDramSporInfo);
            break;
        }
    }
    while (TRUE);
}
DRAM_CODE void FtlSpor_InitSporInfoAddr()
{
    FtlSpor_RebuildReadLutSporInfo();
    gSmLutSporInfo              = (FtlSporInfo_t*)smLutDramSporInfo;
    gFtlLink                    = gSmLutSporInfo->gFtlLink;
    Debug_Log(cLogFtl, cLogInfo, ("[SPOR] Read gSmLutSporInfo Addr Done %8X %8X\n",smLutDramSporInfo , gFtlLink));
    FTL_SPOR_TRACELOG3(20 , smLutDramSporInfo, (uint32_t)gFtlLink);
    if (gFtlLink == NULL || gSmLutSporInfo == NULL)
    {
        #if (DEBUGDUMP_ENABLE == TRUE)
        DebugDump_Trigger(MAIN_STOP_SPOR_INIT_FAILED, 0, 0, __FILE__, __LINE__);
        #endif
        //ASSERT(0);
    }
}
void FtlSpor_TraceLog(uint32_t logId , uint32_t p2 , uint32_t p3 , uint32_t p4,uint32_t p5,uint32_t p6)
{
    #if (LUT_TRACELOG_ENABLE == TRUE)
    TraceSsLog_t traceSsLog;
    traceSsLog.logId       = logId;
    traceSsLog.rebuildRU   = p2;
    traceSsLog.rebuildPool = p3;
    traceSsLog.paaIdx      = p4;
    traceSsLog.startSsIdx  = p5;//gLogRbBuffer.rbStartSsIdx;
    traceSsLog.startPaa    = p6;
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    TRACELOG_RECORD_INFO(cTrLutSslog, &traceSsLog, sizeof(TraceSsLog_t));
    #endif
    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    TRACELOG_RECORD_INFO(cTrBfSslog, &traceSsLog, sizeof(TraceSsLog_t));
    #endif
    #endif
}
DRAM_CODE void FtlSpor_ProcMediaReq(void)
{
    HalFwQueueMgr64B_t*  ipccSqMgr;
    uint8_t     waitPool;
    void*       pEntry;
    FioReq_t*   pReq;
    uint8_t     localQID;

    if (gFioReqInfo->reqWaitBmap)
    {
        for (waitPool = FIO_REQ_POOL_WAIT_BE0_IPC; waitPool < FIO_REQ_POOL_HALT; waitPool++)
        {
            if(gFioReqInfo->reqCnt[waitPool])
            {
                #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                localQID  = cLutB0_SqIoCmd + waitPool - FIO_REQ_POOL_WAIT_BE0_IPC;
                ipccSqMgr = gLutIpccSqMgr[localQID];
                #endif

                #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
                localQID  = cBufferB0_SqIoCmd + waitPool - FIO_REQ_POOL_WAIT_BE0_IPC;
                ipccSqMgr = gBufferIpccSqMgr[localQID];
                #endif
                if((pEntry = HalIpcc_RequestProducerQueueEntry(ipccSqMgr, sizeof(MsgReqSq_t))) != NULL)
                {
                    gMediaReqCnt[(waitPool - FIO_REQ_POOL_WAIT_BE0_IPC)]++;
                    MsgReqSq_t msgSq;
                    uint32_t   dataSize = sizeof(FioReqHeader_t) + sizeof(FioReqSq_t);
                    pReq = FIO_PopReqHead(waitPool);
                    MEM_COPY((void*)pEntry, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));
                    HalIpcc_UpdateProducerQueueWrPtr(ipccSqMgr, sizeof(MsgReqSq_t));
                }
                else
                {
                    break;
                }
            }
            else
            {
                BIT_CLR(gFioReqInfo->reqWaitBmap, BIT(waitPool));
            }
        }
    }
}

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
DRAM_CODE void FtlSpor_Buffer_ProcReqDoneXorOnly(FioReq_t* pReq)
{
    RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[(pReq->sq.raidGroup)];
    FioReq_t*  pErrReq = (FioReq_t*)pReq->pMsgHost;

    if(pErrReq != NULL)
    {
        if (pErrReq->sq.css == BUFF2BE_SLOG_R)
        {
            if (pRaidReq->raidErr == FALSE)
            {
                uint32_t die          = pErrReq->reqHdr.die;
                uint32_t raidBuf      = GET_RAID_READ_BUFF(pReq->sq.raidGroup);//((uint32_t)smRaidSlcBuff + ((pReq->sq.raidGroup) * NAND_PLANES * gNfInfo.sizeFullPage));
                FioReq_t* pParityReq  = (FioReq_t*)Raid_ParityOut(pReq, (uint32_t)raidBuf, BUFF2BE_RAIDDATAOUT, die, 0, true, FALSE);
                FIO_PushReq(FIO_REQ_POOL_SPOR_RAID_RECOVERY, pParityReq);
                Debug_Log(cLogSpor, cLogInfo, ("[RAID]send Dataout Addr | 0x%8X errorMsg css |%d error pu |%d\n" , raidBuf  , pErrReq->sq.css , die));
                FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_XOR_LOG(18) ,raidBuf, pReq->sq.raidGroup ,pErrReq->sq.css , die );

            }
            else
            {
                //D_PRINTF("[RAID]xor only error! \n");
                FTL_SPOR_TRACELOG2(SPOR_TRACE_ID_XOR_LOG(19) , pReq->sq.raidGroup);
            }
        }
    }
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT] DataIn CPL Group|%2d\n", pReq->sq.raidGroup));
}
DRAM_CODE void FtlSpor_Buffer_ProcReqDoneDataOut(FioReq_t* pReq)
{
    if (pReq->sq.readRaidGroup == (BYTE_MASK - 1))
    {
        pReq->sq.readRaidGroup = 0;
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
    else
    {
        FioReq_t*  pErrReq  = (FioReq_t*)pReq->pMsgHost;
        RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[pReq->sq.raidGroup];
        uint64_t   readbuf, raidbuf, oldBufAdr, newBufAdr;
        uint32_t   pbaXor   = pErrReq->sq.paaAddr, sru;
        uint32_t   offset, copySize, errorCss = pErrReq->sq.css, stream;
        // reset readRaidGroup
        pErrReq->sq.readRaidGroup  = BYTE_MASK;

        raidbuf  = (pReq->sq.bufAddr << SSD_ADDR_SHIFT);
        readbuf  = (pErrReq->sq.bufAddr << SSD_ADDR_SHIFT);
        offset   = (sizeof(Aux_t));
        copySize = (gNfInfo.sizeFrag);


        for (uint8_t idx = 0; idx < pErrReq->sq.paaCnt; idx++)
        {
            oldBufAdr = (raidbuf + (idx * (copySize + sizeof(Aux_t))) + offset);
            newBufAdr = (readbuf + (idx * copySize));

            Debug_Log(cLogMediaBuffer, cLogInfo,("[DATAOUT] old %4X.%8X new |%4X.%8X css |%d\n" , FTL_DUMP64(oldBufAdr) , FTL_DUMP64(newBufAdr) , pErrReq->sq.css));
            
            #if (FTL_SPOR_READ_RAID_TEST == TRUE)
            if(newBufAdr < 0xFFFFFFFF && oldBufAdr < 0xFFFFFFFF)
            {
                uint32_t* newData = (uint32_t*)newBufAdr;
                uint32_t* oldData = (uint32_t*)oldBufAdr;
                if(newData[0] != oldData[0] || newData[1] != oldData[1])
                {
                    Debug_Log(cLogMediaBuffer, cLogDebug,("[DATAOUT][SPOR] new %d 0x%8X 0x%8X\n", idx , newData[0] , newData[1]));
                    Debug_Log(cLogMediaBuffer, cLogDebug,("[DATAOUT][SPOR] new %d 0x%8X 0x%8X\n", idx , newData[2] , newData[3]));
                    Debug_Log(cLogMediaBuffer, cLogDebug,("[DATAOUT][SPOR] new %d 0x%8X 0x%8X\n", idx , newData[4] , newData[5]));\

                    Debug_Log(cLogMediaBuffer, cLogDebug,("[DATAOUT][SPOR] old %d 0x%8X 0x%8X\n", idx , oldData[0] , oldData[1]));
                    Debug_Log(cLogMediaBuffer, cLogDebug,("[DATAOUT][SPOR] old %d 0x%8X 0x%8X\n", idx , oldData[2] , oldData[3]));
                    Debug_Log(cLogMediaBuffer, cLogDebug,("[DATAOUT][SPOR] old %d 0x%8X 0x%8X\n", idx , oldData[4] , oldData[5]));
                    ASSERT(0);
                }
            }
            #endif
            FTL_CopyBuffer(newBufAdr, oldBufAdr, copySize);
        }
        Raid_PushReq(RAID_REQ_POOL_FREE, pRaidReq);
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
}
DRAM_CODE void FtlSpor_Buffer_ProcReqDoneXor(FioReq_t* pReq)
{
    RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[pReq->sq.raidGroup];
    FioReq_t*  pParityReq;
    uint32_t   die, raidBuf;
    FioReq_t   localReq;
    uint16_t   reqDoneCnt;
    bool       isSpor = FALSE;

    //MEM_COPY(&localReq, pReq,sizeof(FioReq_t));
    FioReq_t* pErrReq = pReq->pMsgHost;
    uint32_t errorCss = pErrReq->sq.css;

    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);

    uint32_t dieStart   = MINISRU_GET_FIRST_DIE(pErrReq->reqHdr.die);
    reqDoneCnt          = FtlSpor_FindLastSsFlushPuCnt(pErrReq , FALSE);
    if(reqDoneCnt == MINISRU_PER_DIE) reqDoneCnt -= 1;//minus 1 for err pu
    
    //reqDoneCnt          = gRaidRecoverDieIssueMax[pReq->sq.raidGroup] - dieStart -1 ;//minus 1 for err pu
    
    Debug_Log(cLogMediaBuffer, cLogInfo,("[FTL][SPOR] BUFF reqDoneCnt|%d %d start die|%d crtPU|%d rid|%d errRid |%d\n"
    , pRaidReq->reqDoneCnt,reqDoneCnt, dieStart , pRaidReq->procDie , pReq->reqHdr.rid ,pErrReq->reqHdr.rid ));
    FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_XOR_LOG(26) , pRaidReq->reqDoneCnt, reqDoneCnt, dieStart,pRaidReq->procDie,pReq->reqHdr.rid);
    isSpor = TRUE;
    
    if (++pRaidReq->reqDoneCnt == reqDoneCnt)
    {
        die         = pErrReq->reqHdr.die;
        raidBuf     = GET_RAID_READ_BUFF(pReq->sq.raidGroup);//((uint32_t)smRaidSlcBuff + ((pReq->sq.raidGroup) * NAND_PLANES * gNfInfo.sizeFullPage));
        pParityReq  = (FioReq_t*)Raid_ParityOut(pReq, (uint32_t)raidBuf, BUFF2BE_RAIDDATAOUT, die, 0, isSpor, TRUE);

        pParityReq->reqHdr.auFmt = pReq->reqHdr.auFmt;
        pParityReq->stream = pReq->stream;
        Debug_Log(cLogSpor, cLogInfo, ("Push SPOR RAID Recovery PO Die|%x.%d ST|%d\n", die, pReq->sq.raidGroup, pParityReq->stream));
        FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_XOR_LOG(33) , die, pReq->sq.raidGroup);//, dieStart,pRaidReq->procDie,pReq->reqHdr.rid);
        FIO_PushReq(FIO_REQ_POOL_SPOR_RAID_RECOVERY, pParityReq);
        
    }
}
#endif
DRAM_CODE void FtlSpor_ProcRaidDone(MsgReqCq_t* pMsg , FioReq_t*   pReq)
{
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    gLutReqDoneFT[pReq->sq.css](pReq);
    #endif
    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    if(pReq->sq.css == BUFF2BE_RAIDXOR)
    {
        FioReq_t*  pErrReq = (FioReq_t*)pReq->pMsgHost;
        Debug_Log(cLogSpor, cLogInfo, ("[FTL][SPOR][RAID] XOR done errorMsg css |%d rid |%d\n" , pErrReq->sq.css , pErrReq->reqHdr.rid));
        FtlSpor_Buffer_ProcReqDoneXor(pReq);
    }
    else if(pReq->sq.css == BUFF2BE_RAIDXOR_ONLY)
    {
        FtlSpor_Buffer_ProcReqDoneXorOnly(pReq);
    }
    else if(pReq->sq.css == BUFF2BE_RAIDDATAOUT)
    {
        FioReq_t*  pErrReq = (FioReq_t*)pReq->pMsgHost;
        Debug_Log(cLogSpor, cLogInfo, ("[FTL][SPOR][RAID] DataOut done errorMsg css |%d rid |%d\n" , pErrReq->sq.css , pErrReq->reqHdr.rid));
        FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_XOR_LOG(100) , pErrReq->sq.css  , pErrReq->reqHdr.rid);
        FtlSpor_Buffer_ProcReqDoneDataOut(pReq);
        gLogRbBuffer.rbReadDoneCnt++;
        FIO_PushReq(FIO_REQ_POOL_FREE, pErrReq);
    }
    #endif
    gSporRaidIssue--;
    Debug_Log(cLogSpor, cLogInfo, ("[RAID][DONE] SPOR raid  media done rid|%d css |%d issueCnt|%d SPOR T.D.I %d %d %d\n" 
    , pReq->sq.css ,pMsg->reqHdr.rid, gSporRaidIssue, gLogRbBuffer.rbSlcReadReqCnt, gLogRbBuffer.rbReadDoneCnt , gLogRbBuffer.rbReadIssueCnt));
    Debug_Log(cLogSpor, cLogDebug, ("[RAID][DONE] =================\n"));
    FTL_SPOR_TRACELOG6(55 , pReq->sq.css , pMsg->reqHdr.rid , gSporRaidIssue ,gLogRbBuffer.rbSlcReadReqCnt , gLogRbBuffer.rbReadDoneCnt );
}
DRAM_CODE void FtlSpor_ProcMediaDone(void)
{
    HalFwQueueMgr64B_t*  ipccCqMgr;
    MsgReqCq_t* pMsg;
    FioReq_t*   pReq;
    uint8_t     localQID;

    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        while (gMediaReqCnt[idx])
        {
            #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
            localQID  = cB02Lut_CqReqDone + idx;
            ipccCqMgr = gLutIpccCqMgr[localQID];
            #endif

            #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            localQID = cB0Buffer_CqReqDone + idx;
            ipccCqMgr = gBufferIpccCqMgr[localQID];
            #endif

            pMsg = (MsgReqCq_t*)HalIpcc_PopConsumerQueueEntry(ipccCqMgr, sizeof(MsgReqCq_t));
            if (pMsg != NULL)
            {
                pReq = &gFioReqBuf[pMsg->reqHdr.rid];
                #if (FTL_SPOR_READ_RAID_TEST == TRUE)
                #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                uint32_t testPara = RANDOM(5000);
                if ((pReq->sq.css == BE_REQ_SSLOG_READ) && testPara < 5)
                {
                    
                    gSporRaidTrigger++;
                    uint32_t cnt = FtlSpor_FindLastSsFlushPuCnt(pReq , FALSE);
                    if(cnt == MINISRU_PER_DIE) pMsg->reqHdr.status = 1;
                    Debug_Log(cLogFtl, cLogDebug, ("[SPOR] LUT RAID Trigger CSS|%X rid |%d\n", pReq->sq.css , pMsg->reqHdr.rid));
                }
                if(pReq->sq.css == BE_REQ_SSLOG_READ)
                {
                    uint32_t cnt = FtlSpor_FindLastSsFlushPuCnt(pReq , FALSE);
                    //D_PRINTF("[SSLOG] pReq rid |%d done Cnt |%d ss|%d raidCeqCnt |%d\n" , pMsg->reqHdr.rid ,gLogRbBuffer.rbReadDoneCnt , gLogRbBuffer.ssReadReqCnt ,cnt);
                    if(cnt != MINISRU_PER_DIE) pMsg->reqHdr.status = 1;
                }
                #endif
                #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
                uint32_t testPara = RANDOM(5000);
                if ((pReq->sq.css == BUFF2BE_SLOG_R) && (testPara < 5))
                {
                    gSporRaidTrigger = 1;
                    Debug_Log(cLogFtl, cLogDebug, ("[SPOR] BUFF RAID Trigger CSS|%X\n", pReq->sq.css));
                    uint32_t cnt = FtlSpor_FindLastSsFlushPuCnt(pReq , FALSE);
                    if(cnt == MINISRU_PER_DIE) pMsg->reqHdr.status = 1;
                    
                }
                
                if(pReq->sq.css == BUFF2BE_SLOG_R)
                {
                    uint32_t cnt = FtlSpor_FindLastSsFlushPuCnt(pReq , FALSE);
                    //D_PRINTF("[SSLOG] pReq rid |%d done Cnt |%d ss|%d raidCeqCnt |%d\n" , pMsg->reqHdr.rid ,gLogRbBuffer.rbReadDoneCnt , gLogRbBuffer.ssReadReqCnt ,cnt);
                    if(cnt != MINISRU_PER_DIE) pMsg->reqHdr.status = 1;
                }
                #endif
                // {
                //     uint32_t testPara = RANDOM(5000);
                //     if ( (testPara < 3)) pMsg->reqHdr.status = 1;
                //     //D_PRINTF("[SSLOG] pReq rid |%d done Cnt |%d ss|%d raidCeqCnt |%d\n" , pMsg->reqHdr.rid ,gLogRbBuffer.rbReadDoneCnt , gLogRbBuffer.ssReadReqCnt ,cnt);
                // }
                #endif
                if (pMsg->reqHdr.status)
                {
                    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
                    if(pReq->sq.css == BUFF2BE_SLOG_R)
                    #endif
                    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                    if(pReq->sq.css == BE_REQ_SSLOG_READ)
                    #endif
                    {
                        Paa_t fioPaa;
                        Raid_ProcRecovery(pReq);
                        fioPaa.all     = pReq->sq.paaAddr;

                        Debug_Log(cLogFtl, cLogInfo, ("[SPOR] Read Error PAA| SRU 0x%4X page 0x%4X ch.ce.lu 0x%d.%d.%d \n",
                        fioPaa.b.block, fioPaa.b.page , fioPaa.b.ch , fioPaa.b.ce , fioPaa.b.lun));

                        FTL_SPOR_TRACELOG6(52 , fioPaa.b.block, fioPaa.b.page , fioPaa.b.ch , fioPaa.b.ce , fioPaa.b.lun);
                    }
                    else
                    {
                        #if (DEBUGDUMP_ENABLE == TRUE)
                        DebugDump_Trigger(MAIN_STOP_SPOR_INIT_FAILED, 0, 0, __FILE__, __LINE__);
                        #endif
                        FtlSpor_ProcRaidDone(pMsg , pReq);
                    }
                    Debug_Log(cLogFtl, cLogInfo, ("[SPOR] Read Error Sts|%X ID|%3d Cnt|%d  pool|%d pu |0x%X Css | %d issue|%d\n",
                        pMsg->reqHdr.status, pMsg->reqHdr.rid, gFioReqInfo->reqCnt[FIO_REQ_POOL_SLC_RAID_RECOVERY],pReq->miniState,pReq->reqHdr.die , pReq->sq.css , gSporRaidIssue));

                    FTL_SPOR_TRACELOG6(50 , pMsg->reqHdr.status, pMsg->reqHdr.rid, gFioReqInfo->reqCnt[FIO_REQ_POOL_SLC_RAID_RECOVERY],pReq->miniState,pReq->reqHdr.die);
                    FTL_SPOR_TRACELOG4(51 , pReq->sq.css, pMsg->reqHdr.rid , gSporRaidIssue);
                }
                else
                {
                    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                    if ((pReq->sq.css == BE_REQ_SSLOG_READ) || (pReq->sq.css == BE_REQ_SPOR))
                    #endif
                    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
                    if ((pReq->sq.css == BUFF2BE_SLOG_R) || (pReq->sq.css == BE_REQ_SPOR))
                    #endif
                    {
                        gLogRbBuffer.rbReadDoneCnt++;
                        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
                    }
                    else
                    {
                        FtlSpor_ProcRaidDone(pMsg , pReq);
                    }
                }
                HalIpcc_UpdateConsumerQueueRdPtr(ipccCqMgr, sizeof(MsgReqCq_t));
                gMediaReqCnt[idx]--;
            }
            else
            {
                break;
            }
        }
    }
}
//---------------------------------------------------------
// Function type 5. Common functions
//---------------------------------------------------------
DRAM_CODE void FtlSpor_SetRebuildInfoFromLogInfo()//uint32_t grpIdx)
{
    FtlLogInfo_t* pSsLogInfo = &gSporLogInfo;
    gLogRbBuffer.ssReadReqCnt  =  pSsLogInfo->totalSsLogFlushCnt;//pLogInfo->totalSsLogFlushCnt;

    if (gLogRbBuffer.ssReadReqCnt == FTL_MAX_SS_COUNT)
    {
        gLogRbBuffer.rbL2pIdx        = (pSsLogInfo->l2pIdx == 0)? FTL_MAX_L2P_COUNT - 1 : pSsLogInfo->l2pIdx - 1;
        gLogRbBuffer.rbStartSsIdx    = pSsLogInfo->ssIdx;
    }
    else//if SsLog flush Size  < 1 round
    {
        gLogRbBuffer.rbL2pIdx         = 0;
        gLogRbBuffer.rbStartSsIdx     = 0;
    }
    Debug_Log(cLogFtl, cLogDebug, ("[SPOR] ==================================================\n"));
    Debug_Log(cLogFtl, cLogDebug, ("[SPOR] Start grp| %d\n",gLogRbBuffer.rbGroupIdx));

    Debug_Log(cLogFtl, cLogInfo, ("[SPOR] Get SporStart from logInfo l2p|%d ss|%d cnt|%d\n",
        gLogRbBuffer.rbL2pIdx , gLogRbBuffer.rbStartSsIdx, gLogRbBuffer.ssReadReqCnt));
    FTL_SPOR_TRACELOG3(1 , gLogRbBuffer.ssReadReqCnt , gLogRbBuffer.rbStartSsIdx);

}
//-----------------------------------------------------------------------------
/**
    LUT FIO Fill Job
**/
//-----------------------------------------------------------------------------

void SsLog_FioJobFill(FioReq_t* pReq, Paa_t paa, uint64_t addr, uint8_t update, uint32_t auxAddr, uint8_t css, uint8_t flushType)
{
    uint16_t paaIdx, startPlane, planeCount, sRu, die;

    pReq->pMsgHost            = NULL;
    pReq->reqHdr.op           = (update)? cReqMediaWriteSlc : cReqMediaReadSlc;

    // pReq->sq.ssdList      = NULL;
    pReq->sq.css              = css;

    pReq->sq.flag             = FIO_F_NO_MKERR;
    // pReq->sq.paaCnt               = (gNfInfo.numFrag * mutiplane); // FIXME need to consider bad plane

    pReq->reqHdr.readFlowCtrl = cXferFwll;
    pReq->reqHdr.auFmt        = cMediaAuFmtE2e512BAux;

    die                       = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
    pReq->reqHdr.die          = MINIRU_TO_DIE(paa.b.block, die);
    // pReq->lutSq.bufAddr   = (addr >> SSD_ADDR_SHIFT);
    pReq->sq.bufAddr          = (addr >> SSD_ADDR_SHIFT);
    pReq->reqHdr.cpuId        = _CPU_FUNC_;
    pReq->sq.auxAddr          = auxAddr;
    pReq->miniState           = flushType;

    #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    if (update)
    {
        RaidReq_t*      pRaidReq = NULL;
        uint16_t        sRuIdx   = paa.b.block;
        uint16_t        wlIdx    = paa.b.page;

        if ((gRaidReqInfo->tail[flushType]->sRuIdx == sRuIdx) && (gRaidReqInfo->tail[flushType]->wlIdx == wlIdx))
        {
            pReq->sq.raidGroup = gRaidReqInfo->tail[flushType]->raidGroup;
        }
        else
        {
            pReq->sq.raidGroup = Raid_FindRaidGroup(flushType, sRuIdx, wlIdx);
        }
        if(RAID_REQ_NUM_TLC > pReq->sq.raidGroup)
        {
            FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_ASSERT_LOG(10) , pReq->sq.raidGroup , sRuIdx, wlIdx, flushType) ;
            D_PRINTF("[RAID][SLC]raidGrp|%d sRuIdx|%d wl|%d flushType|%d\n", pReq->sq.raidGroup , sRuIdx, wlIdx, flushType);
            ASSERT(0);
        }
        pReq->sq.raidCmd    = RAID_CMD_XOR;
    }
    #endif
    paaIdx     = 0;
    startPlane = paa.b.plane;
    planeCount = (update)? (gNfInfo.numPlane) : (startPlane + 1);
    sRu        = MINIRU_TO_SRU(paa.b.block);
    paa.b.lun  = DIE_TO_LN(pReq->reqHdr.die);
    paa.b.ce   = DIE_TO_CE(pReq->reqHdr.die);
    paa.b.ch   = DIE_TO_CH(pReq->reqHdr.die);
    for (uint8_t pl = startPlane; pl < planeCount; pl++)
    {
        paa.b.block = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(pReq->reqHdr.die, sRu, pl)];
        paa.b.plane = pl;
        gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid) + paaIdx] = paa;
        paaIdx++;
        // Debug_Log(cLogFtl, cLogInfo, ("[FTL ] F SRU|%2d DIE|%3d CH.CE.LUN|%2d.%1d.%1d Wl|%3d Pl|%1d -> B|%4X\n",
        //     sRu, pReq->reqHdr.die, paa.b.ch, paa.b.ce, paa.b.lun, paa.b.page, pl, paa.b.block));
    }
    pReq->sRu       = sRu;
    pReq->sq.paaCnt = paaIdx * gNfInfo.numFrag;

    if (update)
    {
        pReq->sq.paaAddr = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)];
    }
    else
    {
        pReq->sq.paaAddr = paa.all;
    }
}
//-----------------------------------------------------------------------------
/**
    FTL Proc SLC NAND Write/Read

    @param[in]  paa           : flush paa addr
    @param[in]  addr          : FTL dram addr
    @param[in]  flushType     : FTL flushType in miniSru pool
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SsLog_ReadNandJob(Paa_t paa, uint64_t addr, uint8_t flushType, uint8_t css)//, uint8_t numPlane, uint8_t update)
{
    FioReq_t* pReq;
    uint32_t waitPool;

    pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);

    SsLog_FioJobFill(pReq, paa, addr, false, ((uint32_t)gSporAuxBufAddr), css ,flushType);
    pReq->sq.flushIdx = 0;
    waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
    FIO_PushReq(waitPool, pReq);
}

void FTL_UpdatePbaBmp(uint32_t fragId, uint32_t offset, uint32_t cnt, uint32_t msbPba)
{
    uint32_t msbIdx, msbBmp, updBmp;
    uint8_t  msbCnt;

    while(cnt)
    {
        msbIdx  = offset & 31;
        msbCnt  = MIN(FTL_FLUSH_PAGE - msbIdx, cnt);
        msbBmp  = gFtlMsbBmp[FTL_GET_BMP_IDX(fragId, offset)];
        updBmp  = BITS((msbIdx + msbCnt - 1), msbIdx);
        msbBmp &= (~updBmp);

        if(msbPba) msbBmp |= updBmp;

        gFtlMsbBmp[FTL_GET_BMP_IDX(fragId, offset)] = msbBmp;
        cnt    -= msbCnt;
        offset += msbCnt;
    }
}
void FTL_UpdateMsb(uint32_t fragId, uint32_t fragEntry, uint32_t msbValue)
{
    uint32_t index = FTL_GET_BMP_IDX(fragId , fragEntry);
    uint32_t value = gFtlMsbBmp[index];
    uint32_t valueBit = value & BIT(fragEntry & 31);
    uint32_t update = FALSE;

    if ((valueBit == 0) && msbValue)
    {
        value |= BIT(fragEntry & 31);
        update = TRUE;
    }
    else if((valueBit) && (msbValue == 0))
    {
        value &= ~BIT(fragEntry & 31);
        update = TRUE;
    }

    if (update) gFtlMsbBmp[index] = value;
}

/**
    SsLog_LogRebuildUpdatePba
    @param[in]  pLogAlloc      : ftl log information
**/
//-----------------------------------------------------------------------------
void SsLog_LogRebuildUpdatePba(FtlLogAlloc_t* pLogAlloc)
{
    FtlMsbBmpInfo_t ceBmpInfo;
    FtlLog_t*     pLog             = pLogAlloc->pLog;
    FtlFragPba4B_t* pPbaAddr       = pLogAlloc->pPbaAddr;
    FtlFragPba4B_t pba;
    uint32_t        nextOffset,logIdx,ce,offset;
    uint32_t        cnt   = pLogAlloc->seqCnt;
    uint8_t        vpCnt , vpTbl ,plIdx, die;

    if((cnt > FTL_TAA_MAX_XFER_COUNT && pLogAlloc->method == FTL_RB_METHOD_TAA) || cnt < 1)
    { 
        Debug_Log( cLogFtl,cLogError, ("Error! cnt %d out of range! \n",cnt)); 
        #if (DEBUGDUMP_ENABLE == TRUE)
        DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);
        #endif
        return;
    }

    if(pLogAlloc->queueType == FTL_LOG_TYPE_UPDATE)
    {
        // if(gDebug) SsLog_DumpLogPbaDetail(pLog->logLsbPba,pLog->hsbPage);

        offset       = pLogAlloc->stOffset;
        pba          = pLog->logLsbPba;

        #if (VPINFO_ENABLE == TRUE)
        if(pba.all32 <= FTL_UNC_MIN)
        {
            die          = (gFtlMsbEnable)? LEH_TO_DIE(pba.msb.lun, pba.msb.ce, pba.msb.ch) : LEH_TO_DIE(pba.b.lun, pba.b.ce, pba.b.ch);
            vpTbl        = PU_RU_NODE_V_PLBMP(die,pba.b.block);
            vpCnt        = PU_RU_NODE_V_PLCNT(die,pba.b.block);

            if(PU_RU_NODE_V_PLBMP(die,pba.b.block) == 0 || PU_RU_NODE_V_PLCNT(die,pba.b.block) == 0)
            {
                //drumi 2 2 0 0 0 retry
                D_PRINTF("[FTL] pu 0x%4X ru 0x%4X %d %d \n" , die , pba.b.block, PU_RU_NODE_V_PLBMP(die,pba.b.block) , PU_RU_NODE_V_PLCNT(die,pba.b.block));
                SsLog_DumpTraceLog(pLogAlloc->logIdx ,pLogAlloc->pLog);
                #if (DEBUGDUMP_ENABLE == TRUE)
                DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);
                #endif
                //ASSERT(0);
                return;
            }
            FTL_GetPlaneIdxByPba(pba,&plIdx,vpCnt,vpTbl,die);
        }
        #endif
        if (pba.all32 > FTL_UNC_MIN)
        {
            D_PRINTF("[FTL] ACR special Case\n");
            SsLog_DumpLog(pLogAlloc->logIdx ,pLogAlloc->pLog);
        }
        if(gFtlMsbEnable)
        {
            if (cnt == 1) FTL_UpdateMsb(pLog->fragId, pLogAlloc->stOffset, pLog->hsbPage); //for random Write
            else          FTL_UpdatePbaBmp(pLog->fragId, pLogAlloc->stOffset, pLogAlloc->seqCnt, pLog->hsbPage);// for seqWrite
        }
        for(uint32_t i = 0 ; i < cnt ;i++)
        {
            pPbaAddr[i].all32 = pba.all32;

            #if (VPINFO_ENABLE == TRUE)
            FTL_FragPba4BToGetNextPba(&plIdx ,vpCnt ,vpTbl, &pba , 0);
            #else
            FTL_FragPba4BToGetNextPba(&pba, 0);
            #endif
            offset++;
        }
    }
    else
    {
        uint32_t val;
        //if (gDebug) D_PRINTF("[SPOR] Trim PBA cnt|%d\n", cnt);

        val = (pLogAlloc->queueType == FTL_LOG_TYPE_TRIM)? FTL_UNMAP : FTL_UNC;
        for ( uint32_t i = 0 ; i < cnt ;i++)
        {
            pPbaAddr[i].all32 = val;
        }
    }
}
uint8_t FtlSpor_FtlLogDataRecheck(uint32_t idx, FtlLog_t* pLog)
{
    uint8_t checkPass = TRUE;
    if (pLog->all32 == 0xFFFFFFFF && pLog->all == 0xFF)
    {
        return checkPass;
    }
    if(pLog->pbaCnt != 0) // UPDATE LOG
    {
        #if (VPINFO_ENABLE == TRUE)
        FtlFragPba4B_t pba          = pLog->logLsbPba;
        if(pba.all32 <= FTL_UNC_MIN)
        {
            uint8_t        vpCnt , vpTbl ,plIdx, die;
            die          = (gFtlMsbEnable)? LEH_TO_DIE(pba.msb.lun, pba.msb.ce, pba.msb.ch) : LEH_TO_DIE(pba.b.lun, pba.b.ce, pba.b.ch);
            vpTbl        = PU_RU_NODE_V_PLBMP(die,pba.b.block);
            vpCnt        = PU_RU_NODE_V_PLCNT(die,pba.b.block);

            if(PU_RU_NODE_V_PLBMP(die,pba.b.block) == 0 || PU_RU_NODE_V_PLCNT(die,pba.b.block) == 0)
            {
                //drumi 2 2 0 0 0 retry
                D_PRINTF("[FTL] pu 0x%4X ru 0x%4X %d %d \n" , die , pba.b.block, PU_RU_NODE_V_PLBMP(die,pba.b.block) , PU_RU_NODE_V_PLCNT(die,pba.b.block));
                checkPass = FALSE;
            }
        }
        #endif
        if (pLog->fragId >= SPOR_FRAG_COUNT || pLog->offset >= FTL_ENTRY_COUNT || pLog->pbaCnt > FTL_TAA_MAX_XFER_COUNT)
        {
            checkPass = FALSE;
        }
        if(gFtlMsbEnable)
        {
            if(pLog->logLsbPba.msb.block >= FTL_BLOCK_NUM)
            {
                checkPass = FALSE;
            }
        }
        else
        {
            if(pLog->logLsbPba.b.block >= FTL_BLOCK_NUM || pLog->logLsbPba.b.block < 5)
            {
                checkPass = FALSE;
            }
        }
    }
    else
    {
        if(pLog->queueType == FTL_LOG_TYPE_LINK || pLog->queueType == FTL_LOG_TYPE_TABLE_UNC) 
        {
            if(pLog->all32 == 0 )//fragId = 0 offset = 0 rootEntry = 0 nsid = 0
            {
                SsLog_DumpTraceLog(idx ,pLog);
            }
            if (pLog->fragId >= SPOR_FRAG_COUNT    || pLog->offset >= FTL_ENTRY_COUNT ||
                pLog->link.tableId >= FTL_TABLE_ID_MAX  || pLog->link.tableEntry >= FTL_FRAG_COUNT * 4)
            {
                checkPass = FALSE;
            }
        }
        else if(pLog->queueType == FTL_LOG_TYPE_TRIM || pLog->queueType == FTL_LOG_TYPE_UNC)
        {
            if (pLog->fragId >= SPOR_FRAG_COUNT || pLog->offset >= FTL_ENTRY_COUNT || pLog->all32 == 0)
            {
                checkPass = FALSE;
            }
        }
    }
    if(checkPass == FALSE)
    {
        SsLog_DumpTraceLog(idx ,pLog);
        D_PRINTF("[SPOR]RC Error F %d O %d\n", pLog->fragId, pLog->offset);
    }
    return checkPass;
}
void FtlSpor_ProcMemSet( uint64_t addr, uint64_t  size, uint32_t pattern)
{
    // uint64_t maxLen = 1023*MBYTE;
    uint64_t maxLen = 256 * KBYTE;

    while(size)
    {
        uint64_t len = MIN(size,maxLen);
        //D_PRINTF("[FTL]%2X.%8X %2X.%8X\n" ,FTL_DUMP64(addr) , FTL_DUMP64(size));
        if (XOR_CQ_FREE_FASTPEEK() && HalXor_GetAvailableQueueEntry(pXorQueueMgr))
        {

            #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
            Error_t error = HalXor_ProcReq(cXorPatternFillCmd, 0, 0, addr, len, 1, pattern, 0, 0, 0, cXorLinearAddressMode, 0, Lut_ProcXorCb);
            #endif
            #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            Error_t error = HalXor_ProcReq(cXorPatternFillCmd, 0, 0, addr, len, 1, pattern, 0, 0, 0, cXorLinearAddressMode, 0, Buffer_ProcXorCb);
            #endif
            if (error == cEcNoError)
            {
                addr += len;
                size-=len;
            }
        }

        HalXor_UpdateJobStatus(pXorQueueMgr);
    }
}
DRAM_CODE void SsLog_LogRebuildDmaIssue(FtlLogAlloc_t*  pLogAlloc)
{
    uint64_t  targetAddr , bufferAddr;

    //targetAddr  = FTL_PBA_ADDR(pLogAlloc->pLog->fragId , pLogAlloc->pLog->offset);
    //Debug_Log( cLogFtl,cLogError, ("[FTL ][RB ][DMA] logIdx | %d fragId |%4X Cnt | %3d\n",pLogAlloc->logIdx , pLogAlloc->pLog->fragId,  pLogAlloc->seqCnt));

    //D_PRINTF("[FTL][table] mask free  fragId | 0x%4X \n" , pLogAlloc->pLog->fragId);

    if(pLogAlloc->pLog->trimInfo.fm.type == SSLOG_TRIM_FORMAT)
    {
        uint32_t cFtl_Frag_Cnt = pLogAlloc->pLog->fragId + SPOR_GROUP_L2P_COUNT;
        if (SYSINFO->d.FtlData.d.formatClearAllCnt > pLogAlloc->pLog->trimInfo.fm.formatClearAllCnt + 5)
        {
            gDbgSporMgr.dbgFormatSkipCnt++;
            Debug_Log( cLogFtl,cLogDebug, ("[LOG] skip fragId %8X %d %d cnt %d endF %8X\n"
            , pLogAlloc->pLog->fragId , SYSINFO->d.FtlData.d.formatClearAllCnt ,pLogAlloc->pLog->trimInfo.fm.formatClearAllCnt
            , pLogAlloc->seqCnt , cFtl_Frag_Cnt));
            FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_FMT_LOG(12) , SYSINFO->d.FtlData.d.formatClearAllCnt, gDbgSporMgr.dbgFormatSkipCnt);
            return;
        }
        else
        {
            gDbgSporMgr.dbgFormatClearCnt++;
            FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_FMT_LOG(5) , SYSINFO->d.FtlData.d.formatClearAllCnt, gDbgSporMgr.dbgFormatClearCnt);
            Debug_Log( cLogFtl,cLogDebug, ("[LOG] Clear fragId %8X %d %d cnt %d endF %8X\n", pLogAlloc->pLog->fragId , SYSINFO->d.FtlData.d.formatClearAllCnt ,pLogAlloc->pLog->trimInfo.fm.formatClearAllCnt
            , pLogAlloc->seqCnt , cFtl_Frag_Cnt));
        }


        for (uint32_t index = pLogAlloc->pLog->fragId ; index < cFtl_Frag_Cnt; index++)
        {
            gFtlLink[index].tableId    = FTL_TABLE_ID_FREE;
            gFtlLink[index].tableEntry = 0;
        }
    }

    uint64_t taaAddr = FTL_PBA_ADDR(pLogAlloc->pLog->fragId, 0);

    //D_PRINTF("[FTL]%d %2X.%8X %2X.%8X\n" ,pLogAlloc->pLog->fragId,FTL_DUMP64(taaAddr) , FTL_DUMP64(gFtlFragStartAddr));
    uint64_t size    = (uint64_t)sizeof(FtlFragPba4B_t) * (uint64_t)pLogAlloc->seqCnt;
    FtlSpor_ProcMemSet(taaAddr, size , FTL_UNMAP);
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth) HalXor_UpdateJobStatus(pXorQueueMgr);

}
void SsLog_LogRebuildTaaIssue(TaaSqEntry_t*  pTaaSq , FtlLogAlloc_t* pLogAlloc)
{
    if(pLogAlloc->queueType == FTL_LOG_TYPE_LINK)
    {
        //ASSERT(0);
        #if (DEBUGDUMP_ENABLE == TRUE)
        DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);
        #endif
    }
    else
    {
        uint64_t taaAddr , srcAddr;
        uint32_t bufferIdx;
        if(pLogAlloc->seqCnt > FTL_TAA_MAX_XFER_COUNT || pLogAlloc->seqCnt < 1)
        {
            Debug_Log( cLogFtl,cLogDebug, ("[FTL ][TAA] seqCnt | %d\n" , pLogAlloc->seqCnt));
            #if (DEBUGDUMP_ENABLE == TRUE) 
            DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);
            #endif
        }

        bufferIdx            = (pLogAlloc->logIdx & (FTL_RB_BUFFER_CNT - 1)) * FTL_TAA_MAX_XFER_COUNT;

        pLogAlloc-> pPbaAddr = &gLogRbBuffer.pbaBuffer[bufferIdx];
        taaAddr              = TAA_ADDR_CONVERT(FTL_PBA_ADDR(pLogAlloc->pLog->fragId , pLogAlloc->pLog->offset ));
        srcAddr              = TAA_ADDR_CONVERT(HalCpu_GetAxiAddr((uint64_t)pLogAlloc-> pPbaAddr));
        SsLog_LogRebuildUpdatePba(pLogAlloc);//Update Pba Buffer
        pTaaSq->field.FUNCTION  = cTaaListWrite;
        pTaaSq->field.LIST_LEN  = pLogAlloc->seqCnt;
        pTaaSq->field.CMD_ID    = pLogAlloc->logIdx;
        pTaaSq->field.ADDR_0    = U64_TO_U32_L(taaAddr);
        pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(taaAddr);
        pTaaSq->field.ADDR_1    = U64_TO_U32_L(srcAddr);
        pTaaSq->field.ADDR_1_HI = U64_TO_U32_H(srcAddr);
        HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);
        //*pLogAlloc->pLogState = FTL_REBUILD_CMD_WRITE;
    }
    //if(gDebug) Debug_Log( cLogFtl,cLogInfo, ("----------------------------------------------------\n"));
}
RebuildMethod_t SsLog_LogRebuildMethodSelect(FtlLogAlloc_t* pLogAlloc)
{
    if(pLogAlloc->queueType == FTL_LOG_TYPE_TABLE_UNC)
    {
        return FTL_RB_METHOD_TABLE_UNC;
    }
    else if(pLogAlloc->queueType == FTL_LOG_TYPE_LINK) // Update Link
    {
        return FTL_RB_METHOD_TAA;
    }
    // else if(pLogAlloc->queueType == FTL_LOG_TYPE_TRIM && pLogAlloc->pLog->size > FTL_TAA_MAX_XFER_COUNT) //Format free
    // {
    //     pLogAlloc->seqCnt = pLogAlloc->pLog->size;
    //     return FTL_RB_METHOD_DMA;
    // }
    else
    {
        if(pLogAlloc->queueType == FTL_LOG_TYPE_TRIM || pLogAlloc->queueType == FTL_LOG_TYPE_UNC)
        {
            if(pLogAlloc->pLog->trimInfo.tr.type == SSLOG_TRIM_NORMAL)
            {
                if (pLogAlloc->pLog->trimInfo.tr.size > FTL_TAA_MAX_XFER_COUNT)
                {
                    pLogAlloc->seqCnt = pLogAlloc->pLog->trimInfo.tr.size;
                    return FTL_RB_METHOD_DMA;
                }
            }
            else
            {
                pLogAlloc->seqCnt = SPOR_GROUP_L2P_COUNT * FTL_ENTRY_COUNT;
                return FTL_RB_METHOD_DMA;
            }
        }
        pLogAlloc->stOffset    = pLogAlloc->pLog->offset;
        //pLogAlloc->edOffset    = pLogAlloc->pLog->offset + pLogAlloc->pLog->pbaCnt;// + gLogRbBuffer.logSeqCnt[pLogAlloc->logIdx] - 1;
        pLogAlloc->seqCnt      = (pLogAlloc->pLog->pbaCnt > 0)? pLogAlloc->pLog->pbaCnt : pLogAlloc->pLog->trimInfo.tr.size;//gLogRbBuffer.logSeqCnt[pLogAlloc->logIdx];

        //if(gDebug) D_PRINTF("[FTL ][SPOR][SELECT] fgId| %4d, offset[st,cnt] [%3X.%3d]\n",pLogAlloc->pLog->fragId,pLogAlloc->stOffset ,  pLogAlloc->seqCnt);
        if(pLogAlloc->seqCnt > FTL_TAA_MAX_XFER_COUNT || pLogAlloc->seqCnt < 1)
        {
            //Debug_Log( cLogFtl,cLogError, ("[FTL][RB][SELECT] logIdx | %d \n",pLogAlloc->logIdx));

            FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_ASSERT_LOG(1) , pLogAlloc->logIdx, pLogAlloc->pLog->pbaCnt , pLogAlloc->seqCnt , pLogAlloc->pLog->all32);
            SsLog_DumpLog(pLogAlloc->logIdx ,pLogAlloc->pLog);
            #if (DEBUGDUMP_ENABLE == TRUE)
            DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);
            #endif
        }
    }
    return FTL_RB_METHOD_TAA;//use DMAC is almost >= 64B -> pbaSet >= 4
}
void SsLog_LogRebuildFragment(uint32_t logCnt ,uint32_t logStartIdx , FtlLog_t* pLogBuff , uint32_t ssIdx)
{
    TimerTick_t lastTick     = HalTimer_ReadGlobalTimerTick();
    TaaSqEntry_t*  pTaaSq    = NULL;
    TaaCqEntry_t*  pTaaCq    = NULL;
    FtlLogAlloc_t  logAlloc;
    uint32_t       logDoneIdx ,size,pbaCnt,pbaIdx;
    uint32_t logDoneCnt  = 0;
    uint32_t loopCnt     = 0;      //use for debug to avoid loop in while

    uint32_t bufferIdx   = 0;
    uint32_t issueCnt    = 0;
    uint32_t maxIssueCnt = 0;
    uint16_t logIdx      = logStartIdx;
    uint8_t  waitCopy    = false;
    uint8_t  issueState  = FTL_REBUILD_CMD_FREE;
    //if(gDebug)  Debug_Log( cLogFtl,cLogInfo, ("[FTL ][SPOR] start logCnt| %d  logStartIdx |%d MAX_LOG_CNT|%d\n",logCnt ,logStartIdx ,FTL_LOG_COUNT ));

    uint32_t interval;

    while(logDoneCnt < logCnt)
    {
        bufferIdx = logIdx & (FTL_RB_BUFFER_CNT - 1);
        if(bufferIdx == 0)
        {
            if(logDoneCnt == logIdx)
            {
                waitCopy = false;
                MEM_CLR(gLogRbBuffer.pbaBuffer     , sizeof(FtlFragPba4B_t) * FTL_RB_BUFFER_CNT);
                //if(gDebug) Debug_Log( cLogFtl,cLogInfo, ("[FTL ][SPOR] CP Buffer logIdx|%d\n",logIdx));
            }
            else
            {
                waitCopy = true;
                //if(gDebug) Debug_Log( cLogFtl,cLogInfo, ("[FTL ][SPOR] logIdx.dCnt.iCnt ,max|%4d.%3d.%3d.%3d\n",logIdx ,logDoneCnt,issueCnt , maxIssueCnt));
            }
        }
        if(!waitCopy && logIdx < (logCnt + logStartIdx))
        {
            if(issueState == FTL_REBUILD_CMD_FREE)
            {
                logAlloc.logIdx     = logIdx;
                logAlloc.pLog       = &pLogBuff[logIdx];//gLogRbBuffer.lsbLogBuffer[bufferIdx];
                
                if(!FtlSpor_FtlLogDataRecheck(logAlloc.logIdx , logAlloc.pLog))
                {
                    #if (DEBUGDUMP_ENABLE == TRUE)
                    DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);
                    #endif
                    logAlloc.method = FTL_RB_METHOD_JUMP;
                }
                else if(logAlloc.pLog->all32 == DWORD_MASK && logAlloc.pLog->all == BYTE_MASK)
                {
                    logAlloc.method = FTL_RB_METHOD_JUMP;
                    //Debug_Log( cLogFtl,cLogInfo, ("[FTL] last DW Log Jump %d\n",logIdx));
                }
                else
                {
                    logAlloc.queueType  = (logAlloc.pLog->pbaCnt != 0)? FTL_LOG_TYPE_UPDATE : logAlloc.pLog->queueType;
                    logAlloc.method     = SsLog_LogRebuildMethodSelect(&logAlloc);
                }
                issueState          = FTL_REBUILD_CMD_ISSUE;
            }
            if (issueState == FTL_REBUILD_CMD_ISSUE)
            {
                // if(gDebug) SsLog_DumpLog(logAlloc.logIdx, logAlloc.pLog);
                switch(logAlloc.method)
                {
                    case FTL_RB_METHOD_JUMP:
                    {
                        logIdx++;
                        logDoneCnt++;
                        issueState = FTL_REBUILD_CMD_FREE;
                        break;
                    }
                    case FTL_RB_METHOD_TABLE_UNC:
                    {
                        uint32_t entry =  FTL_ROOT_START_ENTRY(logAlloc.pLog->link.tableId) + logAlloc.pLog->link.tableEntry;
                        gFtlTable[entry] =  FTL_UNC;
                        logIdx++;
                        logDoneCnt++;
                        issueState = FTL_REBUILD_CMD_FREE;
                        break;
                    }
                    case FTL_RB_METHOD_DMA:
                    {
                        //if(gDebug) Debug_Log( cLogFtl,cLogInfo, ("[FTL ][SPOR] DMAC seqLogCnt |%d\n", gLogRbBuffer.logSeqCnt[logIdx]));
                        SsLog_LogRebuildDmaIssue(&logAlloc);
                        logIdx++;
                        logDoneCnt++;
                        issueState = FTL_REBUILD_CMD_FREE;
                        break;
                    }
                    case FTL_RB_METHOD_TAA:
                    {
                        if (logAlloc.queueType == FTL_LOG_TYPE_LINK)
                        {
                            //D_PRINTF("[LINK] %d  fragId  0x%8X link  tableId %d tableEntry %d trim pool %d\n"
                            //, logIdx ,logAlloc.pLog->fragId ,logAlloc.pLog->link.tableId , logAlloc.pLog->link.tableEntry ,logAlloc.pLog->link.trimPool);

                            gFtlLink[logAlloc.pLog->fragId].all32 = logAlloc.pLog->link.all32;
                            // if(logAlloc.pLog->link.nsToFree)
                            // {
                            //     gFormatDbgCnt++;
                            //     //D_PRINTF("[FMT] fragId:0x%4X nsToFree!\n", logAlloc.pLog->fragId);
                            //     uint64_t taaAddr = FTL_PBA_ADDR(logAlloc.pLog->fragId, 0);
                            //     FtlSpor_ProcMemSet(taaAddr, ALIGN_CEIL(sizeof(FtlFragPba4B_t) * FTL_ENTRY_COUNT, 8) , FTL_UNMAP);
                            //     while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth) HalXor_UpdateJobStatus(pXorQueueMgr);
                            // }
                            logIdx++;
                            logDoneCnt++;
                            issueState  = FTL_REBUILD_CMD_FREE;
                        }
                        else
                        {
                            pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
                            if (pTaaSq != NULL)
                            {
                                SsLog_LogRebuildTaaIssue(pTaaSq,  &logAlloc);
                                logIdx++;
                                issueCnt++;
                                maxIssueCnt = MAX(maxIssueCnt, issueCnt);
                                issueState  = FTL_REBUILD_CMD_FREE;
                            }
                        }

                        break;
                    }
                    default:
                    {
                        #if (DEBUGDUMP_ENABLE == TRUE)
                        DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);
                        #endif
                    }
                }
            }
        }
        pTaaCq = HalTaa_PopCqEntry(gTaaQueueMgr.pNormalCq,sizeof(TaaCqEntry_t));
        if (pTaaCq != NULL)
        {
            logDoneIdx = pTaaCq->field.CMD_ID;//gFtlTaa2Log[pTaaCq->cmdId];
            //gLogRbBuffer.logStateBuffer[logDoneIdx] = FTL_REBUILD_CMD_DONE;
            HalTaa_UpdateCqHeadPointer(gTaaQueueMgr.pNormalCq, 1);
            logDoneCnt++;
            issueCnt--;
        }
        FTL_DEBUG_LOOP(loopCnt);
        if(smSrsVucInfo.operationMode   ==  ADMIN_MODE) return;
    }
    interval = HalTimer_GetElapsedTimeUsec(lastTick);
    if(gDbgSporMgr.dgPrint == 3)
    {
        Debug_Log( cLogFtl,cLogDebug, ("[FTL ][SPOR] rebuild phase interval| %d us issucCnt | %d logCnt|%d Idx |%d\n",interval , maxIssueCnt , logCnt,ssIdx));
    }
}
void SsLog_RebuildGetNextPaaIdx(FtlSsLogFlushInfo_t* pFlushInfo , uint32_t* paaIdx)
{
    if (++gLogRbBuffer.rbFlushIdx >= pFlushInfo->MAX_FLUSH_TIME)
    {
        if (++gLogRbBuffer.rbSsIdx >= FTL_MAX_SS_COUNT) gLogRbBuffer.rbSsIdx = 0;

        if (pFlushInfo->type == FTL_SPOR_PHASE_L2P)
        {
            if (++gLogRbBuffer.rbL2pIdx >= FTL_MAX_L2P_COUNT) gLogRbBuffer.rbL2pIdx = 0;
        }
        gLogRbBuffer.rbFlushIdx = 0;
    }
    (*paaIdx) = FTL_SSLOG_PBAIDX(gLogRbBuffer.rbSsIdx , gLogRbBuffer.rbFlushIdx , gLogRbBuffer.pInfo->MAX_FLUSH_TIME);
}
//---------------------------------------------------------
// Function type 6. Rebuild Table functions
//---------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
DRAM_CODE void SsLog_FragmentRebuildTable(uint32_t fragId ,uint32_t fragIssueCnt)
{
    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();

    if(fragIssueCnt > FTL_FRAG_COUNT)
    {
        Debug_Log( cLogFtl,cLogDebug, ("[FTL ] cnt | %d\n",fragIssueCnt));
        #if (DEBUGDUMP_ENABLE == TRUE)
        DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);
        #endif
    }
    //if(gDebug) Debug_Log( cLogFtl,cLogDebug, ("[FTL ] SsLog_FragmentRebuildTable\n"));
    TaaSqEntry_t*  pTaaSq = NULL;
    TaaCqEntry_t*  pTaaCq = NULL;
    FtlFragLink_t  fragLink;

    uint32_t       maxIssueCnt = 64;
    uint32_t       fragIdMap[maxIssueCnt];
    uint64_t       taaAddr;


    uint16_t       issueIdx = 0 , doneIdx = 0 ,freeCnt = 0 , trimCnt = 0 , nsIdCnt = 0;

    uint32_t       fragReqCnt  = fragIssueCnt;
    uint32_t       fragDoneId;

    while (fragReqCnt > 0)
    {

        if ((fragIssueCnt) &&(issueIdx < maxIssueCnt))// used to limit number of issue TAA SQ no more than fragCnt & total taa cmd count
        {
            pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
            if (pTaaSq != NULL)
            {
                //if (gDebug) Debug_Log( cLogFtl,cLogInfo, ("[FTL] Rebuild read fragId |%d link\n",fragId));

                taaAddr  = (uint64_t)&gFtlLink[fragId];//FTL_FRAG_ADDR(fragId);//gFtlFragStartAddr + fragId * sizeof(FtlFrag_t);

                FTL_IssueTaaRandom(cTaaRandomRead , pTaaSq , issueIdx ,taaAddr,0);

                fragIdMap[issueIdx] = fragId;
                fragId++;
                issueIdx++;
                fragIssueCnt--;
            }
        }
        pTaaCq = HalTaa_PopCqEntry(gTaaQueueMgr.pNormalCq,sizeof(TaaCqEntry_t));

        if (pTaaCq != NULL)
        {
            HalTaa_UpdateCqHeadPointer(gTaaQueueMgr.pNormalCq, 1);
            fragLink   = (FtlFragLink_t) pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA;
            fragDoneId = fragIdMap[pTaaCq->field.CMD_ID];
            if (++doneIdx == maxIssueCnt && issueIdx == doneIdx)
            {
                doneIdx  = 0;
                issueIdx = 0;
            }
            fragReqCnt--;

            if (fragLink.trimPool == TRUE) fragLink.tableId = FTL_TABLE_ID_TRIM;

            switch (fragLink.tableId)
            {
                case FTL_TABLE_ID_TRIM:
                {
                    uint32_t trimFragId = fragDoneId;
                    if(fragLink.unc) BIT_SET(trimFragId, FTL_UNC_BIT);

                    //D_PRINTF("[FTL][table] rebuild trim %4X \n" , trimFragId);
                    //if(gDebug) Debug_Log( cLogFtl,cLogInfo, ("[FTL][RB] unc |%d fragId|%8X -> %8X\n",fragLink.unc,fragDoneId,trimFragId));

                    FTL_PushQueue(FTL_TRIM_TABLE_POOL,trimFragId);
                    trimCnt++;
                    break;
                }
                case FTL_TABLE_ID_FREE:
                {
                    //D_PRINTF("[FTL][table] rebuild free %4X \n" , fragDoneId);
                    uint64_t taaAddr = FTL_PBA_ADDR(fragDoneId, 0);
                    Lut_ProcMemSet(taaAddr, ALIGN_CEIL(sizeof(FtlFragPba4B_t) * FTL_ENTRY_COUNT, 8) , FTL_UNMAP);

                    FTL_PushQueue(FTL_FREE_TABLE_POOL,fragDoneId);
                    freeCnt++;
                    break;
                }
                default: //NSID
                {
                    if(fragLink.tableId < FTL_TABLE_ID_TRIM)
                    {
                        uint32_t entry;
                        entry            =  FTL_ROOT_START_ENTRY(fragLink.tableId) + fragLink.tableEntry;
                        gFtlTable[entry] =  fragDoneId;
                        nsIdCnt++;
                    }
                    else // if type is unknown tabldId send it's to free
                    {

                        //FTL_PushQueue(FTL_FREE_TABLE_POOL,fragDoneId);
                        Debug_Log( cLogFtl,cLogDebug, ("[FTL] Error! inValid fragLink.tag %d maybe this frag is unassigned!\n",fragLink.tableId));

                        //FTL_DumpLink(&fragLink,fragDoneId);
                        FTL_SPOR_TRACELOG2(SPOR_TRACE_ID_ASSERT_LOG(17)  , fragLink.tableId );
                        #if (DEBUGDUMP_ENABLE == TRUE)
                        DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);
                        #endif
                    }
                    break;
                }
            }

            // if (gDebug)
            // {
            //     Debug_Log( cLogFtl,cLogInfo, ("[FTL] Rebuild read ''done'' fragId |%d link\n",fragDoneId));
            //     FTL_DumpLink(&fragLink,fragDoneId);
            // }
        }
    }
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth) HalXor_UpdateJobStatus(pXorQueueMgr);
    uint32_t interval = HalTimer_GetElapsedTimeUsec(lastTick);
    FTL_SPOR_TRACELOG5(9 , freeCnt , trimCnt , nsIdCnt , interval);
    Debug_Log( cLogFtl,cLogDebug, ("[FTL ][SPOR] table done freeCnt %d trimCnt %d nsIdCnt %d\n",freeCnt , trimCnt , nsIdCnt));
    Debug_Log( cLogFtl,cLogInfo, ("[FTL ][SPOR] interval| %d us\n",interval));
}
#endif
DRAM_CODE uint32_t FtlSpor_FindLastSsFlushPuCnt(FioReq_t* pReq , uint32_t dump)
{
    Paa_t fioPaa , paa;
    uint32_t lastSsIdx,paaIdx , miniPu;

    FtlLogInfo_t* pSsLogInfo = &gSporLogInfo;

    if (gSporLogInfo.totalSsLogFlushCnt == FTL_MAX_SS_COUNT)
    {
        lastSsIdx      = (gLogRbBuffer.rbStartSsIdx > 0)? gLogRbBuffer.rbStartSsIdx -1 : FTL_MAX_SS_COUNT - 1;
    }
    else//if SsLog flush Size  < 1 round
    {
        lastSsIdx       = gSporLogInfo.totalSsLogFlushCnt- 1;
    }
    paaIdx         = FTL_SSLOG_PBAIDX(lastSsIdx,gLogRbBuffer.pInfo->MAX_FLUSH_TIME - 1,gLogRbBuffer.pInfo->MAX_FLUSH_TIME);
    paa            = gLogRbBuffer.pInfo->pbaAddr[paaIdx];//gLogRbBuffer.pInfo[paaIdx]
    fioPaa.all     = pReq->sq.paaAddr;
    miniPu         = (LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch)) % MINISRU_PER_DIE;
    if(dump)
    {
        Debug_Log(cLogFtl, cLogDebug,("[SPOR] max :%d cnt %d lastSs %d  %d paa MINISRU|%X|SRU|0x%X 0x%X PG|%d %d PU|(%d %d %d) PL |%d\n"
        ,gSporLogInfo.totalSsLogFlushCnt, miniPu , lastSsIdx,paaIdx,paa.b.block
        ,MINIRU_TO_SRU(paa.b.block) , fioPaa.b.block, paa.b.page , fioPaa.b.page
        ,paa.b.ch , paa.b.ce , paa.b.lun , paa.b.plane
        ));
        FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_XOR_LOG(0) , gSporLogInfo.totalSsLogFlushCnt,miniPu , lastSsIdx , paaIdx  ,MINIRU_TO_SRU(paa.b.block));
        FTL_SPOR_TRACELOG4(SPOR_TRACE_ID_XOR_LOG(1)  , fioPaa.b.block, paa.b.page , fioPaa.b.page);
        FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_XOR_LOG(2)  , paa.b.ch , paa.b.ce , paa.b.lun,paa.b.plane);
    }
    

    if(MINIRU_TO_SRU(paa.b.block) == fioPaa.b.block && paa.b.page == fioPaa.b.page && miniPu + 1 != MINISRU_PER_DIE - 1)
    {
        //Debug_Log(cLogFtl, cLogInfo,("[SPOR][LAST] match!!\n"));
        //D_PRINTF("[SPOR][LAST] max :%d cnt %d lastSs %d  %d %8X\n",gSporLogInfo.totalSsLogFlushCnt,LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch) , lastSsIdx,paaIdx ,paa );
        return miniPu + 1;
    }
    else
    {
        return MINISRU_PER_DIE;
    }
}
CSTR rebuildPhase[MINIRU_STATE_MAX] = {"SS ", "LOG", "LAST_LOG", "TABLE", "ROOT", "DEF "};

DRAM_CODE void FtlSpor_DebugTime(uint32_t phase)
{
    if(gDbgSporMgr.dgPrint == 1)
    {
        uint32_t interval = HalTimer_GetElapsedTimeUsec(gDbgSporMgr.dgLastTick);
        Debug_Log(cLogFtl ,cLogDebug , ("[SPOR]%s Rebuild Done interval| %d us\n",rebuildPhase[phase],interval));
        //Debug_Log(cLogFtl, cLogInfo, ("[SPOR] ==================================================\n"));
    }
}
DRAM_CODE void SsLog_PowerOnRebuild()
{
    uint64_t targetAddr;
    uint32_t paaIdx;

    //D_PRINTF("[FTL ][SPOR] state | %d ssIdx | %d\n", gLogRbBuffer.rbState , gLogRbBuffer.rbSsIdx);
    switch (gLogRbBuffer.rbState)
    {
        case FTL_RB_READ_SYSINFO:
        {
            FtlSsLogFlushInfo_t* pInfo;
            uint32_t grpIdx = gLogRbBuffer.rbGroupIdx;

            FtlSpor_SetRebuildInfoFromLogInfo();
            //---------------Set Start PbaIdx----------------
            for(uint8_t type = FTL_SPOR_PHASE_L2P ; type < FTL_SPOR_PHASE_MAX ; type++)
            {
                pInfo          = &gSporLogInfo.ssLogInfo[type];
                paaIdx         = FTL_SSLOG_PBAIDX(gLogRbBuffer.rbStartSsIdx,0,pInfo->MAX_FLUSH_TIME);
                pInfo->paa     = pInfo->pbaAddr[paaIdx];
            }
            //-------------------------------------------------
            if(gLogRbBuffer.ssReadReqCnt > 0)
            {
                if(gLogRbBuffer.dbgLogMode) gLogRbBuffer.rbState = FTL_RB_LOG;
                else                        gLogRbBuffer.rbState = FTL_RB_SS;
            }
            else
            {
                gLogRbBuffer.rbState = FTL_RB_LAST_LOG_REBUILD;
                gSmLutSporInfo->doneSsTag[gLogRbBuffer.rbGroupIdx] = TRUE;
                //gSmLutSporInfo->doneSsReqCnt++;
            }
            //gLogRbBuffer.rbState  = (gLogRbBuffer.ssReadReqCnt > 0)? FTL_RB_SS : FTL_RB_LAST_LOG_REBUILD;

            break;

        }
        case FTL_RB_SS:
        {
            gLogRbBuffer.pInfo    = &gSporLogInfo.ssLogInfo[FTL_SPOR_PHASE_L2P];
            gLogRbBuffer.rbState  = FTL_RB_INIT;
            break;
        }
        case FTL_RB_LOG:
        {
            gLogRbBuffer.pInfo    = &gSporLogInfo.ssLogInfo[FTL_SPOR_PHASE_LOG];
            gLogRbBuffer.rbState  = FTL_RB_INIT;
            break;
        }
        case FTL_RB_INIT:
        {
            uint32_t pool;

            gLogRbBuffer.rbSsIdx               = gLogRbBuffer.rbStartSsIdx;
            gLogRbBuffer.rbFlushIdx            = 0;
            pool                               = (gLogRbBuffer.rbGroupIdx)+ gLogRbBuffer.pInfo->type * FTL_LOG_GROUP_CNT;//((gLogRbBuffer.pInfo->type == FTL_SPOR_PHASE_L2P)? FTL_SS_L2P : FTL_SS_LOG);


            gLogRbBuffer.rbState               = FTL_RB_START;
            gLogRbBuffer.rbTotalSlcReadReqCnt  = gLogRbBuffer.pInfo->MAX_FLUSH_TIME * FTL_PLANE_NUM * gLogRbBuffer.ssReadReqCnt;

            Debug_Log( cLogFtl,cLogDebug, ("[FTL ]FTL_RB_INIT Rebuild phase %s \n" ,rebuildPhase[gLogRbBuffer.pInfo->type]));
            FTL_SPOR_TRACELOG2(27 , gLogRbBuffer.pInfo->type);
            gDbgSporMgr.dgLastTick = HalTimer_ReadGlobalTimerTick();
            break;
        }
        case FTL_RB_START:
        {

            gLogRbBuffer.rbReadIssueCnt       = 0;
            gLogRbBuffer.rbReadDoneCnt        = 0;

            gLogRbBuffer.rbSlcReadReqCnt      = (gLogRbBuffer.pInfo->type == FTL_SPOR_PHASE_L2P)? gLogRbBuffer.pInfo->MAX_FLUSH_TIME * FTL_PLANE_NUM * gLogRbBuffer.ssReadReqCnt : FTL_PLANE_NUM;
            gLogRbBuffer.rbState              = FTL_RB_SLC_READ;
            gLogRbBuffer.pInfo->paa.b.plane   = 0;
            break;
        }
        case FTL_RB_SLC_READ:
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > 4)
            {
                FtlSsLogFlushInfo_t* pInfo = gLogRbBuffer.pInfo;
                Paa_t* paa = &pInfo->paa;
                uint8_t plane;
                uint32_t flushType = FIO_REQ_POOL_FREE;
                #if  (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                uint16_t css       = BE_REQ_SSLOG_READ;
                #elif(_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
                uint16_t css       = BUFF2BE_SLOG_R;
                #endif

                targetAddr         = (pInfo->type == FTL_SPOR_PHASE_L2P)? SsLog_FindSsDramAddr(SSLOG_R,gLogRbBuffer.rbGroupIdx , gLogRbBuffer.rbL2pIdx , gLogRbBuffer.rbFlushIdx , pInfo->paa.b.plane) : ((uint64_t)gLogRbBuffer.logBuffer) + pInfo->paa.b.plane * FTL_READ_SIZE;
                flushType          = (pInfo->type == FTL_SPOR_PHASE_L2P)? MINIRU_STATE_SS_L2P : MINIRU_STATE_SS_LOG;
                flushType         +=  gLogRbBuffer.rbGroupIdx;

                if (gDbgSporMgr.dgPrint == 2 ||(pInfo->paa.b.plane == 0 && pInfo->paa.b.page % 100 == 0 && paa->b.ch == 0))
                {
                    Debug_Log(cLogFtl ,cLogDebug ,("[SLOG]grp|%d pool|%d PBA:|C.E.L:%d.%d.%d PG:%4d RU:%4d addr %2X.%8X [%d %d %d ] ssIdx %d\n",gLogRbBuffer.rbGroupIdx,flushType
                    ,paa->b.ch,paa->b.ce,paa->b.lun,paa->b.page,paa->b.block,U64_TO_U32_H(targetAddr), U64_TO_U32_L(targetAddr),gLogRbBuffer.rbL2pIdx , gLogRbBuffer.rbFlushIdx , pInfo->paa.b.plane, gLogRbBuffer.rbSsIdx));

                    FTL_SPOR_TRACELOG6(2 , gLogRbBuffer.rbSsIdx , paa->all , flushType ,paa->b.block , gLogRbBuffer.rbFlushIdx );

                    if (targetAddr == NULL)
                    {
                        #if (DEBUGDUMP_ENABLE == TRUE)
                        DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);//ASSERT(0);
                        #endif
                    }
                }
                SsLog_ReadNandJob(pInfo->paa, targetAddr , flushType, css);


                if (--gLogRbBuffer.rbTotalSlcReadReqCnt > 0)//Get Next ssIdx
                {
                    plane = pInfo->paa.b.plane;
                    if(++plane >= FTL_PLANE_NUM)
                    {
                        SsLog_RebuildGetNextPaaIdx(pInfo , &paaIdx);
                        pInfo->paa.all     = pInfo->pbaAddr[paaIdx].all;
                        pInfo->paa.b.plane = plane = 0;
                        //SsLog_RebuildGetNextPaa(pInfo);
                        //SsLog_RebuildPbaTable(pInfo , paaIdx);
                    }
                    pInfo->paa.b.plane = plane;
                }
                if (++gLogRbBuffer.rbReadIssueCnt == gLogRbBuffer.rbSlcReadReqCnt)
                {
                    if(gLogRbBuffer.rbTotalSlcReadReqCnt != 0 && pInfo->type == FTL_SPOR_PHASE_L2P)
                    {
                        #if (DEBUGDUMP_ENABLE == TRUE)
                        DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);
                        #endif
                        //ASSERT(0);
                    }
                    gLogRbBuffer.rbState = FTL_RB_WAIT_SLC_READ;
                }
            }
            break;
        }
        case FTL_RB_WAIT_SLC_READ:
        {
            if (gLogRbBuffer.rbReadIssueCnt == gLogRbBuffer.rbReadDoneCnt && gLogRbBuffer.rbReadDoneCnt == gLogRbBuffer.rbSlcReadReqCnt)
            {
                gLogRbBuffer.rbState = FTL_RB_DONE;
            }
            if (gLogRbBuffer.rbReadIssueCnt > gLogRbBuffer.rbSlcReadReqCnt || gLogRbBuffer.rbReadDoneCnt > gLogRbBuffer.rbSlcReadReqCnt)
            {
                #if (DEBUGDUMP_ENABLE == TRUE)
                DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);
                #endif
                //ASSERT(0);
            }
            break;
        }
        case FTL_RB_DONE:
        {
            if (gLogRbBuffer.pInfo->type == FTL_SPOR_PHASE_LOG)
            {
                #if (FTL_SPOR_DEBUG == TRUE)
                if (gDbgSporMgr.dgPrint == 2) SsLog_DumpLog(gLogRbBuffer.rbSsIdx, &gLogRbBuffer.logBuffer[0]);
                #endif

                for (int i = 0 ; i < FTL_16K_LOG_PER_ALL ;i++)
                {
                    MEM_COPY(gLogRbBuffer.dtcmLogBuffer  ,  &gLogRbBuffer.logBuffer[i * FTL_16K_LOG_COUNT], sizeof(FtlLog_t) * FTL_16K_LOG_COUNT);
                    //======== dump Log Mode ==========
                    if(gLogRbBuffer.dbgLogMode)
                    {
                        Debug_Log(cLogFtl, cLogDebug, ("[SPOR] =========== %d %d==============\n" ,gLogRbBuffer.rbSsIdx , i ));
                        for(uint32_t j = 0 ; j < FTL_16K_LOG_COUNT ; j++)
                        {
                            if(gLogRbBuffer.dbgFragId == gLogRbBuffer.dtcmLogBuffer[j].fragId)
                            {
                                SsLog_DumpLog(j, &gLogRbBuffer.dtcmLogBuffer[j]);
                            }
                        }
                    }
                    else
                    {
                        SsLog_LogRebuildFragment(FTL_16K_LOG_COUNT , 0 , gLogRbBuffer.dtcmLogBuffer , gLogRbBuffer.ssReadReqCnt * FTL_16K_LOG_PER_ALL + i );
                    }
                }
                //gLogRbBuffer.slcPlaneReadReqCnt -= FTL_PLANE_NUM;
                if ((--gLogRbBuffer.ssReadReqCnt) > 0)
                {
                    gLogRbBuffer.rbState = FTL_RB_START;
                }
                else
                {
                    gLogRbBuffer.rbState = FTL_RB_LAST_LOG_REBUILD;
                    FtlSpor_DebugTime(1);
                }
                //gLogRbBuffer.rbState = ((--gLogRbBuffer.ssReadReqCnt) > 0)?  FTL_RB_START : FTL_RB_LAST_LOG_REBUILD;

                if (gLogRbBuffer.ssReadReqCnt == 0 && gLogRbBuffer.rbTotalSlcReadReqCnt != 0)
                {
                    //ASSERT(0);
                    #if (DEBUGDUMP_ENABLE == TRUE)
                    DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);
                    #endif
                }
            }
            else
            {

                FtlSpor_DebugTime(0);
                gSmLutSporInfo->doneSsTag[gLogRbBuffer.rbGroupIdx] = TRUE;
                //gSmLutSporInfo->doneSsReqCnt++;

                Debug_Log(cLogFtl ,cLogDebug ,("[SPOR] SsLog PhaseDone doneSsTag %d %d\n" , gSmLutSporInfo->doneSsTag[FTL_PLP_LUT] , gSmLutSporInfo->doneSsTag[FTL_PLP_BUF]));
                gLogRbBuffer.rbState =  FTL_RB_WAIT_SS_DONE;
                FTL_SPOR_TRACELOG2(10 , gLogRbBuffer.rbState);

                //Ss Rebuild Done
            }
            break;
        }
        case FTL_RB_WAIT_SS_DONE:
        {
            if      (gSmLutSporInfo->doneSsTag[FTL_PLP_LUT] && gSmLutSporInfo->doneSsTag[FTL_PLP_BUF]) gLogRbBuffer.rbState =  FTL_RB_LINK_COPY;
            //else if (gSmLutSporInfo->doneSsReqCnt > gSmLutSporInfo->issueSporReqCnt)      ASSERT(0);
            break;
        }
        case FTL_RB_LINK_COPY:
        {
            //if(FTL_SMALL_LINK_MODE)
            {

                FtlFragLink_t* pFtlLink = (gLogRbBuffer.rbGroupIdx == 0)? gFtlLink         : (FtlFragLink_t*)((uint32_t)gFtlLink + FTL_SS_REAL_LINK_GROUP_SIZE);
                FtlFragLink_t* pTmpLink = gSporTmpLinkAddr;//(gLogRbBuffer.rbGroupIdx == 0)? gSporTmpLinkAddr : (FtlFragLink_t*)((uint32_t)gSporTmpLinkAddr + FTL_SS_LINK_GROUP_SIZE);

                MEM_COPY(pFtlLink       ,pTmpLink,FTL_SS_REAL_LINK_GROUP_SIZE);

                #if (SPOR_LINK_DUMP == TRUE)
                D_PRINTF("[SPOR][LINK] COPY dst %8X src %8X cnt |%3d fragCnt |%d\n",pFtlLink ,pTmpLink , FTL_SS_REAL_LINK_GROUP_SIZE , FTL_SS_REAL_LINK_GROUP_SIZE / 4);
                FTL_SPOR_TRACELOG5(70 , (uint32_t)pFtlLink , (uint32_t)pTmpLink , FTL_SS_REAL_LINK_GROUP_SIZE , FTL_SS_REAL_LINK_GROUP_SIZE / 4 );
                for(uint32_t i = 0 ; i < 4 ;i++)
                {
                    uint32_t fragId = (gLogRbBuffer.rbGroupIdx == 0)? 0 : FTL_SS_REAL_LINK_GROUP_SIZE / sizeof(FtlFragLink_t);
                    D_PRINTF("[SPOR][LINK] grp %d fragId %8X tableEntry|%8X\n" , gLogRbBuffer.rbGroupIdx , fragId + i ,gFtlLink[fragId + i].tableEntry);
                }

                #endif
            }
            FTL_SPOR_TRACELOG2(10 , gLogRbBuffer.rbState );
            gLogRbBuffer.rbState =  FTL_RB_LOG;
            break;
        }
        case FTL_RB_LAST_LOG_REBUILD:
        {
            Debug_Log(cLogFtl ,cLogDebug , ("[SPOR] Last Log Rebuild Fragment| Test : cnt|%d\n", gSmLutSporInfo->lastLogCnt[gLogRbBuffer.rbGroupIdx]));
            FTL_SPOR_TRACELOG3(80 ,gLogRbBuffer.rbGroupIdx, gSmLutSporInfo->lastLogCnt[gLogRbBuffer.rbGroupIdx] );
            gDbgSporMgr.dgLastTick = HalTimer_ReadGlobalTimerTick();

            MEM_COPY(gLogRbBuffer.logBuffer,gSporLogInfo.pLog ,sizeof(FtlLog_t) * FTL_LOG_COUNT);
            gLogRbBuffer.logCnt = gSmLutSporInfo->lastLogCnt[gLogRbBuffer.rbGroupIdx];
            if (gLogRbBuffer.dbgLogMode)
            {
                Debug_Log(cLogFtl, cLogDebug, ("[SPOR]%d n" ,gLogRbBuffer.rbSsIdx ));
                for (uint32_t i = 0 ; i < gLogRbBuffer.logCnt ; i++)
                {
                    SsLog_DumpLog(i, &gLogRbBuffer.logBuffer[i]);
                }
            }
            else
            {
                SsLog_LogRebuildFragment(gLogRbBuffer.logCnt , 0 , gLogRbBuffer.logBuffer , 0xFFFF);
            }


            FtlSpor_DebugTime(2);
            Debug_Log(cLogFtl, cLogDebug, ("[SPOR] Format Info skip|%d clear|%d sys|%d\n" ,
            gDbgSporMgr.dbgFormatSkipCnt , gDbgSporMgr.dbgFormatClearCnt , SYSINFO->d.FtlData.d.formatClearAllCnt));

            Debug_Log(cLogFtl, cLogDebug, ("[SPOR] ==================================================\n"));
            FTL_SPOR_TRACELOG6(10 , gLogRbBuffer.rbState , gLogRbBuffer.logCnt , gDbgSporMgr.dbgFormatSkipCnt , gDbgSporMgr.dbgFormatClearCnt , SYSINFO->d.FtlData.d.formatClearAllCnt);
            if(gLogRbBuffer.dbgLogMode) gLogRbBuffer.rbState = FTL_RB_IDLE;
            else                        gLogRbBuffer.rbState = FTL_RB_TABLE_REBUILD;
            break;
        }
        case FTL_RB_TABLE_REBUILD:
        {
            if (gLogRbBuffer.rbGroupIdx == 0)
            {
                if (gSmLutSporInfo->doneSporTag[FTL_PLP_BUF])// == (gSmLutSporInfo->issueSporReqCnt - 1))
                {
                    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                    if(gLogRbBuffer.rbTable)
                    {
                        uint32_t interval;
                        //D_PRINTF("[SPOR] reset Table\n");

                        Debug_Log(cLogFtl ,cLogDebug , ("[SPOR |FTL table Rebuild \n"));
                        FTL_SPOR_TRACELOG2(10 , gLogRbBuffer.rbState);

                        gDbgSporMgr.dgLastTick = HalTimer_ReadGlobalTimerTick();

                        MEM_SET(gFtlTable, 0xFF, FTL_TABLE_SIZE);
                        MEM_CLR(&gFtlQueueInfo,sizeof(FtlQueueInfo_t)*FTL_ROOT_TABLE_POOL);
                        SsLog_FragmentRebuildTable(0,FTL_HOST_FRAG_COUNT);

                        FtlSpor_DebugTime(3);

                        interval = HalTimer_GetElapsedTimeUsec(gDbgSporMgr.dgLastTick);
                        Debug_Log( cLogFtl,cLogDebug, ("[SPOR]FTL table  Rebuild Done interval| %d us\n",interval));
                        Debug_Log(cLogFtl, cLogDebug, ("[SPOR] ==================================================\n"));
                        FTL_SPOR_TRACELOG3(10 , gLogRbBuffer.rbState , interval);
                    }
                    #endif
                    #if (FTL_SPOR_DEBUG == TRUE)
                    if (gDbgSporMgr.checkMode)
                    {
                        SsLog_DbgProcDmaL2PCmp(0 , 2048 , 1);
                        SsLog_DbgProcDmaL2PCmp(FTL_HOST_FRAG_COUNT / FTL_LOG_GROUP_CNT , 2048 , 1);
                    }
                    #endif
                    gLogRbBuffer.rbState = FTL_RB_IDLE;

                    gSmLutSporInfo->doneSporTag[FTL_PLP_LUT] = TRUE;
                    Debug_Log(cLogFtl, cLogInfo, ("[SPOR] SPOR in groupIdx %d Completed !! (doneTag %d %d)\n",gLogRbBuffer.rbGroupIdx , gSmLutSporInfo->doneSporTag[FTL_PLP_LUT] , gSmLutSporInfo->doneSporTag[FTL_PLP_BUF]));
                    FTL_SPOR_TRACELOG5(10 , gLogRbBuffer.rbState , gLogRbBuffer.rbGroupIdx , gSmLutSporInfo->doneSporTag[FTL_PLP_LUT] , gSmLutSporInfo->doneSporTag[FTL_PLP_BUF]);
                }
            }
            else
            {
                gLogRbBuffer.rbState = FTL_RB_IDLE;
                //FTL_SPOR_TRACELOG2(10 , gLogRbBuffer.rbState);
                gSmLutSporInfo->doneSporTag[FTL_PLP_BUF]    = TRUE;
                //gSmLutSporInfo->doneSporReqCnt++;
                Debug_Log(cLogFtl, cLogInfo, ("[SPOR] SPOR in groupIdx %d Completed !!(doneTag %d %d)\n",gLogRbBuffer.rbGroupIdx ,gSmLutSporInfo->doneSporTag[FTL_PLP_LUT] , gSmLutSporInfo->doneSporTag[FTL_PLP_BUF]));
                FTL_SPOR_TRACELOG5(10 , gLogRbBuffer.rbState , gLogRbBuffer.rbGroupIdx , gSmLutSporInfo->doneSporTag[FTL_PLP_LUT] , gSmLutSporInfo->doneSporTag[FTL_PLP_BUF]);
            }

            break;
        }
        default:
        {
            break;
        }
    }
}
DRAM_CODE void FtlSpor_SporProc()
{
    #if (FTL_SPOR_DEBUG == TRUE)
    if (gDbgSporMgr.fragmentRbTag)
    {
        gDbgSporMgr.fragmentRbTag = false;
        gDbgSporMgr.dgPrint = 3;
        SsLog_LogRebuildFragment(gLogRbBuffer.logCnt , 0 , gLogRbBuffer.logBuffer , 0);
        gDbgSporMgr.dgPrint = 0;
    }
    #endif
    if (gSmLutSporInfo->reqState[gCpuIdx] == FTL_SPOR_REQ_ISSUE)
    {
        uint8_t grpIdx = gSmLutSporInfo->rbSsGroup[gCpuIdx];
        uint32_t MAX_TIME = 1000000;
        uint32_t MAX_ROUND = 300;

        gLogRbBuffer.rbTable        = true;
        gLogRbBuffer.rbGroupIdx     = grpIdx;
        gLogRbBuffer.rbState              = FTL_RB_READ_SYSINFO;
        gSmLutSporInfo->reqState[gCpuIdx] = FTL_SPOR_REQ_IDLE;

        MEM_COPY(&gSporLogInfo,&gSmLutSporInfo->pLogInfo[grpIdx],sizeof(FtlLogInfo_t));

        FTL_SPOR_TRACELOG2(12 ,  grpIdx);
        Debug_Log( cLogFtl,cLogInfo, ("[SPOR] FTL Rebuild Start groupIdx | %d\n" , grpIdx));

        gDbgSporMgr.dgSporStartTick = HalTimer_ReadGlobalTimerTick();

        FtlSpor_Done();

        while (MAX_TIME--)
        {
            if(smSrsVucInfo.operationMode   ==  ADMIN_MODE && 
            (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == FIO_MAX_REQ_NUM)) 
            {
                Debug_Log( cLogFtl,cLogInfo, ("[SPOR] FTL Rebuild SPOR Failed\n"));
                break;
            }
            if((gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_RAID_RECOVERY]) == 0 && smSrsVucInfo.operationMode   !=  ADMIN_MODE)
            {
                SsLog_PowerOnRebuild();
            }
            FtlSpor_ProcMediaReq();
            FtlSpor_ProcMediaDone();
            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
            if ( (gSporRaidIssue == 0) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_RAID_RECOVERY]) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] >= 2) )
            {
                HalFwQueueMgr64B_t* ipccSqMgr;
                FioReq_t* pRaidFioReq;
                void* pEntry;
                uint32_t mediaIdx;
                uint8_t localQID;

                pRaidFioReq = gFioReqInfo->head[FIO_REQ_POOL_SPOR_RAID_RECOVERY];
                mediaIdx    = BE_CORE_ID(pRaidFioReq->reqHdr.die);
                #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                localQID  = cLutB0_SqIoCmd + mediaIdx;
                ipccSqMgr = gLutIpccSqMgr[localQID];
                #endif

                #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
                localQID  = cBufferB0_SqIoCmd + mediaIdx;
                ipccSqMgr = gBufferIpccSqMgr[localQID];
                #endif

                if((pEntry = HalIpcc_RequestProducerQueueEntry(ipccSqMgr, sizeof(MsgReqSq_t))) != NULL)
                {
                    gMediaReqCnt[mediaIdx]++;
                    pRaidFioReq = FIO_PopReqHead(FIO_REQ_POOL_SPOR_RAID_RECOVERY);
                    gSporRaidIssue++;
                    MEM_COPY((void*)pEntry, (void*)&(pRaidFioReq->reqHdr), sizeof(MsgReqSq_t));
                    HalIpcc_UpdateProducerQueueWrPtr(ipccSqMgr, sizeof(MsgReqSq_t));
                }
            }
            else if ( (gSporRaidIssue == 0) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_SLC_RAID_RECOVERY]) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] >= 2) )
            {
                FioReq_t*   pReq;
                RaidReq_t*  pRaidReq;

                pReq = gFioReqInfo->head[FIO_REQ_POOL_SLC_RAID_RECOVERY];
                Raid_ProcIssueSlcRecovery(pReq, RAID_SSLOG, BYTE_MASK);

                if (pReq->sq.readRaidGroup != BYTE_MASK)
                {
                    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                    pRaidReq = (RaidReq_t*)&gRaidReqBuf[pReq->sq.readRaidGroup - RAID_REQ_NUM_TLC];
                    if (pRaidReq->procDie == gRaidRecoverDieIssueMax[pReq->sq.readRaidGroup - RAID_REQ_NUM_TLC])
                    #endif
                    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
                    pRaidReq = (RaidReq_t*)&gRaidReqBuf[pReq->sq.readRaidGroup];
                    if (pRaidReq->procDie == gRaidRecoverDieIssueMax[pReq->sq.readRaidGroup])
                    #endif
                    {
                        pReq->sq.readRaidGroup = 0;
                        pRaidReq->procDie = 0;
                        D_PRINTF("[FTL][SPOR] Raid msg Release %d\n" , pReq->reqHdr.rid);
                        FIO_PopReqHead(FIO_REQ_POOL_SLC_RAID_RECOVERY);
                    }
                }
            }
            #endif
            if (gLogRbBuffer.rbState == FTL_RB_IDLE)
            {
                if(gLogRbBuffer.dbgLogMode == 0) FtlSpor_Done();
                uint32_t interval = HalTimer_GetElapsedTimeUsec(gDbgSporMgr.dgSporStartTick);

                FTL_SPOR_TRACELOG2(11 ,  interval);
                Debug_Log( cLogFtl,cLogInfo, ("[SPOR] FTL Rebuild Done interval| %d us\n",interval));
                break;
            }
            if (MAX_TIME == 0 && gLogRbBuffer.rbState != FTL_RB_IDLE)
            {
                if (MAX_ROUND % 10 == 0)
                {
                    FTL_SPOR_TRACELOG3(10 , gLogRbBuffer.rbState , MAX_ROUND);
                    Debug_Log( cLogFtl,cLogInfo, ("[SPOR] FTL round Time : %d state | %d \n" , MAX_ROUND , gLogRbBuffer.rbState));
                    Debug_Log( cLogFtl,cLogDebug, ("[SPOR] FTL fioPool Cnt|%d %d %d %d %d\n" , 
                    gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_RAID_RECOVERY],
                    gFioReqInfo->reqCnt[FIO_REQ_POOL_SLC_RAID_RECOVERY] ,
                    gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_BE0_IPC] ,
                    gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_BE1_IPC] ,
                    gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_BE2_IPC] 
                    ));
                }
                MAX_TIME = 1000000;
                MAX_ROUND--;
                if (MAX_ROUND == 0)
                {
                    Debug_Log( cLogFtl,cLogInfo, ("[SPOR] FTL Rebuild Timeout !!\n"));
                    #if (DEBUGDUMP_ENABLE == TRUE)
                    DebugDump_Trigger(MAIN_STOP_SPOR_FTL_REBUILD_FAILED, 0, 0, __FILE__, __LINE__);
                    #endif
                    break;
                }
            }
        }
    }
}
DRAM_CODE uint32_t FtlSpor_GetNorSlot(void)
{
    SfDeviceIndex_t              deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t norAddr0 = SFH_PLPINFO_BYTE;
    uint32_t norAddr1 = SFH_PLPINFO_BYTE + SFLASH_SIZE_SECTOR;
    uint32_t norSlot  = DWORD_MASK;
    PlpNorTag_t tag0, tag1;
    HalSflash_Read(deviceId, (void*)&tag0, norAddr0 + sizeof(PlpStateInfo_t) + sizeof(PlpSDInfo_t), sizeof(PlpNorTag_t), pSfDevices);
    HalSflash_Read(deviceId, (void*)&tag1, norAddr1 + sizeof(PlpStateInfo_t) + sizeof(PlpSDInfo_t), sizeof(PlpNorTag_t), pSfDevices);
    if ((tag0.validTag == PLP_TAG_PLP) && (tag1.validTag == PLP_TAG_PLP))
    {
        ASSERT(tag0.SN != DWORD_MASK);
        ASSERT(tag1.SN != DWORD_MASK);
        if (tag0.SN > tag1.SN)
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[SN0]%d.%d\n", tag0.SN, tag1.SN));
            norSlot = 0;
        }
        else if (tag1.SN > tag0.SN)
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[SN1]%d.%d\n", tag0.SN, tag1.SN));
            norSlot = 1;
        }
        else
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[SN]%d.%d\n", tag0.SN, tag1.SN));
            HalSflash_EraseSector(deviceId, SFH_PLPINFO_BYTE, SFH_PLPINFO_COUNT, 3, pSfDevices);
            ASSERT(0);
        }
    }
    else if (tag0.validTag == PLP_TAG_PLP)
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[TAG0]%d\n", tag0.SN));
        norSlot = 0;
    }
    else if (tag1.validTag == PLP_TAG_PLP)
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[TAG1]%d\n", tag1.SN));
        norSlot = 1;
    }
    else
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[SN] ZERO match\n"));
    }
    return norSlot;
}
DRAM_CODE Paa_t FtlSpor_GetOpenWlParityPaa(uint32_t state, bool isSpor)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t  error = cEcNoError;
    Paa_t    paa;
    uint32_t auCnt, blk;
    uint32_t norSlot = FtlSpor_GetNorSlot();
    uint32_t addr    = SFH_PLPINFO_BYTE + (SFLASH_SIZE_SECTOR * norSlot);
    uint32_t size    = sizeof(PlpStateInfo_t);

    // read plpState from NOR
    error = HalSflash_Read(deviceId, (void*)&gPlpStateInfo, addr, size, pSfDevices);
    if(error)
    {
        #if (PLP_FAIL_FACTOR)
        DebugDump_Trigger(MAIN_STOP_TOC_READ_ERROR, 0, 0, __FILE__, __LINE__);
        #endif
        ASSERT(0);
    }
    ASSERT((state >= MINIRU_STATE_SS_LOG) && (state < MINIRU_STATE_MAX));
    if (isSpor)
    {
        auCnt = gPlpStateInfo.areaFTLP[state - MINIRU_STATE_POR].auCnt;
        paa   = gPlpStateInfo.areaFTLP[state - MINIRU_STATE_POR].startPaa;
        blk   = gPlpStateInfo.miniSru;
        Debug_Log(cLogSpor, cLogInfo, ("[RAID] blk|%d.%d auCnt|%d\n", paa.b.block, blk, auCnt));
    }
    else
    {
        if ((state == MINIRU_STATE_LAST_LOG) && (gShutDownType == cShutDownTypeBoth))
        {
            auCnt = SYSINFO->d.FtlData.d.lLogRaidInfo.areaFTLP.auCnt;
            paa   = SYSINFO->d.FtlData.d.lLogRaidInfo.areaFTLP.startPaa;
            blk   = SYSINFO->d.FtlData.d.lLogRaidInfo.miniSru;
        }
        else
        {
            auCnt = SYSINFO->d.FtlData.d.porRaidInfo.areaFTLP[state - MINIRU_STATE_POR].auCnt;
            paa   = SYSINFO->d.FtlData.d.porRaidInfo.areaFTLP[state - MINIRU_STATE_POR].startPaa;
            blk   = SYSINFO->d.FtlData.d.porRaidInfo.miniSru;
        }
        Debug_Log(cLogSpor, cLogInfo, ("[RAID] Set miniSru fo raid recovery|%d.%d\n", gPlpStateInfo.miniSru, blk));
    }
    if ((paa.b.block != blk) || auCnt != (gNfInfo.numPlane * gNfInfo.numFrag))
    {
        Debug_Log(cLogSpor, cLogInfo, ("[RAID] blk|%d.%d auCnt|%d\n", paa.b.block, blk, auCnt));
        ASSERT(0);
    }
    return paa;
}
#if (FTL_SPOR_DEBUG == TRUE)
DRAM_CODE void SsLog_ProcXorCb(void* argv)
{

}
DRAM_CODE void SsLog_IssueHalXorJob(XorCmdType_t cmd, uint64_t srcAddr ,uint64_t dstAddr , uint32_t byteCount, uint32_t blockCnt,uint32_t pattern ,XorCallBackFunc_t callBackFunc)
{
    //if (!XOR_CQ_FREE_FASTPEEK() || !HalXor_GetAvailableQueueEntry(pXorQueueMgr))
    //{
    //    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
    //}
    HalXor_ProcReq(cmd, srcAddr, 0, dstAddr, byteCount, blockCnt, pattern, 0, 0, 0, cXorLinearAddressMode, 0, callBackFunc);
    while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth)  HalXor_UpdateJobStatus(pXorQueueMgr);
}
DRAM_CODE uint32_t FTL_DbgProcDmaCmp(uint32_t fragId , uint32_t dbg)
{
    uint32_t hwDmaCnt = HalXor_GetAvailableQueueEntry(pXorQueueMgr);
    uint32_t passCnt = 0 ,failCnt = 0;
    if(XOR_CQ_FREE_FASTPEEK() > 1 || (hwDmaCnt > 1 && hwDmaCnt != 0xFFFFFFFF) )
    {
        uint64_t guessAddr     = FTL_FRAG_ADDR(fragId);

        uint32_t ansFragId     = fragId % SPOR_GROUP_L2P_COUNT;
        uint32_t ansGroupIdx   = fragId / SPOR_GROUP_L2P_COUNT;
        uint64_t ansAddr       = gFtlFragStartAddr + DEBUG_SPOR_START_ADDR + ((uint64_t)(ansGroupIdx * FTL_DMA_COPY_FRAGMENT_CNT + ansFragId)) * sizeof(FtlFrag_t);

        uint64_t targetAddr     = FTL_FRAG_ADDR(fragId);

        SsLog_IssueHalXorJob(cXorCopyCmd, guessAddr, (uint64_t)gDbgSporMgr.ddrRB, sizeof(FtlFrag_t), 1, 0, SsLog_ProcXorCb);  //PBA_Low

        //D_PRINTF("[SPOR] check |fragId %d addr %2X.%8X |save %8X\n" ,fragId , FTL_DUMP64(ansAddr) ,gDbgSporMgr.ddrORI);

        SsLog_IssueHalXorJob(cXorCopyCmd, ansAddr, (uint64_t)gDbgSporMgr.ddrORI, sizeof(FtlFrag_t) ,1, 0, SsLog_ProcXorCb);  //PBA_Low


        for(int i = 0 ; i < FTL_ENTRY_COUNT ;i++)
        {
            if(gDbgSporMgr.ddrRB->pba[i].all32 == gDbgSporMgr.ddrORI->pba[i].all32)
            {

                passCnt++;
            }
            else
            {
                FtlFragPba4B_t ans;


                ans.all32   = gDbgSporMgr.ddrORI->pba[i].all32;
                //if(dbg && gDbgSporMgr.dgPrint == 2)
                D_PRINTF("[FTL ][SPOR] Fail at fragId %d ofst %4d ans|%8X vs rb |%8X \n"
                ,fragId,i,gDbgSporMgr.ddrORI->pba[i].all32,gDbgSporMgr.ddrRB->pba[i].all32);

                Debug_Log( cLogFtl, cLogInfo, ("    ANS:Ru.PU|%4X.[%2d.%2d.%2d] W|%3d PT|%1d PL|%1d F|%1d\n"
                , ans.b.block, ans.b.ch,ans.b.ce,ans.b.lun,ans.b.wl,ans.b.pageType,ans.b.plane,ans.b.clst));

                ans.all32   = gDbgSporMgr.ddrRB->pba[i].all32;
                Debug_Log( cLogFtl, cLogInfo, ("    RB :Ru.PU|%4X.[%2d.%2d.%2d] W|%3d PT|%1d PL|%1d F|%1d\n"
                , ans.b.block, ans.b.ch,ans.b.ce,ans.b.lun,ans.b.wl,ans.b.pageType,ans.b.plane,ans.b.clst));
                failCnt++;
            }
        }
        if (failCnt)
        {
            //D_PRINTF("[FTL ] offset = 0 | ans|%8X rb |%8X\n", gDbgSporMgr.ddrORI->pba[0].all32 , gDbgSporMgr.ddrRB->pba[0].all32);
            if(dbg) D_PRINTF("[FTL] FragId |%d passCnt |%d failCnt|%d\n",fragId , passCnt , failCnt);
            //if(dbg) D_PRINTF("=============================================\n");
        }
    }
    return failCnt;
}

DRAM_CODE void SsLog_DbgLinkTableCmp(FtlFragLink_t *a, FtlFragLink_t *b ,uint32_t cnt ,uint32_t dg)
{
    uint32_t passCnt = 0, failCnt = 0,outCnt = 0;
    for (uint32_t i = 0; i < cnt; i++)
    {
        if (a[i].all32 == b[i].all32)
        {
            passCnt++;
        }
        else
        {
            if(dg)
            {
                D_PRINTF("gue[%u]: tableId = %u, tableEntry = %u, unc = %u, reserv = %u  ", i, a[i].tableId, a[i].tableEntry, a[i].unc);
                D_PRINTF("ans[%u]: tableId = %u, tableEntry = %u, unc = %u, reserv = %u\n", i, b[i].tableId, b[i].tableEntry, b[i].unc);
            }
            failCnt++;
        }
    }
    D_PRINTF("[FTL] scan link passCnt = %u, failCnt = %u\n", passCnt, failCnt);

    for (int i = 0; i < FTL_NS_COUNT; i++)
    {
        passCnt = 0, failCnt = 0 , outCnt = 0;
        //nsId table direct cmp
        {
            for (int j = 0; j < FTL_HOST_FRAG_COUNT; j++)
            {
                uint32_t entry =  FTL_ROOT_START_ENTRY(i) + j;

                if (gFtlTable[entry] == gDbgSporMgr.dgTable[entry])
                {
                    passCnt++;
                }
                else
                {
                    //if(gFtlTable[entry] == 0xFFFFFFFF && gDbgSporMgr.dgTable[entry] >= cnt)
                    //{
                    //    outCnt++;
                    //}
                    //else
                    {
                        failCnt++;
                        //if(dg && (i >= FTL_NS_COUNT || i == 1)) D_PRINTF("gFtlTable[%d][%d] = %8X, gDbgSporMgr.dgTable[%d][%d] = %8X\n", i, j, gFtlTable[entry], i, j, gDbgSporMgr.dgTable[entry]);
                    }
                }
            }
        }
        if(i==1)
            D_PRINTF("[FTL] scan table nsId %d passCnt = %u, failCnt = %u outCnt = %u\n",i, passCnt, failCnt , outCnt);
    }
}
DRAM_CODE void SsLog_DbgProcDmaL2PCmp(uint32_t startIdx , uint32_t cnt , uint32_t dg)
{
    uint32_t failCnt = 0 ,failFragCnt = 0;
    for (uint32_t i = startIdx ; i < startIdx + cnt ;i++)
    {
        uint32_t fail = FTL_DbgProcDmaCmp(i, dg);
        if(fail > 0) failFragCnt++;
        failCnt += fail;
    }
    D_PRINTF("[FTL] scan start |%d frags|%d failCnt|%d failFragCnt|%d passFragCnt|%d\n",startIdx, cnt,failCnt , failFragCnt , cnt - failFragCnt);
    SsLog_DbgLinkTableCmp(gFtlLink , gDbgSporMgr.dgLink ,FTL_FRAG_COUNT ,dg);
}
#endif
DRAM_CODE void SsLog_DumpTraceLog(uint32_t idx , FtlLog_t* pLog)//show current pp log
{
    if (pLog->all32 == 0xFFFFFFFF && pLog->all == 0xFF)
    {
        FTL_SPOR_TRACELOG2(SPOR_TRACE_ID_DUMP_LOG(500) ,idx);
    }
    else if (pLog->pbaCnt != 0)
    {
        uint32_t pu,msbCe = 0;
        FtlFragPba4B_t pba;
        pba = pLog->logLsbPba;//FTL_LogPbaToFragPba4B(pLog->logLsbPba , pLog->frag , &msbCe);
        pu  =  (gFtlMsbEnable)? LEH_TO_DIE(pba.msb.lun, pba.msb.ce, pba.msb.ch) : LEH_TO_DIE(pba.b.lun, pba.b.ce, pba.b.ch);

        if (gFtlMsbEnable)
        {
            Debug_Log(cLogFtl, cLogDebug,("[FTL ][LOG]idx| %d ,fragId|%d ,type |UPD , e|0x%4X p|%8X RU|%3X PU|%d PG|%3dPT|%1dPL|%1d CL|%1d, H.E.L|%d.%d.%d h.a|%d.%d ,cnt|%d\n"
            , idx,pLog->fragId, pLog->offset, pba.all32,pba.msb.block,pu ,pba.msb.wl,pba.msb.pageType,pba.msb.plane,pba.msb.clst
            , pba.msb.ch, pba.msb.ce,pba.msb.lun
            , pLog->hsbPage ,pLog->acrLog, pLog->pbaCnt));

            FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_DUMP_LOG(100) ,idx , pLog->fragId , pLog->offset ,pba.all32,pLog->hsbPage );
            FTL_SPOR_TRACELOG4(SPOR_TRACE_ID_DUMP_LOG(100) ,idx , pLog->acrLog , pLog->pbaCnt );
        }
        else
        {
            Debug_Log(cLogFtl, cLogDebug,("[FTL ][LOG]idx| %d ,fragId|%d ,type |UPD , e|0x%4X p|%8X RU|%3X PU|%d PG|%3dPT|%1dPL|%1d CL|%1d, H.E.L|%d.%d.%d h.a|%d.%d ,cnt|%d\n"
            , idx,pLog->fragId, pLog->offset, pba.all32,pba.b.block,pu ,pba.b.wl,pba.b.pageType,pba.b.plane,pba.b.clst
            , pba.b.ch, pba.b.ce,pba.b.lun
            , pLog->hsbPage ,pLog->acrLog, pLog->pbaCnt));
            FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_DUMP_LOG(100) ,idx , pLog->fragId , pLog->offset ,pba.all32,pLog->hsbPage );
            FTL_SPOR_TRACELOG4(SPOR_TRACE_ID_DUMP_LOG(100) ,idx , pLog->acrLog , pLog->pbaCnt );
        }

    }
    else
    {
        switch (pLog->queueType)
        {
            case FTL_LOG_TYPE_LINK:
                Debug_Log(cLogFtl ,cLogDebug,("[FTL ][LOG]idx| %d ,fragId|%d ,type |LIK , NoUse |0x%x,  Entry|0x%x , tableId:|%2d unc|%d trimPool|%d\n",
                idx,pLog->fragId, pLog->offset, pLog->link.tableEntry, pLog->link.tableId , pLog->link.unc , pLog->link.trimPool));
                FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_DUMP_LOG(200) ,idx , pLog->fragId , pLog->offset ,pLog->link.tableEntry , pLog->link.tableId );
                FTL_SPOR_TRACELOG4(SPOR_TRACE_ID_DUMP_LOG(200) ,idx , pLog->link.trimPool , pLog->link.unc);
                break;
            case FTL_LOG_TYPE_TRIM:
                Debug_Log(cLogFtl ,cLogDebug,("[FTL ][LOG]idx| %d ,fragId|%d ,type |TRM , offset|0x%x, NoUse |0x%x ,NoUse:|0x%x ,size |%d | type %d\n",
                idx,pLog->fragId, pLog->offset, pLog->pbaCnt, pLog->hsbPage , pLog->trimInfo.tr.size , pLog->trimInfo.tr.type));
                FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_DUMP_LOG(300) ,idx , pLog->fragId , pLog->offset , pLog->trimInfo.tr.size , pLog->trimInfo.tr.type );
                break;
            case FTL_LOG_TYPE_UNC:
                Debug_Log(cLogFtl ,cLogDebug,("[FTL ][LOG]idx| %d ,fragId|%d ,type |UNC , offset|0x%x, NoUse |0x%x ,NoUse:|0x%x ,size |%d| type %d\n",
                idx,pLog->fragId, pLog->offset, pLog->pbaCnt, pLog->hsbPage ,pLog->trimInfo.tr.size , pLog->trimInfo.tr.type));
                FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_DUMP_LOG(400) ,idx , pLog->fragId , pLog->offset , pLog->trimInfo.tr.size , pLog->trimInfo.tr.type );
                break;
            case FTL_LOG_TYPE_TABLE_UNC:
                Debug_Log(cLogFtl ,cLogDebug,("[FTL ][LOG]idx| %d ,Nouse |%d  ,type |TUNC, NoUse |0x%x,  Entry|0x%x , tableId:|%2d\n",
                idx,pLog->fragId, pLog->offset, pLog->link.tableEntry, pLog->link.tableId));
                FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_DUMP_LOG(700) ,idx , pLog->fragId , pLog->offset ,pLog->link.tableEntry , pLog->link.tableId );
                FTL_SPOR_TRACELOG4(SPOR_TRACE_ID_DUMP_LOG(700) ,idx , pLog->link.trimPool , pLog->link.unc);
                break;
            default:
                ASSERT(0);
                break;
        }
    }
}
DRAM_CODE void SsLog_DumpLog(uint32_t idx , FtlLog_t* pLog)//show current pp log
{
    //Debug_Log(cLogFtl, cLogInfo,("[FTL ][LOG] 0x%8X " ,(uint32_t)(pLog*)));
    if (pLog->all32 == 0xFFFFFFFF && pLog->all == 0xFF)
    {
        Debug_Log( cLogFtl,cLogInfo, ("[FTL ][LOG]idx| %d  DW\n",idx));
    }
    else if (pLog->pbaCnt != 0)
    {
        uint32_t pu,msbCe = 0;
        FtlFragPba4B_t pba;
        pba = pLog->logLsbPba;//FTL_LogPbaToFragPba4B(pLog->logLsbPba , pLog->frag , &msbCe);
        pu  =  (gFtlMsbEnable)? LEH_TO_DIE(pba.msb.lun, pba.msb.ce, pba.msb.ch) : LEH_TO_DIE(pba.b.lun, pba.b.ce, pba.b.ch);

        Debug_Log(cLogFtl, cLogInfo,("[FTL ][LOG]idx| %d ,fragId|%d ,type |UPD , e|0x%4X p|%8X h.a|%d.%d ,cnt|%d\n"
            , idx,pLog->fragId, pLog->offset, pba.all32
            , pLog->hsbPage ,pLog->acrLog, pLog->pbaCnt));

        if (gFtlMsbEnable)
        {
            Debug_Log(cLogFtl, cLogDebug,("[FTL ][LOG]idx| %d ,fragId|%d ,type |UPD , e|0x%4X p|%8X RU|%3X PU|%d PG|%3dPT|%1dPL|%1d CL|%1d, H.E.L|%d.%d.%d h.a|%d.%d ,cnt|%d\n"
            , idx,pLog->fragId, pLog->offset, pba.all32,pba.msb.block,pu ,pba.msb.wl,pba.msb.pageType,pba.msb.plane,pba.msb.clst
            , pba.msb.ch, pba.msb.ce,pba.msb.lun
            , pLog->hsbPage ,pLog->acrLog, pLog->pbaCnt));

        }
        else
        {
            Debug_Log(cLogFtl, cLogDebug,("[FTL ][LOG]idx| %d ,fragId|%d ,type |UPD , e|0x%4X p|%8X RU|%3X PU|%d PG|%3dPT|%1dPL|%1d CL|%1d, H.E.L|%d.%d.%d h.a|%d.%d ,cnt|%d\n"
            , idx,pLog->fragId, pLog->offset, pba.all32,pba.b.block,pu ,pba.b.wl,pba.b.pageType,pba.b.plane,pba.b.clst
            , pba.b.ch, pba.b.ce,pba.b.lun
            , pLog->hsbPage ,pLog->acrLog, pLog->pbaCnt));
        }

    }
    else
    {
        Debug_Log(cLogFtl ,cLogInfo,("[FTL ][LOG]idx| %d ,fragId|%d ,queueType|%d , Offset |0x%x,  Entry|0x%x , tableId:|%2d unc|%d trimPool|%d trSize|%d trType|%d\n",
                idx,pLog->fragId,pLog->queueType, pLog->offset, pLog->link.tableEntry, pLog->link.tableId , pLog->link.unc , pLog->link.trimPool 
                , pLog->trimInfo.tr.size , pLog->trimInfo.tr.type));
    }
}

DRAM_CODE void FtlSpor_DumpInfo(uint32_t* param)
{
    //D_PRINTF("[SPOR] hello world!\n");
    //FtlSpor_Trigger(param);
    if(param[1] == 0)//DBINFO 9 0 {value}
    {
        gDbgSporMgr.dgPrint = param[2];
        D_PRINTF("dgPrint %d\n",gDbgSporMgr.dgPrint);
    }
    else if(param[1] == 1)//DBINFO 9 1
    {
        #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        uint32_t plmtID, sRu;

        for (uint32_t stream = 0; stream < MAX_STREAM_NUM; stream++)
        {
            plmtID = PLMTID(CURR_PLMT_PU_ID, stream);
            sRu    = PMRU(plmtID);
            #if 0 //(VPINFO_ENABLE == TRUE)
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF RB] PlmtMgr: stream|%2d plmtID|%4d Pu|%2d SRu|%4d pg|%3d ofst|%2d cnt|%2d bmp|%1X\n",
            stream, plmtID,               gPlmtMgr[plmtID].puIdx,     gPlmtMgr[plmtID].paaL.ru,
            gPlmtMgr[plmtID].paaL.page,     gPlmtMgr[plmtID].paaL.ofst,
            gPlmtMgr[plmtID].validPlInfo[gPlmtMgr[plmtID].puIdx].cnt,
            gPlmtMgr[plmtID].validPlInfo[gPlmtMgr[plmtID].puIdx].bmp));

            for (uint32_t puIdx = 0; puIdx < MAX_DIE_NUM; puIdx++)
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF RB] gSRu2RuTbl: pu|%2d cnt|%2d bmp|%1X\n",
                    puIdx,
                    gVpInfoAddr[puIdx].cnt,
                    gVpInfoAddr[puIdx].bmp));
            }
            #endif
        }
        #endif
    }
    else if(param[1] == 2)//DBINFO 9 2
    {
        #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        PlmtCtrl_DumpPlmtMgr(0,TRUE);
        #endif
    }
    else if(param[1] == 3)//DBINFO 9 3
    {
        #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        // Buffer_PlpLastBufferFlush();
        D_PRINTF("[SSLOG] BUFF IDS SIZE :%d\n",
        WBUFFER_ENTRY_COUNT * sizeof(BuffEntry_t) +
        WBUFFER_AU_COUNT * sizeof(uint32_t) +
        BUFFER_HASH_COUNT * sizeof(uint16_t));
        #endif
    }
    else if (param[1] == 4) //DBINFO A 4
    {
        #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        for (uint16_t miniRu = 0; miniRu < (FTL_SLC_RU_CNT * SRU_PER_MINI_CNT); miniRu++)
        {
            Debug_Log(cLogFtl, cLogDebug, ("[BUFF] SlcBadBlk : miniRu|%2d bmp:|0x%8x. remainCnt|%2d. raidPu|%2d \n",
                miniRu,
                gSlcBadBlk[miniRu].bmp,
                gSlcBadBlk[miniRu].remainCnt,
                gSlcBadBlk[miniRu].raidPu ));
        }
        #endif
    }
}
#endif
