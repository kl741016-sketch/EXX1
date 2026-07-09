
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
//
//! @file
//! @brief NVMe Command SRAM Data
//!
//! Doc Version: INTERNAL
//! Doc Date: 11/22/2016
// =================================================================================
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
#include <stddef.h>
#include "SysTypes.h"
#include "RegNvmeControllerStandard.h"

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
#define NUMBER_OF_HW_PCIE_PORT                      (2)           // Number of PCIe Port
#define NUMBER_OF_HW_PCIE_PF                        (16)          // Number of PCIe Physical Function
#define NUMBER_OF_HW_PCIE_VF                        (32)          // Number of PCIe Virtual Function
#define PCIE_PF_MIN_NUMBER                          (1)           // Pcie PF minimum number
#define PCIE_PORT1_PF_FID                           (33)          // Physical Function Id of PCIe Port1

#define NUMBER_OF_HW_IO_CMD                         (512)         // Number of NVMe I/O command 512
#define NUMBER_OF_HW_ADMIN_CMD                      (8)
#define NUMBER_OF_HW_IO_QUEUE                       (1122)        // Number of NVMe I/O Queues

#define NUMBER_OF_HW_NS                             (300)         // Number of namespace
#define NUMBER_OF_HW_FUNC                           (NUMBER_OF_HW_PCIE_PORT + NUMBER_OF_HW_PCIE_VF)       // Number of PCIe Physical Function and Virtual Function
#define NUMBER_OF_HW_QUEUE                          (NUMBER_OF_HW_FUNC + NUMBER_OF_HW_IO_QUEUE)         // Number of NVMe I/O Queues and Admin Queue
#define NUMBER_OF_HW_IV                             (NUMBER_OF_HW_QUEUE)

#define NUMBER_OF_SUPPORTED_MSIX_TS                 (NUMBER_OF_HW_IV)

#define NUMBER_OF_LBA_FORMAT                        (16)          // Number of NVMe LBA format

#define NVME_BITMAP_ENTRY_COUNT                     (16)          // Per bits for 512 HW IO Commands (16 DWs)

#define NVME_FW_CMD_FIFO_SIZE                       (136)         //17*8

#define HWLL_LINK_ARRAY_COUNT                       (128)
#define HWLL_HT_TABLE_COUNT                         (512)

#define HW_IO_DW0_RM_POSITION                       (BIT(12))

#define MAX_NVME_DOORBELL_STRIDE                    (cNvmeDoorBellStride4Byte)          ///< The maximum Nvme Doorbell Stride supported by A0/A1

#define CHECK_POINTER_VALUE_ENABLE                  (TRUE)

#if (CHECK_POINTER_VALUE_ENABLE == TRUE)
//Check whether the specified PF indentifier of PF0 is valid.
#define CHECK_PCIE_PORT0_PF_RANGE(pfFid, error)        do\
{                                                       \
    if (pfFid >= NUMBER_OF_HW_PCIE_PF)                  \
    {                                                   \
        return (error);                                 \
    }                                                   \
} while(0)

//Check whether the specified PF indentifier of PF1 is valid.
#define CHECK_PCIE_PORT1_PF_RANGE(pfFid, error)        do\
{                                                        \
    if (pfFid != PCIE_PORT1_PF_FID)                  \
    {                                                    \
        return (error);                                  \
    }                                                    \
} while(0)

//Check whether the specified PF indentifier of PF0 is valid.
#define CHECK_PCIE_PORT0_PF_NUMBER(pfNumber, error)  do\
{                                                      \
    if ((pfNumber < PCIE_PF_MIN_NUMBER) ||             \
        (pfNumber > NUMBER_OF_HW_PCIE_PF))             \
    {                                                  \
        return (error);                                \
    }                                                  \
} while(0)

//Check whether the specified PF indentifier of PF1 is valid.
#define CHECK_PCIE_PORT1_PF_NUMBER(pfNumber, error)  do\
{                                                      \
    if (pfNumber != PCIE_PF_MIN_NUMBER)                \
    {                                                  \
        return (error);                                \
    }                                                  \
} while(0)

//Check whether the specified fid is valid.
#define CHECK_FID_RANGE(fid, error)         do\
{                                             \
    if ((fid) >= NUMBER_OF_HW_FUNC)           \
    {                                         \
        return (error);                       \
    }                                         \
} while(0)

//Check whether the specified fid is valid.
#define CHECK_DU_RANGE(fid, error)         do\
{                                             \
    if ((fid) > 0x1FFFFF)                      \
    {                                         \
        return (error);                       \
    }                                         \
} while(0)

//Check whether the specified fqid is valid.
#define CHECK_FQID_RANGE(fqid, error)       do\
{                                             \
    if ((fqid) >= NUMBER_OF_HW_QUEUE)         \
    {                                         \
        return (error);                       \
    }                                         \
} while(0)

//Check whether the specified Namespace ID is valid.
#define CHECK_NS_RANGE(nsid, error)         do\
{                                             \
    if ((nsid) >= NUMBER_OF_HW_NS)            \
    {                                         \
        return (error);                       \
    }                                         \
} while(0)

//Check whether the specified IV is valid.
#define CHECK_IV_RANGE(iv, error)           do\
{                                             \
    if ((iv) >= NUMBER_OF_HW_IV)              \
    {                                         \
        return (error);                       \
    }                                         \
} while(0)

//Check whether the specified LBA index is valid.
#define CHECK_LBA_RANGE(lbaIndex, error)    do\
{                                             \
    if ((lbaIndex) >= NUMBER_OF_LBA_FORMAT)   \
    {                                         \
        return (error);                       \
    }                                         \
} while(0)

//Check whether the specified PCIe Port Index is valid.
#define CHECK_PCIE_PORT_RANGE(portId, error) do\
{                                              \
    if ((portId) >= NUMBER_OF_HW_PCIE_PORT)    \
    {                                          \
        return (error);                        \
    }                                          \
} while(0)

//Check whether the specified VF Index is valid.
#define CHECK_PCIE_VF_RANGE(vfId, error)    do\
{                                             \
    if ((vfId) > NUMBER_OF_HW_PCIE_VF)       \
    {                                         \
        return (error);                       \
    }                                         \
} while(0)

//Check whether the bitmap bit Increase/decrease count is valid.
#define CHECK_BM_COUNT_RANGE(cnt, error)    do\
{                                             \
    if ((cnt) >= NUMBER_OF_HW_IO_CMD)         \
    {                                         \
        return (error);                       \
    }                                         \
} while(0)

//Check whether the bitmap group index is valid.
#define CHECK_BM_GID_RANGE(gid, error)      do\
{                                             \
    if ((gid) >= NVME_BITMAP_ENTRY_COUNT)     \
    {                                         \
        return (error);                       \
    }                                         \
} while(0)

//Check whether the HW_ADMIN_CMD index is valid.
#define CHECK_HW_ADMIN_CMD_RANGE(adminIndex, error)     do\
{                                                         \
    if ((adminIndex) >= NUMBER_OF_HW_ADMIN_CMD)           \
    {                                                     \
        return (error);                                   \
    }                                                     \
} while(0)

//Check whether the HW_IO_CMD index is valid.
#define CHECK_HW_IO_CMD_RANGE(ioIndex, error)           do\
{                                                         \
    if ((ioIndex) >= NUMBER_OF_HW_IO_CMD)                 \
    {                                                     \
        return (error);                                   \
    }                                                     \
} while(0)

//Check whether the Dw index of HW_IO_CMD is valid.
#define CHECK_HW_IO_CMD_DW_RANGE(dwIndex, error)        do\
{                                                         \
    if ((dwIndex) >= (sizeof(NvmeHwIoCmd_t) >> 2))       \
    {                                                     \
        return (error);                                   \
    }                                                     \
} while(0)

//Check whether the pointer is valid.
#define CHECK_POINTER_VALUE(ptr, error)                 do\
{                                                         \
    if ((ptr) == NULL)                                    \
    {                                                     \
        return (error);                                   \
    }                                                     \
} while(0)

//Check whether alignment.
#define CHECK_ALIGNMENT_VALUE(target, aligned, error)   do\
{                                                         \
    if(((target) % (aligned)) != 0)                       \
    {                                                     \
        return (error);                                     \
    }                                                     \
} while(0)

//Check whether the DoorBell Stride is valid.
#define CHECK_DSTRD_RANGE(nvmeDstrd)             do\
{                                                  \
    if ((nvmeDstrd) > MAX_NVME_DOORBELL_STRIDE)    \
    {                                              \
        return (cEcInvalidParameter);              \
    }                                              \
} while(0)

#else

#define CHECK_PCIE_PORT0_PF_RANGE(pfFid, error)
#define CHECK_PCIE_PORT1_PF_RANGE(pfFid, error)
#define CHECK_PCIE_PORT0_PF_NUMBER(pfNumber, error)
#define CHECK_PCIE_PORT1_PF_NUMBER(pfNumber, error)
#define CHECK_FID_RANGE(fid, error)
#define CHECK_DU_RANGE(fid, error)
#define CHECK_FQID_RANGE(fqid, error)
#define CHECK_NS_RANGE(nsid, error)
#define CHECK_IV_RANGE(iv, error)
#define CHECK_LBA_RANGE(lbaIndex, error)
#define CHECK_PCIE_PORT_RANGE(portId, error)
#define CHECK_PCIE_VF_RANGE(vfId, error)
#define CHECK_BM_COUNT_RANGE(cnt, error)
#define CHECK_BM_GID_RANGE(gid, error)
#define CHECK_HW_ADMIN_CMD_RANGE(adminIndex, error)
#define CHECK_HW_IO_CMD_RANGE(ioIndex, error)
#define CHECK_HW_IO_CMD_DW_RANGE(dwIndex, error)
#define CHECK_POINTER_VALUE(ptr, error)
#define CHECK_ALIGNMENT_VALUE(target, aligned, error)
#define CHECK_DSTRD_RANGE(nvmeDstrd)

#endif
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief NVMe Command Ring Buffer
typedef struct
{
    ///< DW0
    uint32_t DW0;

    ///< DW1
    uint32_t SQID       : 8;    ///<BIT [7:0] Submission Queue Identifier
    uint32_t FID        : 4;    ///<BIT [11:08] Function Identifier
    uint32_t reserv16   :20;    ///<BIT [31:12] Reserved

    ///<    DW2~17
    uint32_t CDW[16];           ///<    NVMe Command Space (CDW 0~15)
} NvmeCommandRingBuffer_t;
COMPILE_ASSERT(sizeof(NvmeCommandRingBuffer_t) == (18 * 4), "NvmeCommandRingBuffer_t size shall be 0x48");

/// @brief NVMe HW IO CMD DW0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        // DW0
        uint32_t reserved0  : 1;    ///<BIT [0] reserved.
        uint32_t RWMODE     : 1;    ///<BIT [1] Read/Write operation, 0 = Read, 1 = Write.
        uint32_t BWDONE     : 1;    ///<BIT [2] Backend Write Done
        uint32_t CD         : 1;    ///<BIT [3] CQ Posting Disable (0 = Enable HW auto CQ posting)
        uint32_t IT         : 1;    ///<BIT [4] Interrupt Trigger, An interrupt shall be triggered after the command is completed.
        uint32_t MC         : 1;    ///<BIT [5] Multi Chunk Command Indicator
        uint32_t reverv6_9  : 4;    ///<BIT [9:6] Reserved
        uint32_t ZC         : 1;    ///<BIT [10] Zeroize Command
        uint32_t JU         : 1;    ///<BIT [11] Write SSD design (1 = an old SSD, 0 = a new SSD design)
        uint32_t RM         : 1;    ///<BIT [12] Read Transfer Method
                                    ///<         0 = Use Hardware Link List, 1 = Use SSD
        uint32_t WM         : 1;    ///<BIT [13] Write Transfer Method
                                    ///<         0 = Use Hardware Link List, 1 = Use SSD
        uint32_t WC         : 1;    ///<BIT [14] Write Cache Enable
        uint32_t WS         : 1;    ///<BIT [15] Write Streaming Control Enable
        uint32_t LBAF       : 4;    ///<BIT [19:16] LBA Format, The LBA size and metadata size that the namespace has been formatted with.
        uint32_t MS         : 1;    ///<BIT [20] Metadata Settings, The transfer method of the metadata
                                    ///<         0 = Transferred as part of a seperate buffer
                                    ///<         1 = Transferred as part of an extended data LBA
        uint32_t PI         : 3;    ///<BIT [23:21] Protection Information (0 = No protection, 1 = protection type 1, ...)
        uint32_t PIL        : 1;    ///<BIT [24] Protection Information Location
                                    ///<          0 = Transferred as the last eight bytes of metadata
                                    ///<          1 = Transferred as the first eight bytes of metadata
        uint32_t reverv25   : 7;    ///<BIT [31:25] Reserved
    } b;
} NvmeHwIoCmdDw0_t;

/// @brief NVMe HW IO CMD DW1
typedef union
{
    uint32_t all;                   ///< all flags
    struct
    {
        uint32_t POINTER    :16;    ///<BIT [15:00] Pointer
                                    ///<    If Hardware Link List disabled
                                    ///<      - The first SSD entry of the link list
                                    ///<      - The head pointer of the ring buffer
                                    ///<    Else if Hardware Link List enabled
                                    ///<      - Bit[15:08] = Head Pointer
                                    ///<      - Bit[07:00] = Tail Pointer
        uint32_t OFFSET     : 8;    ///<BIT [23:16] The Sector Offset. The data transfer starts at the location described
                                    ///             by the first SSD entry of the link list plus this sector offset.
                                    ///             This field is only valid when RM/WM and SSD Jump(JU) are set..
        uint32_t SEGMENT    : 8;    ///<BIT [31:24] Segment Number(0~255) that identifies the streaming channel
    } b;
} NvmeHwIoCmdDw1_t;

/// @brief NVMe HW IO CMD DW11
typedef union
{
    uint32_t all;                   ///< all flags
    struct
    {
        uint32_t NRB        :17;    ///<BIT [16:0] Number of Remaining Block (NLB is a 0's based value but NRB is not)
        uint32_t SA         : 1;    ///<BIT [17] Starting LBA Aligned
        uint32_t ERROR      : 1;    ///<BIT [18] Error Bit
        uint32_t FE         : 1;    ///<BIT [19] Fetch Error
        uint32_t PRINFO     : 4;    ///<BIT [23:20] Protection Information Field
        uint32_t SG         : 1;    ///<BIT [24] Single AU
        uint32_t PF1        : 1;    ///<BIT [25] PRP Fetched 1
        uint32_t PF2        : 1;    ///<BIT [26] PRP Fetched 2
        uint32_t PR         : 1;    ///<BIT [27] PRP Requested
        uint32_t CT         : 2;    ///<BIT [29:28] Command Type
        uint32_t PNB        : 1;    ///<BIT [30] PRP New Block
        uint32_t NB         : 1;    ///<BIT [31] New Block (0 = Not newly Create, 1 = Newly Create)
    } b;
} NvmeHwIoCmdDw11_t;

/// @brief NVMe HW IO CMD
typedef struct
{
    // DW0
    NvmeHwIoCmdDw0_t    dw0;

    // DW1
    NvmeHwIoCmdDw1_t    dw1;

    // DW2
    uint32_t FQID       :12;    ///<BIT [11:0] Submission Queue Identifier
    uint32_t FID        : 9;    ///<BIT [20:12] Function Identifier
    uint32_t Reserved21 : 1;    ///<BIT [21] Reserved
    uint32_t PID        : 1;    ///<BIT [22] Port Identifier
    uint32_t VACT       : 1;    ///<BIT [23] VF active
    uint32_t VFNUM      : 8;    ///<BIT [31:24] VF Number

    // DW3 & DW4
    uint32_t PRP1_LO;           ///< PRP Entry 1 Low DW
    uint32_t PRP1_HI;           ///< PRP Entry 1 High DW

    // DW5 & DW6
    uint32_t PRP2_LO;           ///< PRP Entry 2 Low DW
    uint32_t PRP2_HI;           ///< PRP Entry 2 High DW

    // DW7 & DW8
    uint32_t MPTR_LO;           ///< Metadata Pointer Low DW
    uint32_t MPTR_HI;           ///< Metadata Pointer High DW

    // DW9 & DW10
    uint32_t SLBA_LO_CDW10;     ///<    SLBA Low DW or CDW10
    uint32_t SLBA_HI_CDW11;     ///<    SLBA High DW or CDW11

    // DW11
    NvmeHwIoCmdDw11_t   dw11;

    // DW12
    uint32_t EXPECTED_ILBRT;    ///< Expected Initial Logical Block Reference Tag

    // DW13
    uint32_t ELBATM     :16;    ///<BIT [15:00] Expected Logical Block Application Tag Mask
    uint32_t ELBAT      :16;    ///<BIT [31:16] Expected Logical Block Application Tag

    // DW14
    uint32_t BC1        : 7;    ///<BIT [06:00] Block Count 1, The number of required block
    uint32_t reserv7    : 1;    ///<BIT [7] Reserved
    uint32_t LCEI       : 8;    ///<BIT [15:8] Large Command Extension Index
    uint32_t reserv16_19: 4;    ///<BIT [19:16] Reserved
    uint32_t CP         : 1;    ///<BIT [20] Multi Chunk Write Check PRP1
    uint32_t reserv21   : 1;    ///<BIT [21] Reserved
    uint32_t PSDT       : 2;    ///<BIT [23:22] PRP or SGL for Data Transfer
    uint32_t NPL        : 5;    ///<BIT [28:24] Number of PRP List
    uint32_t PCC        : 1;    ///<BIT [29] PRP Cache Check Command
    uint32_t SP         : 1;    ///<BIT [30] Multi Chunk Skip PRP1
    uint32_t PL         : 1;    ///<BIT [31] Multi Chunk PRP2 Page List

    // DW15
    uint32_t LAUI       :16;    ///<BIT [15:00] Last AU Index, the absolute index of the last AU
    uint32_t MRB        :16;    ///<BIT [31:16] Multi Chunk Remaining Block Count
} NvmeHwIoCmd_t;
COMPILE_ASSERT(sizeof(NvmeHwIoCmd_t) == (16 * 4), "NvmeHwIoCmd_t size shall be 0x40");

/// @brief NVMe HW ADM CMD
typedef struct
{
    // DW0
    uint32_t AB         : 1;    ///<BIT [0] Abort, this command is aborted by the firmware.
    uint32_t RWMODE     : 1;    ///<BIT [1] Read/Write operation, 0 = Read, 1 = Write.
    uint32_t reverv2_10 : 9;    ///<BIT [10:2] Reserved
    uint32_t JU         : 1;    ///<BIT [11] Write SSD design (1=an old SSD, 0=a new SSD design)
    uint32_t RM         : 1;    ///<BIT [12] Read Transfer Method
                                ///<         0 = Reserved, 1 = Use SSD
    uint32_t WM         : 1;    ///<BIT [13] Write Transfer Method
                                ///<         0 = Use Use Ring Buffer, 1 = Use SSD
    uint32_t reverv14   :18;    ///<BIT [31:14] Reserved

    // DW1
    uint32_t POINTER    :16;    ///<BIT [15:00] Buffer Head Pointer
                                ///<    - The first SSD entry of the link list
                                ///<    - The head pointer of the ring buffer
    uint32_t OFFSET     : 8;    ///<BIT [24:16] Offset, the sector offset of the first SSD entry
    uint32_t SEGMENT    : 8;    ///<BIT [31:24] Segment number

    // DW2
    uint32_t Reserved0  :12;    ///<BIT [11:0] Reserved
    uint32_t FID        : 9;    ///<BIT [20:12] Function Identifier
    uint32_t Reserved21 : 1;    ///<BIT [21] Reserved
    uint32_t PID        : 1;    ///<BIT [22] Port Identifier
    uint32_t VACT       : 1;    ///<BIT [23] VF active
    uint32_t VFNUM      : 8;    ///<BIT [31:24] VF Number

    // DW3 & DW4
    uint32_t PRP1_LO;           ///< PRP Entry 1 Low DW
    uint32_t PRP1_HI;           ///< PRP Entry 1 High DW

    // DW5 & DW6
    uint32_t PRP2_LO;           ///< PRP Entry 2 Low DW
    uint32_t PRP2_HI;           ///< PRP Entry 2 High DW

    // DW7
    uint32_t NDW;               ///< Number of Dwords that the HW shall transfer.

} NvmeHwAdmCmd_t;
COMPILE_ASSERT(sizeof(NvmeHwAdmCmd_t) == (8 * 4), "NvmeHwAdmCmd_t size shall be 0x40");

typedef union
{
    uint32_t all;
    struct
    {
        uint32_t AB         : 1;      ///< bit[00:00] This field indicates whether the command entry is aborted by the firmware.
        uint32_t RW         : 1;      ///< bit[01:01] This field indicates whether the command is a read or write operation.0 read,1 write
        uint32_t rsvd2_9    : 8;      ///< bit[09:02] Reserved
        uint32_t FM         : 1;      ///< bit[10:10] This field determines the Command Size unit for DW7. 0 DW, 1 LBAF
        uint32_t JU         : 1;      ///< bit[11:11] This field determines whether an SSD jump is required.1 JUMP
        uint32_t RM         : 1;      ///< bit[12:12] This field determines the transfer method of a read command.1 USE SSD, 0 RSVD
        uint32_t WM         : 1;      ///< bit[13:13] This field determines the transfer method of a write command.
        uint32_t DA         : 1;      ///< bit[14:14] This field indicates if the transfer is DA. DA uses the Direct Access Base Address as the starting for the data.1h: the Dword is a DA word
        uint32_t SC         : 1;      ///< bit[15:15] This field is for write commands only, and indicates whether the streaming control should be enabled for the data transfer. 1 EN
        uint32_t LBAF       : 4;      ///< bit[19:16] This field indicates the LBA size and metadata size for which the namespace has been formatted. Firmware always reserves on LBA Format for HMB command.
        uint32_t rsvd20_31  : 12;     ///< bit[31:20] Reserved
    }b;
} HwHmbCmdDw0_t;

typedef union
{
    uint32_t all;                   ///< all flags
    struct
    {
    /*
     *   This field holds the pointer that indicates the first SSD entry of the link list, and is only valid when Read/Write Transfer Mode (RM or WM) and SSD Jump (JU) are set.
     */
        uint32_t POINTER    :16;    ///<BIT [15:00] Pointer
                                    ///<    If Hardware Link List disabled
                                    ///<      - The first SSD entry of the link list
                                    ///<      - The head pointer of the ring buffer
    /*
     *   This field holds the sector offset. The data transfer starts at the location described by the first SSD entry of the link list plus the sector
     *   offset. Since the admin command does not have sector concept, this field should always be programmed to zero. This field is only valid when
     *   Read/Write Transfer Mode (RM or WM) and SSD Jump (JU) are set.
     */
        uint32_t OFFSET     : 8;    ///<BIT [23:16] The Sector Offset. The data transfer starts at the location described
                                    ///             by the first SSD entry of the link list plus this sector offset.
                                    ///             This field is only valid when RM/WM and SSD Jump(JU) are set..
        uint32_t SEGMENT    : 8;    ///<BIT [31:24]  segment number (0 to 255),which identifies the SSD list used during command transfer.
    } b;
} HwHmbCmdDw1_t;

typedef union
{
    uint32_t all;
    struct
    {
        uint32_t Reserved0  :12;    ///<BIT [11:0] Reserved
        uint32_t FID        : 9;    ///<BIT [20:12] Function Identifier
        uint32_t Reserved21 : 1;    ///<BIT [21] Reserved
        uint32_t PID        : 1;    ///<BIT [22] Port Identifier
        uint32_t VACT       : 1;    ///<BIT [23] VF active
        uint32_t VFNUM      : 8;    ///<BIT [31:24] VF Number
    }b;
} HwHmbCmdDw2_t;

typedef struct
{
    HwHmbCmdDw0_t dw0;
    HwHmbCmdDw1_t dw1;
    HwHmbCmdDw2_t dw2;
    uint32_t DABA;              ///< DW3 Direct Access Base Address:This field holds the base address for direct access.
    uint32_t HMBBA;             ///< DW4 HMB Base Address:This field holds the base address for the Host Memory Buffer.
    uint32_t Reserved5[2];      ///< reserved DW5~DW6
    uint32_t CS;                ///< DW7 Command Size:This field holds the number of Dwords or LBAs that the hardware is to transfer.
} NvmeHwHmbCmd_t;
COMPILE_ASSERT((sizeof(NvmeHwHmbCmd_t) == 32), "HMB command size shall be 32");

/// @brief NVMe Hardware I/O supplement Command
typedef union
{
    uint64_t all;
    struct
    {
        uint32_t CID       :16;    ///< BIT[15:0] Command Identifier
        uint32_t NSID      :16;    ///< BIT[31:16] Namespace Identifier
        uint32_t MIN_TIME_TO_CQE; // The minimum time point that STSM could send CQE
    } b;
} NvmeHwIoSupp_t;
COMPILE_ASSERT(8==sizeof(NvmeHwIoSupp_t), "Hardware I/O supplement Command entry size shall be 8");

//-----------------------------------------------------------------------------
//  NVME_CREG Registers structure definitions
//-----------------------------------------------------------------------------
/// @brief NVMe Queue Status Table Entry SQ
//#pragma anon_unions // unnamed union
typedef union
{
    uint64_t all;   // All bits
    struct
    {
        uint32_t headTailPtr;
        uint32_t cqIdAndSize;
    };
    struct
    {
        uint32_t tailDbPtr    :16;      ///<BIT [15:0] SQ Tail Pointer (DoorBell)
        uint32_t headPtr      :16;      ///<BIT [31:16] SQ Head Pointer
        uint32_t cqId         :16;      ///<BIT [47:32] Associative CQ ID
        uint32_t size         :16;      ///<BIT [63:48] SQ Size
    } b;
} NvmeQueueStatusEntrySq_t;

/// @brief NVMe Queue Status Table Entry CQ
//#pragma anon_unions // unnamed union
typedef union
{
    uint64_t all;   // All bits
    struct
    {
        uint32_t headTailPtr;
        uint32_t vectorAndSize;
    };
    struct
    {
        uint32_t headDbPtr    :16;      ///<BIT [15:0] CQ Head Pointer (DoorBell)
        uint32_t tailPtr      :16;      ///<BIT [31:16] CQ Tail Pointer
        uint32_t vector       :16;      ///<BIT [47:32] Interrupt Vector
        uint32_t size         :16;      ///<BIT [63:48] CQ Size
    } b;
} NvmeQueueStatusEntryCq_t;

/// @brief NVMe Queue Status Table SRAM Portion
typedef struct
{
    NvmeQueueStatusEntrySq_t sq;
    NvmeQueueStatusEntryCq_t cq;
} NvmeQueueStatusSram_t;

/// @brief NVMe MSI-X Table Entry Structure
typedef struct
{
    uint64_t messageAddr;       ///< Host-specified message address (The LSB 2bit must be zero).
    uint64_t messageData :32;   ///<BIT [31:0] Host-specified message data
    uint64_t maskBit     : 1;   ///<BIT [32] Mask bit for this MSI-X table entry
    uint64_t revserved33 :31;   ///<BIT [63:33] Reserved
} NvmeMsixEntry_t;

/// @brief NVMe Command PRP Table Entry Structure
/// @notes If it is an admin queue, this field stores the queue base address.
///        If it is an I/O queue, this field stores the PRP1 from the host command
typedef struct
{
    uint64_t sqPrp;       ///< The PRP1 from the host command when the I/O SQ is created.
    uint64_t cqPrp;       ///< The PRP1 from the host command when the I/O CQ is created.
} NvmeCmpPrp_t;

/// @brief NVMe Current PRP Table Entry Structure
typedef struct
{
    uint64_t sqPrp;       ///< The most recently used PRP or a pointer to a specific SQ etnry in the host memory.
    uint64_t cqPrp;       ///< The most recently used PRP or a pointer to a specific CQ etnry in the host memory.
} NvmeCurrentPrp_t;

/// @brief NVMe Queue Status Table Register SQ Entry
typedef union
{
    uint64_t all;   // All bits
    struct
    {
        uint32_t QC      : 1; ///<BIT[0] Queue Created (QC)
        uint32_t CT      : 1; ///<BIT[1] Contiguous (CT),
                              ///        Indicates whether the SQ is physically contiguous.
        uint32_t Priority: 2; ///<BIT[3:2] Priority, Indicates the priority of the SQ
        uint32_t Init    : 1; ///<BIT[4] Init, Indicates whether the SQ is just created
                              ///              and is cleared by the Command Fetcher.
        uint32_t PV      : 1; ///<BIT[5] PRP Valid, The current PRP is  valid in the Queue PRP Table.
        uint32_t QD      : 1; ///<BIT[6] Queue Disable(QD)
        uint32_t Error   : 1; ///<BIT[7] Error, the SQ releated table entry has error.
        uint32_t reserv8 :24; ///<BIT[31:8] Reserved
        uint32_t reservDW1;   ///<BIT[63:32] Reserved
    } b;
} NvmeQueueStatusRegSqEntry_t;

/// @brief NVMe Queue Status Table Register CQ Entry
typedef union
{
    uint64_t all;   // All bits
    struct
    {
        uint32_t QC      : 1; ///<BIT[0] Queue Created, cleared when the CQ is deleted
        uint32_t CT      : 1; ///<BIT[1] Contiguous (CT),
                              ///        Indicates whether the CQ is physically contiguous.
        uint32_t IE      : 1; ///<BIT[2] Interrupt Enable, the CQ's interrupt is enabled.
        uint32_t NPV     : 1; ///<BIT[3] Next PRP Valid
        uint32_t Init    : 1; ///<BIT[4] Init, Indicates whether the CQ is just created or deleted
                              ///              and is cleared by the Status Manager.
        uint32_t PV      : 1; ///<BIT[5] PRP Valid, The current PRP is  valid in the Queue PRP Table.
        uint32_t PH      : 1; ///<BIT[6] Phase, Keeps the posting status of the CQ.
        uint32_t Error   : 1; ///<BIT[7] Error, the CQ releated table entry has error.
        uint32_t reserv8 :24; ///<BIT[31:8] Reserved
        uint32_t reservDW1;   ///<BIT[63:32] Reserved
    } b;
} NvmeQueueStatusRegCqEntry_t;

/// @brief NVMe Queue Status Table Register Entry
typedef struct
{
    NvmeQueueStatusRegSqEntry_t sq;
    NvmeQueueStatusRegCqEntry_t cq;
} NvmeQueueStatusReg_t;

/// @brief NVMe Function ID Table Register Entry
typedef struct
{
    //entry 0
    uint64_t VFN            :16;    ///<BIT[[15:0] Virtual function number
    uint64_t MSIXTS         :16;    ///<BIT[31:16] MSI-X Table Size
    uint64_t PFN            :16;    ///<BIT[47:32] PFN
    uint64_t Rsvd1          : 8;    ///<BIT[55:48]
    uint64_t PID            : 1;    ///<BIT[56] Port identifier
    uint64_t Rsvd2          : 5;    ///<BIT[61:57]
    uint64_t EV             : 1;    ///<BIT[62] Entry valid
    uint64_t VFV            : 1;    ///<BIT[63] Virtual function valid
    //entry 1
    uint64_t MinDU          :21;    ///<BIT[20:0] Minimum data unit
    uint64_t MaxDU          :21;    ///<BIT[41:21] Maximum data unit
    uint64_t CurDU          :21;    ///<BIT[62:42] Current data unit
    uint64_t THEN           : 1;    ///<BIT[63] Throughput enable
} NvmeFunctionIdReg_t;

/// @brief NVMe HMB Controller Table Register Entry
typedef struct
{
    uint64_t HSIZE              :32;
    uint64_t HMBBA              :32;
    uint64_t HMDLEC             :32;
    uint64_t HMDLBA             :32;
} NvmeHmbControllerReg_t;

///  @brief NVMe Namespace Info Namespace Preset
/*typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t Rsvd2                : 3;         ///<BIT [2:0] Reserved.
        uint32_t CD                   : 1;         ///<BIT [3] CQ Posting Disable
        uint32_t Rsvd8                : 8;         ///<BIT [11:4] Reserved.
        uint32_t RM                   : 1;         ///<BIT [12] Read Transfer Method.
        uint32_t Rsvd13               : 1;         ///<BIT [13] Reserved.
        uint32_t WC                   : 1;         ///<BIT [14] Write cache enable.
        uint32_t Rsvd15               : 1;         ///<BIT [15] Reserved.
        uint32_t LBAF                 : 4;         ///<BIT [19:16] LBA Format 1.
        uint32_t MS                   : 1;         ///<BIT [20] Metadata Settings 1.
        uint32_t PI                   : 3;         ///<BIT [23:21] Protection Information 1.
        uint32_t PIL                  : 1;         ///<BIT [24] Protection Information Location 1.
        uint32_t Rsvd31               : 7;         ///<BIT [31:25] Reserved.
    } b;
} NvmeNamespacePreset_t;*/
typedef NvmeHwIoCmdDw0_t NvmeNamespacePreset_t;

/// @brief NVMe Namespace Info Table Register Entry
typedef struct
{
    //entry 0
    uint64_t BLBA;              ///< Base LBA
    //entry 1
    uint64_t NSZE;              ///< Namespace size
    //entry 2
    uint64_t NSPreset   :32;    ///< BIT[31:00] Namespace preset
    uint64_t MDTS       :16;    ///< BIT[47:32] Max data transfer size
    uint64_t Rsvd48     :14;    ///< BIT[61:48] Reserved
    uint64_t WP         : 1;    ///< BIT[62:62] Write protection
    uint64_t EN         : 1;    ///< BIT[63:63] Enable
    //entry 3
    uint64_t Owner;          ///Each bit field indicates which function owns this Namespace
} NvmeNamespaceInfoReg_t;

/// @brief SQ/CQ CAM Table Register Entry
typedef struct
{
    uint64_t FQID               : 8;    ///<BIT[7:0] Function Queue Identifier
    uint64_t Rsvd15             : 8;    ///<BIT[15:8] Reserved
    uint64_t FID                : 7;    ///<BIT[22:16] Function Identifier
    uint64_t Rsvd30             : 8;    ///<BIT[30:23] Reserved
    uint64_t V                  : 1;    ///<BIT[31] Queue Valid
    uint64_t Rsvd63             :32;    ///<BIT[63:32] Reserved
} CamInfoReg_t;

/// @brief IV CAM
typedef struct
{
    uint64_t HIVID              :11;    ///<BIT[10: 0] Host interrupt vector Identifier
    uint64_t Rsvd15             : 5;    ///<BIT[15:11] Reserved
    uint64_t DFID               : 6;    ///<BIT[21:16] Device Function Identifier
    uint64_t Rsvd30             : 9;    ///<BIT[30:22] Reserved
    uint64_t IVV                : 1;    ///<BIT[31] IV Valid
    uint64_t Rsvd63             :32;    ///<BIT[63:32] Reserved
} IvCamInfoReg_t;

/// @brief PMR Time Units
typedef enum
{
    cPmrTimeUnit500ms           = 0,    ///< 0h: 500 milliseconds
    cPmrTimeUnit1min            = 1,    ///< 1h: minutes
    cPmrTimeUnitInvalid
} NvmePmrTimeUnit_t;

/// @brief PMR elasiticity buffer size unit
typedef enum
{
    cPmrSizeUnit1Byte              = 0,   ///< 0h: 1B
    cPmrSizeUnit1KB                = 1,   ///< 1h: 1K
    cPmrSizeUnit1MB                = 2,   ///< 2h: 1M
    cPmrSizeUnit1GB                = 3,   ///< 3h: 1G
    cPmrSizeUnitInvalid                   ///< rsvd
} NvmePmrSizeUnit_t;

/// @brief PMR write throughput unit mode
typedef enum
{
    cPmrWriteThroughputByte        = 0,   ///< 0h: Bytes per second
    cPmrWriteThroughput1KB         = 1,   ///< 1h: 1 KiB / s
    cPmrWriteThroughput1MB         = 2,   ///< 2h: 1 MiB / s
    cPmrWriteThroughput1GB         = 3,   ///< 3h: 1 GiB / s
    cPmrWriteThroughputInvalid            ///< rsvd
} NvmePmrWriteThrUnit_t;

/// @brief PMR health status
typedef enum
{
    cPmrStatusCtrlBaseAddrValid    = 0,
    cPmrStatusCtrlBaseAddrInvalid  = 1
}NvmePmrCbaStatus_t;

/// @brief PMR health status
typedef enum
{
    cPmrHealthStatusNormalOperation    = 0,
    cPmrHealthStatusRestoreError       = 1,
    cPmrHealthStatusReadOnly           = 2,
    cPmrHealthStatusUnreliable         = 3,
    cPmrHealthStatusInvalid
}NvmePmrHealthStatus_t;

/// @brief PMR Ready
typedef enum
{
    cPmrStatusReady       = 0,
    cPmrStatusNotReady    = 1
}NvmePmrReady_t;

/// @brief Doorbell stride size value
typedef enum
{
    cNvmeDoorBellStride4Byte          = 0,    ///< Doorbell stride is 4 Bytes
    cNvmeDoorBellStride8Byte          = 1,    ///< Doorbell stride is 8 Bytes
    cNvmeDoorBellStride16Byte         = 2,    ///< Doorbell stride is 16 Bytes
    cNvmeDoorBellStride32Byte         = 3,    ///< Doorbell stride is 32 Bytes
    cNvmeDoorBellStride64Byte         = 4,    ///< Doorbell stride is 64 Bytes
    cNvmeDoorBellStride128Byte        = 5,    ///< Doorbell stride is 128 Bytes
    cNvmeDoorBellStride256Byte        = 6,    ///< Doorbell stride is 256 Bytes
    cNvmeDoorBellStride512Byte        = 7,    ///< Doorbell stride is 512 Bytes
    cNvmeDoorBellStride1024Byte       = 8,    ///< Doorbell stride is 1 KBytes
    cNvmeDoorBellStride2048Byte       = 9,    ///< Doorbell stride is 2 KBytes
    cNvmeDoorBellStride4096Byte       = 10,   ///< Doorbell stride is 4 KBytes
    cNvmeDoorBellStrideInvalid                ///< Doorbell stride Invalid
} NvmeDoorBellStrideSize_t;

/// @brief Persistent Memory Region Capabilities
typedef struct
{
    uint8_t  timeWait;        ///< minimum amount of time that host software should wait for PMR ready or not ready after PMRCTL.EN is modified
    NvmePmrTimeUnit_t   timeUnit;        ///< Time Units.
} PmrCapConfig_t;

/// @brief PMR Elasticity Buffer Size and Sustained Write Throughput
typedef struct
{
    //Elasticity buffer
    uint32_t           bufferSizeBase;   ///< Indicates the size of the PMR elasticity buffer.
    NvmePmrSizeUnit_t  bufferSizeUnit;

    //Sustained Write Throughput
    uint32_t              sustainedWrThroughput;  ///< Indicates the sustained write throughput of the PMR at the maximum PCIe TLP payload size
    NvmePmrWriteThrUnit_t throughputUnit;       ///< the granularity of the PMR Sustained Write Throughput field
} PmrElasticConfig_t;

/// @brief 0x15420000-0x15000947 : NvmeControllerSram_t MODULE
typedef struct
{
    /// CREG_DIR_ACC_DATA
    /// Control Register Storage Data Structure (0x15500000 - 0x15525ABF)
    NvmeController_t controller[NUMBER_OF_HW_FUNC];             ///< 0x15500000: NVMe Controller Register
    NvmeQueueStatusSram_t queueStatus[NUMBER_OF_HW_QUEUE];      ///< 0x15501320 / 0x15504920: Queue Status Table (SRAM Portion)
    NvmeMsixEntry_t msix[NUMBER_OF_HW_QUEUE];                   ///< 0x15505B60 / 0x15509160: MSI-X Table
    NvmeCmpPrp_t cmdPrp[NUMBER_OF_HW_QUEUE];                    ///< 0x1550A3A0 / 0x1550D9A0: Queue PRP Table (CMD PRP)
    NvmeCurrentPrp_t currentPrp[NUMBER_OF_HW_QUEUE];            ///< 0x1550EBE0 / 0x155121E0: Queue PRP Table (Current PRP)
    uint64_t nextPrp[NUMBER_OF_HW_QUEUE];                       ///< 0x15513420 / 0x15516A20: Queue PRP Table (Next PRP)
    NvmeFunctionIdReg_t fidMapping[NUMBER_OF_HW_FUNC];          ///< 0x15515840 / 0x15518E40: Function ID Mapping Table
    NvmeHmbControllerReg_t hmbCntCnfg[NUMBER_OF_HW_FUNC];       ///< 0x15515A60 / 0x15519660: HMB Controller Configure Table
    NvmeNamespaceInfoReg_t namespaceInfo[NUMBER_OF_HW_NS];      ///< 0x15515C80 / 0x15519E80: Namespace Info Table
    uint64_t ldtTable[NUMBER_OF_HW_QUEUE];                      ///< 0x15518200 / 0x1551D6C0:
    uint64_t msixPba[NUMBER_OF_HW_QUEUE];                       ///< 0x1551A620 / 0x1551FAE0: MSI-X PBA Table (Bit0: Pending)
    NvmeQueueStatusReg_t queueReg[NUMBER_OF_HW_QUEUE];          ///< 0x1551CA40 / 0x15521F00: Queue Status Table (Register Portion)
    CamInfoReg_t  qCam[NUMBER_OF_HW_QUEUE];                     ///< 0x15521280 / 0x15526740: Queue CAM Table
    IvCamInfoReg_t ivCam[NUMBER_OF_HW_QUEUE];                   ///< 0x155236A0 / 0x15528B60: IV CAM Table
} NvmeControllerSram_t;
COMPILE_ASSERT(sizeof(NvmeControllerSram_t) == 0x25AC0, "NvmeControllerSram_t size shall be 0x25AC0");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
// NVME SRAM Access through AXI (0x15400000) or FPP port (0xF5400000)
extern volatile uint32_t rNvmeFwIoCmd[];                ///< 0x15400000 : NVMe FW IO SRAM MODULE
extern volatile uint32_t rNvmeFwAdmCmd[];               ///< 0x15400800 : NVMe FW Admin SRAM MODULE
extern volatile NvmeHwIoCmd_t rNvmeHwIoCmd[];           ///< 0x15401000 : NvmeHwIoCmd_t MODULE
extern volatile NvmeHwAdmCmd_t rNvmeHwAdmCmd[];         ///< 0x15409000 : NvmeHwAdmCmd_t MODULE
extern volatile NvmeHwHmbCmd_t rNvmeHwHmbmCmd[];
extern volatile NvmeHwIoSupp_t rNvmeHwIoSupp[];         ///< 0x1540B000 : NvmeHwIoSupp_t MODULE
extern volatile uint32_t rNvmeMrFifo0[4];               ///< 0x15400F00 : MR FIFO 0
extern volatile uint32_t rNvmeMrFifo1[4];               ///< 0x15400F80 : MR FIFO 1
extern volatile NvmeControllerSram_t rNvmeController;   ///< 0x15500000 : NvmeControllerSram_t MODULE

//-----------------------------------------------------------------------------
//  NVME_BSRM Bitmap SRAM Data structure definitions
//-----------------------------------------------------------------------------
/// @brief NVMe Bitmap Data structure
typedef struct
{
    uint32_t CIABM[NVME_BITMAP_ENTRY_COUNT];    ///< Command Index Available Bitmap
    uint32_t CABM0[NVME_BITMAP_ENTRY_COUNT];    ///< Command Active Bitmap (The CPU shall only update the CABM0)
    uint32_t CABM1[NVME_BITMAP_ENTRY_COUNT];    ///< Command Active Bitmap (The hardware working copy)
    uint32_t CABM1MSK[NVME_BITMAP_ENTRY_COUNT]; ///< Command Active Bitmap (To resolve the fairness issue by the Data Manager)
    uint32_t PRBMW0[NVME_BITMAP_ENTRY_COUNT];   ///< PRP Request Bitmap (For a write command)
    uint32_t PRBMW1[NVME_BITMAP_ENTRY_COUNT];   ///< PRP Request Bitmap (For a write command and a HW working copy)
    uint32_t PRBMR0[NVME_BITMAP_ENTRY_COUNT];   ///< PRP Request Bitmap (For a read command)
    uint32_t PRBMR1[NVME_BITMAP_ENTRY_COUNT];   ///< PRP Request Bitmap (For a read command and a HW working copy)
    uint32_t RDRBM0[NVME_BITMAP_ENTRY_COUNT];   ///< Read Data Ready Bitmap (The backend has transferred any data to the DDR)
    uint32_t RDRBM1[NVME_BITMAP_ENTRY_COUNT];   ///< Read Data Ready Bitmap (The hardware working copy)
    uint32_t RDRBMMSK[NVME_BITMAP_ENTRY_COUNT]; ///< Read Data Ready Bitmap (To resolve the fairness issue by the Data Manager)
    uint32_t DTDBM[NVME_BITMAP_ENTRY_COUNT];    ///< Data Transfer Done Bitmap
    uint32_t BADBM[NVME_BITMAP_ENTRY_COUNT];    ///< Backend Abort Done Bitmap
    uint32_t CCBM[NVME_BITMAP_ENTRY_COUNT];     ///< Command Completion Bitmap
    uint32_t CIRBM[NVME_BITMAP_ENTRY_COUNT];    ///< Command Index Reservation Bitmap Bitmap
    uint32_t ABBM[NVME_BITMAP_ENTRY_COUNT];     ///< Abort Bitmap Bitmap
    uint32_t PIBM[NVME_BITMAP_ENTRY_COUNT];     ///< Port Index Bitmap Bitmap
} NvmeBitmapSramData_t;
COMPILE_ASSERT(sizeof(NvmeBitmapSramData_t) == (17 * 16 * 4), "NvmeBitmapSramData_t size shall be 0x440");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
// NVME SRAM Access through AXI (0x15400000) or FPP port (0xF5400000)
extern volatile NvmeBitmapSramData_t rNvmeBitmap;    ///< 0x1543E000-0x1543E1BF : NvmeBitmapSramData_t MODULE
extern volatile NvmeBitmapSramData_t rNvmeBitmapW1s; ///< 0x1543E400-0x1543E5BF : NvmeBitmapSramData_t MODULE (Write 1 to Set)
extern volatile NvmeBitmapSramData_t rNvmeBitmapW1c; ///< 0x1543E800-0x1543E9BF : NvmeBitmapSramData_t MODULE (Write 1 to Clear)

//-----------------------------------------------------------------------------
//  HWLL SRAM Data structure definitions
//-----------------------------------------------------------------------------

// @brief 0x1843D000 HWLL Link Array
typedef union
{
    uint64_t all;   // All bits
    struct
    {
        uint32_t VALID      : 1;  ///< BIT[00:00] valid
        uint32_t CMD_INDEX  : 9;  ///< BIT[09:01] command index
        uint32_t reserv22   : 22; ///< BIT[31:10] reserved
        uint32_t AU_INDEX   : 16; ///< BIT[47:32] au index
        uint32_t NEXT_PTR   : 8;  ///< BIT[55:48] next ptr
        uint32_t ZL         : 1;  ///< BIT[56:56] ZL
        uint32_t reserv7    : 7;  ///< BIT[63:57] reserved
    } b;
} HwllLinkArray_t;

/// @brief 0x1843C000-0x1843D3FF : NvmeHwllSram_t MODULE
typedef struct
{
    uint32_t hwllHtTable[HWLL_HT_TABLE_COUNT];             ///< 0x1843C000 - 0x1843C7FF: NVMe HWLL HT Table
    uint8_t  reserved800[2048];                            ///< 0x1843C800 - 0x1843CFFF: reserved
    HwllLinkArray_t hwllLinkArray[HWLL_LINK_ARRAY_COUNT];  ///< 0x1843D000 - 0x1843D3FF: NVMe HWLL Link Array
} NvmeHwllSram_t;
COMPILE_ASSERT(sizeof(NvmeHwllSram_t) == 0x1400, "NvmeHwllSram_t size shall be 0x1400");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
// HWLL SRAM Access through AXI (0x1843C000) or FPP port (0xF843C000)
extern volatile NvmeHwllSram_t rNvmeHwllSram;    ///< 0x1843C00-0x1843D3FF : HwllLinkArray_t MODULE

#ifdef __cplusplus
}
#endif
