//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file HalXorQueue.c
*
* The XOR module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_ITCM

#include "RegXor.h"
#include "HalXorQueue.h"
#include "Xor.h"
#include "HalCpu.h"
#include "MrvlGen.h"
#include "Debug.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"
#include "FclFio.h"
#include "HalEhsmMedia.h"
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#ifdef UT_DEBUG
/// Check input pointer whether null or not
#define UT_CHECK_PTR_NOT_NULL(ptr, returnVal)           do\
{                                                         \
    if ((ptr) == NULL)                                    \
    {                                                     \
        return (returnVal);                               \
    }                                                     \
} while(0)
#else
#define UT_CHECK_PTR_NOT_NULL(ptr, returnVal)
#endif

#define XOR_BURST_LENGTH                     (256)           ///< AXI Read Burst Length for XOR READ Request Channel
#define XOR_BITS_PER_BYTE                    (8)
#define XOR_INTR_STATUS_CMD_BIT_IDX          (1)
#define XOR_INTR_ENABLE_MASK                 (0xFFFF0000) ///< XOR interrupt enable Mask
#define TEST_32B_ALIGNED(X)                  (((uint32_t)(X) & 0x1F) == 0)
#define ConvertCRCFormatForSDRAMTest(crcSeed)    ((crcSeed) - 1)

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
///  @brief Command Queue Control
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMD_FIFO_DEPTH     :16;         ///<BIT [15:0] CMD_FIFO_DEPTH.
        uint32_t CMD_WP_INC         : 1;         ///<BIT [16] CMD_WP_INC.
        uint32_t CMD_WP_DEC         : 1;         ///<BIT [17] CMD_WP_DEC.
        uint32_t PAUSE              : 1;         ///<BIT [18] PAUSE.
        uint32_t CMD_RSP_PENDING    : 1;         ///<BIT [19] CMD_RSP_PENDING.
        uint32_t CMD_FIFO_WR_LOG_EN : 1;         ///<BIT [20] Command FIFO Write Log Enable.
        uint32_t RSVD21             : 1;         ///<BIT [21] Reserved.
        uint32_t CMD_FIFO_SSTEP     : 1;         ///<BIT [22] Command FIFO Single Step Enable.
        uint32_t PAUSE_CLR          : 1;         ///<BIT [23] PAUSE Clear.
        uint32_t RSVD25_24          : 3;         ///<BIT [26:24] Reserved.
        uint32_t CMD_FIFO_CHK_ERR   : 1;         ///<BIT [27] Command FIFO Check Error Status.
        uint32_t CMD_FIFO_CHK_EN    : 1;         ///<BIT [28] Command FIFO Check Enable.
        uint32_t CMD_FIFO_ERR_CONT  : 1;         ///<BIT [29] Continue when error in command fifo mode.
        uint32_t SP_EN              : 1;         ///<BIT [30] Stop mode enable.
        uint32_t RSVD31             : 1;         ///<BIT [31] Reserved.
    } b;
} CmdQueueCtrl_t;

///  @brief Command Queue  Count
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t XOR_CMDQ_CNT  :16;         ///<BIT [15:0] Number of Pending Commands in Command Queue.
        uint32_t XOR_CMDQ_WP   :16;         ///<BIT [31:16] Value of Write Pointer for Command Queue.
    } b;
} CmdQueueCnt_t;

///  @brief Command Queue  Read Pointer
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t XOR_CMDQ_RP  :16;         ///<BIT [15:0] Read Pointer Command Queue Value.
        uint32_t XOR_CMDQ_SP  :16;         ///<BIT [31:16] Stop Pointer Command Queue Value.
    } b;
} CmdQueueRdPtr_t;

/// @brief the definition of hardware command queue related registers
typedef struct XorCmdQueueCtrl_t
{
    uint32_t        XOR_CMDQ_BASE;          ///< Command Queue Base
    CmdQueueCtrl_t  cmdQueueCtrl;           ///< Command Queue Control
    CmdQueueCnt_t   cmdQueueCnt;            ///< Command Queue Count
    CmdQueueRdPtr_t cmdQueueRdPtr;          ///< Command Queue Read Pointer
} XorCmdQueueCtrl_t;

/// @brief  the status result of a XOR command executed.
typedef struct
{
    DmacStatus_t  xorQCmdStatus;      ///< Xor command executed status
    uint32_t      DB_ENG_CS;
    uint32_t      DB_ENG_BLK_CNT;
    uint32_t      DB_RC1_CS;
    uint32_t      DB_RC1_LBA_CNTR;
    uint32_t      DB_RC2_CS;
    uint32_t      DB_RC2_LBA_CNTR;
    uint32_t      DB_WC_CS;
    uint32_t      DB_WC_LBA_CNTR;
    uint32_t      DB_RDCTL1_STATE;
    uint32_t      DB_RDCTL2_STATE;
    uint32_t      DB_WRCTL1_STATE;
    uint32_t      DB_WRCTL2_STATE;
    uint32_t      DABPROB_RD_DEBUG;
    uint32_t      DABPROB_WR_DEBUG;
    uint32_t      DABPROB_RD_DEBUG2;
} XorQueueWriteStatus_t;
COMPILE_ASSERT((sizeof(XorQueueWriteStatus_t) == (16 * 4)), "command status struct shall be 64 bytes size");

/// @brief  XOR executed result for XOR zero bit count command or search command executing finished.
typedef struct
{
    //Word0
    uint32_t xorStatus0       : 6;
    uint32_t patternSearchEn  : 1;
    uint32_t rsvd1            : 1;
    uint32_t xorStatus1       :24;

    //Word1
    uint32_t patternMatchOrZeroCount;    ///< The num of bit value or the num of match address, depends on Word0[7]
    uint32_t patterMatchAddress[16];     ///< Save match address of search command, the max match num is 16, Word2~17

    uint32_t rsvd2[2];                   ///< DW18 and DW19
    uint8_t extendedAddr[16];            ///< Save match extended address of search command , DW20 ~ DW23
} XorQSearchWriteResult_t;
COMPILE_ASSERT((sizeof(XorQSearchWriteResult_t) == (24 * 4)), "command result struct shall be 96 bytes size");

/// @brief Linked List 1 and Linked List 2 extended address register definition
typedef struct
{
    uint32_t SS1_TBL_BASE_ADDR      :4;  ///<BIT [3:0] Linked List 1 Sub-segment Descriptor Extended Table Base
    uint32_t SS1_STR_INDX_ADDR      :4;  ///<BIT [7:4] Linked List 1 Extended Start Index or Address
    uint32_t SS1_START_LBA          :4;  ///<BIT [11:8] Linked List 1 SSD Start LBA Ext
    uint32_t rsvd1                  :4;  ///<BIT [15:12] Reserved
    uint32_t SS2_TBL_BASE_ADDR      :4;  ///<BIT [19:16] Linked List 2 Sub-segment Descriptor Extended Table Base
    uint32_t SS2_STR_INDX_ADDR      :4;  ///<BIT [23:20] Linked List 2 Extended Start Index or Address
    uint32_t SS2_START_LBA          :4;  ///<BIT [27:24] Linked List 2 SSD Start LBA Ext
    uint32_t rsvd2                  :4;  ///<BIT [31:28] Reserved
} Ssd1AndSsd2ExtendedAddr_t;

/// @brief Linked List 3 extended address and command entry checksum register definition
typedef struct
{
    uint32_t SS3_TBL_BASE_ADDR      : 4;  ///<BIT [3:0] Linked List 3 Sub-segment Descriptor Extended Table Base
    uint32_t SS3_STR_INDX_ADDR      : 4;  ///<BIT [7:4] Linked List 3 Extended Start Index or Address
    uint32_t SS3_START_LBA          : 4;  ///<BIT [11:8] Linked List 3 SSD Start LBA Ext
    uint32_t rsvd                   : 4;  ///<BIT [15:12] Reserved
    uint32_t CHK_SUM                :16;  ///<BIT [31:16] The extended command entry's checksum
} Ssd3ExtendedAddr_t;

/// @brief the field indicates the size of the Guard CDC 0 - 16b 1 - 32b 2 - 64b
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GUARD_SIZE         :2;  ///<BIT [1:0] Guard_Size
        uint32_t RSVD_2_31          :29; ///<BIT [31:2] Reserved
    } b;
} GuardInforExtend_t;

/// @brief the definition of xor extended command related registers
typedef struct
{
    Cfg0Register_t cfg0;                                                ///< 0x1410B014 : Configuration 0
    Cfg1Register_t cfg1;                                                ///< 0x1410B098 : Configuration 1

    uint32_t LL1_TblBaseAddr;                                           ///< 0x1410B058 : Linked List 1 SSD Table Base Address
    uint32_t LL2_TblBaseAddr;                                           ///< 0x1410B064 : Linked List 2 SSD Table Base Address
    uint32_t LL3_TblBaseAddr;                                           ///< 0x1410B070 : Linked List 3 SSD Table Base Address
    uint32_t LL1_StartIndxAddr;                                         ///< 0x1410B05C : Linked List 1 SSD Table Start Index
    uint32_t LL2_StartIndxAddr;                                         ///< 0x1410B068 : Linked List 2 SSD Table Start Index
    uint32_t LL3_StartIndxAddr;                                         ///< 0x1410B074 : Linked List 3 SSD Table Start Index
    uint16_t blkCnt;                                                    ///< 0x1410B028 : Block Count
    uint16_t offset;                                                    ///< 0x1410B02A : Command offset from start address
    uint32_t blkSize;                                                   ///< 0x1410B02C : Block Size
    Command2And3_t cmd23;                                               ///< 0x1410B00C : Command 2 and 3
    Command0And1_t cmd01;                                               ///< 0x1410B008 : Command 0 and 1
    uint32_t READ_LBA0;                                                 ///< 0x1410B038 : Read Buffer Logical Block Address 0
    uint32_t READ_LBA1;                                                 ///< 0x1410B03C : Read Buffer Logical Block Address 1
    uint32_t WRITE_LBA0;                                                ///< 0x1410B040 : Write Buffer Logical Block Address 0
    uint32_t WRITE_LBA1;                                                ///< 0x1410B044 : Write Buffer Logical Block Address 1
    uint32_t READ_CH2_LBA0;                                             ///< 0x1410B09C : Read Buffer Channel 2 Logical Block Address 0
    uint32_t READ_CH2_LBA1;                                             ///< 0x1410B0A0 : Read Buffer Channel 2 Logical Block Address 1
    Searchctrl_t patSearchAndZeroCntCtrl;                               ///< 0x1410B0C0 : Pattern Search and Zero Count Control
    uint32_t SEARCH_PATTERN;                                            ///< 0x1410B0C8 : Search Pattern
    uint32_t SEARCH_PATTERN_MASK;                                       ///< 0x1410B0CC : Search Pattern Mask
    E2eControl_t bufBlkCfg;                                             ///< 0x1410B07C : Buffer Block Configuration
    uint32_t WRITE_LBART;                                               ///< 0x1410B048 : Write Buffer Logical Block Address Reference Tag
    uint32_t WRITE_APP;                                                 ///< 0x1410B04C : Write Buffer Application Tag
    uint32_t LL1_StartLBA;                                              ///< 0x1410B060 : Linked List 1 SSD Table Start LBA
    uint32_t LL2_StartLBA;                                              ///< 0x1410B06C : Linked List 2 SSD Table Start LBA
    uint32_t LL3_StartLBA;                                              ///< 0x1410B078 : Linked List 3 SSD Table Start LBA
    uint32_t SDRAM_TST_PTRN;                                            ///< 0x1410B19C : SDRAM Test Pattern Mask
    AesNameSpaceAndRangeSelects_t AES_NAME_SPACE;                       ///< 0x1410B094 : AES Name Space Range
    uint32_t EXTRA_CMD;                                                 ///< Debug override for AES and Separate mode
    Ssd1AndSsd2ExtendedAddr_t ss1Ss2Ext;                                ///< Linked List 1 and Linked List 2 extended address register definition
    Ssd3ExtendedAddr_t ss3ExtAndChk;                                    ///< Linked List 3 extended address and command entry checksum register definition

    //Add PI Enhenace
    uint32_t STORAGE_TAG_MSB;
    uint32_t STORAGE_TAG_LSB;
    uint32_t STORAGE_TAG_MASK_MSB;
    uint32_t STORAGE_TAG_MASK_LSB;
    uint32_t REF_TAG_MSB;
    GuardInforExtend_t GUARD_INFOR_EXT;
    uint32_t NULL_CMD6;
    uint32_t CHK_SUM;
} XorQueueCommand_t;
COMPILE_ASSERT((sizeof(XorQueueCommand_t) == 160), "extended command shall be 160 bytes size");

typedef union HlbaData_t
{
    uint32_t raw[2];

    struct
    {
        uint64_t LBA  : (64 - 9);
        uint64_t NSID : 9;
    } b;
} HlbaData_t;
/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static void InitSearchCommand(volatile XorQueueCommand_t* searchCmd);
static void InitCopyCommand(volatile XorQueueCommand_t* copyCmd);
static void InitCompareCommand(volatile XorQueueCommand_t* compareCmd);
static void InitGeneralCommand(volatile XorQueueCommand_t* GeneralCmd);
static void InitBitCountCommand(volatile XorQueueCommand_t* bitCountCmd);
static void InitPatternFillCommand(volatile XorQueueCommand_t* patternFillCmd);
static void InitMemSelfCheckCommand(volatile XorQueueCommand_t* memSelfChkCmd);
static void SetBurstLen(uint16_t burstLen);
static void TriggerCmdQueue(XorQueueId_t id);
static void SetupXorBlkFormat(volatile XorQueueCommand_t* cmd, XorAddressMode_t addressMode, XorBlockFormat_t rd1BlkFormat,
                                                            XorBlockFormat_t rd2BlkFormat, XorBlockFormat_t wrBlkFormat);
static void SetupXorForBlockAddress(volatile XorQueueCommand_t* cmd, uint64_t buf1Addr, uint64_t buf2Addr, uint64_t buf3Addr, uint32_t dataSize,
                                            XorBlockFormat_t rd1BlkFormat, XorBlockFormat_t rd2BlkFormat, XorBlockFormat_t wrBlkFormat, uint16_t blockCount);
static void SetupXorForLinkList(volatile XorQueueCommand_t* cmd, SsdCfgPara_t rd1, SsdCfgPara_t rd2, SsdCfgPara_t wr, uint32_t dataSize,
                                    XorBlockFormat_t rd1BlkFormat, XorBlockFormat_t rd2BlkFormat, XorBlockFormat_t wrBlkFormat, uint16_t blockCount);
static void SetupXorForReversedSearchCmd(volatile XorQueueCommand_t* cmd, uint64_t buf1Addr, uint32_t byteCount);
static volatile XorCmdQueueCtrl_t* GetCmdQueueRegisterBase(XorQueueId_t id);
static void SetHostBlockConfiguration(volatile XorQueueCommand_t* pCmd, uint32_t FirstBlockRatio, uint32_t Buf_Host_BlockRatio, uint32_t E2E_Index, uint16_t AppTagMask, uint64_t StorageTagMask);
static void SetWriteBufferDIF(volatile XorQueueCommand_t* pCmd, uint64_t RefTag, uint16_t AppTag, uint64_t StorageTag);
static Error_t (*gXorCQReqTable[cXorCmdLast])(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId) =
{
    HalXor_PushExceptionCmd,
    HalXor_PushSearchCmd,
    HalXor_PushCopyCmd,
    HalXor_PushCompareCmd,
    HalXor_PushGeneralCmd,
    HalXor_PushBitCountCmd,
    HalXor_PushPatternFillCmd,
    HalXor_PushMemSelfCheckCmd,
};

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/
#if (XOR_CQ_ENABLE_CPU == TRUE)
XorCQTrkInfo_t  xorTrkInfo;
XorCQJobInfo_t* xorJobInfo;
#endif

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable command queue mode.
           When enbale, initializes common configurations for all xor hardware command queues be initialized.

    @param[in]  enable          TRUE: enable command queue mode of XOR
                                FALSE: disable command queue mode of XOR, and enable direct mode of XOR

    @param[in]  statusBuffer    FW allocates a buffer to save the command execution status for all XOR queues that all cores will use
                                Example: If FW needs to initialize queue1, queue3, if queue type is 'cXorSearchCmd'/'cXorBitCountCmd'/'cXorMixedCmd', queue4 is 'cXorCopyCmd'
                                        Space_size = XOR_GET_QUEUE_RESULT_SIZE(queue1.depth + queue3.depth) + XOR_GET_QUEUE_STATUS_SIZE(queue4.depth)
    @param[in]  resultBuffer    FW allocates a buffer to save the command execution result for all XOR queues that all cores will use
                                Example: If FW needs to initialize queue1, queue3, if queue type is 'cXorSearchCmd'/'cXorBitCountCmd'/'cXorMixedCmd', queue4 is 'cXorCopyCmd'
                                        Space_size = XOR_GET_QUEUE_RESULT_SIZE(queue1.depth + queue3.depth)

    @return     Error_t         cEcInvalidParameter: input parameters is NULL or not 4 bytes aligned
                                cEcError: disable queue mode fail beacase command is being executed
                                cEcNoError: enbale/disable queue mode success
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
Error_t HalXor_InitQueueMode(bool enable, void const * statusBuffer, void const* resultBuffer)
{
    bool timeout = FALSE;
    uint32_t maxTimeout = 1000;

    if (enable == FALSE)
    {
        volatile XorCmdQueueCtrl_t* rpCmdQueueCtrl;

        for (uint8_t qId = 0; qId < cNumOfXorQueue; qId++)
        {
            rpCmdQueueCtrl = GetCmdQueueRegisterBase(qId);

            if (rpCmdQueueCtrl->cmdQueueCnt.b.XOR_CMDQ_CNT)       ///< Check queue is idle
            {
                return cEcError;
            }
        }

        rXor64.command0And1.b.SOFTRESET = 1;                        ///< XOR soft reset
        Mrvl_WaitUntil((rXor64.command0And1.b.SOFTRESET == 0),maxTimeout,&timeout);
        if(timeout)
        {
            return cEcTimeOut;
        }

        rXor64.commandFifoDepthAndWpControl1.b.CMD_FIFO_MODE = 0;   ///< Enable direct mode of XOR

        return cEcNoError;
    }

    if (statusBuffer == NULL || resultBuffer == NULL)
    {
        return cEcInvalidParameter;
    }
    if (!TEST_32B_ALIGNED(statusBuffer) || !TEST_32B_ALIGNED(resultBuffer))
    {
        return cEcInvalidParameter;
    }

    rXor64.command0And1.b.SOFTRESET = 1;    ///< XOR soft reset
    Mrvl_WaitUntil((rXor64.command0And1.b.SOFTRESET == 0),maxTimeout,&timeout);
    if(timeout)
    {
        return cEcTimeOut;
    }

    /// Configure command fifo write back 32 bits address
    rXor64.commandFifo4WriteBackAddress = XOR_CONVERT_ADDR((uint32_t)HalCpu_GetAxiAddr((uint64_t)resultBuffer));
    rXor64.commandFifo5WriteBackAddress = XOR_CONVERT_ADDR((uint32_t)HalCpu_GetAxiAddr((uint64_t)statusBuffer));

    SetBurstLen(XOR_BURST_LENGTH);          ///< AXI Read Burst Length for XOR READ Request Channel

    rXor64.intrControlAndStatusInsideDmac.all |= 0xFFFF0000;          ///< Mask all interrupt about command queue
    rXor64.commandFifoDepthAndWpControl1.b.CMD_FIFO_MODE_EXT = 1;     ///< Command FIFO Extended Queue List Enable
    rXor64.commandFifoDepthAndWpControl1.b.CMD_FIFO_MODE = 1;         ///< Enable all queues fifo mode

    rXor64.commandFifoDepthAndWpControl1.b.CMD_FIFO_ERR_CONT = 1;     ///< Continue when error come out
    rXor64.commandFifoDepthAndWpControl2.b.CMD_FIFO_ERR_CONT = 1;     ///< Continue when error come out
    rXor64.commandFifoDepthAndWpControl3.b.CMD_FIFO_ERR_CONT = 1;     ///< Continue when error come out
    rXor64.commandFifoDepthAndWpControl4.b.CMD_FIFO_ERR_CONT = 1;     ///< Continue when error come out
    rXor64.commandFifoDepthAndWpControl5.b.CMD_FIFO_ERR_CONT = 1;     ///< Continue when error come out

    #if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
    rXor64.additionalCfgRegisterForDabAndAuxOperationStatus.b.CTO = BYTE_MASK; ///< Temp add this to avoid axi write time out
    #endif
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Initialize for a specified xor hardware command queue, such as queue base address, write and read pointer
           and so on.
           Note1: The initialized core has access to the queue, while the other cores do not, due to 'pQueueMgr' is not shareable for other
                 cores, unless it is shared.
           Note2: If queue type is 'cXorSearchCmd'/'cXorBitCountCmd'/'cXorMixedCmd', then the queue must be initialized to the previous queue ID.
                 Other types of queues are initialized to the subsequent queue ID.
                 Before call this API, FW should calls "HalXor_InitQueueMode"

    @param[in]  pQueueInfo     Queue information including queue id, depth, supported command type
    @param[in]  pQueueMgr      FW queue manager which includes queue header and queue buffer
                               Example: If FW needs to allocate space for queue1, then
                               queue1_size = queue.depth * sizeof(XorQueueCommand_t) + sizeof(XorQueueMgr_t)
                               Note: the pointer needs to aligned with 4 bytes
    @param[in]  mgrBuffer      Fw allocate buffer for HAL, HAL use this buffer to manage queue status buffer
                               buffer size = qInfo.depth / 8 + 1, unit is byte

    @return     Error_t        cEcInvalidParameter: the parameter of 'pQueueMgr' is invalid
                               cEcNoError: Initialize success
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
Error_t HalXor_InitCmdQueue(XorQueueInfo_t* pQueueInfo, XorQueueMgr_t* pQueueMgr)
{
    if (pQueueMgr == NULL || !TEST_U32_ALIGNED(pQueueMgr))
    {
        return cEcInvalidParameter;
    }

    volatile XorCmdQueueCtrl_t* rpCmdQueueCtrl;
    uint32_t* baseAddr;

    baseAddr = (uint32_t*)((uint32_t)HalCpu_GetAxiAddr((uint64_t)pQueueMgr) + sizeof(XorQueueMgr_t));

    rpCmdQueueCtrl = GetCmdQueueRegisterBase(pQueueInfo->qId);
    rpCmdQueueCtrl->XOR_CMDQ_BASE = (uint32_t)XOR_CONVERT_ADDR((uint32_t)baseAddr);

    rpCmdQueueCtrl->cmdQueueCtrl.b.CMD_FIFO_DEPTH = pQueueInfo->depth;  ///< Set commadn queue depth

    rpCmdQueueCtrl->cmdQueueRdPtr.b.XOR_CMDQ_RP = 0;   ///< Init the read pointer
    rpCmdQueueCtrl->cmdQueueCnt.b.XOR_CMDQ_WP = 0;     ///< Init the write pointer

    rpCmdQueueCtrl->cmdQueueCtrl.b.CMD_FIFO_WR_LOG_EN = 1;        ///<  Command queue status Log enable

    pQueueMgr->offset           = pQueueInfo->offset;
    pQueueMgr->statusBaseAddr   = (uint64_t)(rXor64.commandFifo5WriteBackAddress << 2) + pQueueMgr->offset;
    pQueueMgr->resultBaseAddr   = (uint64_t)(rXor64.commandFifo4WriteBackAddress << 2) + pQueueMgr->offset;
    pQueueMgr->qId              = pQueueInfo->qId;
    pQueueMgr->cmdType          = pQueueInfo->cmdType;
    pQueueMgr->qDepth           = pQueueInfo->depth;
    pQueueMgr->fwWrPtr          = 0;
    pQueueMgr->pStatusBitVal    = (uint8_t *)HalCpu_GetAxiAddr((uint64_t)(pQueueInfo->pCmdBitmap));
    pQueueMgr->pHwPendCnt       = (volatile uint32_t*)(&(rpCmdQueueCtrl->cmdQueueCnt.all));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable stop pointer mode.
           Before push a command, firmware can enable stop pointer mode. In stop pointer
           mode, the command queue will pause before executing the next command of specified command and produces interrupt.

    @param[in]  enable        TRUE: enable a queue's stop mode
                              FALSE: disable a queue's stop mode
    @param[in]  pQueueMgr     FW queue manager which has queue header and queue buffer
    @param[in]  stopCmdId     queue will pause when specified command executes completed in stop mode

    @return     Error_t       cEcInvalidParameter: the parameter of 'stopCmdId' is invalid or
                                                      'pQueueMgr' is NULL(UT check)
                              cEcNoError: enable/disable success
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
Error_t HalXor_EnableStopMode(bool enable, XorQueueMgr_t const* pQueueMgr, uint16_t stopCmdId)
{
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, cEcInvalidParameter);

    volatile XorCmdQueueCtrl_t* rpCmdQueueCtrl;

    rpCmdQueueCtrl = GetCmdQueueRegisterBase(pQueueMgr->qId);

    if (enable == FALSE)
    {
        rpCmdQueueCtrl->cmdQueueCtrl.b.SP_EN = 0;              ///< Disable Stop Pointer Mode for Command Queue
        rpCmdQueueCtrl->cmdQueueRdPtr.b.XOR_CMDQ_SP = 0;       ///< Set stop Pointer Command Queue Value to 0

        HalXor_EnableStopModeIntr(pQueueMgr->qId, FALSE);              ///< Disable stop mode interrupt

        return cEcNoError;
    }

    if (stopCmdId >= rpCmdQueueCtrl->cmdQueueCtrl.b.CMD_FIFO_DEPTH)
    {
        return cEcInvalidParameter;
    }

    rpCmdQueueCtrl->cmdQueueRdPtr.b.XOR_CMDQ_SP = stopCmdId;        ///< Set stop Pointer Command Queue Value

    HalXor_EnableStopModeIntr(pQueueMgr->qId, TRUE);          ///< Enbale stop mode interrupt
    rpCmdQueueCtrl->cmdQueueCtrl.b.SP_EN = 1;         ///< Enable Stop Pointer Mode for Command Queue

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief After enter into stop pointer mode, firmware calls this function to resum XOR command queue.
           Note: It is best to disable stop mode before resuming queue so that the same command index does not cause stop mode interrupt the next time

    @param[in]  pQueueMgr     FW queue manager which has queue header and queue buffer

    @return     Error_t       cEcInvalidParameter: 'pQueueMgr' is NULL(UT check)
                              cEcNoError: resum a queue success
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
Error_t HalXor_ResumQueue(XorQueueMgr_t const* pQueueMgr)
{
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, cEcInvalidParameter);

    volatile XorCmdQueueCtrl_t* rpCmdQueueCtrl;

    rpCmdQueueCtrl = GetCmdQueueRegisterBase(pQueueMgr->qId);
    rpCmdQueueCtrl->cmdQueueCtrl.b.PAUSE = 0;    ///< Resum a command queue

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief XOR command queue interrupt enable/disable.
           Note: FW can set up multiple interrupt by enum 'XorQueueIntMsk_t'

    @param[in]  mskVal    specified interrupt's mask bit, FW can set/clear the mask bit for multiple interrupts
                          at the same time
    @param[in]  enable    TRUE: clear specified interrupt's mask bit, then enbale corresponding interrupt
                          FALSE: set specified interrupt's mask bit, then disable corresponding interrupt

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_ITCM
void HalXor_EnableQueueIrq(uint32_t mskVal, bool enable)
{
    if (enable)
    {
        rXor64.intrControlAndStatusInsideDmac.all &= (~mskVal);
    }
    else
    {
        rXor64.intrControlAndStatusInsideDmac.all |= (mskVal);
    }
}

#if (XOR_CQ_ENABLE_CPU == TRUE)
//-----------------------------------------------------------------------------
/**
    @brief Check xor command parameter valid

    @param[in]  src1        Source address1
    @param[in]  src2        Source address2
    @param[in]  dest        destination address
    @param[in]  byteCount   byte count (must be multiple of 4), 64 bytes minimum

    @return     Error_t     returns a error code
                            cEcNoError:  passed
                            cEcError  :  failed
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_ITCM
Error_t HalXor_CheckCmdValid(uint64_t src1, uint64_t src2, uint64_t dest, uint32_t size)
{
    if (!TEST_ALIGNED(src1, 4) || !TEST_ALIGNED(src2, 4) || !TEST_ALIGNED(dest, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Address not 4 bytes aligned.\n"));
        return cEcError;
    }

    if (!TEST_ALIGNED(size, 4))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should align to 4 bytes.\n"));
        return cEcError;
    }

    if (size < 64)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should not be less than 64 bytes.\n"));
        return cEcError;
    }
    else if (size >= 0x40000000)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Block size should be less than 0x40000000.\n"));
        return cEcError;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Process Xor Command Queue Request

    @param[in]  cmdType       Specific xor operation
    @param[in]  src1          Source address1
    @param[in]  src2          Source address2
    @param[in]  dest          Destination address
    @param[in]  byteCount     Byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  blockCnt      copy operation blocks
    @param[in]  pattern       Search/Fill pattern
    @param[in]  bitValue      Bit value (must be 0 or 1)/ bit count(bit value) & search(width 0:8 bits, 1: 32bits)
    @param[in]  operate       0: start a XOR between two buffers, 1: start a OR between two buffers, 2: start a AND between two buffers
    @param[in]  mask          mask bits of search pattern
    @param[in]  mode          1: search mismatch pattern/copy linear, 0: search match pattern/copy ssd Mode
    @param[in]  callBackFunc  xor operation completion call back function

    @return     Error_t       returns a error code
                              cEcNoError : process xor request passed
                              cEcError   : process xor request failed
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_ITCM
Error_t HalXor_ProcReq(XorCmdType_t cmdType, uint64_t src1, uint64_t src2, uint64_t dest, uint32_t byteCount, uint32_t blockCnt,
                       uint32_t pattern, uint8_t bitValue, uint8_t operate, uint32_t mask, uint8_t mode, void* localMsg, XorCallBackFunc_t callBackFunc)
{
    Error_t error = cEcNoError;

    /*TODO : If need to use xor command(General, MemSelf check)
             , need to check xor handle flow...              */

    if (!XOR_CQ_FREE_FASTPEEK() || !HalXor_GetAvailableQueueEntry(pXorQueueMgr))
    {
        //xorTrkInfo.forceUpdCQ = TRUE;
        return cEcError;
    }

    if (mode != cXorSsdAddressMode || cmdType == cXorGeneralCmd || cmdType == cXorMemSelfChkCmd)
    {
        src1 = HalCpu_GetAxiAddr((uint64_t)src1);
        src2 = HalCpu_GetAxiAddr((uint64_t)src2);
        dest = HalCpu_GetAxiAddr((uint64_t)dest);
    }

    switch(cmdType)
    {
        case cXorSearchCmd:
        {
            error = HalXor_ProcSearchCmd(pXorQueueMgr, src1, pattern, byteCount, mask, bitValue, mode, 0, callBackFunc);
            break;
        }
        case cXorCopyCmd:
        {
            error = HalXor_ProcCopyCmd(pXorQueueMgr, src1, dest, byteCount, blockCnt, 0, 0, 0, 0, mode, (uint64_t) smSSDTable.pHostSsd, localMsg, callBackFunc, XOR_AES_DISABLE, 0);
            break;
        }
        case cXorCompareCmd:
        {
            error = HalXor_ProcCompareCmd(pXorQueueMgr, src1, src2, byteCount, blockCnt, mode, (uint64_t) smSSDTable.pHostSsd, callBackFunc);
            break;
        }
        case cXorGeneralCmd:
        {
            error = HalXor_ProcGeneralCmd(pXorQueueMgr, src1, src2, dest, operate, byteCount, 0, 0, callBackFunc);
            break;
        }
        case cXorBitCountCmd:
        {
            error = HalXor_ProcBitCountCmd(pXorQueueMgr, dest, byteCount, bitValue, callBackFunc);
            break;
        }
        case cXorPatternFillCmd:
        {
            error = HalXor_ProcPatternFillCmd(pXorQueueMgr, dest, pattern, byteCount, blockCnt, 0, 0, 0, 0, mode, (uint64_t) smSSDTable.pHostSsd, callBackFunc);
            break;
        }
        case cXorMemSelfChkCmd:
        {
            break;
        }
        default:
        {
            ASSERT(0);
        }
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Set search command parameter in queue mode.

    @param[in]  pQueueMgr       FW queue manager which has queue header and queue buffer
    @param[in]  addr            the base address of test memory
    @param[in]  pattern         search pattern
    @param[in]  size            memory data size, 64 bytes minimum
    @param[in]  mask            mask bits of search pattern
    @param[in]  width           support 8 bits search and 32 bits search
    @param[in]  mode            1: search mismatch pattern, 0: search match pattern
    @param[in]  limit           0: default search max number is 16, 1 ~ 16: specified a search max value
    @param[in]  callBackFunc    xor operation completion call back function

    @return     Error_t         returns a error code
                                cEcNoError:  command passed
                                cEcError  :  command failed
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
Error_t HalXor_ProcSearchCmd(XorQueueMgr_t* pQueueMgr, uint64_t addr, uint32_t pattern, uint32_t size, uint32_t mask, XorSearchWidth_t width, XorSearchMode_t mode, uint8_t limit, XorCallBackFunc_t callBackFunc)
{
    Error_t error;
    uint16_t cmdId;
    XorCommand_t command;
    XorPatternSearchCommand_t searchInfo;

    if ((error = HalXor_CheckCmdValid(addr, NULL, NULL, size)) != cEcNoError) return error;

    searchInfo.address          = addr;
    searchInfo.pattern          = pattern;
    searchInfo.mask             = mask;
    searchInfo.byteCount        = size;
    searchInfo.isReverseSearch  = 0;
    searchInfo.maxLimit         = limit;
    searchInfo.searchWidth      = width;
    searchInfo.searchMode       = mode;

    command.patternSearch = searchInfo;

    error = gXorCQReqTable[cXorSearchCmd](pQueueMgr, &command, &cmdId);

    if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

#if (XOR_CQ_ENABLE_CPU == TRUE)
    XorPool_PushJob(cXorSearchCmd, addr, NULL, NULL, size, \
    DWORD_MASK, cmdId, 0, callBackFunc);
#endif

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief copy command in queue mode.

    @param[in]  pQueueMgr     FW queue manager which has queue header and queue buffer
    @param[in]  srcAddr       the source address of copy data, aligned 4 bytes
    @param[in]  destAddr      the destination address of copy data, aligned 4 bytes
    @param[in]  size          the size of copy data, unit is byte, 64 bytes minimum
    @param[in]  blockCount    Number of block to copy (must be multiple of 4)
    @param[in]  crcEnable     destinate data add CRC behind each block
    @param[in]  hlbaEnable    TRUE：generate a 4byte HLBA after each block data
                              FALSE：does not generate HLBA
    @param[in]  mpeccEnable   TRUE：generate a 12byte MPECC after each block data
                              FALSE：does not generate MPECC
    @param[in]  hlba          If hlbaEnable is true, the newly generated HLBA is specified by this parameter
                              If hlbaEnable is false, this parameter can be any value
    @param[in]  addrMode      ssd mode or linear
    @param[in]  ssdBase       ssd mode ssd Base
    @param[in]  callBackFunc  xor operation completion call back function

    @return     Error_t       returns a error code
                              cEcNoError:  command passed
                              cEcError  :  command failed
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_ITCM
Error_t HalXor_ProcCopyCmd(XorQueueMgr_t* pQueueMgr, uint64_t srcAddr, uint64_t destAddr, uint32_t size, uint32_t blockCount, bool crcEnable, bool hlbaEnable, bool mpeccEnable, uint32_t hlba, XorAddressMode_t addrMode, uint64_t ssdBase, void* localMsg, XorCallBackFunc_t callBackFunc, XorAesEncrypt_t aesEncrypt, uint32_t nsid)
{
    Error_t error;
    uint16_t cmdId;
    XorCommand_t command;
    XorCopyCommand_t copyInfo;
    XorBlockFormat_t format = (XorBlockFormat_t){0};
    HlbaData_t*      pHlba  = (HlbaData_t *)(&(format.hlba));
    Error_t status = cEcNoError;

    if (addrMode == cXorLinearAddressMode)
    {
        if ((error = HalXor_CheckCmdValid(srcAddr, NULL, destAddr, size)) != cEcNoError) return error;

        copyInfo.address.linear.dest    = destAddr;
        copyInfo.address.linear.src     = srcAddr;
    }
    else
    {
        if ((error = HalXor_CheckCmdValid(NULL, NULL, NULL, size)) != cEcNoError) return error;

        ssdBase = HalCpu_GetAxiAddr((uint64_t)ssdBase);
        copyInfo.address.ssd.dest.ssdBase       = ssdBase;
        copyInfo.address.ssd.dest.startSsdIndex = U64_TO_U32_L(destAddr); //Dest start ssdIndex
        copyInfo.address.ssd.src.ssdBase        = ssdBase;
        copyInfo.address.ssd.src.startSsdIndex  = U64_TO_U32_L(srcAddr);  //Src start ssdIndex
        copyInfo.address.ssd.parityChk          = FALSE;
    }

    pHlba->b.LBA  = hlba;
    pHlba->b.NSID = nsid;

    format.bcrcEnable           = crcEnable;
    // #if (METADATA_FUNC_SUPPORT == TRUE)
    // format.bcrcSeed             = format.bcrcEnable ? cBcrcSeedFromLba : 0;
    // format.hlba                 = format.bcrcEnable ? ((FioJob_t*)localMsg)->sq.laa : 0;
    // #else
    format.bcrcSeed             = format.bcrcEnable ? cBcrcSeedAllOne : 0;
    format.hlba                 = hlbaEnable ? hlba : 0;
    // #endif
    format.mpeccEnable          = mpeccEnable;
    format.hlbaSize             = hlbaEnable ? 4 : 0;
    copyInfo.byteCount          = size;
    copyInfo.addrMode           = addrMode;
    copyInfo.isRd1Descramble    = 0;
    copyInfo.isWrScramble       = 0;
    copyInfo.isDecrypt          = 0;
    copyInfo.srcNsId            = 0;
    copyInfo.isEncrypt          = 0;
    copyInfo.destNsId           = 0;
    copyInfo.scrambleSeed       = 0;
    copyInfo.rd1BlkFormat       = (XorBlockFormat_t){0};
    copyInfo.wrBlkFormat        = format;
    copyInfo.blockCount         = blockCount;

    if (aesEncrypt != XOR_AES_DISABLE)
    {
        status = BcmErom_MreZeroize();
        if(status != cEcNoError)
        {
            Debug_Log(cLogCommon, cLogError, ("BcmApi_Mre_Zeroize Error ret =%d\n",status));
        }
    }
    if (aesEncrypt == XOR_AES_DECRYPT)
    {
        Debug_Log(cLogCommon, cLogInfo, (" Decrypt\n"));
        copyInfo.isDecrypt = TRUE;
        copyInfo.destNsId  = 256;
        copyInfo.srcNsId  = nsid;
        status = BcmErom_MrePrepareDecryptWithRangeMek();
        if(status != cEcNoError)
        {
            Debug_Log(cLogCommon, cLogError, ("BcmErom_MrePrepareDecryptWithRangeMek Error ret =%d\n",status));
        }
    }
    else if (aesEncrypt == XOR_AES_ENCRYPT)
    {
        Debug_Log(cLogCommon, cLogDebug, (" Encrypt\n"));
        copyInfo.isEncrypt = TRUE;
        copyInfo.destNsId  = nsid;
        copyInfo.srcNsId  = 256;
        status = BcmErom_MrePrepareEncryptWithRangeMek();
        if(status != cEcNoError)
        {
            Debug_Log(cLogCommon, cLogError, ("BcmErom_MrePrepareEncryptWithRangeMek Error ret =%d\n",status));
        }
    }

    command.copy = copyInfo;

    error = gXorCQReqTable[cXorCopyCmd](pQueueMgr, &command, &cmdId);

    if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }
#if (XOR_CQ_ENABLE_CPU == TRUE)
        XorPool_PushJob(cXorCopyCmd, srcAddr, ((addrMode == cXorSsdAddressMode)? ssdBase : NULL), destAddr, size, \
        ((addrMode == cXorSsdAddressMode)? 0 : DWORD_MASK), cmdId, localMsg, callBackFunc);
#endif
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief zero bit count command in queue mode.

    @param[in]  pQueueMgr     FW queue manager which has queue header and queue buffer
    @param[in]  address       Address space support 128G(bit[36:0])(must be 4-byte aligned)
    @param[in]  byteCount     Byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  bitValue      Bit value (must be 0 or 1)
    @param[in]  callBackFunc  xor operation completion call back function

    @return     Error_t       returns a error code
                              cEcNoError:  command passed
                              cEcError  :  command failed
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
Error_t HalXor_ProcBitCountCmd(XorQueueMgr_t* pQueueMgr, uint64_t address, uint32_t byteCount, uint8_t bitValue, XorCallBackFunc_t callBackFunc)
{
    Error_t error;
    uint16_t cmdId;
    XorCommand_t command;
    XorBitCountCommand_t bitCountCmd;

    if ((error = HalXor_CheckCmdValid(address, NULL, NULL, byteCount)) != cEcNoError) return error;

    bitCountCmd.address     = address;
    bitCountCmd.byteCount   = byteCount;
    bitCountCmd.bitValue    = bitValue;

    command.bitCount = bitCountCmd;

    error = gXorCQReqTable[cXorBitCountCmd](pQueueMgr, &command, &cmdId);

    if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }
#if (XOR_CQ_ENABLE_CPU == TRUE)
    XorPool_PushJob(cXorBitCountCmd, address, NULL, NULL, byteCount, \
                    DWORD_MASK, cmdId, 0, callBackFunc);
#endif
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief compare command in queue mode.

    @param[in]  pQueueMgr       FW queue manager which has queue header and queue buffer
    @param[in]  src1            the source address1
    @param[in]  src2            the source address2
    @param[in]  byteCount       Byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  blockCount      Number of block to compare (must be multiple of 4)
    @param[in]  addrMode        ssd mode or linear
    @param[in]  ssdBase         ssd mode ssd Base
    @param[in]  callBackFunc    xor operation completion call back function

    @return     Error_t         returns a error code
                                cEcNoError:  command passed
                                cEcError  :  command failed
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_ITCM
Error_t HalXor_ProcCompareCmd(XorQueueMgr_t* pQueueMgr, uint64_t src1, uint64_t src2, uint32_t byteCount, uint32_t blockCount, XorAddressMode_t addrMode, uint64_t ssdBase, XorCallBackFunc_t callBackFunc)
{
    Error_t error;
    uint16_t cmdId;
    XorCommand_t command;
    XorCompareCommand_t compareCmd;
    XorBlockFormat_t rd1BlkFormat = {0};
    XorBlockFormat_t rd2BlkFormat = {0};

    if (addrMode == cXorLinearAddressMode)
    {
        if ((error = HalXor_CheckCmdValid(src1, src2, NULL, byteCount)) != cEcNoError) return error;

        compareCmd.address.linear.src1 = src1;
        compareCmd.address.linear.src2 = src2;
    }
    else
    {
        if ((error = HalXor_CheckCmdValid(NULL, NULL, NULL, byteCount)) != cEcNoError) return error;

        ssdBase = HalCpu_GetAxiAddr((uint64_t)ssdBase);
        compareCmd.address.ssd.src1.ssdBase         = ssdBase;
        compareCmd.address.ssd.src1.startSsdIndex   = U64_TO_U32_L(src1); //Src1 start ssdIndex
        compareCmd.address.ssd.src2.ssdBase         = ssdBase;
        compareCmd.address.ssd.src2.startSsdIndex   = U64_TO_U32_L(src2); //Src2 start ssdIndex
        compareCmd.address.ssd.parityChk            = FALSE;
    }

    compareCmd.addrMode         = addrMode;
    compareCmd.isRd1Descramble  = 0;
    compareCmd.isRd2Descramble  = 1;
    compareCmd.isDecrypt        = 0;
    compareCmd.srcNsId          = 0;
    compareCmd.blockCount       = 1;
    compareCmd.byteCount        = byteCount;
    compareCmd.scrambleSeed     = 0;
    compareCmd.rd1BlkFormat     = rd1BlkFormat;
    compareCmd.rd2BlkFormat     = rd2BlkFormat;

    command.compare = compareCmd;

    error = gXorCQReqTable[cXorCompareCmd](pQueueMgr, &command, &cmdId);

    if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

#if (XOR_CQ_ENABLE_CPU == TRUE)
    XorPool_PushJob(cXorCompareCmd, src1, src2, ((addrMode == cXorSsdAddressMode)? ssdBase : NULL), byteCount, \
    ((addrMode == cXorSsdAddressMode)? 0 : DWORD_MASK), cmdId, 0, callBackFunc);
#endif
    return cEcNoError;
}

MODULE_SECTION_CODE_ITCM
//-----------------------------------------------------------------------------
/**
    @brief pattern fill command in queue mode.

    @param[in]  pQueueMgr     FW queue manager which has queue header and queue buffer
    @param[in]  address       destination address, address space support 128G(bit[36:0])(must be 4-byte aligned)
    @param[in]  pattern       32-bit fill pattern
    @param[in]  byteCount     byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  blockCount    Number of block to copy (must be multiple of 4)
    @param[in]  crcEnable     enable CRC in destination buffer
    @param[in]  hlbaEnable    enable HLBA
    @param[in]  mpeccEnable   enable mpecc
    @param[in]  hlba          hlba value
    @param[in]  addrMode      ssd mode or linear
    @param[in]  ssdBase       ssd mode ssd Base
    @param[in]  callBackFunc  xor operation completion call back function

    @return     Error_t       returns a error code
                              cEcNoError:  command passed
                              cEcError  :  command failed
**/
//-----------------------------------------------------------------------------
Error_t HalXor_ProcPatternFillCmd(XorQueueMgr_t* pQueueMgr, uint64_t address, uint32_t pattern, uint32_t byteCount, uint32_t blockCount, bool crcEnable, bool hlbaEnable, bool mpeccEnable, uint32_t hlba, XorAddressMode_t addrMode, uint64_t ssdBase, XorCallBackFunc_t callBackFunc)
{
    Error_t error;
    uint16_t cmdId;
    XorCommand_t command = {0};
    XorPatternFillCommand_t patternFillCmd = {0};
    XorBlockFormat_t wrBlkFormat = {0};

    if (addrMode == cXorLinearAddressMode)
    {
        if ((error = HalXor_CheckCmdValid(address, NULL, NULL, byteCount)) != cEcNoError) return error;

        patternFillCmd.address.dest = address;
    }
    else
    {
        if ((error = HalXor_CheckCmdValid(NULL, NULL, NULL, byteCount)) != cEcNoError) return error;

        ssdBase = HalCpu_GetAxiAddr((uint64_t)ssdBase);
        patternFillCmd.address.ssd.dest.ssdBase         = ssdBase;
        patternFillCmd.address.ssd.dest.startSsdIndex   = U64_TO_U32_L(address); //Dest start ssdIndex
        patternFillCmd.address.ssd.parityChk            = FALSE;
    }

    wrBlkFormat.mpeccEnable     = mpeccEnable;
    wrBlkFormat.bcrcEnable      = crcEnable;
    wrBlkFormat.bcrcSeed        = crcEnable ? cTstBcrcSeedAllOne : 0;
    wrBlkFormat.hlba            = hlbaEnable ? hlba : 0;
    wrBlkFormat.hlbaSize        = hlbaEnable ? 4 : 0;
    wrBlkFormat.fillPattern     = hlbaEnable ? 1 : 0;
    patternFillCmd.wrBlkFormat  = wrBlkFormat;
    patternFillCmd.addrMode     = addrMode;
    patternFillCmd.isScramble   = 0;
    patternFillCmd.pattern      = pattern;
    patternFillCmd.byteCount    = byteCount;
    patternFillCmd.scrambleSeed = 0;
    patternFillCmd.blockCount   = blockCount;

    //Configure E2E pattern fill data size
    if(patternFillCmd.E2eInfor.metaSize)
    {
        patternFillCmd.byteCount += patternFillCmd.E2eInfor.metaSize;
    }

    command.patternFill = patternFillCmd;

    error = gXorCQReqTable[cXorPatternFillCmd](pQueueMgr, &command, &cmdId);

    if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

#if (XOR_CQ_ENABLE_CPU == TRUE)
    XorPool_PushJob(cXorPatternFillCmd, ((addrMode == cXorSsdAddressMode)? ssdBase : NULL),\
    NULL, address, byteCount, pattern, cmdId, 0, callBackFunc);
#endif

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief general command in queue mode.

    @param[in]  pQueueMgr     FW queue manager which has queue header and queue buffer
    @param[in]  src1          Source address1
    @param[in]  src2          Source address2
    @param[in]  dest          destination address
    @param[in]  operate       0: start a XOR between two buffers, 1: start a OR between two buffers, 2: start a AND between two buffers
    @param[in]  byteCount     byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  crcEnable     enable CRC in destination buffer
    @param[in]  mpeccEnable   enable mpecc in destination buffer
    @param[in]  callBackFunc  xor operation completion call back function

    @return     Error_t       returns a error code
                              cEcNoError:  command passed
                              cEcError  :  command failed
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
Error_t HalXor_ProcGeneralCmd(XorQueueMgr_t* pQueueMgr, uint64_t src1, uint64_t src2, uint64_t dest, uint8_t operate, uint32_t byteCount, bool crcEnable, bool mpeccEnable, XorCallBackFunc_t callBackFunc)
{
    Error_t error;
    uint16_t cmdId;
    XorCommand_t command;
    XorGeneralCommand_t generalCmd;
    XorBlockFormat_t wrBlkFormat = {0};

    if ((error = HalXor_CheckCmdValid(src1, src2, dest, byteCount)) != cEcNoError) return error;

    wrBlkFormat.bcrcEnable          = crcEnable;
    wrBlkFormat.bcrcSeed            = crcEnable ? cBcrcSeedAllOne : 0;
    wrBlkFormat.mpeccEnable         = mpeccEnable;
    generalCmd.addrMode             = 1;
    generalCmd.address.linear.src1  = src1;
    generalCmd.address.linear.src2  = src2;
    generalCmd.address.linear.dest  = dest;
    generalCmd.operate              = operate;
    generalCmd.isRd1Descramble      = 0;
    generalCmd.isRd2Descramble      = 0;
    generalCmd.isWrScramble         = 0;
    generalCmd.isDecrypt            = 0;
    generalCmd.srcNsId              = 0;
    generalCmd.isEncrypt            = 0;
    generalCmd.destNsId             = 0;
    generalCmd.byteCount            = byteCount;
    generalCmd.scrambleSeed         = 0;
    generalCmd.rd1BlkFormat         = (XorBlockFormat_t){0};
    generalCmd.rd2BlkFormat         = (XorBlockFormat_t){0};
    generalCmd.wrBlkFormat          = wrBlkFormat;
    generalCmd.blockCount           = 1;

    command.generalCmd = generalCmd;

    error = gXorCQReqTable[cXorGeneralCmd](pQueueMgr, &command, &cmdId);

    if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

#if (XOR_CQ_ENABLE_CPU == TRUE)
    XorPool_PushJob(cXorGeneralCmd, src1, src2, dest, byteCount, \
    operate, cmdId, 0, callBackFunc);
#endif

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief memory self-check command in queue mode.

    @param[in]  pQueueMgr     FW queue manager which has queue header and queue buffer
    @param[in]  src           source address
    @param[in]  patter        32-bit pattern used for compare with source data
    @param[in]  byteCount     byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  callBackFunc  xor operation completion call back function

    @return     Error_t       returns a error code
                              cEcNoError:  command passed
                              cEcError  :  command failed
**/
//-----------------------------------------------------------------------------
Error_t HalXor_ProcMemSelfChkCmd(XorQueueMgr_t* pQueueMgr, uint64_t src, uint32_t pattern, uint32_t byteCount, XorCallBackFunc_t callBackFunc)
{
    Error_t error;
    Error_t cmdStatus;
    bool bTimeout = false;
    uint16_t cmdId;
    XorCommand_t command;
    XorMemSelfCheckCommand_t memSelfCheck;
    XorBlockFormat_t rdBlkFormat = {0};

    if ((error = HalXor_CheckCmdValid(src, NULL, NULL, byteCount)) != cEcNoError) return error;

    memSelfCheck.addrMode       = 1;
    memSelfCheck.address.src    = src;
    memSelfCheck.isDescramble   = 0;
    memSelfCheck.pattern        = pattern;
    memSelfCheck.byteCount      = byteCount;
    memSelfCheck.scrambleSeed   = 0;
    memSelfCheck.blockCount     = 1;
    memSelfCheck.rdBlkFormat    = rdBlkFormat;

    command.memSelfCheck = memSelfCheck;

    error = gXorCQReqTable[cXorMemSelfChkCmd](pQueueMgr, &command, &cmdId);

    if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

    Mrvl_WaitUntil(((cmdStatus = HalXor_GetCmdStatus(pQueueMgr, cmdId)) != cEcInProgress), 5000 * 1000, &bTimeout);
    if (bTimeout || (cmdStatus == cEcError))
    {
        Debug_Log(cLogCommon, cLogInfo, ("Command fail.\n"));
        return cEcError;
    }

    if (cmdStatus == cEcMisCompare)
    {
        Debug_Log(cLogCommon, cLogInfo,("Memory self-check result  is miscompare.\n"));
    }
    else
    {
        Debug_Log(cLogCommon, cLogInfo,("Memory self-check result  is same.\n"));
    }
    return cEcNoError;
}
#endif

//-----------------------------------------------------------------------------
/**
    Xor push command queue exception handler
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
Error_t HalXor_PushExceptionCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId)
{
    ASSERT(FALSE);
    return cEcError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configurate a search command and push this command into specified xor hardware queue.
           Note: The initialized core has access to push command, while the other cores do not

    @param[in]  pQueueMgr    FW queue manager which has queue header and queue buffer
    @param[in]  command      XOR pattern search command's information needs to be configured by the application layer
    @param[in]  cmdId        save current command's index in current queue, FW requires it when querying the status and results of command execution

    @return     Error_t      cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                             cEcInvalidParameter: push command type not matches queue's command type or
                                                     'pQueueMgr' is NULL(UT check)
                             cEcError: command queue is full
                             cEcRequestAborted : Status of the previous command at the same location has not been read
                             cEcNoError: push command into queue is success
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
Error_t HalXor_PushSearchCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId)
{
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, cEcInvalidParameter);
    if (!TEST_ALIGNED(command->patternSearch.address, 4) || !TEST_ALIGNED(command->patternSearch.byteCount, 4) || command->patternSearch.byteCount < 64)
    {
        return cEcNotAligned;
    }

    volatile XorQueueCommand_t* cmd;
    Searchctrl_t searchCtrl;
    searchCtrl.all = 0;

    if ((pQueueMgr->cmdType != cXorSearchCmd) && (pQueueMgr->cmdType != cXorMixedCmd))
    {
        return cEcInvalidParameter;  ///< Push command type not matches queue's command type
    }

    if (HalXor_GetPendingQueueEntry(pQueueMgr) == pQueueMgr->qDepth)
    {
        return cEcError;
    }

    if (GET_BIT(HalXor_GetStatusBitArray(pQueueMgr)[pQueueMgr->fwWrPtr / XOR_BITS_PER_BYTE], (pQueueMgr->fwWrPtr % XOR_BITS_PER_BYTE)) == 1)
    {
        return cEcRequestAborted ;    ///< Current command index can't be used
    }

    cmd = &(((XorQueueCommand_t*)(pQueueMgr + 1))[pQueueMgr->fwWrPtr]);    ///< Get a position for next command to store
    if (pQueueMgr->cmdType == cXorMixedCmd)
    {
        InitSearchCommand(cmd);         ///< Initialize some information not depend on application layer
    }

    if (command->patternSearch.isReverseSearch)
    {
        if ((command->patternSearch.byteCount % HalXor_GetBurstLen()) >> 2 == 0)
        {
            searchCtrl.b.BURSTVALIDSZ = (HalXor_GetBurstLen() >> 2) - 1;
        }
        else
        {
            searchCtrl.b.BURSTVALIDSZ =  ((command->patternSearch.byteCount % HalXor_GetBurstLen()) >> 2) - 1;
        }

        SetupXorForReversedSearchCmd(cmd, command->patternSearch.address, command->patternSearch.byteCount);
        cmd->cmd01.b.SDRAMTESTENABLE = 1;
    }
    else
    {
        SetupXorForBlockAddress(cmd, command->patternSearch.address, 0, command->patternSearch.address, command->patternSearch.byteCount,
                                                    (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, 1);
    }

    cmd->SEARCH_PATTERN = command->patternSearch.pattern;
    cmd->SEARCH_PATTERN_MASK = command->patternSearch.mask;

    searchCtrl.b.PATTERNSEARCHMODE = command->patternSearch.searchMode;
    searchCtrl.b.PATTERNSEARCHWIDTH = command->patternSearch.searchWidth;
    searchCtrl.b.PATTERNSEARCHLIMIT = command->patternSearch.maxLimit;
    searchCtrl.b.SEARCHADRRVRD = command->patternSearch.isReverseSearch;
    searchCtrl.b.PATTERNSEARCHEN = 1;
    searchCtrl.b.SEARCHWREN = 1;
    cmd->patSearchAndZeroCntCtrl.all = searchCtrl.all;

    cmd->offset = (uint16_t)((pQueueMgr->offset + pQueueMgr->fwWrPtr * sizeof(XorQSearchWriteResult_t)) >> 2);

    *cmdId = (uint16_t)pQueueMgr->fwWrPtr;
    pQueueMgr->lastCmdId = *cmdId;
    pQueueMgr->fwWrPtr = (pQueueMgr->fwWrPtr + 1) % pQueueMgr->qDepth;

    TriggerCmdQueue(pQueueMgr->qId);                          ///< Trigger HW writer pointer increment
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configurate a general command and push this command into specified xor hardware queue.
           Note: The initialized core has access to push command, while the other cores do not, due to 'pQueueMgr' is not shareable for other
                 cores, unless it is shared.

    @param[in]  pQueueMgr    FW queue manager which has queue header and queue buffer
    @param[in]  command      XOR pattern search command's information needs to be configured by the application layer
    @param[in]  cmdId        save current command's index in current queue, FW requires it when querying the status and results of command execution

    @return     Error_t      cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                             cEcInvalidParameter: push command type not matches queue's command type or
                                                     'pQueueMgr' is NULL(UT check)
                             cEcError: command queue is full
                             cEcRequestAborted : Status of the previous command at the same location has not been read
                             cEcNoError: push command into queue is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_PushGeneralCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId)
{
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, cEcInvalidParameter);
    if (command->generalCmd.addrMode == 1)
    {
        if (!TEST_ALIGNED(command->generalCmd.address.linear.src1, 4) || !TEST_ALIGNED(command->generalCmd.address.linear.src2, 4) \
            || !TEST_ALIGNED(command->generalCmd.address.linear.dest, 4) || !TEST_ALIGNED(command->generalCmd.byteCount, 4) || command->generalCmd.byteCount < 64)
        {
            return cEcNotAligned;
        }
    }
    else
    {
        if (!TEST_ALIGNED(command->generalCmd.address.ssd.src1.ssdBase, 4) || !TEST_ALIGNED(command->generalCmd.address.ssd.src1.ssdBase, 4) \
            || !TEST_ALIGNED(command->generalCmd.address.ssd.dest.ssdBase, 4) || !TEST_ALIGNED(command->generalCmd.byteCount, 4) || command->generalCmd.byteCount < 64)
        {
            return cEcNotAligned;
        }
    }

    volatile XorQueueCommand_t* cmd;

    if ((pQueueMgr->cmdType != cXorGeneralCmd) && (pQueueMgr->cmdType != cXorMixedCmd))
    {
        return cEcInvalidParameter;  ///< Push command type not matches queue's command type
    }

    if (HalXor_GetPendingQueueEntry(pQueueMgr) == pQueueMgr->qDepth)
    {
        return cEcError;
    }

    if (GET_BIT(HalXor_GetStatusBitArray(pQueueMgr)[pQueueMgr->fwWrPtr / XOR_BITS_PER_BYTE], (pQueueMgr->fwWrPtr % XOR_BITS_PER_BYTE)) == 1)
    {
        return cEcRequestAborted ;    ///< Current command index can't be used
    }

    cmd = &(((XorQueueCommand_t*)(pQueueMgr + 1))[pQueueMgr->fwWrPtr]);    ///< Get a position for next command to store
    if (pQueueMgr->cmdType == cXorMixedCmd)
    {
        InitGeneralCommand(cmd);         ///< Initialize some information not depend on application layer
    }

    /// buffer1 = source1, buffer2 = source2, buffer3 = destination
    if (command->generalCmd.addrMode == 1)
    {
        SetupXorForBlockAddress(cmd, command->generalCmd.address.linear.src1, command->generalCmd.address.linear.src2, command->generalCmd.address.linear.dest,
            command->generalCmd.byteCount, command->generalCmd.rd1BlkFormat, command->generalCmd.rd2BlkFormat, command->generalCmd.wrBlkFormat, command->generalCmd.blockCount);
    }
    else
    {
        SetupXorForLinkList(cmd, command->generalCmd.address.ssd.src1, command->generalCmd.address.ssd.src2, command->generalCmd.address.ssd.dest,
            command->generalCmd.byteCount, command->generalCmd.rd1BlkFormat, command->generalCmd.rd2BlkFormat, command->generalCmd.wrBlkFormat, command->generalCmd.blockCount);

        cmd->cfg0.b.LLA_PARDIS = command->generalCmd.address.ssd.parityChk ? 0 : 1;
    }

    if (command->generalCmd.isDecrypt)
    {
        cmd->cfg0.b.RDBUFF_AES_CTRL &= 0x2;  ///< Enable read channel 1 AES mode
        cmd->AES_NAME_SPACE.b.RD_CH1 = command->generalCmd.srcNsId;
    }

    if (command->generalCmd.isEncrypt)
    {
        cmd->cfg0.b.WRBUFF_AES_CTRL = 0;     ///< Enable write channel AES mode
        cmd->AES_NAME_SPACE.b.WR_CH = command->generalCmd.destNsId;
    }

    if (command->generalCmd.isDecrypt || command->generalCmd.isEncrypt)
    {
        cmd->cfg1.b.AESNMSPINLBA = 1;
        cmd->cfg1.b.AES_CLK_EN = 1;
    }

    cmd->cmd01.b.XORFUNCSEL = command->generalCmd.operate;    ///< Select a type of operate

    if (pQueueMgr->cmdType == cXorMixedCmd)
    {
        cmd->offset = (uint16_t)((pQueueMgr->offset + pQueueMgr->fwWrPtr * sizeof(XorQSearchWriteResult_t)) >> 2);
    }
    else
    {
        cmd->offset = (uint16_t)((pQueueMgr->offset + pQueueMgr->fwWrPtr * sizeof(XorQueueWriteStatus_t)) >> 2);
    }

    *cmdId = (uint16_t)pQueueMgr->fwWrPtr;
    pQueueMgr->lastCmdId = *cmdId;
    pQueueMgr->fwWrPtr = (pQueueMgr->fwWrPtr + 1) % pQueueMgr->qDepth;

    TriggerCmdQueue(pQueueMgr->qId);                          ///< Trigger writer pointer increment

    return cEcNoError;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Configurate a copy command and push this command into specified xor hardware queue.
           Note: The initialized core has access to push command, while the other cores do not

    @param[in]  pQueueMgr    FW queue manager which has queue header and queue buffer
    @param[in]  command      XOR pattern copy command's information needs to be configured by the application layer
    @param[in]  cmdId        save current command's index in current queue, FW requires it when querying the status and results of command execution

    @return     Error_t      cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                             cEcInvalidParameter: push command type not matches queue's command type or
                                                     'pQueueMgr' is NULL(UT check)
                             cEcError: command queue is full
                             cEcRequestAborted : Status of the previous command at the same location has not been read
                             cEcNoError: push command into queue is success
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_ITCM
Error_t HalXor_PushCopyCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId)
{
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, cEcInvalidParameter);
    if (command->copy.addrMode == 1)
    {
        if (!TEST_ALIGNED(command->copy.address.linear.src, 4) || !TEST_ALIGNED(command->copy.address.linear.dest, 4)
            || !TEST_ALIGNED(command->copy.byteCount, 4) || command->copy.byteCount < 64)
        {
            return cEcNotAligned;
        }
    }
    else
    {
        if (!TEST_ALIGNED(command->copy.address.ssd.src.ssdBase, 4) || !TEST_ALIGNED(command->copy.address.ssd.dest.ssdBase, 4)
            || !TEST_ALIGNED(command->copy.byteCount, 4) || command->copy.byteCount < 64)
        {
            return cEcNotAligned;
        }
    }

    volatile XorQueueCommand_t* cmd;

    if ((pQueueMgr->cmdType != cXorCopyCmd) && (pQueueMgr->cmdType != cXorMixedCmd))
    {
        return cEcInvalidParameter;  ///< Push command type not matches queue's command type
    }

    if (HalXor_GetPendingQueueEntry(pQueueMgr) == pQueueMgr->qDepth)
    {
        return cEcError;
    }

    if (GET_BIT(HalXor_GetStatusBitArray(pQueueMgr)[pQueueMgr->fwWrPtr / XOR_BITS_PER_BYTE], (pQueueMgr->fwWrPtr % XOR_BITS_PER_BYTE)) == 1)
    {
        return cEcRequestAborted ;    ///< Current command index can't be used
    }

    cmd = &(((XorQueueCommand_t*)(pQueueMgr + 1))[pQueueMgr->fwWrPtr]);    ///< Get a position for next command to store
    if (pQueueMgr->cmdType == cXorMixedCmd)
    {
        InitCopyCommand(cmd);         ///< Initialize some information not depend on application layer
    }

    /// buffer1=source, buffer3=destination
    if (command->copy.addrMode == 1)
    {
        SetupXorForBlockAddress(cmd, command->copy.address.linear.src, 0, command->copy.address.linear.dest,
            command->copy.byteCount, command->copy.rd1BlkFormat, (XorBlockFormat_t){0}, command->copy.wrBlkFormat, command->copy.blockCount);    }
    else
    {
        SetupXorForLinkList(cmd, command->copy.address.ssd.src, (SsdCfgPara_t){0}, command->copy.address.ssd.dest,
            command->copy.byteCount, command->copy.rd1BlkFormat, (XorBlockFormat_t){0}, command->copy.wrBlkFormat, command->copy.blockCount);
        cmd->cfg0.b.LLA_PARDIS = command->copy.address.ssd.parityChk ? 0 : 1;
    }

    if (command->copy.isDecrypt)
    {
        cmd->cfg0.b.RDBUFF_AES_CTRL &= 0x2;  ///< Enable read channel AES mode
        cmd->AES_NAME_SPACE.b.RD_CH1 = command->copy.srcNsId;
    }

    if (command->copy.isEncrypt)
    {
        cmd->cfg0.b.WRBUFF_AES_CTRL = 0;   ///< Enable write channel AES mode
        cmd->AES_NAME_SPACE.b.WR_CH = command->copy.destNsId;
    }

    if (command->copy.isDecrypt || command->copy.isEncrypt)
    {
        cmd->cfg1.b.AESNMSPINLBA = 1;
        cmd->cfg1.b.AES_CLK_EN = 1;
    }

    if (command->copy.disSdramTstWrIncr)
    {
        cmd->cmd01.b.SDRAMTSTWRINCRDIS = 1;
    }

    if (pQueueMgr->cmdType == cXorMixedCmd)
    {
        cmd->offset = (uint16_t)((pQueueMgr->offset + pQueueMgr->fwWrPtr * sizeof(XorQSearchWriteResult_t)) >> 2);
    }
    else
    {
        cmd->offset = (uint16_t)((pQueueMgr->offset + pQueueMgr->fwWrPtr * sizeof(XorQueueWriteStatus_t)) >> 2);
    }

    *cmdId = (uint16_t)pQueueMgr->fwWrPtr;
    pQueueMgr->lastCmdId = *cmdId;
    pQueueMgr->fwWrPtr = (pQueueMgr->fwWrPtr + 1) % pQueueMgr->qDepth;

    TriggerCmdQueue(pQueueMgr->qId);                          ///< Trigger writer pointer increment

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configurate a compare command and push this command into specified xor hardware queue.
           Note: The initialized core has access to push command, while the other cores do not

    @param[in]  pQueueMgr    FW queue manager which has queue header and queue buffer
    @param[in]  command      XOR pattern compare command's information needs to be configured by the application layer
    @param[in]  cmdId        save current command's index in current queue, FW requires it when querying the status and results of command execution

    @return     Error_t      cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                             cEcInvalidParameter: push command type not matches queue's command type or
                                                     'pQueueMgr' is NULL(UT check)
                             cEcError: command queue is full
                             cEcRequestAborted : Status of the previous command at the same location has not been read
                             cEcNoError: push command into queue is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_PushCompareCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId)
{
#if CHK_FW_TYPE(FW_AGING) //Temp mask for decreasing code size
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, cEcInvalidParameter);
    if (command->compare.addrMode == 1)
    {
        if (!TEST_ALIGNED(command->compare.address.linear.src1, 4) || !TEST_ALIGNED(command->compare.address.linear.src2, 4)
            || !TEST_ALIGNED(command->compare.byteCount, 4) || command->compare.byteCount < 64)
        {
            return cEcNotAligned;
        }
    }
    else
    {
        if (!TEST_ALIGNED(command->compare.address.ssd.src1.ssdBase, 4) || !TEST_ALIGNED(command->compare.address.ssd.src2.ssdBase, 4)
            || !TEST_ALIGNED(command->compare.byteCount, 4) || command->compare.byteCount < 64)
        {
            return cEcNotAligned;
        }
    }

    volatile XorQueueCommand_t* cmd;

    if ((pQueueMgr->cmdType != cXorCompareCmd) && (pQueueMgr->cmdType != cXorMixedCmd))
    {
        return cEcInvalidParameter;  ///< Push command type not matches queue's command type
    }

    if (HalXor_GetPendingQueueEntry(pQueueMgr) == pQueueMgr->qDepth)
    {
        return cEcError;
    }

    if (GET_BIT(HalXor_GetStatusBitArray(pQueueMgr)[pQueueMgr->fwWrPtr / XOR_BITS_PER_BYTE], (pQueueMgr->fwWrPtr % XOR_BITS_PER_BYTE)) == 1)
    {
        return cEcRequestAborted ;    ///< Current command index can't be used
    }

    cmd = &(((XorQueueCommand_t*)(pQueueMgr + 1))[pQueueMgr->fwWrPtr]);    ///< Get a position for next command to store
    if (pQueueMgr->cmdType == cXorMixedCmd)
    {
        InitCompareCommand(cmd);         ///< Initialize some information not depend on application layer
    }

    /// buffer1 = source1, buffer2 = source2
    if (command->compare.addrMode == 1)
    {
        SetupXorForBlockAddress(cmd, command->compare.address.linear.src1, command->compare.address.linear.src2, 0,
            command->compare.byteCount, command->compare.rd1BlkFormat,  command->compare.rd2BlkFormat, (XorBlockFormat_t){0}, command->compare.blockCount);
    }
    else
    {
        SetupXorForLinkList(cmd, command->compare.address.ssd.src1, command->compare.address.ssd.src2, (SsdCfgPara_t){0},
            command->compare.byteCount, command->compare.rd1BlkFormat, command->compare.rd2BlkFormat, (XorBlockFormat_t){0}, command->compare.blockCount);

        cmd->cfg0.b.LLA_PARDIS = command->compare.address.ssd.parityChk ? 0 : 1;
    }

    /// Configure read channel 1 AES
    if (command->compare.isDecrypt)
    {
        cmd->cfg0.b.RDBUFF_AES_CTRL &= 0x2;
        cmd->AES_NAME_SPACE.b.RD_CH1 = command->compare.srcNsId;
        cmd->cfg1.b.AESNMSPINLBA = 1;
        cmd->cfg1.b.AES_CLK_EN = 1;
    }

    if (pQueueMgr->cmdType == cXorMixedCmd)
    {
        cmd->offset = (uint16_t)((pQueueMgr->offset + pQueueMgr->fwWrPtr * sizeof(XorQSearchWriteResult_t)) >> 2);
    }
    else
    {
        cmd->offset = (uint16_t)((pQueueMgr->offset + pQueueMgr->fwWrPtr * sizeof(XorQueueWriteStatus_t)) >> 2);
    }

    *cmdId = (uint16_t)pQueueMgr->fwWrPtr;
    pQueueMgr->lastCmdId = *cmdId;
    pQueueMgr->fwWrPtr = (pQueueMgr->fwWrPtr + 1) % pQueueMgr->qDepth;

    TriggerCmdQueue(pQueueMgr->qId);                          ///< Trigger writer pointer increment
#endif
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configurate a bit count command and push this command into specified xor hardware queue.
           Note: The initialized core has access to push command, while the other cores do not

    @param[in]  pQueueMgr    FW queue manager which has queue header and queue buffer
    @param[in]  command      XOR pattern bit count command's information needs to be configured by the application layer
    @param[in]  cmdId        save current command's index in current queue, FW requires it when querying the status and results of command execution

    @return     Error_t      cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                             cEcInvalidParameter: push command type not matches queue's command type or
                                                     'pQueueMgr' is NULL(UT check)
                             cEcError: command queue is full
                             cEcRequestAborted : Status of the previous command at the same location has not been read
                             cEcNoError: push command into queue is success
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
Error_t HalXor_PushBitCountCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId)
{
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, cEcInvalidParameter);
    if (!TEST_ALIGNED(command->bitCount.address, 4) || !TEST_ALIGNED(command->bitCount.byteCount, 4) || command->bitCount.byteCount < 64)
    {
        return cEcNotAligned;
    }

    volatile XorQueueCommand_t* cmd;

    if ((pQueueMgr->cmdType != cXorBitCountCmd) && (pQueueMgr->cmdType != cXorMixedCmd))
    {
        return cEcInvalidParameter;  ///< Push command type not matches queue's command type
    }

    if (HalXor_GetPendingQueueEntry(pQueueMgr) == pQueueMgr->qDepth)
    {
        return cEcError;
    }

    if (GET_BIT(HalXor_GetStatusBitArray(pQueueMgr)[pQueueMgr->fwWrPtr / XOR_BITS_PER_BYTE], (pQueueMgr->fwWrPtr % XOR_BITS_PER_BYTE)) == 1)
    {
        return cEcRequestAborted ;    ///< Current command index can't be used
    }

    cmd = &(((XorQueueCommand_t*)(pQueueMgr + 1))[pQueueMgr->fwWrPtr]);    ///< Get a position for next command to store
    if (pQueueMgr->cmdType == cXorMixedCmd)
    {
        InitBitCountCommand(cmd);         ///< Initialize some information not depend on application layer
    }

    /// buffer1 = source
    SetupXorForBlockAddress(cmd, command->bitCount.address, 0, command->bitCount.address, command->bitCount.byteCount,
                                    (XorBlockFormat_t){ 0 }, (XorBlockFormat_t){ 0 }, (XorBlockFormat_t){ 0 }, 1);

    cmd->patSearchAndZeroCntCtrl.b.ZEROCOUNTSEL = (command->bitCount.bitValue == 0) ? 0 : 1;
    cmd->patSearchAndZeroCntCtrl.b.ZEROCOUNTEN = 1;   ///< Enable zero or one bit count
    cmd->patSearchAndZeroCntCtrl.b.SEARCHWREN = 1;

    cmd->offset = (uint16_t)((pQueueMgr->offset + pQueueMgr->fwWrPtr * sizeof(XorQSearchWriteResult_t)) >> 2);

    *cmdId = (uint16_t)pQueueMgr->fwWrPtr;
    pQueueMgr->lastCmdId = *cmdId;
    pQueueMgr->fwWrPtr = (pQueueMgr->fwWrPtr + 1) % pQueueMgr->qDepth;

    TriggerCmdQueue(pQueueMgr->qId);                          ///< Trigger writer pointer increment

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configurate a pattern fill command and push this command into specified xor hardware queue.
           Note: The initialized core has access to push command, while the other cores do not

    @param[in]  pQueueMgr    FW queue manager which has queue header and queue buffer
    @param[in]  command      XOR pattern pattern fill command's information needs to be configured by the application layer
    @param[in]  cmdId        save current command's index in current queue, FW requires it when querying the status and results of command execution

    @return     Error_t      cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                             cEcInvalidParameter: push command type not matches queue's command type or
                                                     'pQueueMgr' is NULL(UT check)
                             cEcError: command queue is full
                             cEcRequestAborted : Status of the previous command at the same location has not been read
                             cEcNoError: push command into queue is success
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_ITCM
Error_t HalXor_PushPatternFillCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId)
{
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, cEcInvalidParameter);
    if (command->patternFill.addrMode == cXorLinearAddressMode)
    {
        if (!TEST_ALIGNED(command->patternFill.address.dest, 4) || !TEST_ALIGNED(command->patternFill.byteCount, 4) || command->patternFill.byteCount < 64)
        {
            return cEcNotAligned;
        }
    }
    else
    {
        if (!TEST_ALIGNED(command->patternFill.address.ssd.dest.ssdBase, 4) || !TEST_ALIGNED(command->patternFill.byteCount, 4) || command->patternFill.byteCount < 64)
        {
            return cEcNotAligned;
        }
    }

    volatile XorQueueCommand_t* cmd;

    if ((pQueueMgr->cmdType != cXorPatternFillCmd) && (pQueueMgr->cmdType != cXorMixedCmd))
    {
        return cEcInvalidParameter;  ///< Push command type not matches queue's command type
    }

    if (HalXor_GetPendingQueueEntry(pQueueMgr) == pQueueMgr->qDepth)
    {
        return cEcError;
    }

    if (GET_BIT(HalXor_GetStatusBitArray(pQueueMgr)[pQueueMgr->fwWrPtr / XOR_BITS_PER_BYTE], (pQueueMgr->fwWrPtr % XOR_BITS_PER_BYTE)) == 1)
    {
        return cEcRequestAborted ;    ///< Current command index can't be used
    }

    cmd = &(((XorQueueCommand_t*)(pQueueMgr + 1))[pQueueMgr->fwWrPtr]);    ///< Get a position for next command to store
    if (pQueueMgr->cmdType == cXorMixedCmd)
    {
        InitPatternFillCommand(cmd);         ///< Initialize some information not depend on application layer
    }

    if (command->patternFill.wrBlkFormat.bcrcEnable)
    {
        cmd->cmd01.b.SDRAMTSTPATTERN = 3;
        cmd->cmd01.b.SDRAMTSTLBACRCFRMT = ConvertCRCFormatForSDRAMTest(command->patternFill.wrBlkFormat.bcrcSeed);
    }

    /// buffer3 = destination
    if (command->patternFill.addrMode == cXorLinearAddressMode)
    {
        SetupXorForBlockAddress(cmd, 0, 0, command->patternFill.address.dest, command->patternFill.byteCount,
            (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, command->patternFill.wrBlkFormat, command->patternFill.blockCount);
    }
    else
    {
        SetupXorForLinkList(cmd, (SsdCfgPara_t){0}, (SsdCfgPara_t){0}, command->patternFill.address.ssd.dest,
            command->patternFill.byteCount, (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, command->patternFill.wrBlkFormat, command->patternFill.blockCount);

        cmd->cfg0.b.LLA_PARDIS = command->patternFill.address.ssd.parityChk ? 0 : 1;
    }

    cmd->SDRAM_TST_PTRN = command->patternFill.pattern;
    cmd->cfg1.b.USE_SD_PAT_SEED = 1;

    if (command->patternFill.isEncrypt)
    {
        cmd->cfg0.b.WRBUFF_AES_CTRL = 0;   ///< Enable write channel AES mode
        cmd->AES_NAME_SPACE.b.WR_CH = command->patternFill.destNsId;
        cmd->cfg1.b.AESNMSPINLBA = 1;
        cmd->cfg1.b.AES_CLK_EN = 1;
    }

    // Configure E2E pattern fill
    if(command->patternFill.E2eInfor.metaSize)
    {
        SetHostBlockConfiguration(cmd,
                                  command->patternFill.E2eInfor.FirstBlockRatio,
                                  command->patternFill.E2eInfor.Buf_Host_BlockRatio,
                                  command->patternFill.E2eInfor.E2E_Index,
                                  command->patternFill.E2eInfor.AppTagMask,
                                  command->patternFill.E2eInfor.StorageTagMask);

        SetWriteBufferDIF(cmd,
                          command->patternFill.E2eInfor.RefTag,
                          command->patternFill.E2eInfor.AppTag,
                          command->patternFill.E2eInfor.StorageTag);

        if(command->patternFill.E2eInfor.StorageTagSize != 0)
        {
            cmd->cmd23.b.STS_EN  = 1;
            cmd->bufBlkCfg.b.STS_FIELD = command->patternFill.E2eInfor.StorageTagSize;
        }
        cmd->GUARD_INFOR_EXT.b.GUARD_SIZE = command->patternFill.E2eInfor.GuardSizeSel;

        cmd->cfg0.b.HGRD_EN2 = 1;
        cmd->cfg0.b.HAPP_EN2 = 1;
        cmd->cfg0.b.HREF_EN2 = 1;
    }

    if (pQueueMgr->cmdType == cXorMixedCmd)
    {
        cmd->offset = (uint16_t)((pQueueMgr->offset + pQueueMgr->fwWrPtr * sizeof(XorQSearchWriteResult_t)) >> 2);
    }
    else
    {
        cmd->offset = (uint16_t)((pQueueMgr->offset + pQueueMgr->fwWrPtr * sizeof(XorQueueWriteStatus_t)) >> 2);
    }

    *cmdId = (uint16_t)pQueueMgr->fwWrPtr;
    pQueueMgr->lastCmdId = *cmdId;
    pQueueMgr->fwWrPtr = (pQueueMgr->fwWrPtr + 1) % pQueueMgr->qDepth;

    TriggerCmdQueue(pQueueMgr->qId);                          ///< Trigger writer pointer increment

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configurate a memory self-check command and push this command into specified xor hardware queue.
           Note: The initialized core has access to push command, while the other cores do not

    @param[in]  pQueueMgr    FW queue manager which has queue header and queue buffer
    @param[in]  command      XOR memory self-check command's information needs to be configured by the application layer
    @param[in]  cmdId        save current command's index in current queue, FW requires it when querying the status and results of command execution

    @return     Error_t      cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                             cEcInvalidParameter: push command type not matches queue's command type or
                                                     'pQueueMgr' is NULL(UT check)
                             cEcError: command queue is full
                             cEcRequestAborted : Status of the previous command at the same location has not been read
                             cEcNoError: push command into queue is success
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_ITCM
Error_t HalXor_PushMemSelfCheckCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId)
{
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, cEcInvalidParameter);
    if (command->memSelfCheck.addrMode == 1)
    {
        if (!TEST_ALIGNED(command->memSelfCheck.address.src, 4) || !TEST_ALIGNED(command->memSelfCheck.byteCount, 4) || command->memSelfCheck.byteCount < 64)
        {
            return cEcNotAligned;
        }
    }
    else
    {
        if (!TEST_ALIGNED(command->memSelfCheck.address.ssd.src.ssdBase, 4) || !TEST_ALIGNED(command->memSelfCheck.byteCount, 4) || command->memSelfCheck.byteCount < 64)
        {
            return cEcNotAligned;
        }
    }

    volatile XorQueueCommand_t* cmd;

    if ((pQueueMgr->cmdType != cXorMemSelfChkCmd) && (pQueueMgr->cmdType != cXorMixedCmd))
    {
        return cEcInvalidParameter;  ///< Push command type not matches queue's command type
    }

    if (HalXor_GetPendingQueueEntry(pQueueMgr) == pQueueMgr->qDepth)
    {
        return cEcError;
    }

    if (GET_BIT(HalXor_GetStatusBitArray(pQueueMgr)[pQueueMgr->fwWrPtr / XOR_BITS_PER_BYTE], (pQueueMgr->fwWrPtr % XOR_BITS_PER_BYTE)) == 1)
    {
        return cEcRequestAborted ;    ///< Current command index can't be used
    }

    cmd = &(((XorQueueCommand_t*)(pQueueMgr + 1))[pQueueMgr->fwWrPtr]);    ///< Get a position for next command to store
    if (pQueueMgr->cmdType == cXorMixedCmd)
    {
        InitMemSelfCheckCommand(cmd);         ///< Initialize some information not depend on application layer
    }

    if (command->memSelfCheck.rdBlkFormat.bcrcEnable)
    {
        cmd->cmd01.b.SDRAMTSTPATTERN = 3;
        cmd->cmd01.b.SDRAMTSTLBACRCFRMT = ConvertCRCFormatForSDRAMTest(command->memSelfCheck.rdBlkFormat.bcrcSeed);
    }

    /// buffer1 be checked
    if (command->memSelfCheck.addrMode == 1)
    {
        SetupXorForBlockAddress(cmd, command->memSelfCheck.address.src, 0, 0, command->memSelfCheck.byteCount,
                command->memSelfCheck.rdBlkFormat, (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, command->memSelfCheck.blockCount);
    }
    else
    {
        SetupXorForLinkList(cmd, command->memSelfCheck.address.ssd.src, (SsdCfgPara_t){0}, (SsdCfgPara_t){0}, command->memSelfCheck.byteCount,
                        command->memSelfCheck.rdBlkFormat, (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, command->memSelfCheck.blockCount);

        cmd->cfg0.b.LLA_PARDIS = command->memSelfCheck.address.ssd.parityChk ? 0 : 1;
    }

    cmd->SDRAM_TST_PTRN = command->memSelfCheck.pattern;
    cmd->cfg1.b.USE_SD_PAT_SEED = 1;

    if (pQueueMgr->cmdType == cXorMixedCmd)
    {
        cmd->offset = (uint16_t)((pQueueMgr->offset + pQueueMgr->fwWrPtr * sizeof(XorQSearchWriteResult_t)) >> 2);
    }
    else
    {
        cmd->offset = (uint16_t)((pQueueMgr->offset + pQueueMgr->fwWrPtr * sizeof(XorQueueWriteStatus_t)) >> 2);
    }

    *cmdId = (uint16_t)pQueueMgr->fwWrPtr;
    pQueueMgr->lastCmdId = *cmdId;
    pQueueMgr->fwWrPtr = (pQueueMgr->fwWrPtr + 1) % pQueueMgr->qDepth;

    TriggerCmdQueue(pQueueMgr->qId);     ///< Trigger writer pointer increment

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Get executed status after starting a xor command.

    @param[in]  pQueueMgr    FW queue manager which has queue header and queue buffer
    @param[in]  cmdId        the index of xor command in current command queue
    @param[out] pCmdStatus   command execute result:
                              BIT(0)           Operation compelte
                              BIT(1)           DMAC Compare Fail
                              BIT(2)           SDRAM Test Fail.
                              BIT(3)           the storage Tag field of E2E has an Error(only for Vail B0)
                              BIT(4)           CRC errors weredetected in buffer 1
                              BIT(5)           CRC errors weredetected in buffer 2
                              BIT(6)           the single bit error for all the 3channels (RD1, RD2 and WR)(only for Vail B0)
                              BIT(7)           reserved
                              BIT(8)           indicates a failure in Logical BlockReference tag comparison between the two buffers
                              BIT(9)           indicates a failure in Logical BlockApplication Tag comparison between the two buffers
                              BIT(10)          Indicates a failure in Logical Block Guard comparison between thetwo buffers
                              BIT(11)          Channel 1 has detected a MPECC error
                              BIT(12)          Indicates a LBA error was detected in Buffer 1
                              BIT(13)          Indicates Read Channel 2 has detected a MPECC error
                              BIT(14)          Indicates Read Channel 2 has detected a LBA error
                              BIT(15)          DMAC engine reports End-to-End data protection fail
                              BIT(16)          the AXI bridge has detected a Write time out error
                              BIT(17)          the DAB has detected and error in its write FIFO.
                              BIT(18)          the DAB has received a Write abnormalResponse from AXI
                              BIT(19)          AES Engine Error
                              BIT(20)          AXI Bridge Read Timeout Error
                              BIT(21)          Indicates DAB has received an AXI Read abnormal Response
                              BIT(22)          Indicates DAB has detected an AXI Read burst length error.
                              BIT(23)          reserved
                              BIT(24)          write Channel Double Error has been detected
                              BIT(25)          read Channel1 Double Error has been detected
                              BIT(26)          read Channel2 Double Error has been detected
                              BIT(27)          the Linked List logic(s) detected a parity error onthe SSD.
                              BIT(28)          Read Buffer 1 operation complete
                              BIT(29)          Read Buffer 2 operation complete
                              BIT(30)          Write Buffer operation complete
                              BIT(31)          Engine operation complete
    @param[in]  isClear       whether or not clear command original status corresponding cmdId

    @return     HalXorError_t  cEcNoError: xor command execute success or compare result is same
                               cEcInProgress: xor command execute not completed yet
                               cEcInvalidParameter: 'pQueueMgr' is NULL(UT check) or 'cmdId' is out of queue's depth
                               cEcError: xor command execute fail
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
Error_t HalXor_GetCmdStatus(XorQueueMgr_t const* pQueueMgr, uint16_t cmdId)
{
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, cEcInvalidParameter);
    if (cmdId >= pQueueMgr->qDepth)
    {
        return cEcInvalidParameter;
    }

    volatile XorQueueWriteStatus_t* pStatus;

    if ((pQueueMgr->cmdType == cXorMixedCmd) || (pQueueMgr->cmdType == cXorSearchCmd) || (pQueueMgr->cmdType == cXorBitCountCmd))
    {
        pStatus = (XorQueueWriteStatus_t *)(HalXor_GetStatusBaseAddr(pQueueMgr) + cmdId * sizeof(XorQSearchWriteResult_t));
    }
    else
    {
        pStatus = (XorQueueWriteStatus_t *)(HalXor_GetStatusBaseAddr(pQueueMgr) + cmdId * sizeof(XorQueueWriteStatus_t));
    }

    if (pStatus->xorQCmdStatus.all == 0)
    {
        return cEcInProgress;
    }
    else if ((pStatus->xorQCmdStatus.all & XOR_STATUS_ERROR) != 0)
    {
        // pStatus->xorQCmdStatus.all = 0;
        // BA_CLR_U8_L2M(HalXor_GetStatusBitArray(pQueueMgr), cmdId);
        // return cEcError;
        #if (XOR_CQ_ENABLE_CPU == TRUE)
        HalXor_DumpXor(XOR_DUMP_PARTIAL);
        #endif
        pStatus->xorQCmdStatus.all = 0;
        BA_CLR_U8_L2M(HalXor_GetStatusBitArray(pQueueMgr), cmdId);
        return cEcError;
    }
    else
    {
        // pStatus->xorQCmdStatus.all = 0;
        // BA_CLR_U8_L2M(HalXor_GetStatusBitArray(pQueueMgr), cmdId);
        // return cEcNoError;     ///< Command execute success or compare command result is same
        ///< If true, compare command's executing result is not same or sdram test fail
        if (pStatus->xorQCmdStatus.b.XORCMPRFAIL || pStatus->xorQCmdStatus.b.SDRAMTESTFAIL)
        {
            pStatus->xorQCmdStatus.all = 0;
            BA_CLR_U8_L2M(HalXor_GetStatusBitArray(pQueueMgr), cmdId);
            return cEcMisCompare;
        }

        pStatus->xorQCmdStatus.all = 0;
        BA_CLR_U8_L2M(HalXor_GetStatusBitArray(pQueueMgr), cmdId);

        return cEcNoError;     ///< Command execute success or compare command result is same
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Get the result of xor bit count command.

    @param[in]  pQueueMgr    FW queue manager which has queue header and queue buffer
    @param[in]  cmdId        the index of xor command in current command queue

    @return     uint32_t       return the num of xor bit count command
                               INVALID_XOR_COUNT_NUM: if 'pQueueMgr' is NULL(UT check) or
                               'cmdId' is out of queue's depth
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
uint32_t HalXor_GetBitCountCmdResult(XorQueueMgr_t const* pQueueMgr, uint16_t cmdId)
{
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, INVALID_XOR_COUNT_NUM);
    if (cmdId >= pQueueMgr->qDepth)
    {
        return INVALID_XOR_COUNT_NUM;
    }

    uint32_t count;
    XorQSearchWriteResult_t* pResult;

    pResult = ((XorQSearchWriteResult_t*)HalXor_GetResultBaseAddr(pQueueMgr)) + cmdId;
    count = pResult->patternMatchOrZeroCount;    ///< Get the bit num of bit count command
    pResult->patternMatchOrZeroCount = 0;        ///< Clear result memory

    return count;
}

//-----------------------------------------------------------------------------
/**
    @brief  Get the result of xor pattern search command.

    @param[in]  pQueueMgr           FW queue manager which has queue header and queue buffer
    @param[in]  cmdId               the index of xor command in current command queue
    @param[in]  searchResult        save the search result

    @return     Error_t             cEcInvalidParameter: 'pQueueMgr' is NULL(UT check) or
                                    'cmdId' is out of queue's range
                                    cEcNoError: get search result success
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
Error_t HalXor_GetSearchCmdResult(const XorQueueMgr_t* pQueueMgr, uint16_t cmdId, XorSearchResult_t* searchResult)
{
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, cEcInvalidParameter);
    if (cmdId >= pQueueMgr->qDepth)
    {
        return cEcInvalidParameter;
    }

    XorQSearchWriteResult_t* pResult;
    uint64_t searchAddr;
    uint32_t matchCnt = 0;

    pResult = ((XorQSearchWriteResult_t*)HalXor_GetResultBaseAddr(pQueueMgr)) + cmdId;

    searchResult->patternSearchMatchCount = pResult->patternMatchOrZeroCount; ///< Get the match address num of search command
    matchCnt = pResult->patternMatchOrZeroCount;
    pResult->patternMatchOrZeroCount = 0;   ///< Clear memory

    if (searchResult->patternSearchMatchCount > 16)
    {
        matchCnt = 16;
    }

    for(uint8_t matchIndex = 0; matchIndex < matchCnt; matchIndex++)
    {
        searchAddr = pResult->patterMatchAddress[matchIndex] | ((uint64_t)pResult->extendedAddr[matchIndex] << 32);
        searchResult->patternMatchAddress[matchIndex] = (searchAddr << 2);

        /// Clear memory
        pResult->patterMatchAddress[matchIndex] = 0;
        pResult->extendedAddr[matchIndex] = 0;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Gets all queues' status buffer base address, which initialize by one core, other cores
            need to call this API to initialize queue header.

    @param[in]  pQueueMgr           FW queue manager which has queue header and queue buffer

    @return     uint32_t  return status buffer base address
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
uint32_t HalXor_GetStatusBaseAddr(XorQueueMgr_t const* pQueueMgr)
{
    return (uint32_t)HalCpu_GetCoreAddr(pQueueMgr->statusBaseAddr);
}

//-----------------------------------------------------------------------------
/**
    @brief  Gets all queues' result buffer base address, which initialize by one core, other cores
            need to call this API to initialize queue header.

    @param[in]  pQueueMgr           FW queue manager which has queue header and queue buffer

    @return     uint32_t  return result buffer base address
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
uint32_t HalXor_GetResultBaseAddr(XorQueueMgr_t const* pQueueMgr)
{
    return (uint32_t)HalCpu_GetCoreAddr(pQueueMgr->resultBaseAddr);
}

//-----------------------------------------------------------------------------
/**
    @brief  Get the queue current pended entry count.

    @param[in]  pQueueMgr              FW queue manager which has queue header and queue buffer

    @return     pendedEntryCount    0xFFFFFFFF:input pointer is null
                                    others:The available entry count.
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
uint32_t HalXor_GetPendingQueueEntry(XorQueueMgr_t const* pQueueMgr)
{
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, 0xFFFFFFFF);

    return GetCmdQueueRegisterBase(pQueueMgr->qId)->cmdQueueCnt.b.XOR_CMDQ_CNT;
}

//-----------------------------------------------------------------------------
/**
    @brief  Get the queue current available entry count.

    @param[in]  pQueueMgr              FW queue manager which has queue header and queue buffer

    @return     availbleEntryCount     0xFFFFFFFF:input pointer is null
                                       others:The available entry count.
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
uint32_t HalXor_GetAvailableQueueEntry(const XorQueueMgr_t* pQueueMgr)
{
    UT_CHECK_PTR_NOT_NULL(pQueueMgr, 0xFFFFFFFF);
    uint32_t availbleEntryCount = pQueueMgr->qDepth - HalXor_GetPendingQueueEntry(pQueueMgr);

    return availbleEntryCount;
}

//-----------------------------------------------------------------------------
/**
    @brief  Get the status bit array pointer.

    @param[in]  pQueueMgr               FW queue manager which has queue header and queue buffer

    @return     uint8_t*                Pointer to the status bit array.
**/
//-----------------------------------------------------------------------------
uint8_t* HalXor_GetStatusBitArray(XorQueueMgr_t const* pQueueMgr)
{
    return (uint8_t *)HalCpu_GetCoreAddr((uint64_t)pQueueMgr->pStatusBitVal);
}

//-----------------------------------------------------------------------------
/**
    @brief  Get command queue size.

    @param[in]

    @return     uint32_t      command queue size.
**/
//-----------------------------------------------------------------------------
uint32_t HalXor_GetCmdQueueSize(void)
{
    return sizeof(XorQueueCommand_t);
}

#if (XOR_CQ_ENABLE_CPU == TRUE)
//-----------------------------------------------------------------------------
/**
    Xor Cmd Queue simple Error handle

    @return void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
void HalXor_ErrorHandle(XorCmdType_t cmdType, uint64_t src1, uint64_t src2,
                                  uint64_t dest, uint32_t byteCount, uint32_t blockCnt,
                                  uint32_t pattern, uint8_t bitValue, uint8_t operate,
                                  uint32_t mask, XorSearchMode_t mode, void* localMsg,
                                  XorCallBackFunc_t callBackFunc)
{
    XorCQJobInfo_t* pXorJob = NULL;
    Error_t error = cEcNoError;

    if (!XOR_CQ_FREE_FASTPEEK())
    {
        ASSERT(0);
    }

    switch(cmdType)
    {
        case cXorSearchCmd:
        {
            //Need to check
            //error = HalXor_ProcSearchCmd(pXorQueueMgr, src1, pattern, byteCount, mask, bitValue, mode, 0, callBackFunc);
            break;
        }
        case cXorCopyCmd:
        {
            error = HalXor_ProcCopyCmd(pXorQueueMgr, src1, dest, byteCount, blockCnt, 0, 0, 0, 0, ((pattern == 0)? cXorSsdAddressMode : cXorLinearAddressMode), src2, localMsg, callBackFunc, XOR_AES_DISABLE, 0);
            break;
        }
        case cXorCompareCmd:
        {
            error = HalXor_ProcCompareCmd(pXorQueueMgr, src1, src2, byteCount, blockCnt, ((pattern == 0)? cXorSsdAddressMode : cXorLinearAddressMode), dest, callBackFunc);
            break;
        }
        case cXorGeneralCmd:
        {
            //Need to check
            //error = HalXor_ProcGeneralCmd(pXorQueueMgr, src1, src2, dest, operate, byteCount, 0, 0, callBackFunc);
            break;
        }
        case cXorBitCountCmd:
        {
            //Need to check
            //error = HalXor_ProcBitCountCmd(pXorQueueMgr, src1, byteCount, bitValue, callBackFunc);
            break;
        }
        case cXorPatternFillCmd:
        {
            error = HalXor_ProcPatternFillCmd(pXorQueueMgr, dest, pattern, byteCount, blockCnt, 0, 0, 0, 0, ((src1 != NULL)? cXorSsdAddressMode : cXorLinearAddressMode), src1, callBackFunc);
            break;
        }
        case cXorMemSelfChkCmd:
        {
            break;
        }
        default:
        {
            ASSERT(0);
        }
    }

    if (error != cEcNoError)
    {
        D_PRINTF("[XOR ] Clu|%d Core|%d error handle process fail, error|%x\n", HalCpu_GetClusterId(), HalCpu_GetCoreId(), error);
        ASSERT(0);
    }

    pXorJob = xorTrkInfo.tail[XOR_CQ_POOL_WAIT];
    pXorJob->jobParam.error = (uint32_t) cEcError;
}

//-----------------------------------------------------------------------------
/**
    Xor Cmd Queue Update Job Status

    @return void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_ITCM
inline void HalXor_UpdateJobStatus(XorQueueMgr_t* pQueueMgr)
{
    XorCQJobInfo_t     *pXorJob = NULL;
    XorCQJobInfo_t      errorXorJob = {0};
    XorCallBackFunc_t   cbFunc;
    Error_t             error = cEcNoError;
    bool                cXorBusyFlag = FALSE;
    uint32_t            runCount = 0;
    uint16_t            jobCnt = xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT], currIdx = xorTrkInfo.head[XOR_CQ_POOL_WAIT]->jobParam.cmdID;

    if (jobCnt == 0 && xorTrkInfo.forceUpdCQ == TRUE)
    {
        xorTrkInfo.forceUpdCQ = FALSE;
        return;
    }

    do
    {
        error = HalXor_GetCmdStatus(pQueueMgr, currIdx);
        pXorJob->jobParam.error = error;

        switch ((uint32_t)error)
        {
            case cEcInProgress:
            {
                cXorBusyFlag = TRUE;
                break;
            }
            case cEcInvalidParameter:
            {
                D_PRINTF("[XOR ] Clu|%d Core|%d Invalid cmdIdx|%d\n", HalCpu_GetClusterId(), HalCpu_GetCoreId(), currIdx);
                ASSERT(0);
                break;
            }
            default:
            {
                cXorBusyFlag = FALSE;
                break;
            }
        }

        if (cXorBusyFlag == FALSE)
        {
            pXorJob = XorPool_PopHead(XOR_CQ_POOL_WAIT);
            //D_PRINTF("[BE%d ] Xor cmdIdx|%d Done Time %d us\n",HalCpu_GetCoreId(), cmdIdx, HalTimer_GetElapsedTimeUsec(pXorJob->jobParam.pushTime));

            if (error == cEcError)
            {
                errorXorJob = *pXorJob;
                D_PRINTF("[XOR ] Error Clu|%d Core|%d Idx|%d OP|%d Src1|%x%x Src2|%x%x Dest|%x%x size|%x Pattern|%x\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()
                        , pXorJob->jobParam.cmdID
                        , pXorJob->jobParam.cmdType
                        , pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL
                        , pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL
                        , pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL
                        , pXorJob->jobParam.byteCount, pXorJob->jobParam.pattern);
                pXorJob->jobParam.error = cEcError;
            }
            else if (error == cEcMisCompare)
            {
                pXorJob->jobParam.error = cEcMisCompare;
            }

            if (pXorJob->jobParam.cmdType == cXorBitCountCmd && error == cEcNoError)
            {
                pXorJob->jobParam.callBackArg[0] = HalXor_GetBitCountCmdResult(pQueueMgr, pXorJob->jobParam.cmdID);
            }

            if ((cbFunc = pXorJob->jobParam.callBackFunction) != NULL && \
                error != cEcError) cbFunc(pXorJob);

            XorPool_PushTail(XOR_CQ_POOL_FREE, pXorJob);

            if (error == cEcError) //redo xor operate
            {
                uint64_t srcAddr1, srcAddr2, destAddr;

                srcAddr1 = MAKE_U64(errorXorJob.jobParam.src1AddrH, errorXorJob.jobParam.src1AddrL);
                srcAddr2 = MAKE_U64(errorXorJob.jobParam.src2AddrH, errorXorJob.jobParam.src2AddrL);
                destAddr = MAKE_U64(errorXorJob.jobParam.destAddrH, errorXorJob.jobParam.destAddrL);

                HalXor_ErrorHandle((XorCmdType_t)errorXorJob.jobParam.cmdType, srcAddr1, srcAddr2, destAddr, errorXorJob.jobParam.byteCount,
                                   1, errorXorJob.jobParam.pattern, 0, errorXorJob.jobParam.pattern, 0, 0, errorXorJob.jobParam.plocalMsg, errorXorJob.jobParam.callBackFunction);
            }

            jobCnt = xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT];
            if (!jobCnt && (xorTrkInfo.forceUpdCQ == TRUE)) xorTrkInfo.forceUpdCQ = FALSE;
        }

        if (xorTrkInfo.forceUpdCQ == TRUE)
        {
            if(++runCount > XOR_TIMEOUT)
            {
                D_PRINTF("[XOR ] Clu|%d Core|%d XOR Update Timeout! \n", HalCpu_GetClusterId() ,HalCpu_GetCoreId());
                ASSERT(0);
            }

            HalTimer_DelayUsec(1);
        }

        if (jobCnt && currIdx != xorTrkInfo.head[XOR_CQ_POOL_WAIT]->jobParam.cmdID)
        {
            runCount    = 0;
            currIdx     = xorTrkInfo.head[XOR_CQ_POOL_WAIT]->jobParam.cmdID;
        }
    }while((jobCnt && (cXorBusyFlag != TRUE)) || xorTrkInfo.forceUpdCQ == TRUE);
}

//-----------------------------------------------------------------------------
/**
    Xor push specific command to local command queue

    @param[in]  cmdType      Specific operation
    @param[in]  srcAddr1     Source address 1
    @param[in]  srcAddr2     Source address 2
    @param[in]  destAddr     Destination address
    @param[in]  byteCount    byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  pattern      32-bit pattern used for compare with source data
    @param[in]  cmdId        xor queue command index
    @param[in]  callBackFunc xor operation completion call back function
**/
//-----------------------------------------------------------------------------
ITCM_CODE void XorPool_PushJob(XorCmdType_t cmdType, uint64_t srcAddr1, uint64_t srcAddr2, uint64_t destAddr, uint32_t byteCount, uint32_t pattern, uint16_t cmdId, void* localMsg, XorCallBackFunc_t callBackFunc)
{
    XorCQJobInfo_t     *pXorJob = NULL;
    pXorJob = XorPool_PopHead(XOR_CQ_POOL_FREE);

    pXorJob->jobParam.src1AddrL         = U64_TO_U32_L(srcAddr1);
    pXorJob->jobParam.src1AddrH         = U64_TO_U32_H(srcAddr1);
    pXorJob->jobParam.src2AddrL         = U64_TO_U32_L(srcAddr2);
    pXorJob->jobParam.src2AddrH         = U64_TO_U32_H(srcAddr2);
    pXorJob->jobParam.destAddrL         = U64_TO_U32_L(destAddr);
    pXorJob->jobParam.destAddrH         = U64_TO_U32_H(destAddr);
    pXorJob->jobParam.byteCount         = byteCount;
    pXorJob->jobParam.pattern           = pattern;
    pXorJob->jobParam.callBackFunction  = callBackFunc;
    pXorJob->jobParam.cmdID             = (uint16_t)cmdId;
    pXorJob->jobParam.cmdType           = (uint16_t)cmdType;
    pXorJob->jobParam.plocalMsg         = (uint32_t*)localMsg;

    XorPool_PushTail(XOR_CQ_POOL_WAIT, pXorJob);
}

//-----------------------------------------------------------------------------
/**
    push xor msg into tail

    @param[in]  msg pool
    @param[in]  pointer of msg
**/
//-----------------------------------------------------------------------------
ITCM_CODE void XorPool_PushTail(XorCQPool_t pool, XorCQJobInfo_t* pXorJob)
{
    if (xorTrkInfo.tail[pool] == NULL)
    {
        xorTrkInfo.head[pool] = xorTrkInfo.tail[pool] = pXorJob;
    }
    else
    {
        xorTrkInfo.tail[pool]->next = pXorJob;
        xorTrkInfo.tail[pool]       = pXorJob;
    }

    xorTrkInfo.jobCnt[pool]++;
}

//-----------------------------------------------------------------------------
/**
    pop xor msg from head

    @param[in]  msg pool

    @return pointer of msg
**/
//-----------------------------------------------------------------------------
ITCM_CODE XorCQJobInfo_t* XorPool_PopHead(XorCQPool_t pool)
{
    XorCQJobInfo_t* pXorJob = NULL;

    ASSERT(xorTrkInfo.jobCnt[pool]);

    if (xorTrkInfo.jobCnt[pool])
    {
        pXorJob = xorTrkInfo.head[pool];

        if (pXorJob == xorTrkInfo.tail[pool])
        {
            xorTrkInfo.head[pool] = xorTrkInfo.tail[pool] = NULL;
        }
        else
        {
            xorTrkInfo.head[pool] = pXorJob->next;
        }

        pXorJob->next = NULL;

        xorTrkInfo.jobCnt[pool]--;
    }

    if (pool == XOR_CQ_POOL_FREE)
    {
        MEM_CLR(pXorJob, sizeof(XorCQJobInfo_t));
    }
    return pXorJob;
}
#endif

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief XOR command queue stop pointer interrupt enable/disable.

    @param[in]  queueId    command queue id
    @param[in]  enable
                           FALSE: disable stop interrupt of specified command queue
                           TRUE: enable stop interrupt of specified command queue

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
void HalXor_EnableStopModeIntr(XorQueueId_t queueId, bool enable)
{
    uint32_t enableBit;

    switch (queueId)
    {
        case cXorQueueId0:
            enableBit = cXorQ0StopModeMsk;
            break;

        case cXorQueueId1:
            enableBit = cXorQ1StopModeMsk;
            break;

        case cXorQueueId2:
            enableBit = cXorQ2StopModeMsk;
            break;

        case cXorQueueId3:
             enableBit = cXorQ3StopModeMsk;
             break;

        case cXorQueueId4:
            enableBit = cXorQ4StopModeMsk;
            break;
        default:
            return;
            break;
    }

    if (enable)
    {
        rXor64.intrControlAndStatusInsideDmac.all &= (~enableBit);
    }
    else
    {
        rXor64.intrControlAndStatusInsideDmac.all |= (enableBit);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief XOR command queue error interrupt enable/disable.

    @param[in]  queueId    command queue id
    @param[in]  enable
                           FALSE: disable error interrupt of specified command queue
                           TRUE: enable error interrupt of specified command queue

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
void HalXor_EnableErrorIntr(XorQueueId_t queueId, bool enable)
{
    uint32_t enableBit;

    switch (queueId)
    {
        case cXorQueueId0:
            enableBit = cXorQ0DoneErrMsk;
            break;

        case cXorQueueId1:
            enableBit = cXorQ1DoneErrMsk;
            break;

        case cXorQueueId2:
            enableBit = cXorQ2DoneErrMsk;
            break;

        case cXorQueueId3:
             enableBit = cXorQ3DoneErrMsk;
             break;

        case cXorQueueId4:
            enableBit = cXorQ4DoneErrMsk;
            break;
        default:
            return;
            break;
    }

    if (enable)
    {
        rXor64.intrControlAndStatusInsideDmac.all &= (~enableBit);
    }
    else
    {
        rXor64.intrControlAndStatusInsideDmac.all |= (enableBit);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief XOR command queue done interrupt enable/disable.

    @param[in]  queueId    command queue id
    @param[in]  enable
                           FALSE: disable done interrupt of specified command queue
                           TRUE: enable done interrupt of specified command queue

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
void HalXor_EnableDoneIntr(XorQueueId_t queueId, bool enable)
{
    uint32_t enableBit;

    switch (queueId)
    {
        case cXorQueueId0:
            enableBit = cXorQ0DoneMsk;
            break;

        case cXorQueueId1:
            enableBit = cXorQ1DoneMsk;
            break;

        case cXorQueueId2:
            enableBit = cXorQ2DoneMsk;
            break;

        case cXorQueueId3:
             enableBit = cXorQ3DoneMsk;
             break;

        case cXorQueueId4:
            enableBit = cXorQ4DoneMsk;
            break;
        default:
            return;
            break;
    }

    if (enable)
    {
        rXor64.intrControlAndStatusInsideDmac.all &= (~enableBit);
    }
    else
    {
        rXor64.intrControlAndStatusInsideDmac.all |= (enableBit);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Initialize some necessary information of search command not depend on application layer.

    @param[in]  searchCmd       Pointer to a search command to init necessary information,
                                that not depend on application layer.

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
static void InitSearchCommand(volatile XorQueueCommand_t* searchCmd)
{
    searchCmd->cfg0.all = 0x1080;
    searchCmd->cfg1.all = 0;
    searchCmd->cmd01.all = 0x13;
    searchCmd->cmd23.all = 0;
    searchCmd->READ_LBA0 = 0;
    searchCmd->READ_LBA1 = 0;
    searchCmd->WRITE_LBA0 = 0;
    searchCmd->WRITE_LBA0 = 0;
    searchCmd->READ_CH2_LBA0 = 0;
    searchCmd->READ_CH2_LBA1 = 0;
    searchCmd->bufBlkCfg.all = 0;
    searchCmd->WRITE_LBART = 0;
    searchCmd->WRITE_APP = 0;
    searchCmd->SDRAM_TST_PTRN = 0;
    searchCmd->AES_NAME_SPACE.all = 0;
    searchCmd->EXTRA_CMD = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief  Initialize some necessary information of general command not depend on application layer.

    @param[in]  GeneralCmd        Pointer to a compare command to init necessary information,
                                 that not depend on application layer.

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_CODE_DRAM
static void InitGeneralCommand(volatile XorQueueCommand_t* GeneralCmd)
{
    GeneralCmd->cfg0.all = 0x1080;
    GeneralCmd->cfg1.all = 0;
    GeneralCmd->cmd01.all = 3;
    GeneralCmd->cmd23.all = 0;
    GeneralCmd->READ_LBA0 = 0;
    GeneralCmd->READ_LBA1 = 0;
    GeneralCmd->WRITE_LBA0 = 0;
    GeneralCmd->WRITE_LBA0 = 0;
    GeneralCmd->READ_CH2_LBA0 = 0;
    GeneralCmd->READ_CH2_LBA1 = 0;
    GeneralCmd->patSearchAndZeroCntCtrl.all = 0;
    GeneralCmd->SEARCH_PATTERN = 0;
    GeneralCmd->SEARCH_PATTERN_MASK = 0;
    GeneralCmd->bufBlkCfg.all = 0;
    GeneralCmd->WRITE_LBART = 0;
    GeneralCmd->WRITE_APP = 0;
    GeneralCmd->SDRAM_TST_PTRN = 0;
    GeneralCmd->AES_NAME_SPACE.all = 0;
    GeneralCmd->EXTRA_CMD = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief  Initialize some necessary information of copy command not depend on application layer.

    @param[in]  copyCmd       Pointer to a search command to init necessary information,
                              that not depend on application layer.

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
static void InitCopyCommand(volatile XorQueueCommand_t* copyCmd)
{
    copyCmd->cfg0.all = 0x1080;
    copyCmd->cfg1.all = 0;
    copyCmd->cmd01.all = 0x13;
    copyCmd->cmd23.all = 0;
    copyCmd->READ_LBA0 = 0;
    copyCmd->READ_LBA1 = 0;
    copyCmd->WRITE_LBA0 = 0;
    copyCmd->WRITE_LBA0 = 0;
    copyCmd->READ_CH2_LBA0 = 0;
    copyCmd->READ_CH2_LBA1 = 0;
    copyCmd->patSearchAndZeroCntCtrl.all = 0;
    copyCmd->SEARCH_PATTERN = 0;
    copyCmd->SEARCH_PATTERN_MASK = 0;
    copyCmd->bufBlkCfg.all = 0;
    copyCmd->WRITE_LBART = 0;
    copyCmd->WRITE_APP = 0;
    copyCmd->SDRAM_TST_PTRN = 0;
    copyCmd->AES_NAME_SPACE.all = 0;
    copyCmd->EXTRA_CMD = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief  Initialize some necessary information of compare command not depend on application layer.

    @param[in]  compareCmd       Pointer to a compare command to init necessary information,
                                 that not depend on application layer.

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
static void InitCompareCommand(volatile XorQueueCommand_t* compareCmd)
{
    compareCmd->cfg0.all = 0x1080;
    compareCmd->cfg1.all = 0;
    compareCmd->cmd01.all = 0xF;
    compareCmd->cmd23.all = 0;
    compareCmd->READ_LBA0 = 0;
    compareCmd->READ_LBA1 = 0;
    compareCmd->WRITE_LBA0 = 0;
    compareCmd->WRITE_LBA0 = 0;
    compareCmd->READ_CH2_LBA0 = 0;
    compareCmd->READ_CH2_LBA1 = 0;
    compareCmd->patSearchAndZeroCntCtrl.all = 0;
    compareCmd->SEARCH_PATTERN = 0;
    compareCmd->SEARCH_PATTERN_MASK = 0;
    compareCmd->bufBlkCfg.all = 0;
    compareCmd->WRITE_LBART = 0;
    compareCmd->WRITE_APP = 0;
    compareCmd->SDRAM_TST_PTRN = 0;
    compareCmd->AES_NAME_SPACE.all = 0;
    compareCmd->EXTRA_CMD = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief  Initialize some necessary information of bit count command not depend on application layer.

    @param[in]  bitCountCmd       Pointer to a bit count command to init necessary information,
                                  that not depend on application layer.

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_DRAM
static void InitBitCountCommand(volatile XorQueueCommand_t* bitCountCmd)
{
    bitCountCmd->cfg0.all = 0x1080;
    bitCountCmd->cfg1.all = 0;
    bitCountCmd->cmd01.all = 0x13;
    bitCountCmd->cmd23.all = 0;
    bitCountCmd->READ_LBA0 = 0;
    bitCountCmd->READ_LBA1 = 0;
    bitCountCmd->WRITE_LBA0 = 0;
    bitCountCmd->WRITE_LBA0 = 0;
    bitCountCmd->READ_CH2_LBA0 = 0;
    bitCountCmd->READ_CH2_LBA1 = 0;
    bitCountCmd->patSearchAndZeroCntCtrl.all = 0;
    bitCountCmd->SEARCH_PATTERN = 0;
    bitCountCmd->SEARCH_PATTERN_MASK = 0;
    bitCountCmd->bufBlkCfg.all = 0;
    bitCountCmd->WRITE_LBART = 0;
    bitCountCmd->WRITE_APP = 0;
    bitCountCmd->SDRAM_TST_PTRN = 0;
    bitCountCmd->AES_NAME_SPACE.all = 0;
    bitCountCmd->EXTRA_CMD = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief  Initialize some necessary information of pattern fill command not depend on application layer.

    @param[in]  patternFillCmd       Pointer to a pattern fill command to init necessary information,
                                     that not depend on application layer.

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
static void InitPatternFillCommand(volatile XorQueueCommand_t* patternFillCmd)
{
    patternFillCmd->cfg0.all = 0x1080;
    patternFillCmd->cfg1.all = 0;
    patternFillCmd->cmd01.all = 0x8004113;     ///< Bit[25]:0x0, Clear 'SDRAM Test Write LBA Increment Disable' flag.
                                               ///< Bit[27]:0x1, Add ability to zero filed pattern for n consecutive sectors start with LBA
    patternFillCmd->cmd23.all = 0;
    patternFillCmd->READ_LBA0 = 0;
    patternFillCmd->READ_LBA1 = 0;
    patternFillCmd->WRITE_LBA0 = 0;
    patternFillCmd->WRITE_LBA0 = 0;
    patternFillCmd->READ_CH2_LBA0 = 0;
    patternFillCmd->READ_CH2_LBA1 = 0;
    patternFillCmd->patSearchAndZeroCntCtrl.all = 0;
    patternFillCmd->SEARCH_PATTERN = 0;
    patternFillCmd->SEARCH_PATTERN_MASK = 0;
    patternFillCmd->bufBlkCfg.all = 0;
    patternFillCmd->WRITE_LBART = 0;
    patternFillCmd->WRITE_APP = 0;
    patternFillCmd->SDRAM_TST_PTRN = 0;
    patternFillCmd->AES_NAME_SPACE.all = 0;
    patternFillCmd->EXTRA_CMD = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief  Initialize some necessary information of memory self-check command not depend on application layer.

    @param[in]  blkPatternFillCmd       Pointer to a self-check command to init necessary information,
                                        that not depend on application layer.

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
static void InitMemSelfCheckCommand(volatile XorQueueCommand_t* memSelfChkCmd)
{
    memSelfChkCmd->cfg0.all = 0x1080;
    memSelfChkCmd->cfg1.all = 0;
    memSelfChkCmd->cmd01.all = 0x2113;
    memSelfChkCmd->cmd23.all = 0;
    memSelfChkCmd->READ_LBA0 = 0;
    memSelfChkCmd->READ_LBA1 = 0;
    memSelfChkCmd->WRITE_LBA0 = 0;
    memSelfChkCmd->WRITE_LBA0 = 0;
    memSelfChkCmd->READ_CH2_LBA0 = 0;
    memSelfChkCmd->READ_CH2_LBA1 = 0;
    memSelfChkCmd->patSearchAndZeroCntCtrl.all = 0;
    memSelfChkCmd->SEARCH_PATTERN = 0;
    memSelfChkCmd->SEARCH_PATTERN_MASK = 0;
    memSelfChkCmd->bufBlkCfg.all = 0;
    memSelfChkCmd->WRITE_LBART = 0;
    memSelfChkCmd->WRITE_APP = 0;
    memSelfChkCmd->SDRAM_TST_PTRN = 0;
    memSelfChkCmd->AES_NAME_SPACE.all = 0;
    memSelfChkCmd->EXTRA_CMD = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set AXI read burst length for xor read request channel.

    @param[in]  burstLen    AXI read burst length for xor read request channel(byte)

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
static void SetBurstLen(uint16_t burstLen)
{
    rXor64.dabCfgRegister.b.CR_LEN = burstLen / (XOR_BITS_PER_BYTE * sizeof(uint32_t)) - 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Trigger dma to get a command in a hardware queue.

    @param[in]  queueId      hardware xor queue id

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
static void TriggerCmdQueue(XorQueueId_t queueId)
{
    volatile XorCmdQueueCtrl_t* rpCmdQueueCtrl;
    HalCpu_InsertDataMemoryBarrier();

    rpCmdQueueCtrl = GetCmdQueueRegisterBase(queueId);
    rpCmdQueueCtrl->cmdQueueCtrl.b.CMD_WP_INC = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Sets up the XOR configuration for the specified address mode and block format.

    @param[in]  cmd            the pointer of xor command
    @param[in]  addressMode    address mode
                               cXorSsdAddressMode: linked List logic provides channel address
                               cXorLinearAddressMode: linear or circular buffer mode
    @param[in]  rd1BlkFormat   the xor data block format in read channel 1
    @param[in]  rd2BlkFormat   the xor data block format in read channel 2
    @param[in]  wrBlkFormat    the xor data block format in write channel

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
static void SetupXorBlkFormat(volatile XorQueueCommand_t* cmd, XorAddressMode_t addressMode, XorBlockFormat_t rd1BlkFormat, XorBlockFormat_t rd2BlkFormat, XorBlockFormat_t wrBlkFormat)
{
    Cfg0Register_t cfg0;
    Cfg1Register_t cfg1;

    cfg0.b.LL1_FIXEDADDR = (uint32_t) addressMode;               ///< Read channel 1 fixed address mode
    cfg0.b.LL2_FIXEDADDR = (uint32_t) addressMode;               ///< Read channel 2 fixed address mode
    cfg0.b.LL3_FIXEDADDR = (uint32_t) addressMode;               ///< Write channel Fixed Address mode
    cfg0.b.RDBUFF_AES_CTRL = 3;                                  ///< Bypass read channel AES mode
    cfg0.b.WRBUFF_AES_CTRL = 3;                                  ///< Bypass write channel AES mode
    cfg0.b.XORMPECCEN = rd1BlkFormat.mpeccEnable ? 1 : 0;        ///< Read channel 1 2 MPECC enable
    cfg0.b.XORLBAEN = (rd1BlkFormat.hlbaSize != 0) ? 1 : 0;      ///< Read channel 1 2 HLBA enbale
    cfg0.b.XORMPECCEN2 = (wrBlkFormat.mpeccEnable) ? 1 : 0;      ///< Write channel MPECC enable
    cfg0.b.XORLBAEN2 = (wrBlkFormat.hlbaSize == 0) ? 0 : 1;      ///< Write channel HLBA enable
    cfg0.b.HLBA_32_EN = (rd1BlkFormat.hlbaSize == 4) ? 1 : 0;    ///< HLBA 4-Byte Or 8-Byte check

    if ((wrBlkFormat.fillPattern) && (wrBlkFormat.bcrcEnable))
    {
        cfg0.b.XORDATAFORMAT = wrBlkFormat.bcrcSeed;
    }
    else
    {
        cfg0.b.XORDATAFORMAT = (rd1BlkFormat.bcrcEnable) ? rd1BlkFormat.bcrcSeed : 0;      ///< Read BCRC enable
    }

    cfg1.b.USE_READ_CH2_LBA = (rd2BlkFormat.hlbaSize == 0) ? 0 : 1;    ///< Enable read channel 2 LBA sourse registers
    cfg1.b.USE_WR_XORDATAFORMAT = (wrBlkFormat.bcrcEnable) ? 1 : 0;    ///< Write BCRC enable
    cfg1.b.HLBA_FIELD_32 = (wrBlkFormat.hlbaSize == sizeof(uint32_t)) ? 1 : 0;   ///< HLBA 4-Byte Or 8-Byte
    cfg1.b.WR_XORDATAFORMAT = (wrBlkFormat.bcrcEnable) ? wrBlkFormat.bcrcSeed : 0; ///< Write channel BCRC enable
    cfg1.b.AES_CLK_EN = 1;                                             ///< MRE clock enable

    cmd->cfg0.all |= cfg0.all;
    cmd->cfg1.all |= cfg1.all;

    if (rd1BlkFormat.hlbaSize != 0)
    {
        cmd->READ_LBA0 = rd1BlkFormat.hlba & UINT32_MAX;
        cmd->READ_LBA1 = (uint32_t)(rd1BlkFormat.hlba >> 32);
    }

    if (rd2BlkFormat.hlbaSize != 0)
    {
        cmd->READ_CH2_LBA0 = rd2BlkFormat.hlba & UINT32_MAX;
        cmd->READ_CH2_LBA1 = (uint32_t)(rd2BlkFormat.hlba >> 32);
    }

    cmd->WRITE_LBA0 = wrBlkFormat.hlba & UINT32_MAX;
    cmd->WRITE_LBA1 = (uint32_t)(wrBlkFormat.hlba >> 32);
}

//-----------------------------------------------------------------------------
/**
    @brief Sets up the XOR for a simple linear memory operation.

    @param[in]  cmd            the pointer of xor command
    @param[in]  buf1Addr       start address for xor read channel 1 operation
    @param[in]  buf2Addr       start address for xor read channel 2 operation
    @param[in]  buf3Addr       start address for xor write channel operation
    @param[in]  dataSize       the data size in one block, not include BCRC
    @param[in]  rd1BlkFormat   the xor data block format in read channel 1
    @param[in]  rd2BlkFormat   the xor data block format in read channel 2
    @param[in]  wrBlkFormat    the xor data block format in write channel
    @param[in]  blockCount     number of blocks

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
static void SetupXorForBlockAddress(volatile XorQueueCommand_t* cmd, uint64_t buf1Addr, uint64_t buf2Addr, uint64_t buf3Addr, uint32_t dataSize,
                                            XorBlockFormat_t rd1BlkFormat, XorBlockFormat_t rd2BlkFormat, XorBlockFormat_t wrBlkFormat, uint16_t blockCount)
{
    uint32_t rdBlkSize = dataSize;
    uint32_t wrBlkSize = dataSize;

    /// Calculate read channel 1 and read channel 2 block size
    rdBlkSize += (rd1BlkFormat.bcrcEnable) ? XOR_BCRC_SIZE : 0;
    rdBlkSize += rd1BlkFormat.hlbaSize;
    rdBlkSize += (rd1BlkFormat.mpeccEnable) ? XOR_MPECC_SIZE : 0;

    /// Calculate write channel block size
    wrBlkSize += (wrBlkFormat.bcrcEnable) ? XOR_BCRC_SIZE : 0;
    wrBlkSize += wrBlkFormat.hlbaSize;
    wrBlkSize += (wrBlkFormat.mpeccEnable) ? XOR_MPECC_SIZE : 0;

    /// Set up buffer 1
    cmd->LL1_TblBaseAddr = (uint32_t)XOR_CONVERT_ADDR(buf1Addr);                              ///< Buffer 1 address
    cmd->LL1_StartIndxAddr = (uint32_t)XOR_CONVERT_ADDR(buf1Addr);
    cmd->LL1_StartLBA = (uint32_t)XOR_CONVERT_ADDR(buf1Addr + rdBlkSize * blockCount - 4);    ///< Buffer 1 limit address

    /// Set up extended buffer 1
    cmd->ss1Ss2Ext.SS1_TBL_BASE_ADDR = (uint32_t)(XOR_CONVERT_ADDR(buf1Addr) >> 32);          ///< Buffer 1 extended address
    cmd->ss1Ss2Ext.SS1_STR_INDX_ADDR = (uint32_t)(XOR_CONVERT_ADDR(buf1Addr) >> 32);          ///< Buffer 1 extended reload address
    /// Buffer 1 extended limit address
    cmd->ss1Ss2Ext.SS1_START_LBA = (uint32_t)(XOR_CONVERT_ADDR(buf1Addr + rdBlkSize * blockCount - 4) >> 32);

    /// Set up buffer 2
    cmd->LL2_TblBaseAddr = (uint32_t)XOR_CONVERT_ADDR(buf2Addr);                              ///< Buffer 2 address
    cmd->LL2_StartIndxAddr = (uint32_t)XOR_CONVERT_ADDR(buf2Addr);                            ///< Buffer 2 reload address
    cmd->LL2_StartLBA = (uint32_t)XOR_CONVERT_ADDR(buf2Addr + rdBlkSize * blockCount - 4);    ///< Buffer 2 limit address

    /// Set up extended buffer 2
    cmd->ss1Ss2Ext.SS2_TBL_BASE_ADDR = (uint32_t)(XOR_CONVERT_ADDR(buf2Addr) >> 32);          ///< Buffer 2 extended address
    cmd->ss1Ss2Ext.SS2_STR_INDX_ADDR = (uint32_t)(XOR_CONVERT_ADDR(buf2Addr) >> 32);          ///< Buffer 2 extended reload address
    /// Buffer 2 extended limit address
    cmd->ss1Ss2Ext.SS2_START_LBA = (uint32_t)(XOR_CONVERT_ADDR(buf2Addr + rdBlkSize * blockCount - 4) >> 32);

    /// Set up buffer 3
    cmd->LL3_TblBaseAddr = (uint32_t)XOR_CONVERT_ADDR(buf3Addr);                              ///< Buffer 3 address
    cmd->LL3_StartIndxAddr = (uint32_t)XOR_CONVERT_ADDR(buf3Addr);                            ///< Buffer 3 reload address
    cmd->LL3_StartLBA = (uint32_t)XOR_CONVERT_ADDR(buf3Addr + wrBlkSize * blockCount - 4);    ///< Buffer 3 limit address

    /// Set up extended buffer 3
    cmd->ss3ExtAndChk.SS3_TBL_BASE_ADDR = (uint32_t)(XOR_CONVERT_ADDR(buf3Addr) >> 32);          ///< Buffer 3 extended address
    cmd->ss3ExtAndChk.SS3_STR_INDX_ADDR = (uint32_t)(XOR_CONVERT_ADDR(buf3Addr) >> 32);          ///< Buffer 3 extended reload address
    /// Buffer 3 extended limit address
    cmd->ss3ExtAndChk.SS3_START_LBA = (uint32_t)(XOR_CONVERT_ADDR(buf3Addr + wrBlkSize * blockCount - 4) >> 32);

    /// Setup size
    if (rd1BlkFormat.bcrcEnable || (wrBlkFormat.bcrcEnable && wrBlkFormat.fillPattern))
    {
        dataSize += XOR_BCRC_SIZE;
    }
    cmd->blkSize = dataSize;
    cmd->blkCnt = blockCount;

    /// Setup read channel and write channel format
    SetupXorBlkFormat(cmd, cXorLinearAddressMode, rd1BlkFormat, rd2BlkFormat, wrBlkFormat);
}

//-----------------------------------------------------------------------------
/**
    @brief Sets up the XOR for link list memory operation.

    @param[in]  cmd            the pointer of xor command
    @param[in]  rd1            sub-segment descriptor table parameters for read channel 1 during link list mode
    @param[in]  rd2            sub-segment descriptor table parameters for read channel 2 during link list mode
    @param[in]  wr             sub-segment descriptor table parameters for write channel during link list mode
    @param[in]  dataSize       the data size in one block, not include BCRC
    @param[in]  rd1BlkFormat   the xor data block format in read channel 1
    @param[in]  rd2BlkFormat   the xor data block format in read channel 2
    @param[in]  wrBlkFormat    the xor data block format in write channel
    @param[in]  blockCount     number of blocks

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
static void SetupXorForLinkList(volatile XorQueueCommand_t* cmd, SsdCfgPara_t rd1, SsdCfgPara_t rd2, SsdCfgPara_t wr, uint32_t dataSize,
                                    XorBlockFormat_t rd1BlkFormat, XorBlockFormat_t rd2BlkFormat, XorBlockFormat_t wrBlkFormat, uint16_t blockCount)
{
    /// Set up buffer 1
    cmd->LL1_TblBaseAddr = (uint32_t)XOR_CONVERT_ADDR(rd1.ssdBase);    ///< SSD base address
    cmd->LL1_StartIndxAddr = rd1.startSsdIndex;                        ///< Source SSD start index

    /// Set up extended buffer 1
    cmd->ss1Ss2Ext.SS1_TBL_BASE_ADDR = (uint32_t)(XOR_CONVERT_ADDR(rd1.ssdBase) >> 32);     ///< Source SSD extended base address

    /// Set up buffer 2
    cmd->LL2_TblBaseAddr = (uint32_t)XOR_CONVERT_ADDR(rd2.ssdBase);    ///< SSD base address
    cmd->LL2_StartIndxAddr = rd2.startSsdIndex;                        ///< Source SSD start index

    /// Set up extended buffer 2
    cmd->ss1Ss2Ext.SS2_TBL_BASE_ADDR = (uint32_t)(XOR_CONVERT_ADDR(rd2.ssdBase) >> 32);     ///< Source SSD extended base address

    /// Set up buffer 3
    cmd->LL3_TblBaseAddr = (uint32_t)XOR_CONVERT_ADDR(wr.ssdBase);    ///< SSD base address
    cmd->LL3_StartIndxAddr = wr.startSsdIndex;                        ///< Source SSD start index

    /// Set up extended buffer 3
    cmd->ss3ExtAndChk.SS3_TBL_BASE_ADDR = (uint32_t)(XOR_CONVERT_ADDR(wr.ssdBase) >> 32);   ///< Source SSD extended base address

    /// Set up size
    cmd->blkSize = (dataSize + (rd1BlkFormat.bcrcEnable ? XOR_BCRC_SIZE : 0));
    cmd->blkCnt = blockCount;

    /// Setup read channel and write channel format
    SetupXorBlkFormat(cmd, cXorSsdAddressMode, rd1BlkFormat, rd2BlkFormat, wrBlkFormat);
}

//-----------------------------------------------------------------------------
/**
    @brief Sets up the XOR for a simple linear memory operation of reversed search command.

    @param[in]  cmd          the pointer of xor command
    @param[in]  buf1Addr     start address for xor read channel 1 operation
    @param[in]  byteCount    the size of data operation(byte)

    @return     void
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_DRAM
static void SetupXorForReversedSearchCmd(volatile XorQueueCommand_t* cmd, uint64_t buf1Addr, uint32_t byteCount)
{
    uint32_t reversedSize;

    reversedSize = XOR_ROUND_UP(byteCount, HalXor_GetBurstLen());

    /// Set up buffer 1
    cmd->LL1_TblBaseAddr = (uint32_t)XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4);     ///< Buffer 1 address
    cmd->LL1_StartIndxAddr = (uint32_t)XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4);   ///< Buffer 1 reload address
    cmd->LL1_StartLBA = (uint32_t)XOR_REVERSE_ADDR(buf1Addr);                           ///< Buffer 1 limit address

    /// Set up extended buffer 1
    cmd->ss1Ss2Ext.SS1_TBL_BASE_ADDR = (uint32_t)(XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4) >> 32);   ///< Buffer 1 extended address
    cmd->ss1Ss2Ext.SS1_STR_INDX_ADDR = (uint32_t)(XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4) >> 32);   ///< Buffer 1 extended reload address
    cmd->ss1Ss2Ext.SS1_START_LBA = (uint32_t)(XOR_REVERSE_ADDR(buf1Addr) >> 32);                          ///< Buffer 1 extended limit address

    /// Set up buffer 2
    cmd->LL2_TblBaseAddr = 0;                              ///< Buffer 2 address
    cmd->LL2_StartIndxAddr = 0;                            ///< Buffer 2 reload address
    cmd->LL2_StartLBA = 0;                                 ///< Buffer 2 limit address

    /// Set up extended buffer 2
    cmd->ss1Ss2Ext.SS2_TBL_BASE_ADDR = 0;                  ///< Buffer 2 extended address
    cmd->ss1Ss2Ext.SS2_STR_INDX_ADDR = 0;                  ///< Buffer 2 extended reload address
    /// Buffer 2 extended limit address
    cmd->ss1Ss2Ext.SS2_START_LBA = 0;

    /// Set up buffer 3
    cmd->LL3_TblBaseAddr = (uint32_t)XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4);            ///< Buffer 3 address
    cmd->LL3_StartIndxAddr = (uint32_t)XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4);          ///< Buffer 3 reload address
    cmd->LL3_StartLBA = (uint32_t)XOR_REVERSE_ADDR(buf1Addr);                                  ///< Buffer 3 limit address

    /// Set up extended buffer 3
    cmd->ss3ExtAndChk.SS3_TBL_BASE_ADDR = (uint32_t)(XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4) >> 32);   ///< Buffer 3 extended address
    cmd->ss3ExtAndChk.SS3_STR_INDX_ADDR = (uint32_t)(XOR_REVERSE_ADDR(buf1Addr + reversedSize - 4) >> 32);   ///< Buffer 3 extended reload address
    cmd->ss3ExtAndChk.SS3_START_LBA = (uint32_t)(XOR_REVERSE_ADDR(buf1Addr) >> 32);                 /// Buffer 3 extended limit address

    /// Set up size
    cmd->blkSize = reversedSize;
    cmd->blkCnt = 1;

    /// Setup read channel and write channel format
    SetupXorBlkFormat(cmd, cXorLinearAddressMode, (XorBlockFormat_t){0}, (XorBlockFormat_t){0}, (XorBlockFormat_t){0});
}

//-----------------------------------------------------------------------------
/**
    @brief Get the start address of register for a specified hardware queue.

    @param[in]  queueId                queue id

    @return     XorCmdQueueCtrl_t*     return the start hardware address of command queue
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
static volatile XorCmdQueueCtrl_t* GetCmdQueueRegisterBase(XorQueueId_t queueId)
{
    /// Select command queue registers
    uint32_t addr = (uint32_t)&rXor64.commandFifo1StartingAddress;
    return (volatile XorCmdQueueCtrl_t*)(addr + (uint32_t)queueId * sizeof(XorCmdQueueCtrl_t));
}

//-----------------------------------------------------------------------------
/**
    @brief Set the Host Block Configuration for a specified hardware queue entry.

    @param[in]  XorQueueCommand_t   pCmd
    @param[in]  FirstBlockRatio
    @param[in]  Buf_Host_BlockRatio
    @param[in]  E2E_Index

    @return     void
**/
//-----------------------------------------------------------------------------
static void SetHostBlockConfiguration(volatile XorQueueCommand_t* pCmd,
                                                uint32_t FirstBlockRatio,
                                                uint32_t Buf_Host_BlockRatio,
                                                uint32_t E2E_Index,
                                                uint16_t AppTagMask,
                                                uint64_t StorageTagMask)
{
    if (FirstBlockRatio & (1 << 8))
    {
        pCmd->bufBlkCfg.b.FIRSTHOSTBLOCK_RATIO_EN = 1;
        pCmd->bufBlkCfg.b.FIRSTHOSTBLOCKRATIO = FirstBlockRatio & 0xFF;
    }
    else
    {
        pCmd->bufBlkCfg.b.FIRSTHOSTBLOCK_RATIO_EN = 0;
    }

    pCmd->bufBlkCfg.b.BUFFHOSTBLOCKRATIO  = Buf_Host_BlockRatio & 0xFF;
    pCmd->bufBlkCfg.b.E2EINDEX = E2E_Index & 0xFF;

    pCmd->STORAGE_TAG_MASK_LSB = (uint32_t)(StorageTagMask & U32_ALL_BIT_SET);
    pCmd->STORAGE_TAG_MASK_MSB = (uint32_t)((StorageTagMask >> 32) & U32_ALL_BIT_SET);

    return;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the Write Buffer DIF for a specified hardware queue entry.

    @param[in]  XorQueueCommand_t   pCmd
    @param[in]  RefTag
    @param[in]  AppTag

    @return     void
**/
//-----------------------------------------------------------------------------
static void SetWriteBufferDIF(volatile XorQueueCommand_t* pCmd, uint64_t RefTag, uint16_t AppTag, uint64_t StorageTag)
{
    pCmd->WRITE_APP   = AppTag;
    pCmd->WRITE_LBART = (uint32_t)(RefTag & U32_ALL_BIT_SET);
    pCmd->REF_TAG_MSB = (uint32_t)((RefTag>>32) & U32_ALL_BIT_SET);

    pCmd->STORAGE_TAG_LSB = (uint32_t)(StorageTag & U32_ALL_BIT_SET);
    pCmd->STORAGE_TAG_MSB = (uint32_t)((StorageTag>>32) & U32_ALL_BIT_SET);
    return;
}

//-----------------------------------------------------------------------------
/**
    @brief XOR get command queue interrupt status.

    @param[in]  queueId     cmd queue ID for XOR
    @param[in]  intrType     interrupt type for XOR

    @return     bool
                            FALSE:interrupt not happened
                            TRUE:interrupt happened
**/
//-----------------------------------------------------------------------------
bool HalXor_GetCmdQueueIntrStatus(XorQueueId_t queueId,XorIntrType_t intrType)
{
    bool status = 0;
    uint32_t statusIdx = 0;

    if((queueId >= cNumOfXorQueue) || (intrType >= cNumOfcXorIntrType))
    {
        return status;
    }

    statusIdx = XOR_INTR_STATUS_CMD_BIT_IDX + queueId * cNumOfcXorIntrType + intrType;
    status = (rXor64.intrControlAndStatusInsideDmac.all>>statusIdx) & BIT(0);

    return status;
}

//-----------------------------------------------------------------------------
/**
    @brief XOR clear command queue interrupt status.

    @param[in]  queueId     cmd queue ID for XOR
    @param[in]  intrType     interrupt type for XOR

    @return     void
**/
//-----------------------------------------------------------------------------
void HalXor_ClrCmdQueueIntrStatus(XorQueueId_t queueId,XorIntrType_t intrType)
{
    uint32_t statusIdx = 0;
    uint32_t status = 0;

    if((queueId >= cNumOfXorQueue) || (intrType >= cNumOfcXorIntrType))
    {
        return;
    }

    statusIdx = XOR_INTR_STATUS_CMD_BIT_IDX + queueId * cNumOfcXorIntrType + intrType;
    status = rXor64.intrControlAndStatusInsideDmac.all & XOR_INTR_ENABLE_MASK;
    status |= BIT(statusIdx);

    ///< Maybe  more than one bit had been set,'=' operation make sure W1C corresponding interrupt bit,otherwise maybe cause to misclear other bit status.
    rXor64.intrControlAndStatusInsideDmac.all = status;

    return;
}

//-----------------------------------------------------------------------------
/**
    @brief XOR clear PAUSE status when run in not ERROR_CONTINUE mode.

    @param[in]  queueId     cmd queue ID for XOR

    @return     void
**/
//-----------------------------------------------------------------------------
void HalXor_ClrCmdQueuePauseStatus(XorQueueId_t queueId)
{
    volatile XorCmdQueueCtrl_t* cmdCtrl = NULL;

    if(queueId < cNumOfXorQueue)
    {
        cmdCtrl = GetCmdQueueRegisterBase(queueId);
        if(cmdCtrl->cmdQueueCtrl.b.PAUSE == 1)
        {
            cmdCtrl->cmdQueueCtrl.b.PAUSE_CLR = 1;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief XOR get xor queue is or not working ERROR CONITNUE mode.

    @param[in]  queueId     cmd queue ID for XOR

    @return     bool
                            FALSE:cmd queue not work in error continue mode;
                            TRUE:cmd queue work in error continue mode;
**/
//-----------------------------------------------------------------------------
bool HalXor_IsCmdQueueErrorContMode(XorQueueId_t queueId)
{
    volatile XorCmdQueueCtrl_t* cmdCtrl = NULL;
    bool ret = FALSE;

    if(queueId < cNumOfXorQueue)
    {
        cmdCtrl = GetCmdQueueRegisterBase(queueId);
        ret = cmdCtrl->cmdQueueCtrl.b.CMD_FIFO_ERR_CONT;
    }

    return ret;
}
#if (XOR_CQ_ENABLE_CPU == TRUE)
//-----------------------------------------------------------------------------
/**
    Dump XOR command queue status

    @return void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalXor_DumpXor(uint32_t param)
{
    XorCQJobInfo_t* pXorJob = NULL;
    XorQueueWriteStatus_t* pStatus;
    volatile XorCmdQueueCtrl_t* rpCmdQueueCtrl;
    volatile uint32_t* pPendCnt = (pXorQueueMgr->pHwPendCnt);
    uint16_t currCmdId, currJobCnt;

    rpCmdQueueCtrl  = GetCmdQueueRegisterBase(pXorQueueMgr->qId);
    currJobCnt      = (param == XOR_DUMP_ALL)? pXorQueueMgr->qDepth : xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT];
    currCmdId       = (param == XOR_DUMP_ALL)? 0 : (currJobCnt? xorTrkInfo.head[XOR_CQ_POOL_WAIT]->jobParam.cmdID : 0);

    if (param == XOR_DUMP_PARTIAL)
    {
        Debug_Log(cLogXor, cLogInfo, ("[XOR ] Current RP|%d WP|%d ForceUpd|%1x\n", rpCmdQueueCtrl->cmdQueueRdPtr.b.XOR_CMDQ_RP, rpCmdQueueCtrl->cmdQueueCnt.b.XOR_CMDQ_WP,
                                                                             xorTrkInfo.forceUpdCQ));
    }

    if (param != XOR_DUMP_ALL && currJobCnt)
    {
        if (param == XOR_DUMP_PARTIAL)
        {
            Debug_Log(cLogXor, cLogInfo, ("[XOR ] Current CmdId|%2d RP|%d WP|%d Inflight job count:%d <-> pendCnt|%d\n", currCmdId ,
                    rpCmdQueueCtrl->cmdQueueRdPtr.b.XOR_CMDQ_RP, rpCmdQueueCtrl->cmdQueueCnt.b.XOR_CMDQ_WP, currJobCnt, *pPendCnt & WORD_MASK));
        }
        pXorJob = xorTrkInfo.head[XOR_CQ_POOL_WAIT];
    }
    else
    {
        pXorJob =&xorJobInfo[0];
    }

    Debug_Log(cLogXor, cLogInfo, ("[XOR ] FreeCnt|%d WaitCnt|%d\n", xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE], xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT]));

    while(currJobCnt--)
    {
        if (param != XOR_DUMP_ALL)
        {
            currCmdId = pXorJob->jobParam.cmdID;
        }

        if ((pXorQueueMgr->cmdType == cXorMixedCmd) || (pXorQueueMgr->cmdType == cXorSearchCmd) || (pXorQueueMgr->cmdType == cXorBitCountCmd))
        {
            pStatus = (XorQueueWriteStatus_t *)(HalXor_GetStatusBaseAddr(pXorQueueMgr) + currCmdId * sizeof(XorQSearchWriteResult_t));
        }
        else
        {
            pStatus = (XorQueueWriteStatus_t *)(HalXor_GetStatusBaseAddr(pXorQueueMgr) + currCmdId * sizeof(XorQueueWriteStatus_t));
        }

        if (((pStatus->xorQCmdStatus.all & XOR_STATUS_ERROR) != 0) || (param == XOR_DUMP_ALL)|| (param == XOR_DUMP_PARTIAL))
        {
            Debug_Log(cLogXor, cLogInfo, ("\n[XOR ] CmdId|%2d OP|%d src1|%x%x src2|%x%x dest|%x%x Stat|%d Job|%X\n",
                    pXorJob->jobParam.cmdID,
                    pXorJob->jobParam.cmdType,
                    pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL, pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                    pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                    pStatus->xorQCmdStatus.all,
                    (uint32_t)pXorJob->jobParam.plocalMsg));
            Debug_Log(cLogXor, cLogInfo, ("       Operate size|%x pattern|%x  Error Job|%x Status|%x\n", pXorJob->jobParam.byteCount, pXorJob->jobParam.pattern, pXorJob->jobParam.error, pStatus->xorQCmdStatus.all));
        }

        if (param != XOR_DUMP_ALL)
        {
            pXorJob = pXorJob->next;
        }
        else
        {
            currCmdId++;
            currCmdId %= pXorQueueMgr->qDepth;
            pXorJob = &xorJobInfo[currCmdId];
        }
    }

    currJobCnt = xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE];
    pXorJob    = xorTrkInfo.head[XOR_CQ_POOL_FREE];
    Debug_Log(cLogXor, cLogInfo, ("[XOR ] Free|"));
    while (currJobCnt--)
    {
        Debug_Log(cLogXor, cLogInfo, ("%d \n", pXorJob->jobParam.cmdID));
        pXorJob = pXorJob->next;
    }

    currJobCnt = xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT];
    pXorJob    = xorTrkInfo.head[XOR_CQ_POOL_WAIT];
    Debug_Log(cLogXor, cLogInfo, ("[XOR ] Wait|"));
    while (currJobCnt--)
    {
        Debug_Log(cLogXor, cLogInfo, ("%d \n", pXorJob->jobParam.cmdID));
        pXorJob = pXorJob->next;
    }
}
#endif
