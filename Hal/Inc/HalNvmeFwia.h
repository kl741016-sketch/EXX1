// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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
/***********************************************************************************
*
* @file HalNvmeFwia.h
*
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
#include "HalFwQueueMgr.h"
#include "NvmeSramData.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define NVME_CMD_FIFO_PHASE_BIT                     (BIT(28))
#define NVME_SQ_ENTRY_SIZE                          (3)
#define NVME_CQ_ENTRY_SIZE                          (1)
#define NVME_ADMIN_CMD_ENTRY_SIZE                   (17)
#define NVME_MAX_NUM_OF_SQ_CQ_PAIR                  (12)
#define NVME_INVALID_CMD_INDEX                      (0xFFFFFFFF)
#define NVME_INVALID_PARAM                          (0xFFFFFFFF)
#define NVME_FWIA_HW_QUEUE_SIZE(entrySize, entryCnt) ((entrySize) * (entryCnt)) //entrySize in DW unit
#define NVME_FWIA_GET_TOTAL_QUEUE_SIZE(realQsize)    ((realQsize) + sizeof(HalFwQueueMgr_t)) //realQsize is Byte unit
#define NVME_FWIA_QUEUE_ALIGN                        (8)
// #define NVME_FWIA_ENTRY_SIZE_IN_DW(type)             (sizeof(type) / 4)
#define NVME_FWIA_ENTRY_SIZE_IN_DW(type)             (sizeof(type) >> 2)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
typedef enum
{
    ///////Locate on Data Processor 0 For IO command////////////
    cNvmeFwiaDp0FwllXferQueue = 0,       /// <IO Data FWLL transfer and done
    cNvmeFwiaDp0HwllXferQueue,           /// <IO Data HWLL transfer and done
    ///////Locate on Data Processor 1 For IO command////////////
    cNvmeFwiaDp1FwllXferQueue,           /// <IO Data FWLL transfer and done
    cNvmeFwiaDp1HwllXferQueue,           /// <IO Data HWLL transfer and done
    ///////Locate on Lut Core For IO command////////////
    cNvmeFwiaBufferFwllXferQueue,           /// <IO Lut FWLL transfer and done
    ///////Locate on QoS/Completion Core For IO command/////////
    cNvmeFwiaQosCompletionQueue,         /// < IO MR/MRD Queue
    cNvmeFwiaQosBeWriteDoneQueue,        /// < Write Cache Off Be Write done Queue

    //////Locate on Protocal core for Trim Command////////////
    cNvmeFwiaTrimFwllXferQueue,             /// <IO Trim Cmd FWLL transfer

    ////////Locate on M7 C0 for Admin Command///////////////////
    cNvmeFwiaAdminXferQueue,             /// <Admin Xfer Queue (program HW_ADMIN_CMD_SRAM, only SQ)
    cNvmeFwiaAdminCompletionQueue,       /// <Admin MR/MRD Queue

    cNvmeFwiaSqCqMaxNumber
} NvmeFwiaQueuePairId_t;
COMPILE_ASSERT(cNvmeFwiaSqCqMaxNumber <= 12, "only 12 FWIA SQ/CQ Pairs");
///@brief Standalone CQ type
typedef enum
{
    cAdminCmdCq = 0,
    cIoCmdCq
} StandaloneCqType_t;

///@brief Hardware Command SRAM Entry Format
typedef enum
{
    cFwiaHwIoCmd    = 0,        ///< Hardware I/O Command Entry
    cFwiaHwAdminCmd = 1,        ///< Hardware Admin Command Entry
    cFwiaHwHmb      = 2,        ///< Hardware Host Memory Buffer Entry
    cFwiaHwIoSupp   = 3,        ///<  I/O Command Supplement Entry
    cFwiaHwCsrmEntryFmtInvalid
} NvmeFwiaHwCsrmEntryFormat_t;

///@brief CQ type
typedef enum
{
    cCqTypeCc = 0,              ///< Command Completion(CC) status
    cCqTypeDtd,                 ///< Data Transfer Done (DTD) status
    cCqTypeMrd,                 ///< Manual Request Done (MRD) status
    cCqTypeInvalid              ///< Invalid type
} CqType_t;

///@brief Bitmap Sram Entry format type, only available for 1333 B0
typedef enum
{
    cFwiaCiabm              = 0x00, ///< Command Index Available Bitmap (CIABM)
    cFwiaCabm0              = 0x01, ///< Command Activate Bitmap 0 (CABM0)
    cFwiaCabm1              = 0x02, ///< Command Activate Bitmap 1 (CABM1)
    cFwiaCabm1Msk           = 0x03, ///< Command Activate Bitmap 1 Mask (CABM1 MSK)
    cFwiaPrbmW0             = 0x04, ///< PRP Request Bitmap for P0 WR CMD (PRBM W0)
    cFwiaPrbmW1             = 0x05, ///< PRP Request Bitmap for P1 WR CMD (PRBM W1)
    cFwiaPrbmR0             = 0x06, ///< PRP Request Bitmap for P0 RD CMD (PRBM R0)
    cFwiaPrbmR1             = 0x07, ///< PRP Request Bitmap for P1 RD CMD (PRBM R1)
    cFwiaRdrbm0             = 0x08, ///< Read Data Ready Bitmap 0 (RDRBM0)
    cFwiaRdrbm1             = 0x09, ///< Read Data Ready Bitmap 1 (RDRBM1)
    cFwiaRdrbm1Msk          = 0x0A, ///< Read Data Ready Bitmap 1 Mask (RDRBM1 MSK)
    cFwiaDtdbm              = 0x0B, ///< Data Transfer Done Bitmap (DTDBM)
    cFwiaBadbm              = 0x0C, ///< Backend Abort Done Bitmap (BADBM)
    cFwiaCcbm               = 0x0D, ///< Command Completion Bitmap (CCBM)
    cFwiaCirbm              = 0x0E, ///< Command Index Reservation Bitmap (CIRBM)
    cFwiaAbbm               = 0x0F, ///< Abort Bitmap (ABBM)
    cFwiaPibm               = 0x10, ///< Port Index Bitmap (PIBM)
    cFwiaBsrmEntryFmtInvalid
} NvmeFwiaBsrmEntryFormat_t;

///@brief SQ entry write to  HW CSRM
typedef struct
{
    union
    {
        uint32_t dw0;
        struct
        {
            uint32_t dwId  :4;   ///< BIT [3:0] This filed indicates the HW CSRM DW address to write the data
            uint32_t cmdId :9;   ///< BIT [12:4] This filed indicates the cmd id
            NvmeFwiaHwCsrmEntryFormat_t format:2;   ///< BIT [14:13] 00:IO cmd; 11 IO SUPP
            uint32_t rsvd0 :1;   ///< BIT [15] Reserved
            uint32_t did   :2;   ///< BIT [17:16] Destination ID: This field indicates which memory target FW wants to write.
            uint32_t rsvd1 :14;  ///< BIT [31:18] Reserved
        };
    };
    uint32_t data;               ///< This field indicates the data to be written to HW CSRM.
    uint32_t dataMask;           ///< This field indicates the data mask for above data field to be written to HW CSRM.
} NvmeFwiaSqCsrmEntry_t;

///@brief SQ entry write to WCA/RCA FIFO DW1, DW2
typedef struct
{
    union
    {
        uint32_t all;
        struct
        {
            uint32_t cmdIdx  :9;    ///< BIT [8:0] This data field indicates the CMD index to be activated
            uint32_t rsvd2   :7;    ///< BIT [15:9]Reserved
            uint32_t did1    :2;    ///< BIT [17:16]Reserved
            uint32_t rsvd3   :14;   ///< BIT [31:18]Reserved
        };
    };
}NvmeFwiaSqWcaRcaDw12_t;

///@brief SQ entry write to WCA/RCA FIFO
typedef struct
{
    union
    {
        uint32_t dw0;
        struct
        {
            uint32_t cmdIdx :9;    ///< BIT [8:0] Command index
            uint32_t rsvd0  :7;    ///< BIT [15:9] Reserved
            uint32_t did    :2;    ///< BIT [17:16] Destination ID: This field indicates which memory target FW wants to write.
            uint32_t rsvd1  :12;   ///< BIT [29:18] Reserved
            uint32_t dw1v   :1;    ///< BIT [30] This data field indicates DW1 is valid
            uint32_t dw2v   :1;    ///< BIT [31] This data field indicates DW2 is valid
        };
    };
    NvmeFwiaSqWcaRcaDw12_t dw[2];  ///< DW1, DW2
} NvmeFwiaSqWcaRcaEntry_t;
COMPILE_ASSERT(sizeof(NvmeFwiaSqWcaRcaEntry_t) == (3 * 4), "sizeof(NvmeFwiaSqWcaRcaEntry_t) shall be (3*4) byte size");

///@brief SQ entry write to MR FIFO
typedef struct
{
    union
    {
        uint32_t dw0;
        struct
        {
            uint32_t rsvd0 :16;   ///< BIT [15:0] Reserved
            uint32_t did   :2;    ///< BIT [17:16] Destination ID: This field indicates which memory target FW wants to write.
            uint32_t rsvd1 :14;   ///< BIT [31:18] Reserved
        };
    };
    uint32_t data0;               ///< This field indicates the data to be written to MR FIFO. It should be DW0 or DW2 of MR data structure defined in CSRM
    uint32_t data1;               ///< This field indicates the data to be written to MR FIFO. It should be DW1 or DW3 of MR data structure defined in CSRM
} NvmeFwiaSqMrEntry_t;
COMPILE_ASSERT(sizeof(NvmeFwiaSqMrEntry_t) == (3 * 4), "sizeof(NvmeFwiaSqMrEntry_t) shall be (3*4) byte size");

/// @bref Nvme Fwia Destination ID, indicate which memory target FW wants to write
typedef enum
{
    cHwCsrm  = 0,    ///< 0 : Write to HW CSRM
    cWcaFifo = 1,    ///< 1 : Write to WCA FIFO
    cRcaFifo = 2,    ///< 2 : Write to RCA FIFO
    cMrFifo  = 3,    ///< 3 : Write to MR FIFO
    cBsrmW1s = 5,    ///< 5 : Write to Bitmap SRAM (W1S), only available for 1333 B0
    cBsrmW1c = 6,    ///< 6 : Write to Bitmap SRAM (W1C), only available for 1333 B0
    cDidInvalid
} NvmeFwiaSqDid_t;


///@brief SQ Entry Data Structure of Bitmap Sram, only available for 1333 B0
typedef struct
{
    union
    {
        uint32_t dw0;
        struct
        {
            uint32_t        dwId  : 4;    ///< BIT[03:00] This field specifies the Dword offset within the targeted Bitmap SRAM Entry.
            NvmeFwiaBsrmEntryFormat_t format : 5;    ///< BIT[08:04] This field specifies the format of the targeted Bitmap SRAM Entry.
            uint32_t        rsvd0 : 7;    ///< BIT[15:09] Reserved
            NvmeFwiaSqDid_t did   : 3;    ///< BIT[18:16] This field specifies the destination hardware component.
            uint32_t        rsvd1 :13;    ///< BIT[31:19] Reserved
        };
    };
    uint32_t data0;                  ///< This field specifies the write data. When DID field of Dword0 is 5h, this field is write-1-set; When DID field of Dword0 is 6h, this field is write-1-clear.
    uint32_t rsvd2;                  ///< Reserved
} NvmeFwiaSqBsrmEntry_t;
COMPILE_ASSERT(sizeof(NvmeFwiaSqBsrmEntry_t) == (3 * 4), "sizeof(NvmeFwiaSqBsrmEntry_t) shall be (3*4) byte size");

///@brief SQ Entry Data Structure of SQ/CQ Pair
typedef union
{
    NvmeFwiaSqCsrmEntry_t csrmEntry;   ///< SQ entry write to  HW CSRM
    NvmeFwiaSqWcaRcaEntry_t wrcaEntry; ///< SQ entry write to WCA/RCA FIFO
    NvmeFwiaSqMrEntry_t mrEntry;       ///< SQ entry write to MR FIFO
    NvmeFwiaSqBsrmEntry_t bsrmEntry;   ///< SQ entry write to BSRM
} NvmeFwiaSqEntry_t;
COMPILE_ASSERT(sizeof(NvmeFwiaSqEntry_t) == (3 * 4), "sizeof(NvmeFwiaSqEntry_t) shall be (3*4) byte size");

///@brief CMD completion/Data transfer done status entry
typedef struct
{
    union
    {
        uint32_t all;
        struct
        {
            uint32_t cmdIdx   :9;   ///< BIT [8:0] it indicates the CMD with this CMD index is complete
            uint32_t timeStamp:19;  ///< BIT [27:9] valid when the type is DTD otherwise its reserved
            uint32_t p        :1;   ///< BIT [28] Phase Bit
            uint32_t b        :1;   ///< BIT [29]When B = 1'b1, it indicated this is a broadcast CQ
            CqType_t tp       :2;   ///< BIT [31:30] This field indicates the status type of CQ
        };
    };
} NvmeFwiaCqCcDtdEntry_t;
COMPILE_ASSERT(sizeof(NvmeFwiaCqCcDtdEntry_t) == (4), "sizeof(NvmeFwiaCqCcDtdEntry_t) shall be 4 byte size");

///@brief Manual request done status entry
typedef struct
{
    union
    {
        uint32_t all;
        struct
        {
            uint32_t reqIdx  :5;   ///< BIT [4:0] It indicates the MR with this MR request index is done
            uint32_t rsvd0   :23;  ///< BIT [27:5] Reserved
            uint32_t p       :1;   ///< BIT [28]Phase Bit
            uint32_t b       :1;   ///< BIT [29]When B = 1'b1, it indicated this is a broadcast CQ
            CqType_t tp      :2;   ///< BIT [31:30]This field indicates the status type of CQ
        };
    };
} NvmeFwiaCqMrdEntry_t;
COMPILE_ASSERT(sizeof(NvmeFwiaCqMrdEntry_t) == (4), "sizeof(NvmeFwiaCqMrdEntry_t) shall be 4 byte size");

///@brief SSD MODE Read/Write CMD
typedef struct
{
    NvmeFwiaSqCsrmEntry_t dw1;
    NvmeFwiaSqWcaRcaEntry_t rcaWca;
} NvmeFwiaFwllXferEntry_t;
COMPILE_ASSERT(sizeof(NvmeFwiaFwllXferEntry_t) == (6 * 4), "NvmeFwiaFwllXferEntry_t size shall be 0x18");

///@brief IDS MODE Read CMD
typedef struct
{
    NvmeFwiaSqWcaRcaEntry_t rca;
} NvmeFwiaHwllXferEntry_t;
COMPILE_ASSERT(sizeof(NvmeFwiaHwllXferEntry_t) == (3 * 4), "NvmeFwiaHwllXferEntry_t size shall be 0x0C");

///@brief Manual Request CMD
typedef struct
{
    NvmeFwiaSqMrEntry_t entry[2];
} NvmeFwiaMrEntry_t;
COMPILE_ASSERT(sizeof(NvmeFwiaMrEntry_t) == (6 * 4), "NvmeFwiaMrEntry_t size shall be 0x18");

///@brief BE Write Done MODE Post CQ
typedef struct
{
    NvmeFwiaSqCsrmEntry_t dw0;
}NvmeFwiaBeWrDoneEntry_t;

///@Brief Nvme Bitmap Sram Access, only available for 1333 B0
typedef struct
{
    NvmeFwiaSqBsrmEntry_t nvmeBsrm;
} NvmeFwiaBsrmEntry_t;

/// The HW provides Legacy mode and CQ mode for FW Admin and IO CMDs
/// In Legacy mode FW pop cmd from FIFO; In CQ mode, FW pop cmd from buffer.
/// The command data structure of the two modes is slightly different
/// DW0 in FW FIFO entry is reordered as the last DW in FW Buf entry.Bit25 (RSVD bit) of DW0 in FW FIFO entry is used as phase bit in FW Buf entry
/// DW1 ~ N in FW FIFO entry is reordered as DW0 ~ (N-1) in FW Buf entry and the content is not changed
/// FW provide a unify common FW CMD structure(Buf entry) to upper layer

/// @brief NVMe Command SRAM ADM CMD DW0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        ///< DW0
        uint32_t FQID       :12;    ///<BIT [11:0] Submission Queue Identifier
        uint32_t FID        : 9;    ///<BIT [20:12] Function Identifier
        uint32_t reserv21   : 1;    ///<BIT [21] Reserved
        uint32_t PID        : 1;    ///<BIT [22] Port Identifier
        uint32_t reserv23   : 2;    ///<BIT [24:23] Reserved
        uint32_t phaseBit   : 1;    ///<BIT [25] Phase Bit
        uint32_t reserv26   : 6;    ///<BIT [31:26] Reserved
    } b;
} NvmeCqFwAdmCmdDw0_t;
COMPILE_ASSERT(sizeof(NvmeCqFwAdmCmdDw0_t) == (4), "NvmeCqFwAdmCmdDw0_t size shall be 0x4");

typedef NvmeCqFwAdmCmdDw0_t NvmeFwAdmCmdDw0_t;

/// @brief NVMe CQ Command SRAM ADM CMD
/// DW0 in FW_ACMD FIFO entry is reordered as the last DW (which is DW16) in FW_ACMD_Buf entry
/// DW1 ~ 16 in FW_ACMD FIFO entry is reordered as DW0 ~ 15 in FW_ACMD_Buf entry  and the content is not changed
typedef struct
{
    ///< DW0~15
    uint32_t ADW[16];             ///< NVMe Admin Command Space (ADW 0~15)

    ///< DW16
    NvmeCqFwAdmCmdDw0_t DW0;     ///< NVMe FW Admin Command DW0

} NvmeFwiaFwAdmCmdEntry_t;
COMPILE_ASSERT(sizeof(NvmeFwiaFwAdmCmdEntry_t) == (17 * 4), "NvmeFwiaFwAdmCmdEntry_t size shall be 0x44");

typedef NvmeFwiaFwAdmCmdEntry_t NvmeFwAdmCmd_t;

/// @brief NVMe CQ FW IO CMD DW0(MODE 0, primary format 5DWs)
typedef union
{
    uint32_t all;       ///< all flags
    struct
    {
        uint32_t OPC        :8;     ///<BIT [7:0] Opcode
        uint32_t FUSE       :2;     ///<BIT [9:8] Fused Operation (00=normal, 01=fused 1st command, 10=fused last command, 11=reserved)
        uint32_t PRIORITY   :2;     ///<BIT [11:10] The priority service class
        uint32_t reserved12 :4;     ///<BIT [15:12] Reserved
        uint32_t CID        :9;     ///<BIT [24:16] Command Identifier
        uint32_t phaseBit   :1;     ///<BIT [25] Phase Bit
        uint32_t reserved26 :6;     ///<BIT [31:26] Reserved
    };
} NvmeCqFwIoCmdMode0Dw0_t;
COMPILE_ASSERT(sizeof(NvmeCqFwIoCmdMode0Dw0_t) == (4), "NvmeCqFwIoCmdMode0Dw0_t size shall be 4");

/// @brief NVMe FW IO CMD DW1(MODE 0, primary format 5DWs)
typedef union
{
    uint32_t all;       ///< all flags
    struct
    {
        uint32_t FQID       :12;    ///<BIT [11:0] Submission Queue Identifier
        uint32_t FID        :9;     ///<BIT [20:12] Function Identifier
        uint32_t reserved21 :1;     ///<BIT [21] Reserved
        uint32_t PID        :1;     ///<BIT [22] Port Identifier
        uint32_t reserved23 :3;     ///<BIT [25:23] Reserved
        uint32_t EA         :1;     ///<BIT [26] Command AES Range Check Error Status
        uint32_t EC         :1;     ///<BIT [27] Command Structure Check Status
        uint32_t PSDT       :2;     ///<BIT [29:28] Reserved
        uint32_t CT         :2;     ///<BIT [31:30] Command Type
    };
} NvmeFifoFwIoCmdMode0Dw1_t;
COMPILE_ASSERT(sizeof(NvmeFifoFwIoCmdMode0Dw1_t) == (4), "NvmeFifoFwIoCmdMode0Dw1_t size shall be 4");

/// @brief NVMe FW IO CMD DW4(MODE 0, primary format 5DWs)
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t NLB        :16;    ///<BIT [15:0] Number of Logical Block
        uint32_t DATM       : 8;    ///<BIT [23:16] Dataset Management
        uint32_t reserv24   : 2;    ///<BIT [25:24] Reserved
        uint32_t PRINFO     : 4;    ///<BIT [29:26] Protection Information Field
        uint32_t FUA        : 1;    ///<BIT [30] Force Unit Access
        uint32_t LR         : 1;    ///<BIT [31] Limited Retry
    };
} NvmeFifoFwIoCmdMode0Dw4_t;
COMPILE_ASSERT(sizeof(NvmeFifoFwIoCmdMode0Dw4_t) == (4), "NvmeFifoFwIoCmdMode0Dw4_t size shall be 4");

/// @brief consistent completion latency FW IO CMD (format 8DWs)
typedef struct
{
    NvmeFifoFwIoCmdMode0Dw1_t DW1;
    uint32_t LAST_DB_TIME;  //the timestamp of submission queue doorbell.
    uint16_t SQ_CMD_CNT;    //the number of commands in the submission queue at the time when the command is fetched by the command fetcher. For subsequent commands that are fetched as part of a batch, the value of the count will be set to 1FFFFh.
    uint16_t RESERVED;
    uint32_t CMD_FETCH_TIME; //the timestamp of command fetcher at the time of fetching the commands.
    ///<    DW2 & DW3
    uint32_t SLBA_LO_CDW10;             ///<    SLBA Low DW or CDW10
    uint32_t SLBA_HI_CDW11;             ///<    SLBA High DW or CDW11
    NvmeFifoFwIoCmdMode0Dw4_t DW4;
    NvmeCqFwIoCmdMode0Dw0_t   DW0;
} NvmeFwIoCmdFmtConsistentCmplDWs_t;
COMPILE_ASSERT(sizeof(NvmeFwIoCmdFmtConsistentCmplDWs_t) == (8 * 4), "NvmeFwIoCmdFmtConsistentCmplDWs_t size shall be 8*4");


// @brief NVMe FW IO CMD DW12(MODE 1, primary format 17DWs)
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t NLB        :16;    ///<BIT [15:0] Number of Logical Block
        uint32_t rsvd16     : 4;    ///<BIT [19:16] Reserved
        uint32_t DTYPE      : 4;    ///<BIT [23:20] Directive Type
        uint32_t rsvd24     : 2;    ///<BIT [25:24] Reserved
        uint32_t PRINFO     : 4;    ///<BIT [29:26] Protection Information Field
        uint32_t FUA        : 1;    ///<BIT [30] Force Unit Access
        uint32_t LR         : 1;    ///<BIT [31] Limited Retry
    };
} NvmeFifoFwIoCmdMode1Dw12_t;
COMPILE_ASSERT(sizeof(NvmeFifoFwIoCmdMode1Dw12_t) == (4), "NvmeFifoFwIoCmdMode1Dw12_t size shall be 4");

typedef union
{
	 uint8_t DSM;	///<BIT [7:0] Dataset Management
	 struct
	 {
		 uint8_t Access_Freq    : 4;
		 uint8_t Access_Latency : 2;
		 uint8_t Seq_Req        : 1;
		 uint8_t Incompressible : 1;
         };
}NvmeDatasetManagement_DW13;

// @brief NVMe FW IO CMD DW13(MODE 1, primary format 17DWs)
typedef union
{
    uint32_t all;
    struct
    {
        NvmeDatasetManagement_DW13 DSM;
        uint32_t rsvd8    : 8;    ///<BIT [15:8] Reserved
        uint32_t DSPEC  : 16; ///<BIT [31:16] Directive specific
    };
} NvmeFifoFwIoCmdMode1Dw13_t;
COMPILE_ASSERT(sizeof(NvmeFifoFwIoCmdMode1Dw13_t) == (4), "NvmeFifoFwIoCmdMode1Dw13_t size shall be 4");


typedef union
{
    uint32_t all;
    struct
    {
        uint32_t ELBAT   : 16;    ///<BIT [15:0]  Expected Logical Block Application Tag Mask
        uint32_t ELBATM  : 16;    ///<BIT [31:16] Expected Logical Block Application Tag
    };
} NvmeFifoFwIoCmdMode1Dw15_t;
COMPILE_ASSERT(sizeof(NvmeFifoFwIoCmdMode1Dw15_t) == (4), "NvmeFifoFwIoCmdMode1Dw13_t size shall be 4");

/// @brief NVMe CQ FW IO CMD (MODE 0, primary format 5DWs)
/// DW0 in FW_IO_CMD FIFO entry is reordered as the last DW (which is DW N) in FW_IO_CMD_Buf entry
/// DW1 ~ N in FW_IO_CMD FIFO entry is reordered as DW0 ~ (N-1) in FW_IO_CMD_Buf entry and the content is not changed
typedef struct
{
    NvmeFifoFwIoCmdMode0Dw1_t DW1;
    ///<    DW2 & DW3
    uint32_t SLBA_LO_CDW10;             ///<    SLBA Low DW or CDW10
    uint32_t SLBA_HI_CDW11;             ///<    SLBA High DW or CDW11
    NvmeFifoFwIoCmdMode0Dw4_t DW4;
    NvmeCqFwIoCmdMode0Dw0_t   DW0;
} NvmeFwIoCmdFmt5DWs_t;
COMPILE_ASSERT(sizeof(NvmeFwIoCmdFmt5DWs_t) == (5 * 4), "NvmeFwIoCmdFmt5DWs_t size shall be 5*4");

/// @brief NVMe FW IO CMD DW0(MODE 1, primary format 17DWs)
typedef union
{
    uint32_t all;       ///< all flags
    struct
    {
        uint32_t FQID       :12;    ///<BIT [11:0] Submission Queue Identifier
        uint32_t FID        :9;     ///<BIT [20:12] Function Identifier
        uint32_t reserved21 :1;     ///<BIT [21] Reserved
        uint32_t PID        :1;     ///<BIT [22] Port Identifier
        uint32_t reserved23 :2;     ///<BIT [24:23] Reserved
        uint32_t phaseBit   :1;     ///<BIT [25] Phase Bit
        uint32_t EA         :1;     ///<BIT [26] Command AES Range Check Error Status
        uint32_t EC         :1;     ///<BIT [27] Command Structure Check Status
        uint32_t reserved28 :2;     ///<BIT [29:28] Reserved
        uint32_t CT         :2;     ///<BIT [31:30] Command Type
    };
} NvmeCqFwIoCmdMode1Dw0_t;
COMPILE_ASSERT(sizeof(NvmeCqFwIoCmdMode1Dw0_t) == (4), "NvmeCqFwIoCmdMode1Dw0_t size shall be 4");

/// @brief NVMe FW IO CMD (MODE 1)
/// DW0 in FW_IO_CMD FIFO entry is reordered as the last DW (which is DW N) in FW_IO_CMD_Buf entry
/// DW1 – N in FW_IO_CMD FIFO entry is reordered as DW0 – (N-1) in FW_IO_CMD_Buf entry and the content is not changed
typedef struct
{
    ///< DW0~15
    uint32_t IODW[16];          ///<    NVMe I/O Command Space (IODW 0~15)

    NvmeCqFwIoCmdMode1Dw0_t DW0;

} NvmeFwIoCmdFmt17DWs_t;
COMPILE_ASSERT(sizeof(NvmeFwIoCmdFmt17DWs_t) == (17 * 4), "NvmeFwIoCmdFmt17DWs_t size shall be 0x44");

/// @brief NVMe queue Error Message
typedef union
{
    uint64_t all;       ///< All 64 bits
//    uint32_t dw[2];     ///< Access to each dwords
//    TODO: need to add the error message details after the info is ready
//    struct
//    {
//        //the error message
//    } b;
} QueueErrorMsg_t;
COMPILE_ASSERT(sizeof(QueueErrorMsg_t) == (2 * 4), "QueueErrorMsg_t size shall be 8");

/***********************************************************************************
* *                                                                                *
* Exported variable reference                                                      *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

#define DTD_CMD_SIZE                (sizeof(NvmeFwiaCqCcDtdEntry_t) / 4)


// void* HalNvme_FwiaPopCqEntry(HalFwQueueMgr_t *pCqInfo)
#define FWIA_POP_CQ_ENTRY(CQ_PTR, ENTRY_SIZE) \
({ \
    uint32_t wrPointer = (CQ_PTR->cq.enPtrPost) ? CQ_PTR->cq.ptrPost0.wrPtr : *(CQ_PTR->cq.noPtrPost.pHwWrPtr); \
    void* pEntry = NULL; \
    if (CQ_PTR->cq.fwRdPtr != wrPointer) \
    { \
        pEntry = (void *)((uint32_t)CQ_PTR + sizeof(HalFwQueueMgr_t) + CQ_PTR->cq.fwRdPtr * sizeof(uint32_t)); \
        if ((CQ_PTR->cq.fwRdPtr + ENTRY_SIZE) >= CQ_PTR->cq.queueSize) \
        { \
            CQ_PTR->cq.fwRdPtr = (CQ_PTR->cq.fwRdPtr + ENTRY_SIZE) - CQ_PTR->cq.queueSize; \
        } \
        else \
        { \
            CQ_PTR->cq.fwRdPtr = (CQ_PTR->cq.fwRdPtr + ENTRY_SIZE); \
        } \
    } \
    pEntry; \
})

// uint32_t HalNvme_FwiaUpdateCqReadPointer(HalFwQueueMgr_t *pQueueInfo, uint32_t dwCnt)
#define HALNVME_FWIA_UPDT_CQ_RPTR(CQ_PTR, DW_COUNT) \
({ \
    if ((CQ_PTR->cq.hwRdPtr + (DW_COUNT)) >= CQ_PTR->cq.queueSize) \
    { \
        CQ_PTR->cq.hwRdPtr = (CQ_PTR->cq.hwRdPtr + (DW_COUNT)) - CQ_PTR->cq.queueSize; \
    } \
    else \
    { \
        CQ_PTR->cq.hwRdPtr = (CQ_PTR->cq.hwRdPtr + (DW_COUNT)); \
    } \
    *(CQ_PTR->cq.pHwRdPtr) = CQ_PTR->cq.hwRdPtr; \
    CQ_PTR->cq.hwRdPtr; \
})

#define HALLNVME_FWIA_NEXT_ENTRY(IPC_INFO, IPC_TYPE, ENTRY, CMD_DWSIZE) \
    IPC_INFO.bufLen0 -= CMD_DWSIZE;                                     \
    if (IPC_INFO.bufLen0 == 0)                                          \
    {                                                                   \
        IPC_INFO.bufLen0 = IPC_INFO.bufLen1;                            \
        ENTRY = (IPC_TYPE *)IPC_INFO.pBufAddr1;                         \
    }                                                                   \
    else                                                                \
    {                                                                   \
        ENTRY++;                                                        \
    }

// NvmeFwiaSqEntry_t * HalNvme_FwiaRequestSqEntry(HalFwQueueMgr_t *pSqInfo, uint32_t entrySize)
#define HALNVME_FWIA_REQ_SQ_ENTRY(SQINFO, ENTRY_SIZE) \
({ \
    uint32_t rdPointer = (SQINFO->sq.enPtrPost)? SQINFO->sq.ptrPost0.rdPtr : *(SQINFO->sq.noPtrPost.pHwRdPtr); \
    uint32_t targetPtr; \
    NvmeFwiaSqEntry_t* pEntry = NULL; \
    if (!(((SQINFO->sq.fwWrPtr < rdPointer) && ((SQINFO->sq.fwWrPtr + ENTRY_SIZE) >= rdPointer)) || ((rdPointer == 0) && ((SQINFO->sq.fwWrPtr + ENTRY_SIZE) >= SQINFO->sq.queueSize)))) \
    { \
        pEntry = (NvmeFwiaSqEntry_t *)((uint32_t)SQINFO + sizeof(HalFwQueueMgr_t) + (SQINFO->sq.fwWrPtr << 2)); \
        targetPtr = (SQINFO->sq.fwWrPtr + ENTRY_SIZE); \
        if (targetPtr >= SQINFO->sq.queueSize) \
        { \
            targetPtr -= SQINFO->sq.queueSize; \
        } \
        SQINFO->sq.fwWrPtr = targetPtr; \
    } \
    pEntry; \
})

// uint32_t HalNvme_FwiaUpdateSqWritePointer(HalFwQueueMgr_t *pQueueInfo, uint32_t dwCnt)
#define HALNVME_FWIA_UPDT_SQ_WRPTR(QMGR, DW_COUNT) \
({ \
    HalCpu_InsertDataMemoryBarrier(); \
    if ((QMGR->sq.hwWrPtr + DW_COUNT) >= QMGR->sq.queueSize) \
    { \
        QMGR->sq.hwWrPtr = (QMGR->sq.hwWrPtr + DW_COUNT) - QMGR->sq.queueSize; \
    } \
    else \
    { \
        QMGR->sq.hwWrPtr = (QMGR->sq.hwWrPtr + DW_COUNT); \
    } \
    *(QMGR->sq.pHwWrPtr) = QMGR->sq.hwWrPtr; \
    QMGR->sq.hwWrPtr; \
})

//-----------------------------------------------------------------------------
/**
    @brief Enable FW Interaction Accelerator

    @param[in]  enable          true:enable; false:disable

    @return    none
**/
//-----------------------------------------------------------------------------
void HalNvme_FwiaEnable(bool enable);

void HalNvme_FwiaSqEnable(uint32_t sqIndex, bool enable);
bool HalNvme_CheckFwiaSqEnable(uint32_t sqIndex);
//-----------------------------------------------------------------------------
/**
    @brief Configure all SQ pointer posting.This is the configuration for all SQs
         12 SQ/CQ pair share the same coalescing thresholds for posting feature

    @param[in]  enable          true: Enable pointer posting; false:disable pointer posting
    @param[in]  entryThreshold  This field specifies the entry threshold of the Pointer Posting feature. This is a 0's based value
    @param[in]  timeThreshold   This field specifies the time threshold of the Pointer Posting feature. This is a 0's based value

    @return    none
**/
//-----------------------------------------------------------------------------
void HalNvme_FwiaConfigureAllSqPointerPosting(bool enable, uint32_t entryThreshold, uint32_t timeThreshold);

//-----------------------------------------------------------------------------
/**
    @brief Configure all CQ pointer posting.This is the configuration for all CQs

    @param[in]  enable          true: Enable pointer posting; false:disable pointer posting
    @param[in]  entryThreshold  This field specifies the entry threshold of the Pointer Posting feature. This is a 0's based value
    @param[in]  timeThreshold   This field specifies the time threshold of the Pointer Posting feature. This is a 0's based value

    @return    none
**/
//-----------------------------------------------------------------------------
void HalNvme_FwiaConfigureAllCqPointerPosting(bool enable, uint32_t entryThreshold, uint32_t timeThreshold);

//-----------------------------------------------------------------------------
/**
    @brief Configure CQ interrupt threshold.This is the configuration for all CQs

    @param[in]  enable          CQ Interrupt Enable. true:enable; false:disable
    @param[in]  entryThreshold  This field specifies the entry threshold for triggering the interrupt. This is a 0's based value
    @param[in]  timeThreshold   This field specifies the time threshold for triggering the interrupt. This is a 0's based value

    @return    none
**/
//-----------------------------------------------------------------------------
void HalNvme_FwiaConfigureAllCqIntrThreshold(bool enable, uint32_t entryThreshold, uint32_t timeThreshold);

//-----------------------------------------------------------------------------
/**
    @brief Configure SQ fetch threshold.This is the configuration for all SQs

    @param[in]  fetchThreshold  SQ fetching threshold in unit of DWs. This is a 0's based value.
                                When the valid DW entries in SQ internal buf is less than or equal to the threshold
                                SQ fetching will be trigggered if TCM SQ is not empty

    @return    none
**/
//-----------------------------------------------------------------------------
void HalNvme_FwiaConfigureAllSqFetchThreshold(uint32_t fetchThreshold);

//-----------------------------------------------------------------------------
/**
    @brief Init the specified SQ of SQ/CQ pair
      Since all the SQs share the same configure of the pointer posting feature,
      The caller should make sure first use HalNvme_FwiaConfigureAllSqPointerPosting to config the pointer posting once
      then call this API to init the specified SQ

    @param[in]  sqIndex         SQ Index. (0 to 11)
    @param[in]  sqSize          SQ Size.1's based; in unit of DWs. Make sure its multiples of 3DWs. HW not support wrap-around condition
                                caller must make sure allocate the buffer size = queue size + queue mgr size. Use HalNvme_FwiaCalcQueueSize to calc the queue size
    @param[in]  entrySize       The entry size is sizeof the specified entry / 4. In unit of DWs.The specified entry include NvmeFwiaFwllXferEntry_t, NvmeFwiaHwllXferEntry_t and NvmeFwiaMrEntry_t
                                eg: entrySize = sizeof(NvmeFwiaFwllXferEntry_t) / 4;
    @param[out]  pSqInfo        Pointer to FW SQ information. HAL will convert it to AXI address when set to HW.

    @return     Error code      cEcNoError: No Error
                                cEcInvalidParameter: pSqInfo == NULL
                                cEcOutOfRange: queue index out of range
                                cEcNotAligned: real queue buffer not entry size aligned or not DW aligned
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_FwiaInitSq(uint32_t sqIndex, uint32_t sqSize, uint32_t entrySize, HalFwQueueMgr_t *pSqInfo);

//-----------------------------------------------------------------------------
/**
    @brief Init the specified CQ of SQ/CQ pairs
      Since all the CQ of SQ/CQ pairs share the same configure of the pointer posting feature,
      The caller should make sure first use HalNvme_FwiaConfigureAllCqPointerPosting to config the pointer posting once
      then call this API to init the specified CQ of SQ/CQ pairs

    @param[in]  cqIndex         CQ Index. (0 to 11)
    @param[in]  cqSize          CQ Size.1's based; in unit of DWs
                                caller must make sure allocate the buffer size = queue size + queue mgr size
    @param[out]  pCqInfo        Pointer to FW CQ information. HAL will convert it to AXI address when set to HW.

    @return     Error code      cEcNoError: No Error
                                cEcInvalidParameter: pCqInfo == NULL
                                cEcOutOfRange: queue index out of range
                                cEcNotAligned: real queue buffer not DW aligned
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_FwiaInitCq(uint32_t cqIndex, uint32_t cqSize, HalFwQueueMgr_t *pCqInfo);

//-----------------------------------------------------------------------------
/**
    @brief Init the Standalone command CQ(Admin Cmd CQ or IO Cmd CQ)

    @param[in]  cqType              Standalone cq type(admin cmd cq or io cmd cq)
    @param[in]  queueSize           CMD CQ Size.1's based; in unit of DWs. Make sure its multiples of entry size. HW not support wrap-around within entry
                                    caller must make sure allocate the buffer size = queue size + queue mgr size
    @param[out]  pQueueInfo         Pointer to CQ information. HAL will convert it to AXI address when set to HW.
    @param[in]  entrySize           Entry size. in unit of DWs. For admin cq,it's 17DWs; For io cq, it's depend on the cmd mode
    @param[in]  ppEnable            Pointer Posting Enable. true:enable; false:disable
    @param[in]  entryThreshold      This field specifies the entry threshold of the Pointer Posting feature. This is a 0's based value
    @param[in]  timeThreshold       This field specifies the time threshold of the Pointer Posting feature. This is a 0's based value
    @param[in]  intrEnable          Interrupt Enable. true:enable; false:disable
    @param[in]  intrEntryThreshold  This field specifies the entry threshold for triggering the interrupt. This is a 0's based value
    @param[in]  intrTimeThreshold   This field specifies the time threshold for triggering the interrupt. This is a 0's based value

    @return     Error code          cEcNoError: No Error
                                    cEcInvalidParameter: pQueueInfo == NULL
                                    cEcNotAligned: real queue buffer not entry size aligned or not DW aligned
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_FwiaInitStandaloneCq(StandaloneCqType_t cqType, uint32_t queueSize, HalFwQueueMgr_t *pQueueInfo, uint32_t entrySize,
                                     bool ppEnable, uint32_t entryThreshold, uint32_t timeThreshold,
                                     bool intrEnable, uint32_t intrEntryThreshold, uint32_t intrTimeThreshold, uint32_t bootMode);

//-----------------------------------------------------------------------------
/**
    @brief Get a valid entry of the specified SQ of SQ/CQ pair

    @param[in]  pSqInfo         SQ information.
    @param[in]  entrySize       The entry size is sizeof the specified entry / 4. In unit of DWs.The specified entry include NvmeFwiaFwllXferEntry_t, NvmeFwiaHwllXferEntry_t and NvmeFwiaMrEntry_t
                                eg: entrySize = sizeof(NvmeFwiaFwllXferEntry_t) / 4;

    @return                     The pointer to the entry address.Null if no valid entry
**/
//-----------------------------------------------------------------------------
NvmeFwiaSqEntry_t * HalNvme_FwiaRequestSqEntry(HalFwQueueMgr_t *pSqInfo, uint32_t entrySize);

//-----------------------------------------------------------------------------
/**
    @brief Get specified number of entry of the specified SQ of SQ/CQ pair
      When get multi entry, after process, caller should also increase multi write pointer

    @param[in]  pSqInfo         SQ information.
    @param[in]  entrySize       The entry size is sizeof the specified entry / 4. In unit of DWs.The specified entry include NvmeFwiaFwllXferEntry_t, NvmeFwiaHwllXferEntry_t and NvmeFwiaMrEntry_t
                                eg: entrySize = sizeof(NvmeFwiaFwllXferEntry_t) / 4;
    @param[in]  entryCnt        The entry count
    @param[out] pAvailInfo      output informations: buffer address and length(entry count)

    @return                     total available DW count of entries
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaRequestSqEntries(HalFwQueueMgr_t *pSqInfo, uint32_t entrySize, uint32_t entryCnt, HalFwAvailBufAddr_t* pAvailInfo);
void HalNvme_FwiaAbortSqEntries(HalFwQueueMgr_t *pSqInfo, uint32_t reqSize);
NvmeFwiaSqEntry_t *HalNvme_FwiaAbortSqEntry(HalFwQueueMgr_t *pSqInfo, uint32_t entrySize);
//-----------------------------------------------------------------------------
/**
    @brief Get a valid entry of the specified CQ

    @param[in]  pCqInfo         CQ information.

    @return                     The pointer to the entry address. Null if no valid entry
**/
//-----------------------------------------------------------------------------
void* HalNvme_FwiaPopCqEntry(HalFwQueueMgr_t *pCqInfo);

//-----------------------------------------------------------------------------
/**
    @brief Pop all valid entry of the specified CQ
         When pop multi entry, after process, caller should also increase related read pointer

    @param[in]  pCqInfo         CQ information
    @param[out] pAvailInfo      output informations: buffer address and length(entry count)
    @param[in]  maxDwCount      maximun DW count to pop

    @return                     total available DW count of entries
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaPopCqEntries(HalFwQueueMgr_t *pCqInfo, HalFwAvailBufAddr_t* pAvailInfo, uint32_t maxDwCount);

//-----------------------------------------------------------------------------
/**
    @brief Get a valid entry of the specified CQ

    @param[in]  pCqInfo         CQ information.
    @param[in]  entrySize       size of CQ entry(in unit of DWs, for Admin cmd cq, it's 17DWs, for io cmd cq, it's based on the cmd mode)

    @return                     The pointer to the entry address.Null if no valid entry
**/
//-----------------------------------------------------------------------------
void* HalNvme_FwiaPopStandaloneCqEntry(HalFwQueueMgr_t *pCqInfo, uint32_t entrySize);

//-----------------------------------------------------------------------------
/**
    @brief Pop all valid entry of the specified CQ
         When pop multi entry, after process, caller should also increase related read pointer

    @param[in]  pCqInfo         CQ information
    @param[out] pAvailInfo      output informations: buffer address and length(entry count)
    @param[in]  maxDwCount      maximun DW count to pop

    @return                     total available DW count of entries
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t HalNvme_FwiaPopStandaloneCqEntries(HalFwQueueMgr_t *pCqInfo, HalFwAvailBufAddr_t* pAvailInfo, uint32_t maxDwCount);

//-----------------------------------------------------------------------------
/**
    @brief Increase the specified SQ's write pointer by specified number of entry
         SQ entry size is fixed 3DWs, so add multiple of 3DWs.

    @param[in]  pQueueInfo      SQ/CQ information.
    @param[in]  dwCnt           DW count to be added to the write pointer(When write to HW CSRM, or MR need multi entry)

    @return                     Current HW write pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaUpdateSqWritePointer(HalFwQueueMgr_t *pQueueInfo, uint32_t dwCnt);
void HalNvme_FwiaAbortSqWritePointer(HalFwQueueMgr_t *pQueueInfo, uint32_t dwCnt);
//-----------------------------------------------------------------------------
/**
    @brief Increase the specified CQ's read pointer

    @param[in]  pQueueInfo      CQ information.
    @param[in]  dwCnt           DW count to be added to the read pointer
                                - for cq pair, it's 1Dw
                                - for Admin cmd cq, it's 17DWs
                                - for io cmd cq, it's based on the cmd mode

    @return                     Current HW read pointer
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaUpdateCqReadPointer(HalFwQueueMgr_t *pQueueInfo, uint32_t dwCnt);

//-----------------------------------------------------------------------------
/**
    @brief Abort Fwia Cq entries.

    @param[in]  pCqInfo         CQ information.
    @param[in]  dwCnt           Numbers of DW count to be aborted.

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalNvme_FwiaAbortCqEntries(HalFwQueueMgr_t *pCqInfo, uint32_t dwCnt);
//-----------------------------------------------------------------------------
/**
    @brief Check the specified SQ is full

    @param[in]  sqIndex          SQ Index. (0 to 11)

    @return    true: full;
               false:not full or queue index out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsSqFull(uint32_t sqIndex);

//-----------------------------------------------------------------------------
/**
    @brief Check the specified SQ is empty

    @param[in]  sqIndex          SQ Index. (0 to 11)

    @return    true: empty
               false:not empty or queue index out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsSqEmpty(uint32_t sqIndex);

//-----------------------------------------------------------------------------
/**
    @brief Check the specified CQ is full

    @param[in]  cqIndex          CQ Index. (0 to 11)

    @return    true: full
               false:not full or queue index out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsCqFull(uint32_t cqIndex);

//-----------------------------------------------------------------------------
/**
    @brief Check the specified CQ is empty

    @param[in]  cqIndex          CQ Index. (0 to 11)

    @return    true: empty
               false:not empty or queue index out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsCqEmpty(uint32_t cqIndex);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the FW ACMD buffer is full

    @param[in]  None

    @return    true: full; false:not full
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsAcmdQueueFull(void);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the ACMD buffer is empty

    @param[in]  None
    @return    true: empty; false:not empty
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsAcmdQueueEmpty(void);

//-----------------------------------------------------------------------------
/**
    @brief Check the FW IO buffer is full

    @param[in]  None

    @return    true: full; false:not full
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsIoQueueFull(void);

//-----------------------------------------------------------------------------
/**
    @brief Check the IO buffer is empty

    @param[in]  None
    @return    true: empty; false:not empty
**/
//-----------------------------------------------------------------------------
bool HalNvme_FwiaIsIoQueueEmpty(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the FIFO Error count

    @param[in]  None

    @return     The number of Error Messages in Error Report FIFO
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaGetErrorCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the error message from error FIFO
           Usage: 1. Read the number of error Messages from Error FIFO
                2. Read related error Message

    @param[in]  None

    @return     errMsg     The error message in error FIFO
**/
//-----------------------------------------------------------------------------
QueueErrorMsg_t HalNvme_FwiaGetErrorMessage(void);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the FWIA SQ current available buffer size.

    @param[in]  pQueueMgr       Queue manager.

    @return                     0xFFFFFFFF:input pointer is null
                                others:The available buffer Size,DW Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaGetSqAvailableSize(HalFwQueueMgr_t const *pSqInfo);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the Nvme FWIA CQ current available buffer size.

    @param[in]  pQueueMgr       Queue manager.

    @return                     0xFFFFFFFF:input pointer is null
                                others:The available buffer Size,DW Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_FwiaGetCqAvailableSize(HalFwQueueMgr_t const *pCqInfo);

#ifdef __cplusplus
}
#endif
