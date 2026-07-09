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

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define WLL_FLUSH_MASK          (0x03)
#define WLL_FLUSH_SIZE          (16 * KBYTE)
#define WLL_ENTRY_SIZE          (4 * KBYTE)
#define WLL_TIMER_ENABLE        (FALSE)
#define WLL_READ_BUF            (FALSE)
#define WLL_MAX_ENTRY_NUM       (24 * 365 * 5) // Total hours in 5 years
#define WLL_MAX_SIZE            (WLL_MAX_ENTRY_NUM * WLL_ENTRY_SIZE)
#define WLL_SAVE_PERIOD         (3600000)
#define WLL_CHECK_PERIOD        (100)
#define WLL_RECORD_FINISH       (0x3FF)

#define WLL_MAX_BAD_BLK_COUNT   (25)
#define WLL_A_SET_OF_EIGHT_PU   (256 / 8)

#define WLL_VERSION             (0x01)
#define WLL_SIGNATURE           (0xAABBCCDD)
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
//  ########################### WLL format #############################
//-----------------------------------------------------------------------------
#pragma pack(1)
typedef union
{
    uint8_t all[WLL_ENTRY_SIZE];

    struct
    {
        uint32_t    sign;                                           //Extra
        uint32_t    version;                                        //Extra
        uint64_t    pos;                                            //Admin
        uint64_t    timeStamp;                                      //Admin
        U8          fwRevision[16];
        uint8_t     criticalWarning;                                //Extra
        uint8_t     perEnduranceUsed;                               //Extra
        uint32_t    lightThrottleStartCnt;                          //Extra
        uint32_t    heavyThrottleStartCnt;                          //Extra
        uint8_t     throttleMinutes;                                //Extra
        uint8_t     maxTempNand;                                    //Extra
        uint8_t     minTempNand;                                    //Extra
        uint8_t     maxTempSoc;                                     //Extra
        uint8_t     minTempSoc;                                     //Extra
        uint32_t    pcieFatalErrCnt;                                //Admin
        uint32_t    pcieCorrErrCnt;                                 //Admin
        uint8_t     sramSecCnt;                                     //Extra
        uint8_t     dramSecCnt;                                     //Extra
        uint64_t    controllerBusyTime;                             //Admin
        uint32_t    resetCntDuringCmdExecution;                     //Admin
        uint64_t    uncRdErrCnt;                                    //Data
        uint64_t    lbaRdCnt;                                       //Data
        uint64_t    lbaWrCnt;                                       //Host
        uint64_t    rdCmdCnt;                                       //Host
        uint64_t    wrCmdCnt;                                       //Host
        uint64_t    deallocateRangeCnt;                             //Host
        uint64_t    dsmCmdCnt;                                      //Host
        uint64_t    UNC_Read_Cluster_Cnt_in_Host_Read;              //Data
        uint32_t    wearlevelingCompactionCnt[WLL_A_SET_OF_EIGHT_PU];
        uint32_t    maxGcGearRatio[256];
        uint32_t    safeShutdownCnt;                                //Buffer
        uint32_t    unexpectedShutdownCnt;                          //Buffer
        uint32_t    bootCntAfterSafeShutdown;                       //Buffer
        uint32_t    bootCntAfterUnexpectedShutdown;                 //Buffer
        uint32_t    availableClusterCnt_current;
        uint16_t    activeBlkCnt_Lut_Snapshot;                      //Lut
        uint16_t    activeBlkCnt_Lut_Journal;
        uint32_t    activeBlkCnt_TLC_Host[WLL_A_SET_OF_EIGHT_PU];
        uint32_t    activeBlkCnt_TLC_Comp[WLL_A_SET_OF_EIGHT_PU];
        uint16_t    freeBlkCnt_Slc;                                 //Lut
        uint32_t    freeBlkCnt[256];
        uint32_t    eraseCnt_Slc_total;                             //Lut
        uint32_t    eraseCnt_Tlc_total;                             //Buffer
        uint32_t    eraseCnt_Tlc[WLL_A_SET_OF_EIGHT_PU];
        uint32_t    allocSeqCntSlc;
        uint32_t    allocSeqCntTlc[256];
        uint32_t    grownPhyBadBlkCnt;
        uint32_t    grownLogicalBadBlkCnt;                          //Buffer
        uint16_t    grownPhyBadBlkSlc;
        uint32_t    grownPhyBadBlkTlc[WLL_A_SET_OF_EIGHT_PU];
        uint16_t    programStatusFailCnt_Slc_Blk;                   //Lut
        uint16_t    eraseStatusFailCnt_Slc;                         //Lut
        uint32_t    programStatusFailCnt_Tlc_Blk;                   //Buffer
        uint32_t    eraseStatusFailCnt_Tlc;                         //Buffer
        uint16_t    programStatusFailCnt_Host;
        uint16_t    programStatusFailCnt_Comp;
        uint16_t    programStatusFailCnt_Lut_Snapshot;              //Lut
        uint16_t    programStatusFailCnt_Lut_Journal;
        uint32_t    hostReadRefreshCnt;                             //Lut
        uint32_t    patrolReadRefreshCnt;                           //Lut
        uint32_t    readBackRefreshCnt;                             //Lut
        uint32_t    scanReadRefreshCnt;                             //Lut
        uint32_t    ReadDisturbLimitRefreshCnt;                     //Lut
        uint32_t    InternalReadRefreshCnt;                         //Lut
        uint32_t    programStatusFailRefreshCnt;
        uint32_t    hostDestinationBlkUsed[WLL_A_SET_OF_EIGHT_PU];
        uint32_t    formatCnt;                                      //Lut
        uint32_t    nvmeCreateCnt;                                  //Lut
        uint32_t    nvmeDeleteCnt;                                  //Lut
        uint32_t    backgroudnTrimFragmentCnt;                      //Lut
#if 0
        uint32_t    sslogPeriodTimes;                               //Lut
        uint32_t    nsIdInfo;                                       //Lut
#endif
    };

}WLL_t;
#pragma pack()
COMPILE_ASSERT(sizeof(WLL_t) <= WLL_ENTRY_SIZE, "WLL_t SIZE ERROR!");

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/


