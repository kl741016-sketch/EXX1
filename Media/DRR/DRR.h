/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

// ============================================================================
//!
//! @file   DeficitRoundRobin.h
//! @brief  Deficit Round Robin header file
//!
//=============================================================================

#pragma once
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "FclFio.h"
#include "Fio.h"
#include "ReadRetry.h"

#if (MEDIA_DRR_ENABLE)
// ----------------------------------------------------------------------------
//  Constant definitions:
// ----------------------------------------------------------------------------
#define SCHED_BE_CPU_NUM                (_MEDI_CORES_)

// OP Command Actual Time
#define DRR_READ_VT                     (50u)
#define DRR_WRITE_VT                    (1787u)
#define DRR_ERASE_VT                    (10000u)

// DRR Queue Size
#define DRR_QUEUE_COUNT                 (NUMBER_OF_FW_IO_QUEUE + 1u) // +1 for write or other internal read FIFO
#define DRR_QUEUE_DEPT                  (64u)
#define DRR_FIO_OFST(M)                 (((FioJob_t*)(M))->fid)
#define DRR_OFST_MSG(O)                 ((FioJob_t*)((O >= FIO_MAX_JOB_NUM) ? &pRRJobBuf[(O - FIO_MAX_JOB_NUM)]: &gFioJobBuf[O]))

//Bitmap Group 0 => 0-31
//Bitmap Group 1 => 32-63
//Bitmap Group 2 => 64-95
//Bitmap Group 3 => 96-127
//Bitmap Group 4 => 128   (Write/Erase/Internal Nand CMD)
#define DRR_WRITE_Q_IDX                 (DRR_QUEUE_COUNT - 1u)
#define DRR_WRITE_Q_GROUP_IDX           (4u)

#define DRR_GRP_CNT                     ((DRR_QUEUE_COUNT >> 5u) + 1u)

#define DRR_DOMAIN_FIFO_SIZE            (2u)

// ----------------------------------------------------------------------------
//  Macros definitions:
// ----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef enum
{
    DRR_DOMAIN_0 = 0u,
    DRR_DOMAIN_1,
    DRR_DOMAIN_2,
    DRR_DOMAIN_3,
    DRR_DOMAIN_COUNT
} mDrrDomain_e;


typedef struct _DrrJob_t
{
    struct _DrrJob_t* pNext;
    FioJob_t*         fioJob;
} DrrJob_t; // 8 byte


typedef struct
{
    FioJob_t*   head;
    FioJob_t*   tail;
} DrrFifo_t; // 8 byte

typedef struct
{
    uint16_t   head;
    uint16_t   tail;
} DrrFio_t; // 4 Bytes

typedef struct
{
    DrrFio_t    queueFifo[DRR_QUEUE_COUNT]; // 129 * 4 = 516
    uint32_t    dieJobCnt;
} DrrDieQueueInfo_t; // 516 + 4 = 520 byte

typedef struct
{
    FioJob_t*   head[DRR_DOMAIN_COUNT];
    FioJob_t*   tail[DRR_DOMAIN_COUNT];
    uint32_t    vt[DRR_DOMAIN_COUNT];
    uint8_t     jobCnt[DRR_DOMAIN_COUNT];
    uint8_t     currQueue[DRR_DOMAIN_COUNT];
} DrrDieDomainInfo_t; // 12 * 4 + 2 * 4 = 56 byte

typedef struct
{
    //Bitmap Group 0 => 0-31
    //Bitmap Group 1 => 32-63
    //Bitmap Group 2 => 64-95
    //Bitmap Group 3 => 96-127
    //Bitmap Group 4 => 128  (Write/Erase/Internal Nand CMD)
    uint32_t    queueBmp[DRR_GRP_CNT];               // set bit up when queue is not empty
} DrrDieQueueBmp_t; // 16 bytes

typedef struct
{
    uint16_t   maxVtCredit;
    uint8_t    weight;
    uint8_t    suspendEnable;
} DrrDomainCfg_t;

typedef struct
{
    uint32_t SchedulingDomain:2;        ///< Scheduling Domain [01:00]
    uint32_t reserved2:5;               ///< Reserved [06:02]
    uint32_t SuspendEnable:1;           ///< Suspend Enable [07]
    uint32_t Weight:8;                  ///< Weight: 0's based value [15:08]
    uint32_t MaximumVirtualCredit:16;   ///< Maximum Virtual Credit in microseconds [31:16]
} Dw11SchedulingDomainConfiguration_t;
COMPILE_ASSERT(sizeof(Dw11SchedulingDomainConfiguration_t) == 4, "NVMe feature size shall be 4");


typedef struct
{
    uint32_t SchedulingDomain:2;        ///< Scheduling Domain [01:00]
    uint32_t reserved2:14;              ///< Reserved [15:02]
    uint32_t QID:16;                    ///< Queue Identifier (QID) [31:16]
}Dw11SchedulingDomainAssignment_t;
COMPILE_ASSERT(sizeof(Dw11SchedulingDomainAssignment_t) == 4, "NVMe feature size shall be 4");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern DrrDieQueueInfo_t*   gpDrrDieQueueInfo;
extern DrrDieDomainInfo_t*  gpDrrDieDomainInfo;
extern DrrDieQueueBmp_t*    gpDieQueueBmp;
extern uint8_t*             gLowerDomainIdx;
extern uint32_t             gDrrMaxDie;

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
extern void     Drr_DomainSchedCfgSet(uint32_t dw11);
extern void     Drr_DomainSchedAssign(uint32_t dw11);
extern ATTR_ALWAYS_INLINE Error_t   Drr_JobClassify(FioJob_t* pJob);
extern ATTR_ALWAYS_INLINE Error_t   Drr_IssueDomainJob(uint32_t die);
extern void     Drr_OneTimeInit(void);
extern void     Drr_Debug(uint32_t para0, uint32_t para1, uint32_t para2, uint32_t para3);

extern void      Drr_PushJob(uint32_t die, uint32_t qIdx, FioJob_t* pDrrJob);
extern FioJob_t* Drr_PopJob(uint32_t die, uint32_t qIdx);
extern ATTR_ALWAYS_INLINE  void      Drr_DomainPushJob(uint32_t die, uint32_t dmnIdx, FioJob_t* pDrrJob);
extern ATTR_ALWAYS_INLINE  FioJob_t* Drr_DomainPopJob(uint32_t die, uint32_t dmnIdx);

#endif
