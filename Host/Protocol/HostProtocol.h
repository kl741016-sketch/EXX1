// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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

#pragma once

//=============================================================================
//
//! @file
//! @brief Host Protocol module
//!
//=============================================================================
#include "SysTypes.h"
#include "Host.h"
#include "Fio.h"

#include "HostIpc.h"
#include "WarmBootStatistics.h"
#include "NvmeCmds.h"
#include "SharedVarsSoc.h"
#include "FwConfig.h"
#include "FirmwareConfig.h"
#include "TeleInfo.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#define MAX_RW_FAST_BUF_CNT                     (64)
COMPILE_ASSERT((MAX_RW_FAST_BUF_CNT <= 64), "MAX_RW_FAST_BUF_CNT shall be <= 64");
#define MAX_RW_FAST_BUF_GROUP                   (MAX_RW_FAST_BUF_CNT >> 5)
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define HOST_CHK_CMD_ABT(cmdIndex)              (BA_TESTB_U32_L2M(gHostProMgr.cmdAbortBitmap, cmdIndex))
#define NvmeCmd_GetTrimBufferPointer(X)         (gTrimBuffer + ((X) * sizeof(FioTrimFmt_t) * TRIM_MAX_LBA_RANGE))
#define RW_SET_FAST_BUF_BMP(IDX)                (gReWriteFastBufBmp[(IDX>>5)] |= BIT(IDX&31))
#define RW_CLR_FAST_BUF_BMP(IDX)                (gReWriteFastBufBmp[(IDX>>5)] &= ~(BIT(IDX&31)))
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
#if CO_SUPPORT_LOGPAGE_SMART
typedef struct
{
    uint64_t                            hostReadCommands;            ///< number of host read commands
    uint64_t                            hostWriteCommands;           ///< number of host write commands
    uint64_t                            dataUnitsRead[cMaxNumberOfDeviceDataFormats];               ///< number of 512 byte data units the host has read
    uint64_t                            dataUnitsWritten[cMaxNumberOfDeviceDataFormats];            ///< number of 512 byte data units the host has written
    uint64_t                            unAlignCnt;                  ///< number of 4KB unalignment count
}NvmeHostRWLog_t;
typedef struct
{
    uint64_t                            hostReadCommands[2];            ///< number of host read commands
    uint64_t                            hostWriteCommands[2];           ///< number of host write commands
    uint64_t                            dataUnitsRead[2];               ///< number of 512 byte data units the host has read
    uint64_t                            dataUnitsWritten[2];            ///< number of 512 byte data units the host has written
    uint64_t                            unAlignCnt;                  ///< number of 4KB unalignment count
}NvmeRWLog_t;
COMPILE_ASSERT(sizeof(NvmeRWLog_t)==72, "check nvme log size = 72");
#endif

#if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
/// Host Backup Data
typedef union
{
    uint8_t all[WARM_BOOT_STS_SIZE_HOST];
    struct{
        uint32_t funcEnFlagBitmap[FUNCEN_FLAG_ARRAY_SIZE];
        uint32_t queueStatusBitmap[NUMBER_OF_HW_FUNC][(NUMBER_OF_HW_QUEUE / 32) + 1];
        uint32_t gIoCmdBufValidTag;
        uint32_t gIoCmdBuf[480];
    };
} WarmBootBackUpHostInfo_t;
COMPILE_ASSERT(sizeof(WarmBootBackUpHostInfo_t) == WARM_BOOT_STS_SIZE_HOST, "Check the size of structure!");

#endif
typedef struct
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
}HostOPCLatencyMon_Feature;

typedef struct ATTR_PACKED
{
    uint32_t ActiveThresholdA; //in 5ms increments, IO command latency threshold A (default 0x05)
    uint32_t ActiveThresholdB; //in 5ms increments, IO command latency threshold B (default 0x13)
    uint32_t ActiveThresholdC; //in 5ms increments, IO command latency threshold C (default 0x1E)
    uint32_t ActiveThresholdD; //in 5ms increments, IO command latency threshold D (default 0x2E)
}HostOPCLatencyMon_ThresholdTick;

typedef struct
{
    uint64_t                            hostTrimCommands;           ///< number of host Trim Complete commands
    uint64_t                            num_E3D_fail;
    uint64_t                            nlbWrite;
    uint64_t                            nlbTrim;
    Stat_NVMe_NSID_t                    IOStat[NVME_NUM_OF_NAMESPACES];

}NvmeHostTeleIOLog_t;
COMPILE_ASSERT(sizeof(NvmeHostTeleIOLog_t) == 416, "check nvme log size = 3504");

typedef struct
{
    uint32_t opCode;
    uint32_t param[5];
} TraceLogHostIpcFiber_t;
COMPILE_ASSERT((sizeof(TraceLogHostIpcFiber_t) == 4 * 6), "TraceLogHostIpcFiber_t size error");

typedef struct
{
    uint32_t opCode;
    uint32_t param[8];
} TraceLogMiscEvent_t;
COMPILE_ASSERT((sizeof(TraceLogMiscEvent_t) == 4 * 9), "TraceLogMiscEvent_t size error");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern volatile      uint32_t        gDataPendingEvent;
extern volatile      uint32_t        gHostPendingEvent;

#if CO_SUPPORT_LOGPAGE_SMART
extern NvmeHostRWLog_t  gNvmeRWlog;
extern NvmeRWLog_t*     Admin_Dram_gNvmeRWlog;
#endif
#if(_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
#if CO_SUPPORT_STREAM_DIRECTIVE
extern NvmeDirectiveMgr_t gDirectiveMgr;
#endif
extern HalFwQueueMgr_t* gNvmeFwiaSq[cNvmeFwiaNumberOfPpSq];
extern HalFwQueueMgr_t* gNvmeFwiaCq[cNvmeFwiaNumberOfPpCq];
extern uint8_t*         gTrimBuffer;
extern uint8_t*         gRangeBuffer;
extern uint8_t*         gFastDataSetBuf;
extern uint32_t         gReWriteFastBufBmp[MAX_RW_FAST_BUF_GROUP];
#endif
extern uint8_t          gAdminWait;
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
extern HostOPCLatencyMon_Feature HostLatencyMonitor;
extern HostOPCLatencyMon_LOG HostLatencyMonitorLog;
extern HostOPCLatencyMonFlush_LOG HostLatencyMonitorFlushLog;
#endif
extern NvmeHostTeleIOLog_t gNvmeTeleIOlog;

#if(SUPPORT_NVMEQRWT_WORKAROUND)
extern uint32_t*           gCqIenBmp;  // Interrupt Enable Bitmap
extern uint32_t*           gSq2CqMap;
extern uint8_t             gIenChk;
#endif
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define HOST_CHK_CMD_ABT(cmdIndex)                      (BA_TESTB_U32_L2M(gHostProMgr.cmdAbortBitmap, cmdIndex))
#define LATENCY_MONITOR_THRAINIT  (0x05)
#define LATENCY_MONITOR_THRBINIT  (0x13)
#define LATENCY_MONITOR_THRCINIT  (0x1E)
#define LATENCY_MONITOR_THRDINIT  (0x2E)
#define LATENCY_MONITOR_CONFIGINIT  (0xFFF)
#define LATENCY_MONITOR_MINIMUMWINDOWINIT  (0x0A)
#define LATENCY_MONITOR_TRIGGERINIT  (0xFC0)

#if(SUPPORT_NVMEQRWT_WORKAROUND)
#define INVALID_CQ_ID                               (0xFFFFFFFF)
#define DELETE_SQCQ_MAPPING(sqindex)                (gSq2CqMap[sqindex] = INVALID_CQ_ID)
#define CREATE_SQCQ_MAPPING(sqindex, cqindex)       (gSq2CqMap[sqindex] = cqindex)
#define GET_SQCQ_MAPPING(sqindex)                   (gSq2CqMap[sqindex] == INVALID_CQ_ID? 0:gSq2CqMap[sqindex])
#endif
//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
 * @Brief One-time initialization of the Host Protocol module.
 *
 * @param[in ]  N/A

 * @return      N/A
 */
//-----------------------------------------------------------------------------
void HostProtocol_OneTimeInit(void);



//-----------------------------------------------------------------------------
/**
    @brief Handle Admin Transfer done for Trim Command

    @param[in]  pHostCmd

    @return     result
**/
//-----------------------------------------------------------------------------

void  HostProtocol_TrimTransferDone(uint16_t waAdminIdx);

//-----------------------------------------------------------------------------
/**
 * @Brief Transfer whole data from or to host.
 *   - Non-streaming whole data transfer. (no bus disconnection)
 *
 * @param[in]       pHostCmd          host command queue pointer
 * @param[in|out]   pBuffer         buffer pointer to transfer (non-scattered buffer only)
 * @param[in]       xferCount       transfer count
 * @param[in]       autoFreeBuffer  when true, deallocate the buffer before command completion
 * @param[in]       handlerFptr     transfer complete call-back, may be NULL

 * @return      N/A
  */
 //-----------------------------------------------------------------------------
void HostProtocol_TransferWholeData(HostCmd_t* pHcmd, void* pBuffer, uint32_t xferCount, AutoFreeBuffer_t autoFreeBuffer, HcmdHandler_t handlerFptr);

//-----------------------------------------------------------------------------
/**
 * @Brief Dumps debug information.
 *
 * @param[in ] debugFlag    debug output options
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------
void HostProtocol_DumpInfo(uint32_t debugFlag);

//-----------------------------------------------------------------------------
/**
    @ brief Add parsed command entry to dispatch pending list after dispatch failed

    @param[in]  pEntry   The parsed command entry

    @return              None
**/
//-----------------------------------------------------------------------------
void HostProtocol_AddToDispatchPendingList(SlinkEntry_t *pEntry);

//-----------------------------------------------------------------------------
/**
    @ brief Get host command info location pointer from host command array corresponding to the command index

    @param[in]  cmdIndex   command index

    @return The command info pointer to host command
**/
//-----------------------------------------------------------------------------
                    HostCmd_t*  HostProtocol_GetHostCmd(uint32_t cmdIndex);
                    Error_t     Host_ResetData(HostResetMode_t resetMode);
                    Error_t     Host_ResetBuffer(HostResetMode_t resetMode);
ATTR_ALWAYS_INLINE  void        HostCommandInFiber(void);
                    void        HostCommandPendingFiber(void);
                    void        HostPollingInterruptFiber(void);
ATTR_ALWAYS_INLINE  void        HostProtocolIpcFiber(void);
ATTR_ALWAYS_INLINE  void        HostPendingIOHandle(void);
ATTR_ALWAYS_INLINE  void        Host_AdminCmdWait(void);
                    // void        HostBootFromNewFW(InitBootMode_t bootMode, uint8_t bootState);
                    void        HostBootFromNewFW(InitBootMode_t bootMode, uint8_t bootState, HostMisc_t *pMiscCMD);
                    uint32_t    SendResetCpl(uint8_t fid);
                    uint32_t    HostProtocol_ResetEvent(HostMisc_t* pMiscCMD);
ATTR_ALWAYS_INLINE  void        HostMiscEventHandle(void);

#if CO_SUPPORT_LOGPAGE_SMART
                    void        Host_SmartAttrOperation(void);
#endif
                    void        CleanUpHwll(uint32_t cmdIndex);

#if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
                    void        HostProtocol_PauseAllIoSq(uint32_t pause);
                    void        HostProtocol_StoreToStatic(WarmBootBackUpHostInfo_t* ptr);
                    void        HostProtocol_LoadFromStatic(WarmBootBackUpHostInfo_t* ptr);
#elif _CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN
#if (SUPPORT_READ_ONLY_MODE)
                    void        Admin_EnterReadOnlyMode(bool notifyBuff);
#endif
#endif
#if SUPPORT_PCIE_SIG  //AMD Rlink issue
void HostHandleAMDRelinkIssue(void);
#endif