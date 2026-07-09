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
//! @file MessageTypes.h
//! @brief Header file of Message Types.
//!
//=============================================================================
#include "BuildCommon.h"
#include "DeviceTypes.h"
#include "ErrorCodes.h"
#include "HalCpu.h"
#include <stdbool.h>
#include <stdint.h>
#include "SysTypes.h"

#include "Ipc.h"
#include "DeviceDataFormat.h"

//-----------------------------------------------------------------------------
//  Constant definitions
//-----------------------------------------------------------------------------
#define ADMIN_TO_BE_CPU     0
// ------------Undef------------
#define PAE_FEATURE           (0)
#define MEDIA_MIO_RAID        (0)
#define NAND_CHAR             (0)
#define MEDIA_READ_RETRY      (0)
#define HOST_NVME_FEATURE_HMB (0)
// -----------------------------
/// @brief Message group code
typedef enum
{
    cMgService = 0,         ///< Service
    cMgTest,                ///< Test
    cMgLast                 ///< Last group code indicator
} MsgGroupCode_t;

/// @brief Group Test opcode
typedef enum
{
    cMgTestIpcc = 0,        ///< Service
    cMgTesLast              ///< Last group code indicator
} MsgTestOpcode_t;


/// @brief Service function number
typedef enum
{
    cSfnSysBegin,                                         //   System service message codes
    cSfnSyncDataUpdate,                                   ///< CPU Sync Variable Data Update
    cSfnSyncDataReceive,                                  ///< CPU Sync Variable Data Receive
    cSfnDumpInfo,                                         ///< Dump information
    cSfnReset,                                            ///< Reset
    cSfnDumpMediaJobInfo,                                 ///< Dump MEDIA JOB information
    cSfnDumpNandInfo,                                     ///< Dump NAND information
    cSfnDumpLdpcInfo,                                     ///< Dump LDPC information
    cSfnDumpFctInfo,                                      ///< Dump FCT information
    cSfnGetNandPkgCfg,                                    ///< Get Package configuraion
    cSfnSetNandPkgCfg,                                    ///< Set Package configuraion
    cSfnSetSetLongMode,                                   ///< Set Long mode
    cSfnMgmtNandParameters,                               ///< NAND Parameters
    cSfnMgmtNandSets,                                     ///< NAND Sets
    cSfnCalibratNand,                                     ///< NAND Calibration
    cSfnSetNandPhy,                                       ///< Set NAND PHY
#if (PAE_FEATURE == FEATURE_SUPPORTED)
    cSfnPaePageTest,                                      ///< PAE page test command
    cSfnPaeIndexTest,                                     ///< PAE index test command
    cSfnPaePageWriteTest,                                 ///< PAE page write test command
    cSfnPaePageReadTest,                                  ///< PAE page read test command
#endif
    cSfnIpcTest,                                          ///< IPC test command
    cSfnDmacSearchTest,                                   ///< Dmac search command test
    cSfnSysEnd,

    cSfnNandCmdBegin,                                     ///< NAND command service message codes
    cSfnNandCmdReset,                                     ///< NAND Command - RESET
    cSfnNandCmdReadStatus,                                ///< NAND Command - READ_STATUS
    cSfnNandCmdReadId,                                    ///< NAND Command - READ_ID
    cSfnNandCmdReadParameterPage,                         ///< NAND Command - READ_PARAMETER_PAGE
    cSfnNandCmdGetFeature,                                ///< NAND Command - GET_FEATURE
    cSfnNandCmdSetFeature,                                ///< NAND Command - SET_FEATURE
    cSfnNandCmdEnd,

    cSfnMediaCmdBegin,                                    //   Media command service message codes
    cSfnMediaCmdBasicAccess,                              ///< Media side Basic access(Read/Write)
    cSfnEcuRaidTest,                                      ///< Test the RAID feature
    cSfnMediaCmdAuxTest,                                  ///< Test the AUX feature
    cSfnMediaCmdErasePageDetectTest,                      ///< Test the Erase Page Detect feature
    cSfnMediaCmdProgramEraseSuspendResume,                ///< Program & Erase Suspend/Resume
    cSfnMediaFtlFormat,
    cSfnFctSoftReset,                                     ///< Test Fct Soft Reset
    cSfnMediaCmdCheckFctHang,                             ///< Check FCT hang case by known issue
#if (MEDIA_MIO_RAID == FEATURE_SUPPORTED)
    cSfnEcuSetRaidMode,                                   ///< set raid mode,legacy or swap
    cSfnEcuTestRaidMode,                                  ///< test raid mode,legacy or swap
#endif
    cSfnFctPd,                                            ///< test the fct power down and recovery functions
    cSfnMediaCmdEnd,

    cSfnHostCmdBegin,                                     //   HOST command service message codes
    cSfnHostCmdEnd,

#if (NAND_CHAR == FEATURE_SUPPORTED)
    cSfnNandCharCmdBegin,                                 //   NAND Char. command service message codes
    cSfnNandCharSetDdrLineCount,                          ///< Set DDR line count
    cSfnNandCharFillDdrLineContent,                       ///< Fill DDR line content
    cSfnNandCharShowDdrLineContent,                       ///< Show DDR line content
    cSfnNandCharSetXlcMode,                               ///< Set XLC mode
    cSfnNandCharBlockErase,                               ///< Block Erase
    cSfnNandCharBlockWrite,                               ///< Block Write
    cSfnNandCharBlockRead,                                ///< Block Read
    cSfnNandCharPageRegWrite,                             ///< Page Register Write
    cSfnNandCharPageRegRead,                              ///< Page Register Read
    cSfnNandCharSetNandChannelCount,                      ///< Set NAND channel count
    cSfnNandCharSetNandChannel,                           ///< Set NAND channel
    cSfnNandCharShowNandChannel,                          ///< Show NAND channel
    cSfnNandCharSetNandBlockCount,                        ///< Set NAND block count
    cSfnNandCharSetNandBlock,                             ///< Set NAND block
    cSfnNandCharShowNandBlock,                            ///< Show NAND block
    cSfnNandCharSetNandPage,                              ///< Set NAND page
    cSfnNandCharPkgCheckNandIf,                           ///< Check NAND I/f for all packages
    cSfnNandCharPkgCellRead,                              ///< Read from Cell to Page Register but no data transfer
    cSfnNandCharShiftVref,                                ///< Shift Vref.
    cSfnNandCharReadVref,                                 ///< Read Vref.
    cSfnNandCharUpdReadRetryTable,                        ///< Update Read Retry Table
    cSfnNandCharDmpReadRetryTable,                        ///< Dump Read Retry Table
    cSfnNandCharCheckBlock,                               ///< Check block
    cSfnNandCharPkgCheckBlock,                            ///< Check block for all packages
    cSfnNandCharPkgCheckBlockShiftVref,                   ///< Check block all packages by shifting  Vref.
    cSfnNandCharPkgCheckMultiBlockShiftVref,              ///< Check multiple block all packages by shifting  Vref.
    cSfnNandCharPkgScanDefect,                            ///< Scan defective block for all packages
    cSfnNandCharSetLapTime,                               ///< Set cycling LAP time
    cSfnNandCharPkgCycle,                                 ///< Cycle for all packages
    cSfnNandCharCmdEnd,
#endif

#if (MEDIA_READ_RETRY == FEATURE_SUPPORTED)
    cSfnMediaReadRetryCmdBegin,                           //   Media Read Retry command service message codes
    cSfnMediaReadRetry,                                   ///< Media read retry operation
    cSfnMediaReadRetryConfigRecipeTbl,                    ///< Update read recipe table
    cSfnMediaReadRetryDumpRecipeTbl,                      ///< Dump read recipe table
    cSfnMediaReadRetryCmdEnd,
#endif

#if (HOST_NVME_FEATURE_HMB == FEATURE_SUPPORTED)//test hmb related cmds
    cSfnHmbBegin,
    cSfnHmbCpuReadWrite,
    cSfnHmbDma,
    cSfnHmbEnd,
#endif

#if (_PLP_!=PLP_NONE)
    cSfnVscPLP,
#endif
    cSfnLast
} SvcFn_t;

enum
{
    BE_REQ_SI,
    BE_REQ_SSLOG,
    BE_REQ_SLCERASE,
    BE_REQ_SHUTDOWN,
    BE_REQ_POR,
    BE_REQ_RAID,
    BE_REQ_SPOR,
    BE_REQ_SSLOG_READ,
    #if (NPD_FEATURE_ENABLE)
    BE_REQ_NPD,
    #endif
    #if (DEBUGDUMP_ENABLE == TRUE) && (FULLDUMP_ENABLE == TRUE)
    BE_REQ_FD,          // Full dump
    #endif
    #if (WORKLOADLOG_ENABLE == TRUE)
    BE_REQ_WLL,         // Work Load Log
    #endif
#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    BE_REQ_RAIDXOR,     // Raid Xor
    BE_REQ_DATAOUT,     // Raid DataOut
    BE_REQ_XORONLY,     // Raid DataIn
#endif
    BE_REQ_PLPSI,
    BE_REQ_POR_RAID,
    BE_REQ_TRACELOG,    // TraceLog
    BE_REQ_TYPE_COUNT   // 28
};

enum
{
    BUFF2BE_WRITE,
    BUFF2BE_ERASE,
#if (PLP_SERVICE_TEST)
    BUFF2BE_PLP,      // SPOR shutdown
    BUFF2BE_SPOR_W,     // SPOR rebuild write
    BUFF2BE_SPOR_R,     // SPOR rebuild read
    BUFF2BE_SLOG_R,     // SLOG rebuild read
#endif
    BUFF2BE_GCREAD,
    BUFF2BE_GCWRITE,
    BUFF2BE_P2LWRITE,
    BUFF2BE_P2LREAD,
#if(RMW_ENABLE == TRUE)
    BUFF2BE_RMWREAD,
#endif
#if(AUXREAD_ENABLE == TRUE)
    BUFF2BE_GCAUXREAD,
#endif
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    BUFF2BE_PARITYWRITE,
    BUFF2BE_RAIDXOR,
    BUFF2BE_RAIDDATAOUT,
#endif
#if CO_SUPPORT_SANITIZE
    BUFF2BE_SANITIZE,
#endif
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    BUFF2BE_RAIDXOR_ONLY,
#endif
    BUFF2BE_TYPE_COUNT
};

enum
{
    HOST2LUT_GETERASE = 3,
    HOST2LUT_SETERASE,
    HOST2LUT_SETBADBLOCK,
    HOST2BUFF_SETBADBLOCK
};

enum
{
    RAID_PLP,
    RAID_SSLOG,
    RAID_POR
};

#if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
#if (_NAND_TYPE_ == NAND_3DTLC_2PL)
#define RU_BITS                 (11)    // BiCS5 block 1662
#define PAGE_BITS               (11)    // BiCS5 page  1344
#define OFST_BITS               (5)     // BiCS5 ofst    24
#define RSVD_BITS               (5)     // BiCS5 plane    2
#elif(_NAND_TYPE_ == NAND_3DTLC_4PL)
#define RU_BITS                 (10)    // BiCS5 block  831
#define PAGE_BITS               (11)    // BiCS5 page  1344
#define OFST_BITS               (6)     // BiCS5 ofst    48
#define RSVD_BITS               (5)     // BiCS5 plane    4
#endif
#else
#define RU_BITS                 (10)    // BiCS6 block  915 BiCS4 block  990
#define PAGE_BITS               (12)    // BiCS6 page  2445 BiCS4 page  1152
#define OFST_BITS               (6)     // BiCS6 ofst    48 BiCS4 ofst    24
#define RSVD_BITS               (4)     // BiCS4 plane    4 BiCS4 plane    2
#endif
#define RU_MASK                 ((1 << RU_BITS) - 1)
#define RU_PAGE_MASK            ((1 << (RU_BITS + PAGE_BITS)) - 1)
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define MSG_SET_HEADER(MSG, GP, OP, CO, SID)          { (MSG).hdr.all = 0;                            \
                                                        (MSG).hdr.b.gpCode=(MsgGroupCode_t)GP;        \
                                                        (MSG).hdr.b.opCode=(uint32_t)OP;              \
                                                        (MSG).hdr.b.completion=CO;                    \
                                                        (MSG).hdr.b.completionQueueId=(uint32_t)SID; }

#define MSG_SET_TEST_HEADER(MSG, TFN)                 { (MSG).hdr.all = 0; (MSG).hdr.b.gpCode=cMgTest; (MSG).hdr.b.opCode=(uint32_t)TFN; }
#define MSG_SET_SERVICE_HEADER(MSG, SFN)              { (MSG).hdr.all = 0; (MSG).hdr.b.gpCode=cMgService; (MSG).hdr.b.opCode=(uint32_t)SFN; }

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

typedef void* MsgHandle_t;                  ///< message handle

/// Message completion options
typedef enum MsgCompletionOption_t
{
    cMessageCompletionNone      = 0,    ///< don't report completion
    cMessageCompletionOnError,          ///< only report completion on error
    cMessageCompletionAlways            ///< report completion on error or when finished
} MsgCompletionOption_t;

/// @brief indirect message common header
typedef __unaligned union MsgHdr_t
{
    uint32_t all;
    __unaligned struct
    {
        uint32_t              opCode            : 8;        ///< [7:0]message group operation code
        MsgCompletionOption_t completion        : 2;        ///< [9:8]use completion queueing
        uint32_t              completionQueueId : 6;        ///< [15:10]completion queue Id
        MsgGroupCode_t        gpCode            : 4;        ///< [19:16]message group code
        uint32_t              status            : 12;       ///< [31:20]
    } b;
} MsgHdr_t;
COMPILE_ASSERT(sizeof(MsgHdr_t) == 4, "size must be 4 bytes");

typedef struct MsgHostHdr_t
{
    uint32_t            opCode       :  8;
    uint32_t            hostCmdId    : 10;                      ///< [26:16]host command index ID
    uint32_t            rsvd0        : 12;                      ///< [29:17] Reserved for the future
    uint32_t            internalOnly :  1;                      ///< [30]    for internal use only
    uint32_t            phaseBit     :  1;                      ///< [31]    Phase Bit
} MsgHostHdr_t;
COMPILE_ASSERT(sizeof(MsgHostHdr_t) == 4, "size must be 4 bytes");

/// @brief Message generic type
typedef struct _Msg_t
{
    MsgHdr_t            hdr;        ///< message common header
    Error_t             error;      ///< error code
    struct _Msg_t*      next;       ///< pointer of next msg

    uint32_t            param[13];  ///< message code specific parameters 0..8
} Msg_t;
COMPILE_ASSERT(sizeof(Msg_t) == 64, "Do NOT change!");

typedef struct _MsgPba_t
{
    // union
    // {
    //     struct
    //     {
    //         uint32_t reclaimUnit:10;
    //         uint32_t page       :16;
    //         uint32_t ofst       : 6;
    //         uint32_t puIdx      :16;
    //         uint32_t vpBMP      : 4;
    //         uint32_t cnt        :12;
    //     };
    //     struct
    //     {
    //         uint32_t    trimCnt;
    //         uint32_t    ofst  :  6;
    //         uint32_t    unc   :  2;
    //         uint32_t    cnt   :  6;
    //         uint32_t    rid   :  9;    // 512
    //         uint32_t    nsId  :  5;    //  32
    //         uint32_t    vpBmp :  4;
    //     };
    // };

    union
    {
        struct
        {
            uint32_t    lsbPba;
        };
        struct
        {
            uint32_t    block : 11; // 916
            uint32_t    page  : 12; // 2430
            uint32_t    die   :  9; // 128
        };
        struct
        {
            uint32_t    trimCnt;
        };
    };
    union
    {
        struct
        {
            uint32_t    msbPba;
        };
        struct
        {
            uint32_t    ofst  :  6;
            uint32_t    unc   :  2;
            uint32_t    cnt   :  6;
            uint32_t    rid   :  9;    // 512
            uint32_t    nsId  :  5;    //  32
            uint32_t    vpBmp :  4;
        };
    };
} MsgPba_t;
COMPILE_ASSERT(sizeof(MsgPba_t) == 8, "12B Use to L2P Update!");


typedef struct _MsgL2P_t
{
    uint32_t  laa;
    uint32_t  wbuff;
    MsgPba_t  pba;
    uint32_t  lutMsgAddr;
} MsgL2P_t;
COMPILE_ASSERT(sizeof(MsgL2P_t) == 20, "16B Use to L2P Update!");

typedef struct _MsgFlush_t
{
    MsgHdr_t            hdr;        ///< message common header
    Error_t             error;      ///< error code
    struct _Msg_t*      next;       ///< pointer of next msg

    MsgL2P_t            l2p;
    uint32_t            param[8];  ///< message code specific parameters 0..8
} MsgFlush_t;
COMPILE_ASSERT(sizeof(MsgFlush_t) == 64, "Do NOT change!");

typedef struct _MsgRead_t
{
    MsgHdr_t             hdr;        ///< message common header
    Error_t              error;      ///< error code
    Msg_t*               next;       ///< pointer of next msg

    fwk_XferAttr_t       attrInfo;
    BufDesc_Old_t        bufDesc;
    uint32_t             laa;

    DeviceDataFormatId_t dataFormat; /// Maybe not aligned

    uint32_t            pCacheLine[4];
    //uint32_t            param[8];  ///< message code specific parameters 0..8
} MsgRead_t;
COMPILE_ASSERT(sizeof(MsgRead_t) <= sizeof(Msg_t), "Do NOT change!");


/// @brief Host media read or write message structure (MsgHostIO_t.*)
typedef struct
{
    MsgHdr_t             hdr;        ///< message common header
    Error_t              error;      ///< error code
    Msg_t*               next;       ///< pointer of next msg

    uint32_t             hwQID;
    uint32_t             param[12];
} MsgMon_t;
COMPILE_ASSERT(sizeof(MsgMon_t) == sizeof(Msg_t), "shall be equal to Msg_t size");

/// @brief CPU Sync Message Structure (MsgSync_t.*)
typedef struct
{
    MsgHdr_t             hdr;        ///< message common header
    Error_t              error;      ///< error code
    Msg_t*               next;       ///< pointer of next msg

    uint16_t             dataIdx;
    uint16_t             dataSize;
    uint32_t             dataAddr;
    uint32_t             param[11]; // Should be Less Than 44 Byte
} MsgSync_t;
COMPILE_ASSERT(sizeof(MsgSync_t) == sizeof(Msg_t), "shall be equal to Msg_t size");

typedef struct
{
    MsgHdr_t        hdr;            ///< message common header
    uint32_t        reserved[7];
} IPCCHp2Ad_t;
COMPILE_ASSERT(sizeof(IPCCHp2Ad_t) == 32, "size must be multiple of 32 bytes");

typedef struct
{
    uint32_t        opCode : 16;
    uint32_t        nsId   : 16;
    uint32_t        dw10;
} IPCCEx2Buffer_t;
COMPILE_ASSERT(sizeof(IPCCEx2Buffer_t) == 8, "size must be multiple of 8 bytes");

/// @brief MI Message Structure (Communicate between Extra and Admin)
typedef struct
{
    MsgHdr_t             hdr;        ///< message common header
    Error_t              error;      ///< error code
    Msg_t*               next;       ///< pointer of next msg

    uint8_t              miCmdSlot;
    uint8_t              msgType;    ///< 1h: Mi msg, 2h: reset, 3h: Warning check
    uint16_t             miAdminRespSize;
    uint8_t              miPortType;
    uint8_t              bufIndex;
    uint16_t             reserved;
    uint32_t             miAdminCQ_DW0;
    uint32_t             miAdminCQ_DW1;
    uint32_t             miAdminCQ_DW3;
    uint32_t             param[8]; // Should be Less Than 32 Byte
} MsgMi_t;
COMPILE_ASSERT(sizeof(MsgMi_t) == sizeof(Msg_t), "shall be equal to Msg_t size");

/// @brief Host Data set Management message structure (MsgTrimCmd_t.*)
typedef struct
{
    MsgHdr_t             hdr;        ///< message common header
    uint32_t             prp1_Lo;
    uint32_t             prp1_Hi;
    uint32_t             prp2_Lo;
    uint32_t             prp2_Hi;
    uint32_t             transferSize;
    uint32_t             hostCmdId;
    uint32_t             ssdIndex     :16;
    uint32_t             nsId0        : 7;
    uint32_t             rsvd         : 9;
} MsgTrimCmd_t;
COMPILE_ASSERT(sizeof(MsgTrimCmd_t) == sizeof(IPCCHp2Ad_t), "shall be less than Msg_t size");

typedef struct
{
    MsgHdr_t    hdr;         ///< message common header
    Error_t     error;       ///< error code
    Msg_t*      next;        ///< pointer of next msg

    uint64_t    laaStart;
    uint32_t    laaLEnd;
    uint32_t    laaHEnd;
    uint16_t    secureType;  ///< Secure Erase Settings
    uint16_t    LBAF:8;      ///< LBA format
    uint16_t    syncAuFmt:8; ///< LBA format
    uint32_t    timeStamp;
    uint16_t    type;
    uint16_t    stage;
    uint16_t    nsId0;
    uint16_t    block; //upperblock.
    uint16_t    seg;
    uint16_t    reserve;
    uint32_t    tcgLaa;
}MsgFormat_t;
COMPILE_ASSERT(sizeof(MsgFormat_t) <= sizeof(Msg_t), "shall be less than Msg_t size");

typedef struct ATTR_PACKED
{
    MsgHdr_t             hdr;        ///< message common header
    Error_t              error;      ///< error code
    Msg_t*               next;       ///< pointer of next msg

    uint32_t             fid;
    uint8_t             Rst_DuringCmd;
    uint8_t             reserved[3];
    uint32_t             param[3]; // Should be Less Than 44 Byte
} MsgReset_t;
COMPILE_ASSERT(sizeof(MsgReset_t) == sizeof(IPCCHp2Ad_t), "shall be less than Msg_t size");

typedef struct ATTR_PACKED
{
    MsgHdr_t             hdr;        ///< message common header
    Error_t              error;      ///< error code
    Msg_t*               next;       ///< pointer of next msg

    uint32_t             cplId;
    uint32_t             nsId0;
    uint32_t             dw10;
    uint32_t             dw11;
    uint32_t             nlb;
} MsgWunc_t;
COMPILE_ASSERT(sizeof(MsgWunc_t) == sizeof(IPCCHp2Ad_t), "shall be less than Msg_t size");

typedef union
{
    uint32_t all32[4];
    struct
    {
        uint32_t stage;
        uint32_t stream;
        uint32_t puId       :16;
        uint32_t count      :16;
        uint32_t ru         :16;
        uint32_t waitmsg    : 8;
        uint32_t waitTag    : 1;
        uint32_t setTher    : 1;
        uint32_t rsvd       : 6;
    }shutdown;
} LutAdminCmdStatus;
COMPILE_ASSERT(sizeof(LutAdminCmdStatus) == 16, "size must be 16 bytes for Lut Message");

typedef struct
{
    union
    {
        struct
        {
            uint32_t ru     : RU_BITS;
            uint32_t page   : PAGE_BITS;
            uint32_t ofst   : OFST_BITS;
            #if (VPINFO_ENABLE == TRUE)
            uint32_t plCnt  : RSVD_BITS;
            #else
            uint32_t rsvd   : RSVD_BITS;
            #endif
        };
        uint32_t all32;
    };

}PaaL_t;
COMPILE_ASSERT(sizeof(PaaL_t) == 4, "shall be equal to 4 byte");

typedef struct ATTR_PACKED
{
    PaaL_t   paaL;
    #if (VPINFO_ENABLE == TRUE)
    uint16_t puIdx      :8;
    uint16_t plBmp      :8;
    #else
    uint8_t  puIdx;
    #endif
    uint8_t  paaCnt;
}Pba_t;
#if (VPINFO_ENABLE == TRUE)
COMPILE_ASSERT(sizeof(Pba_t) == 7, "shall be equal to 7 byte");
#else
COMPILE_ASSERT(sizeof(Pba_t) == 6, "shall be equal to 6 byte");
#endif

#if (TCG_ENABLE)
typedef struct
{
    Pba_t pba[32];
    uint32_t laa[32];
    uint32_t issueCnt;
    uint32_t doneCnt;
    uint32_t totalCnt;
    uint32_t rsvd;
}TcgUpdateInfo;
#if (VPINFO_ENABLE == TRUE)
COMPILE_ASSERT((sizeof(TcgUpdateInfo) == 368), "368B only for TcgUpdateInfo");
#else
COMPILE_ASSERT((sizeof(TcgUpdateInfo) == 336), "336B only for TcgUpdateInfo");
#endif
#endif

typedef struct
{
    MsgHdr_t             hdr;        ///< 4 message common header
    Error_t              error;      ///< 4 error code
    Msg_t*               next;       ///< 4 pointer of next msg

    IpcIoStatusEntry_t   ioState;    ///< 16 command entry used by IPC queue to send request
} MsgIoState_t;
COMPILE_ASSERT(sizeof(MsgIoState_t) <= sizeof(Msg_t), "shall be less than Msg_t size");

/**
 * Message Handler
 *
 * @param[in]   msg     the message to be handled
 */
typedef void (*MsgHandler_t)(Msg_t* msg); ///< function pointer to handle core state

/// @brief Service message group structure (cMgService.*)
typedef __unaligned struct MsgService_t
{
    MsgHdr_t hdr;       ///< message common header
    Error_t  error;     ///< error code
    uint32_t param[6];  ///< service specific parameter 1..6
} MsgService_t;
COMPILE_ASSERT(sizeof(MsgService_t) <= sizeof(Msg_t), "shall be less than Msg_t size");

#if CO_SUPPORT_LOGPAGE_SMART

typedef struct
{
    uint32_t opCode:       8;
    uint32_t smart_option: 8;
    uint32_t RAE:          8; // Retain Asynchronous Event
    uint32_t rsvd1:        5;
    uint32_t isMiCmd:      1;
    uint32_t internalOnly: 1; // For internal use only
    uint32_t rsvd2:        1;
    IpcCallback_t pCallBack;
    union
    {
        uint32_t DW[1];
        struct
        {
            uint32_t opCode: 8;
            uint32_t rsvd3: 24;
        }host;
    };
    uint32_t log_address1;
    uint32_t log_address2;
    uint32_t cReserved[3];

} MsgSmart_t;
COMPILE_ASSERT(sizeof(MsgSmart_t) == 32, "MsgSmart_t == 32 bytes");

typedef struct
{
    uint32_t opcode       :  8;
    uint32_t hostCmdId    : 10;
    uint32_t rsvd1        : 11;
    uint32_t isMiCmd      :  1;
    uint32_t internalOnly :  1;                    ///< [30]    for internal use only
    uint32_t rsvd2        :  1;

    IpcCallback_t pCallBack;

    uint32_t NSID;

    uint32_t RAE:8;
    uint32_t smart_option:8;
    uint32_t rsvd3:16;
    uint32_t smart_Bitmap;
    uint32_t cReserved[3];
}MsgSmart2Admin;
COMPILE_ASSERT(sizeof(MsgSmart2Admin) == 32 , "MsgSmart2Admin == 32 bytes");
#endif

typedef struct
{
    //MsgHdr_t hdr;        ///< message common headers
    //uint32_t type;       ///< Selftest type
    uint32_t rsvd0:30;
    uint32_t internalOnly : 1;                    ///< [30]    for internal use only
    uint32_t rsvd1     : 1;
    //uint8_t RAE;        ///< Retain Asynchronous Event
    uint32_t cReserved0;
    uint32_t opCode:8;
    uint32_t rsvd3:24;
    uint32_t log_address1;
    uint32_t log_address2;
    uint32_t cReserved[3];

}MsgTeleInitDram2Host_t;
COMPILE_ASSERT(sizeof(MsgTeleInitDram2Host_t) , "MsgTeleInitDram2Host_t == 32 bytes");

typedef struct ATTR_PACKED
{
    uint32_t LatencyMonOption:8;
    uint32_t rsvd0:8;
    uint32_t ActiveLatencyMinimumWindow:8;
    uint32_t rsvd1:6;
    uint32_t internalOnly : 1;                    ///< [30]    for internal use only
    uint32_t rsvd2     : 1;
    //uint8_t RAE;        ///< Retain Asynchronous Event
    uint16_t ActiveLatencyConfig;
    uint16_t DebugLogTriggerEnable;
    uint8_t opCode;
    uint8_t reserved[2];
    uint64_t SetfeatureTimeStamp;
    uint64_t GlobalTimeStamp;
    uint8_t ActiveThresholdA;
    uint8_t ActiveThresholdB;
    uint8_t ActiveThresholdC;
    uint8_t ActiveThresholdD;
    uint8_t LatencyMonitorFeatureEnable;
}MsgLatencyMon2Host;
COMPILE_ASSERT(sizeof(MsgLatencyMon2Host) ==32 , "MsgLatencyMon2Host == 32 bytes");

typedef struct ATTR_PACKED
{
    uint32_t opCode:8;
    uint32_t LatencyMonOption:8;
    uint32_t rsvd0:8;
    uint32_t ActiveLatencyMinimumWindow:8;
    //uint8_t RAE;        ///< Retain Asynchronous Event
    uint16_t ActiveLatencyConfig;
    uint16_t DebugLogTriggerEnable;
    uint64_t SetfeatureTimeStamp;
    uint64_t GlobalTimeStamp;
    uint8_t ActiveThresholdA;
    uint8_t ActiveThresholdB;
    uint8_t ActiveThresholdC;
    uint8_t ActiveThresholdD;
    uint8_t LatencyMonitorFeatureEnable;
    uint8_t reserved[3];
}MsgLatencyMon2Data;
COMPILE_ASSERT(sizeof(MsgLatencyMon2Data) ==32 , "MsgLatencyMon2Data == 32 bytes");

typedef struct ATTR_PACKED
{
    union{
        uint32_t ActiveBucketCounter[8];
        struct{
            uint32_t ActiveBucketDeAllocTrimCounter0;
            uint32_t ActiveBucketWriteCounter0;
            uint32_t ActiveBucketDeAllocTrimCounter1;
            uint32_t ActiveBucketWriteCounter1;
            uint32_t ActiveBucketDeAllocTrimCounter2;
            uint32_t ActiveBucketWriteCounter2;
            uint32_t ActiveBucketDeAllocTrimCounter3;
            uint32_t ActiveBucketWriteCounter3;
        }ActiveCounter;
    };

    union{
        uint64_t ActiveBucketStamp[8];
        struct{
            uint64_t ActiveBucketDeAllocTrimStamp3;
            uint64_t ActiveBucketWriteStamp3;
            uint64_t ActiveBucketDeAllocTrimStamp2;
            uint64_t ActiveBucketWriteStamp2;
            uint64_t ActiveBucketDeAllocTrimStamp1;
            uint64_t ActiveBucketWriteStamp1;
            uint64_t ActiveBucketDeAllocTrimStamp0;
            uint64_t ActiveBucketWriteStamp0;
        }ActiveStamp;
    };
    union{
        uint16_t ActiveBucketStampUnit;
        struct{
            uint16_t ActiveBucketReadStampUnit0 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketWriteStampUnit0 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketDeAllocTrimStampUnit0 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketReadStampUnit1 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketWriteStampUnit1 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketDeAllocTrimStampUnit1 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketReadStampUnit2 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketWriteStampUnit2 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketDeAllocTrimStampUnit2 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketReadStampUnit3 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketWriteStampUnit3 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketDeAllocTrimStampUnit3 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t rsvd2 : 4;
        }ActiveStampUnit;
    };
    union{
        uint16_t ActiveBucketLatency[8];
        struct{
            uint16_t ActiveBucketDeAllocTrimLatency3;
            uint16_t ActiveBucketWriteLatency3;
            uint16_t ActiveBucketDeAllocTrimLatency2;
            uint16_t ActiveBucketWriteLatency2;
            uint16_t ActiveBucketDeAllocTrimLatency1;
            uint16_t ActiveBucketWriteLatency1;
            uint16_t ActiveBucketDeAllocTrimLatency0;
            uint16_t ActiveBucketWriteLatency0;
        }ActiveLatency;
    };

    uint16_t DebugLogMeasuredLatency; //in 1ms increments
    uint64_t DebugLogLatencyStamp;
    union{
        uint16_t DebugCounterTriggerSource;
        struct{
            uint16_t DebugCounterTriggerSourceRead0 : 1; //DebugCounterTriggerSource only 1 bit can be set 1.
            uint16_t DebugCounterTriggerSourceWrite0 : 1;
            uint16_t DebugCounterTriggerSourceDeAllocTrim0 : 1;
            uint16_t DebugCounterTriggerSourceRead1 : 1;
            uint16_t DebugCounterTriggerSourceWrite1 : 1;
            uint16_t DebugCounterTriggerSourceDeAllocTrim1 : 1;
            uint16_t DebugCounterTriggerSourceRead2 : 1;
            uint16_t DebugCounterTriggerSourceWrite2 : 1;
            uint16_t DebugCounterTriggerSourceDeAllocTrim2 : 1;
            uint16_t DebugCounterTriggerSourceRead3 : 1;
            uint16_t DebugCounterTriggerSourceWrite3 : 1;
            uint16_t DebugCounterTriggerSourceDeAllocTrim3 : 1;
            uint16_t rsvd5 : 4;
        }DebugSource;
    };
    uint8_t DebugLogStampUnits : 1;
    uint8_t rsvd : 7;
}HostOPCLatencyMon_LOG;
COMPILE_ASSERT(sizeof(HostOPCLatencyMon_LOG)==127, "HostOPCLatencyMon_LOG size = 127 error");

typedef struct ATTR_PACKED
{
    union{
        uint32_t ActiveBucketCounter[4];
        struct{
            uint32_t ActiveBucketFlushCounter0;
            uint32_t ActiveBucketFlushCounter1;
            uint32_t ActiveBucketFlushCounter2;
            uint32_t ActiveBucketFlushCounter3;
        }ActiveCounter;
    };

    union{
        uint64_t ActiveBucketStamp[4];
        struct{
            uint64_t ActiveBucketFlushStamp3;
            uint64_t ActiveBucketFlushStamp2;
            uint64_t ActiveBucketFlushStamp1;
            uint64_t ActiveBucketFlushStamp0;
        }ActiveStamp;
    };
    union{
        uint16_t ActiveBucketStampUnit;
        struct{
            uint16_t ActiveBucketFlushStampUnit0 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketFlushStampUnit1 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketFlushStampUnit2 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketFlushStampUnit3 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t rsvd2 : 12;
        }ActiveStampUnit;
    };
    union{
        uint16_t ActiveBucketLatency[4];
        struct{
            uint16_t ActiveBucketFlushLatency3;
            uint16_t ActiveBucketFlushLatency2;
            uint16_t ActiveBucketFlushLatency1;
            uint16_t ActiveBucketFlushLatency0;
        }ActiveLatency;
    };

    uint16_t DebugLogMeasuredLatency; //in 1ms increments
    uint64_t DebugLogLatencyStamp;
    union{
        uint16_t DebugCounterTriggerSource;
        struct{
            uint16_t DebugCounterTriggerSourceFlush0 : 1; //DebugCounterTriggerSource only 1 bit can be set 1.
            uint16_t DebugCounterTriggerSourceFlush1 : 1;
            uint16_t DebugCounterTriggerSourceFlush2 : 1;
            uint16_t DebugCounterTriggerSourceFlush3 : 1;
            uint16_t rsvd : 12;
        }DebugSource;
    };
    uint8_t DebugLogStampUnits : 1;
    uint8_t rsvd : 7;
}HostOPCLatencyMonFlush_LOG;
COMPILE_ASSERT(sizeof(HostOPCLatencyMonFlush_LOG)==71, "HostOPCLatencyMonFlush_LOG size = 71 error");

typedef struct ATTR_PACKED
{
    uint8_t LatMonOption;
    char HostLatMonLog[127];
}IpcHostOPCLatencyMon_MSG;
COMPILE_ASSERT(sizeof(IpcHostOPCLatencyMon_MSG)==128, "IpcHostOPCLatencyMon_MSG size = 128 error");

typedef struct ATTR_PACKED
{
    union{
        uint32_t ActiveBucketCounter[4];
        struct{
            uint32_t ActiveBucketReadCounter0;
            uint32_t ActiveBucketReadCounter1;
            uint32_t ActiveBucketReadCounter2;
            uint32_t ActiveBucketReadCounter3;
        }ActiveCounter;
    };

    union{
        uint64_t ActiveBucketStamp[4];
        struct{
            uint64_t ActiveBucketReadStamp3;
            uint64_t ActiveBucketReadStamp2;
            uint64_t ActiveBucketReadStamp1;
            uint64_t ActiveBucketReadStamp0;
        }ActiveStamp;
    };
    union{
        uint16_t ActiveBucketStampUnit;
        struct{
            uint16_t ActiveBucketReadStampUnit0 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketWriteStampUnit0 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketDeAllocTrimStampUnit0 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketReadStampUnit1 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketWriteStampUnit1 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketDeAllocTrimStampUnit1 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketReadStampUnit2 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketWriteStampUnit2 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketDeAllocTrimStampUnit2 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketReadStampUnit3 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketWriteStampUnit3 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t ActiveBucketDeAllocTrimStampUnit3 : 1; //0: stamp based on power on hours, 1: stamp based on receiving the NVME TimeStamp
            uint16_t rsvd2 : 4;
        }ActiveStampUnit;
    };
    union{
        uint16_t ActiveBucketLatency[4];
        struct{
            uint16_t ActiveBucketReadLatency3;
            uint16_t ActiveBucketReadLatency2;
            uint16_t ActiveBucketReadLatency1;
            uint16_t ActiveBucketReadLatency0;
        }ActiveLatency;
    };

    uint16_t DebugLogMeasuredLatency; //in 1ms increments
    uint64_t DebugLogLatencyStamp;
    union{
        uint16_t DebugCounterTriggerSource;
        struct{
            uint16_t DebugCounterTriggerSourceRead0 : 1; //DebugCounterTriggerSource only 1 bit can be set 1.
            uint16_t DebugCounterTriggerSourceWrite0 : 1;
            uint16_t DebugCounterTriggerSourceDeAllocTrim0 : 1;
            uint16_t DebugCounterTriggerSourceRead1 : 1;
            uint16_t DebugCounterTriggerSourceWrite1 : 1;
            uint16_t DebugCounterTriggerSourceDeAllocTrim1 : 1;
            uint16_t DebugCounterTriggerSourceRead2 : 1;
            uint16_t DebugCounterTriggerSourceWrite2 : 1;
            uint16_t DebugCounterTriggerSourceDeAllocTrim2 : 1;
            uint16_t DebugCounterTriggerSourceRead3 : 1;
            uint16_t DebugCounterTriggerSourceWrite3 : 1;
            uint16_t DebugCounterTriggerSourceDeAllocTrim3 : 1;
            uint16_t rsvd5 : 4;
        }DebugSource;
    };
    uint8_t DebugLogStampUnits : 1;
    uint8_t rsvd : 7;
}DataOPCLatencyMon_LOG;
COMPILE_ASSERT(sizeof(DataOPCLatencyMon_LOG)==71, "DataOPCLatencyMon_LOG size = 71 error");

typedef struct ATTR_PACKED
{
    uint8_t LatMonOption;
    DataOPCLatencyMon_LOG DataLatMonLog;
    uint8_t reserved[56];
}IpcDataOPCLatencyMon_MSG;
COMPILE_ASSERT(sizeof(IpcDataOPCLatencyMon_MSG)==128, "IpcDataOPCLatencyMon_MSG size = 128 error");

typedef union
{
    uint32_t dw[2];
    struct
    {
        uint32_t  op            : 8;
        uint32_t  sqId          : 8;    // GC or rewrite temp use this to record acr offset
        uint32_t  die           : 8;
        uint32_t  cpuId         : 4;
        uint32_t  refreshType   : 4;
        uint32_t  readFlowCtrl  : 1;
        uint32_t  rid           :10;
        uint32_t  auFmt         : 5;
        uint32_t  status        :16;
    };
} FioReqHeader_t;
COMPILE_ASSERT(sizeof(FioReqHeader_t) == 8, "8 bytes only");

typedef struct
{
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    uint64_t        bufAddr     : 40;
    uint64_t        raidCmd     : 2;
    uint64_t        raidGroup   : 7;
    uint64_t        cbcnt       : 8;
    uint64_t        nsId        : 6;
    uint64_t        reserve     : 1;
    #else
    uint64_t        bufAddr     : 40;
    uint64_t        cbcnt       : 8;
    uint64_t        nsId        : 6;
    uint64_t        reserve     : 10;
    #endif

    union
    {
        uint32_t    paaAddr;
        PaaL_t      paaL;
    };
    union
    {
        uint32_t  auxAddr;
        uint32_t  dieInfoAddr;
        uint32_t  laa;
        uint32_t  setErr; // MEDIA_ERROR_INJECTION_READ_ENABLE for RAID XOR read
    };
    uint16_t      flag;
    union
    {
        uint16_t    cmdIdx;   // Read
        uint16_t    flushIdx; // FTL
        uint16_t    gcBufIdx; // Gc
        uint16_t    acrIdx;   // Gc
        #if(RMW_ENABLE)
        struct
        {
            uint16_t    laaType :2;
            uint16_t    msgIdx  :14;
        };
        #endif

    };
    uint8_t         gcP2l;
    uint8_t         css;

    union
    {
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        uint8_t     readRaidGroup;  //For record raid recovery group
        #endif
        uint8_t     sAu;
    };

    union
    {
        uint8_t paaCnt; // for R, SYSINFO
        union           // for E, W
        {
            uint8_t plInfo;
            struct
            {
                uint8_t plCnt : 4;
                uint8_t plBmp : 4; // if single plane operation, please set the operate plane BIT
            };
        };
    };
} FioReqSq_t;
COMPILE_ASSERT(offsetof(FioReqSq_t, auxAddr) == 12, "Offset auxAddr 12");
COMPILE_ASSERT(sizeof(FioReqSq_t) == 24, "24 bytes only");

typedef struct
{
    uint32_t            laaAddr;
    uint32_t            paaAddr;
    uint32_t            auxAddr;

    uint16_t            flag;
    uint16_t            css;

    uint16_t            ssdCnt[SSD_LIST_COUNT];
    uint16_t            ssdIdx[SSD_LIST_COUNT];
    uint8_t             ssdList;
    uint8_t             paaCnt;
    uint8_t             auFmt;
    uint8_t             cmd;

    uint8_t*            pBuffer;
    uint16_t            die;
    uint8_t             rsvd[14];
} FioReqCq_t;
COMPILE_ASSERT(sizeof(FioReqCq_t) == 48, "48 bytes only");

typedef union MultiChunkRequest_t
{
    uint32_t all32;
    struct
    {
        uint32_t        multiChunk   : 1;   ///< Enable multiChunk feature
        uint32_t        chunkMode    : 2;   ///< 0:First / 1:Middle / 2:Last Chunk
        uint32_t        leftNlb      :17;   ///< left block count for large command transfer
        uint32_t        chunkId      : 9;   ///< Chunk Index
        uint32_t        metaPerAu    : 3;   ///< 0:0 1:8 2:64
    };
} MultiChunkRequest_t;

/// @brief IPCC Send Request Engine to Media
typedef __unaligned struct MsgReqSq_t
{
    FioReqHeader_t reqHdr;             ///< message FIO Req header
    FioReqSq_t     sq;
} MsgReqSq_t;
COMPILE_ASSERT(sizeof(MsgReqSq_t)  == 32, "shall be 32 or 64 or 128");

/// @brief IPCC Send Request Media to Engine
typedef __unaligned struct MsgReqCq_t
{
    FioReqHeader_t reqHdr;             ///< message FIO Req header
    uint32_t       error;              ///<
    uint32_t       rsvd;
} MsgReqCq_t;
COMPILE_ASSERT(sizeof(MsgReqCq_t) == 16, "shall be 32 or 64 or 128");

typedef struct _MsgData_t
{
    uint32_t           ipccParam[8];

    struct _MsgData_t* next;          ///< pointer of next msg
    uint32_t           localParam[7];
} MsgData_t;
COMPILE_ASSERT(sizeof(MsgData_t) == 64, "Do NOT Change!");

typedef struct _MsgDataReset_t
{
    MsgHdr_t  hdr;        ///< message common headers
    uint32_t  pHcmdMsg;
    uint32_t  fid    :8;
    uint32_t  qid    :8;
    uint32_t  rsvd0  :16;
    uint32_t  ipccParam[5];
    struct _MsgData_t* next;          ///< pointer of next msg
    uint32_t  rstStep;
    uint64_t  rstTime;
    uint32_t  localParam[4];
} MsgDataReset_t;
COMPILE_ASSERT(sizeof(MsgDataReset_t) ==  64 , "Do NOT Change!");

typedef struct _MsgRW_t
{
    //IPCC Info(total 32B)
    IpcIoCmdEntry_t     xferEntry;
    Error_t             error;

    #if (MULTI_CHUNK_ENABLE)
    MultiChunkRequest_t chunkInfo;
    #else
    uint32_t            rsvd;
    #endif

    //Local Msg Info(total 32B)
    struct _MsgRW_t* next;            ///< pointer of next msg

    uint32_t           css          : 6;
    uint32_t           ssdCnt       : 9;
    uint32_t           flowCtrl     : 1;
    uint32_t           mcodReInsert : 1;
    uint32_t           frcpool      : 8;
    uint32_t           step         : 7;

    uint32_t           ssdIndex;     ///< SSD Index
    uint32_t           bufIdx;
    //uint32_t           metaPtrH;           ///< Metadata Pointer H
    //uint32_t           metaPtrL;           ///< Metadata Pointer L
    union
    {
        struct
        {
            uint32_t           msgIdx       :16;
            uint32_t           die          :16;
            // Fixed Msg monitor service info can't modify
            union
            {
                uint32_t       all32;
                struct
                {
                    uint32_t   divCnt       : 6;
                    uint32_t   srvCnt       : 6;
                    uint32_t   xferDone     : 2;
                    uint32_t   mediaDone    : 1;
                    uint32_t   chkDone      : 1;
                    uint32_t   mcodDone     : 1;
                    uint32_t   opensru      : 1;
                    uint32_t   zc           : 1;
                    uint32_t   plIdx        : 4;
                    uint32_t   tcgType      : 1;
                    uint32_t   resv         : 2;
                    uint32_t   raidrecovery : 4;
                    uint32_t   raidcut      : 1;
                    uint32_t   raiddivd     : 1;
                };
            };
            uint32_t           fragIdS;
            uint32_t           fragIdE;
        }rd;
        struct
        {
            uint32_t            srvdLaaCnt  :16; // write cmd serviced LAA cnt
            uint32_t            wdrCnt      :16; // write divided reqCnt
            uint16_t            bufIdx[4];
            uint32_t            dmaCnt      : 8;
            uint32_t            bufOfst     : 8;
            uint32_t            flushBmp    : 8;
            uint32_t            leftCnt     : 8;
        }wr;
        struct
        {
            uint32_t            flushissue   ;
            uint32_t            flushdone    ;
            uint32_t            reserve_DW[2];
        }fh;
        struct
        {
            uint32_t            buffOfst;
            uint32_t            reserve_DW[3];
        }trim;

    };
} MsgRW_t;
COMPILE_ASSERT(sizeof(MsgRW_t) == sizeof(MsgData_t), "shall be equal to MsgData_t size");
COMPILE_ASSERT(offsetof(MsgRW_t, wr.bufIdx) == 52, "offset of wr.bufIdx Error");
COMPILE_ASSERT(offsetof(MsgRW_t, wr.bufIdx[2]) == 56, "offset of wr.bufIdx[2] Error");

typedef struct
{
    union
    {
        uint32_t dw0;
        struct
        {
            uint32_t     opCode     :8;
            uint32_t     hostCmdId  :9;
            uint32_t     rand4k     :1;
            #if (MULTI_CHUNK_ENABLE == TRUE)
            uint32_t     multiChunk :1;
            #else
            uint32_t     trimupdate :1;
            #endif
            uint32_t     stream     :5;
            uint32_t     nsId       :5;                ///< name space identifier (zero based) to support 16NS or stream
            uint32_t     wdrCnt     :3;
        };
    };
} FtlWriteEntry_t;
COMPILE_ASSERT((sizeof(FtlWriteEntry_t) == 4),"FtlWriteEntry_t == 4 bytes");

typedef struct
{
    union
    {
        uint32_t dw0;
        struct
        {
            uint32_t opCode     : 8;
            uint32_t hostCmdId  : 9;
            uint32_t rand4k     : 1;
            uint32_t wunc       : 1;
            uint32_t uatrim     : 1;
            uint32_t rsvd0      : 4;
            uint32_t nsId       : 5; ///< name space identifier (zero based) to support 16NS or stream
            uint32_t rsvd1      : 3;
        };
    };
} FtlTrimEntry_t;
COMPILE_ASSERT((sizeof(FtlTrimEntry_t) == 4),"FtlWriteEntry_t == 4 bytes");

typedef struct
{
    union
    {
        uint32_t dw[6];
        struct
        {
            FtlWriteEntry_t data;
            // DW 1
            uint32_t     laa;
            uint32_t     rsvd[4];
        };
    };
} IpcFtlCmdEntry_t;
COMPILE_ASSERT((sizeof(IpcFtlCmdEntry_t) == 24),"IpcFtlCmdEntry_t == 24 bytes");

typedef struct
{
    uint16_t fragCnt   : 6;
    uint16_t nfragCnt  : 6;
    uint16_t rsvd      : 4;
} Taalist_t;
COMPILE_ASSERT((sizeof(Taalist_t) == 2),"Taalist_t == 2 bytes");

typedef struct _MsgUpdtL2P_t
{
    //IPCC Info(total 32B)
    IpcFtlCmdEntry_t    xferEntry;
    Error_t             error;

    uint32_t            fragId;

    //Local Msg Info(total 32B)
    struct _MsgRW_t* next;            ///< pointer of next msg
    uint32_t           css         : 6;
    uint32_t           step        : 8;
    uint32_t           taaCnt      : 6;
    uint32_t           trimmsgidx  :10;
    uint32_t           trimdone    : 1;
    uint32_t           reserve     : 1;
    uint32_t           all[6];
} MsgUpdtL2P_t;
COMPILE_ASSERT(sizeof(MsgUpdtL2P_t) == 64, "shall be equal to MsgData_t size");

typedef struct
{
    FtlTrimEntry_t data;
    // DW 1
    uint32_t trimBufAddr;
    uint32_t entryCnt;
    uint32_t reqCnt;
    uint32_t rsvd[2];
} IpcTrimCmdEntry_t;
COMPILE_ASSERT((sizeof(IpcTrimCmdEntry_t) == 24), "IpcFtlCmdEntry_t == 24 bytes");

typedef struct _MsgTrim_t
{
    // IPCC Info(total 32B)
    IpcTrimCmdEntry_t xferEntry;
    Error_t  error;

    uint32_t fragId;

    // Local Msg Info(total 32B)
    struct _MsgRW_t *next; ///< pointer of next msg
    uint32_t css     : 6;
    uint32_t step    : 8;
    uint32_t taaCnt  : 3;
    uint32_t reserve :15;
    uint32_t all[6];
} MsgTrim_t;
COMPILE_ASSERT(sizeof(MsgTrim_t) == 64, "shall be equal to MsgData_t size");

typedef struct
{
    uint32_t opCode : 8;
    uint32_t hostCmdId : 9;
    uint32_t rand4k : 1;
    uint32_t multiChunk : 1;
    uint32_t stream : 5;
    uint32_t nsId : 5; ///< name space identifier (zero based) to support 16NS or stream
    uint32_t msbId : 1;
    uint32_t rsvd0 : 2;

    // DW 1
    uint32_t laa;
    // DW 2-3
    uint32_t newPba;
    uint32_t FragId;
    uint32_t oldPba;
    uint32_t rsvdDW;
} IpcMsbCmdEntry_t;
COMPILE_ASSERT((sizeof(IpcMsbCmdEntry_t) == 24), "IpcFtlCmdEntry_t == 24 bytes");

typedef struct _MsgUpdtMSB_t
{
    // IPCC Info(total 32B)
    IpcMsbCmdEntry_t xferEntry;
    Error_t error;

    uint32_t fragId;

    // Local Msg Info(total 32B)
    struct _MsgRW_t *next; ///< pointer of next msg
    uint32_t css : 6;
    uint32_t step : 8;
    uint32_t taaCnt : 3;
    uint32_t reserve : 15;
    uint32_t all[6];
} MsgUpdtMSB_t;
COMPILE_ASSERT(sizeof(MsgUpdtMSB_t) == 64, "shall be equal to MsgData_t size");

typedef struct
{
    uint32_t     opCode     :8;
    uint32_t     hostCmdId  :9;
    uint32_t     rand4k     :1;
    uint32_t     multiChunk :1;
    uint32_t     stream   :5;
    uint32_t     nsId       :5;                ///< name space identifier (zero based) to support 16NS or stream
    uint32_t     msbId      :1;
    uint32_t     rsvd       :2;
    // DW 1
    uint32_t     laa;
    uint32_t     PbaBuff[2];
    uint32_t     oldPba;
    uint32_t     rsvdDW;
} IpcL2pCmdEntry_t;
COMPILE_ASSERT((sizeof(IpcL2pCmdEntry_t) == 24),"IpcL2pCmdEntry_t == 24 bytes");

typedef struct _MsgRwUpdtL2p_t
{
    //IPCC Info(total 32B)
    IpcL2pCmdEntry_t    xferEntry;
    Error_t             error;

    uint32_t            fragId;

    //Local Msg Info(total 32B)
    struct _MsgRW_t* next;            ///< pointer of next msg
    uint32_t           oldPba;
    uint32_t           rsvdDw[2];
    uint32_t           msgId    : 16; // Do not move
    uint32_t           rsvd1    : 16;
    uint32_t           all[3];

} MsgRwUpdtL2p_t;
COMPILE_ASSERT(sizeof(MsgRwUpdtL2p_t) == 64, "shall be equal to MsgData_t size");

typedef struct
{
    uint32_t     opCode;
    uint32_t     value;
    uint32_t     rsvd[4];
} IpcUpdtVacEntry_t;
COMPILE_ASSERT((sizeof(IpcUpdtVacEntry_t) == 24),"IpcUpdtVacEntry_t == 24 bytes");
typedef struct
{
    uint32_t     opCode     :8;
    uint32_t     hostCmdId  :10;
    uint32_t     hostOpCode :14;
    uint32_t     rsvd[5];
} IpcSendCq_t;
COMPILE_ASSERT((sizeof(IpcSendCq_t) == 24),"IpcSendCq_t == 24 bytes");
typedef struct _MsgSendCq_t
{
    //IPCC Info(total 32B)
    IpcSendCq_t         xferEntry;
    Error_t             error;
    uint32_t            rsvd0;

    //Local Msg Info(total 32B)
    struct _MsgRW_t* next;            ///< pointer of next msg
    uint32_t           rsvd[7];
} MsgSendCq_t;

typedef struct _MsgUpdtVac_t
{
    //IPCC Info(total 32B)
    IpcUpdtVacEntry_t   xferEntry;
    Error_t             error;
    uint32_t            rsvd0;

    //Local Msg Info(total 32B)
    struct _MsgRW_t* next;            ///< pointer of next msg
    uint32_t           rsvd[7];
} MsgUpdtVac_t;
COMPILE_ASSERT(sizeof(MsgUpdtL2P_t) == 64, "shall be equal to MsgData_t size");
//--------Lut core Msgtype start
// Lut Msg Template
typedef struct _LutMsg_t
{
    //IPC info add from here
    MsgHdr_t            hdr;
    uint32_t            ipcParam[7];
    //logcal information add from here
    struct _LutMsg_t*   next;       ///< pointer of next msg
    uint32_t            localParam[7];   ///< message code specific parameters 0..6
} LutMsg_t;
COMPILE_ASSERT(sizeof(LutMsg_t) == 64, "size must be multiple of 64 bytes");

//--------Lut core Msgtype start
// Lut Msg Template
typedef struct _BufferMsg_t
{
    //IPC info add from here
    MsgHdr_t            hdr;
    uint32_t            ipcParam[7];
    //logcal information add from here
    struct _BufferMsg_t*   next;       ///< pointer of next msg
    uint32_t            localParam[7];   ///< message code specific parameters 0..6
} BufferMsg_t;
COMPILE_ASSERT(sizeof(BufferMsg_t) == 64, "size must be multiple of 64 bytes");

/// @brief NPD Msg Template
typedef struct _NpdMsg_t
{
    // IPC Info (total 32B)
    MsgHdr_t          hdr;
    uint32_t          ipcParam[7];

    // Local Msg Info (total 32B)
    struct _NpdMsg_t *next; ///< pointer of next msg
    union
    {
        uint32_t localParam[7];

        struct
        {
            uint32_t subOpCode;
            uint32_t paaAddr;
            uint32_t buffAddr;
            uint32_t puInfAddr;
            uint32_t auFmt;
            uint32_t die;
            uint32_t currBlk;
        } prInfo;
        struct
        {
            uint32_t subOpCode;
            uint32_t die;
            uint32_t plane;
            uint32_t ru;
            uint32_t type;
            uint32_t rsvd[2];
        } rfInfo;
    };
} NpdMsg_t;
COMPILE_ASSERT(sizeof(NpdMsg_t) == sizeof(LutMsg_t), "shall be equal to LutMsg_t size");

typedef struct _BufferReset_t
{
    MsgHdr_t  hdr;        ///< message common headers
    uint32_t  pHcmdMsg;
    uint32_t  fid    :8;
    uint32_t  qid    :8;
    uint32_t  rsvd0  :16;
    uint32_t  ipccParam[5];
    struct _BufferMsg_t* next;       ///< pointer of next msg
    uint32_t  rstStep;
    uint64_t  rstTime;
    uint32_t  rsvd[4];
} BufferReset_t;
COMPILE_ASSERT(sizeof(BufferReset_t) == 64, "size must be multiple of 64 bytes");


typedef struct _BufferSanitize_t
{
    IpcAdminCmdEntry_t   xferEntry;
    uint32_t             rsvd[8];
} BufferSanitize_t;
COMPILE_ASSERT(sizeof(BufferSanitize_t) == 64, "size must be multiple of 64 bytes");

typedef struct _BufferGetHDMInfo_t
{
    IpcAdminCmdEntry_t   xferEntry;
    uint32_t             rsvd[8];
} BufferGetHDMInfo_t;
COMPILE_ASSERT(sizeof(BufferGetHDMInfo_t) == 64, "size must be multiple of 64 bytes");

typedef struct _BufferAbortIo_t							 /// Misc Request from admin to other CPU
 {
     MsgHdr_t  hdr;
     uint32_t  subOp : 4;
     uint32_t  cmdId :10;
     uint32_t  rsvd0 :18;
     uint32_t  funId;
     uint32_t  qid;
     uint32_t  ipccParam[4];
     struct _BufferMsg_t* next;       ///< pointer of next msg
     uint32_t             rsvd[7];
 } BufferAbortIo_t;
COMPILE_ASSERT(sizeof(BufferAbortIo_t) ==  64, "size must be multiple of 64 bytes");

typedef struct _DataAbortIo_t							 /// Misc Request from admin to other CPU
 {
     MsgHdr_t  hdr;
     uint32_t  subOp : 4;
     uint32_t  cmdId :10;
     uint32_t  rsvd0 :18;
     uint32_t  funId;
     uint32_t  qid;
     uint32_t  ipccParam[4];
     struct _MsgData_t*   next;       ///< pointer of next msg
     uint32_t             rsvd[7];
 } DataAbortIo_t;
COMPILE_ASSERT(sizeof(DataAbortIo_t) ==  64, "size must be multiple of 64 bytes");

typedef struct _LutWriteMsg_t
{
    //IPC info add from here
    IpcIoCmdEntry_t     xferEntry;      ///< command entry used by IPC queue to send request
    uint32_t            ipcRsvd[2];
    //logcal information add from here
    struct _LutWriteMsg_t*   next;   ///< pointer of next msg
    uint32_t            puId     :8; // :0~255
    uint32_t            stream :4; // :0~15
    uint32_t            sevCnt   :8; // write cmd serviced LAA cnt
    uint32_t            wdrCnt   :12;// write divided reqCnt
    uint32_t*           pReq;
    uint32_t            rsvd[5];
} LutWriteMsg_t;
COMPILE_ASSERT(sizeof(LutWriteMsg_t) == sizeof(LutMsg_t), "size must equal to sizeof(LutMsg_t)");
typedef struct _LutAdminCmdMsg_t
{
    //IPC info add from here
    IpcAdminCmdEntry_t  xferEntry;      ///< command entry used by IPC queue to send request
    //logcal information add from here
    struct _LutWriteMsg_t*   next;   ///< pointer of next msg
    uint32_t            rsvd0;
    uint32_t*           pReq;
    LutAdminCmdStatus   sts;
    uint32_t            rsvd1;

} LutAdminCmdMsg_t;
COMPILE_ASSERT(sizeof(LutAdminCmdMsg_t) == sizeof(LutMsg_t), "size must equal to sizeof(LutMsg_t)");

typedef struct _LutDirectiveMsg_t
{
    IpcAdminCmdEntry_t  xferEntry;
    //logcal information add from here
    struct _LutMsg_t*   prev;       ///< pointer of prev msg
    struct _LutMsg_t*   next;       ///< pointer of next msg
    uint32_t            localParam[6];   ///< message code specific parameters 0..6
}LutDirectiveMsg_t;
COMPILE_ASSERT(sizeof(LutDirectiveMsg_t) == sizeof(LutMsg_t), "size must equal to sizeof(LutMsg_t)");

typedef struct
{
    IpcIoCmdEntry_t xferEntry;      ///< command entry used by IPC queue to send request
    uint32_t        reserved[2];
} IpcIOMsg_t;
COMPILE_ASSERT(sizeof(IpcIOMsg_t) == 32, "size must be multiple of 32 bytes for IPCC");
typedef struct
{
    IpcAdminCmdEntry_t xferEntry;      ///< command entry used by IPC queue to send request
} IpcAdmMsg_t;
COMPILE_ASSERT(sizeof(IpcAdmMsg_t) == 32, "size must be multiple of 32 bytes for IPCC");

typedef struct
{
    // Sysinfo request
    uint32_t           op            : 8;
    uint32_t           syncby        : 8;
    uint32_t           noCplEn       : 1;
    uint32_t           nandLockValid : 1;
    uint32_t           state_en      : 1;
    uint32_t           hostCmdId     : 5;
    uint32_t           status        : 8;

    uint32_t           outOpCode     :16;
    uint32_t           outCpuFunc    : 8;
    uint32_t           isMiCmd       : 1;
    uint32_t           rsvd2         : 7;

    uint32_t           area;
    uint32_t           identifier;
    uint32_t           pCallBack;
    uint32_t           rsvd[1];
} SiMsgReq_t;
COMPILE_ASSERT(sizeof(SiMsgReq_t) == 24, "size must be multiple of 24 bytes for IPCC");

//--------Lut core Msgtype end
/// @brief SysInfo message
typedef struct _MsgSI_t
{
    //IPC info add from here
    MsgHdr_t           hdr;
    // First DW Resreved for Admin IPC Message
    uint32_t           rsvd0;
    SiMsgReq_t         siReq;
    // Msg_t*             prev;       ///< pointer of next msg
    Msg_t*             next;       ///< pointer of next msg
    ///< message code specific parameters 0..6
    uint32_t           status;
    uint32_t           localParam[6];
} MsgSI_t;
COMPILE_ASSERT(sizeof(MsgSI_t) <= sizeof(Msg_t), "shall be less than Msg_t size");
/// @brief VSC message
typedef struct
{
    MsgHdr_t           hdr;        ///< message common header
    void*              pBuffer;    ///< buffer pointer
    uint32_t           subOpCode:16;
    uint32_t           rsvd0:    16;
    uint32_t           byteCount;  ///< transfer byte count
} MsgVsc_t;
COMPILE_ASSERT(sizeof(MsgVsc_t) <= sizeof(IpcAdminCmdEntry_t), "shall be less than IpcAdminCmdEntry_t size");

/// @brief Get Lba message
#if (PLP_SERVICE_TEST)
typedef struct
{
    MsgHdr_t           hdr;        ///< message common header
    void*              pBuffer;    ///< buffer pointer
    IpcCallback_t      pCallBack;
    void*              ctxEntry;
    uint32_t           subOpCode:16;
    uint32_t           nsid:16;

    uint32_t           sLbaL;
    uint32_t           maxNum;
    uint32_t           rangeLength:16;
    uint32_t           rsvd23_16  : 8;
    uint32_t           actionType : 8;
} MsgGetLba_t;
COMPILE_ASSERT(sizeof(MsgGetLba_t) <= sizeof(IpcAdminCmdEntry_t), "shall be less than Msg_t size");
#else
typedef struct
{
    MsgHdr_t           hdr;        ///< message common header
    void*              pBuffer;    ///< buffer pointer
    uint32_t           subOpCode:16;
    uint32_t           rsvd0:16;
    IpcCallback_t      pCallBack;
    void*              ctxEntry;
    uint32_t           nsid;

    uint32_t           sLbaL;
    uint32_t           sLbaH;
    uint32_t           maxNum;
    uint32_t           rangeLength:16;
    uint32_t           rsvd23_16  : 8;
    uint32_t           actionType : 8;
} MsgGetLba_t;
COMPILE_ASSERT(sizeof(MsgGetLba_t) <= sizeof(Msg_t), "shall be less than Msg_t size");
#endif

#if (PLP_SERVICE_TEST)
/// @brief Lba Status Information
typedef struct
{
    MsgHdr_t           hdr;        ///< message common header
    void*              pBuffer;    ///< buffer pointer
    IpcCallback_t      pCallBack;
    void*              ctxEntry;
    uint32_t           nsid;

    uint32_t           LID:8;
    uint32_t           LSP:4;
    uint32_t           rsv:2;
    uint32_t           isMiCmd:1;
    uint32_t           RAE:1;
    uint32_t           NUMDL:16;

    uint32_t           LSI:16;
    uint32_t           NUMDU:16;
} MsgLbaStatusInfo_t;
COMPILE_ASSERT(sizeof(MsgLbaStatusInfo_t) <= sizeof(IpcAdminCmdEntry_t), "shall be less than Msg_t size");
#else
/// @brief Lba Status Information
typedef struct
{
    MsgHdr_t           hdr;        ///< message common header
    void*              pBuffer;    ///< buffer pointer
    uint32_t           subOpCode:16;
    uint32_t           rsvd0:16;
    IpcCallback_t      pCallBack;
    void*              ctxEntry;
    uint32_t           nsid;

} MsgLbaStatusInfo_t;
COMPILE_ASSERT(sizeof(MsgLbaStatusInfo_t) <= sizeof(Msg_t), "shall be less than Msg_t size");
#endif
/// @brief Sanitize Information
typedef struct
{
    IpcAdminCmdEntry_t xferEntry;
} MsgSanitize_t;
COMPILE_ASSERT(sizeof(MsgSanitize_t) <= sizeof(Msg_t), "shall be less than Msg_t size");


typedef struct
{
    IpcIoCmdEntry_t xferEntry;      ///< command entry used by IPC queue to send request
    Error_t         error;
    uint32_t        reserved;
} IPCCDa2Hp_t;
COMPILE_ASSERT(sizeof(IPCCDa2Hp_t) == 32, "size must be multiple of 32 bytes");

typedef struct
{
    IpcIoCmdEntry_t xferEntry;      ///< command entry used by IPC queue to send request
    uint32_t        reserved[2];
} IPCCHp2Da_t;
COMPILE_ASSERT(sizeof(IPCCHp2Da_t) == 32, "size must be multiple of 32 bytes");

typedef struct
{
    MsgHdr_t        hdr;            ///< message common header
    IpcIoCmdEntry_t xferEntry;      ///< command entry used by IPC queue to send request
    uint32_t        reserved[1];
} IPCCAd2Da_t;
COMPILE_ASSERT(sizeof(IPCCAd2Da_t) == 32 , "size must be multiple of 32 bytes");

typedef union
{
    uint32_t dw[4];
    struct
    {
        // DW 0
        uint32_t     opCode     : OP_IPCBITS;
        uint32_t     sru        : RU_IPCBITS;
        uint32_t     puId       : OTHER_IPCBITS;
        // DW 1
        uint32_t     laa;
        // DW 2-3
        uint32_t     rsvd[2];
    };
}IPCCLut2Da_t;
COMPILE_ASSERT((sizeof(IPCCLut2Da_t) == 16), "IPCCLut2Da_t == 16 bytes");

typedef struct
{
    MsgHdr_t hdr;        ///< message common headers
    uint32_t  NSID;
    uint32_t  Offest_L;
    uint32_t  Offest_U;
    uint64_t  XferSize;
    uint32_t  debug        :1;
    uint32_t  hostCmdId    :10;
    uint32_t  reserved1    :21;
    IpcCallback_t       pCallBack;
}MsgLUT_t;
COMPILE_ASSERT(sizeof(MsgLUT_t) == 32 , "MsgLUT_t == 32 bytes");

typedef struct
{
    uint32_t   reserved0:19;   ///< reserved
    uint32_t   opcode:8;
    uint32_t   reserved1:5;     ///< reserved
    uint32_t   reserved2;
    uint64_t   cnt;

}MsgLut2Admin;
COMPILE_ASSERT(sizeof(MsgLut2Admin)== 16 , "MsgLut2Admin == 16 bytes");


typedef struct
{
    uint32_t   reserved0:19;    ///< reserved
    uint32_t   opcode:8;
    uint32_t   reserved1:5;     ///< reserved

    IpcCallback_t   pCallBack;       ///< From IpcAdminCmdEntry_t

    uint32_t   RS;              ///< Result Size

    uint32_t   EDG:8;          ///< EOM Data Generation
    uint32_t   ODP_P:1;         ///< Optional Data Present  (Printable Eye field)
    uint32_t   ODP_V:1;         ///< Optional Data Present  (Vendor Specific field)
    uint32_t   LSPFC:7;         ///< Log Specific Parameter Field Copy
    uint32_t   reserved2:15;    ///< reserved

    uint32_t   LSIC:16;         ///< Log Specific Identifier Copy
    uint32_t   reserved3:16;    ///< reserved

    uint32_t   DS;              ///< Descriptor Size

    uint32_t   MAXTB:16;        ///< Maximum Top Bottom
    uint32_t   MAXLR:16;        ///< Maximum Left Right

    uint32_t   Cnt;    ///< reserved
}MsgEom2Admin;
COMPILE_ASSERT(sizeof(MsgEom2Admin)== 32 , "MsgEom2Admin == 32 bytes");



typedef  struct
{
    MsgHdr_t   hdr;
    Error_t    error;
    uint32_t   reserved3[2];

    uint32_t   NSSF:8;
    uint32_t   SPSP0:8;
    uint32_t   SPSP1:8;
    uint32_t   SECP:8;

    uint32_t   Length;
    uint32_t*  BufferAdr;
    uint32_t   reserved8;

}TcgMsg_t;


typedef struct
{
    MsgHdr_t  hdr;        ///< message common headers
    uint32_t  fId;
    uint32_t  cmdId;
    uint32_t  sqId;
    uint32_t  reserved[4];
}MsgAbort_t;
COMPILE_ASSERT(sizeof(MsgLUT_t) == 32 , "MsgLUT_t == 32 bytes");

typedef struct
{
    MsgHostHdr_t  hdr;
    IpcCallback_t pCallBack;

    IpcOpc_t  opc:8;
    uint32_t  Quality:2;
    uint32_t  Action:2;
    uint32_t  reserved2:20;

    uint32_t  Target:16;
    uint32_t  reserved3:16;

    uint32_t  LPOL:16;
    uint32_t  LPOU:16;

    uint32_t  reserved[3];
}MsgEye_t;
COMPILE_ASSERT(sizeof(MsgEye_t) == 32 , "MsgEye_t == 32 bytes");

typedef struct
{
    MsgHdr_t  hdr;        ///< message common headers
    uint32_t  pHcmdMsg;
    uint32_t  ipccParam[6];
} MsgMisc_t;
COMPILE_ASSERT(sizeof(MsgMisc_t) ==  sizeof(IpcIOMsg_t) , "Do NOT Change!");

typedef struct
{
    MsgHdr_t  hdr;        ///< message common headers
    uint32_t  pHcmdMsg;
    uint32_t fid    : 8;
    uint32_t qid    : 8;
    uint32_t rsvd   : 16;
    uint32_t ipccParam[5];
} MsgReset2Da_t;
COMPILE_ASSERT(sizeof(MsgReset2Da_t) ==  sizeof(IpcIOMsg_t) , "Do NOT Change!");

typedef struct
{
    MsgHdr_t  hdr;        ///< message common headers
    uint32_t  pHcmdMsg;
    uint32_t  fid    :8;
    uint32_t  qid    :8;
    uint32_t  rsvd   :16;
    uint32_t  ipccParam[5];
} MsgReset2Buffer_t;
COMPILE_ASSERT(sizeof(MsgReset2Buffer_t) ==  sizeof(IpcIOMsg_t), "Do NOT Change!");

typedef struct
{
    MsgHdr_t  hdr;        ///< message common headers
    uint32_t  pHcmdMsg;
    uint32_t  fid    :8;
    uint32_t  qid    :8;
    uint32_t  rsvd   :16;
    uint32_t  ipccParam[5];
} MsgReset2Hp_t;
COMPILE_ASSERT(sizeof(MsgReset2Hp_t) ==  32 , "Do NOT Change!");

typedef struct      /// Misc Request from admin to other CPU
{
    MsgHdr_t  hdr;
    uint32_t  subOp : 4;
    uint32_t  cmdId :10;
    uint32_t  rsvd  :18;
    uint32_t  funId;
    uint32_t  qid;
    uint32_t  ipccParam[4];
 }MsgAbort2Buffer_t;
COMPILE_ASSERT(sizeof(MsgAbort2Buffer_t) ==  sizeof(IpcIOMsg_t), "Do NOT Change!");

typedef struct      /// Misc Request from admin to other CPU
{
    MsgHdr_t  hdr;
    uint32_t  subOp : 4;
    uint32_t  cmdId :10;
    uint32_t  rsvd  :18;
    uint32_t  funId;
    uint32_t  qid;
    uint32_t  ipccParam[4];
 }MsgAbort2Data_t;
COMPILE_ASSERT(sizeof(MsgAbort2Data_t) ==  sizeof(IpcIOMsg_t), "Do NOT Change!");

typedef __unaligned union MsgTracelogHdr_t
{
    uint32_t all;
    __unaligned struct
    {
        uint32_t              opCode;
    } b;
} MsgTracelogHdr_t;
COMPILE_ASSERT(sizeof(MsgTracelogHdr_t) == 4, "size must be 4 bytes");
typedef struct
{
    MsgTracelogHdr_t    hdr;        ///< message common header
    Error_t             error;      ///< error code
    union
    {
        struct
        {
            uint32_t    cpuId;          /** cpu Id (0..9) */
            uint32_t    slot;           /** slot Id (0..1) */
        } wr;
        struct
        {
            uint32_t    bufferAddr;         /** address to buffer for read */
            uint16_t    serialPageId;       /** sequnece page Id*/
            uint16_t    numberOfPage;       /** the number of pages to read */
        } rd;
        struct
        {
            uint32_t    blockId;             /** block Id to erase */
        } er;
    };
} MsgTraceLog_t;
COMPILE_ASSERT(sizeof(MsgTraceLog_t) == 16, "Do NOT change!");
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
