/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*
* @file TraceLogBlock.h
*
* <Header files of TraceLogBlock>
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "TraceLog.h"
#include "SysInfoTypes.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
/* Block State */
#define BLOCK_STS_UNUSED 0x00
#define BLOCK_STS_ERASE_IN_PROGRESS   0x01
#define BLOCK_STS_ERASE_COMPLETED     0x02
#define BLOCK_STS_PROGRAM_IN_PROGRESS 0x03
#define BLOCK_STS_PROGRAM_COMPLETED   0x04
#define BLOCK_STS_BADBLOCK            0xFF

#define CHK_BAD_BLOCK_STS_BIT         0x00

#define TRACELOG_ERASE_ALL_BLK       (0xFFFF)
#define TRACELOG_MAX_BLOCK_COUNT     (SI_PARTITION_TLS0_COUNT + SI_PARTITION_TLS1_COUNT)

#define TRACELOG_SET_ERROR_BMP(C,S) BIT_SET(pTracelogInfo->tracelogErrorFlg[C],BIT(S))
#define TRACELOG_CHK_ERROR_BMP(C,S) (pTracelogInfo->tracelogErrorFlg[C] & BIT(S))


/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef struct 
{
   /* Block State
          0x00 -- Unused
          0x01 -- Erase Requesting
          0x02 -- Erase completed
          0x03 -- Write in progress
          0x04 -- Write completed
          0xFF -- Bad Block
    */
    uint8_t     blkInfo_SlotState[SI_PARTITION_TLS0_COUNT+SI_PARTITION_TLS1_COUNT]; /* SI_PARTITION_TLS0_COUNT == 8 + SI_PARTITION_TLS1_COUNT == 4 */

    /* Erase handle [0] -- Slot0 / [1] -- Slot1 */
    uint16_t   eraseReqBlkId;  /* Erase Request Block No */
    uint16_t   eraseDoneBlkId; /* Erase Fine Block No */
    uint32_t   eraseReqCnt[TRACELOG_NUM_OF_SLOT];
    uint32_t   eraseErrCnt[TRACELOG_NUM_OF_SLOT];

    /* Write handle  [0] -- Slot0 / [1] -- Slot1 */
    uint32_t   wrProgReqBlkId;      /* Write Request Block No */
    uint32_t   wrProgBlkIdx[TRACELOG_NUM_OF_SLOT];     /* Active Block */
    uint32_t   wrBlkPageidx[TRACELOG_NUM_OF_SLOT];     /* Page Index */
    uint32_t   wrProgReqCnt[TRACELOG_NUM_OF_SLOT];
    uint32_t   wrProgErrCnt[TRACELOG_NUM_OF_SLOT];
    uint32_t   wrProgRejectCnt[TRACELOG_NUM_OF_SLOT];

    /* Read handle  [0] -- Slot0 / [1] -- Slot1 */
    uint32_t   readReqBlkId;  /* Read Request Block No */
    uint32_t   readReqCnt[TRACELOG_NUM_OF_SLOT];
    uint32_t   readErrCnt[TRACELOG_NUM_OF_SLOT];

    uint32_t   serialNumber;              /* SerialNumber for Program */
    
    uint16_t   tracelogNorErrorCnt;                     /* TraceLog Nor Read ERROR Count */
    uint8_t    tracelogErrorFlg[TRACELOG_NUM_OF_SLOT];  /* TraceLog ERROR Bit Map */
    /* Slot Common
       Bit 0 --- ALL Bat Block Error 
    */
}TracelogInfo_t;
COMPILE_ASSERT((sizeof(TracelogInfo_t) == 104), "shall be 104 bytes size");

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

/**
    @brief  Tracelog Nand Infomation Initialize

    @details
            - NAND Infomation Initialize

    @param[in]  none

    @return     none
**/
DRAM_CODE void TraceLogBlock_Init(uint32_t initBootMode);

/**
    @brief  Tracelog Nand Erase

    @details
            - NAND Erase

    @param[in]  U16 index : Erase Block Numbrt (0-11)

    @return     Error_t : 0:Normal other:Error
**/
DRAM_CODE Error_t TraceLogBlock_Erase(U16 index, bool isEraseAll);

/**
    @brief Tracelog NAND write.

    @param[in] U32 wdata : Write Data address
    @param[in] U32 size  : Write Data size
    @param[in] U32 slotNo: Write Slot No.(0 or 1)

    @return     Error_t : 0:Normal other:Error
**/
DRAM_CODE Error_t TraceLogBlock_Program(uint32_t *wdata, uint32_t size, uint32_t slotNo);

/**
    @brief Tracelog NAND read.

    @param[in] U32 rbuf : Read Data set address
    @param[in] U32 page : Read Page

    @return     Error_t : 0:Normal other:Error
**/
DRAM_CODE 
Error_t TraceLogBlock_Read(uint32_t page , uint32_t *rbuf);

/**
    @brief  Tracelog Nand Block Erase Response Process

    @details
            - NAND Block Management

    @param[in]  MsgReqCq_t* cqMsg : responce Infomation

    @return     Error_t : 0:Normal other:Error
**/
DRAM_CODE Error_t TraceLogBlock_EraseFinish(const MsgReqCq_t* cqMsg);

/**
    @brief  Tracelog Nand Block Program Response Process

    @details
            - NAND Block Management

    @param[in]  MsgReqCq_t* cqMsg : responce Infomation

    @return     Error_t : 0:Normal other:Error
**/
DRAM_CODE Error_t TraceLogBlock_ProgramFinish(const MsgReqCq_t* cqMsg);

/**
    @brief  Tracelog Nand Block Read Response Process

    @details
            - NAND Block Management

    @param[in]  MsgReqCq_t* cqMsg : responce Infomation

    @return     Error_t : 0:Normal other:Error
**/
DRAM_CODE Error_t TraceLogBlock_ReadFinish(const MsgReqCq_t *cqMsg);

/**
    @brief Tracelog Erase Block Status Change.

    @details
- NAND Infomation Initialize (Erase Block Status change)

    @param[in]  none

    @return     none
**/
DRAM_CODE void TraceLogBlock_EraseStatusChg(void);

/**
    @brief Tracelog Erase Block Status Check.

    @details
- NAND Infomation Block Status check

    @param[in]  uint32_t slotNo : SlotNo( 0 or 1)

    @return     Error_t : 0:Normal other:Error
**/
DRAM_CODE Error_t TraceLogBlock_EraseStatusCheck(uint32_t slotNo);

/**
    @brief increment Program reject count.

    @details

    @param[in] uint32_t slotNo: Write Slot No.(0 or 1)

    @return    void
**/
DRAM_CODE void TraceLogBlock_IncrementProgRejectCnt(uint32_t slotNo);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
