// =================================================================================
//
//  Copyright (C) 2021 Marvell International Ltd.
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
//=============================================================================
//
//! @file Media.h
//! @brief Header files of Media
//
//=============================================================================
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "LinkList.h"
#include "AutoInit.h"
#include "HalNfid.h"
#include "MemIo.h"
#include "HalIpcc.h"
#include "MemAlloc.h"
#include "MessageTypes.h"
#include "Ipc.h"
#include "NandPkg.h"
#include "Fcl.h"
#include "FclLibFlc.h"
#include "DeviceDataFormat.h"
#include "PerfMonitor.h"
#include "FclFio.h"
#include "HwConfig.h"
#include "HalSflash.h"
#include "SerialFlash.h"
#include "BuildCommon.h"

#if (XOR_CQ_ENABLE_CPU == TRUE)
#include "Xor.h"
#include "HalXor.h"
#endif

#if (LOADER == DISABLE)
#include "reclainUnitManager.h"
#include "NvmeSRSVendorCmd.h"
#if(MEDIA_TRACELOG)
#include "HalDsm.h"
#endif

#endif

#define MEDIA_PERF_TUNE_ENABLE              (FALSE)
#if (MEDIA_PERF_TUNE_ENABLE)
    enum{
        cMc_PollingPLP = 0,         // 0
        cMc_PollingReq,             // 1
        cMc_PollAdm,                // 2
        cMc_DrrProc,                // 3
        cMc_JobProc,                // 4
        cMc_DmacProc,               // 5
        cMc_HandleIoCpl,            // 6
        cMc_HandleRR,               // 7
        cMc_SendCpl,                // 8
        cMc_HandleNpd,              // 9
        cMc_Wll,                    //10
        cMc_IdlePower,              //11
        cMc_InterPoll,              //12
        cMc_SRS,                    //13
        cMc_MediaServiceLoop,       //14
        cMc_MediaCounterMax,
    };
    extern uint32_t gCounterTemp;
    extern uint32_t gCounterServiceTemp;
    extern uint32_t gCounter[cMc_MediaCounterMax];
    #define MEDIA_PERF_GLOBAL_VARIABLE          \
        uint32_t gCounterTemp;                 \
        uint32_t gCounterServiceTemp;          \
        uint32_t gCounter[cMc_MediaCounterMax];

    #define BEGIN_MEDIA_PERF_COUNTER()          gCounterTemp = HalCpu_ReadPerformanceCounter();
    #define STAGE_MEDIA_PERF_COUNTER(X)         gCounter[X]  = HalCpu_ReadPerformanceCounter() - gCounterTemp;
    #define BEGIN_MEDIA_PERF_COUNTER_MAIN()     gCounterServiceTemp = HalCpu_ReadPerformanceCounter();
    #define STAGE_MEDIA_PERF_COUNTER_MAIN()     gCounter[cMc_MediaServiceLoop] = HalCpu_ReadPerformanceCounter() - gCounterServiceTemp;
    #define DUMP_MEDIA_PERF_COUNTER()           \
    {                                          \
        uint32_t dumpCounterIdx;               \
        D_PRINTF("Media Perf Counter[%d]\n", cMc_MediaCounterMax); \
        for(dumpCounterIdx = 0; dumpCounterIdx < cMc_MediaCounterMax; dumpCounterIdx++) \
        {                                      \
            D_PRINTF("[%d] %dns\n", dumpCounterIdx, gCounter[dumpCounterIdx]); \
        } \
    }
#else
    #define MEDIA_PERF_GLOBAL_VARIABLE
    #define BEGIN_MEDIA_PERF_COUNTER()
    #define STAGE_MEDIA_PERF_COUNTER(X)
    #define BEGIN_MEDIA_PERF_COUNTER_MAIN()
    #define STAGE_MEDIA_PERF_COUNTER_MAIN()
    #define DUMP_MEDIA_PERF_COUNTER()
#endif

#define GET_OP_FROM_SRS_CMD(Cmd,SrsCmd)\
{\
    if(SrsCmd->internal.nandCmd.cmd == cNandErase)\
    {\
        Cmd.field.cmd = cErase;\
    }\
    else if(SrsCmd->internal.nandCmd.cmd == cNandWrite)\
    {\
        Cmd.field.cmd = cIoWrite;\
    }\
    else if(SrsCmd->internal.nandCmd.cmd == cNandRead)\
    {\
        Cmd.field.cmd = cIoRead;\
    }\
    else if(SrsCmd->internal.nandCmd.cmd == cNandRetryRead)\
    {\
        Cmd.field.cmd = cIoReadRetry;\
    }\
    else if(SrsCmd->internal.nandCmd.cmd == cNandSBRead)\
    {\
        Cmd.field.cmd = (SrsCmd->internal.nandCmd.SbMode == 0) ? (0x90) : (0xA0);\
    }\
    else if (SrsCmd->internal.nandCmd.cmd == cNandCMDResponse)\
    {\
        Cmd.field.cmd = cIoCmdRespond;\
    }\
}
//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------
/// @brief Basic configuration
#define MediaTaskStackSize             4096

#if (LOADER  == DISABLE)
#define MAX_NUM_OF_FCL_CMD             0x100
#else
#define MAX_NUM_OF_FCL_CMD             0x100
#endif
#define MAX_NUM_OF_FTL_CMD             (MAX_NUM_OF_FCL_CMD)
#define MAX_ADMIN_CQ_PENDING_CNT       0x20                               ///< The max admin command completion pending count;
#define MAX_FW_CHANNEL_NUM             0x10                               ///< The max channel number which FW have used
#define MAX_DEVICE_NUM                 0x4                                ///< The max channel device which FW have used
#define MAX_BUFFER_LIST                (MAX_NUM_OF_FCL_CMD)               ///< Buffer list count max
#define CHANNEL_OFFSET                 0x0                                ///< The offset value of channel number
#define MAX_NUM_OF_SPARE_BUFF_LIST     0x2                                ///< One is using for IO write, anther is using for IO read

#define MAX_ACTIVE_DIE_CNT             (8u)

#define MAX_FCT_PROGRAM_ERASE_CNT      (1)
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define MAX_FCT_INTERNAL_READ_CNT      (5)
#define GC_STOP_SUSPEND_JOB_CNT        (4)
#else
#define MAX_FCT_INTERNAL_READ_CNT      (4)
#define GC_STOP_SUSPEND_JOB_CNT        (3)
#endif

#define FCT_READ_HIGH_PRIORITY_CNT     (16)

#if (_FTL_!=FTL_NONE)
#define MAX_NUM_OF_LMA_TO_PMA_TABLE    256                               ///< THe max LMA to PMA table which FW have used
#else //TODO: workaround for B47R DTCM is not enough issue. Need to refine the build structure for B47R
#define MAX_NUM_OF_LMA_TO_PMA_TABLE    1
#endif

/// NAND Configuration information
#define NAND_CHANNELS                                     (gFcl.nandPkgTopoInfo.totalChCnt)
#define NAND_CES                                          (gFcl.nandPkgTopoInfo.totalCeCnt)
#define NAND_LUNS                                         (gFcl.nandPkgTopoInfo.totalLunCnt)
#define NAND_CHANNELS_BITS                                (gFcl.nandPkgTopoInfo.chCntBits)
#define NAND_CES_BITS                                     (gFcl.nandPkgTopoInfo.ceCntBits)
#define NAND_LUNS_BITS                                    (gFcl.nandPkgTopoInfo.lunCntBits)
#define NAND_CHANNELS_MASK                                (gFcl.nandPkgTopoInfo.chCntMask)
#define NAND_CES_MASK                                     (gFcl.nandPkgTopoInfo.ceCntMask)
#define NAND_LUNS_MASK                                    (gFcl.nandPkgTopoInfo.lunCntMask)

/// L2P definitions
// # of Bits
#define L2P_AUS_BITS                                      (NAND_AUS_PER_PAGE_BITS)          ///< Bits for all AUs in Page
#define L2P_SUBPAGES_BITS                                 (NAND_SUBPAGES_PER_WL_BITS)       ///< Bits for all SubPages in WL
#define L2P_WLS_BITS                                      (NAND_WLS_PER_BLOCK_BITS)         ///< Bits for all WLs in Block
#define L2P_PAGES_BITS                                    (NAND_PAGES_PER_BLOCK_BITS)       ///< Bits for all Pages in Block (=L2P_SUBPAGES_BITS+L2P_WLS_BITS)
COMPILE_ASSERT((L2P_SUBPAGES_BITS+L2P_WLS_BITS)==L2P_PAGES_BITS, "shall be equal to L2P_PAGES_BITS");
#define L2P_PLANES_BITS                                   (NAND_PLANES_BITS)                ///< Bits for # of Plane
#define L2P_BLOCKS_BITS                                   (NAND_BLOCKS_PER_PLANE_BITS)      ///< Bits for all blocks in plane
#define L2P_CHANNELS_BITS                                 (gFcl.nandPkgTopoInfo.chCntBits)      ///< Bits for # of Channel
#define L2P_CES_BITS                                      (gFcl.nandPkgTopoInfo.ceCntBits)      ///< Bits for # of Ce
#define L2P_LUNS_BITS                                     (gFcl.nandPkgTopoInfo.lunCntBits)     ///< Bits for # of Lun
// Bitmask
#define L2P_AUS_MASK                                      (NAND_AUS_PER_PAGE_MASK)          ///< Bitmask for L2P_AUS_BITS
#define L2P_SUBPAGES_MASK                                 (NAND_SUBPAGES_PER_WL_MASK)       ///< Bitmask for L2P_SUBPAGES_BITS
#define L2P_WLS_MASK                                      (NAND_WLS_PER_BLOCK_MASK)         ///< Bitmask for L2P_WLS_BITS
#define L2P_PAGES_MASK                                    (NAND_PAGES_PER_BLOCK_MASK)       ///< Bitmask for L2P_PAGES_BITS
#define L2P_PLANES_MASK                                   (NAND_PLANES_MASK)                ///< Bitmask for L2P_PLANES_BITS
#define L2P_BLOCKS_MASK                                   (NAND_BLOCKS_PER_PLANE_MASK)      ///< Bitmask for L2P_BLOCKS_BITS
#define L2P_CHANNELS_MASK                                 (gFcl.nandPkgTopoInfo.chCntMask)      ///< Bitmask for L2P_CHANNELS_BITS
#define L2P_CES_MASK                                      (gFcl.nandPkgTopoInfo.ceCntMask)      ///< Bitmask for L2P_CES_BITS
#define L2P_LUNS_MASK                                     (gFcl.nandPkgTopoInfo.lunCntMask)     ///< Bitmask for L2P_LUNS_BITS
// Shift bits
#define L2P_AUS_SHIFT                                     0x0                             ///< Shift bits for AU in Page
#define L2P_SUBPAGES_SHIFT                                (L2P_AUS_BITS)                    ///< Shift bits for SubPage in WL
#define L2P_WLS_SHIFT                                     (L2P_SUBPAGES_SHIFT+L2P_WLPAGES_BITS) /// Shift bits for WL in Block
#define L2P_PAGES_SHIFT                                   (L2P_AUS_BITS)                    ///< Shift bits for Page in Block
#define L2P_PLANES_SHIFT                                  (L2P_PAGES_SHIFT+L2P_PAGES_BITS) ///< Shift bits for Plane
#define L2P_BLOCKS_SHIFT                                  (L2P_PLANES_SHIFT+L2P_PLANES_BITS) ///< Shift bits for Block in Plane
#define L2P_CHANNELS_SHIFT                                (L2P_BLOCKS_SHIFT+L2P_BLOCKS_BITS) ///< Shift bits for Channel
#define L2P_CES_SHIFT                                     (L2P_CHANNELS_SHIFT+L2P_CHANNELS_BITS) ///< Shift bits for Ce
#define L2P_LUNS_SHIFT                                    (L2P_CES_SHIFT+L2P_CES_BITS) ///< Shift bits for Lun

#define L2P_VALID                                         (L2P_MASK_ALL)  ///< Valid L2P

// Read retry
#define EN_DIS_1BIT_READ_RETRY                            (DISABLE)     ///< Enable or disable 1 bit read retry
#define EN_DIS_DEEP_RETY                                  (ENABLE)      ///< Enable or disable deep retry

// The max AUX queue size per one write job
#define MAX_AUX_QUEUE_DWS_PER_WRITE                       (NAND_AUS_PER_PAGE * NAND_BITS_PER_CELL * NAND_PLANES * MEDIA_METADATA_SIZE / sizeof(uint32_t))

#define MAX_DESC_QUEUE_DWS_PER_NORMAL_CMD                 (14)
#define MAX_DESC_QUEUE_DWS_PER_RETRY_CMD                  (52)


//NPD Scrambler Seed
#define NPD_SCRAMBLER_TOTAL_COUNT                         (256)        ///< Program-Erase Cycle Scrambler Seed Total Count

// Nand Temperature Base
#if(NAND_TEMPERATURE_DETECT == TRUE)
#define NAND_TEMPERATURE_BASE_VALUE                       (42)         ///< [DQ0]-[DQ7]All bits are 0 the value is -42
#endif

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
#define MEDIA_ACK_LUT()                                {Debug_Log(cLogMedia, cLogInfo, ("Sync Lut\n"));  smMediaInitFlag = SYNC_LUT_W_MEDIA_FLAG;}


#define GET_L2P_BLOCK(blockPlane)                         (((blockPlane)>>L2P_PLANES_BITS)&L2P_BLOCKS_MASK)
#define GET_L2P_PLANE(blockPlane)                         ((blockPlane)&L2P_PLANES_MASK)
#define SET_L2P_BLOCKPLANE(block,plane)                   ((((block)&L2P_BLOCKS_MASK)<<L2P_PLANES_BITS)|((plane)&L2P_PLANES_MASK))
#define SET_L2P_PAGE(wl,subPage)                          ((((wl)&L2P_WLS_MASK)<<L2P_SUBPAGES_BITS)|((subPage)&L2P_SUBPAGES_MASK))
#define GET_L2P_WL(page)                                  (((page)>>L2P_SUBPAGES_BITS)&L2P_WLS_MASK)

#define MAX_MEDIA_PERF_CMD_CNT                           12

#define PARAMETER_CHECK(condition, message)             {                                       \
                                                            if (condition)                      \
                                                            {                                   \
                                                                (message) = cEcNoError;         \
                                                            }                                   \
                                                            else                                \
                                                            {                                   \
                                                                (message) = cEcInvalidParameter;\
                                                            }                                   \
                                                        }
#if 0
#define M_PAA_PLANE_OFFSET        (NAND_WLS_PER_BLOCK_BITS)
#define M_PAA_BLOCK_OFFSET        (NAND_PLANES_BITS + M_PAA_PLANE_OFFSET)
#define M_PAA_FRAG_OFFSET         (NAND_BLOCKS_PER_PLANE_BITS + M_PAA_BLOCK_OFFSET + gNfInfo.bitsCh) //depend on Structure of paaAddr
#define M_PAA_PAGETYPE_OFFSET     (NAND_AUS_PER_PAGE_BITS + M_PAA_FRAG_OFFSET)
#define M_PAA_TO_PAGE(P)          ((P) & NAND_WLS_PER_BLOCK_MASK) // WL
#define M_PAA_TO_PLANE(P)         (((P) >> M_PAA_PLANE_OFFSET) & NAND_PLANES_MASK)
#define M_PAA_TO_BLOCK(P)         (((P) >> M_PAA_BLOCK_OFFSET) & NAND_BLOCKS_PER_PLANE_MASK)
#define M_PAA_TO_FRAG(P)          (((P) >> M_PAA_FRAG_OFFSET ) & NAND_AUS_PER_PAGE_MASK)
#define M_PAA_TO_PAGETYPE(P)      (((P) >> M_PAA_PAGETYPE_OFFSET) & NAND_SUBPAGES_PER_WL_MASK)
#else
//==============================
#define M_PAA_SUBPAGES_OFFSET     (NAND_AUS_PER_PAGE_BITS)
#define M_PAA_PLANE_OFFSET        (M_PAA_SUBPAGES_OFFSET + NAND_SUBPAGES_PER_WL_BITS)
#define M_PAA_BLOCK_OFFSET        (M_PAA_PLANE_OFFSET + NAND_PLANES_BITS)
#define M_PAA_WL_OFFSET           (M_PAA_BLOCK_OFFSET + NAND_BLOCKS_PER_PLANE_BITS)
//==============================
#define M_PAA_TO_FRAG(P)          ((P) & NAND_AUS_PER_PAGE_MASK)
#define M_PAA_TO_SUBPAGES(P)      (((P) >> M_PAA_SUBPAGES_OFFSET) & NAND_SUBPAGES_PER_WL_MASK)
#define M_PAA_TO_PLANE(P)         (((P) >> M_PAA_PLANE_OFFSET) & NAND_PLANES_MASK)
#define M_PAA_TO_BLOCK(P)         (((P) >> M_PAA_BLOCK_OFFSET) & NAND_BLOCKS_PER_PLANE_MASK)
#define M_PAA_TO_WL(P)            (((P) >> M_PAA_WL_OFFSET) & NAND_WLS_PER_BLOCK_MASK)
//==============================
#endif
#define DESC_GET_OPENROW_IDX(PLANE, DIE) ((DIE << gNfInfo.bitsPlane) | PLANE)///DeviceType.h///

/// Media CPU ID
#define MEDA_CORE_ID              ((_CLUSTER_ << 2) + _CORE_)
#if   (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
#define MEDA_NUMBER               (0)
#elif (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0)
#define MEDA_NUMBER               (1)
#elif (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
#define MEDA_NUMBER               (2)
#endif

#if (MEDIA_TRACELOG == TRUE)
#define TRACELOG_S0_ID_READ_RS_CORRECTION       (cTrRsCorrectionExecuted)
#define TRACELOG_S0_ID_VTH_TRACKING             (cTrVthTrackingExecuted)
#define TRACELOG_S0_ID_SOFTBIT_CORRECTION       (0x21F6)
#define TRACELOG_S0_ID_REFRESH_CORRECTION       (0x21F7)

#define TRACELOG_S1_ID_ERASE_ERROR              (cTrEraseError)
#define TRACELOG_S1_ID_PROGRAM_ERROR            (cTrProgramErorr)
#define TRACELOG_S1_ID_READ_RS_CORRECTION       (cTrReadRsCorrectionExeFail)
#define TRACELOG_S1_ID_READ_UNC_ERROR           (cTrCriticalUncReadError)
#define TRACELOG_S1_ID_CMD_ABORT                (cTrFdCmdAbort)
#define TRACELOG_SI_ID_UNEXPECTED_READ_ERROR    (cTrReadUnexpectedError)
#define TRACELOG_S1_ID_SOFTBIT_FAIL             (0x31F6)


#define TRACELOG_S0_SIZE_READ_RS_CORRECTION     (24)
#define TRACELOG_S0_SIZE_VTH_TRACKING           (64)
#define TRACELOG_S0_SIZE_SOFTBIT_CORRECTION     (16)
#define TRACELOG_S0_SIZE_NPD_FEATURE            (4)
#define TRACELOG_S0_SIZE_PATROL_READ_INFO       (20)
#define TRACELOG_S0_SIZE_SCAN_READ_INFO         (8)
#define TRACELOG_S0_SIZE_TOUCH_READ_INFO        (8)
#define TRACELOG_S0_SIZE_REFRESH_INFO           (12)
#define TRACELOG_S0_SIZE_READ_BACK_INFO         (12)

#define TRACELOG_S1_SIZE_ERASPROG_ERROR         (48)
#define TRACELOG_S1_SIZE_READ_RS_CORRECTION     (TRACELOG_S0_SIZE_READ_RS_CORRECTION)
#define TRACELOG_S1_SIZE_READ_UNC_ERROR         (32)
#define TRACELOG_S1_SIZE_READ_Unexpected_ERROR  (48)
#define TRACELOG_S1_SIZE_SOFTBIT_FAIL           (TRACELOG_S0_SIZE_SOFTBIT_CORRECTION)
#define TRACELOG_S1_SIZE_FCLINFO                (20)
#define TRACELOG_S1_SIZE_JOBINFO                (16)
#define TRACELOG_S1_SIZE_ERROR_QUEUE_INFO       (24)
#define TRACELOG_S1_SIZE_CMD_ABORT              (52)
#define TRACELOG_S1_SIZE_INVALID_PARAMETER      (24)
#endif

/// Channel Set for one Nand
#if(NAND_TEMPERATURE_DETECT == TRUE)
#if (_BOARD_TYPE_ == PS1 || _BOARD_TYPE_ == PS2)
#define PS1_NAND_CH0_1                     (0)
#define PS1_NAND_CH2_3                     (2)
#define PS1_NAND_CH4_5                     (4)
#define PS1_NAND_CH6_7                     (6)
#define PS1_NAND_CH8_9                     (8)
#define PS1_NAND_CH10_11                  (10)
#define PS1_NAND_CH12_13                  (12)
#define PS1_NAND_CH14_15                  (14)
#elif (_BOARD_TYPE_ == PD1 || _BOARD_TYPE_ == PD2)
#define PD1_NAND_CH0_1                     (0)
#define PD1_NAND_CH2_4                     (2)
#define PD1_NAND_CH3_5                     (3)
#define PD1_NAND_CH6_9                     (6)
#define PD1_NAND_CH7_8                     (7)
#define PD1_NAND_CH10_12                   (10)
#define PD1_NAND_CH11_13                   (11)
#define PD1_NAND_CH14_15                   (14)
#endif
#endif

#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
#define FTL_TAA_START_CONVERT               (0x1000000000)  // 64G
#endif

#define FCL_CMD_MEDIA_CTX_DW1(OPC, HCMD, FMT, MMH, XLC, PLC, RRC)   ((OPC) | \
                                                                     (((HCMD) & MEDIA_CTX_HCMD_MASK) << (MEDIA_CTX_OPC_BITS)) | \
                                                                     ((FMT) << (MEDIA_CTX_OPC_BITS + MEDIA_CTX_HCMD_BITS)) | \
                                                                     ((MMH) << (MEDIA_CTX_OPC_BITS + MEDIA_CTX_HCMD_BITS + MEDIA_CTX_FMT_BITS)) | \
                                                                     ((XLC) << (MEDIA_CTX_OPC_BITS + MEDIA_CTX_HCMD_BITS + MEDIA_CTX_FMT_BITS + MEDIA_CTX_MMH_BITS)) | \
                                                                     ((PLC) << (MEDIA_CTX_OPC_BITS + MEDIA_CTX_HCMD_BITS + MEDIA_CTX_FMT_BITS + MEDIA_CTX_MMH_BITS + MEDIA_CTX_XLC_BITS)) | \
                                                                     ((RRC) << (MEDIA_CTX_OPC_BITS + MEDIA_CTX_HCMD_BITS + MEDIA_CTX_FMT_BITS + MEDIA_CTX_MMH_BITS + MEDIA_CTX_XLC_BITS + MEDIA_CTX_PLC_BITS)))

#define MEDIA_CTX_OPC_BITS                                          (4)
#define MEDIA_CTX_HCMD_BITS                                         (10)
#define MEDIA_CTX_HCMD_MASK                                         (0x3FF)
#define MEDIA_CTX_FMT_BITS                                          (5)
#define MEDIA_CTX_MMH_BITS                                          (2)
#define MEDIA_CTX_XLC_BITS                                          (1)
#define MEDIA_CTX_PLC_BITS                                          (4)
#define MEDIA_CTX_RRC_BITS                                          (5)

#define FCL_CMD_MEDIA_CTX_DW2(ZL, FLC, AUC, AUIDX, SSDLK)           ((ZL) | \
                                                                     ((FLC) << (MEDIA_CTX_ZL_BITS)) | \
                                                                     ((AUC) << (MEDIA_CTX_ZL_BITS + MEDIA_CTX_FLC_BITS)) | \
                                                                     ((AUIDX) << (MEDIA_CTX_ZL_BITS + MEDIA_CTX_FLC_BITS + MEDIA_CTX_AUC_BITS)) | \
                                                                     ((SSDLK) << (MEDIA_CTX_ZL_BITS + MEDIA_CTX_FLC_BITS + MEDIA_CTX_AUC_BITS + MEDIA_CTX_AUIDX_BITS)))

#define MEDIA_CTX_ZL_BITS                                           (1)
#define MEDIA_CTX_FLC_BITS                                          (1)
#define MEDIA_CTX_AUC_BITS                                          (8)
#define MEDIA_CTX_AUIDX_BITS                                        (8)
#define MEDIA_CTX_SSDLK_BITS                                        (1)


#define FCL_CMD_MEDIA_CTX_DW3(RIM, RCMD, STARTID)                   ((RIM) | \
                                                                     ((RCMD) << (MEDIA_CTX_RIM_BITS)) | \
                                                                     ((STARTID) << (MEDIA_CTX_RIM_BITS + MEDIA_CTX_RAIDCMD_BITS)))

#define MEDIA_CTX_RIM_BITS                                          (2)
#define MEDIA_CTX_RAIDCMD_BITS                                      (4)
#define MEDIA_CTX_STARTRAIDID_BITS                                  (11)

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
/// Media Fibers
typedef enum MediaFiberId_t
{
    cMediaIoCmdFromDpFiberId        = 0,        ///< IO command handler fiber
    cMediaIoCmplFiberId,                        ///< IO completion handler fiber
    cMediaAdminCmdFiberId,                      ///< Admin command handler fiber
    cMediaAdminCmplFiberId,                     ///< Admin completion handler fiber
    cTaaAlertMessageFifoFiberId,                ///< TAA alert message fiber
    cMediaNumberOfFibers                        ///< Number of Host Partition fibers
} MediaFiberId_t;
COMPILE_ASSERT(cMediaNumberOfFibers <= 16, "Fiber count per core should be less than MAX_FIBRE_NUMBER_PER_CORE!");

// media test buffer operation definition.
typedef enum
{
    cBufferAllocateMode,                                                ///< BufferAllocate
    cBufferReleaseMode,                                                 ///< BufferRelease
    cBufferModeEnd
} MediaTestBuffOperationMode_t;

// XLC mode definition.
typedef enum
{
    cNonSlcMode,                                                ///< Non-SLC mode
    cSlcMode                                                    ///< SLC mode
} MediaXlcMode_t;

/// IO State definition.
typedef enum
{
    cIoStatePass,
    cIoStateFail,
    cIoStateReadErrorRecovery,
    cIoStatReadDecodeFail,
    cIoStateReadOverLimit,
    cIoStateReadEmpty,
    cIoStateReadMediaCRCFail,
    cIoStateWriteErrorRecovery,
    cIoStateEraseErrorRecovery,
    cIoStateRaidRecovery,
    cIoStateAbort,
    cIoStateInvalid,
    cIoStateProcess
} MediaIoState_t;


/// Media OP code definition
typedef enum
{
    cIoRead,                                                    ///< Read command
    cIoWrite,                                                   ///< Write command
    cErase,                                                     ///< Erase
    cIoTrim,                                                    ///< Trim command
    cRawRead,                                                   ///< Raw read
    cIoReadRetry,                                               ///< Read Retry
    cIoSBReadRetry,                                             ///< Soft Bit Read Retry
    cIoCmdRespond,                                              ///< Nand Command Response
} MediaOpCode_t;

/// Media SRS OP code definition
typedef enum
{
    cNandBlkMgrInfo = 1,                                        ///< Nand Block management information retrieve
    cNandRead,                                                  ///< Nand Read By Physical Address
    cNandWrite,                                                 ///< Nand Write By Physical Address
    cNandErase,                                                 ///< Nand Erase By Physical Address
    cNandRetryRead = 6,                                         ///< Nand Retry Read By Physical Address
    cNandCMDResponse,                                           ///< Nand Command Response
    cNandSBRead    = 0xA,                                       ///< Nand Soft Bit Read By Physical Address
} MediaSrsOpCode_t;

/// Media read retry type
typedef enum
{
    cMedia1bitReadRetry,                                       ///< 1-bit read retry
    cMediaDeepRetry,                                           ///< Deep retry
    cMediaRetryEnd
} MediaReadRetryType_t;

/// Media deep retry bin index generation mdoe
typedef enum
{
    cMediaBinIndexGenAlgorithmMode,                            ///<  Specify using algorithm mode to generate the BIN index
    cMediaBinIndexDirectMode,                                  ///< Specify using direct mode to generate the BIN index
    cMediaBinIndexModeEnd
} MediaBinIndexGenMode_t;

/// Resource linking or not during the read retry
typedef enum
{
    cRetryWithResourceLink,                                     ///< Read retry with source linking
    cRetryWithoutResourceLink,                                  ///< Read retry without source linking
    cRetryResourceLinkEnd
} RetryResourceLinkType;

/// Debug Mode
enum
{
    DBG_MODE_SINGLE_PLANE = B_0,
    DBG_MODE_MULTI_PLANE  = (DBG_MODE_SINGLE_PLANE << 1),
    DBG_MODE_SLC          = (DBG_MODE_MULTI_PLANE  << 1),
    DBG_MODE_ECC_SCAN     = (DBG_MODE_SLC          << 1),
    DBG_MODE_CNT          = (DBG_MODE_ECC_SCAN     << 1)
};

#if (MEDIA_TRACK_JOB_TIME)
typedef struct
{
    uint32_t tick;
    uint32_t time;
    uint32_t op;
    uint32_t die;
} MediaTime_t;
#endif

#if (MEDIA_TRACELOG == TRUE)
#pragma pack(1)
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t auframe    : 2;    // [ 1: 0] start AU frame
        uint32_t subpage    : 2;    // [ 3: 2] page
        uint32_t plane      : 2;    // [ 5: 4] plane
        uint32_t ru         : 11;   // [16:6]  RU
        uint32_t wl         : 9;    // [25: 17] WL
        uint32_t offset     : 4;    // [29:26] # of AUs per Page
        uint32_t xlc        : 2;    // [31:30]
    };
} MCA_t; // Media Context Address 4bytes
#pragma pack()
COMPILE_ASSERT(sizeof(MCA_t) == (4), "MCA_t size shall be 4 Bytes.");

#pragma pack(1)
typedef struct
{
    /// @brief dw0
    uint32_t jobIdx;

    /// @brief dw1
    uint32_t nandOp         : 8;   ///< [7:0]   Assign nand operation
    uint32_t auCnt          : 8;   ///< [15:8]  Assign AU count
    uint32_t auId           : 8;   ///< [23:16] Assign AU index
    uint32_t dataformat     : 6;   ///< [29:24] Au Format
    uint32_t MMH            : 2;   ///< [31:30] MMH Mode Select (0: Link-List, 1: Queue, 2: Drop)

    /// @brief dw2
    uint32_t trackId        : 11;  ///< [10:0]  Track ID
    uint32_t flowCtrl       : 2;   ///< [12:11] Control Mode (HWLL:0 / FWLL:1)
    uint32_t rim            : 2;   ///< [14:13] RAID ID Incremental Mode
    uint32_t raidCmd        : 4;   ///< [18:15] RAID Command
    uint32_t startRaidId    : 11;  ///< [29:19] Start RAID ID
    uint32_t rsvd           : 2;   ///< [31:30]

    /// @brief dw3
    uint32_t descId;                ///< Descriptor ID

    /// @brief dw4
    uint32_t hwErrorCnt;            ///< HW Error Count

} TraceLogFclInfo_t;
#pragma pack()
COMPILE_ASSERT(sizeof(TraceLogFclInfo_t) == (TRACELOG_S1_SIZE_FCLINFO), "TraceLogFclInfo_t size not match.");

#pragma pack(1)
typedef struct
{
    /// @brief dw0
    uint32_t jobAddr;

    /// @brief dw1
    uint32_t jobOp  :    8;
    uint32_t css    :    8;
    uint32_t pool   :   16;

    /// @brief dw2
    uint32_t fid    :   16;
    uint32_t cmdIdx :   16;

    /// @brief dw3
    uint32_t rid        :   10;
    uint32_t eraseCnt   :   16;
    uint32_t auFmt      :   6;

} TraceLogJobInfo_t;
#pragma pack()
COMPILE_ASSERT(sizeof(TraceLogJobInfo_t) == (TRACELOG_S1_SIZE_JOBINFO), "TraceLogJobInfo_t size not match.");

#pragma pack(1)
typedef struct
{
    uint32_t dw0;
    uint32_t dw1;
    uint32_t dw2;
    uint32_t dw3;
    uint32_t dw4;
    uint32_t dw5;

} TraceLogErrorQueue_t;

#pragma pack()
COMPILE_ASSERT(sizeof(TraceLogErrorQueue_t) == (TRACELOG_S1_SIZE_ERROR_QUEUE_INFO), "TraceLogErrorQueue_t size not match.");

#pragma pack(1)
typedef struct
{
    MCA_t mca;                       ///  4B
    uint8_t die;                     ///  1B
    uint8_t cpuId;                   ///  1B
    uint8_t planSts;                 ///  1B
    TraceLogJobInfo_t jobInfo;       /// 16B
    TraceLogErrorQueue_t errorQueue; /// 24B
    uint8_t rsvd;                    ///  1B
} TraceLogErasProgErr_t;
#pragma pack()
COMPILE_ASSERT(sizeof(TraceLogErasProgErr_t) == (TRACELOG_S1_SIZE_ERASPROG_ERROR), "TraceLogErasProgErr_t size not match.");

#pragma pack(1)
typedef struct
{
    MCA_t mca;                      /// 4B
    uint8_t die;                    /// 1B
    TraceLogJobInfo_t jobInfo;      /// 16B
    uint8_t errorBmp;               /// 1B
    uint8_t readAuFrameCnt;         /// 1B
    uint8_t retryLevel;             /// 1B
} TraceLogRSCorrection_t;
#pragma pack()
COMPILE_ASSERT(sizeof(TraceLogRSCorrection_t) == (TRACELOG_S0_SIZE_READ_RS_CORRECTION), "TraceLogRSCorrection_t size not match.");

#pragma pack(1)
typedef struct
{
    MCA_t mca;                       /// 4B
    uint8_t die;                     /// 1B
    uint8_t cpuId;                   /// 1B
    TraceLogJobInfo_t jobInfo;       /// 16B
    uint8_t errorBmp;                /// 1B
    uint8_t readAuFrameCnt;          /// 1B
    uint8_t retryLevel;              /// 1B
    uint8_t erasePage;               /// 1B
    uint8_t shiftValue[4];           /// 4B
    uint16_t status;                 /// 2B
} TraceLogUNCReadErr_t;
#pragma pack()
COMPILE_ASSERT(sizeof(TraceLogUNCReadErr_t) == (TRACELOG_S1_SIZE_READ_UNC_ERROR), "TraceLogUNCReadErr_t size not match.");

#pragma pack(1)
typedef struct
{
    MCA_t mca;                       /// 4B
    uint8_t die;                     /// 1B
    uint8_t cpuId;                   /// 1B
    TraceLogJobInfo_t jobInfo;       /// 16B
    TraceLogErrorQueue_t errorQueue; /// 24B
    uint8_t id;                      /// 1B
    uint8_t rsvd;                    /// 1B
} TraceLogUnexpectedReadError_t;
#pragma pack()
COMPILE_ASSERT(sizeof(TraceLogUnexpectedReadError_t) == (TRACELOG_S1_SIZE_READ_Unexpected_ERROR), "TraceLogUnexpectedReadError_t size not match.");

#pragma pack(1)
typedef struct
{
    MCA_t mca;
    uint8_t die;
    uint8_t errorBmp;
    uint8_t retryLevel;
    uint8_t llrTable;
    uint8_t errorRSFrameCnt[2];
    uint8_t rsvd[2];
    uint32_t deCodeStatus;
} TraceLogSBCorrectionFail_t;
#pragma pack()
COMPILE_ASSERT(sizeof(TraceLogSBCorrectionFail_t) == (TRACELOG_S1_SIZE_SOFTBIT_FAIL), "TraceLogSBCorrectionFail_t size not match.");

#pragma pack(1)
typedef struct
{
    MCA_t mca;                          //4B
    uint8_t die;                        /// 1B
    uint8_t cpuId;                      /// 1B
    TraceLogFclInfo_t  fclInfo;         //20B
    TraceLogErrorQueue_t errorQueue ;   //24B
    uint8_t            rsvd[2];         //2B
} TraceCmdAbort_t;                      //52B
#pragma pack()
COMPILE_ASSERT(sizeof(TraceCmdAbort_t) == (TRACELOG_S1_SIZE_CMD_ABORT), "TraceCmdAbort_t size not match.");

#pragma pack(1)
typedef struct
{
    MCA_t mca;                       /// 4B
    uint8_t die;                     /// 1B
    uint8_t cpuId;                   /// 1B
    TraceLogJobInfo_t jobInfo;       /// 16B
    uint8_t rsvd[2];                 /// 2B
} TraceLogInvalidParameter_t;
#pragma pack()
COMPILE_ASSERT(sizeof(TraceLogInvalidParameter_t) == (TRACELOG_S1_SIZE_INVALID_PARAMETER), "TraceLogInvalidParameter_t size not match.");

#pragma pack(1)
typedef struct
{
    MCA_t mca;                  //4B
    uint8_t die;                //1B
    TraceLogJobInfo_t jobInfo;  //16B
    uint8_t errorBmp;           //1B
    uint8_t readAuFrameCnt;     //1B
    uint8_t shiftValue[4];      //4B  //[VT_D_NUM=4]
    uint16_t DeltaValue[3][6];  //36B //[VT_VALLEY_NUM=3][VT_SHIFTREAD_ROW-1=7-1]
    uint8_t subpage;            //1B
} TraceLogVthTracking_t;        //64B
#pragma pack()
COMPILE_ASSERT(sizeof(TraceLogVthTracking_t) == (TRACELOG_S0_SIZE_VTH_TRACKING), "TraceLogVthTracking_t size not match.");
#endif

typedef struct
{
    uint32_t    stepBmp;
} TraceLogMediaInitInfo_t;

#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
typedef union
{
    uint8_t all[12];
    struct
    {
        uint32_t offset   : 4;             ///< # of AUs per Page
        uint32_t plBmp    : 4;
        uint32_t page     : NAND_PAGES_PER_BLOCK_BITS;          ///< # of Pages Per Block
        uint32_t plane    : NAND_PLANES_BITS;                   ///< # of Planes
        uint32_t block    : NAND_BLOCKS_PER_PLANE_BITS;         ///< # of Blocks per Plane
        uint32_t rsvd0    : (32 - 8 - NAND_PAGES_PER_BLOCK_BITS - NAND_PLANES_BITS - NAND_BLOCKS_PER_PLANE_BITS);

        uint32_t blockP1  : NAND_BLOCKS_PER_PLANE_BITS;
        uint32_t blockP2  : NAND_BLOCKS_PER_PLANE_BITS;
        uint32_t rsvd1    : (32 - NAND_BLOCKS_PER_PLANE_BITS - NAND_BLOCKS_PER_PLANE_BITS);

        uint32_t blockP3  : NAND_BLOCKS_PER_PLANE_BITS;
        uint32_t channel  : 4;                                  ///< 16 Channels (TODO:Depends on SoC)
        uint32_t ce       : 4;                                  ///< 16 CE including LUN bit (Depends on Board Configuration)
        uint32_t lun      : 4;                                  ///< 16 LUN
        uint32_t rsvd2    : (32 - NAND_BLOCKS_PER_PLANE_BITS - 12);
    } fields;
} L2pFormat_t;
#else
typedef union
{
    uint8_t all[8];
    struct
    {
        uint32_t offset   : 4;                                   ///< # of AUs per Page
        uint32_t plBmp    : 4;
        uint32_t page     : NAND_PAGES_PER_BLOCK_BITS;          ///< # of Pages Per Block
        uint32_t plane    : NAND_PLANES_BITS;                   ///< # of Planes
        uint32_t block    : NAND_BLOCKS_PER_PLANE_BITS;         ///< # of Blocks per Plane
        uint32_t rsvd0    : (32 - 8 - NAND_PAGES_PER_BLOCK_BITS - NAND_PLANES_BITS - NAND_BLOCKS_PER_PLANE_BITS);

        uint32_t blockP1  : NAND_BLOCKS_PER_PLANE_BITS;
        uint32_t channel  : 4;                                  ///< 16 Channels (TODO:Depends on SoC)
        uint32_t ce       : 4;                                  ///< 16 CE including LUN bit (Depends on Board Configuration)
        uint32_t lun      : 4;                                  ///< 16 LUN
        uint32_t rsvd1    : (32 - NAND_BLOCKS_PER_PLANE_BITS - 4 - 4 - 4);
    } fields;
} L2pFormat_t;
#endif

// AU Error Code for completion status (Media->FTL)
typedef enum
{
    cSuccess       = 0,                                     ///< Success
    cErasedAU,                                              ///< Erased AU Error
    cUncorrectable,                                         ///< Uncorrectable Error
    cOverlimit,                                             ///< Over-limit Error
    cHwllErr,                                               ///< HWLL read path Error
    cProgramOpErr  = 0x10,                                  ///< Program Operation Error
    cMpeccErr,                                              ///< Encode Mpecc Error
    cEraseOpErr    = 0x20,                                  ///< Erase Operation Error
    cGeneralErr    = 0x30                                   ///< General Error
} AuErrorCode_t;

// Media IPC queue type
typedef enum
{
    cIoCmdQueue    = 0,                                     ///< IPC IO command queue
    cIoStatusQueue,                                         ///< IPC IO status queue
    cAdminCmdQueue,                                         ///< IPC command status queue
    cAdminStatusQueue,                                      ///< IPC Admin status queue
} MediaIpccQueue_t;

// Where are Media IO commands from
typedef enum
{
    cMediaIoCmdFromDp0 = 0,
    cMediaIoCmdFromDp1,
} MediaIoCmdFromDp_t;

/// Admin completion pending infomation
typedef struct
{
    uint8_t cqPendingCnt;                                             ///< Media admin CQ pending count
    uint8_t cqPendingWrIdx;                                           ///< Media admin CQ pending context write index
    uint8_t cqPendingRdIdx;                                           ///< Media admin CQ pending contest read index
    IpcAdminStatusEntry_t cqPendingInfo[MAX_ADMIN_CQ_PENDING_CNT];    ///< Media admin CQ pending information
} MediaAdminPendInfo_t;

typedef union
{
    uint32_t dw;
    struct
    {
        uint32_t rim            : MEDIA_CTX_RIM_BITS;                       ///< RAID ID Incremental Mode
        uint32_t raidCmd        : MEDIA_CTX_RAIDCMD_BITS;                   ///< RAID Command
        uint32_t startRaidId    : MEDIA_CTX_STARTRAIDID_BITS;               ///< Start RAID ID
        uint32_t reserved       : 15;                                       ///< reserved
    };
} MediaRaidInfo_t;

typedef struct
{
    union
    {
        uint32_t dw[5];
        struct
        {
            //------------------------ DW0 ------------------------
            uint32_t        status              : 8;                        ///< Command Status
            uint32_t        abortStatus         : 8;                        ///< Abort Status
            uint32_t        planeStatus         : 4;                        ///< Plane Status
            uint32_t        chainType           : 2;                        ///< Chain Type
            uint32_t        programDone         : 1;                        ///< Program done, 0: Not done, 1: Done
            uint32_t        notiQueueEnable     : 1;                        ///< 0: Not use Notification Queue, 1: Use Notification Queue
            uint32_t        dbugMode            : 8;                        ///< Debug mode

            //------------------------ DW1 ------------------------
            uint32_t        ioOpCode            : MEDIA_CTX_OPC_BITS;       ///< IO OP code (4)
            uint32_t        hostCmdIndex        : MEDIA_CTX_HCMD_BITS;      ///< Host Command ID (10)
            uint32_t        dataFormat          : MEDIA_CTX_FMT_BITS;       ///< AU Format (5)
            uint32_t        MMH                 : MEDIA_CTX_MMH_BITS;       ///< MMH Mode Select (0: Link-List, 1: Queue, 2: Drop)
            uint32_t        xlcMode             : MEDIA_CTX_XLC_BITS;       ///< XLC mode (0:non-SLC, 1:SLC mode)
            uint32_t        planeCount          : MEDIA_CTX_PLC_BITS;       ///< Plane count (4)
            uint32_t        retryCnt            : MEDIA_CTX_RRC_BITS;       ///< Read retry count (5)
            uint32_t        debugPrintDisable   : 1;                        ///< 0: Enable debug print, 1: Disable debug print

            //------------------------ DW2 ------------------------
            uint32_t        zlCmd               : MEDIA_CTX_ZL_BITS;        ///< Zero read (1)
            XferFlowCtrl_t  flowCtrl            : MEDIA_CTX_FLC_BITS;       ///< FWLL or HWLL (1)
            uint32_t        auCount             : MEDIA_CTX_AUC_BITS;       ///< Up to 255 aus, not zero based (8)
            uint32_t        auIdx               : MEDIA_CTX_AUIDX_BITS;     ///< Start AU Index (8)
            uint32_t        ssdResourceLink     : MEDIA_CTX_SSDLK_BITS;     ///< SSD resource link (1)
            int32_t         errBitCorCount      : 13;                       ///< Error bits correction count if AES enabled in descriptor (for Dll Sweep)

            //------------------------ DW3 ------------------------
            MediaRaidInfo_t raidInfo;                                       ///< RAID command configuration

            //------------------------ DW4 ------------------------
            uint32_t        *pBuffer;
        };
    };

    //------------------------ DW5 to DW7 ------------------------
    union
    {
        L2pFormat_t l2p;
        #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
        uint8_t l2p_all[12];
        #else
        uint8_t l2p_all[8];
        #endif
    } u;
} MediaCtx_t;
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
COMPILE_ASSERT(sizeof(MediaCtx_t) == (8 * 4), "MediaCtx_t size shall be (8 * 4) bytes");
#else
COMPILE_ASSERT(sizeof(MediaCtx_t) == (7 * 4), "MediaCtx_t size shall be (8 * 4) bytes");
#endif

#if 0
/// Media Information type
typedef struct
{
    //FCL part
    uint32_t freeDescriptorCnt;                                                       ///< free descriptor count
    uint32_t totalDescriptorCnt;                                                      ///< total descriptor count
    uint32_t activeMediaCtxCnt;                                                       ///< active media context count

    uint32_t freeWriteSsdCnt[MAX_HW_CHANNEL_NUM / _MEDI_CORES_];                                 ///< Free Write SSD count per channel
    uint32_t freeReadSsdCnt[MAX_HW_CHANNEL_NUM / _MEDI_CORES_];                                  ///< Free Read SSD count per channel
    LinkHeadTail_t pendingFclCmdList[MAX_HW_CHANNEL_NUM * MAX_LJP_NUM / _MEDI_CORES_];    ///< Pending FCL command lists
    uint32_t pendingFclCmdCnt[MAX_HW_CHANNEL_NUM * MAX_LJP_NUM / _MEDI_CORES_];           ///< Pending FCL command count

    //FTL part

}MediaInfo_t;
#endif

/// Sparse Buffer List structure
typedef struct
{
    uint64_t    startAddrBufferList;    ///< Sparse Start Buffer List
    uint64_t    endAddrBufferList;      ///< Sparse End Buffer List
} SparseBufferList_t;

typedef void (*CompletionHandler_t)(void*);         ///< Fcl completion handler function pointer
///  @brief FCL command type
typedef struct
{
    MediaCtx_t*          pMediaCtx;                     ///< DW0
    IoAttributes_t       attributes;                    ///< DW1
    DsmErrorEntry_t*     hwErrorContent;                ///< DW2

    uint16_t             index;                         ///< DW3 FCL Cmd Index, also use for TAA cmd ID of IO write
    uint16_t             nandOp;                        ///< DW3 Assign nand operation

    union                                               ///< DW4 - DW6
    {
        struct
        {
            CompletionHandler_t  pCmpHandler;           ///< completion handler function pointor
            uint32_t             jobIdx;
            uint32_t             hwErrorCount;
        };
        struct
        {
            uint32_t             genericData[3];
        };
    };
} FclCmd_t;

/// FCL structure manage all the global variable
/// attention: putting all the global variable in the follow structure, the variable that FCL and FTL use.
typedef struct
{
    // media share global variable
    MediaCtx_t mediaCtx[MAX_NUM_OF_FCL_CMD];
    SparseBufferList_t buffList[MAX_NUM_OF_SPARE_BUFF_LIST];

    // Fcl global variable
    FclCmd_t fclCmd[MAX_NUM_OF_FCL_CMD];
    NandPkgTopInfo_t nandPkgTopoInfo;                  ///< Nand Package Topo information
    uint32_t fclEcuMaxAuSize;
    FclLibFlcInfo_t flcTopInfo;
    FcllibEcuAuFmtMgr_t flcEcuAuFmtInfo[cMediaAuEcuFmtEnd];
    MediaAdminPendInfo_t adminPendingInfo;
} Fcl_t;

#if (MEDIA_DRR_ENABLE == FALSE)
#define SCHEDULER_MAX_CNT                     ((gNfInfo.numDie / BE_CPU_NUM) + 1)
#define SCHEDULER_FIO_OFST(M)                 (((FioJob_t*)(M))->fid)
#define SCHEDULER_OFST_MSG(O)                 ((FioJob_t*)((O >= FIO_MAX_JOB_NUM) ? &pRRJobBuf[(O - FIO_MAX_JOB_NUM)]: &gFioJobBuf[O]))


typedef enum
{
    cReadHigh    = 0,
    cReadLow,
    cWriteErase,
    cSchedulerQueueCnt,
} SchedulerQueue_t;

typedef struct
{
    uint32_t   head;
    uint32_t   tail;
} SchedulerFio_t;

typedef struct
{
    SchedulerFio_t queue[cSchedulerQueueCnt];
    uint32_t       queueCnt[cSchedulerQueueCnt];
} QueueInfo_t;

typedef struct
{
    uint32_t fctTotalCnt      :8;
    uint32_t fctLowPriCnt     :8;
    uint32_t fctWriteEraseCnt :8;

    uint32_t fctHighCompleteCnt :8;

    QueueInfo_t queueInfo;
} JobScheduler_t;
#endif

/// @brief Abort structure manage all the host command abort
typedef struct
{
    uint32_t hostCmdAbortBm[MAX_HOST_CMD_CNT / 32];                   // The abort host command, set and clear by front end
    uint32_t hostCmdCanAborInFctdBm[MAX_HOST_CMD_CNT / 32];           // The host command which can be aborted in FCT side
    uint32_t unReleaseFclCmdDueToAbortBm[MAX_NUM_OF_FCL_CMD / 32];    // The unrelease FCL command due to abort
} MediaAbortMgr_t;

/// @brief Nand Analysis Info Structure
typedef struct
{
    uint8_t value[18960];
} NandColumnDiagnosisInfo_t;

typedef struct
{
    uint32_t dac[138];
} NandBlockDiagnosisInfo_t;

typedef struct
{
    NandColumnDiagnosisInfo_t dac;
    NandBlockDiagnosisInfo_t  wl;
} MediaNandAnalysisInfo_t;

// data structures used for Media Performance measurement
typedef enum
{
    cMediaPopWriteCmd2PushDesc = 0,
    cMediaGetTrkCompl2TaaWriteReq,
    cMediaPopWriteIoCmd2ExitFtl,
    cMediaTaaWriteCmpl2PushStt,
    cMediaReadPerfDataEnd
} MediaWritePerfDataType_t;

typedef enum
{
    cMediaPopReadCmd2TaaReadReq = 0,
    cMediaTaaReadCmpl2PushDesc,
    cMediaGetTrkCompl2PushStt,
    cMediaPopReadCmd2ExitFtl,
    cMediaWritePerfDataEnd
} MediaReadPerfDataType_t;
//COMPILE_ASSERT(cMediaReadPerfDataEnd == cMediaWritePerfDataEnd, "cMediaReadPerfDataEnd shall be equal to cMediaWritePerfDataEnd");

typedef union
{
    struct
    {
        uint32_t hostCmdId                      :9;             //Host command ID
        MediaWritePerfDataType_t dataType       :4;             //Write Performance data type
        uint32_t reserved                       :19;            //Reserved
        uint32_t cpuCycles;                                     //Cpu cycles
    }w; //For write
    struct
    {
        uint32_t hostCmdId                      :9;             //Host command ID
        MediaReadPerfDataType_t dataType        :4;             //Read Performance data type
        uint32_t reserved                       :19;            //Reserved
        uint32_t cpuCycles;                                     //Cpu cycles
    }r; //For read
} MediaPerfData_t;

/// @brief Counters for Performance measurement
typedef struct
{
    // FTL prerformance measurement
    struct
    {
        uint64_t popIoCmd;                                      ///< Record the CPU cycles when a new entry is found in the IPCC Queue which is between Data Processor0/1 and Media Core0/1/2/3
        uint64_t submitReadTaaReq;                              ///< Record the CPU cycles after FTL pushes the table updated command into the TAA Queue for Read cmd
        uint64_t getReadTaaCompl;                               ///< Record the CPU cycles after a new entry is found in the TAA Status Queue
        uint64_t pushIoStt;                                     ///< Record the CPU cycles after FTL pushes the IO status to the IPCC queue which is between Media Core0/1/2/3 and Data Processor0/1
        uint64_t exitFtl;                                       ///< Record the CPU cycles when the FTL process is completed
    }ftlPerfCounter;

    // FCL performance measurement
    struct
    {
        uint64_t pushDesc;                                      ///< Record the CPU cycles after fill the Descriptor and extension information into the DSM Queues
        uint64_t getTrkCompl;                                   ///< Record the CPU cycles when a new entry in the Track Completion Queue is found
        uint64_t submitWriteTaaReq;                             ///< Record the CPU cycles when a new entry is pushed in the TAA request Queue for write command
        uint64_t getWriteTaaCmpl;                               ///< Record the CPU cycles when a new entry in the TAA Completion Queue is found for write command
    }fclPerfCounter;
} MediaPerfCounter_t;
COMPILE_ASSERT(sizeof(MediaPerfCounter_t) == (8 * 9), "MediaPerfCounter_t size shall be (8 * 9) bytes");

/// SYNC Queue status
typedef enum
{
    cSyncCmdInvalidate = 0,
    cSyncCmdComplete= 1,
    cSyncCmdRequested = 0x80,
} SyncCmdStat_t;

/// SYNC Command attribute
typedef struct
{
    Msg_t msg;
    SyncCmdStat_t syncCmdStat;
} SyncMsgUart2Media_t;

/// SYNC Queue ID
typedef enum
{
    cSyncUart2MediaSq = 0,                                       ///< Sync Submission Queue (Uart Monitor -> Media)
    cSyncMedia2UartCq,                                           ///< Sync Completion QUeue (Media -> Uart Monitor)
} SyncQueue_t;

/// @brief SET Media Meta Handle
enum
{
    cMMHLinkList = 0,
    cMMHAuxQueue,
    cMMHAuxDrop,
};

typedef struct
{
    S8  FT0FwRev[8];
    S8  HRTFwRev[8];
}MafVersionInfo_t;
COMPILE_ASSERT(sizeof(MafVersionInfo_t) == 16, "please align to 4 bytes!");


enum
{
    dmac_XorGeneralCmd = 0,
    dmac_XorBitCountCmd
};

enum
{
    dmac_Xor = 0,
    dmac_Or,
    dmac_And,
};

enum
{
    dmac_CntZero = 0,
    dmac_CntOne,
};

/// PRE Check NAND Capacity by Dram size
enum
{
    cNandCap_4T = 0,
    cNandCap_8T,
    cNandCap_16T
};

enum
{
    cNandMaxCe_4T  = 2,
    cNandMaxCe_8T  = 2,
    cNandMaxCe_16T = 4
};
//-----------------------------------------------------------------------------
//  Public variable define
//-----------------------------------------------------------------------------
extern Fcl_t               gFcl;
extern NvmeSsd_t*          gSsdTable;
extern uint16_t            gFclCmdUsedCnt;
extern uint8_t             gActiveDie[FW_MAX_SUPPORTED_DIES];
extern uint32_t            gCmdShiftRd;
extern uint32_t            gMediaNoIpccCnt;

#if (MEDIA_TRACK_JOB_TIME)
extern MediaTime_t*        gMediaTime;
#endif

#if (MEDIA_SUSPEND_DBG == ENABLE)
extern uint32_t            gRdCnt[FW_MAX_SUPPORTED_CHANNELS][2];
extern uint8_t             gSuspendCnt[FW_MAX_SUPPORTED_CHANNELS][2];
#endif

#if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
//extern uint32_t            gOpenRow[FW_MAX_SUPPORTED_DIES * FW_MAX_SUPPORTED_PLANES];
extern uint32_t            *gOpenRow;
#endif
extern NfInfo_t            gNfInfo;
extern uint8_t             gNandCap;

extern uint8_t*            gProgErasePushed;
extern uint8_t*            gInternalReadPushed;

extern MediaNandAnalysisInfo_t *gNandAnalysis;

#if (NAND_TEMPERATURE_DETECT == TRUE)
typedef struct
{
    uint16_t currentDie;
    uint16_t issueCnt;

} NandTemperatureInfo_t;

extern NandTemperatureInfo_t gNandTemperatureInfo;
extern uint16_t gTempDieLimit;
#endif
extern uint64_t* gXorCopyTest;
extern uint64_t* gXorCopyTestOutput;
//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------

#if (MEDIA_TRACELOG == TRUE)
void Media_TraceLogRecordErasProgError(FclCmd_t *pFclCmd);
void Media_TraceLogRecordReadUnexpectedError(FioJob_t *pJob, FclCmd_t* pFclCmd ,uint32_t id);
void ReadRetry_TraceLogRecordReadUncError(FioJob_t *pJob);
void ReadRetry_TraceLogRecordReadRSCorrection(FioJob_t *pJob, uint16_t status, uint16_t retryLevel);
void Media_TraceLogRecordCmdAbort(FclCmd_t *pFclCmd, DsmErrorEntry_t* pError , uint32_t descId);
void ReadRetry_TraceLogRecordNPDReadError(FioJob_t *pJob);
void Media_TraceLog_Invalid_Parameter(FioJob_t *pJob);
#if (RR_VTH_TRACK==TRUE)
void ReadRetry_TraceLogRecordReadVth(FioJob_t *pJob);
#endif
#endif
//-----------------------------------------------------------------------------
/**
    @brief Media side initialization

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Media_ManualOneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    Media - Start Task

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void Media_StartTask(void);

//-----------------------------------------------------------------------------
/**
    Media - Start Task

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void MediaMon_StartTask(void);

//-----------------------------------------------------------------------------
/**
    @brief Media side Process Job

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint8_t Media_ProcessJob(void);

Error_t Media_IssueJob(FioJob_t* pJob);

ATTR_ALWAYS_INLINE void MediaReadJobToCtx(uint32_t die, uint32_t paaAddr, L2pFormat_t *pL2pAddr); // read

ATTR_ALWAYS_INLINE void MediaPaaToCtx(Paa_t paa, L2pFormat_t *pL2pAddr);                          // SLC, FIO_F_NANDDBG

void Media_DumpPlp(void);

#if (XOR_CQ_ENABLE_CPU == TRUE)
extern void Media_ProcXorCb(void *argv);
#endif

#ifdef __cplusplus
}
#endif

void MFG_OneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    @brief Media Timer Handler

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
void             Media_TimerHandlerPeriodic(void);
#endif

#if (MEDIA_DRR_ENABLE == FALSE)
#if ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
void Scheduler_Dump(uint32_t para0);
ATTR_ALWAYS_INLINE Error_t Scheduler_IssueJob(FioJob_t* pJob);
FioJob_t* Scheduler_PopJob(uint32_t die, uint32_t queue);
void Scheduler_PushJobHead(uint32_t die, uint32_t queue, FioJob_t* pJob);
#endif
#endif
