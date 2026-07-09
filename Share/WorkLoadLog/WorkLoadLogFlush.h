/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

/***********************************************************************************
*                                                                                  *
* Include files                                                        *
*                                                                                  *
***********************************************************************************/
#include "SysInfoTypes.h"
#include "WorkLoadLogRecord.h"

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
//WLL Proccess NAND Status
#define WLL_WRITE_START         (0x00)
#define WLL_READ_START          (0x01)
#define WLL_NM_WRITE            (0x02)
#define WLL_PP_WRITE            (0x03)
#define WLL_ERASE_ALL           (0xFF00)
#define WLL_ERASE_ALL_END       (0xFFFF)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef struct 
{
    uint8_t     badBlk[WLL_MAX_BAD_BLK_COUNT];

    // Buffer
    uint8_t*    wrBuf;
    uint8_t*    rdBuf;
    uint8_t*    dumpBuf;
    uint8_t*    waitBuf;

    // Write handle
    uint32_t    wrDoneBlkIdx;
    uint32_t    wrDoneBlkCnt;
    uint32_t    wrDonePage;
    uint32_t    wrWaitCnt;
    uint32_t    wrPorcBuf;
    uint32_t    wrProcFlag;

    // Read handle
    uint32_t    rdDoneBlkIdx;
    uint32_t    rdPageOffset;
    uint32_t    rdStepPage;
    uint32_t    rdDonePage;
    uint32_t    rdSendRqCnt;
    uint32_t    rdComRqCnt;
    uint32_t    rdNumPage;

    // Erase handle
    uint32_t    eraseBmp;
    uint16_t     eraseAllEnd;
    uint8_t     eraseDoneBlkId;
    uint8_t     close;

}WLLInfo_t;

typedef struct
{
    uint32_t    startBlk;
    uint32_t    startPage;
    uint32_t    numPage;
}WLLReadInfo_t;

extern WLLInfo_t gWLLInfo;
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
void WorkLoadLogFlush_ProcNand      (uint8_t mode, uint32_t bufAddr, uint8_t flag, WLLReadInfo_t* pWllRdInfo);
void WorkLoadLogFlush_NandReadInit  (uint32_t bufAddr, WLLReadInfo_t* pWllRdInfo);
void WorkLoadLogFlush_TeleRead      (uint32_t offset, uint32_t bufAddr);
void WorkLoadLogFlush_NandWrite     (uint32_t buf, uint8_t flag);
void WorkLoadLogFlush_ProcWait      (uint32_t pBuf, uint8_t flag);
void WorkLoadLogFlush_DumpBuf       (uint8_t entryId);
void WorkLoadLogFlush_TeleReadFirst (uint32_t bufAddr);
void WorkLoadLogFlush_NandErase     (bool isEarseAll);
void WorkLoadLogFlush_EraseAll      (void);
void WorkLoadLogFlush_OneTimeInit   (void);
void WorkLoadLogFlush_NandRead      (void);
void WorkLoadLogFlush_DumpInfo      (void);

