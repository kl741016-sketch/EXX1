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
/***********************************************************************************
*
* @file HalXorQueue.h
*
* The XOR module APIs header file.
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "HalXor.h"
#include "HwConfig.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

#if (XOR_SUPPORT_CQ == TRUE)
    #define XOR_DBGMODE             FALSE
    #define XOR_TABMODE             FALSE
    #define XOR_STOPPOINT           FALSE
    #define XOR_CQ_FREE_FASTPEEK()  (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE])
    #define XOR_CQ_ACT              ((xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT]) || (xorTrkInfo.forceUpdCQ == TRUE))
    #define XOR_TIMEOUT             5000000   ///< Timeout (0.5 * 10)s DMAC max size 1024MB (copy: 240ms , cmp: 270ms) and thermal max div 10
#else
    #define XOR_CQ_ENABLE_CPU       FALSE
    #define XOR_DBGMODE             FALSE
    #define XOR_TABMODE             FALSE  // if DMAC non-cmdQueue bug -> True
#endif

    #define XOR_DUMP_ALL            0xA
    #define XOR_DUMP_PARTIAL        0x1

#if (XOR_SUPPORT_CQ == TRUE)
typedef enum XorCQPool_t
{
    XOR_CQ_POOL_FREE = 0,
    XOR_CQ_POOL_WAIT,
    //XOR_CQ_POOL_DONE,
    XOR_CQ_POOL_COUNT
}XorCQPool_t;
#endif

typedef enum XorAesEncrypt_t
{
    XOR_AES_DISABLE = 0,
    XOR_AES_ENCRYPT,
    XOR_AES_DECRYPT
}XorAesEncrypt_t;
/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define INVALID_XOR_COUNT_NUM                (0xFFFFFFFF)   ///< Invalid bit count number

#if (_GENERATION_ == GENERATION_VAIL_B0)
#define XOR_CMD_SIZE                         (0xA0)         ///< The size of command entry, in byte unit
#else
#define XOR_CMD_SIZE                         (0x80)         ///< The size of command entry, in byte unit
#endif
#define XOR_STATUS_FORMAT_SIZE               (0x40)         ///< The size of status foramt, in byte unit
#define XOR_RESULT_FORMAT_SIZE               (0x60)         ///< The size of result foramt, in byte unit
#define XOR_GET_TOTAL_QUEUE_SIZE(depth)      ((depth) * XOR_CMD_SIZE + sizeof(XorQueueMgr_t))  ///< Real queue size is byte unit

/// If queue type is 'cXorSearchCmd'/'cXorBitCountCmd'/'cXorMixedCmd', then status buffer and result buffer
/// calculate by 'XOR_GET_QUEUE_RESULT_SIZE'
#define XOR_GET_QUEUE_STATUS_SIZE(depth)    ((depth) * XOR_STATUS_FORMAT_SIZE)
#define XOR_GET_QUEUE_RESULT_SIZE(depth)    ((depth) * XOR_RESULT_FORMAT_SIZE)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief XOR hardware queue index definition
typedef enum
{
    cXorQueueId0 = 0,     ///< XOR hardware queue 0
    cXorQueueId1,
    cXorQueueId2,
    cXorQueueId3,
    cXorQueueId4,
    cNumOfXorQueue
} XorQueueId_t;

/// @brief XOR command type definition.
/// For example, if the upper layer selects a search command for a command queue,
/// the specified queue can only hold search commands.
typedef enum
{
    cXorMixedCmd             = 0,        ///< A queue support all types command, not init the queue to a fixed template
    cXorSearchCmd,                       ///< Init a queue as a search command type
    cXorCopyCmd,
    cXorCompareCmd,
    cXorGeneralCmd,                      ///< Include XOR/OR/AND
    cXorBitCountCmd,                     ///< 5
    cXorPatternFillCmd,
    cXorMemSelfChkCmd,
    cXorCmdLast,
} XorCmdType_t;

/// @brief XOR interrupt mask definition
typedef enum
{
    cXorQ0DoneErrMsk   = BIT(17),     ///< Xor done error interrupt mask bit for queue0
    cXorQ0DoneMsk      = BIT(18),     ///< Xor command queue done interrupt mask bit for queue0
    cXorQ0StopModeMsk  = BIT(19),     ///< Stop pointer paused interrupt mask bit for queue0
    cXorQ1DoneErrMsk   = BIT(20),     ///< Xor done error interrupt mask bit for queue1
    cXorQ1DoneMsk      = BIT(21),     ///< Xor command queue done interrupt mask bit for queue1
    cXorQ1StopModeMsk  = BIT(22),     ///< Stop pointer paused interrupt mask bit for queue1
    cXorQ2DoneErrMsk   = BIT(23),     ///< Xor done error interrupt mask bit for queue2
    cXorQ2DoneMsk      = BIT(24),     ///< Xor command queue done interrupt mask bit for queue2
    cXorQ2StopModeMsk  = BIT(25),     ///< Stop pointer paused interrupt mask bit for queue2
    cXorQ3DoneErrMsk   = BIT(26),     ///< Xor done error interrupt mask bit for queue3
    cXorQ3DoneMsk      = BIT(27),     ///< Xor command queue done interrupt mask bit for queue3
    cXorQ3StopModeMsk  = BIT(28),     ///< Stop pointer paused interrupt mask bit for queue3
    cXorQ4DoneErrMsk   = BIT(29),     ///< Xor done error interrupt mask bit for queue4
    cXorQ4DoneMsk      = BIT(30),     ///< Xor command queue done interrupt mask bit for queue4
    cXorQ4StopModeMsk  = BIT(31)      ///< Stop pointer paused interrupt mask bit for queue4
} XorQueueIntMsk_t;

/// @brief Firmware local queue information type
typedef struct
{
    XorQueueId_t qId            : 8;    ///< [7:0] HW Queue ID
    XorCmdType_t cmdType        : 8;    ///< [15:8] XOR command type
    uint32_t depth              :16;    ///< [31:16] Queue depth in command entry unit
    uint32_t offset;                    ///< The offset of status base address/result base address of current queue, design in document
    uint8_t* pCmdBitmap;                ///< Fw allocate buffer for HAL, HAL use this buffer to manage queue status buffer
                                        ///< buffer size = qInfo.depth / 8 + 1, unit is byte
} XorQueueInfo_t;

/// @brief XOR supported command
typedef union
{
    XorBitCountCommand_t bitCount;                 ///< Bit count command parameters
    XorCompareCommand_t compare;                   ///< Compare command parameters
    XorCopyCommand_t copy;                         ///< Copy command parameters
    XorPatternFillCommand_t patternFill;           ///< Pattern fill command parameters
    XorPatternSearchCommand_t patternSearch;       ///< Pattern search command parameters
    XorGeneralCommand_t generalCmd;                ///< General command(XOR/OR/AND) parameters
    XorMemSelfCheckCommand_t memSelfCheck;         ///< Memory self-check command parameters
} XorCommand_t;

/// @brief FW XOR Queue Manager for 4B aliganed requirements
//------------------------------------------------------------------------------
//|    Queue Manager (XorQueueMgr_t) |       Real Queue Buffer                 |
//------------------------------------------------------------------------------
//                      ^Queue base address(4B aligned)
typedef struct
{
    XorQueueId_t qId            : 8;   ///< [7:0] HW Queue ID
    XorCmdType_t cmdType        : 8;   ///< [15:8] XOR command type
    uint32_t lastCmdId          :16;   ///< [31:16] Reserved

    uint32_t qDepth             :16;   ///< [15:0] Queue command depth
    uint32_t fwWrPtr            :16;   ///< [31:16] The write pointer of the command queue located at the queue header in command entry unit

    uint32_t statusBaseAddr;           ///< The base address of status buffer for all queues
    uint32_t resultBaseAddr;           ///< The base address of result buffer for all queue
    uint32_t offset;                   ///< The offset of status base address/result base address of current queue, design in document
    uint8_t* pStatusBitVal;            ///< Each bit after this address corresponds to a command
                                       ///< For example, When bit[0] is 1, it means that the result of command 0 has not been read
    volatile uint32_t* pHwPendCnt;
} XorQueueMgr_t;
COMPILE_ASSERT(sizeof(XorQueueMgr_t) == (4 * 7), "XorQueueMgr_t size shall be 4*7");

#if (XOR_CQ_ENABLE_CPU == TRUE)
typedef void (*XorCallBackFunc_t)(void*);

typedef struct XorCQJobParam_t
{
    XorCallBackFunc_t   callBackFunction;
    Error_t             error;
    uint32_t            src1AddrL;
    uint32_t            src1AddrH;
    uint32_t            src2AddrL;
    uint32_t            src2AddrH;
    uint32_t            destAddrL;
    uint32_t            destAddrH;
    uint32_t            byteCount;
    uint32_t            pattern;
    uint32_t            cmdID   :16;
    uint32_t            cmdType :16;
    uint32_t            callBackArg[2];
    void*               plocalMsg;
} XorCQJobParam_t;
COMPILE_ASSERT(sizeof(XorCQJobParam_t) == (4 * 14), "XorQueueMgr_t size shall be 4*13");

typedef struct XorCQJobInfo_t
{
    //-----------------Input attribute----------------------
    XorCQJobParam_t        jobParam;
    //-----------------Pool attribute----------------------
    struct XorCQJobInfo_t  *next;
} XorCQJobInfo_t;
COMPILE_ASSERT(sizeof(XorCQJobInfo_t) == (4 * 14 + 4), "XorQueueMgr_t size shall be 56");

typedef struct XorCQTrkInfo_t
{
    XorCQJobInfo_t*     head[XOR_CQ_POOL_COUNT];
    XorCQJobInfo_t*     tail[XOR_CQ_POOL_COUNT];
    volatile uint32_t   jobCnt[XOR_CQ_POOL_COUNT];
    uint32_t            forceUpdCQ      :1;
    uint32_t            rsvd            :31;
} XorCQTrkInfo_t;
COMPILE_ASSERT(sizeof(XorCQTrkInfo_t) == (4 * 3 * XOR_CQ_POOL_COUNT + 4), "XorQueueMgr_t size shall be 4*3*3+4");
#endif

/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/
#if (XOR_CQ_ENABLE_CPU == TRUE)
extern XorCQTrkInfo_t   xorTrkInfo;
extern XorCQJobInfo_t*  xorJobInfo;
#endif

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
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
void HalXor_EnableStopModeIntr(XorQueueId_t queueId, bool enable);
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
Error_t HalXor_InitQueueMode(bool enable, void const * statusBuffer, void const* resultBuffer);

//-----------------------------------------------------------------------------
/**
    @brief Initialize for a specified xor hardware command queue, such as queue base address, write and read pointer
           and so on.
           Note1: The initialized core has access to the queue, while the other cores do not, due to 'pQueueMgr' is not shareable for other
                 cores, unless it is shared.
           Note2: If queue type is 'cXorSearchCmd'/'cXorBitCountCmd'/'cXorMixedCmd', then the queue must be initialized to the previous queue ID.
                 Other types of queues are initialized to the subsequent queue ID.
                 Before call this API, FW should calls "HalXor_InitQueueMode"

    @param[in]  qInfo          Queue information including queue id, depth, supported command type
    @param[in]  pQueueMgr      FW queue manager which includes queue header and queue buffer
                               Example: If FW needs to allocate space for queue1, then
                               queue1_size = XOR_GET_TOTAL_QUEUE_SIZE(queue1.depth)
                               Note: the pointer needs to aligned with 4 bytes
    @param[in]  mgrBuffer      Fw allocate buffer for HAL, HAL use this buffer to manage queue status buffer
                               buffer size = qInfo.depth / 8 + 1, unit is byte

    @return     Error_t        cEcInvalidParameter: the parameter of 'pQueueMgr' is invalid
                               cEcNoError: Initialize success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_InitCmdQueue(XorQueueInfo_t* pQueueInfo, XorQueueMgr_t* pQueueMgr);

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
Error_t HalXor_EnableStopMode(bool enable, XorQueueMgr_t const* pQueueMgr, uint16_t stopCmdId);

//-----------------------------------------------------------------------------
/**
    @brief After enter into stop pointer mode, firmware calls this function to resum XOR command queue.
           Note: It is best to disable stop mode before resuming queue so that the same command index does not cause stop mode interrupt the next time

    @param[in]  pQueueMgr     FW queue manager which has queue header and queue buffer

    @return     Error_t       cEcInvalidParameter: 'pQueueMgr' is NULL(UT check)
                              cEcNoError: resum a queue success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_ResumQueue(XorQueueMgr_t const* pQueueMgr);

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
void HalXor_EnableQueueIrq(uint32_t mskVal, bool enable);

#if (XOR_CQ_ENABLE_CPU == TRUE)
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
Error_t  HalXor_ProcReq(XorCmdType_t cmdType, uint64_t src1, uint64_t src2, uint64_t dest, uint32_t byteCount, uint32_t blockCnt,
                        uint32_t pattern, uint8_t bitValue, uint8_t operate, uint32_t mask, uint8_t mode, void* localMsg, XorCallBackFunc_t callBackFunc);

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
                                cEcNoError:  test passed
                                cEcError  :  test failed
**/
//-----------------------------------------------------------------------------
Error_t HalXor_ProcSearchCmd(XorQueueMgr_t* pQueueMgr, uint64_t addr, uint32_t pattern, uint32_t size, uint32_t mask, XorSearchWidth_t width, XorSearchMode_t mode, uint8_t limit, XorCallBackFunc_t callBackFunc);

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
Error_t HalXor_ProcCopyCmd(XorQueueMgr_t* pQueueMgr, uint64_t srcAddr, uint64_t destAddr, uint32_t size, uint32_t blockCount, bool crcEnable, bool hlbaEnable, bool mpeccEnable, uint32_t hlba, XorAddressMode_t addrMode, uint64_t ssdBase, void* localMsg, XorCallBackFunc_t callBackFunc, XorAesEncrypt_t aesEncrypt, uint32_t nsid);
//-----------------------------------------------------------------------------
/**
    @brief Test zero bit count command in queue mode.

    @param[in]  pQueueMgr     FW queue manager which has queue header and queue buffer
    @param[in]  address       Address space support 128G(bit[36:0])(must be 4-byte aligned)
    @param[in]  byteCount     Byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  bitValue      Bit value (must be 0 or 1)
    @param[in]  callBackFunc  xor operation completion call back function

    @return     Error_t       returns a error code
                              cEcNoError:  test passed
                              cEcError  :  test failed
**/
//-----------------------------------------------------------------------------
Error_t HalXor_ProcBitCountCmd(XorQueueMgr_t* pQueueMgr, uint64_t address, uint32_t byteCount, uint8_t bitValue, XorCallBackFunc_t callBackFunc);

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
Error_t HalXor_ProcCompareCmd(XorQueueMgr_t* pQueueMgr, uint64_t src1, uint64_t src2, uint32_t byteCount, uint32_t blockCount, XorAddressMode_t addrMode, uint64_t ssdBase, XorCallBackFunc_t callBackFunc);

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
Error_t HalXor_ProcPatternFillCmd(XorQueueMgr_t* pQueueMgr, uint64_t address, uint32_t pattern, uint32_t byteCount, uint32_t blockCount, bool crcEnable, bool hlbaEnable, bool mpeccEnable, uint32_t hlba, XorAddressMode_t addrMode, uint64_t ssdBase, XorCallBackFunc_t callBackFunc);

//-----------------------------------------------------------------------------
/**
    @brief Test general command in queue mode.

    @param[in]  src1          Source address1
    @param[in]  src2          Source address2
    @param[in]  dest          destination address
    @param[in]  operate       0: start a XOR between two buffers, 1: start a OR between two buffers, 2: start a AND between two buffers
    @param[in]  byteCount     byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  crcEnable     enable CRC in destination buffer
    @param[in]  mpeccEnable   enable mpecc in destination buffer
    @param[in]  callBackFunc  xor operation completion call back function

    @return     Error_t       returns a error code
                              cEcNoError:  test passed
                              cEcError  :  test failed
**/
//-----------------------------------------------------------------------------
Error_t HalXor_ProcGeneralCmd(XorQueueMgr_t* pQueueMgr, uint64_t src1, uint64_t src2, uint64_t dest, uint8_t operate, uint32_t byteCount, bool crcEnable, bool mpeccEnable, XorCallBackFunc_t callBackFunc);

//-----------------------------------------------------------------------------
/**
    @brief Test memory self-check command in queue mode.

    @param[in]  pQueueMgr     FW queue manager which has queue header and queue buffer
    @param[in]  src           source address
    @param[in]  pattern       32-bit pattern used for compare with source data
    @param[in]  byteCount     byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  callBackFunc  xor operation completion call back function

    @return     Error_t       returns a error code
                              cEcNoError:  test passed
                              cEcError  :  test failed
**/
//-----------------------------------------------------------------------------
Error_t HalXor_ProcMemSelfChkCmd(XorQueueMgr_t* pQueueMgr, uint64_t src, uint32_t pattern, uint32_t byteCount, XorCallBackFunc_t callBackFunc);
#endif

//-----------------------------------------------------------------------------
/**
    Xor push command queue exception handler
**/
//-----------------------------------------------------------------------------
Error_t HalXor_PushExceptionCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId);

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
Error_t HalXor_PushSearchCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId);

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
Error_t HalXor_PushGeneralCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId);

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
Error_t HalXor_PushCopyCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId);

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
Error_t HalXor_PushCompareCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId);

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
Error_t HalXor_PushBitCountCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId);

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
Error_t HalXor_PushPatternFillCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId);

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
Error_t HalXor_PushMemSelfCheckCmd(XorQueueMgr_t* pQueueMgr, XorCommand_t const* command, uint16_t* cmdId);

//-----------------------------------------------------------------------------
/**
    @brief  Get executed status after starting a xor command.

    @param[in]  pQueueMgr    FW queue manager which has queue header and queue buffer
    @param[in]  cmdId        the index of xor command in current command queue

    @return     HalXorError_t  cEcNoError: xor command execute success or compare result is same
                               cEcInProgress: xor command execute not completed yet
                               cEcMisCompare: the result of xor compare command is not same or sdram test fail
                               cEcInvalidParameter: 'pQueueMgr' is NULL(UT check) or 'cmdId' is out of queue's depth
                               cEcError: xor command execute fail
**/
//-----------------------------------------------------------------------------
Error_t HalXor_GetCmdStatus(XorQueueMgr_t const* pQueueMgr, uint16_t cmdId);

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
uint32_t HalXor_GetBitCountCmdResult(XorQueueMgr_t const* pQueueMgr, uint16_t cmdId);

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
Error_t HalXor_GetSearchCmdResult(const XorQueueMgr_t* pQueueMgr, uint16_t cmdId, XorSearchResult_t* searchResult);

//-----------------------------------------------------------------------------
/**
    @brief  Gets queue's status buffer base address, which initialize by one core, other cores
            need to call this API to initialize queue header.

    @param[in]  pQueueMgr           FW queue manager which has queue header and queue buffer

    @return     uint32_t  return status buffer base address
**/
//-----------------------------------------------------------------------------
uint32_t HalXor_GetStatusBaseAddr(const XorQueueMgr_t* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief  Gets queue's result buffer base address, which initialize by one core, other cores
            need to call this API to initialize queue header.

    @param[in]  pQueueMgr           FW queue manager which has queue header and queue buffer

    @return     uint32_t  return result buffer base address
**/
//-----------------------------------------------------------------------------
uint32_t HalXor_GetResultBaseAddr(const XorQueueMgr_t* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief  Get the queue current pended entry count.

    @param[in]  pQueueMgr              FW queue manager which has queue header and queue buffer

    @return     pendedEntryCount    0xFFFFFFFF:input pointer is null
                                    others:The available entry count.
**/
//-----------------------------------------------------------------------------
uint32_t HalXor_GetPendingQueueEntry(const XorQueueMgr_t* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief  Get the queue current available buffer size.

    @param[in]  pQueueMgr              FW queue manager which has queue header and queue buffer

    @return     availbleEntryCount     The available entry count
**/
//-----------------------------------------------------------------------------
uint32_t HalXor_GetAvailableQueueEntry(const XorQueueMgr_t* pQueueMgr);


//-----------------------------------------------------------------------------
/**
    @brief  Get the status bit array pointer.

    @param[in]  pQueueMgr               FW queue manager which has queue header and queue buffer

    @return     uint8_t*                Pointer to the status bit array.
**/
//-----------------------------------------------------------------------------
uint8_t* HalXor_GetStatusBitArray(const XorQueueMgr_t* pQueueMgr);

#if (XOR_CQ_ENABLE_CPU == TRUE)
//-----------------------------------------------------------------------------
/**
    Xor Cmd Queue simple Error handle

    @return void
**/
//-----------------------------------------------------------------------------
void HalXor_ErrorHandle(XorCmdType_t cmdType, uint64_t src1, uint64_t src2, uint64_t dest, uint32_t byteCount, uint32_t blockCnt,
                         uint32_t pattern, uint8_t bitValue, uint8_t operate, uint32_t mask, XorSearchMode_t mode, void* localMsg, XorCallBackFunc_t callBackFunc);

//-----------------------------------------------------------------------------
/**
    Xor Cmd Queue Update Job Status

    @return void
**/
//-----------------------------------------------------------------------------
void HalXor_UpdateJobStatus(XorQueueMgr_t* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    Xor push specific command to command queue

    @param[in]  cmdType       Specific operation
    @param[in]  srcAddr1      Source address 1
    @param[in]  srcAddr2      Source address 2
    @param[in]  destAddr      Destination address
    @param[in]  byteCount     byte count (must be multiple of 4), 64 bytes minimum
    @param[in]  pattern       32-bit pattern used for compare with source data
    @param[in]  cmdId         xor queue command index
    @param[in]  callBackFunc  xor operation completion call back function
**/
//-----------------------------------------------------------------------------
void XorPool_PushJob(XorCmdType_t cmdType, uint64_t srcAddr1, uint64_t srcAddr2, uint64_t destAddr, uint32_t byteCount, uint32_t pattern, uint16_t cmdId, void* localMsg, XorCallBackFunc_t callBackFunc);

//-----------------------------------------------------------------------------
/**
    push xor msg into tail

    @param[in]  msg pool
    @param[in]  pointer of msg
**/
//-----------------------------------------------------------------------------
void XorPool_PushTail(XorCQPool_t pool, XorCQJobInfo_t* pXorJob);

//-----------------------------------------------------------------------------
/**
    pop xor msg from head

    @param[in]  msg pool

    @return pointer of msg
**/
//-----------------------------------------------------------------------------
XorCQJobInfo_t* XorPool_PopHead(XorCQPool_t pool);

//-----------------------------------------------------------------------------
/**
    Dump XOR command queue status

    @return void
**/
//-----------------------------------------------------------------------------
void HalXor_DumpXor(uint32_t param);
#endif

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
