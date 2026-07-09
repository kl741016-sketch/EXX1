/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file  TraceLogBlock.c
//! @brief Nand accesu feature code for TraceLog
//!
//=============================================================================

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "Debug.h"
#include "Cpu.h"
#include "DeviceTypes.h"
#include "MemIo.h"
#include "SysInfoTypes.h"
#include "Fio.h"
#include "BuildCommon.h"
#include "TraceLogBlock.h"
#include "TraceLogSnapshot.h"
#include "SysInfoCommon.h"
#include "MemorySection.h"
#include "FirmwareConfig.h"
#include "ExtraProcessorIpc.h"
#include "TraceLogUtil.h"
#include "SysInfo.h"
#include "SerialFlash.h"
#include "HalSflash.h"
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define TRACELOG_PAGE_PER_BLK    ((uint32_t)(gNfInfo.numWl))
#define TRACELOG_PAA_PER_PL      ((uint32_t)(gNfInfo.numFrag))

#define TRACELOG_DDR_M7_TO_R8_MASK_BIT 0x3FFFFFFF

#define SLOT0             0
#define SLOT1             1

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/


/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
Paa_t gTracePaaBuffer[SI_NAND_MAX_CHANNEL * SI_NAND_MAX_PLANE];

ATTR_ALWAYS_INLINE uint32_t TraceLog_GetlocalQID(uint32_t die)
{
    uint32_t localQID = 0;
    uint32_t idx = BE_CORE_ID(die);

    localQID = cExB0_SqTraceLogNandAccess + idx ;
    
    ASSERT(localQID <= cExB2_SqTraceLogNandAccess);

    return(localQID);
}

ATTR_ALWAYS_INLINE uint32_t TraceLog_ChangePagetoBlockID(uint32_t page)
{
    uint32_t blockID = 0;
    blockID = page / TRACELOG_PAGE_PER_BLK ;
    
    ASSERT(blockID < TRACELOG_MAX_BLOCK_COUNT);

    return(blockID);
}

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/
Paa_t*   gFioPaaBuf;
NfInfo_t gNfInfo;
extern TracelogSnapshot_t*  pTracelogSnapshot;
extern TracelogInfo_t*      pTracelogInfo;
extern tSI_PAYLOAD*         smSysInfoM7;

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Definitions                                                          *
*                                                                                  *
***********************************************************************************/
tSI_RU2BLOCK_TABLE* pTraceLogRu2BlkTable;

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/

DRAM_CODE
void TraceLogBlock_Init(uint32_t initBootMode)
{
    MEM_COPY((void*)&gNfInfo, (void*)FirmwareConfig_GetNfinfoPtr(), sizeof(NfInfo_t));
    
    gFioPaaBuf = DDR_AllocBuffer("gFioPaaBuf", sizeof(Paa_t) * FIO_MAX_REQ_NUM * FIO_MAX_PAA_PER_REQ, 32);
    MEM_CLR((uint8_t *)gFioPaaBuf,             sizeof(Paa_t) * FIO_MAX_REQ_NUM * FIO_MAX_PAA_PER_REQ    );
    MEM_SET((uint8_t *)gFioPaaBuf, BYTE_MASK,  sizeof(Paa_t) * FIO_MAX_REQ_NUM * FIO_MAX_PAA_PER_REQ    );

    pTraceLogRu2BlkTable = (tSI_RU2BLOCK_TABLE *)HW_DDR_M7SLCRMP_ADDR;
    
    // First Boot
    if ((SYSINFO->d.FtlData.d.PorQbtTag == 0) && (SYSINFO->d.FtlData.d.SporPbtTag == 0) && 
        (initBootMode != cInitBootFwUpdated)  && (initBootMode != cInitBootRecovery)    &&
        (initBootMode != cInitBootColdFAMode) && (smSrsVucInfo.operationMode != ADMIN_MODE))
    {
        /*
            first boot
        */
        MEM_CLR((void*)pTracelogInfo, sizeof(TracelogInfo_t));
        
        /* Erase Slot0 Block */
        TraceLogBlock_Erase((uint16_t)pTracelogInfo->eraseReqBlkId, TRUE);

        // Erase Nor
        HalSflash_EraseSector(cSfDeviceIndex0, SFH_TRACE_BYTE, SFH_TRACE_COUNT, 3, SerailFlash_GetDeviceTable());
    }
    else
    {
        Error_t res;
        res = TracelogSnapshot_NorRead();
        
        if (res != cEcNoError)
        {   
            if ((smSrsVucInfo.operationMode != ADMIN_MODE) && (initBootMode != cInitBootColdFAMode))
            {
                MEM_CLR((void *)pTracelogInfo, sizeof(TracelogInfo_t));
                
                // Erase Slot0 First Block
                TraceLogBlock_Erase((uint16_t)pTracelogInfo->eraseReqBlkId, FALSE);
            }
            pTracelogInfo->tracelogNorErrorCnt++;
        }
        else
        {
            /* Erase Block Status Change */
            TraceLogBlock_EraseStatusChg();
        }
    }

    smTraceLogMngInfo.serialNumber = pTracelogInfo->serialNumber;
}

DRAM_CODE
Error_t TraceLogBlock_Erase(U16 index, bool isEraseAll)
{
    MsgReqSq_t  Req;
    uint32_t    ruId;
    Error_t     state = cEcNoError;

    uint16_t pl;
    Paa_t    paa;

    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_Erase SI_PARTITION_TLS0_START=%x / index=%x \n",SI_PARTITION_TLS0_START,index));

    MEM_CLR((void*)&Req, sizeof(MsgReqSq_t));
    
    Req.reqHdr.dw[0]  = Req.reqHdr.dw[1] = 0;
    Req.reqHdr.op     = cReqMediaEraseSlc;
    Req.reqHdr.die    = pTraceLogRu2BlkTable->d.pList[SI_PARTITION_TLS0_START + index].die;
    Req.reqHdr.cpuId  = _CPU_FUNC_;
    Req.reqHdr.auFmt  = 0;
    Req.reqHdr.rid    = (index < SI_PARTITION_TLS0_COUNT) ? 0 : 4;

    paa.all     = 0;
    paa.b.ch    = DIE_TO_CH(Req.reqHdr.die);
    paa.b.ce    = DIE_TO_CE(Req.reqHdr.die);
    paa.b.lun   = DIE_TO_LN(Req.reqHdr.die);
    paa.b.block = pTraceLogRu2BlkTable->d.pList[SI_PARTITION_TLS0_START + index].block;
    paa.b.plane = pTraceLogRu2BlkTable->d.pList[SI_PARTITION_TLS0_START + index].plane;
    ruId        = paa.b.block;

    /* Patition */
    gTracePaaBuffer[0].all = paa.all;

    MEM_COPY(&gFioPaaBuf[Req.reqHdr.rid], &gTracePaaBuffer[0], sizeof(Paa_t));

    if (isEraseAll) Req.sq.cmdIdx = TRACELOG_ERASE_ALL_BLK; 
    else            Req.sq.cmdIdx = index;

    Req.sq.paaCnt     = 1; /* */
    Req.sq.css        = BE_REQ_SLCERASE;  /* */
    Req.sq.flag       = FIO_F_NO_MKERR | FIO_F_MUTE | FIO_F_NO_TRACELOG;   /* */
    Req.sq.paaAddr    = (uint32_t)(&gFioPaaBuf[Req.reqHdr.rid]);
    Req.sq.paaAddr    = Req.sq.paaAddr - (uint32_t)TRACELOG_DDR_M7_TO_R8_REMAP_BIT;

    uint32_t localQID = TraceLog_GetlocalQID((uint32_t)Req.reqHdr.die) ;
    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_Erase localQID=%x / pTraceLogRu2BlkTable->d.pList[%x+%x].die=%x / Req.reqHdr.die=%x / pTraceLogRu2BlkTable->d.pList[%x+%x].block=%x\n",localQID, SI_PARTITION_TLS0_START, index, (uint32_t)pTraceLogRu2BlkTable->d.pList[SI_PARTITION_TLS0_START + index].die,Req.reqHdr.die, SI_PARTITION_TLS0_START, index, (uint32_t)pTraceLogRu2BlkTable->d.pList[SI_PARTITION_TLS0_START + index].block));
    state = TraceLogUtil_SendTraceMsg( localQID, (void*)&Req, sizeof(MsgReqSq_t) );
    
    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_Erase status=%x \n",state));
    ASSERT(state == cEcNoError);

    /* Erase Count up */
    pTracelogInfo->eraseReqBlkId = index;
    pTracelogInfo->blkInfo_SlotState[pTracelogInfo->eraseReqBlkId] = BLOCK_STS_ERASE_IN_PROGRESS;
    if(index < SI_PARTITION_TLS0_COUNT )
    { /* Slot0 */
        pTracelogInfo->eraseReqCnt[SLOT0]++;
    }
    else
    { /* Slot1 */
        pTracelogInfo->eraseReqCnt[SLOT1]++;
    }

    return(state);
}

DRAM_CODE
Error_t TraceLogBlock_Program(uint32_t *wdata, uint32_t size, uint32_t slotNo)
{
    MsgReqSq_t Req;
    uint32_t   index;
    Error_t     state = cEcNoError;

    index = pTracelogInfo->wrProgBlkIdx[slotNo]; /* Write position */
    pTracelogInfo->wrProgReqBlkId = index + (slotNo*SI_PARTITION_TLS0_COUNT);  /* Write Request Block No */

    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_Program Start wdata=%x / size=%x / slotNo=%x / index=%x / *wdata=%x \n",wdata,size,slotNo,index,*(uint32_t*)((uint32_t)wdata | TRACELOG_DDR_M7_TO_R8_REMAP_BIT)));

    //Req//
    MEM_CLR((void*)&Req, sizeof(MsgReqSq_t));

    Req.reqHdr.op        = cReqMediaWriteSlc;
    Req.reqHdr.cpuId     = _CPU_FUNC_;

    Req.sq.css           = BE_REQ_TRACELOG;
    Req.sq.flag          = FIO_F_NO_MKERR | FIO_F_MUTE | FIO_F_NO_TRACELOG;
    Req.sq.paaCnt        = TRACELOG_PAA_PER_PL;
    Req.reqHdr.auFmt     = cMediaAuFmtE2e4KB;
    Req.reqHdr.die       = pTraceLogRu2BlkTable->d.pList[SI_PARTITION_TLS0_START + pTracelogInfo->wrProgReqBlkId].die;
    Req.sq.cmdIdx        = pTracelogInfo->wrBlkPageidx[slotNo];
    Req.reqHdr.rid       = (slotNo > SLOT0) ? 4 : 0;

    Paa_t paa;
    paa.all                = 0;
    paa.b.ch               = DIE_TO_CH(Req.reqHdr.die);
    paa.b.ce               = DIE_TO_CE(Req.reqHdr.die);
    paa.b.lun              = DIE_TO_LN(Req.reqHdr.die);
    paa.b.block            = pTraceLogRu2BlkTable->d.pList[SI_PARTITION_TLS0_START + pTracelogInfo->wrProgReqBlkId].block;
    paa.b.plane            = pTraceLogRu2BlkTable->d.pList[SI_PARTITION_TLS0_START + pTracelogInfo->wrProgReqBlkId].plane;
    paa.b.page             = pTracelogInfo->wrBlkPageidx[slotNo];

    // one page
    for (uint8_t paaIdx = 0 ; paaIdx < TRACELOG_PAA_PER_PL ; paaIdx++)
    {
        gFioPaaBuf[Req.reqHdr.rid + paaIdx].all = paa.all;
    }

    Req.sq.paaAddr = (uint64_t)((uint32_t)&gFioPaaBuf[Req.reqHdr.rid] - (uint32_t)TRACELOG_DDR_M7_TO_R8_REMAP_BIT);
    Req.sq.bufAddr = (uint64_t)((uint32_t)wdata >> SSD_ADDR_SHIFT);

    uint32_t localQID = TraceLog_GetlocalQID((uint32_t)Req.reqHdr.die) ;
    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_Program localQID=%x \n",localQID));

    state = TraceLogUtil_SendTraceMsg( localQID, (void*)&Req, sizeof(MsgReqSq_t) );
    
    if( state == cEcNoError )
    {
        if( pTracelogInfo->wrBlkPageidx[slotNo] == 0 )
        {
            /* Block Status Change -- program Block */
            pTracelogInfo->blkInfo_SlotState[pTracelogInfo->wrProgReqBlkId] = BLOCK_STS_PROGRAM_IN_PROGRESS;
        }

        /* Program Count Up */
        pTracelogInfo->wrProgReqCnt[slotNo]++;

        uint32_t BlocMaxCnt = SI_PARTITION_TLS0_COUNT;
        if( slotNo != 0)
        {
            BlocMaxCnt = SI_PARTITION_TLS1_COUNT;
        }

        /* Page Index Count up */
        pTracelogInfo->wrBlkPageidx[slotNo]++;
        if (pTracelogInfo->wrBlkPageidx[slotNo] == TRACELOG_PAGE_PER_BLK)
        {
            /* Page Index Clear = First Page (=0) */
            pTracelogInfo->wrBlkPageidx[slotNo] = 0;
            
            /* Block Index Count up */
            pTracelogInfo->wrProgBlkIdx[slotNo]++;
            if( pTracelogInfo->wrProgBlkIdx[slotNo] >= BlocMaxCnt )
            {
                /* Block Index Clear = First Block (=0) */
                pTracelogInfo->wrProgBlkIdx[slotNo] = 0;
            }
            uint32_t BlkIdxLoop = 0;
            /* Block Status Check */
            while(pTracelogInfo->blkInfo_SlotState[(pTracelogInfo->wrProgBlkIdx[slotNo])+(slotNo * SI_PARTITION_TLS0_COUNT)] != BLOCK_STS_ERASE_COMPLETED)
            { /* Erase Block */
                /* Next Block */
                pTracelogInfo->wrProgBlkIdx[slotNo]++;
                if (pTracelogInfo->wrProgBlkIdx[slotNo] == BlocMaxCnt ) 
                { /* Max Block */
                    /* Block Index  = First Block (=0) */
                    pTracelogInfo->wrProgBlkIdx[slotNo] = 0;
                    BlkIdxLoop++;
                    if( BlkIdxLoop > 1)
                    { /* Erase Block not found. */
                        break;
                    }
                }
            }
        }
    }
    else
    { /* Send Error */
        state = cEcError;
    }

    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_Program End state=%x \n",state));

    return(state);
}

DRAM_CODE 
Error_t TraceLogBlock_Read(uint32_t page , uint32_t *rbuf)
{
    uint32_t   dest, size;
    MsgReqSq_t Req;
    Error_t    state = cEcNoError;

    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_Read Start page=%x / rbuf=%x / *rbuf=%x \n",page,rbuf,*((uint32_t*)(((uint32_t)rbuf) | 0x40000000))));

    pTracelogInfo->readReqBlkId = TraceLog_ChangePagetoBlockID(page);

    //Req//
    MEM_CLR((void*)&Req, sizeof(MsgReqSq_t));   

    Req.reqHdr.op             = cReqMediaReadSlc;
    Req.reqHdr.cpuId          = (_CPU_FUNC_);
    Req.reqHdr.readFlowCtrl   = cXferFwll;

    Req.sq.css                = BE_REQ_TRACELOG;
    Req.sq.flag               = FIO_F_NO_MKERR | FIO_F_MUTE | FIO_F_NO_TRACELOG;
    Req.sq.paaCnt             = TRACELOG_PAA_PER_PL;
    Req.reqHdr.auFmt          = cMediaAuFmtE2e4KB;
    Req.reqHdr.die            = pTraceLogRu2BlkTable->d.pList[SI_PARTITION_TLS0_START + pTracelogInfo->readReqBlkId].die;
    Req.sq.cmdIdx             = page%TRACELOG_PAGE_PER_BLK;/***/
    Req.reqHdr.rid            = (pTracelogInfo->readReqBlkId < SI_PARTITION_TLS0_COUNT) ? 0 : 1;

    Paa_t paa;
    paa.all                     = 0;
    paa.b.ch                    = DIE_TO_CH(Req.reqHdr.die);
    paa.b.ce                    = DIE_TO_CE(Req.reqHdr.die);
    paa.b.lun                   = DIE_TO_LN(Req.reqHdr.die);
    paa.b.block                 = pTraceLogRu2BlkTable->d.pList[SI_PARTITION_TLS0_START + pTracelogInfo->readReqBlkId].block;
    paa.b.plane                 = pTraceLogRu2BlkTable->d.pList[SI_PARTITION_TLS0_START + pTracelogInfo->readReqBlkId].plane;
    paa.b.page                  = page%TRACELOG_PAGE_PER_BLK;/***/

    // one page
    #if 0
    for (uint8_t paaIdx = 0; paaIdx < TRACELOG_PAA_PER_PL ; paaIdx++)
    {
        gFioPaaBuf[FIO_GET_BUF_IDX(Req.reqHdr.rid) + paaIdx].all = paa.all;
    }
    #endif

    size = Req.sq.paaCnt * gNfInfo.sizeFrag;
    dest = (uint32_t)rbuf;

    Req.sq.paaAddr = paa.all;
    Req.sq.bufAddr = (dest >> SSD_ADDR_SHIFT);
    
    uint32_t localQID = TraceLog_GetlocalQID((uint32_t)Req.reqHdr.die) ;
    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_Read localQID=%x \n",localQID));
    state = TraceLogUtil_SendTraceMsg( localQID, (void*)&Req, sizeof(MsgReqSq_t) );

    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_Read End state=%x \n",state));

   return(state);

}

DRAM_CODE 
Error_t TraceLogBlock_EraseFinish(const MsgReqCq_t* cqMsg)
{
    Error_t  state = cEcNoError;
    uint32_t index = 0;
    uint32_t slotNo;

    Debug_Log(cLogTraceLog, cLogInfo, ("[TR] B_EraseFin Start cmd=%x - result=%x \n", cqMsg->reqHdr.op, cqMsg->error));

    
    pTracelogInfo->eraseDoneBlkId = pTracelogInfo->eraseReqBlkId;
    pTracelogInfo->blkInfo_SlotState[pTracelogInfo->eraseDoneBlkId] = BLOCK_STS_ERASE_COMPLETED;

    slotNo = SLOT0;
    if(pTracelogInfo->eraseDoneBlkId >= SI_PARTITION_TLS0_COUNT)
    {
        slotNo = SLOT1;
    }

    if( TRACELOG_CHK_ERROR_BMP(slotNo,CHK_BAD_BLOCK_STS_BIT) == 0)
    { /* Block Status OK */
        if( cqMsg->error != 0)
        { /* ERROR */
            /* BAD Block Status SET */
            pTracelogInfo->blkInfo_SlotState[pTracelogInfo->eraseDoneBlkId] = BLOCK_STS_BADBLOCK;
            pTracelogInfo->eraseErrCnt[slotNo]++;

            if( TraceLogBlock_EraseStatusCheck(slotNo) != cEcNoError)
            {/* ALL Bad Block SET */
                TRACELOG_SET_ERROR_BMP(slotNo,CHK_BAD_BLOCK_STS_BIT);
                state = cEcOutOfResources;
            }
            else
            { /* NEXT Erase */
                pTracelogInfo->eraseReqBlkId++;
                if(pTracelogInfo->eraseDoneBlkId < SI_PARTITION_TLS0_COUNT )
                {
                    if(pTracelogInfo->eraseReqBlkId >= SI_PARTITION_TLS0_COUNT)
                    {
                        pTracelogInfo->eraseReqBlkId = 0;
                    }
                }
                else
                {
                    if(pTracelogInfo->eraseReqBlkId >= (SI_PARTITION_TLS0_COUNT + SI_PARTITION_TLS1_COUNT))
                    {
                        pTracelogInfo->eraseReqBlkId = SI_PARTITION_TLS0_COUNT;
                    }
                }
                /* Call Next Erase */
                Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_EraseFin Erase ERROR=%x - eraseDoneBlkId=%x - eraseReqBlkId =%x \n", cqMsg->error, pTracelogInfo->eraseDoneBlkId, pTracelogInfo->eraseReqBlkId));
                TraceLogBlock_Erase((uint16_t)pTracelogInfo->eraseReqBlkId, FALSE);
            }
        }
        else
        {
            //Erase All Blk
            if (cqMsg->rsvd == TRACELOG_ERASE_ALL_BLK)
            {
                if (pTracelogInfo->eraseDoneBlkId < (TRACELOG_MAX_BLOCK_COUNT - 1))
                {
                    if(pTracelogInfo->eraseDoneBlkId == SI_PARTITION_TLS0_COUNT)
                    {
                        Debug_Log(cLogTraceLog, cLogInfo, ("[TR] Erase Slot0 Blks Finish\n"));
                    }
                    
                    pTracelogInfo->eraseReqBlkId++;
                    TraceLogBlock_Erase((uint16_t)pTracelogInfo->eraseReqBlkId, TRUE);
                }
                return state;
            }
        }
    }

    /* First Boot   After completion of Slot0, process Slot1 */ 
    if( TRACELOG_CHK_ERROR_BMP(SLOT1,CHK_BAD_BLOCK_STS_BIT) == 0 )
    { /* Slot1 Block Status OK */
        if(pTracelogInfo->eraseDoneBlkId < SI_PARTITION_TLS0_COUNT )
        {
            uint32_t i ;
            uint32_t flg = 0xFF;
            uint32_t maxCnt = SI_PARTITION_TLS0_COUNT + SI_PARTITION_TLS1_COUNT;

            for( i = SI_PARTITION_TLS0_COUNT ; i < maxCnt ; i++)
            {
                if( (pTracelogInfo->blkInfo_SlotState[i] == BLOCK_STS_ERASE_IN_PROGRESS) || (pTracelogInfo->blkInfo_SlotState[i] == BLOCK_STS_ERASE_COMPLETED) )
                { /* Erase Block Check On */
                    flg = i;
                }
            }
            if( flg == 0xFF )
            {/* Call Next Erase */
                Debug_Log(cLogTraceLog, cLogInfo, ("[TR] B_EraseFin Slot1 Erase Start\n"));
                TraceLogBlock_Erase((uint16_t)SI_PARTITION_TLS0_COUNT, FALSE);
            }
        }
    }
    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_EraseFin End state=%x \n", state));

    return(state);
}

DRAM_CODE 
Error_t TraceLogBlock_ProgramFinish(const MsgReqCq_t* cqMsg)
{
    Error_t     state = cEcNoError;
    uint32_t index = 0;
    uint32_t slotNo = 0;

    Debug_Log(cLogTraceLog, cLogInfo, ("[TR] B_ProgramFin Start cmd=%x - result=%x \n", cqMsg->reqHdr.op, cqMsg->error));

    
    if(pTracelogInfo->wrProgReqBlkId >= SI_PARTITION_TLS0_COUNT )
    {
        slotNo = 1;
    }

    /* Program Block State Change */
    if( (pTracelogInfo->wrBlkPageidx[slotNo] == 0) && ((pTracelogInfo->wrProgReqCnt[slotNo] % TRACELOG_PAGE_PER_BLK) == 0) )
    { /* Block Program End */
        pTracelogInfo->blkInfo_SlotState[pTracelogInfo->wrProgReqBlkId] = BLOCK_STS_PROGRAM_COMPLETED;
    }
    
    if( cqMsg->error != 0)
    { /* ERROR */
        pTracelogInfo->wrProgErrCnt[slotNo]++;
        Debug_Log(cLogTraceLog, cLogError, ("[TR] B_ProgramFin Write ERROR=%x wrProgReqBlkId=%x \n", cqMsg->error, pTracelogInfo->wrProgReqBlkId));
    }

    /* First Page Program Fine */
    if( pTracelogInfo->wrBlkPageidx[slotNo] == 1 )
    { /* First Page Write */
        uint32_t flg = 0xFF;
        uint32_t i = 0 ;
        uint32_t maxCnt = SI_PARTITION_TLS0_COUNT;

        if( slotNo == SLOT1 )
        {
            i = SI_PARTITION_TLS0_COUNT;
            maxCnt = SI_PARTITION_TLS0_COUNT + SI_PARTITION_TLS1_COUNT;
        }
        
        /* Block Status Check */
        for( ; i < maxCnt ; i++)
        {
            if( (pTracelogInfo->blkInfo_SlotState[i] == BLOCK_STS_ERASE_IN_PROGRESS) || (pTracelogInfo->blkInfo_SlotState[i] == BLOCK_STS_ERASE_COMPLETED) )
            { /* Erase Block Check On */
                flg = i;
            }
        }
        
        /* Erase Block None */
        if( flg == 0xFF )
        { /* Prior Erase */
            uint16_t eraseIdx = pTracelogInfo->wrProgReqBlkId + 1 ;
            Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ProgramFin Next Block Erase Info  slotNo=%x - eraseIdx=%x - pTracelogInfo->wrProgReqBlkId=%x \n", slotNo, eraseIdx, pTracelogInfo->wrProgReqBlkId));
            if( slotNo == SLOT1 )
            {
                maxCnt = SI_PARTITION_TLS0_COUNT + SI_PARTITION_TLS1_COUNT;
                if( eraseIdx >= maxCnt )
                {
                    eraseIdx = SI_PARTITION_TLS0_COUNT ;
                }
            }
            else
            {
                maxCnt = SI_PARTITION_TLS0_COUNT;
                if( eraseIdx >= maxCnt )
                {
                    eraseIdx = 0 ;
                }
            }
            
            /* Block Status Chack */
            uint32_t loopmaxCnt = maxCnt;
            uint32_t loopCnt ;
            for(loopCnt = 0 ; loopCnt < loopmaxCnt ; loopCnt++)
            {
                if( pTracelogInfo->blkInfo_SlotState[eraseIdx] != BLOCK_STS_BADBLOCK )
                { /* Erase Block Check On */
                    break;
                }
                
                /* Erase Index Up */
                eraseIdx++;
                if( eraseIdx >= maxCnt )
                { /* eraseIdx Max Over */
                    eraseIdx = 0 ;
                    if( slotNo == SLOT1 )
                    {
                        eraseIdx = SI_PARTITION_TLS0_COUNT ;
                    }
                }
            }
            
            Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ProgramFin Next Block Erase Start eraseIdx=%d \n",eraseIdx));
            
            if(loopCnt < maxCnt)
            { /* OK */
                TraceLogBlock_Erase(eraseIdx, FALSE);
            }
            else
            { /* na = Error */
                TRACELOG_SET_ERROR_BMP(slotNo,CHK_BAD_BLOCK_STS_BIT); /* ALL Bad Block */
            }
        }
    }
    
    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ProgramFin End state=%x \n", state));

    return(state);
}

DRAM_CODE 
Error_t TraceLogBlock_ReadFinish(const MsgReqCq_t* cqMsg)
{
    Error_t     state = cEcNoError;
    uint32_t index = 0;
    uint32_t slotNo = 0;

    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ReadFin Start cmd=%x - result=%x \n", cqMsg->reqHdr.op, cqMsg->reqHdr.status));

    
    if( cqMsg->reqHdr.status != 0)
    {
        if(pTracelogInfo->readReqBlkId < SI_PARTITION_TLS0_COUNT )
        { /* Slot0 */
            pTracelogInfo->readErrCnt[SLOT0]++;
        }
        else
        { /* Slot1 */
            pTracelogInfo->readErrCnt[SLOT1]++;
        }
        Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ReadFin Read ERROR=%x readReqBlkId=%x \n", cqMsg->reqHdr.status, pTracelogInfo->readReqBlkId));
    }
    
    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ReadFin End state=%x \n", state));

    return(state);
}

DRAM_CODE 
void TraceLogBlock_EraseStatusChg(void)
{
    Error_t     state = cEcNoError;
    uint32_t index = 0;

    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ErStChg Start \n"));

    uint32_t i ;
    uint32_t maxCnt;
    uint32_t flg = 0;

    /* Slot0 */
    maxCnt = SI_PARTITION_TLS0_COUNT;
    for( i = 0 ; i < maxCnt ; i++)
    {
        if( pTracelogInfo->blkInfo_SlotState[i] == BLOCK_STS_ERASE_IN_PROGRESS )
        { /* Erase Block Status Off */
            pTracelogInfo->blkInfo_SlotState[i] = BLOCK_STS_UNUSED;
            if( flg == 0 )
            { /* First Erase Request */
                /* Slot0 Erase Request */
                TraceLogBlock_Erase((uint16_t)i, FALSE);
                if ( i == 0 )
                {
                    pTracelogInfo->wrProgBlkIdx[SLOT0] = SI_PARTITION_TLS0_COUNT -1 ;
                }
                else
                {
                    pTracelogInfo->wrProgBlkIdx[SLOT0] = i - 1 ;
                }
                flg = 1;
                Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ErStChg Slot0 Erase Request [%x]\n", i));
            }
            Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ErStChg Slot0 blkInfo_SlotState[%x]\n", i));
        }
    }

    /* Slot1 */
    maxCnt = SI_PARTITION_TLS0_COUNT + SI_PARTITION_TLS1_COUNT;
    for( i = SI_PARTITION_TLS0_COUNT ; i < maxCnt ; i++)
    {
        if( pTracelogInfo->blkInfo_SlotState[i] == BLOCK_STS_ERASE_IN_PROGRESS )
        { /* Erase Block Status Off */
            pTracelogInfo->blkInfo_SlotState[i] = BLOCK_STS_UNUSED;
            if( flg == 0)
            { /* First Erase Request */
                TraceLogBlock_Erase((uint16_t)i, FALSE);
                if ( i == SI_PARTITION_TLS0_COUNT )
                {
                    pTracelogInfo->wrProgBlkIdx[SLOT1] = (SI_PARTITION_TLS0_COUNT + SI_PARTITION_TLS1_COUNT) -1 ;
                }
                else
                {
                    pTracelogInfo->wrProgBlkIdx[SLOT1] = i - 1 ;
                }
                flg = 1;
                Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ErStChg Slot1 Erase Request [%x]\n", i));
            }
            Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ErStChg Slot1 blkInfo_SlotState[%x]\n", i));
        }
    }

    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ErStChg End \n"));

    return;
}

DRAM_CODE 
Error_t TraceLogBlock_EraseStatusCheck(uint32_t slotNo)
{
    Error_t  state = cEcNoError;
    uint32_t index = 0;

    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ErStCheck Start \n"));

    uint32_t i ;
    uint32_t maxCnt;
    uint32_t flg = 0;

    /* Slot0 */
    if( slotNo == SLOT0 )
    { /* SLOT0 */
        maxCnt = SI_PARTITION_TLS0_COUNT;
        i = 0 ;
    }
    else
    { /* SLOT1 */
        maxCnt = SI_PARTITION_TLS0_COUNT + SI_PARTITION_TLS1_COUNT;
        i = SI_PARTITION_TLS0_COUNT;
    }

    for( ; i < maxCnt ; i++)
    {
        if( pTracelogInfo->blkInfo_SlotState[i] != BLOCK_STS_BADBLOCK )
        { /* Erase Block Status OK */
            flg = 1;
            Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ErStCheck Slot%d blkInfo_SlotState[%x] = OK \n", slotNo, i));
        }
    }

    if( flg == 0)
    { /* ALL Bad Block */
        state = cEcError;
    }
    
    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] B_ErStCheck End \n"));

    return(state);
}

DRAM_CODE
void TraceLogBlock_IncrementProgRejectCnt(uint32_t slotNo)
{
    pTracelogInfo->wrProgRejectCnt[slotNo]++;
}
