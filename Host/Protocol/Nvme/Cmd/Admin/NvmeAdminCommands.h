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
//! @brief NVMe Admin command header
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "NvmeCmds.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#define ADMIN_MAX_CMD_CNT                       (8)
#define ADMIN_MAX_INT_CMD_CNT                   (32)

// MAX 32
#define ADMIN_IPCC_MSG_COUNT                    (16)
#if (ADMIN_IPCC_MSG_COUNT < 32)
#define ADMIN_IPCC_REQ_MASK                     (MASK(ADMIN_IPCC_MSG_COUNT))
#else
#define ADMIN_IPCC_REQ_MASK                     (DWORD_MASK)
#endif

#define SECTION_NSMGR_INFO                      ATTR_SECTION(ids_nsmgr_used)
#define SUPPORT_SQ_DELETE_BITMAP                FALSE

/// @brief Opcodes for admin commands
static const uint8_t cDeleteIoSubmissionQueue   = 0x00;
static const uint8_t cCreateIoSubmissionQueue   = 0x01;
static const uint8_t cGetLogpage                = 0x02;
static const uint8_t cDeleteIoCompletionQueue   = 0x04;
static const uint8_t cCreateIoCompletionQueue   = 0x05;
static const uint8_t cIdentify                  = 0x06;
static const uint8_t cAbort                     = 0x08;
static const uint8_t cSetFeatures               = 0x09;
static const uint8_t cGetFeatures               = 0x0A;
static const uint8_t cAsynchronousEventRequest  = 0x0C;
static const uint8_t cNamespaceManagement       = 0x0D;
static const uint8_t cFirmwareCommit            = 0x10;
static const uint8_t cFirmwareImageDownload     = 0x11;
static const uint8_t cSelfTest                  = 0x14;
static const uint8_t cNamespaceAttachment       = 0x15;
static const uint8_t cDirectiveSend             = 0x19;
static const uint8_t cDirectiveReceive          = 0x1A;
static const uint8_t cVirtualManagement         = 0x1C;
static const uint8_t cNVMeMISend                = 0x1D;
static const uint8_t cNVMeMIReceive             = 0x1E;

/// @brief Opcodes for admin commands - NVM Command Set Specific
static const uint8_t cFormatNvm                 = 0x80;
static const uint8_t cSecurityReceive           = 0x81;
static const uint8_t cSecuritySend              = 0x82;
static const uint8_t cSanitize                  = 0x84;
static const uint8_t cGetLBAStatus              = 0x86;
static const uint8_t cRecovery                  = 0xE0;
static const uint8_t cVendorUniqueCmd           = 0xFF;

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
/// @brief  The bitmap size to record the SQs associated with a CQ
#define MAX_SQ_BITMAP_SIZE                      ((NUMBER_OF_HW_QUEUE + 31) / 32)

#if SUPPORT_SQ_DELETE_BITMAP
/// @brief  Delete and create a SQ associated with a CQ
#define DELETE_SQ_OF_CQ(cqindex, sqindex)       (BA_CLR_U32_L2M(gSqDeleteBitmap[cqindex], (sqindex)))
#define CREATE_SQ_OF_CQ(cqindex, sqindex)       (BA_SET_U32_L2M(gSqDeleteBitmap[cqindex], (sqindex)))
#endif

#define TRIM_CHECK_VALID(s,e) ((e > s) ? TRUE : FALSE)

#define ADMIN_MSG2INDEX(M)                      ((M - gAdminMsg))
#define ADMIN_INDEX2MSG(I)                      (&gAdminMsg[I])

#define ADMIN_GET_XFER_MSG(HWID)                (&gAdminMsg[gXferMap[HWID]])
#define ADMIN_CHK_XFER(HWID)                    (gXferMap[HWID] != BYTE_MASK)
#define ADMIN_SET_XFER_MSG(HWID, MSG)           {gXferMap[HWID] = ADMIN_MSG2INDEX(MSG); gXferCount++;}
#define ADMIN_CLR_XFER_MSG(HWID)                {gXferMap[HWID] = BYTE_MASK; gXferCount--;}

#define ADMIN_POP_MSG() \
({ \
    IPCCHp2Ad_t *pMsg = NULL; \
    uint32_t     msgIdx = FFS(gAdminMsgBMP); \
    if(msgIdx < ADMIN_IPCC_MSG_COUNT) \
    { \
        pMsg = &gAdminMsg[msgIdx]; \
        BIT_CLR(gAdminMsgBMP, BIT(msgIdx)); \
        ADMIN_PERF_REQ(); \
        gAdminMsgCnt--; \
    } \
    pMsg; \
})

#define ADMIN_FREE_MSG(M) \
{ \
    uint32_t msgIdx = (M - gAdminMsg); \
    BIT_SET(gAdminMsgBMP, BIT(msgIdx)); \
    gAdminMsgCnt++; \
    ADMIN_PERF_DONE(); \
}

#define ADMIN_POP_IPCC_QUEUE(QID) \
({ \
    uint8_t index; \
    gAdminQcnt[QID]--; \
    index = gAdminQueue[QID][gAdminQHead[QID]]; \
    if(++gAdminQHead[QID] >= ADMIN_IPCC_MSG_COUNT) gAdminQHead[QID] = 0; \
    index; \
})

#define ADMIN_PEEK_IPCC_QUEUE(QID) gAdminQueue[QID][gAdminQHead[QID]]

#define ADMIN_PUSH_IPCC_QUEUE(QID, index) \
{ \
    gAdminQueue[QID][gAdminQTail[QID]] = index; \
    gAdminQcnt[QID]++; \
    if(++gAdminQTail[QID] >= ADMIN_IPCC_MSG_COUNT) gAdminQTail[QID] = 0; \
}

// IS_ADMIN_IPCC_TODO_QUEUE_FULL(QID)               // sriov, to avoid queue overflow
#define IS_ADMIN_IPCC_TODO_QUEUE_FULL(QID) \
    (((gAdminQTail[QID]+1)%ADMIN_IPCC_MSG_COUNT) == gAdminQHead[QID])


enum
{
    cAdmQueueWait = 0,
    cAdmQueueXferDone,
    cAdmQueueCount
};
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe Physical Region Page Entry and List
typedef struct
{
    uint32_t Reserved0:2;   ///< Page Base Address and Offset bits[01:00]
    uint32_t PBAO:30;       ///< Reserved bits[31:02]
} NvmePrpEntryLayout_t;
COMPILE_ASSERT(sizeof(NvmePrpEntryLayout_t) == 4, "NVMe PRP Entry Layout size shall be 4");

/// @brief NVMe Admin Command structure - Common Definitions Dword9..0
typedef struct
{
    uint32_t OPC:8;         ///< Opcode (DW0 bits[7:0])
    uint32_t FUSE:2;        ///< Fused Operation (00=normal, 01=fused 1st command, 10=fused last command, 11=reserved) (DW0[9:8]
    uint32_t reserved0:4;   ///< Reserved (DW0[13:10]
    uint32_t PSDT:2;        ///< PRP or SGL for Data Transfer(PSDT) (DW0[bits(15:14)]
    uint32_t CID:16;        ///< Command Identifier (DW0[[bits(31:16)]

    uint32_t NSID;          ///< Name space Identifier (DW1)
    uint32_t reserved2[2];  ///< Reserved (DW3..2
    uint64_t MPTR;          ///< Meta data Pointer (DW5..4)
    uint64_t PRP1;          ///< PRP Entry 1 (DW7..6)
    uint64_t PRP2;          ///< PRP Entry 2 (DW9..8)
} AdminCommandCommon_t;
COMPILE_ASSERT(sizeof(AdminCommandCommon_t) == 40, "NVMe command common part size shall be 40");

/// @brief NVMe Admin Command structure - NVM Command Specific - Format NVM - Protection Information Field Definition
typedef  struct
{
    uint32_t PRCHK      :3;         ///< Protection Information Check (bits bits[02:00])
    uint32_t PRACT      :1;         ///< Protection Information Action (bits bits[03])
    uint32_t reserved4  :28;        ///< Reserved (bits bits[31:04])
} EndToEndProtectionInformationField_t;
COMPILE_ASSERT(sizeof(EndToEndProtectionInformationField_t) == 4, "EndToEndProtectionInformationField_t size shall be 4");

typedef enum
{
    cNvmeFwiaAdminMrSq = 0,         ///< map to cNvmeFwiaAdminCompletionQueue, SQ to program MR FIFO
    cNvmeFwiaNumberOfAdSq
} NvmeFwiaAdSqId_t;

typedef enum
{
    cNvmeFwiaAdminMrdCq = 0,        ///< map to cNvmeFwiaAdminCompletionQueue, CQ to pop MRD FIFO
    cNvmeFwiaAdminCmdCq,            ///< map to cAdminCmdCq, CQ to pop Admin Command to TCM
    cNvmeFwiaNumberOfAdCq
} NvmeFwiaAdCqId_t;

typedef union NvmeNamespaceBaseLba_t
{
    struct
    {
        uint64_t    lba   : (64 - 9);           ///< LBA start offset
        uint64_t    nsId1 : 9;                  ///< namespace range
    } b;
    uint64_t        all;                        ///< 64-bit lba
} NvmeNamespaceBaseLba_t;

typedef enum
{
    ADMIN_CMD_POSTPONE = 0,
    ADMIN_CMD_HALT,
    ADMIN_CMD_COMPLETE,
} tADMIN_CMD_STATUS;

/// @brief FW NVMe Admin Command Struct
typedef struct
{
    HostCmd_t ctx;                  ///< command context
    NvmeSdb_t sdb;                  ///< command status block

    NvmeFwAdmCmd_t adminCmd;        ///< command data for pending handling
    NvmeCmdId_t    intCmdId;
    void          *xferInfo;        ///< admin command data transfer info pointer
    uint8_t        miFlag;
    uint8_t        miCmdSlot;
    uint8_t        miXferType;
    uint16_t       miAdminRespSize;
    uint8_t        nextStep;
    uint8_t        logTask;         ///< Sanitize Log Type
} HostAdminCmdCtx_t;
COMPILE_ASSERT(sizeof(HostAdminCmdCtx_t) == 192, "HostAdminCmdCtx_t size shall be 192");

/// @brief Controller List Structure
typedef struct
{
    uint16_t NUM_CNTID;             ////< Number of Controller ID
    uint16_t CNTID[2047];           ////< Controller ID
} NvmeControllerList_t;
COMPILE_ASSERT(sizeof(NvmeControllerList_t) == 4096, "Nvme Controller List size shall be 4096");


typedef struct
{
    IpcAdminCmdEntry_t reSendIpccInfo[ADMIN_MAX_CMD_CNT];
}AdminMiscInfo_t;

typedef NvmeControllerList_t NvmeIdentifyControllerList_t;

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern NsMgrInfo_t gNsMgr;
#if SUPPORT_SQ_DELETE_BITMAP
extern uint32_t (*gSqDeleteBitmap)[MAX_SQ_BITMAP_SIZE];
#endif
extern uint32_t gSocRevision;
extern HostAdminCmdCtx_t       *gHostAdminCmd;
extern uint32_t    gAdminMsgBMP;
extern uint32_t    gAdminMsgCnt;
extern IPCCHp2Ad_t gAdminMsg[ADMIN_IPCC_MSG_COUNT];
extern uint8_t     gAdminQHead[cAdmQueueCount];
extern uint8_t     gAdminQTail[cAdmQueueCount];
extern uint8_t     gAdminQcnt[cAdmQueueCount];
extern uint8_t     gAdminQueue[cAdmQueueCount][ADMIN_IPCC_MSG_COUNT];
extern uint8_t     gXferMap[ADMIN_MAX_CMD_CNT];
extern uint8_t     gXferCount;
extern uint8_t     gFormatCnt;
extern uint32_t    gFormatBitMap;
extern AdminMiscInfo_t          gAdminMiscInfo;
extern uint16_t    gADCmdCnt;
//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
uint32_t NvmeCmd_SendIoDone2Host(IPCCHp2Ad_t* pMsg);

//-----------------------------------------------------------------------------
/**
    @brief Register NVMe Admin commands - setup supported commands and attributes

    @param[out] pHcmdTbl    NVMe command decoding table pointer

    @return None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_RegisterAdmin(void);

//-----------------------------------------------------------------------------
/**
    @ brief Nvme Command context one time init

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_AdminCtxOneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    @brief Get Io cmd In use bitmap address
    This function is used to send sApIoCmdInUseBitmap array address to R8
    through IPC to sync up Io Cmd in Use Bitmap

    @param[in]  None

    @return     Io Cmd In Use Bitmap Addr
**/
//-----------------------------------------------------------------------------
void* NvmeCmd_GetIoCmdInUseBitmapAddr(void);

//-----------------------------------------------------------------------------
/**
    @brief Get Namespace Table address
    This function is used to send Namespace Table address to R8
    through IPC to sync up Namespace settings

    @param[in]  nsid

    @return     Namespace Table Addr
**/
//-----------------------------------------------------------------------------
void* NvmeCmd_GetNsTableAddr(uint32_t nsid0);

//-----------------------------------------------------------------------------
/**
 * @Brief Transfer Dword aligned whole data from or to host.
 *   - Non-streaming whole data transfer. (no bus disconnection)
 *
 * @param[in]       pHostCmd          host command queue pointer
 * @param[in|out]   pBuffer         buffer pointer to transfer (non-scattered buffer only)
 * @param[in]       xferCount       Dword aligned transfer count
 * @param[in]       autoFreeBuffer  when true, deallocate the buffer before command completion
 * @param[in]       handlerFptr     transfer complete call-back, may be NULL

 * @return      N/A
  */
 //-----------------------------------------------------------------------------
void NvmeCmd_TransferDwordAlignedWholeData(HostAdminCmdCtx_t* pAdminCmd, void* pBuffer, uint32_t xferCount, AutoFreeBuffer_t autoFreeBuffer, HcmdHandler_t handlerFptr);

//-----------------------------------------------------------------------------
/**
 * @Brief Transfer Non-Dword aligned whole data from or to host.
 *   - Non-streaming whole data transfer. (no bus disconnection)
 *
 * @param[in]       pHostCmd          host command queue pointer
 * @param[in|out]   pBuffer         buffer pointer to transfer (non-scattered buffer only)
 * @param[in]       xferCount       Non-Dword aligned transfer count
 * @param[in]       autoFreeBuffer  when true, deallocate the buffer before command completion
 * @param[in]       handlerFptr     transfer complete call-back, may be NULL

 * @return      N/A
  */
 //-----------------------------------------------------------------------------
void NvmeCmd_TransferNonDwordAlignedWholeData(HostAdminCmdCtx_t* pAdminCmd, void* pBuffer, uint32_t xferCount, AutoFreeBuffer_t autoFreeBuffer, HcmdHandler_t handlerFptr);

//-----------------------------------------------------------------------------
/**
 * @brief Set admin command PRP1 and PRP2 to specified HW Admin CMD SRAM
 *
 * @param[in] hwAdminId     Admin command index
 * @param[in] prp1          First Physical Region Page
 * @param[in] prp2          Second Physical Region Page
 *
 * @return  none
**/
//-----------------------------------------------------------------------------
void NvmeAdminCmd_SetPrp(uint16_t hwAdminId, uint64_t prp1, uint64_t prp2);

//-----------------------------------------------------------------------------
/**
 * @Brief Submit admin command completion request to the Qos core to post CQ after process the command.
 *
 * @param[in ]  cmdId      Command Index
 * @param[in ]  pSdb       pointer to NVMe Status structure
 * @param[in ]  cmdError   Error code
 *
 * @return      error code : cEcNoError: send request success
 *                           cEcError: send request failed
 */
//-----------------------------------------------------------------------------
//Error_t NvmeCmd_AdminComplete(uint32_t cmdId, NvmeSdb_t *pSdb, Error_t cmdError);
Error_t NvmeCmd_AdminComplete(HostAdminCmdCtx_t* pHostCmd, uint32_t cmdId, NvmeSdb_t *pSdb, Error_t cmdError);
//-----------------------------------------------------------------------------
/**
 * @Brief Create default namespace when namespace management is disabled.
 *
 * @param[in ]  deviceCapacityInByte      Device capacity in byte
 *
 * @return      None
 */
//-----------------------------------------------------------------------------
void NvmeCmd_CreateDefaultNs(uint64_t deviceCapacityInByte);

//-----------------------------------------------------------------------------
/**
 * @Brief Preset default namespace.
 *
 * @param[in ]  None
 *
 * @return      None
 */
//-----------------------------------------------------------------------------
void NvmeCmd_PresetDefaultNs(void);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the SRIOV feature is enable

    @param[in]     None

    @return        true: the SRIOV feature is enabled
                   false:the SRIOV feature is not enabled
**/
//-----------------------------------------------------------------------------
bool Pcie_IsSriovEnable(void);

//-----------------------------------------------------------------------------
/**
    @brief Initialize SRIOV feature default value

    @param[in]     enable       true: enable namespace management feature
                                falese: disable SRIOV feature

    @return        None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_InitSriov(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable SRIOV feature

    @param[in]     enable       true: enable SRIOV feature
                                falese: disable SRIOV feature

    @return        None
**/
//-----------------------------------------------------------------------------
void NvmeCmd_EnableSriov(bool enable);

//-----------------------------------------------------------------------------
/** @breif  Push a command to admin pending list

    @param[in]  pEntry      command entry

    @return     void
**/
//-----------------------------------------------------------------------------
void NvmeCmd_PushAdminPendingList(DlinkEntry_t* pEntry);

//-----------------------------------------------------------------------------
/** @breif  Push a command completion checking to pending list

    @param[in]  pEntry      command entry

    @return     void
**/
//-----------------------------------------------------------------------------
void NvmeCmd_PushCompletePendingList(DlinkEntry_t* pEntry);

//-----------------------------------------------------------------------------
/** @breif  Pop a command completion checking from pending list

    @param[in]  void

    @return     HostAdminCmdCtx_t*
**/
//-----------------------------------------------------------------------------
HostAdminCmdCtx_t* NvmeCmd_PopCompletePendingList(void);

//-----------------------------------------------------------------------------
/**
    @brief get Io command data transfer data  from pp core, data include transfer size ,transfer source address/destination address

    @param[in] pEntry    IO command data transfer pp core data

    @return    N/A
**/
//-----------------------------------------------------------------------------
void ProcessIoCmdDataTransferRequest(IpcIoDataTransferCmdEntry_t* pEntry);


void NvmeCmd_AllocXferInfoBuff();

//-----------------------------------------------------------------------------
/**
    Rearrange data set management buffer.

    @param[in]  pSrcBuf    Original data set management buffer pointer
    @param[in]  pDestBuf   Re-arrange buffer pointer
    @param[in]  entryCnt   Data set management entry count
    @param[in]  pHcmdQ     Host command queue pointer
    @param[in]  nsId0      namespace id (zero base)
**/
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
/**
    @brief Send Lut Format Msg to other core

    @param[in] pHostCmd
    @param[in] laaStart
    @param[in] laaEnd
    @param[in] nsId0
    @param[in] lbaf
    @param[in] auFmt
    @param[in] secType
    @param[in] type
               
    @return    result
**/
//-----------------------------------------------------------------------------
Error_t SendLutFormatMsg(HostAdminCmdCtx_t* pHostCmd, uint64_t laaStart, uint64_t laaEnd, uint32_t nsId0, uint32_t lbaf, uint32_t auFmt, uint32_t secType, uint32_t type);