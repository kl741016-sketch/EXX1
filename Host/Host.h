// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This file contains information that is confidential and proprietary to Marvell
//  International Ltd. Commercial use of this code is subject to licensing terms
//  and is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates. Distribution subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

#pragma once

//=============================================================================
//
//! @file Host.h
//! @brief Header file of Host.
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "KernelUser.h"
#include "Ipc.h"
//#include "NvmeIrq.h"
#include "NvmeFetchCmd.h"
#include "HalNvme.h"
#include "SharedRegion.h"
#include "TargetRef.h"
#include "HalPcieLink.h"
#include "HalApb.h"
#include "HalNvme.h"
//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------
#define HOST_LOG_DUMP                           FALSE

#define HOST_PROTOCOL_FIBER_MAX_COUNT           7
#define DATA_PROCESSOR_FIBER_MAX_COUNT          6
#define QOS_CMPL_FIBER_MAX_COUNT                3
COMPILE_ASSERT(16 >= HOST_PROTOCOL_FIBER_MAX_COUNT + DATA_PROCESSOR_FIBER_MAX_COUNT + QOS_CMPL_FIBER_MAX_COUNT, "Fiber count per core should be less than MAX_FIBRE_NUMBER_PER_CORE!");
#define NVME_FWIA_SIG                           (0x46574941) //signature "FWIA"
#define NVME_INIT_SIG                           (0x46574942) //signature "NVMe"

#define NVME_MAJOR_VER_NUM                      (0x0002) // Indicates the major version is “2”
#define NVME_MINOR_VER_NUM                      (0x0000) // Indicates the minor version is “0”.

//#define SINGLE_PF_QUEUE (NUMBER_OF_HW_IO_QUEUE / MAX_SUPPORT_FUNCTION) + 1;
#define SINGLE_PF_QUEUE_NUM_PER_FUNC            (NUMBER_OF_FW_IO_QUEUE + 1)  //(NUMBER_OF_HW_IV / MAX_SUPPORT_FUNCTION)
#define MULTI_PF_QUEUE_NUM_PER_FUNC             (NUMBER_OF_HW_IV / NUMBER_OF_HW_PCIE_PF)
#define SRIOV_QUEUE_NUM_PER_FUNC                (NUMBER_OF_HW_IV / (NUMBER_OF_HW_PCIE_VF + MIN_SUPPORT_FUNCTION))

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
//////////////////////////////////PCIe Configuration /////////////////////////////////////////////////
//////////////////////////////////NVMe Configuration/////////////////////////////////////////////////
#define MAX_SUPPORT_FUNCTION                    (NUMBER_OF_HW_FUNC)
#define MIN_SUPPORT_FUNCTION                    (1)
#define DP_CORE_NUM                             (FWIA_EN ? 2 : 1)
#define HOST_MDTS                               ( 128 * KBYTE)//(2 * MBYTE)
#define MAX_TRANSFER_SIZE_PER_CHUNK             ( 128 * KBYTE)
#define HOST_MAX_ACTIVATED_CMD_NUM              (DDR_NOT_AVAILABLE? 4 : (NUMBER_OF_HW_IO_CMD))
#define WRITE_CACHE                             (ON)
#define READ_MODE                               cXferHwll//((_MEDI_CORES_ == 0)? cXferFwll : cXferHwll)
#define SUPPORTED_FUNCTION_NUM                  ((_PCIE_MULTI_PF_NUM_ != 0)? _PCIE_MULTI_PF_NUM_ : NUMBER_OF_HW_FUNC)
//#define QUEUE_NUM_PER_FUNCTION                  ((NUMBER_OF_FW_IO_QUEUE / (NUMBER_OF_HW_PCIE_VF + MIN_SUPPORT_FUNCTION)) + 1)//((NUMBER_OF_FW_IO_QUEUE / SUPPORTED_FUNCTION_NUM) + 1)
#define FW_IO_QUEUE_NUM_PER_FUNCTION            (NUMBER_OF_FW_IO_QUEUE / (NUMBER_OF_HW_PCIE_VF + MIN_SUPPORT_FUNCTION))
#define HOST_MAX_MISC_CMD_NUM                   (64)

#define CMD_FMT                                 cNvmeCmdfCmdFmtMix     // Only support Mixed Format Mode in Exerciser
#define CMD_FMT_SIZE                            (sizeof(NvmeFwIoCmdFmtExt_t) / 4) // DW count

#define HWLL_PRI_MEM_SIZE                       (512 * KBYTE)
#define HWLL_PRI_MEM_AU_CNT                     (128)

#define CMB_BUF_SIZE                            (32 * MBYTE)   //SRS 32Mib
#define CMB_BUF_SIZE_UNIT_MODE                  (cCmbSizeUnit4K)
#define CMB_LOC_OFFSET                          (0)
#define CMB_DATA_TYPES_SUPPORT                  (cNvmeCmbSqCqPrp) //SRS
#define PMR_REG_SIZE                            (8 * MBYTE)


//////////////////////////////////SoC Workaround /////////////////////////////////////////////////
#define SOC_WORKAROUND_MC_SINGLE_AU_ISSUE_SSDD21548         (ENABLE)       //< multi-chunk can not trigger single AU
#define SOC_WORKAROUND_WRITE_ENGINE_MISS_8C_SSDD21606       (ENABLE)       //< write engine missing 0x8C error message
#define SOC_WORKAROUND_SWAP_APP_TAG_MASK_SSDD21648          (ENABLE)       //< PI App Tag Mask need to be swapped
#define SOC_WORKAROUND_NC_SINGLE_AU_ISSUE_SSDD21611         (cPrpFirmwareMonitoring)       //< Avoid to trigger single AU, either limit PRP resource usage or waiting for PRP Fetched before sending requests to media.
#define SOC_WORKAROUND_MC_WR_CH_MESS_UP_ISSUE_SSDD21619     (gSocRevision < SOC_REV_B0)    //< Multi-chunk write stress cause internal logic mess up different channe, which result in invalid PRP or data mismatch
#define SOC_WORKAROUND_LC_STUCK_AT_RE_0X24_SSDD21723        (ENABLE)
#define SOC_WORKAROUND_FPGA_HOTRST_OB_AXI_ISSUE_VAILSDK5034 ((HW_TYPE == HW_TYPE_FPGA) && (gSocRevision >= SOC_REV_B0)) //Vail FPGA B0 Pcie OutBound AXI R/W Counter has unfinished request when test hot reset during I/O
#define SOC_WORKAROUND_PERST_GLITCH_DETECTION               (ENABLE)
#define SOC_WORKAROUND_ISSUE_SSDD22153                      (ENABLE)

//////////////////////////////////FLR Configuration /////////////////////////////////////////////////
#define PORT0_MAX_FUNC_NUM                      MAX(NUMBER_OF_HW_PCIE_VF + 1, NUMBER_OF_HW_PCIE_PF)
#define FUNCEN_FLAG_ARRAY_SIZE                  (MAX_SUPPORT_FUNCTION / 32 + ((MAX_SUPPORT_FUNCTION % 32) ? 1 : 0))

////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief command base attributes (see HcmdAttr_t)
#define ATTR_PERF_CMD                           (((HcmdAttr_t){ .b.perfCmd    = true }).all)                    ///< Performance command
#define ATTR_OVERLAPPED                         (((HcmdAttr_t){ .b.overlapped = true }).all)                    ///< Can be overlapped command processing
#define ATTR_EOC_IMMEDIATE                      (((HcmdAttr_t){ .b.xferEoC = cXferEocImmediate }).all)          ///< End of Command immediately after transfer done
#define ATTR_EOC_MANUAL                         (((HcmdAttr_t){ .b.xferEoC = cXferEocManual }).all)             ///< End of Command manually after transfer done
#define ATTR_XFER_D2H                           (((HcmdAttr_t){ .b.xferDir = cXferD2h }).all)                   ///< Data transfer direction (Device to Host)
#define ATTR_XFER_H2D                           (((HcmdAttr_t){ .b.xferDir = cXferH2d }).all)                   ///< Data transfer direction (Host to device)
#define ATTR_XFER_NONE                          (((HcmdAttr_t){ .b.xferDir = cXferNone }).all)                  ///< Data transfer direction (None)
#define ATTR_XFER_BLOCK                         (((HcmdAttr_t){ .b.xferMode = cNvmeBlockTransferMode }).all)    ///< Block transfer mode
#define ATTR_XFER_DWORD                         (((HcmdAttr_t){ .b.xferMode = cNvmeDwordTransferMode }).all)    ///< DWORD transfer mode
#define ATTR_LBA64                              (((HcmdAttr_t){ .b.lba64 = true }).all)                         ///< 64 bit LBA
#define ATTR_NSID                               (((HcmdAttr_t){ .b.nsCheck = true }).all)                       ///< Namespace ID
#define ATTR_WRITE_PROTECT                      (((HcmdAttr_t){ .b.wp = true }).all)                            ///< Namespace write protect config
#define ATTR_SUP_ADMIN_MODE                     (((HcmdAttr_t){ .b.adminMode = true }).all)
#define ATTR_SAN_INPROGRESS                     (((HcmdAttr_t){ .b.sanInProgress= true }).all)                  ///< Sanitize In progress
#define ATTR_NOT_READY                          (((HcmdAttr_t){ .b.notReady= true }).all)                       ///< Namespace Not Ready
#define ATTR_FMT_INPROGRESS                     (((HcmdAttr_t){ .b.formatInProgress = true }).all)              ///< Format In Progress

#define IS_CQ_CREATED_FW(QINDEX)                (BA_TESTB_U32_L2M(gHostInfo.cqCreatedBitmap, QINDEX) != 0)
#define CREATE_CQ_FW(QINDEX)                    (BA_SET_U32_L2M(gHostInfo.cqCreatedBitmap, QINDEX))
#define DELETE_CQ_FW(QINDEX)                    (BA_CLR_U32_L2M(gHostInfo.cqCreatedBitmap, QINDEX))

#define IS_SQ_CREATED_FW(QINDEX)                (BA_TESTB_U32_L2M(gHostInfo.sqCreatedBitmap, QINDEX) != 0)
#define CREATE_SQ_FW(QINDEX)                    (BA_SET_U32_L2M(gHostInfo.sqCreatedBitmap, QINDEX))
#define DELETE_SQ_FW(QINDEX)                    (BA_CLR_U32_L2M(gHostInfo.sqCreatedBitmap, QINDEX))

//-----------------------------------------------------------------------------
//  Subsystem Definitions
//-----------------------------------------------------------------------------
#define NVME_DOMAIN_NUM                         1
/// @brief Nvme domain attribute
typedef struct
{
    uint32_t controllerIdBitmap[(NUMBER_OF_HW_FUNC + 31) / 32];       ///< controller id attached to domain;
} NvmeDomainAttr_t;

/// @brief Nvme subsystem attribute
typedef struct
{
    bool multipleDomainSupport;                          ///< multiple domain supported(MDS)
    NvmeDomainAttr_t nvmeDomainAttr[NVME_DOMAIN_NUM];    ///< pointer to domain attribute
} NvmeSubsystemAttr_t;

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
struct HostCmd_t;
// typedef void (*HcmdHandler_t)(void* pHostCmd);  ///< Host command handler function pointer, IO: pHostCmd<->HostCmd_t, Admin: pHostCmd<->HostAdminCmdCtx_t

/// @brief Host SSD Tables info of DP core
typedef struct
{
    uint32_t  baseAddress;       ///< SSD Table base address
    uint32_t  startSsdIndex;     ///< The SSD table start Index of the DP Core
    uint32_t  entryNum;          ///< The SSD table entry number of the DP Core
} SsdTalbeInfo_t;

/// @brief Host data cache information
typedef struct
{
    uint32_t  pDataCache;      ///< The data cache buffer address
    uint32_t  blockSize;          ///< the block buffer size
    uint32_t  blockNum;           ///< the total block number
} DataCacheInfo_t;

/// @brief Host Command Pending List.
typedef struct HostCmdPendingList_t
{
    LinkHeadTail_t list;                ///< command list
    uint32_t count;                     ///< command count
} HostCmdPendingList_t;

/// @brief Host Command Completion List.
typedef struct HostCmdCompletionList_t
{
    LinkHeadTail_t list;                ///< command list
    uint32_t count;                     ///< command count
} HostCmdCompletionList_t;

/// auto free buffer after finishing or not enumeration
// typedef enum AutoFreeBuffer_t
// {
//     cNoAutoFreeBuffer,     ///< do not free the supplied buffer
//     cAutoFreeBuffer        ///< free the supplied buffer after the command has finished
// } AutoFreeBuffer_t;

/// host data transfer done command completion options
// typedef enum XferEoc_t
// {
//    cXferEocAfterNotification,               ///< EOC shall be reported after the command callback function has been called.
//    cXferEocImmediate,                       ///< EOC shall be reported immediately after transfer done.
//    cXferEocManual,                          ///< EOC shall be reported manually.
//    cXferEocInvalid
// } XferEoc_t;

/// @brief Nvme data transfer mode
typedef enum NvmeTransferMode_t
{
    cNvmeBlockTransferMode = 0,       ///< Block size data transfer
    cNvmeDwordTransferMode = 1,        ///< Dword size data transfer
    cNvmeMultiChunkTransferMode       ///<Multi-chunk data transfer
} NvmeTransferMode_t;

/// @brief host command base attribute
// typedef union HcmdAttr_t
// {
//     uint32_t all;
//     struct
//     {
//         bool                perfCmd             : 1;            ///< performance command
//         uint16_t            errorPosted         : 1;            ///< error posted flag
//         bool                overlapped          : 1;            ///< Overlapped command processing
//         AutoFreeBuffer_t    autoFreeBuffer      : 1;            ///< automatic buffer deallocation before command completion
//         uint16_t            xferMode            : 2;            ///< Interface dependent transfer mode
//         XferEoc_t           xferEoC             : 2;            ///< host data transfer done command completion options
//         HostXferDirection_t xferDir             : 2;            ///< data transfer direction (0=D2H, 1=H2D, 2=)
//         uint16_t            type                : 2;            ///< command type
//         bool                lba64               : 1;            ///< ATTR_LBA64
//         bool                nsCheck             : 1;            ///< NS check (ATTR_NSID)
//         uint16_t            DuSizeSetByFw       : 1;            ///< FW set Data Unit size for Compare command.
//         uint16_t            reserved            : 1;            ///< Reserved
//         uint16_t            opCode;
//     } b;
// } HcmdAttr_t;
// COMPILE_ASSERT(sizeof(HcmdAttr_t) == 4, "Should be 4 bytes");

/// Host Command State
typedef enum HcmdState_t
{
    cHcmdStateAssigned,             ///< HCMD assigned with Cmd ID
    cHcmdStatePoolMcod,             ///< Push to MCOD (Insert)
    cHcmdStatePushToMcod,           ///< Push to MCOD (Insert)
    cHcmdStateIpccToBuffer,         ///< IPCC to Buffer
    cHcmdStatePostStatusToCc,       ///< Post status to completion core
    cHcmdStatePostCQ,               ///< Post CQ to Host
    cNumberOfcHcmdState             ///< Number of Host Cmd State
} HcmdState_t;

/// @brief NVMe Reset type
typedef enum HostResetMode_t
{
    cNvmeControllerReset=0,          ///< NVMe controller reset (CC.EN 1 to 0 or NSSR = "NVMe")
    cNvmeSubsystemReset,             ///< NVMe sub-system reset (NSSR = "NVMe")
    cFunctionLevelReset,             ///<  functional level reset
    cPcieResetFallingEdge,           ///< Power Fail indication on PERST# falling edge condition
    cPcieLinkDownInterrupt,          ///< link-down interrupt (register LINK_REQ_RST_NOT)
    cPcieWarmReset,                  ///< SOC Warm reset
    cVfFunctionLevelReset,
    cNumberOfReset
} HostResetMode_t;

/// @brief Host Command
typedef struct HostCmd_t
{
    DlinkEntry_t       entry;          ///< entry for link                                 //8B
    uint32_t           cmdId;          ///< Command index with FID/SQID (To be updated)    //4B
    Lba_t              lba_L;          ///< LBA (fixed block size, always 512B unit)       //4B
    Lba_t              lba_H;          ///< LBA (fixed block size, always 512B unit)       //4B

    HcmdAttr_t         attr;           ///< attribute                                      //4B
    HcmdHandler_t      fptr;           ///< function pointer                               //4B

    //TODO: need consider.
    uint32_t           totalNlb;       ///< total block count for large command            //4B
    uint32_t           leftNlb;        ///< left block count for large command transfer    //4B

    HcmdState_t        state;          ///< Host Cmd State                                 //4B
    Error_t            error;          ///< Error                                          //4B
    uint32_t           busy;           ///< Idle for new command                           //4B

    //TODO: need consider to move or optimaize.
    uint32_t           bufferStartAddr; ///< host data buffer address

    MiscInfo_t         miscInfo;
    //Send request to other core.
    IpcIoCmdEntry_t    xferEntry;      ///< command entry used by IPC queue to send request  //16B
    uint32_t           cid:16;
#if (TCG_ENABLE)
    uint32_t           tcgMbrRead:1;
    uint32_t           tcgZeroRead:1;
    uint32_t           rsvd:14;
#else
    uint32_t           rsvd:16;
#endif
    uint32_t           TrimTotalnb;
} HostCmd_t;
COMPILE_ASSERT(sizeof(HostCmd_t) == (92), "HostCmd_t size shall be 92, used for IPCC");

/// @brief Host Misc Command
typedef struct HostMisc_t
{
    DlinkEntry_t       entry;          ///< entry for link                                 //8B
    union
    {
        uint32_t           dw[10];
        struct
        {
            // DW[0:1]
            uint32_t opCode    :8;
            uint32_t qid       :8;
            uint32_t fid       :8;
            uint32_t state     :4;
            uint32_t prevState :4;
            uint32_t error;
            // DW[2:5]
            union
            {
                uint32_t DW2_7[6];
                struct
                {
                    uint32_t rstBMP;
                    uint32_t rstType;
                } delQ;
                struct
                {
                    uint32_t pAdmCmd;
                    uint32_t pCallBack;
                    uint32_t fwActFlag;
                    uint32_t imageSize;
                    uint32_t isMiCmd;
                } dnfw;
                struct
                {
                    uint32_t pAdmCmd;
                    uint32_t pCallBack;
                    uint32_t cid;
                } abIo;
                struct
                {
                    union
                    {
                        uint32_t all32;
                        struct
                        {
                            uint32_t rebootMode : 3;
                            uint32_t bootState  : 3;
                            uint32_t isRecovery : 1;
                            uint32_t bootRsrv   : 25;
                        };
                    };
                    uint32_t fwCaSyncCoreBmp;
                    uint32_t execTime;
                } rbFw;
                struct
                {
                    uint32_t hostCmdId :10;
                    uint32_t state     :1;
                    uint32_t isMiCmd   :1;
                    uint32_t rsvd      :20;
                    uint32_t pCallBack;
                    uint32_t param[4];
                } wIpcc;
            };
            uint64_t MiscCmdTimeStamp;
        };
    };
} HostMisc_t;
COMPILE_ASSERT(sizeof(HostMisc_t) == (48), "HostMisc_t size error");

/// @Brief Host information structure
typedef struct HostInfo_t
{
    uint64_t capacityInBytes;                                 ///< The device capacity size in Bytes
    uint32_t cqCreatedBitmap[(NUMBER_OF_HW_QUEUE / 32)+1];      ///< Bitmap for Completion queue created (to minimize register access)
    uint32_t sqCreatedBitmap[(NUMBER_OF_HW_QUEUE / 32)+1];      ///< Bitmap for Submission queue created (to minimize register access)
//    uint32_t mcqFifoBackup[8][4];                             ///< MCQ status manager FIFO data backup to retry in case of error
    NvmeSubsystemAttr_t nvmeSubsystem;                        ///< Nvme subsystem attribute
}HostInfo_t;

/// @brief Hwll Read State
typedef enum HwllReadState_t
{
    cHwllReadStateNone,                         ///< Hwll read start state
    cHwllReadBeOrTransferReady,                 ///< Hwll read Be complete  or data transfer done
    cHwllReadBeAndTransferDone                  ///< Hwll read Be complete and data transfer done
} HwllReadState_t;

/// @brief Dp command attribute
typedef union DpCmdAttr_t
{
    uint8_t  pauseClearSetting;
    uint8_t  errorCode;
} DpCmdAttr_t;

///@brief  I/O Command cotext queue structure of data process core
typedef struct DpCmdCxt_t
{
    SlinkEntry_t       entry;                      ///< Entry for link
    IpcIoCmdEntry_t*   pXferEntry;                 ///< I/O Command entry used by IPC queue to send request
    uint32_t           SXABM   :16;                ///< Sub-Xfer Active Bitmap
    uint32_t           busy    : 1;                ///< Idle for new command
    uint32_t           state   : 2;                ///< HWLL Read state (Enable DTD)
    DpCmdAttr_t        attr;                       ///< attribute
    uint32_t           rsvd    :5;                 ///< Reserved
    Error_t            error;                      ///< Error
} DpCmdCxt_t;

/// Host Fibers
typedef enum HostFiberId_t
{
    cHostCommandInFiberId               = 0,    ///< Host Command In fiber
    cHostProcessInterruptFiberId,               ///< Command Polling interrupt fiber
    cHostCommandPendingFiberId,                 ///< Pending Host Command Processor fiber
    cHostBackEndCmdCmplFiberId,                ///< Pending Host Command Processor fiber for waiting backend write done
    cHostIoCacheStatusIpcFiberId,               ///< IPC IO Status Fiber
    cHostProtocolAdminIpcFiberId,               ///< IPC common fiber to handle Admin Core request
    cHostProtocolMiscIpcFiberId,                ///< IPC fiber to handle misc requests from DP/BE
    cHostCommandMcodFiberId,                    ///< Check Mcod operation status fiber

    cHostDcIoCmdInIpcFiberId = cHostCommandInFiberId + HOST_PROTOCOL_FIBER_MAX_COUNT,///< I/O Command IPC fiber on Host Core 1/2 DP
    cHostCommandTransferDoneFiberId,            ///< Host Command Transfer Done fiber
    cHostBeCmpletionIpcFiberId,                 ///< IPC Fiber to handle Backend request completion
    cHostDcMiscIpcFiberId,                      ///< Misc Command IPC fiber on Host Core 1/2 FE_DC_L2
    cHostDcCmdAbortFiberId,                     ///< Fiber to handle activated command abort in DP

    cHostCmdCompletionFiberId = cHostDcIoCmdInIpcFiberId + DATA_PROCESSOR_FIBER_MAX_COUNT,///< Command Completion fiber
    cHostCcMiscIpcFiberId,                      ///< IPC fiber on Host Core 3 FE_CC

    cHostIpccTestingFiberId,                    ///< IPCC testing
    cHostNumberOfFibers                         ///< Number of Host Partition fibers
} HostFiberId_t;
COMPILE_ASSERT(16 >= cHostNumberOfFibers, "Fiber count per core should be less than MAX_FIBRE_NUMBER_PER_CORE!");

/// @brief NVMe host Command type
typedef enum HostCmdType_t
{
    cAdminCommand = 0,
    cIoCommand
} HostCmdType_t;

/// @brief NVMe I/O Command pending list info
typedef struct PendingCmdInfo_t
{
    LinkHeadTail_t pendingList;       ///< Command pending list, which have already finished parse, the command info is in the related io ctx,
                                      ///< will dispatch to the appropriate command queue
    uint32_t cmdCnt;                  ///< The number of commands in the pending list
} PendingCmdInfo_t;

typedef enum HostCmdReq_t
{
    cData0Command = 0,
    cData1Command,
    cBuffCommand,
    cCommandCount,
} HostCmdReq_t;

typedef struct HostProtocolMgr_t
{
    HostCmd_t        gHostIoCmd[HOST_MAX_ACTIVATED_CMD_NUM];
    HostMisc_t       gHostMiscCmd[HOST_MAX_MISC_CMD_NUM];
    PendingCmdInfo_t gDispatchIoCmdInfo;
    uint32_t         cmdAbortBitmap[NVME_BITMAP_ENTRY_COUNT];
    uint32_t         queueStatusBitmap[NUMBER_OF_HW_FUNC][(NUMBER_OF_HW_QUEUE / 32) + 1];
    uint32_t         funcEnFlagBitmap[FUNCEN_FLAG_ARRAY_SIZE];
    uint16_t         hostProcReqCnt[cCommandCount];
} HostProtocolMgr_t;

/// @brief Submission queue status get from admin core
typedef enum QueueStatus_t
{
    cQsCreateOneSq = 1,     ///< Create one SQ
    cQsCreateOneCq,         ///< Create one CQ
    cQsDeleteOneSq,         ///< Delete one SQ
    cQsDeleteOneCq,         ///< Delete one CQ
    cQsDeleteAllSq          ///< Delete all SQs
} QueueStatus_t;

/// @brief Host Misc Command OpCode
typedef enum MiscOpCode_t
{
    cMiscOpCreatOneSQ = 0,
    cMiscOpDeleteOneSQ,
    cMiscOpReset,
    cMiscOpFwCommit,
    cMiscOpReBootFw,
    cMiscOpWorkLoadLog,
	cMiscOpAbortIo,
    cMiscOpWaitIpccAdmin,
    cMiscOpCount
} MiscOpCode_t;

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern HostProtocolMgr_t    gHostProMgr;
// extern HostCmd_t         gHostCmdPool[512];
extern HostCmd_t*           gHostCmdPool;
extern HostInfo_t           gHostInfo;    ///< Host infomation
extern uint8_t              gHostCmbEnable;
extern uint32_t             gSocRevision;
extern bool                 gPmrFeatureEnable;
extern uint32_t             gPmrRegionSize;
extern PcieBarIndx_t        gPmrBarIdx;
extern uint8_t              gNumAuPerChunk;
extern NfInfo_t             gNfInfo;
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------


/**
 *  @brief Submit host command (I/O command) Completion to the host partition (different core
 *         or the same core per compile option) after process the command.
 *
 *  @param[in]  pHohstCmd       Pointer of host command
 *  @return     Error code      cEcNoError: No Error
 *                              cEcError: NULL error
 */
Error_t Host_CompleteCmd(uint32_t cmdId, Error_t errorCode);

//-----------------------------------------------------------------------------
/**
 * @Brief Submit zone management send or receive command Completion to the cc core in E2E version
 *
 *
 * @param[in ]  cmdId   Pointer of host command
 * @param[in ]  errorCode   return  of zone management send or receive command
 * @param[in ]  attribute  attribute of zone management send
 * @return      Error_t
 */
//-----------------------------------------------------------------------------
Error_t Host_ManualCompleteCmd(uint32_t cmdId, Error_t errorCode, IoStatusAttribute_t attribute);
