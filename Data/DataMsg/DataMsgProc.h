/*
�   **********************************************************
�   (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
�   Confidential.
�   **********************************************************
*/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemAlloc.h"
#include "MessageTypes.h"
#include "Fio.h"
#include "BufMgr.h"
#include "SysTypes.h"
#include "Telemetry.h"
#include "DataMsg.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
#define DATA_MSG_ATTR_NVME_RESET    B_0
#define DATA_MSG_ATTR_PLP           B_1

#define DATA_MAX_REL_FETCH          (10)

#define DATA_TCG_RESV               (1)
#define DATA_TCG_RESV_IDX           (256)// 512/2 + 1

#define DATA_MSG_RAID_RESV          (1)
#define DATA_MAX_CHK_LAA            (HOST_MDTS / CACHE_DEFAULT_SIZE + 1)//reserve 1 for unaligned case
#if(FRC_ENABLE == TRUE)
#define MAX_FRC_POOL                (256)
#endif
#define BADBLK_BMP_CNT              (DMSG_POOL_COUNT + 2)
#define RAIDRECOVERY_BMP_CNT        (DMSG_POOL_COUNT + 3)
#define DUNC_BMP_CNT                (DMSG_POOL_COUNT + 4)
#define DELMCOD_BMP_CNT             (DMSG_POOL_COUNT + 5)

#define LAT_GET_VAL(L)              ((L < U16_MAX) ? L : U16_MAX)

enum
{
    // cData_ReadRoot4K,                 //  0/<read root table
    cData_Read4K,                     //  1/< random read 4K.
    #if (TCG_ENABLE)
    cData_Read4K_Tcg,                 //  2/< Tcg read 4K.
    #endif
    cData_ListRead,                   //  3/< list read.
    // cData_WriteRoot4K,                //  4/<read root table -> update PBA.
    cData_Write4K,                    //  5/<random write 4K.
    cData_ListSetUNC,                 //  6/<list set unc
    cData_CmdCount
};

enum
{
    TCG_START,            // 0
    TCG_ALLOC_RBUFF,      // 1
    TCG_MCOD_INSERT,      // 2
    TCG_MCOD_INSERT_W,    // 3
    TCG_GET_L2P,          // 4
    TCG_END               // 5
};

#if (TCG_ENABLE)
enum
{
    TCG_TYPE_ADMIN = 0,
    TCG_TYPE_HOST,
};
#endif
/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#if _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN
extern HalFwQueueMgr_t* gNvmeFwiaDp0SqMgr[cNvmeFwiaNumberOfDpSq];
extern HalFwQueueMgr_t* gNvmeFwiaDp0CqMgr[cNvmeFwiaNumberOfDpCq];
#else
extern HalFwQueueMgr_t* gNvmeFwiaDp1SqMgr[cNvmeFwiaNumberOfDpSq];
extern HalFwQueueMgr_t* gNvmeFwiaDp1CqMgr[cNvmeFwiaNumberOfDpCq];
#endif

#if _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN
  #define DATA_FWIA_SQID  gNvmeFwiaDp1SqMgr
  #define DATA_FWIA_CQID  gNvmeFwiaDp1CqMgr
  #define DATA_IPCC_SQMGR gDa1IpccSqMgr
  #define DATA_IPCC_CQMGR gDa1IpccCqMgr
  #define DATA_CORE_ID    ((_CLUSTER_ << 2) + _CORE_)
#elif _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN
  #define DATA_FWIA_SQID  gNvmeFwiaDp0SqMgr
  #define DATA_FWIA_CQID  gNvmeFwiaDp0CqMgr
  #define DATA_IPCC_SQMGR gDa0IpccSqMgr
  #define DATA_IPCC_CQMGR gDa0IpccCqMgr
  #define DATA_CORE_ID    ((_CLUSTER_ << 2) + _CORE_)
#endif
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef tDMSG_CMD_STATUS (*DataMsgHandler_t)(MsgData_t*);

typedef struct _DataCMD_t
{
    union
    {
        uint16_t all16;
        struct
        {
            uint16_t opCode   :  3;
            uint16_t msgIdx   :  9;
            uint16_t reserve  :  4;
        };
    };
}DataCMD_t;
COMPILE_ASSERT((sizeof(DataCMD_t) == 2), "DataCMD_t shall be 2 bytes size");

typedef struct
{
    union
    {
        uint64_t all64;
        struct
        {
            uint32_t LaaS;
            uint32_t paaCnt    : 8;
            uint32_t ofst      : 8;
            uint32_t nsId      : 6;
            uint32_t die       : 8;
            uint32_t reserved  : 2;
        };
    };
} DataUNCinfo_t;

#if(DATA_SRS_STATISTICS == TRUE)
typedef struct
{
    uint64_t      HostReadClusterCount; //HostReadClusterCount
    uint64_t      UNCErrCount;          //UNC_Error_in_HostRead_Count
    uint32_t      Closed_F_R_num[256];  //Number_of_Closed_Fail_Read
    uint32_t      Open_F_R_num[256];    //Number_of_Open_Fail_Read
    uint32_t      num_Retry;            //media read error(NAND)
    uint32_t      num_Bad;              //Number og bad sector
} DataStatisticTbl_t;
#endif

typedef struct
{
    DataMsgHandler_t fptr;
    uint32_t         attr;
} DataProcHostMsgTbl_t;

typedef struct
{
    uint16_t hostReqCnt;
    uint16_t hostReleCnt;
    uint16_t dataXferCnt;
    uint16_t mcodReqCnt;
    uint16_t taaReqCnt;
    uint16_t mediaReqCnt;
    uint16_t raidReqCnt;
    uint16_t reqBeCnt[BE_CPU_NUM];
} DataInfo_t;

// Process Get Lbas Status Command
typedef struct
{
    U32 DSLBAL;
    U32 DSLBAH;
    U32 NLB;
    U8  rsvd12;
    U8  Status;
    U8  rsvd15_14[2];
}LbaStatusEntry_t;

typedef struct
{
    U32              NLSD;
    U8               CMPC;
    U8               rsvd7_5[3];
    LbaStatusEntry_t Entry[100];
}GetLbaList_t;
COMPILE_ASSERT(sizeof(GetLbaList_t) < (128*1024), " Lba Status Information Log Entry size shall be 128k");

// Process Lba Status Information Log
typedef struct
{
    uint64_t RSLBAL;                  /// Range Starting LBA (RSLBA):
    uint32_t RNLB;                    /// Range Number of Logical Blocks (RNLB)
    uint32_t rsvd15_12;
}DataLbaRangeDescript_t;

/// @brief NVMe Admin Get Log Page - Lba Status Information (Log Identifier 0Eh)
typedef struct
{
    uint32_t lbaStatusLength;          /// LBA Status Log Page Length (LSLPLEN)
    uint32_t NLSLNE;                   /// Number of LBA Status Log Namespace Elements (NLSLNE):
    uint32_t ESTULB;                   /// Estimate of Unrecoverable Logical Blocks (ESTULB)
    uint16_t rsvd13_12;
    uint16_t LSGC;                     /// LBA Status Generation Counter (LSGC)
                                       /// LBA Status Log Namespace Element List
    uint32_t NEID;                     /// Namespace Element Identifier (NEID)
    uint32_t NLRD;                     /// Number of LBA Range Descriptors (NLRD)
    uint8_t  RATYPE;                   /// Recommended Action Type (RATYPE)
    uint8_t  rsvd_15_9[7];
    DataLbaRangeDescript_t LbaRange[100];  /// LBA Range Descriptor

}DataLogPageLbaStatus_t;
COMPILE_ASSERT(sizeof(DataLogPageLbaStatus_t) < (128*1024), " Lba Status Information Log Entry size shall be 128k");

typedef struct ATTR_PACKED
{
    union{
        uint8_t LatencyMonitorFeatureStatus;
        struct{
            uint8_t LatencyMonitorFeatureEnable : 1; //(default 0x1)
            uint8_t ActiveLatencyMode1 : 1; //Active Latency Config/Active Latency Mode 1 Supported (default 0x1)
            uint8_t ActiveLatencyMeasured : 1; // Active Measured Latency Supported (default 0x1)
            uint8_t rsvd0: 5;
        }LatencyMonitorStatus;
    };
    uint8_t ActiveThresholdA; //in 5ms increments, IO command latency threshold A (default 0x05)
    uint8_t ActiveThresholdB; //in 5ms increments, IO command latency threshold B (default 0x13)
    uint8_t ActiveThresholdC; //in 5ms increments, IO command latency threshold C (default 0x1E)
    uint8_t ActiveThresholdD; //in 5ms increments, IO command latency threshold D (default 0x2E)
    union{
        uint16_t ActiveLatencyConfig;
        struct{
            uint16_t ActiveLatencyConfReadBucket0 : 1;
            uint16_t ActiveLatencyConfWriteBucket0 : 1;
            uint16_t ActiveLatencyConfDeAllocTrimBucket0 : 1;
            uint16_t ActiveLatencyConfReadBucket1 : 1;
            uint16_t ActiveLatencyConfWriteBucket1 : 1;
            uint16_t ActiveLatencyConfDeAllocTrimBucket1 : 1;
            uint16_t ActiveLatencyConfReadBucket2 : 1;
            uint16_t ActiveLatencyConfWriteBucket2 : 1;
            uint16_t ActiveLatencyConfDeAllocTrimBucket2 : 1;
            uint16_t ActiveLatencyConfReadBucket3 : 1;
            uint16_t ActiveLatencyConfWriteBucket3 : 1;
            uint16_t ActiveLatencyConfDeAllocTrimBucket3 : 1;
            uint16_t rsvd1: 4;
        }ActiveConfig;
    };
    uint8_t ActiveLatencyMinimumWindow; //in 100ms increments. If the Active Latency Minimum Window time has not expired and an event that is configure  will not be update. (default 0x0A)

    union{
        uint16_t DebugLogTriggerEnable;
        struct{
            uint16_t DebugLogTriggerReadEnable0 :1;
            uint16_t DebugLogTriggerWriteEnable0 :1;
            uint16_t DebugLogTriggerDeAllocTrimEnable0 :1;
            uint16_t DebugLogTriggerReadEnable1 :1;
            uint16_t DebugLogTriggerWriteEnable1 :1;
            uint16_t DebugLogTriggerDeAllocTrimEnable1 :1;
            uint16_t DebugLogTriggerReadEnable2 :1;
            uint16_t DebugLogTriggerWriteEnable2 :1;
            uint16_t DebugLogTriggerDeAllocTrimEnable2 :1;
            uint16_t DebugLogTriggerReadEnable3 :1;
            uint16_t DebugLogTriggerWriteEnable3 :1;
            uint16_t DebugLogTriggerDeAllocTrimEnable3 :1;
            uint16_t rsvd4 : 4;
        }DebugEnable;
    };
}DataOPCLatencyMon_Feature;
typedef struct ATTR_PACKED
{
    uint32_t ActiveThresholdA; //in 5ms increments, IO command latency threshold A (default 0x05)
    uint32_t ActiveThresholdB; //in 5ms increments, IO command latency threshold B (default 0x13)
    uint32_t ActiveThresholdC; //in 5ms increments, IO command latency threshold C (default 0x1E)
    uint32_t ActiveThresholdD; //in 5ms increments, IO command latency threshold D (default 0x2E)
}DataOPCLatencyMon_ThresholdTick;

enum
{
    cDataRstStepInit = 0,
    cDataRstStepChkMsg,
    cDataRstStepChkXfer,
    cDataRstStepCount,
};

typedef struct TaaLaaUpdBuf_t
{
    uint64_t        taaAdr[4];
    FtlFragPba4B_t  oldPba[4];
    FtlFragPba4B_t  newPba[4];
} TaaLaaUpdBuf_t;
COMPILE_ASSERT((sizeof(TaaLaaUpdBuf_t) == 16 * 4), "shall be 16 * 4 bytes size");

typedef struct TaaReadPba_t
{
    FtlFragPba4B_t  Pba[DATA_MAX_CHK_LAA];  // 4
} TaaReadPba_t;

typedef struct
{
    uint16_t        buffidx[DATA_MAX_CHK_LAA];
    uint16_t        ofst[DATA_MAX_CHK_LAA];
    uint16_t        msbPba[DATA_MAX_CHK_LAA];
    uint16_t        err[DATA_MAX_CHK_LAA];
} BuffHold_t;
#if (DATA_TRACELOG_ENABLE)
typedef struct
{
    uint32_t    CMDID;
    uint32_t    Len;
    uint32_t    nsId;
    uint32_t    LAA;
} TraceLogDataUNCErr_t;

typedef struct
{
    uint32_t    CMDID;
    uint32_t    pba;
    uint32_t    css;
    uint32_t    errBmp;
} TraceLogDataReqErr_t;

typedef struct
{
    uint32_t    CMDID;
    uint32_t    pba;
    uint32_t    Laa;        // Laa+ofst
    uint32_t    RaidGroup;
} TraceLogDataRaidFailErr_t;

typedef struct
{
    uint32_t    CMDID;
    uint32_t    pba;    //DataOut pba = 0
    uint32_t    css;
    uint32_t    RaidGroup;
} TraceLogDataRaidDoneErr_t;

typedef struct
{
    uint32_t    AssertId;    //assert id in func code for debug 0x8X : DataMsgProc, 0x7X : Cache
    uint32_t    Param[3];
} TraceLogDataUnexpectedErr_t;

#endif
/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
extern uint32_t     gDataXfer2Msg[NUMBER_OF_HW_IO_CMD];
extern DataInfo_t   gDataInfo;
#if(FRC_ENABLE == TRUE)
extern uint16_t*    gFrcCounter;
extern uint16_t     gFrcPool;
#endif
extern uint32_t     gDBadBlk[MAX_DATA_UNC_COUNT];
extern uint32_t     gDBadBlkcnt;
extern uint32_t     gDBadBlkHead;
extern uint32_t     gDBadBlkTail;
extern uint64_t     gDUNC[MAX_DATA_UNC_COUNT];
extern uint32_t     gDUNCpba[MAX_DATA_UNC_COUNT];
extern uint32_t     gDUNCcnt;
extern uint32_t     gDUNCHead;
extern uint32_t     gDUNCTail;
extern uint32_t     gDelMcod[MAX_DATA_MSG_COUNT];
extern uint32_t     gDelMcodcnt;
extern uint32_t     gDelMcodHead;
extern uint32_t     gDelMcodTail;
#if(DATA_SRS_STATISTICS == TRUE)
extern DataStatisticTbl_t gDataStatistic;
#endif
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
extern DataOPCLatencyMon_Feature DataLatencyMonitor;
extern DataOPCLatencyMon_LOG DataLatencyMonitorLog;
extern uint64_t Data_SetfeatureTimeStamp;
extern uint64_t Data_GlobalTimeStamp;
#endif
extern TaaLaaUpdBuf_t*  gUncTaaUpdBuf;
extern TaaReadPba_t*    gTaaReadPba;
extern BuffHold_t*      gHoldBufIdx;

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
extern const DataProcHostMsgTbl_t gDataProcHostMsgTable[cMcHostCmdEnd];

#if (FRC_ENABLE == TRUE)
ATTR_ALWAYS_INLINE void     Frc_Decrease(uint32_t pool);
#endif
void     Data_PushBadBlk(FioReq_t* pReq);
void     Data_PopUNC2Lut(uint32_t idx, IpcReadUncInfo_t* pEntry, uint32_t cnt);
void     Data_PushUNC(FioReq_t* pReq, MsgRW_t* pHcmdMsg);
// ATTR_ALWAYS_INLINE void     DecPrpCount(uint32_t cmdCnt);
ATTR_ALWAYS_INLINE void     AddPrpCount(uint32_t cmdCnt);
ATTR_ALWAYS_INLINE Error_t  Data_SendIpccReq(HalFwQueueMgr64B_t* pQueueMgr, void* pMsg, uint32_t size);
ATTR_ALWAYS_INLINE void     Data_ProcMcodReq(void);
ATTR_ALWAYS_INLINE void     Data_ProcNMReq(void);
ATTR_ALWAYS_INLINE void     Data_ProcMiscReq(void);
ATTR_ALWAYS_INLINE void     DataFetch_HostRequest(void);
ATTR_ALWAYS_INLINE void     Data_McodPendingFiber(void);
ATTR_ALWAYS_INLINE void     DataFetch_AdminRequest(void);
ATTR_ALWAYS_INLINE void     Data_TaaRead4K(MsgRW_t *pMsg, uint32_t laa, uint32_t fragId, taaResourceInfo_t *taaInfo);
ATTR_ALWAYS_INLINE void     Data_TaaRead(MsgRW_t *pMsg, uint32_t laa, uint32_t fragId, uint32_t len, taaResourceInfo_t *taaInfo);
ATTR_ALWAYS_INLINE void     Data_ProcPba4K(MsgRW_t* pMsgLocal, uint32_t pba32);
#if (TCG_ENABLE)
ATTR_ALWAYS_INLINE void     Data_TaaRead4K_Tcg(MsgRW_t *pMsg, uint32_t laa, uint32_t fragId, taaResourceInfo_t *taaInfo);
#endif

ATTR_ALWAYS_INLINE void     Data_TaaCpl(void);
ATTR_ALWAYS_INLINE void     Data_TransferDone(void);
ATTR_ALWAYS_INLINE void     Data_IssueHostXferReq(MsgRW_t* pHcmdQ);
ATTR_ALWAYS_INLINE void     Data_ProcMediaReq(uint32_t poolIdx, FioReq_t* pReq);
ATTR_ALWAYS_INLINE void     Data_ProcMediaDone(void);
ATTR_ALWAYS_INLINE void     Data_CheckCoreIdle(void);
ATTR_ALWAYS_INLINE void     Data_ProcL2PDone(void);
ATTR_ALWAYS_INLINE void     Data_ProcUpdateFragId(void);
ATTR_ALWAYS_INLINE void     Data_ProcUpdateL2P(void);
