// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file EngineMsgProc.h
*
* <Header files of Engine Msg Proc >
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemAlloc.h"
#include "MessageTypes.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

#if (LUT_TRACELOG_ENABLE == TRUE)
typedef struct
{
    uint32_t msgCntFree;
    uint32_t relCnt;
    uint32_t taaCnt;
    uint32_t waitmsg;
    uint32_t queueInfoFree;
    uint32_t queueInfoTrim;
    uint32_t jobCntFree;
    uint32_t jobCntWait;
    uint32_t trimCnt;
    uint32_t logQueueFree;
    uint32_t eraseCnt;
} TraceLogShutDownLutError_t;
COMPILE_ASSERT((sizeof(TraceLogShutDownLutError_t) == 4 * 11), "44B only for tBMSG_LIST");

typedef struct
{
    uint32_t stage;
    uint32_t uartSD;
    uint32_t lutSkipDone;
    uint32_t smTrimTag;
    uint32_t shutDownType;
} TraceLogShutDownLutHead_t;
COMPILE_ASSERT((sizeof(TraceLogShutDownLutHead_t) == 4 * 5), "20B only for tBMSG_LIST");

typedef struct
{
    uint32_t stage;
    uint32_t type;
    uint32_t porBlk;
    uint32_t porDie;
    uint32_t porPage;
    uint32_t porPlane;
    uint32_t raidGroup;
    uint32_t endTime;
} TraceLogShutDownLutStage_t;
COMPILE_ASSERT((sizeof(TraceLogShutDownLutStage_t) == 4 * 8), "32B only for tBMSG_LIST");

typedef struct
{
    uint32_t hostCmdId;
    uint32_t type;
    uint32_t nsId;
} TraceLogFormat_t;
COMPILE_ASSERT((sizeof(TraceLogFormat_t) == 4 * 3), "12B only for tBMSG_LIST");

typedef struct
{
    uint32_t nsId;
    uint32_t hostCmdId;
} TraceLogCreateSend_t;
COMPILE_ASSERT((sizeof(TraceLogCreateSend_t) == 4 * 2), "8B only for tBMSG_LIST");
#endif


typedef tFMSG_CMD_STATUS (*LutMsgHandler_t)(LutMsg_t*);
typedef struct
{
    LutMsgHandler_t  fptr;
    uint32_t         attr;
} LutMsgFucTbl_t;

typedef void (*LutReqDoneHandler_t)(FioReq_t*);
#if (PLP_SERVICE_TEST)
// Process Get Lbas Status Command
typedef struct LbaStatusEntry_t{
    U32 DSLBAL;
    U32 DSLBAH;
    U32 NLB;
    U8  rsvd12;
    U8  Status;
    U8  rsvd15_14[2];
}LbaStatusEntry_t;

typedef struct GetLbaList_t{
    U32              NLSD;
    U8               CMPC;
    U8               rsvd7_5[3];
    LbaStatusEntry_t Entry[100];
}GetLbaList_t;
COMPILE_ASSERT(sizeof(GetLbaList_t) < (128*1024), " Lba Status Information Log Entry size shall be 128k");

// Process Lba Status Information Log
typedef struct LbaRangeDescript_t{
    uint64_t RSLBAL;                  /// Range Starting LBA (RSLBA):
    uint32_t RNLB;                    /// Range Number of Logical Blocks (RNLB)
    uint32_t rsvd15_12;
}LutLbaRangeDescript_t;
COMPILE_ASSERT(sizeof(LutLbaRangeDescript_t) == (16), " Lba Range Descripter shall be 16");

typedef struct
{
    uint32_t NEID;                     /// Namespace Element Identifier (NEID)
    uint32_t NLRD;                     /// Number of LBA Range Descriptors (NLRD)
    uint8_t  RATYPE;                   /// Recommended Action Type (RATYPE)
    uint8_t  rsvd_15_9[7];
}LutLbaStatusLogNsElement;
COMPILE_ASSERT(sizeof(LutLbaStatusLogNsElement) == (16), " Lba Ns Element shall be 20");

/// @brief NVMe Admin Get Log Page - Lba Status Information (Log Identifier 0Eh)
typedef struct
{
    uint32_t lbaStatusLength;             /// LBA Status Log Page Length (LSLPLEN)
    uint32_t NLSLNE;                      /// Number of LBA Status Log Namespace Elements (NLSLNE):
    uint32_t ESTULB;                      /// Estimate of Unrecoverable Logical Blocks (ESTULB)
    uint16_t rsvd13_12;
    uint16_t LSGC;                        /// LBA Status Generation Counter (LSGC)

}LutLogPageLbaStatus_t;
COMPILE_ASSERT(sizeof(LutLogPageLbaStatus_t) == (16), " Lba Status Information Log Entry size shall be 128k");
#endif
/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/

extern const LutMsgFucTbl_t gLutProcMsgFuncTable[cLutOpCount];
extern const LutReqDoneHandler_t gLutReqDoneFT[BE_REQ_TYPE_COUNT];
extern const LutReqDoneHandler_t gLutReqErrorFT[BE_REQ_TYPE_COUNT];
