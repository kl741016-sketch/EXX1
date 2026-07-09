/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "Fio.h"
#include "SysInfoTypes.h"
/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
#define DATA_SERVICE_IO_PER_LOOP         (32)

#if _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN
#define AD2DATA_CMDCQ     (cAdDa1_CqAdCmd)
#define HP2DATA_IOCQ     (cHpDa1_CqIoCmd)
#define LUT2DATA_IOCQ    (cLutDa1_CqIoCmd)
#define BUFF2DATA_IOCQ   (cBuffDa1_CqIoCmd)
#define DATA2AD_LATMONSQ (cDa1Ad_SqLatMonCmd)
#define DATA2HP_IOSQ     (cDa1Hp_SqIoCmd)
#define DATA2BUFF_IOSQ   (cDa1Buffer_SqIoCmd)
#define DATA2BUFF_OPENWL (cIpccQ_Da12Buffer_OpenWlCmd)
#define DATA2LUT_IOSQ    (cDa1Lut_SqIoCmd)
#define DATA2LUT_L2PSQ   (cDa1Lut_SqL2pCmd)
#define DATA2AD_IOSQ     (cDa1Ad_SqAdCmd)
#define DATA2BE_SQ_BASE  (cDa1B0_SqReqCmd)
#define BE2DATA_CQ_BASE  (cB0Da1_CqReqCmd)
#define HP2DATA_RSTCQ    (cHpDa1_CqRstReq)
#define HP2DATA_MISCCQ   (cHpDa1_Misc)
#define DATA2HP_RSTSQ    (cDa1Hp_SqRstCpl)
#define DATA2HP_PLPMRKSQ (cDa1Hp_SqPlpMrk)
#elif _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN
#define AD2DATA_CMDCQ     (cAdDa0_CqAdCmd)
#define HP2DATA_IOCQ     (cHpDa0_CqIoCmd)
#define LUT2DATA_IOCQ    (cLutDa0_CqIoCmd)
#define BUFF2DATA_IOCQ   (cBuffDa0_CqIoCmd)
#define DATA2AD_LATMONSQ (cDa0Ad_SqLatMonCmd)
#define DATA2HP_IOSQ     (cDa0Hp_SqIoCmd)
#define DATA2BUFF_IOSQ   (cDa0Buffer_SqIoCmd)
#define DATA2BUFF_OPENWL (cIpccQ_Da02Buffer_OpenWlCmd)
#define DATA2LUT_IOSQ    (cDa0Lut_SqIoCmd)
#define DATA2LUT_L2PSQ   (cDa0Lut_SqL2pCmd)
#define DATA2AD_IOSQ     (cDa0Ad_SqAdCmd)
#define DATA2BE_SQ_BASE  (cDa0B0_SqReqCmd)
#define BE2DATA_CQ_BASE  (cB0Da0_CqReqCmd)
#define HP2DATA_RSTCQ    (cHpDa0_CqRstReq)
#define HP2DATA_MISCCQ   (cHpDa0_Misc)
#define DATA2HP_RSTSQ    (cDa0Hp_SqRstCpl)
#define DATA2HP_PLPMRKSQ (cDa0Hp_SqPlpMrk)
#endif
#define LATENCY_MONITOR_THRAINIT  (0x05)
#define LATENCY_MONITOR_THRBINIT  (0x13)
#define LATENCY_MONITOR_THRCINIT  (0x1E)
#define LATENCY_MONITOR_THRDINIT  (0x2E)
#define LATENCY_MONITOR_CONFIGINIT  (0xFFF)
#define LATENCY_MONITOR_MINIMUMWINDOWINIT  (0x0A)
#define LATENCY_MONITOR_TRIGGERINIT  (0xFC0)

#if   (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
#define DATAL2PDONE     (smPlpData0L2PDone)
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
#define DATAL2PDONE     (smPlpData1L2PDone)
#endif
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
extern NfInfo_t    gNfInfo;
extern uint8_t     gFtlMsbEnable;
extern uint32_t    gL2pUpdateCount;
extern uint32_t    gTrimMcodCount;
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
extern uint32_t*   gRaidReadBuf;
extern uint64_t    gRaidBackup;//RAID_MAX_REQ_NUM
extern uint32_t    gRaidErrDie;//RAID_MAX_REQ_NUM
extern uint8_t     gRaidErrAu;//RAID_MAX_REQ_NUM
extern uint8_t     gRaidErridx;//RAID_MAX_REQ_NUM
extern uint8_t     gRaidPaaCnt;
#endif

#if (CO_SUPPORT_SMART_ADD)
#if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
extern uint64_t    graidRecoveryRD0FailCnt;
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
extern uint64_t    graidRecoveryRD1FailCnt;
#endif
#endif

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
extern uint64_t            LatencyMonTimer;;
#endif
extern uint8_t     pServiceCnt;

extern const uint32_t gAuFmtSize[5];
#if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
extern uint16_t    gRD0CmdCnt;
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
extern uint16_t    gRD1CmdCnt;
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
                   void     Data1Mon_StartTask(void);
                   void     Data0Mon_StartTask(void);
                   void     Data_StartTask(void);
                   Error_t  Data_ProcBeReq(FioReq_t* pReq, uint8_t mediaSqReq);
ATTR_ALWAYS_INLINE void     Data_IssueHostXferReq(MsgRW_t* pHcmdQ);


typedef struct 
{
    uint32_t    stepBmp;
} TraceLogDataInitInfo_t;
