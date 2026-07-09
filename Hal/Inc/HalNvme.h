// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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

//=============================================================================
//!
//! @file   HalNvme.h
//! @brief  The Nvme module APIs header file.
//!
//=============================================================================
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalNvmeFwia.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
#define NVME_GET_TOTAL_QUEUE_SIZE(realQsize)        ((realQsize) + sizeof(HalFwQueueMgr_t)) //realQsize is Byte unit
#define NVME_QUEUE_ALIGN                            (8)

#define MAKE_CQ_ENTRY(CMD_ID, SDB_BUF, CQM, RID, FIFO_PTR) \
{ \
    FIFO_PTR[0].all = 0; \
    FIFO_PTR[1].dw1.MCQ_CMD_SPC = SDB_BUF->DW0; \
    FIFO_PTR[3].all = 0; \
    if (CQM == cCqeHwIo) \
    { \
        FIFO_PTR[0].hwCqeDw0.MCQ_REQ_ID = RID; \
        FIFO_PTR[0].hwCqeDw0.HW_CMD_ID  = CMD_ID; \
        FIFO_PTR[0].hwCqeDw0.CQE_MODE   = (uint32_t) CQM; \
        FIFO_PTR[0].hwCqeDw0.WAIT       = 1; \
        FIFO_PTR[0].hwCqeDw0.MCQ_STATUS = (SDB_BUF->DW3) >> 17; \
        FIFO_PTR[2].all = 0; \
    } \
    else \
    { \
        FIFO_PTR[0].defCqeDw0.MCQ_REQ_ID = RID; \
        FIFO_PTR[0].defCqeDw0.MCQ_FUNC_ID = SDB_BUF->FID; \
        FIFO_PTR[0].defCqeDw0.CQE_MODE = (uint32_t) CQM; \
        FIFO_PTR[0].defCqeDw0.MCQ_STATUS = (SDB_BUF->DW3) >> 17;  \
        FIFO_PTR[0].defCqeDw0.WAIT       = 1; \
        FIFO_PTR[2].dw2.MCQ_SQ_ID = SDB_BUF->SQID; \
        FIFO_PTR[2].dw2.MCQ_CMD_ID = SDB_BUF->CID; \
    } \
}

// Error_t HalNvme_TransferIoCmdDataByFwia(const XferRequest_t* pRequest, HalFwQueueMgr_t *pQueueInfo)
#define HALNVME_TRANSFER_IO_DATA(REQUEST_PTR, QINFO_PTR) \
({ \
    uint32_t result   = cEcNoError; \
    uint32_t cmdIndex = REQUEST_PTR->attr.b.cmdId; \
    NvmeFwiaFwllXferEntry_t *pCmd = (NvmeFwiaFwllXferEntry_t *)HALNVME_FWIA_REQ_SQ_ENTRY(QINFO_PTR, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t)); \
    if (pCmd == NULL) \
    { \
        result = cEcOutOfResources; \
    } \
    else \
    { \
        pCmd->dw1.cmdId = cmdIndex; \
        pCmd->dw1.data = REQUEST_PTR->bufDesc.dword1; \
        if (cXferH2d == REQUEST_PTR->attr.b.direction) \
        { \
            pCmd->rcaWca.did = cWcaFifo; \
        } \
        else \
        { \
            pCmd->rcaWca.did = cRcaFifo; \
        } \
        pCmd->rcaWca.cmdIdx = cmdIndex; \
        HALNVME_FWIA_UPDT_SQ_WRPTR(QINFO_PTR, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t)); \
    } \
    result; \
})

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
/// @brief NVMe Status structure by Spec.
typedef struct
{
    uint32_t DW0;
    union
    {
        uint32_t DW1;     /// Reserved (Dword1)
        struct
        {
            uint32_t FID:8;///<Function Identifier
            uint32_t PID:1;///Port Identifier
            uint32_t reserved1:23;
        };
    };

    union
    {
        uint32_t DW2;       ///< all flags
        struct
        {
            uint32_t SQHD:16;       ///< SQ Head pointer (Dword2 bits[15:00])
            uint32_t SQID:16;       ///< SQ Identifier (Dword2 bits[31:16])
        };
    };

    union
    {
        uint32_t DW3;       ///< all flags
        struct
        {
            uint32_t CID:16;        ///< command Identifier Dword3[15:00])
            uint32_t P:1;           ///< Phase tag (Dword3 bits[16])
            uint32_t SC:8;          ///< Status Code (Dword3 bits[24:17])
            uint32_t SCT:3;         ///< Status Code Type (Dword3 bits[27:25])
            uint32_t reserved:2;    ///< Status field (Dword3 bits[29:28])
            uint32_t M:1;           ///< More (Dword3 bits[30])
            uint32_t DNR:1;         ///< Do Not Ready (Dword3 bits[31])
        };
    };
} NvmeSdb_t;
COMPILE_ASSERT(sizeof(NvmeSdb_t)==16, "NVMe status data size shall be 16");

typedef union
{
    uint32_t all;
    struct
    {
        uint32_t nr                         : 8;    ///< Number of Ranges (DW10[7:0])
        uint32_t reserved10         : 24;   ///< Reserved (DW10[31:8])
    }b;
}DSM_DW10_t;

typedef union
{
    uint32_t all;
    struct
    {
        uint32_t idr                        : 1;    ///< Attribute - Integral Dataset for Read (DW11[0])
        uint32_t idw                       : 1;    ///< Attribute - Integral Dataset for Write (DW11[1])
        uint32_t ad                         : 1;    ///< Attribute - Deallocate (DW11[2])
        uint32_t reserved11         : 29;   ///< Reserved (DW11[31:3])
    }b;
}DSM_DW11_t;

typedef struct
{
    DSM_DW10_t dw10;
    DSM_DW11_t dw11;
}Trim_Info_t;

typedef struct
{
    DSM_DW10_t dw10;
    DSM_DW11_t dw11;
}Rewrite_Info_t;


typedef struct
{
    uint32_t ILBRT;
    union
    {
        uint32_t all;
        struct
        {
            uint32_t mask   : 16;
            uint32_t value  : 16;
        }b;

    }ELBAT;

}Verify_Info_t;


typedef union
{
    uint32_t dw[2];

     struct
     {
         Trim_Info_t trimInfo;
     } ioTrim;

     struct
     {
         Verify_Info_t verifyInfo;
     } ioVerify;

}MiscInfo_t;


/// @brief NVMe Hal Command Ids
typedef union
{
    uint32_t all;   // All bits
    struct
    {
        uint32_t SQID         : 8;  ///<BIT [07:00] Submission Queue Identifier
        uint32_t FID          : 7;  ///<BIT [14:08] Function Identifier
        uint32_t PID          : 1;  ///<BIT [15:15] Port Identifier
        uint32_t CID          :16;  ///<BIT [31:16] Command Identifier
    } b;
} NvmeCommandId_t;

///  @brief 0x15015000 : Status Manager Fifo Write Port
typedef union
{
    uint32_t all;///< All bits.
    //Defaut CQE mode DW0
    struct
    {
        uint32_t MCQ_REQ_ID             : 5;    ///<BIT [4:0] DW0.REQ_ID
        uint32_t R15015000_5_RSVD       : 1;    ///<BIT [5] Reserved
        uint32_t WAIT                   : 1;    ///<BIT [6] WAIT
        uint32_t CQE_MODE               : 1;    ///<BIT [7] DW0.CQE_MODE (0=Default CQE, 1=HW I/O CQE)
        uint32_t MCQ_FUNC_ID            : 6;    ///<BIT [13:8] DW0.FUNC_ID
        uint32_t R15015000_16_14_RSVD   : 3;    ///<BIT [16:14] Reserved
        uint32_t MCQ_STATUS             :15;    ///<BIT [31:17] DW0.STAUS
    } defCqeDw0;

    //Hardware CQE mode DW0
    struct
    {
        uint32_t MCQ_REQ_ID             : 5;    ///<BIT [4:0] DW0.REQ_ID
        uint32_t R15015000_5_RSVD       : 1;    ///<BIT [5] Reserved
        uint32_t WAIT                   : 1;    ///<BIT [6] WAIT
        uint32_t CQE_MODE               : 1;    ///<BIT [7] DW0.CQE_MODE (0=Default CQE, 1=HW I/O CQE)
        uint32_t HW_CMD_ID              : 9;    ///<BIT [16:8] DW0.HW CMD ID
        uint32_t MCQ_STATUS             :15;    ///<BIT [31:17] DW0.STAUS
    } hwCqeDw0;
    struct
    {
        uint32_t MCQ_CMD_SPC;                   ///<BIT [31:0] DW1.CMD_SPC
    } dw1;
    struct
    {
        uint32_t MCQ_CMD_ID             :16;    ///<BIT [15:0] DW2.CMD_ID
        uint32_t MCQ_SQ_ID              :16;    ///<BIT [31:16] DW2.SQ_ID
    } dw2;
}StatManagerFifoWritePort_t;

/// @brief NVMe CQE mode enumeration
typedef enum
{
    cCqeDefault = 0,            ///< Default CQE mode
    cCqeHwIo                    ///< HW I/O CQE mode
} NvmeManualCqeMode_t;

/// Nvme Command types
typedef enum NvmeCmdType_t
{
    cNvmeCmdTpyeSmall = 0,      ///< Extra small command. This command doesn’t require PRP fetch.
    cNvmeCmdTpyeNormal,         ///< Normal small command. This command requires one round of PRP fetch.
    cNvmeCmdTpyeLarge           ///< Large command. This command requires more than one round of PRP fetch.
} NvmeCmdType_t;

/// @brief NVMe Cmd Activation mode
typedef enum
{
    cNvmeCmdActFwiaMode = 0,      ///< FWIA write WCA/RCA to activation cmd mode
    cNvmeCmdActFifoMode,          ///< Firmware directly write WCA/RCA to activation cmd mode
    cNvmeCmdActCabmMode,          ///< Firmware directly write CABM0 to activation cmd mode
    cNvmeCmdActFctMode,           ///< FCT activate cmd mode
    cNvmeCmdActInvalidMode        ///< Invalid activation mode
} NvmeCmdActMode_t;

/// @brief NVMe Admin Cmd size mode
typedef enum
{
    cNvmeAdminDwordSizeMode = 0,  ///< Transfer size in DWord
    cNvmeAdminByteSizeMode        ///< Transfer size in Byte
} NvmeAdminSizeMode_t;

/// @brief Host data transfer direction
typedef enum HostXferDirection_t
{
    cXferD2h  = 0,                          ///< No data transfer
    cXferH2d  = 1,                          ///< Host to device transfer (Host write, data out)
    cXferNone = 2                           ///< Device to host transfer (Host read, data in)
} HostXferDirection_t;

/// @brief Host command transfer attribute
typedef union XferAttr_t
{
    uint32_t all;
    struct
    {
        uint32_t            cmdId      : 9;        ///< command Id (unique identifier number from HAL)
        uint32_t            fid        : 9;        ///< command Id (unique identifier number from HAL)
        HostXferDirection_t direction  : 1;        ///< data transfer direction (0=D2H, 1=H2D)
        uint32_t            mode       : 2;        ///< Transfer mode (Protocol specific)
        uint32_t            flowCtrl   : 4;        ///< flow control (0: HWLL mode (IDS), 1: FWLL mode (SSD))
        uint32_t            zeroize    : 1;        ///< zero data transfer
        NvmeCmdType_t       cmdType    : 2;        ///< Command Type
        uint32_t            multiChunk : 1;        ///< multiChunk
        NvmeCmdActMode_t    cmdActMode : 2;        ///< nvme cmd activation mode
        NvmeAdminSizeMode_t sizeMode   : 1;        ///< Size Mode. This field defines the unit of transfer size, 0 = DW, 1 = byte.
    } b;
} XferAttr_t;

/// @brief Buffer descriptor for Multi-Chunk
typedef enum ChunkMode_t
{
    cFirstChunk = 0,
    cMiddleChunk,
    cLastChunk
} ChunkMode_t;

// typedef struct ATTR_PACKED
// {
//     uint64_t    startLba;                           ///< Multi-Chunk start LBA
//     ChunkMode_t chunkMode         : 2;              ///< First/Middle/Last Chunk
//     uint32_t    metaPerAu         : 5;              ///< 0:0 1:8 2:64
//     uint32_t    nlbCurrentChunk   : 9;              ///< NLB Current Chunk
//     uint32_t    remainBlockCount  :16;              ///< Multi-Chunk remaining block count
// } MultiChunkDesc_t;
// COMPILE_ASSERT(sizeof(MultiChunkDesc_t)==(3 * 4), "sizeof(MultiChunkDesc_t) shall be (3*4) byte size");

typedef struct ATTR_PACKED
{
    uint64_t    startLba;                           ///< Multi-Chunk start LBA
    ChunkMode_t chunkMode         : 2;              ///< First/Middle/Last Chunk
    uint32_t    metaPerAu         : 4;              ///< Reserved
    uint32_t    nlbCurrentChunk   :10;              ///< NLB Current Chunk
    uint32_t    remainBlockCount  :16;              ///< Multi-Chunk remaining block count
    uint32_t    expectedIlbrt;                      ///< Expected Initial Logical Block Reference Tag
    // uint64_t    metadataPointer;                    ///< Metadata Pointer
    uint32_t    metaPtrAdjust;
    uint32_t    rsvd;
} MultiChunkDesc_t;
COMPILE_ASSERT(sizeof(MultiChunkDesc_t) == (6 * 4), "sizeof(MultiChunkDesc_t) shall be (6*4) bytes size");


/// @brief Buffer descriptor structure
typedef struct ATTR_PACKED
{
    uint32_t            bufferAddress;              ///< buffer address (start address)
    union
    {
        uint32_t        dword1;
        struct
        {
            uint16_t            ssdIndex;                   ///< SSD index; for streaming only
            uint8_t             ssdBlockOffset;             ///< SSD block sector offset
            uint8_t             segment;                    ///< segment number
        };
    };
    MultiChunkDesc_t    multiChunkDesc;             ///< Multi-Chunk descriptor
} BufDesc_t;
// COMPILE_ASSERT(sizeof(BufDesc_t) == (5 * 4), "sizeof(BufDesc_t) shall be 16 bytes size");
COMPILE_ASSERT(sizeof(BufDesc_t) == (8 * 4), "sizeof(BufDesc_t) shall be (8*4) bytes size");
COMPILE_ASSERT(offsetof(BufDesc_t, dword1)         == (4), "offsetof(BufDesc_t, dword1)   shall be (4) bytes size");
COMPILE_ASSERT(offsetof(BufDesc_t, ssdIndex)       == (4), "offsetof(BufDesc_t, ssdIndex) shall be (4) bytes size");
COMPILE_ASSERT(offsetof(BufDesc_t, ssdBlockOffset) == (6), "offsetof(BufDesc_t, ssdIndex) shall be (6) bytes size");
COMPILE_ASSERT(offsetof(BufDesc_t, segment)        == (7), "offsetof(BufDesc_t, ssdIndex) shall be (7) bytes size");

/// @brief Host command data packet transfer request structure
typedef struct
{
    XferAttr_t  attr;               ///< transfer attribute
    uint32_t    xferDoneParam;      ///< transfer done call back parameter (no call back if NULL)
    uint32_t    xferCount;          ///< transfer count
    BufDesc_t   bufDesc;            ///< buffer descriptor
} XferRequest_t;

extern uint32_t mcqInUseBitmap;
extern uint32_t gCABMRecord[NUMBER_OF_HW_IO_CMD / 32];

//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------
/**
 *  @brief Reqeust Data transfer for an Admin command
 *
 *  @param[in]  pRequest     data transfer request structure
 *
 *  @return     Error_t
 */
Error_t HalNvme_TransferAdminCmdData(const XferRequest_t* pRequest);

uint16_t HalNvme_TransferTrimData(const XferRequest_t* pRequest);


/**
 *  @brief Configure the one DW of HW IO SRAM per command index, DW index and mask
 *
 *  @param[in]  cmdIndex         Command Index
 *  @param[in]  dwIndex          DW index in selected HW IO SRAM entry per cmdIndex
 *  @param[in]  data             data to be written into the HW IO SRAM per mask
 *  @param[in]  mask             mask the data bits
 *  @return     error codes      If success, return cEcNoError
 *                               If fail, return cEcOutOfResources.
 */
Error_t HalNvme_ProgramHwIoSramByFifo(uint32_t cmdIndex, uint32_t dwIndex, uint32_t data, uint32_t mask);

/**
 *  @brief Swap the HW IO SRAM ELBATM field for WA
 *
 *  @param[in] cmdIndex         Command Index
 *
 *  @return    error codes      If success, return cEcNoError
 *                              If fail, return cEcOutOfResources.
 */
Error_t HalNvme_SwapHwIoSramElbatm(uint32_t cmdIndex);

/**
 *  @brief Request Data transfer for an I/O command
 *
 *  @param[in]  pRequest      data transfer request structure
 *  @return     error codes   If success, return cEcOutOfResources
 *                            If fail, return cEcOutOfResources.
 */
Error_t HalNvme_TransferIoCmdDataByFifo(const XferRequest_t* pRequest);

/**
 *  @brief Transfers data from device to host via the IDS buffer.
 *
 *  @param[in]  pRequest      data transfer request structure
 *  @return     error codes   If success, return cEcOutOfResources
 *                            If fail, return cEcOutOfResources.
 */
Error_t HalNvme_TransferHwllReadDataByFifo(const XferRequest_t* pRequest);

//-----------------------------------------------------------------------------
/**
    @brief Update HW_IO_SRAM directly for multi-chunk command

    @param[in] pRequest     data transfer request structure

    @return    Error code   cEcNoError: No Error
                            cEcInvalidParameter: Null pointer
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_UpdateHwIoSramForMultiChunk(const XferRequest_t* pRequest);

/**
 *  @brief Push the manual cq request to manual cq fifo
 *
 *  @param[in]  cmdId               hardware command identifier, only available for IO command in HW I O CQE mode
 *  @param[in]  pSdb                Status data buffer pointer
 *  @param[in]  cqeMode             CQE mode
 *  @param[in]  pMcqId              MCQ Id pointer
 *  @param[in]  pFifo               State Manager FIFO pointer
 *  @return     Error code          cEcNoError: No Error
 *                                  cEcOutOfResources: No available MRQ entry
 */
void HalNvme_PostNvmeCqByFifo(uint32_t cmdId,const NvmeSdb_t *pSdb, NvmeManualCqeMode_t cqeMode, uint32_t mcqIndex, uint32_t* pFifo);

/**
 *  @brief Repost the manual cq request to manual cq fifo
 *
 *  @param[in]  pFifo               State Manager FIFO pointer
 *  @return     Error code          cEcNoError: No Error
 *                                  cEcOutOfResources: No available MRQ entry
 */
void HalNvme_RepostNvmeCqByFifo(uint32_t* pFifo);

/**
 *  @brief Request Data transfer for an I/O command through Nvme Fwia
 *
 *  @param[in]  pRequest     data transfer request structure
 *  @param[in]  pQueueInfo   SQ information
 *  @return     Error code  cEcNoError: No Error
 *                          cEcInvalidParameter: Null pointer
 *                          cEcOutOfResources: No valid entry
 */
Error_t HalNvme_TransferIoCmdDataByFwia(const XferRequest_t* pRequest, HalFwQueueMgr_t *pQueueInfo);

/**
 *  @brief Transfers data from device to host via the hwll through Nvme Fwia.
 *
 *  @param[in]  pRequest     data transfer request structure
 *  @param[out] pQueueInfo   SQ information
 *  @return     Error code  cEcNoError: No Error
 *                          cEcInvalidParameter: Null pointer
 *                          cEcOutOfResources: No valid entry
 */
Error_t HalNvme_TransferHwllReadDataByFwia(const XferRequest_t* pRequest, HalFwQueueMgr_t *pQueueInfo);

//-----------------------------------------------------------------------------
/**
 *  @brief Abort Nvme I/O command
 *
 *  @param[in] cmdIndex           Abort command identifier
 *  @param[in] pauseClearSetting  the value of pauseClearSetting from NVMe Error code 0x8C FIFO's DW0
 *  @return    Error_t
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_AbortCommand(uint16_t cmdIndex, uint8_t pauseClearSetting);

//-----------------------------------------------------------------------------
/**
    @brief Abort Nvme Admin command

    @param[in] adminCmdIndex    Abort admin command identifier

    @return    Error_t          cEcOutOfRange    Admin cmd index out of range
                                cEcNoError       Admin cmd abort execute success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_AbortAdminCommand(uint16_t adminCmdIndex);

//-----------------------------------------------------------------------------
/**
 *  @brief Submit Manual Request
 *
 *  @param[in]  cmdId               hardware command identifier, only available for IO command in HW I O CQE mode
 *  @param[in]  pSdb                Status data buffer pointer
 *  @param[in]  cqeMode             CQE mode
 *  @param[in]  pQueueInfo          SQ information
 *  @param[in]  pMcqId              MCQ Id pointer
 *  @param[in]  pFifo               State Manager FIFO pointer
 *
 *  @return     Error code          cEcNoError: No Error
 *                                  cEcInvalidParameter: Null pointer
 *                                  cEcOutOfResources: No valid entry
 */
Error_t HalNvme_PostNvmeCqByFwia(uint32_t cmdId, const NvmeSdb_t *pSdb, NvmeManualCqeMode_t cqeMode, HalFwQueueMgr_t *pQueueInfo, uint32_t mcqIndex, uint32_t *pFifo);

/**
 *  @brief Repost Manual Request by FWIA
 *
 *  @param[in]  pQueueInfo          SQ information
 *  @param[in]  pFifo               State Manager FIFO pointer
 *
 *  @return     Error code          cEcNoError: No Error
 *                                  cEcInvalidParameter: Null pointer
 *                                  cEcOutOfResources: No valid entry
 */
Error_t HalNvme_RepostNvmeCqByFwia(HalFwQueueMgr_t *pQueueInfo, uint32_t* pFifo);

/**
 *  @brief Get the command completion ID or command data transfer done ID according to upper layer's set
 *
 *  @param[in]  pQueueInfo      SQ information
 *  @return     request index if success; invalid request index if failed
 */
uint32_t HalNvme_GetCmdCcDtdIndexByFwia(HalFwQueueMgr_t *pQueueInfo);

/**
 *  @brief Get the manual request done command request id.
 *
 *  @param[in]  pQueueInfo      SQ information
 *  @return     request index if success; invalid request index if failed
 */
uint32_t HalNvme_GetCmdManualRequestDoneStatusByFwia(HalFwQueueMgr_t *pQueueInfo);

/**
 *  @brief Get the Range of Namespace.
 *
 *  @param[in]  nsId       Namespace ID
 *  @return     uint64_t   The Range of Namespace.
 */
uint64_t HalNvme_GetNamespaceRange(uint16_t nsId);

//-----------------------------------------------------------------------------
/**
    @brief  Release a specified command

    @param[in]  isIoCmd           admin cmd or io cmd
    @param[in]  cmdId             command identifier

    @return  Error_t              cEcOutOfRange:command ID out of range
                                  cEcNoError:no error
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ReleaseCommand(bool isIoCmd, uint32_t cmdId);

/**
 *  @brief Update MCQ in use bitmap
 */
void HalNvme_UpdateMcqIndexByFifo(void);

//-----------------------------------------------------------------------------
/**
    @brief  Update MCQ in use bitmap for FWIA mode

    @param[in]  pMrdQueue       MRD queue address
    @param[in]  pMcqDoneBitmap  MRD Bitmap pointer, each bit represent the Request ID from 0 to 31.

    @return  none
**/
//-----------------------------------------------------------------------------
void HalNvme_UpdateMcqIndexByFwia(void *pMrdQueue, uint32_t* pMcqDoneBitmap);

//-----------------------------------------------------------------------------
/**
    @brief  Initialize Manual CQ in use bitmap.(Used in the case of multiple cores do the manual CQ posting through manual request FIFO)
            When do the MCQ, FW need allocate the manual request ID according to the Manual CQ in use bitmap.
            The request ID count is up to 32 from 0 to 31. The HW manual CQ FIFO entry count is up to 8.
            1.Only used when manual CQ posting is required for multiple cores to indicate the available request ID(s).
            2.Each core that needs to do manual CQ posting must call this API during one time init to indicate the available manual request IDs in this core.
            3.Each bit represents an request ID. The bit clear to 0 means the ID is available.(eg. bit2=0 means request ID 2 is available)
            4.The available request IDs can't overlap among the multiple cores.

    @param[in] bitmap   MCQ in use bitmap. If the bit is set, means not available. If the bit clear to 0, means available.
                        eg. 0xFFFFFF00, means ID 0-7 are available.
                        0x0 means ID 0-31 are available.

    @return  none
**/
//-----------------------------------------------------------------------------
void HalNvme_InitMcqBitmap(uint32_t bitmap);

//-----------------------------------------------------------------------------
/**
    @brief  Release MCQ Id in use bitmap

    @param[in] mcqId  MCQ Id

    @return  none
**/
//-----------------------------------------------------------------------------
void HalNvme_FreeMcqIndex(uint32_t mcqId);

uint32_t HalNvme_GetFreeMcqIndex(void);

#define HALNVME_GET_FREE_MCQ_IDX() \
({ \
    uint32_t mcqIndex = U32_MAX; \
    if (mcqInUseBitmap != U32_ALL_BIT_SET) \
    { \
        mcqIndex = 31-__clz(~mcqInUseBitmap); \
        BIT_SET(mcqInUseBitmap, BIT(mcqIndex)); \
    } \
    mcqIndex; \
})


#ifdef __cplusplus
}
#endif
