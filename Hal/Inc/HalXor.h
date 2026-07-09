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
* @file HalXor.h
*
* The Xor module APIs header file.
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
#include "ErrorCodes.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define XOR_BCRC_SIZE      4       ///< BCRC size in bytes
#define XOR_MPECC_SIZE     12      ///< MPECC size in bytes

#define XOR_ROUND_UP(x, y)           ((0 == ((x) % (y))) ? (x) : ((x) + (y) - ((x) % (y))))   ///< Compute a new search size to burst length aligned
#define XOR_CONVERT_ADDR(addr)       ((addr) >> 2)
#define XOR_REVERSE_ADDR(addr)       (~((addr) >> 2))    ///< Inversion of search address

#define XOR_STATUS_ERROR            0x0F7FFF7E     ///< XOR return error status
#define XOR_INVALID_ADDR            0xFF           ///< The invalid match address

#define XOR_SEARCH_MAX_NUM           16   ///< The max number of match address in search commond

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief XOR address mode
typedef enum
{
    cXorSsdAddressMode    = 0,         ///< Linked List logic provides channel address
    cXorLinearAddressMode = 1          ///< Linear address
} XorAddressMode_t;

/// @brief  XOR search width
typedef enum
{
    cXorSearchWidth8Bit    = 0,        ///< Search width 8-bit
    cXorSearchWidth32Bit   = 1         ///< Search width 32-bit
} XorSearchWidth_t;

/// @brief  XOR search mode
typedef enum
{
    cXorSearchModeMatch    = 0,        ///< Input matches with search pattern
    cXorSearchModeMismatch = 1         ///< Input mismatches with search pattern
} XorSearchMode_t;

/// @brief  Data format, including BCRC, not include HLBA and MPECC
typedef enum
{
    cBcrcSeedFromLba         = 1,        ///< Data with BCRC, BCRC seed from LBA
    cBcrcSeedFromInvertedLba = 2,        ///< Data with BCRC, BCRC seed from inverted LBA
    cBcrcSeedAllOne          = 3         ///< Data with BCRC, BCRC seed is 0xFFFFFFFF
} XorBcrcSeed_t;

/// @brief  Data format for pattern fill and memory self-check, including BCRC, not include HLBA and MPECC
typedef enum
{
    cTstBcrcSeedFromLba         = 0,        ///< Data with BCRC, BCRC seed from LBA
    cTstBcrcSeedFromInvertedLba = 1,        ///< Data with BCRC, BCRC seed from inverted LBA
    cTstBcrcSeedAllOne          = 2,        ///< Data with BCRC, BCRC seed is 0xFFFFFFFF
    cTstBcrcSeedZero            = 3         ///< Data with BCRC, BCRC seed is 0x00000000
} XorTstModeBcrcSeed_t;

///@brief xor work mode
typedef enum
{
    cXorWorkModeNonCmdQueue      = (0x00),  ///< non command queue mode.
    cXorWorkModeCmdQueue,                   ///< command queue mode.
    cNumberOfXorWorkMode,                   ///< number of work queue mode
}XorWorkMode_t;

/// @brief XOR interrupt source type
typedef enum
{
    cXorIntrTypeCmdError= 0,                ///< XOR each command done with or without error
    cXorIntrTypeCmdDone,                    ///< XOR queue done means that queue is empty
    cXorIntrTypeCmdStop,                    ///< XOR queue stop
    cNumOfcXorIntrType,                     ///< number of XOR interrupt type.
} XorIntrType_t;

///@brief xor ecc error type,only used for B0.
typedef enum
{
    cXorEccErrorTypeSbe               = (0x00),        ///< ecc single bit error type.
    cXorEccErrorTypeDbe,                               ///< ecc double bit error type.
    cNumberofXorEccErrorType                           ///< number of ecc bit error type .
}XorEccErrorType_t;

///@brief xor channel type,only used for B0.
typedef enum
{
    cXorChannelTypeRd1               = (0x00),          ///< xor read channel 1.
    cXorChannelTypeRd2,                                 ///< xor read channel 2.
    cXorChannelTypeWr,                                  ///< xor write channel.
    cNumberofXorChannel,                                ///< number of xor channel.
}XorChannelType_t;

///@brief xor axi error interrupt type.
typedef enum
{
    cXorDmaRsvd0             = 0,           ///< reserved
    cXorDmaCmprFail,                        ///< DMAC Compare Fail
    cXorDmaSdramTestFail,                   ///< SDRAM Test Fail.
    cXorDmaSTSTagMisCmpr,                   ///< the storage Tag field of E2E has an Error(only for Vail B0)
    cXorDmaBuff1CRCError,                   ///< CRC errors weredetected in buffer 1
    cXorDmaBuff2CRCError,                   ///< CRC errors weredetected in buffer 2
    cXorDmaEccSbe,                          ///< the single bit error for all the 3channels (RD1, RD2 and WR)(only for Vail B0)
    cXorDmaRsvd1,                           ///< reserved
    cXorDmaRefTagMisCmpr,                   ///< indicates a failure in Logical BlockReference tag comparison between the two buffers
    cXorDmaAppTagMisCmp,                    ///< indicates a failure in Logical BlockApplication Tag comparison between the two buffers
    cXorDmaGrdMisCmpr,                      ///< Indicates a failure in Logical Block Guard comparison between thetwo buffers
    cXorDmaBuff1MPECCError,                 ///< Channel 1 has detected a MPECC error
    cXorDmaBuff1LBAError,                   ///< Indicates a LBA error was detected in Buffer 1
    cXorDmaBuff2MPECCError,                 ///< Indicates Read Channel 2 has detected a MPECC error
    cXorDmaBuff2LBAError,                   ///< Indicates Read Channel 2 has detected a LBA error
    cXorDmaE2EFail,                         ///< DMAC engine reports End-to-End data protection fail
    cXorDmaAxiWriteTimeout,                 ///< the AXI bridge has detected a Write time out error
    cXorDmaAxiWriteFifoError,               ///< the DAB has detected and error in its write FIFO.
    cXorDmaAxiWriteAbnormal,                ///< the DAB has received a Write abnormalResponse from AXI
    cXorDmaAesError,                        ///< AES Engine Error
    cXorDmaAxiReadTimeout,                  ///< AXI Bridge Read Timeout Error
    cXorDmaAxiReadAbnormal,                 ///< Indicates DAB has received an AXI Read abnormal Response
    cXorDmaAxiReadBurstLenError,            ///< Indicates DAB has detected an AXI Read burst length error.
    cXorDmaRsvd2,                           ///< reserved
    cXorDmaWriteChEccError,                 ///< write Channel Double Error has been detected
    cXorDmaReadCh1EccError,                 ///< read Channel1 Double Error has been detected
    cXorDmaReadCh2EccError,                 ///< read Channel2 Double Error has been detected
    cXorDmaSSDParityError,                  ///< the Linked List logic(s) detected a parity error onthe SSD.
    cNumberofXorDmaErrorType,               ///< number of error type for DMA/XOR;
}XorDmaErrorType_t;

/// @brief  the first DW of XOR sub-segment descriptor definition
///    Note: SSD link list has parity protection. The parity algorithm is odd parity,
///          that is the data with its parity will xor to 1 (has odd bits of 1).
typedef struct
{
    uint32_t nextSsdIndex        :16;  ///< [15: 0] Next Sub-Segment Descriptor Entry Index
    uint32_t subSegStartAddr     :6;   ///< [21: 16] Sub-Segment Start Extended Address[37:32]
    uint32_t PS                  :1;   ///< [22] Parity – Sub-Segment Start Address 0[31:0]
    uint32_t PE                  :1;   ///< [23] Parity – Sub-Segment End Address 0[31:0]
    uint32_t subSegEndAddr       :6;   ///< [29:24] Sub-Segment End Extended Address 1[37:32]
    uint32_t P1                  :1;   ///< [30] Parity – this DW[15:0]
    uint32_t P2                  :1;   ///< [31] Parity – this DW[29:16]
} XorSsdDW0_t;

/// @brief  XOR sub-segment descriptor definition
typedef struct
{
    XorSsdDW0_t dw0;                    ///< SSD start and end extended address, next SSD index
    uint32_t startAddress;              ///< Memory start address(not need to right-shift) - DW1
    uint32_t endAddress;                ///< Memory end address(not need to right-shift) - DW2
    uint32_t blockCount          :30;   ///< block count in this SSD
    uint32_t P3                  :1;    ///< Parity – the fourth DW[15:0]
    uint32_t P4                  :1;    ///< Parity - the fourth DW[29:16]
} XorSsd_t;
COMPILE_ASSERT((sizeof(XorSsd_t) == 16), "XorSsd_t shall be 16 bytes size");

/// @brief  Valid data range parameter in ssd linked list
typedef struct
{
    uint64_t ssdBase;          ///< SSD table base address, address space support 128G(bit[36:0])(must be 4-byte aligned)
    uint32_t startSsdIndex;    ///< Specify a SSD as the start of the data operation for XOR
} SsdCfgPara_t;

/// @brief  XOR data block format definition
typedef struct
{
    uint64_t  hlba;                        ///< Start HLBA, this value for check in read channel or as new added source in write channel
    uint32_t  hlbaSize       :4;           ///< HLBA size in bytes, 4/8 bytes
    uint32_t  bcrcEnable     :1;           ///< BCRC enabled
    uint32_t  mpeccEnable    :1;           ///< MPECC enabled
    uint32_t  sepMode        :1;           ///< Enable MPECC Separate Mode， not support in read channel and queue mode
    uint32_t  bcrcSeed       :2;           ///< When crc enable, this value come from 'XorBcrcSeed_t'
    uint32_t  fillPattern    :1;           ///< Enable Fill pattern operation. not support in read channel
    uint32_t  rsvd           :22;

    uint64_t  sepModeBaseAddr;             ///< The 4-byte base address to store separate MPECC data, HLBA and MPECC padding
} XorBlockFormat_t;

/// @brief Xor search command result definition
typedef struct
{
    uint32_t patternSearchMatchCount;                   ///< Match count of pattern search command
    uint64_t patternMatchAddress[XOR_SEARCH_MAX_NUM];   ///< The array of match address
} XorSearchResult_t;

/// @brief XOR bit count command definition
typedef struct
{
    uint64_t address;                   ///< Address space support 128G(bit[36:0])(must be 4-byte aligned)
    uint32_t byteCount;                 ///< Byte count (must be multiple of 4), 64 bytes minimum
    uint32_t bitValue     :1;           ///< Bit value (must be 0 or 1)
    uint32_t rsvd         :31;          ///< Reserved
} XorBitCountCommand_t;

/// @brief XOR compare command definition
typedef struct
{
    union
    {
        struct
        {
            SsdCfgPara_t src1;                  ///< Source 1 SSD table
            SsdCfgPara_t src2;                  ///< Source 2 SSD table
            uint32_t parityChk          :1;     ///< Linked List parity check
            uint32_t rsvd1              :31;    ///< reserved
        } ssd;

        struct
        {
            uint64_t src1;                     ///< Source 1, address space support 128G(bit[36:0])(must be 4-byte aligned)
            uint64_t src2;                     ///< Source 2, address space support 128G(bit[36:0])(must be 4-byte aligned)
        } linear;
    } address;
    uint32_t addrMode           :1;     ///< 1: address mode is linear mode, 0: address mode is ssd mode
    uint32_t isRd1Descramble    :1;     ///< The data of read channel 1 descramble, not support in queue mode
    uint32_t isRd2Descramble    :1;     ///< The data of read channel 2 descramble, not support in queue mode
    uint32_t isDecrypt          :1;     ///< 1: source 1 data need to decrypt, 0: source 1 data need not to decrypt
    uint32_t srcNsId            :10;    ///< The namespace index of source 1 data, used in decryption
    uint32_t rsvd               :18;    ///< Reserved
    uint32_t byteCount;                 ///< Number of bytes to copy (must be multiple of 4), 64 bytes minimum
    uint32_t scrambleSeed;              ///< The seed for scramble engine when need to descrambler, not support in queue mode
    XorBlockFormat_t rd1BlkFormat;      ///< Read channel block format
    XorBlockFormat_t rd2BlkFormat;      ///< Read channel block format
    uint32_t blockCount;                ///< Number of block to compare (must be multiple of 4)
} XorCompareCommand_t;

/// @brief XOR general command definition
typedef struct
{
    union
    {
        struct
        {
            SsdCfgPara_t src1;                  ///< Source 1 SSD table
            SsdCfgPara_t src2;                  ///< Source 2 SSD table
            SsdCfgPara_t dest;                  ///< Destinate SSD table
            uint32_t parityChk          :1;     ///< Linked List parity check
            uint32_t rsvd1              :31;    ///< reserved
        } ssd;

        struct
        {
            uint64_t src1;                      ///< Source address1, address space support 128G(bit[36:0])(must be 4-byte aligned)
            uint64_t src2;                      ///< Source address2, address space support 128G(bit[36:0])(must be 4-byte aligned)
            uint64_t dest;                      ///< Source address3, address space support 128G(bit[36:0])(must be 4-byte aligned)
        } linear;
    } address;
    uint32_t addrMode           :1;     ///< 1: address mode is linear mode, 0: address mode is ssd mode
    uint32_t operate            :2;     ///< 0: start a XOR between two buffers, 1: start a OR between two buffers, 2: start a AND between two buffers
    uint32_t isRd1Descramble    :1;     ///< The data of read channel 1 descramble, not support in queue mode
    uint32_t isRd2Descramble    :1;     ///< The data of read channel 2 descramble, not support in queue mode
    uint32_t isWrScramble       :1;     ///< The data of write channel descramble, not support in queue mode
    uint32_t isDecrypt          :1;     ///< 1: source 1 data need to decrypt, 0: source 1 data need not to decrypt
    uint32_t srcNsId            :10;    ///< The namespace index of source 1 data, used in decryption
    uint32_t isEncrypt          :1;     ///< 1: destinate data need to encrypt, 0: destinate data need not to encrypt
    uint32_t destNsId           :10;    ///< The namespace index of destinate data, used in encryption
    uint32_t rsvd               :4;     ///< Reserved
    uint32_t byteCount;                 ///< Number of bytes to copy (must be multiple of 4), 64 bytes minimum
    uint32_t scrambleSeed;              ///< The seed for scramble engine when need to descrambler, not support in queue mode
    XorBlockFormat_t rd1BlkFormat;      ///< Read channel 1 block format
    XorBlockFormat_t rd2BlkFormat;      ///< Read channel 2 block format
    XorBlockFormat_t wrBlkFormat;       ///< write channel block format
    uint32_t blockCount;                ///< Number of block to compare (must be multiple of 4)
} XorGeneralCommand_t;

/// @brief XOR pattern search command definition
typedef struct
{
    uint64_t address;                   ///< Memory address to search, address space support 128G(bit[36:0])(must be 4-byte aligned)
    uint32_t pattern;                   ///< Pattern to search
    uint32_t mask;                      ///< Mask bits
    uint32_t byteCount;                 ///< Number of bytes to search (must be multiple of 4), 64 bytes minimum
    uint8_t maxLimit;                   ///< Search max number when by reversed search
    uint8_t isReverseSearch;            ///< By reverse search or not
    XorSearchWidth_t searchWidth   :8;  ///< Search width
    XorSearchMode_t searchMode     :8;  ///< Search mode
} XorPatternSearchCommand_t;

/// @brief XOR copy command definition
typedef struct
{
    union
    {
        struct
        {
            SsdCfgPara_t dest;                  ///< Destination SSD table
            SsdCfgPara_t src;                   ///< Source SSD table
            uint32_t parityChk          :1;     ///< Linked List parity check
            uint32_t rsvd1              :31;    ///< reserved
        } ssd;

        struct
        {
            uint64_t dest;                     ///< Destination address, address space support 128G(bit[36:0])(must be 4-byte aligned)
            uint64_t src;                      ///< Source address, address space support 128G(bit[36:0])(must be 4-byte aligned)
        } linear;
    } address;
    uint32_t addrMode           :1;     ///< 1: address mode is linear mode, 0: address mode is ssd mode
    uint32_t isRd1Descramble    :1;     ///< The data of read channel 1 descramble, not support in queue mode
    uint32_t isWrScramble       :1;     ///< The data of write channel descramble, not support in queue mode
    uint32_t isDecrypt          :1;     ///< 1: source data need to decrypt, 0: source data need not to decrypt
    uint32_t srcNsId            :10;    ///< The namespace index of source data, used in decryption
    uint32_t isEncrypt          :1;     ///< 1: destinate data need to encrypt, 0: destinate data need not to encrypt
    uint32_t destNsId           :10;    ///< The namespace index of destinate data, used in encryption
    uint32_t disSdramTstWrIncr  :1;     ///< 1: Set cmd01 BIT [25] SDRAMTstWrIncrDis to avoid AES error
    uint32_t rsvd2              :6;     ///< Reserved
    uint32_t byteCount;                 ///< Number of bytes to copy (must be multiple of 4), 64 bytes minimum
    uint32_t scrambleSeed;              ///< The seed for scramble engine when need to descrambler/scrambler, not support in queue mode
    XorBlockFormat_t rd1BlkFormat;      ///< Read channel 1 block format
    XorBlockFormat_t wrBlkFormat;       ///< write channel block format
    uint32_t blockCount;                ///< Number of block to compare (must be multiple of 4)
} XorCopyCommand_t;

/// @brief XOR pattern fill command definition
typedef struct
{
    union
    {
        struct
        {
            SsdCfgPara_t dest;                  ///< Destination SSD table
            uint32_t parityChk          :1;     ///< Linked List parity check
            uint32_t rsvd1              :31;    ///< reserved
        } ssd;

        uint64_t dest;                   ///< Destination address, address space support 128G(bit[36:0])(must be 4-byte aligned)
    } address;
    uint32_t addrMode           :1;      ///< 1: address mode is liner mode, 0: address mode is ssd mode
    uint32_t isScramble         :1;      ///< The data of write channel scramble, not support in queue mode
    uint32_t isEncrypt          :1;      ///< 1: destinate data need to encrypt, 0: destinate data need not to encrypt
    uint32_t destNsId           :10;     ///< The namespace index of destinate data, used in encryption
    uint32_t rsvd               :19;     //30;     ///< Reserved
    uint32_t pattern;                    ///< 32-bit fill pattern
    uint32_t byteCount;                  ///< Byte size to fill (must be a multiple of 4), 64 bytes minimum
    uint32_t scrambleSeed;               ///< The seed for scramble engine when need to descrambler/scrambler, not support in queue mode
    XorBlockFormat_t wrBlkFormat;        ///< write channel block format, HLBA not support
    uint32_t blockCount;                 ///< Number of block to compare (must be multiple of 4)

    struct
    {
        uint32_t metaSize;               ///< metaSize
        uint32_t FirstBlockRatio;        ///< FirstHostBlockRatio
        uint32_t Buf_Host_BlockRatio;    ///< BuffHostBlockRatio
        uint32_t E2E_Index;              ///< E2EIndex
        uint32_t GuardSizeSel;           ///< guard size dedicated for B0
        uint32_t GuardSwap;              ///< guard need swap dedicated for B0
        uint16_t AppTag;                 ///< AppTag
        uint16_t AppTagMask;             ///< AppTagMask
        uint32_t StorageTagSize;         ///< StorageTagSize dedicated for B0
        uint64_t StorageTag;             ///< StorageTag dedicated for B0
        uint64_t StorageTagMask;         ///< StorageTagMask dedicated for B0
        uint64_t RefTag;                 ///< RefTag
    } E2eInfor;
} XorPatternFillCommand_t;

/// @brief XOR memory self-check command definition
typedef struct
{
    union
    {
        struct
        {
            SsdCfgPara_t src;                   ///< Source SSD table
            uint32_t parityChk          :1;     ///< Linked List parity check
            uint32_t rsvd1              :31;    ///< reserved
        } ssd;

        uint64_t src;                    ///< Source data linear address, address space support 128G(bit[36:0])(must be 4-byte aligned)
    } address;
    uint32_t addrMode           :1;      ///< 1: address mode is liner mode, 0: address mode is ssd mode
    uint32_t isDescramble       :1;      ///< The data of read channel descramble, not support in queue mode, not support in queue mode
    uint32_t rsvd               :30;     ///< Reserved
    uint32_t pattern;                    ///< 32-bit pattern used for compare with source data
    uint32_t byteCount;                  ///< Byte size to check, 64 bytes minimum
    uint32_t scrambleSeed;               ///< The seed for scramble engine when need to descrambler/scrambler, not support in queue mode
    XorBlockFormat_t rdBlkFormat;        ///< Read channel 1 block format
    uint32_t blockCount;                 ///< Number of block to compare (must be multiple of 4)
} XorMemSelfCheckCommand_t;

/// @brief sbe/dbe error count,,only used for B0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t lowerCnt:16;        ///< lower fifo ecc error count
        uint32_t upperCnt:16;        ///< upper fifo ecc error count
    } b;
} XorChannelEccErrorCount_t;
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief XOR non-command queue interrupt enable/disable.

    @param[in]  enable    TRUE: enable interrupt when xor transfer finish with or without masked errors
                          FALSE: disable interrupt when xor transfer finish with or without masked errors

    @return     void
**/
//-----------------------------------------------------------------------------
void HalXor_EnableXorDoneIrq(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Starts counting the number of 1 or 0 bits in the specified memory area.

    @param[in]  bitCountCmd     some configuration information of this command, which is determined by the caller

    @return     Error_t         cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                cEcInvalidParameter: 'bitCountCmd' is NULL(UT check)
                                cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartCountingZerosOrOnes(XorBitCountCommand_t const* bitCountCmd);

//-----------------------------------------------------------------------------
/**
    @brief Starts comparing a number of data blocks of two memory areas.

    @param[in]  compareCmd      some configuration information of this command, which is determined by the caller

    @return     Error_t         cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                cEcInvalidParameter: 'compareCmd' is NULL(UT check)
                                cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartCompare(XorCompareCommand_t const* compareCmd);

//-----------------------------------------------------------------------------
/**
    @brief Starts copying a memory area region.

    @param[in]  copyCmd         some configuration information of this command, which is determined by the caller

    @return     Error_t         cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                cEcInvalidParameter: 'copyCmd' is NULL(UT check)
                                cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartCopy(XorCopyCommand_t const* copyCmd);

//-----------------------------------------------------------------------------
/**
    @brief Starts filling the specified memory region with a 32-bit pattern.

    @param[in]  patternFillCmd    some configuration information of this command, which is determined by the caller

    @return     Error_t           cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                  cEcInvalidParameter: 'patternFillCmd' is NULL(UT check)
                                  cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartPatternFill(XorPatternFillCommand_t* patternFillCmd);

//-----------------------------------------------------------------------------
/**
    @brief Starts specified memory self-check, compare source data and specified 32-bit pattern according to the size of 4 bytes.

    @param[in]  memChkCmd         some configuration information of this command, which is determined by the caller

    @return     Error_t           cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                  cEcInvalidParameter: 'memChkCmd' is NULL(UT check)
                                  cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartMemSelfCheck(XorMemSelfCheckCommand_t* memChkCmd);

//-----------------------------------------------------------------------------
/**
    @brief Search pattern in specified memory area.
    @detail:
        find memory address i which satisfy following formula.
            (pattern & (~mask)) == (MEM[i] & (~mask))

    @param[in]  searchCmd       some configuration information of this command, which is determined by the caller

    @return     Error_t         cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                cEcInvalidParameter: 'searchCmd' is NULL(UT check)
                                cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartPatternSearch(XorPatternSearchCommand_t const* searchCmd);

//-----------------------------------------------------------------------------
/**
    @brief Starts an XOR/OR/AND operation between two buffers.

    @param[in]  generalCmd      some configuration information of this command, which is determined by the caller

    @return     Error_t         cEcNotAligned: input address or input size not 4-byte aligned and size minimum of 64 bytes
                                cEcInvalidParameter: 'generalCmd' is NULL(UT check)
                                cEcNoError: configure a command is success
**/
//-----------------------------------------------------------------------------
Error_t HalXor_StartGeneralCmd(XorGeneralCommand_t const* generalCmd);

//-----------------------------------------------------------------------------
/**
    @brief Gets the XOR command executed status.

    @param[in]  void

    @return     Error_t       cEcNoError:  Xor execute success or compare same
                              cEcInProgress:  Xor command execute not completed yet
                              cEcMisCompare:  the result of xor compare command is not same or sdram test fail
                              cEcError: Xor execute fail
**/
//-----------------------------------------------------------------------------
Error_t HalXor_GetCommandStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Gets the result of the zero or one count operation.

    @param[in]  void

    @return     uint32_t    number of counted zeroes or ones
**/
//-----------------------------------------------------------------------------
uint32_t HalXor_GetZeroOrOneCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Returns number of 32-bit words from the DMA read data matching the search pattern.

    @param[in]  void

    @return     uint32_t    number of hits matching search pattern
**/
//-----------------------------------------------------------------------------
uint32_t HalXor_GetPatternMatchCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Returns selected matching address of the search pattern

    @param[in]  index       match address index (0-15)

    @return     uint64_t    matching address, move two bits to the left to become the actual memory address
                            XOR_INVALID_ADDR: the parameter of 'index' is not valid
**/
//-----------------------------------------------------------------------------
uint64_t HalXor_GetPatternMatchAddress(uint16_t index);

//-----------------------------------------------------------------------------
/**
    @brief Get AXI read burst length for xor read request channel.

    @param[in]  void

    @return     uint32_t    return the burst length(byte)
**/
//-----------------------------------------------------------------------------
uint32_t HalXor_GetBurstLen(void);

//-----------------------------------------------------------------------------
/**
    @brief XOR get ecc error count for specific ecc error type and channel.

    @param[in]  errorType       ecc error type.
    @param[in]  chType          channel type

    @return     XorChannelEccErrorCount_t    the ecc error count
**/
//-----------------------------------------------------------------------------
XorChannelEccErrorCount_t HalXor_GetSbeDbeCount(XorEccErrorType_t errorType,XorChannelType_t chType);

//-----------------------------------------------------------------------------
/**
    @brief XOR clear ecc error count for all ecc error type and channel.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalXor_ClrSbeDbeCount(void);

//-----------------------------------------------------------------------------
/**
    @brief XOR enable/disable ecc error for specific ecc error type and channel.

    @param[in]  errorType   ecc error type.
    @param[in]  chType      channel type
    @param[in]  state       FALSE:disable TRUE:enable

    @return     Error_t     cEcNoError for success,cEcOutOfRange for failure.
**/
//-----------------------------------------------------------------------------
Error_t HalXor_SetSbeDbeEccEnable(XorEccErrorType_t errorType,XorChannelType_t chType,bool state);

//-----------------------------------------------------------------------------
/**
    @brief XOR get dma error status.

    @param[in]  void

    @return    uint32_t     FALSE:not happened error,TRUE:happened error for each not reserved bit;
                        BIT(0)           reserved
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
                        BIT(28)          reserved
                        BIT(29)          reserved
                        BIT(30)          reserved
                        BIT(31)          reserved
**/
//-----------------------------------------------------------------------------
uint32_t HalXor_GetDmaErrorStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief XOR clear dma status.

    @param[in]  errorType    dma/xor error type

    @return     void
**/
//-----------------------------------------------------------------------------
void HalXor_ClrDmaErrorStatus(XorDmaErrorType_t errorType);

//-----------------------------------------------------------------------------
/**
    @brief XOR get Non-command queue interrupt status.

    @param[in]  void

    @return     bool
                            FALSE:interrupt not happened
                            TRUE:interrupt happened
**/
//-----------------------------------------------------------------------------
bool HalXor_GetNonCmdQueueIntrStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief XOR clear Non-command queue interrupt status.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalXor_ClrNonCmdQueueIntrStatus(void);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
