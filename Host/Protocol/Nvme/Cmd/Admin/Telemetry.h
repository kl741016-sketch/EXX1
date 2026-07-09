/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

#pragma once
//-----------------------------------------------------------------------------
//  include header files:
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "NvmeGetLogPage.h"
#include "NvmeStatusCodes.h"
#include "NvmeCmds.h"
#include "HalNvmeDatm.h"

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
#define TELEMETRY_DATABYTE_UNIT     (512)
#define TEL_HEADER_SIZE             (512)
#define TEL_FORMAT_VERSION          (0x00010000)
#define TELHI_BUF_SIZE              (0x200000) //2 MiB
#define TELCI_BUF_SIZE              (0x200000) //2 MiB
#define TELHI_MAX_TRANSFER_SIZE     (128 * KBYTE)
#define TELCI_MAX_TRANSFER_SIZE     (128 * KBYTE)

//-----------------------------------------------------------------------------
//  Telemetry Host:
//-----------------------------------------------------------------------------
// Area 1 (TBD)
#define TELHI_AREA1_SIZE            (0)
#define TELHI_AREA1_OFFSET          (TEL_HEADER_SIZE)

// Area 2
#define TELHI_FEATURE_SIZE          (0x100)   //256
#define TELHI_AREA2_RSVD0           (0x100)   //256
#define TELHI_SMART_SIZE            (0x200)   //512
#define TELHI_ERROR_SIZE            (0x800)   //2048
#define TELHI_IDEN_CTRL_SIZE        (0x1000)  //4096
#define TELHI_IDEN_NS_SIZE          (0x1000)  //4096
#define TELHI_NS_MANAGE_SIZE        (0xC00)   //3072
#define TELHI_AREA2_RSVD1           (0x1000)  //4096

#define TELHI_AREA2_SIZE            (TELHI_FEATURE_SIZE + TELHI_AREA2_RSVD0 +TELHI_SMART_SIZE + TELHI_ERROR_SIZE + TELHI_IDEN_CTRL_SIZE + TELHI_IDEN_NS_SIZE + TELHI_NS_MANAGE_SIZE + TELHI_AREA2_RSVD1)
#define TELHI_AREA2_OFFSET          (TELHI_AREA1_OFFSET + TELHI_AREA1_SIZE)

#define TELHI_FEATURE_OFFSET        (TELHI_AREA2_OFFSET                                              )
#define TELHI_SMART_OFFSET          (TELHI_FEATURE_OFFSET    + TELHI_FEATURE_SIZE + TELHI_AREA2_RSVD0)
#define TELHI_ERROR_INFO_OFFSET     (TELHI_SMART_OFFSET      + TELHI_SMART_SIZE                      )
#define TELHI_IDEN_CTRL_OFFSET      (TELHI_ERROR_INFO_OFFSET + TELHI_ERROR_SIZE                      )
#define TELHI_IDEN_NS_OFFSET        (TELHI_IDEN_CTRL_OFFSET  + TELHI_IDEN_CTRL_SIZE                  )
#define TELHI_NS_MANAGE_OFFSET      (TELHI_IDEN_NS_OFFSET    + TELHI_IDEN_NS_SIZE                    )

// Area 3
#define TELHI_AREA3_OFFSET          (TELHI_AREA2_OFFSET + TELHI_AREA2_SIZE)
#define TELHI_WLL_RAM_SIZE          (65536)
#define TELHI_TRACELOG_DRAM_SIZE    (983040)
#define TELHI_AREA3_SIZE            (TELHI_WLL_RAM_SIZE + TELHI_TRACELOG_DRAM_SIZE)
#define TELHI_TRACELOG_DRAM_OFFSET  (TELHI_AREA3_OFFSET + TELHI_WLL_RAM_SIZE)

//Area 4
#define TELHI_AREA4_OFFSET          (TELHI_AREA3_OFFSET + TELHI_AREA3_SIZE)
#define TELHI_TRACELOG_SLOT0_SIZE   (58720256)
#define TELHI_TRACELOG_SLOT1_SIZE   (29360128)
#define TELHI_WLL_NAND_SIZE         (179404800)
#define TELHI_AREA4_SIZE            (TELHI_TRACELOG_SLOT0_SIZE + TELHI_TRACELOG_SLOT1_SIZE + TELHI_WLL_NAND_SIZE)

#define TELHI_TRACELOG_SLOT0_OFFSET (TELHI_AREA4_OFFSET)
#define TELHI_TRACELOG_SLOT1_OFFSET (TELHI_TRACELOG_SLOT0_OFFSET + TELHI_TRACELOG_SLOT0_SIZE)
#define TELHI_WLL_NAND_OFFSET       (TELHI_TRACELOG_SLOT1_OFFSET + TELHI_TRACELOG_SLOT1_SIZE)

#define TELHI_MAX_PAYLOADSIZE       (TEL_HEADER_SIZE + TELHI_AREA1_SIZE + TELHI_AREA2_SIZE + TELHI_AREA3_SIZE + TELHI_AREA4_SIZE)

//Remain Area
#define TELHI_SLOT0_FIRST_OFFSET    (TELHI_AREA4_OFFSET)
#define TELHI_SLOT1_FIRST_OFFSET    (TELHI_SLOT0_FIRST_OFFSET + TELHI_MAX_TRANSFER_SIZE)
#define TELHI_WLL_FIRST_OFFSET      (TELHI_SLOT1_FIRST_OFFSET + TELHI_MAX_TRANSFER_SIZE)
#define TELHI_REMAIN_OFFSET         (TELHI_WLL_FIRST_OFFSET   + TELHI_MAX_TRANSFER_SIZE)
#define TELHI_COPY_BUF_OFFSET       (TELHI_REMAIN_OFFSET      + TELHI_MAX_TRANSFER_SIZE)
#define TELHI_REMAIN_SIZE           (TELHI_BUF_SIZE - TELHI_REMAIN_OFFSET)

//-----------------------------------------------------------------------------
//  Telemetry Controller:
//-----------------------------------------------------------------------------
//Area 1
#define TELCI_DFIDATA_SIZE          (0x128)  //296
#define TELCI_AREA1_RSVD_SIZE       (0xD8)   //216
#define TELCI_AREA1_SIZE            (TELCI_DFIDATA_SIZE + TELCI_AREA1_RSVD_SIZE)

#define TELCI_AREA1_OFFSET          (TEL_HEADER_SIZE   )
#define TELCI_DFIDATA_OFFSET        (TELCI_AREA1_OFFSET)

//Area 2
#define TELCI_BAD_BLOCK_SIZE        (0x2200) //8704
#define TELCI_PLP_MARKER_SIZE       (0x1000) //4096
#define TELCI_PLP_EXCEPTION_SIZE    (0x5000) //20480
#define TELCI_AREA2_SIZE            (TELCI_BAD_BLOCK_SIZE + TELCI_PLP_MARKER_SIZE + TELCI_PLP_EXCEPTION_SIZE)

#define TELCI_AREA2_OFFSET          (TELCI_AREA1_OFFSET + TELCI_AREA1_SIZE)
#define TELCI_BAD_BLOCK_OFFSET      (TELCI_AREA2_OFFSET)
#define TELCI_PLP_MARKER_OFFSET     (TELCI_BAD_BLOCK_OFFSET  + TELCI_BAD_BLOCK_SIZE )
#define TELCI_PLP_EXCEPTION_OFFSET  (TELCI_PLP_MARKER_OFFSET + TELCI_PLP_MARKER_SIZE)

//Area 3
#define TELCI_MINIDUMP_SIZE         (0x80000 * 2) //524288 * 2 = 1 MiB
#define TELCI_AREA3_SIZE            (TELCI_MINIDUMP_SIZE)
#define TELCI_AREA3_OFFSET          (TELCI_AREA2_OFFSET + TELCI_AREA2_SIZE)
#define TELCI_MINIDUMP_OFFSET       (TELCI_AREA3_OFFSET)

//Area 4
#define TELCI_FULLDUMP_SIZE         (0x6400000) //104857600
#define TELCI_AREA4_SIZE            (TELCI_FULLDUMP_SIZE)
#define TELCI_AREA4_OFFSET          (TELCI_AREA3_OFFSET + TELCI_AREA3_SIZE)
#define TELCI_FULLDUMP_OFFSET       (TELCI_AREA4_OFFSET)

#define TELCI_MAX_PAYLOADSIZE       (TEL_HEADER_SIZE + TELCI_AREA1_SIZE + TELCI_AREA2_SIZE + TELCI_AREA3_SIZE + TELCI_AREA4_SIZE)

//Remain Area
#define TELCI_FULLDUMP_FIRST_OFFSET (TELCI_AREA4_OFFSET)
#define TELCI_REMAIN_OFFSET         (TELCI_FULLDUMP_FIRST_OFFSET + TELCI_MAX_TRANSFER_SIZE + 16 * KBYTE)
#define TELCI_COPY_BUF_OFFSET       (TELCI_REMAIN_OFFSET + TELCI_MAX_TRANSFER_SIZE)

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
typedef enum
{
    Lut_Bitmap = 0,
    Host_Bitmap,
    Extra_Bitmap,
    B0_Bitmap,
    Buff_Bitmap,
    Da1_Bitmap
}Tel_Bitmap;

typedef enum
{
    Host_Main_CtrlBitmap = 0,
    Data_Main_CtrlBitmap,
    Buff_CtrlBitmap,
    // Data1_CtrlBitmap,
    Media_CtrlBitmap,
    Media_Para0_CtrlBitmap,
    Lut_CtrlBitmap,
    Media_Para1_CtrlBitmap,
    Admin_Main_CtrlBitmap,
    Extra_Main_CtrlBitmap,
}TelCtrl_Bitmap;

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef struct
{
    uint8_t*   pTelemetryHostInitBuffer;
    uint8_t*   pTelemetryCtrlInitBuffer;
    uint8_t*   pJsonBuffer;

    uint32_t   gTeleCore_BitMap :  8;
    uint32_t   Reserved         : 24;
} NvmeTelemetryMgr_t;

#pragma pack(1)
typedef struct {
    uint32_t        Version;                          ///< Telemetry Format Version[3:0]
    uint32_t        ErrBitmap;                        ///< Error Cause Bitmap[7:4]
    uint32_t        OpMode;                           ///< FW Operation Mode[11:8]
    uint32_t        PowerSec;                         ///< Power-on Seconds[14:11]
    uint8_t         Reserved75[112];                  ///< Reserved Byte[127:15]
} TelemetryReasonId_t;
#pragma pack()
COMPILE_ASSERT(sizeof(TelemetryReasonId_t) == 128, "must be 128 bytes");


/// @brief NVMe Admin Get Log Page - Telemetry Host/Controller-Initiated Log Header(Log Identifier 07h/08h)
#pragma pack(1)
typedef struct
{
    uint8_t                     LogPageId;                ///< Identify Host-initiated or Controller initiated Byte[0]
    uint8_t                     reserved1[3];             ///< reserved Byte[3:1]
    uint32_t                    reserved4:8;              ///< reserved Byte[4]
    uint32_t                    IEEE:24;                  ///< IEEE OUI Identifier Byte[7:5]
    uint16_t                    Area1LastBlk;             ///< Telemetry Host/Controller-Initiated Data Area 1 Last Block Byte[9:8]
    uint16_t                    Area2LastBlk;             ///< Telemetry Host/Controller-Initiated Data Area 2 Last Block Byte[11:10]
    uint16_t                    Area3LastBlk;             ///< Telemetry Host/Controller-Initiated Data Area 3 Last Block Byte[13:12]
    uint16_t                    reserved14;               ///< reserved Byte[16:14]
    uint32_t                    Area4LastBlk;             ///< Telemetry Host/Controller-Initiated Data Area 4 Last Block Byte[19:16]
    uint8_t                     reserved20[362];
    uint8_t                     LogAvailable;             ///< Telemetry Controller-Initiated Data Available Byte[382]
    uint8_t                     LogGenerateCnt;           ///< Telemetry Controller-Initiated Data Generation Number[383]
    TelemetryReasonId_t         ReasonID;                 ///< Reason Identifier[511:384]
} LogPageTelemetryHeader_t;
#pragma pack()
COMPILE_ASSERT(sizeof(LogPageTelemetryHeader_t) == 512, " Telemetry Host/Controller-Initiated Log Header size shall be 512");

#pragma pack(1)
typedef struct
{
    uint32_t      AsyncEventConfig;          // Asynchronous Event Configuration
    uint16_t      OverTempThreshold;         // Over Temperature Threshold
    uint16_t      UnderTempThreshold;        // Under Temperature Threshold
    uint32_t      NumberOfQueues;            // number Of Queues
    uint64_t      Timestamp;                 // Timestamp
    uint8_t       reserved[236];             // reserved Byte
}Tel_Feature_t;
#pragma pack()
COMPILE_ASSERT(sizeof(Tel_Feature_t) == 256, " Telemetry Host/Controller-Initiated Feature Setting be 256");

/// @brief Parameter Error Location: indicates byte and bit of command parameter error is associated with
#pragma pack(1)
typedef union
{
    uint16_t all;
    struct
    {
        uint16_t ByteLoc : 8;  ///< Byte in command that contained the error bits[7:0]
        uint16_t BitLoc : 3;   ///< Bit in command that contained the error bits[10:8]
        uint16_t reserved : 5; ///< reserved bits[15:11]
    } b;
} ParameterErrorLocation_t;
#pragma pack()
COMPILE_ASSERT((sizeof(ParameterErrorLocation_t) == 2), "ParameterErrorLocation_t size shall be 2");


#pragma pack(1)
typedef struct
{
    uint64_t                 LBA;                     // Asynchronous Event Configuration
    uint64_t                 Specific;                // Command Specific Information
    uint32_t                 PowerOnSec;              // Power-on Seconds
    uint32_t                 PowerOnCnt;              // Power-on Count
    uint32_t                 NSID;                    // Namespace ID
    uint16_t                 SQID;                    // Submission Queue ID
    uint16_t                 CMDID;                   // Command ID
    uint16_t                 StatusField;             // Status Field
    ParameterErrorLocation_t EQID;                    // EQID (Parameter Error Location)
    uint8_t                  VSIA;                    // Vendor Specific Information Available
    uint8_t                  Error;                   // Error Type
    uint8_t                  Reserved38[2];
}Tel_Error_t;
#pragma pack()
COMPILE_ASSERT(sizeof(Tel_Error_t) == 40, " Telemetry Host/Controller-Initiated Error Information be 40");




#pragma pack(1)
typedef struct
{
    uint64_t      NGUID_L;
    uint64_t      NGUID_H;
    uint8_t       Reserved16[24];              // Reserved Byte[39:16]
    uint64_t      Capacity;                    // Capacity
    uint64_t      NVM_Capacity;                // NVM Capacity
    uint64_t      Utilization;                 // Utilization
    uint32_t      State;                       // State (0:NOT_EXIST 1:ALLOCATED 2:ACTIVE)
    uint8_t       Reserved68[4];               // Reserved Byte[71:68]
    uint8_t       FLBAS;
    uint8_t       Reserved38[15];
}Tel_NS_Infr_t;
#pragma pack()
COMPILE_ASSERT(sizeof(Tel_NS_Infr_t) == 88, " Telemetry Host/Controller-Initiated Namespace Management Information be 88");

typedef struct
{
    // composite temperature
    uint8_t     compositeTemp;
    uint8_t     comMaxTemp;
    uint8_t     comMinTemp;
    uint8_t     comMaxWllTemp;
    uint8_t     comMinWllTemp;
    uint8_t     comMaxWllLifeTemp;
    uint8_t     comMinWllLifeTemp;
    uint8_t     rsvd0;

    // SoC temperature
    uint8_t     socAvgTemp;
    uint8_t     socMaxTemp;
    uint8_t     socMinTemp;
    uint8_t     socMaxWllTemp;
    uint8_t     socMinWllTemp;
    uint8_t     socMaxWllLifeTemp;
    uint8_t     socMinWllLifeTemp;
    uint8_t     rsvd1;

    // NAND Temperature
    uint8_t     nandAvgTemp;
    uint8_t     nandMaxTemp;
    uint8_t     nandMinTemp;
    uint8_t     nandMaxWllTemp;
    uint8_t     nandMinWllTemp;
    uint8_t     nandMaxWllLifeTemp;
    uint8_t     nandMinWllLifeTemp;
    uint8_t     rsvd2;

    uint32_t    thmlThrottlingCnt;
    uint32_t    thmlThrottleStartCnt; //Not support
    uint32_t    thmlThrottlingTime;
    uint32_t    thmlHeavyThrottleTempTime; //Not support
    uint32_t    warnComTempTime;
    uint32_t    critComTempTime;

}Thermostat_t;
COMPILE_ASSERT(sizeof(Thermostat_t) == 48, "Thermostat is 48 bytes");

#if 0
typedef struct
{
    uint8_t       planeErrInfo_initBadBlockCount;
    uint8_t       planeErrInfo_programFailCount;
    uint8_t       planeErrInfo_eraseFailCount;
    uint8_t       planeErrInfo_retryReadFailCount;
    uint8_t       planeErrInfo_bbReadVerifyErrCount;
}PlaneErrInfo;

typedef struct
{
    uint32_t      tlc_erase_count_among_pu;
    uint32_t      tlc_maximum_erase_count_among_pu;
    uint32_t      tlc_minimum_erase_count_among_pu;
    uint32_t      tlc_average_erase_count_among_pu;
}TLCErsCntInfo;

typedef struct
{
    uint32_t      Initial_Bad_Block_Count;
    uint32_t      Program_Status_Fail_Count;
    uint32_t      Erase_Status_Fail_Count;
    uint32_t      RetryRead_Status_Fail_Count;
    uint32_t      Heroic_Recovery_Count;
    uint32_t      Read_back_Fail_Count;
}ChipErrInfo;

typedef struct
{
    uint16_t      Program_Status_Fail_Count;
    uint16_t      Retry_Read_Fail_Count;
}TLCBadBlkInfo;

#pragma pack(1)
typedef struct
{
    uint32_t      initPhysicalBBCount;
    uint32_t      grownPhysicalBBCount;
    uint32_t      minReqClusterCount;
    uint32_t      clusterCount_available_INITIAL;
    uint32_t      clusterCount_op_INITIAL;
    uint32_t      clusterCount_available_CURRENT;
    uint32_t      clusterCount_op_CURRENT;
    uint32_t      activeBlockCount_HostDst_and_GCDst;
    uint32_t      activeBlockCount_NAND_FTL_Block;
    uint32_t      activeBlockCount_NAND_PLP_Block;
    uint32_t      activeBlockCount_NAND_SYSINFO_Block;
    uint32_t      allocateCount_HostDst_and_GCDst;
    uint32_t      allocateCount_NAND_FTL_Block;
    uint32_t      allocateCount_NAND_PLP_Block;
    uint32_t      allocateCount_NAND_SYSINFO_Block;
    uint32_t      NAND_PreErase_Block_Erase_Fail_Count;
    uint32_t      NAND_FTL_and_PLP_Block_Erase_Fail_Count;
    uint32_t      NAND_SYSINFO_Block_Erase_Fail_Count;
    uint32_t      NAND_HOST_Block_Program_Fail_Count;
    uint32_t      NAND_GC_Block_Program_Fail_Count;
    uint32_t      NAND_FTL_Block_Program_Fail_Count;
    uint32_t      NAND_SYSINFO_Block_Program_Fail_Count;
    uint32_t      Host_and_GC_Block_RS_Correction_Request_Count;
    uint32_t      Host_and_GC_Block_RS_Correction_Fail_Count;
    uint32_t      FTL_Block_RS_Correction_Request_Count;
    uint32_t      FTL_Block_RS_Correction_Fail_Count;
    uint32_t      PLP_Block_RS_Correction_Request_Count;
    uint32_t      PLP_Block_RS_Correction_Fail_Count;
    PlaneErrInfo  Plane_Error_info[512];
    uint32_t      freeBlockCounUserData[256];
    uint32_t      Erase_Count_Maximum_div_block;
    uint32_t      Erase_Count_Minimum_div_block;
    uint32_t      Erase_Count_Average_div_block;
    uint32_t      Erase_Count;
    uint8_t       Die_state[256];
    TLCErsCntInfo Erase_Count_Info_TLC_RU[256];
    uint32_t      Erase_Count_Info_of_Die[256];
    uint32_t      per_plane_bad_block_count_TLC_RU[512];
    uint32_t      SysInfo_Block_Erase_Count;
    uint32_t      FTL_Block_Erase_Count;
    uint32_t      TraceLog_Block_Erase_Count_Slot0;
    uint32_t      TraceLog_Block_Erase_Count_Slot1;
    ChipErrInfo   Chip_Error_info[256];
    uint32_t      Total_RU_Count_HDM_Current[256];
    uint32_t      max_blocks;
    uint32_t      refreshed_sectors;
    uint32_t      scrubbed_blocks;
    uint32_t      scrubbed_sectors;
    uint32_t      scrub_period;
    uint32_t      waf_x100;
    // Reserved_cold_data_move_sectors TBD
    // Reserved_cold_data_move_blocks  TBD
    // Reserved_gc_block_count         TBD
    // Reserved_gc_freed_sectors       TBD
    // Reserved_invalid_sectors        TBD
    // Reserved_max_block_cycles       TBD
    // Reserved_min_block_cycles       TBD
    // Reserved_valid_sectors          TBD
    TLCBadBlkInfo TLC_grown_logical_Bad_Block_with_UNC[256];
}Block;
#pragma pack()
COMPILE_ASSERT(sizeof(Block) == 19368, " 19368 Byte");
#endif

#pragma pack(1)
typedef struct
{
    // Basic Management
    uint64_t    BMCmdCnt;
    uint32_t    BMFailCnt;

    // ARP command
    uint64_t    ARPCmdCnt;
    uint32_t    ARPCmdAddrIllegalCnt;
    uint32_t    ARPCmdArbiLostCnt;
    uint32_t    ARPCmdOthersCnt;

    // SMBus Abort Source
    uint32_t    AbortTimeoutCnt;
    uint32_t    AbortSlvRdCnt;
    uint32_t    AbortSlvARBLostCnt;
    uint32_t    AbortSlaveFlushTx;
    uint32_t    AbortARBLostCnt;
    uint32_t    AbortMasterDisCnt;
}Stat_Smbus_t;
#pragma pack()
COMPILE_ASSERT(sizeof(Stat_Smbus_t) == 56, " Statistical Stat_Smbus_t shall be 56");

/// @brief NVMe Admin Get Log Page - Telemetry Host Log (Log Identifier 07h)
#if 0
#pragma pack(1)
typedef struct
{
    union
    {
        uint8_t All[TELHI_BUF_SIZE];
        struct
        {
            LogPageTelemetryHeader_t  header;
            union
            {
                uint8_t               Area1[TELHI_AREA1_SIZE];
                struct
                {
                    uint8_t           feature[TEL_FEATURE_SIZE];
                    uint8_t           smartClr[TEL_SMART_CLR_SIZE];
                    uint8_t           fwSlot[TEL_FW_SLOT_SIZE];
                    uint8_t           smartInfo[TEL_SMART_SIZE];
                    uint8_t           errorInfo[TEL_ERROR_SIZE];
                    uint8_t           deviceProp[TEL_DEVICE_SIZE];
                    uint8_t           idenControl[TEL_IDEN_CTRL_SIZE];
                    uint8_t           idenNamespace[TEL_IDEN_NS_SIZE];
                    uint8_t           namespace[TEL_NS_MANAGE_SIZE];
                    uint8_t           plp[TEL_PLP_MARKER_SIZE];
                    uint8_t           badBlock[TEL_BAD_BLOCK_SIZE];
                };
            };
            union
            {
                uint8_t               Area2[TELHI_AREA2_SIZE];
                struct
                {
                    uint8_t           dramWLL[TELHI_WLL_RAM_SIZE];
                    uint8_t           dramTraceLog[TELHI_TRACELOG_DRAM_SIZE];
                };
            };

            uint8_t                   Area3[TELHI_REMAIN_SIZE];
        };
    };

} LogPageTelemetryHost_t;
#pragma pack()
COMPILE_ASSERT(sizeof(LogPageTelemetryHost_t) == TELHI_BUF_SIZE, " Telemetry Host Log Header size shall be xxx");
#endif

typedef struct
{
    uint32_t  tableTag;
    uint32_t  numEntries;
    uint64_t  resv;
    uint32_t  eraseFailCnt;
    uint32_t  progFailCnt;
    uint32_t  readFailCnt;
    uint32_t  rsvd;
}BadBlockHead_t;
COMPILE_ASSERT(sizeof(BadBlockHead_t) == 32, "size shall be 32 Byte");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern  NvmeTelemetryMgr_t  gTelemetryMgr;



//-----------------------------------------------------------------------------
//-------- STCM Shared Variables
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//-------- DRAM Shared Variables
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
Error_t GetLogPageCmdSupportedTelemetryHost(HostAdminCmdCtx_t* pHostCmd, LogPageTelemetryHeader_t* pLogPage, NvmeAdminGetLogPageCommand_t* pCdb ,uint64_t transferSize, uint32_t funId, uint32_t NSID);
void AplTelemetry_OneTimeInit(void);
void NvmeCmd_TelemetryMsg(IpcAdminStatusEntry_t* pMsg);
void Update_Telemetry_Rst_Info(HostResetMode_t resetType, uint8_t ioCheck);
void Update_PCIe_CorErr_Sts(uint32_t aerStat);
Error_t GetLogPageCmdSupportedTelemetryController(HostAdminCmdCtx_t* pHostCmd, LogPageTelemetryHeader_t* pLogPage, NvmeAdminGetLogPageCommand_t* pCdb ,uint64_t transferSize, uint32_t funId, uint32_t NSID);
Error_t DumpTeleCtrlDedLog(uint8_t* pBufferAddress);

//-----------------------------------------------------------------------------
//  Inline function reference
//-----------------------------------------------------------------------------

