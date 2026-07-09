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
/***********************************************************************************
*
* @file Ipc.h
*
* The IPC Queue module header file.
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
#include "HalIpcc.h"
#include "DeviceTypes.h"
#include "ErrorCodes.h"
#include "MrvlVuCmd.h"
#include "HalFwQueueMgr.h"
#include "HalCpu.h"
#include "FwConfig.h"
#include "HalNvme.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//#define MEDIA_IPC_SOFT_TEST

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define DATA_SECTION_IPCCQ_INIT_DONE_BMP        ATTR_SECTION(ipccq_init_done_bmp_data)
#define DATA_SECTION_IPCCQ_BMP                  ATTR_SECTION(ipccq_bmp_data)
#define IPCC_H2ENGINE_EN                    TRUE
#define IPCC_FTL_EN                         TRUE

// Init Flag
#define SYNC_TIMEOUT_US                     (30 * 1000 * 1000) // 30s Sync CPU Time Out
#define SYNC_LUT_W_MEDIA_FLAG              DWTAG2HEX('E', 'W', 'M', 'F')
#define SYNC_BUFFER_W_LUT_FLAG             DWTAG2HEX('E', 'W', 'L', 'F')
#define SYNC_FTL_BUFFER_W_LUT_FLAG         DWTAG2HEX('E', 'W', 'F', 'F')
#define SYNC_LUT_W_BUFF_FLAG               DWTAG2HEX('E', 'W', 'B', 'F')

#define OP_IPCBITS                         (8)
#define RU_IPCBITS                         (11)
#define WL_IPCBITS                         (9)
#define CORE_IPCBITS                       (4)
#define OTHER_IPCBITS                      (13)
#define OTHER_SHIFT                        (OP_IPCBITS + RU_IPCBITS)

#define CANDPU_IPCBITS                     (12)
#define CANDSEL_IPCBITS                    (1)
#define OTHER_CAN_SHIFT                    (OP_IPCBITS + RU_IPCBITS + CANDPU_IPCBITS)

#define ERR_RU_IPCBITS                     (RU_IPCBITS)
#define ERR_PU_IPCBITS                     (8)
#define ERR_PL_IPCBITS                     (2)
#define ERR_HL_IPCBITS                     (1)
#define ERR_MK_IPCBITS                     (1)

#define ERR_RU_SHIFT                       (OP_IPCBITS)
#define ERR_PU_SHIFT                       (OP_IPCBITS + ERR_RU_IPCBITS)
#define ERR_PL_SHIFT                       (OP_IPCBITS + ERR_RU_IPCBITS + ERR_PU_IPCBITS)
#define ERR_HL_SHIFT                       (OP_IPCBITS + ERR_RU_IPCBITS + ERR_PU_IPCBITS + ERR_PL_IPCBITS)
#define ERR_MK_SHIFT                       (OP_IPCBITS + ERR_RU_IPCBITS + ERR_PU_IPCBITS + ERR_PL_IPCBITS + ERR_HL_IPCBITS)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// Ipc Queue ID type definition
typedef enum
{
///|--------------------------------------------------------------------------------------|
///|      IPCC Queue Name      |          CPU is SQ         |          CPU is CQ          |
///|===========Admin===========|============================|=============================|

    cIpccQ_Ad2Ex_AdCmd,
    cIpccQ_Ad2Hp_AdCmd,      //| Admin          Core        | Host Protocol Core          |
    cIpccQ_Ad2Hp_IoCmd,      //| Admin          Host
    cIpccQ_Ad2Da0_AdCmd,     //| Admin          Core        | Data0         Core          |
    cIpccQ_Ad2Da1_AdCmd,     //| Admin          Core        | Data1         Core          |
    cIpccQ_Ad2Lut_AdCmd,     //| Admin          Core        | Lut           Core          |
    cIpccQ_Ad2Buffer_AdCmd,
    cIpccQ_Ad2B0_AdCmd,      //| Admin          Core        | Backend       Core  Zero    |
    cIpccQ_Ad2B1_AdCmd,      //| Admin          Core        | Backend       Core  One     |
    cIpccQ_Ad2B2_AdCmd,      //| Admin          Core        | Backend       Core  Two     |
    //Sync
    cIpccQ_Ad2Ex_SyncCmd,    //| Admin          Core        | Extra         Core          |   //8
    // Tracelog
    cIpccQ_Ad2Ex_TraceLogCmd,   //| Admin          Core        | Extra         Core          |
    cIpccQ_Ad2Ex_TraceLogFlushShutdown, //| Admin  Core        | Extra         Core          |
    cIpccQ_Ad2Ex_TraceLogRead,  //| Admin          Core        | Extra         Core          |
    cIpccQ_Ad2Ex_TraceLogActive,   //| Admin          Core     | Extra         Core          |
    // Plp Marker
    cIpccQ_Ad2Hp_PlpMrk,     //| Admin          Core        | Host Protocol Core          |

///|--------------------------------------------------------------------------------------|
///|      IPCC Queue Name      |          CPU is SQ         |          CPU is CQ          |
///|=======Host protocol=======|============================|=============================|
    //Admin
    cIpccQ_Hp2Ad_AdCmd,      //| Host Protocol  Core        | Admin         Core          |
    cIpccQ_Hp2Ad_IoCmd,      //| Host Protocol  Core        | Admin         Core          |
    cIpccQ_Hp2Ad_LatMonCmd,
    cIpccQ_Hp2Ad_CrDeQueue,
    //Sync
    cIpccQ_Hp2Ex_SyncCmd,    //| Host Protocol  Core        | Extra         Core          |
    //Monitor
    cIpccQ_Hp2Ad_MonCmd,     //| Host Protocol  Core        | Admin         Core          |
    cIpccQ_Hp2Da1_MonCmd,    //| Host Protocol  Core        | Data1         Core          |
    cIpccQ_Hp2Lut_MonCmd,    //| Host Protocol  Core        | Ftl           Core          |
    cIpccQ_Hp2Da0_MonCmd,    //| Host Protocol  Core        | Data0         Core          |
    cIpccQ_Hp2Ex_MonCmd,     //| Host Protocol  Core        | Extra         Core          |   //15
    cIpccQ_Hp2B0_MonCmd,     //| Host Protocol  Core        | Backend       Core  Zero    |
    cIpccQ_Hp2B1_MonCmd,     //| Host Protocol  Core        | Backend       Core  One     |
    cIpccQ_Hp2B2_MonCmd,     //| Host Protocol  Core        | Backend       Core  Two     |
    cIpccQ_Hp2Buffer_MonCmd, //| Host Protocol  Core        | Backend       Core  Three   |
    //I/O
    cIpccQ_Hp2Da0_IoCmd,     //| Host Protocol  Core        | Data0         Core (IO Cmd) |
    cIpccQ_Hp2Da1_IoCmd,     //| Host Protocol  Core        | Data1         Core (IO Cmd) |  //20
    cIpccQ_Hp2Lut_IoCmd,     //| Host Protocol  Core        | Ftl           Core (IO Cmd) |
    cIpccQ_Hp2Buffer_IoCmd,  //| Host Protocol  Core        | Ftl           Core (IO Cmd) |
    //GC
    cIpccQ_Hp2Buffer_GcReq,  //| Host Protocol  Core        | Buf           Core (GC Sync)|
    //Misc
    cIpccQ_Hp2Buffer_Misc,   //| Host Protocol  Core        | Buf           Core         |
    cIpccQ_Hp2Lut_Misc,      //| Host Protocol  Core        | Lut           Core         |
    cIpccQ_Hp2Da0_Misc,      //| Host Protocol  Core        | Data0         Core         |
    cIpccQ_Hp2Da1_Misc,      //| Host Protocol  Core        | Data1         Core         |
    cIpccQ_Hp2B0_Misc,       //| Host Protocol  Core        | Backend       Core         |
    cIpccQ_Hp2B1_Misc,       //| Host Protocol  Core        | Backend       Core         |
    cIpccQ_Hp2B2_Misc,       //| Host Protocol  Core        | Backend       Core         |
    cIpccQ_Hp2Extra_Misc,    //| Host Protocol  Core        | Extra         Core         |
    cIpccQ_Hp2Ad_Misc,       //| Host Protocol  Core        | Admin         Core         |
    // Tracelog
    cIpccQ_Hp2Ex_TraceLogCmd,      //| Host Protocol  Core       | Extra         Core          |
///|--------------------------------------------------------------------------------------|
///|      IPCC Queue Name      |          CPU is SQ         |          CPU is CQ          |
///|===========Data============|============================|=============================|
    //Admin
    cIpccQ_Da02Ad_AdCmd,     //| Data0         Core        | Admin         Core          |
    cIpccQ_Da02Ad_LatMonCmd, //| Data0         Core        | Admin         Core          |
    //Sync
    cIpccQ_Da02Ex_SyncCmd,   //| Data0         Core        | Extra         Core          |
    //I/O
    cIpccQ_Da02Hp_IoCmd,     //| Data0         Core        | Host          Core (IO Cmd) |  //25
    cIpccQ_Da02Buffer_IoCmd, //| Data0         Core        | Host          Core (IO Cmd) |  //25
    cIpccQ_Da02Buffer_OpenWl,//| Data0         Core        | Host          Core (IO Cmd) |  //25
    cIpccQ_Da02Lut_IoCmd,    //| Data0         Core        | Host          Core (IO Cmd) |  //25
    cIpccQ_Da02Lut_L2pCmd,
    cIpccQ_Da02Hp_RstCpl,    //| Data0         Core        | Host          Core(Reset cpl)  |
    cIpccQ_Da02B0_ReqCmd,    //| Data0         Core        | Backend       Core  Zero    |
    cIpccQ_Da02B1_ReqCmd,    //| Data0         Core        | Backend       Core  one     |
    cIpccQ_Da02B2_ReqCmd,    //| Data0         Core        | Backend       Core  Two     |
    // Tracelog
    cIpccQ_Da02Ex_TraceLogCmd,//| Data0         Core        | Extra         Core          |
    // Plp Marker
    cIpccQ_Da02Hp_PlpMrk,    //| Data0         Core        | Host          Core (PlpMrk) |
///|--------------------------------------------------------------------------------------|
///|      IPCC Queue Name      |          CPU is SQ         |          CPU is CQ          |
///|===========Extra===========|============================|=============================|
    cIpccQ_Ex2Ad_AdCmd,
    cIpccQ_Ex2Hp_TcgCmd,     //| Extra          Core        | Host Protocol Core          |
    cIpccQ_Ex2Ad_TcgCmd,     //| Extra          Core        | Admin Core                  |
    //Sync
    cIpccQ_Ex2Hp_SyncCmd,    //| Extra          Core        | Host Protocol Core          |
    cIpccQ_Ex2Da0_SyncCmd,   //| Extra          Core        | Data0         Core          |
    cIpccQ_Ex2Da1_SyncCmd,   //| Extra          Core        | Data1         Core          |
    cIpccQ_Ex2B0_SyncCmd,    //| Extra          Core        | Backend       Core  Zero    |
    cIpccQ_Ex2B1_SyncCmd,    //| Extra          Core        | Backend       Core  One     | //35
    cIpccQ_Ex2B2_SyncCmd,    //| Extra          Core        | Backend       Core  Two     |
    cIpccQ_Ex2Ad_SyncCmd,    //| Extra          Core        | Admin         Core          |
    cIpccQ_Ex2Lut_SyncCmd,   //| Extra          Core        | Lut           Core          |
    cIpccQ_Ex2Buffer_SyncCmd,//| Extra          Core        | Buf           Core          |
    //WLL
    cIpccQ_Ex2Lut_WllCmd,    //| Extra          Core        | Lut           Core          |
    // Tracelog
    cIpccQ_Ex2Ex_TraceLogCmd,     //| Extra          Core        | Extra         Core          |
    cIpccQ_Ex2Ad_TraceLogFlushShutdown,//| Extra          Core   | Admin         Core          |
    cIpccQ_Ex2Ad_TraceLogRead,    //| Extra          Core        | Admin         Core          |
    cIpccQ_Ex2Ad_TraceLogActive,  //| Extra          Core        | Admin         Core          |
    cIpccQ_Ex2B0_TraceLogNandAccess, //| Extra          Core        | Backend       Core  Zero    |
    cIpccQ_Ex2B1_TraceLogNandAccess, //| Extra          Core        | Backend       Core  One     |
    cIpccQ_Ex2B2_TraceLogNandAccess, //| Extra          Core        | Backend       Core  Two     |
    //Plp Marker
    cIpccQ_Ex2Hp_PlpMrk,     //| Extra          Core        | Host          Core (PlpMrk) |
///|--------------------------------------------------------------------------------------|
///|      IPCC Queue Name      |          CPU is SQ         |          CPU is CQ          |
///|==========Data1============|============================|=============================|
    //Admin
    cIpccQ_Da12Ad_AdCmd,      //| Data1         Core        | Admin         Core          |
    cIpccQ_Da12Ad_LatMonCmd,  //| Data1         Core        | Admin         Core          |
    //Sync
    cIpccQ_Da12Ex_SyncCmd,    //| Data1         Core        | Extra         Core          | //40
    //I/O
    cIpccQ_Da12Hp_IoCmd,      //| Data1         Core        | Host Protocol Core(IO Cmd)  |
    cIpccQ_Da12Buffer_IoCmd,  //| Data1         Core        | Host Protocol Core(IO Cmd)  |
    cIpccQ_Da12Buffer_OpenWl, //| Data1         Core        | Host          Core (IO Cmd) |  //25
    cIpccQ_Da12Lut_IoCmd,     //| Data1         Core        | Host Protocol Core(IO Cmd)  |
    cIpccQ_Da12Lut_L2pCmd,    //| Data1         Core        | Host Protocol Core(IO Cmd)  |

    cIpccQ_Da12Hp_RstCpl,     //| Data1         Core        | Host          Core(Reset cpl) |
    cIpccQ_Da12B0_ReqCmd,     //| Data1         Core        | Backend       Core  Zero    |
    cIpccQ_Da12B1_ReqCmd,     //| Data1         Core        | Backend       Core  One     |
    cIpccQ_Da12B2_ReqCmd,     //| Data1         Core        | Backend       Core  Two     | //45
    // Tracelog
    cIpccQ_Da12Ex_TraceLogCmd,//| Data1         Core        | Extra         Core          |
    // Plp Marker
    cIpccQ_Da12Hp_PlpMrk,     //| Data1         Core        | Host          Core (PlpMrk) |
///|--------------------------------------------------------------------------------------|
///|      IPCC Queue Name      |          CPU is SQ         |          CPU is CQ          |
///|============LUT============|============================|=============================|
    // Admin
    cIpccQ_Lut2Ad_AdCmd,     //| LUT            Core        | Admin         Core          |
    cIpccQ_Lut2Ex_SyncCmd,   //| LUT            Core        | Extra         Core          |
    //I/O
    cIpccQ_Lut2Hp_IoCmd,     //| LUT            Core        | Host Protocol Core          |
    cIpccQ_Lut2Buffer_IoCmd, //| LUT            Core        | Buffer Protocol Core        |
    cIpccQ_Lut2Da0_IoCmd,    //| LUT            Core        | Data0      Core             |
    cIpccQ_Lut2Da1_IoCmd,    //| LUT            Core        | Data1      Core             |
    cIpccQ_Lut2Buffer_GcReq, //| LUT            Core        | Buffer Protocol Core        |
    cIpccQ_Lut2B0_IoCmd,     //| LUT            Core        | Backend       Core  zero    |
    cIpccQ_Lut2B1_IoCmd,     //| LUT            Core        | Backend       Core  one     |
    cIpccQ_Lut2B2_IoCmd,     //| LUT            Core        | Backend       Core  two     |
    cIpccQ_Lut2B0_NpdCmd,    //| LUT            Core        | Backend       Core  zero    |
    cIpccQ_Lut2B1_NpdCmd,    //| LUT            Core        | Backend       Core  one     |
    cIpccQ_Lut2B2_NpdCmd,    //| LUT            Core        | Backend       Core  two     |
    // Tracelog
    cIpccQ_Lut2Ex_TraceLogCmd, //| LUT            Core      | Extra         Core  two     |

    // Plp Marker
    cIpccQ_Lut2Hp_PlpMrk,    //| LUT            Core        | Host Protocol Core          |
    // UNC Table Update
    cIpccQ_Lut2Hp_Unc,       //| LUT            Core        | Host Protocol Core          |
///|--------------------------------------------------------------------------------------|
///|      IPCC Queue Name      |          CPU is SQ         |          CPU is CQ          |
///|=====Backend Core Zero=====|============================|=============================|
    //Admin
    cIpccQ_B02Ad_AdCmd,      //| Backend        Core zero   | Admin         Core          | //55
    //Sync
    cIpccQ_B02Ex_SyncCmd,    //| Backend        Core zero   | Extra         Core          |
    cIpccQ_B02B1_SyncCmd,    //| Backend        Core zero   | Backend       Core one      |
    cIpccQ_B02B2_SyncCmd,    //| Backend        Core zero   | Backend       Core two      |
    //I/O
    cIpccQ_B02Da1_ReqCmd,    //| Backend        Core zero   | Data1         Core          | //60
    cIpccQ_B02Lut_ReqCmd,    //| Backend        Core zero   | LUT           Core          |
    cIpccQ_B02Lut_NpdCmd,    //| Backend        Core one    | LUT           Core          |
    cIpccQ_B02Da0_ReqCmd,    //| Backend        Core zero   | Data0         Core          |
    cIpccQ_B02Buffer_ReqCmd, //| Backend        Core zero   | Data0         Core          |
    // Tracelog
    cIpccQ_B02Ex_TraceLogCmd,       //| Backend        Core zero   | Extra         Core          |
    cIpccQ_B02Ex_TraceLogNandAccess,//| Backend        Core zero   | Extra         Core          |
	// Plp Marker
    cIpccQ_B02Hp_PlpMrk,     //| Backend        Core zero   | Host Protocol Core          |
///|--------------------------------------------------------------------------------------|
///|      IPCC Queue Name      |          CPU is SQ         |          CPU is CQ          |
///|=====Backend Core  One=====|============================|=============================|
    //Admin
    cIpccQ_B12Ad_AdCmd,      //| Backend        Core one    | Admin         Core          |
    //Sync
    cIpccQ_B12Ex_SyncCmd,    //| Backend        Core one    | Extra         Core          |
    cIpccQ_B12B0_SyncCmd,    //| Backend        Core one    | Backend       Core Zero     | //65
    cIpccQ_B12B2_SyncCmd,    //| Backend        Core one    | Backend       Core two      |
    //I/O
    cIpccQ_B12Da1_ReqCmd,    //| Backend        Core one    | Data1         Core          |
    cIpccQ_B12Lut_ReqCmd,    //| Backend        Core one    | LUT           Core          |
    cIpccQ_B12Lut_NpdCmd,    //| Backend        Core one    | LUT           Core          |
    cIpccQ_B12Da0_ReqCmd,    //| Backend        Core one    | Data0         Core          |  //70
    cIpccQ_B12Buffer_ReqCmd, //| Buffer        Core         | LUT           Core          | //85
    // Tracelog
    cIpccQ_B12Ex_TraceLogCmd,        //| Backend        Core one    | Extra         Core          |
    cIpccQ_B12Ex_TraceLogNandAccess, //| Backend        Core one    | Extra         Core          |
    // Plp Marker
    cIpccQ_B12Hp_PlpMrk,     //| Backend        Core one    | Host Protocol Core          |
///|--------------------------------------------------------------------------------------|
///|      IPCC Queue Name      |          CPU is SQ         |          CPU is CQ          |
///|=====Backend Core  Two=====|============================|=============================|
    //Admin
    cIpccQ_B22Ad_AdCmd,      //| Backend        Core Two    | Admin         Core          |
    //Sync
    cIpccQ_B22Ex_SyncCmd,    //| Backend        Core Two    | Extra         Core          |
    cIpccQ_B22B0_SyncCmd,    //| Backend        Core Two    | Backend       Core Zero     |
    cIpccQ_B22B1_SyncCmd,    //| Backend        Core Two    | Backend       Core One      |
    //I/O
    cIpccQ_B22Da1_ReqCmd,    //| Backend       Core Two     | Data1         Core          |
    cIpccQ_B22Lut_NpdCmd,    //| Backend       Core Two     | LUT           Core          |
    cIpccQ_B22Lut_ReqCmd,    //| Backend       Core Two     | LUT           Core          |
    cIpccQ_B22Da0_ReqCmd,    //| Backend       Core Two     | Data0         Core          |
    cIpccQ_B22Buffer_ReqCmd, //| Buffer        Core         | Data0         Core          | //86
    // Tracelog
    cIpccQ_B22Ex_TraceLogCmd,        //| Backend       Core Two     | Extra         Core          |
    cIpccQ_B22Ex_TraceLogNandAccess, //| Backend       Core Two     | Extra         Core          |
    // Plp Marker
    cIpccQ_B22Hp_PlpMrk,     //| Backend       Core Two     | Host Protocol Core          |
///|--------------------------------------------------------------------------------------|
///|      IPCC Queue Name      |          CPU is SQ         |          CPU is CQ          |
///|=====Backend Core Three====|============================|=============================|
    //Buffer
    cIpccQ_Buffer2Lut_IoCmd, //| Buffer        Core         | Admin         Core          |
    cIpccQ_Buffer2Ad_Cpl,    //| Buffer        Core         | Admin         Core          |
    cIpccQ_Buffer2Hp_ReqCpl, //| Buffer        Core         | Admin         Core          |
    cIpccQ_Buffer2Lut_GcReq, //| Buffer        Core         | Lut           Core          |
    cIpccQ_Buffer2Hp_IoCmd,  //| Buffer        Core         | Host Protocol Core          |
    cIpccQ_Buffer2Data0_IoCmd,  //| Buffer        Core         | Host Protocol Core          |
    cIpccQ_Buffer2Data1_IoCmd,  //| Buffer        Core         | Host Protocol Core          |

    //Sync
    cIpccQ_Buffer2B0_IoCmd,  //| Buffer        Core         | Extra         Core          | //80
    cIpccQ_Buffer2B1_IoCmd,  //| Buffer        Core         | Backend       Core Zero     |
    cIpccQ_Buffer2B2_IoCmd,  //| Buffer        Core         | Backend       Core One      |
    // Tracelog
    cIpccQ_Buffer2Ex_TraceLogCmd,  //| Buffer        Core      | Extra         Core          |
    //Plp Marker
    cIpccQ_Buffer2Hp_PlpMrk, //| Buffer        Core         | Host Protocol Core          |
    #if (SUPPORT_READ_ONLY_MODE)
    // Enter read only mode
    cIpccQ_Buffer2Ad_ReadOnly, //| Buffer        Core         | Host Protocol Core          |
    #endif
    cIpccQ_Buffer2Hp_IoError, //| Buffer        Core         | Host Protocol Core          |

///|===========IPCC End ==================================================================|
    cIpccQueueEnd,           //|< End of Ipc Index (Ipcc Queue Number <= 768)
} IpccQueueId_t;
COMPILE_ASSERT((cIpccQueueEnd <= 768), "Ipcc Queue Number <= 768");

//Todo: review for Mon command opcode use??
/// Ipc Op code definition
typedef enum ATTR_PACKED
{
    //-------------Admin <=> BE Use--------------------//
    cIpcOpcRequestCapacity = 0x00,              ///< Request Capacity

    //-------------FE Use------------------------------//
    cIpcOpcRequestSupportedIoCmdBitmap,         ///< Request Supported Io Cmd Bitmap
    cIpcOpcSetSsdTableInfo,                     ///< Set SSD table info
    cIpcOpcSetDataCacheInfo,                    ///< Set Data cache info
    cIpcOpcNsManagement,                        ///< NS management related process
    cIpcOpcDirectiveRequest,                       ///< Directive Request RU/PU Status
    cIpcOpcFormat,                                   ///< Format
    cIpcOpcAdminMcq,                            ///< Process Admin Cmd Mcq
    cIpcOpcWriteCacheInfo,                      ///< Enable/Disable write cache
    cIpcOpcRequestIoCmdAbortBitmapAddr,         ///< Request Io Cmd Abort Bitmap address
    cIpcOpcHwAbortCmdDone,                      ///< Hardware complete aborting the command by setting ABBM
    cIpcOpcQueueSync,                           ///< Sync queue status bettween admin core and PP core
    cIpcOpcAbortIoCmd,                          ///< abort cmd
    cIpcOpcDtamErrAbortIoCmd,                   ///< abort cmd for DATM Error 0x83 0x8C
    cIpcOpcRequestFuncEnBitmapAddr,                ///< Request FLR Bitmap address
    cIpcOpcNvmeReleaseMcqId,                    ///< request to release Mcq resource
    cIpcOpcFwCommit,
    cIpcOpcReboot,
    cIpcOpcSaveNsTable,                        ///< save namespace table to sysinfo
    #if CO_SUPPORT_LOGPAGE_SMART
    cIpcOpcSmart,
    #endif
    #if UNC_TABLE_ENABLE
    cIpcOpcUncTbl,
    #endif
    cIpcOpcPcieEyeScan,
    cIpcOpcLatencyMon,
    #if CO_SUPPORT_SANITIZE
    cIpcOpcSanitize,                           ///< Process Sanitize
    cIpcOpcSanitizeStatusSet,                  ///<Fix IOL Sanitize error
    #endif
    #if SUPPORT_READ_ONLY_MODE
    cIpcOpcTriggerReadOnlyMode,                 ///< VUC trigger read only mode
    #endif
    cIpcOpcHostUartSwitch,
    cIpcOpcSmartAdd,
    //-------------BE Use------------------------------//
    cIpcOpcBeDsmInfo,                           ///< DSM information
    cIpcOpcBeFlcInfo,                           ///< SSD table information
    cIpcOpcBeNandInfo,                          ///< Nand physical organizaion
    cIpcOpcBeEcuAuFmtInfo,                      ///< ECU AU format information
    cIpcOpcBeRaidInfo,                          ///< RAID information
    cIpcOpcBeFtlFormatInfo,                     ///< FTL format access
    cIpcOpcTelemetry,
    cIpcOpcTelemetryCtrl,
    cIpcOpcNandAccess,
    cIpcOpcBeManufacturInfo,                    ///< Manufacturing Info
    cIpcOpcBeMetaDataValidation,                ///< Device self test MetaData Validation
    cIpcOpcBeDataIntegrity,                     ///< Device self test Data Integrity
    cIpcOpcBeSbFsbDecode,                       ///< Deep Retry Decode Op code
    cIpcOpcBeMediaCheck,                        ///< Device self test Media Check
    cIpcOpcBeNpdTraceLogUpdate,                 ///< Npd feature state check
    #if (NPD_FEATURE_READ_DISTURB_ENABLE) && (NPD_READ_DISTURB_TEST_DEFINE)
    cIpcOpcBeNpdReadDisturbTest,                ///< Npd Read Disturb feature Test
    #endif

    //-------------others Use------------------------------//
    cIpcOpcBeMonitorCmdInfo,                    ///< Monitor command
    cIpcOpcBeFctSoftResetInfo,                  ///< FCT Soft Reset start information
    cIpcOpcBeFctSoftResetStart,                 ///< FCT Soft Reset start information
    cIpcOpcBeFctSoftResetResponse,              ///< FCT Soft Reset Response information
    cIpcOpcBeFctSoftResetEnd,                   ///< FCT Soft Reset end information

    //-------------SSSTC New Feature-----------------------//
    // Host Data
    cIpcOpcDataDumpIPCC,
    cIpcOpcDataDumpPerfInfo,
    cIpcOpcDataDumpReqInfo,
    cIpcOpcFwUpdtOTF,
    cIpcOpcDataUartSwitch,

    //Todo: review all opcode for every core
    // Engine
    // cIpcOpcEngDumpFtl,
    // cIpcOpcEngL2pLookup,
    // cIpcOpcEngDumpReqInfo,
    // cIpcOpcEngDumpCacheInfo,
    // cIpcOpcEngDumpInfo,
    // cIpcOpcEngTaaTestFunc,
    // cIpcOpcEngLockCPU,


    // Media
    cIpcOpcMediaDumpInfo,
    cIpcOpcMediaDirectAccess,
    cIpcOpcMediaDumpFctInfo,
    cIpcOpcMediaDumpJobInfo,
    cIpcOpcMediaDumpFclInfo,
    cIpcOpcMediaDumpMsgInfo,
    cIpcOpcMediaLockCPU,
    cIpcOpcMediaEccScan,
    cIpcOpcMediaScheduleDomainConfig,
    cIpcOpcMediaScheduleDomainAssign,

    cIpcOpcMediaSuspend,
    cIpcOpcMediaDrrDumpInfo,
    cIpcOpcMediaFctPowerCredit,
    cIpcOpcMediaUartSwitch,

    //Admin
    cIpcOpcAdminDumpIPCC,
    cIpcOpcAdminDumpInfo,
    cIpcOpcAdminDumpNsInfo,
    cIpcOpcAdminUartSwitch,

    //Extra
    cIpcOpcExtraDumpIPCC,
    cIpcOpcExtraI2cMeasureTemp,
    #if (_PLP_ != PLP_NONE)
    cIpcOpcExtraPlp,
    cIpcOpcAllPlpExceptionDump,
    #endif
    cIpcOpcExtraSmbusRead,
    cIpcOpcExtraSmbusWrite,
    cIpcOpcExtraSmbusReadAll,
    cIpcOpcExtraSmbusDebug,
    cIpcOpcExtraSmbusSetFreq,
    cIpcOpcExtraThmlThrottling,
    cIpcOpcExtraLed,
    cIpcOpExtraWorkLoadLog,
    cIpcOpcExtraWakeupThreshold,
    #if(_MODEL_TYPE_ == TYPE_E3S)
    cIpcOpcExtraSmbusPowerMonitor,
    #endif
    cIpcOpcExtraUartSwitch,
    cIpcOpcExtraFde,
    cIpcOpcExtraThmlSetParam,
    cIpcOpcExtraMi,
    cIpcOpcExtraDumpTcg,

#if (XOR_SUPPORT_CQ == TRUE)
    cIpcOpcMediaTestXor,
    cIpcOpcMediaDumpXor,
    cIpcOpcMediaXorCopy,
    cIpcOpcMediaMdaDeXorCopy,
#endif
#ifdef MEDIA_IPC_SOFT_TEST
    cIpcOpMediaIPCSoftTest,
#endif

    //Lut
    cIpcOpcLutDumpFtlInfo,
    cIpcOpcLutDumpInfo,
    cIpcOpcLutDumpIPCC,
    cIpcOpcLutSysInfo,
    cIpcOpcLutDumpSysInfo,
    cIpcOpCLutUartSwitch,
#if (XOR_SUPPORT_CQ == TRUE)
    cIpcOpcFtlTestXor,
    cIpcOpcFtlDumpXor,
    cIpcOpcBuffDumpXor,
#endif
    // Buffer
    cIpcOpcBufferDumpInfo,
    cIpcOpcBufferDumpIPCC,
    cIpcOpcBufferDbgCenter,
    cIpcOpcBufferUartSwitch,

    cIpcOpcRuMgrDumpInfo,
    cIpcOpcMiniRuMgrDumpInfo,
    cIpcOpcLutDbgCenter,
#if (ENABLE_GC == TRUE)
    cIpcOpcGcDumpInfo,
    cIpcOpcGcTest,
    cIpcOpcGcpeekbuf,
#endif
#if (PLP_SERVICE_TEST)
    cIpcOpcQuickSort,
    cIpcOpcPlpTest,
#endif
#if (NPD_FEATURE_ENABLE)
    cIpcOpcNpdInfo,
#endif
    cIpcOpcLutProcDebugFeature,
#if (DEBUGDUMP_ENABLE == TRUE)
    cIpcOpcExtraDebugDump,
    cIpcOpcHostDebugDump,
    cIpcOpMediaDebugDump,
#endif
#if (WORKLOADLOG_ENABLE == TRUE)
    cIpcOpcMediaWorkLoadLog,
    cIpcOpcHostWorkLoadLog,
#endif
    cIpcOpcSchInfo,
    cIpcOpcInvalid
} IpcOpc_t;

/// @brief OP Code from TraceLog
typedef enum
{
    cTraceLogRead,
    cTraceLogProgarmWindow,
    cTraceLogFlush,
    cTraceLogActive,
    cTraceLogShutdown,
    cTraceLogSpor,
} TraceLogOpCode_t;

/// @brief OP Code from Admin core
typedef enum
{
    // Namespace Management
    cNsMgrOpcSetNsInfo = 0,                       ///< Set NS info
    cNsMgrOpcNsDchAbortIo,                        ///< The specified NS detached, abort IO Cmds on the NS and refered FUNC
    cNsMgrOpcSetNsWriteProtect,                   ///< Set NS write protect attr
    cNsMgrOpcClrNsInfo,                           ///< Clear NS info

    //Format
    cFormatProgress,
    cFormatUpdateInfo,                            ///< Update Host protocol namespace table
    cFormatClrFmtInProgress,                      ///< Clear Format bitmap

    // Directive
    cDirectivePlacementGetStatus,                 ///< Placement directive get status
    cDirectivePlacmentGetCapacity,                ///< Placement directive get capacity

    // Sysinfo Sync
    cSysinfoSync,

    //Write Cache
    cWriteCacheOpcSetInfo,                        ///< Set Write Cache on/off
    cWriteCacheOpcGetInfo,                       ///< Get Write Cache on/off status
}AdminReqOpcode;

typedef enum
{
    cNsMgrSetWPState = 0x00,                      //set Namespace write protect config
    cNsMgrOpcClrAllNsLbaf,                        ///< Clear all NS LBAF
}AdminReqSubOpcode;

/// @brief Soft IPC Message delivery status
enum
{
    cMsgReleased = 0,   ///< Message buffer released (Free to use)
    cMsgAllocated,      ///< Message buffer allocated
    cMsgPosted,         ///< Message posted by sender
    cMsgReceived,       ///< Message received by receiver
    cMsgExecuted,       ///< Message excuted by receiver --> track done, or IDS active
    cMsgXfered,         ///< Message Host data Xfered
    cMsgCmdAbort,       ///< Message Host data Xfered abort
    cMsgCompleted,      ///< Message completed, sender got completion status
};

/// @brief Host Performance command service group operation code
enum
{
    cMcRead = 0,              ///< Read LBA/LMA
    cMcVendor,                ///< Vendor
    cMcGetLbaStatus,          ///< Get Lba Status command
    cMcLbaStatusInfo,         ///< Lba Status Information (Log 0Eh)
    cMcHostReset,             ///< NVMe Reset
    #if CO_SUPPORT_SANITIZE
    cMcSanitize,              ///< Sanitize
    #endif
    cMcVerify,                ///< Verify Command
    cMcFwCommit,
    #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
    cMcLatencyMon,
    #endif
    cMcSmartAdd,
    cMcTcgReadLaa,
#if ((_CPU_FUNC_ != CPU_FUNC_DATA0_MAIN) && (_CPU_FUNC_ != CPU_FUNC_DATA1_MAIN))
    cMcSmartOp,               ///< SMART Operation
    cMcAbortIo,
    cMctelemetry,             ///< Telemetry
    cMcSysinfoSync,
    #if (WORKLOADLOG_ENABLE == TRUE)
    cMcWorkLoadLog,
    #endif
#endif
    cMcHostCmdEnd,
};

// Vsc OpCode
enum
{
    cVscHwCheckPLP,            ///< Hw Check PLP
    cVscSRSPLP,                ///< SRS PLP
    cVscSRSPlpPatrol,          ///< SRS PLP Patrol cycle
    cPlpTriggerWarn,             ///< Cap test fail trigger Warning
    cVscMsgEnd,
};

// LUT Msg OpCode
enum
{
    cLutOpWrite,            // 0
    cLutOpTrim,             // 1
    cLutOpVendor,           // 2
    cLutOpSI,               // 3
    cLutOpFormat,           // 4
    cLutOpLogPage,          // 5
    cLutOpFlush,            // 6
    cLutOpShutDown,         // 7
    cLutOpDirective,        // 8
    cLutOpUpdateVac,        // 9
    cLutOpSendCq,           // 10
    cLutOpLogPagePU,        // 11
    #if CO_SUPPORT_SANITIZE
    cLutOpSanitizePattern,  // 12
    cLutOpSanitizeDealloc,  // 13
    #endif
    #if CO_SUPPORT_LOGPAGE_SMART
    cLutOpSmart,            // 14
    #endif
    cLutTelemetry,          // 14
    cLutOpVuc,              // 15
    cLutTelemetryCtrl,      // 16
    #if (PLP_SERVICE_TEST)
    cLutOpGetLbaStatus,     // 17
    cLutOpGetLogLbaStatus,  // 18
    #endif
    cLutUpdateNspc,         // 19
    #if (NPD_FEATURE_ENABLE)
    cLutOpNpdPr,            // 20
    cLutOpNpdRf,            // 21
    #endif
    #if ((DEBUGDUMP_ENABLE == TRUE) || (WORKLOADLOG_ENABLE == TRUE))
    cLutOpDebugFeature,     // 22
    #endif
    cLutOpFwCommit,         // 23
    #if (SRS_NANDVUC_BLKMGRINFO == TRUE)
    cLutOpNandBlockMgr,     // 24
    #endif
    #if (NPD_FEATURE_ENABLE)
    cLutOpPatrolCycle,      // 25
    #endif
    cLutOpUpdtMSB,          // 26
    cLutOpEmergency,        // 27
    cLutOpPurgeMp,          // 28
    cLutOpSmartAdd,         // 29
    #if (TRIM_UNALIGN_ENABLE == TRUE)
    cLutOpTrimUnalign,      // 30
    #endif
    #if TCG_ENABLE
    cLutOpTcgWrite,         // 31
    #endif
    cLutOpCount,            // 32
};

// Buffer Msg OpCode
enum
{
    cBufferOpWrite,         // 0
    cBufferOpWrite4k,       // 1
    cBufferOpTrim,          // 2
    cBufferOpWunc,          // 3
    cBufferOpFlush,         // 4
    cBufferOpReleaseBlock,  // 5
    cBufferOpReleaseBuff,   // 6
    cBufferOpShutdown,      // 7
    cBufferOpReset,         // 8
    cBufferOpPushBlock,     // 9
    cBufferOpPushError,     // 10
    #if CO_SUPPORT_SANITIZE
    cBufferOpSanitize,      // 11
    #endif
    cBufferOpCloseWL,       // 12
    cBufferOpSetBadBlock,   // 13
    cBufferOpTelemetry,     // 14
    cBufferOpVUC,           // 15
    cBufferOpFwCommit,      // 16       // Temp Use Sync Root Addr for Data/Buff
    cBufferOpMisc,          // 17
    #if CO_SUPPORT_PLACEMENT_DIRECTIVE
    cBufferOpGetHDMInfo,    // 17
    #endif
    #if SUPPORT_READ_ONLY_MODE
    cBufferOpReadOnly,       // 18
    #endif
    cBufferOpNsidCreate,     // 19
    cBufferOpPurgeMp,        // 20
    cBufferOpBlkDirectPush,  // 21
    cBufferOpBlkToFree,      // 22
    cBufferOpSmartAdd,       // 23
    #if (TRIM_UNALIGN_ENABLE == TRUE)
    cBufferOpTrimMcod,       // 24
    cBufferOpTrimUnalign,    // 25
    #endif
    cBufferOpFormat,         // 26
    #if TCG_ENABLE
    cBufferOpTcgWriteLaa,    // 27
    cBufferOpSanitizeToFree, // 28
    #endif
    cBufferOpCount,
};
COMPILE_ASSERT((cLutOpShutDown == cBufferOpShutdown),"shotdown opCode not align");

// Host Queue OpCode
enum
{
    cHcqDelMcodOpWrite = 0,
    cHcqDelMcodOpRead,
    cHcqDelMcodOpAbort,
    cHcqTrimCpl,
    cHcqWunc,
    cHcqDelMcodOpRelCmd,
    cHcqDelMcodOpCount
};

//Buffer MISC operation code
enum
{
    cBufMiscOpThermalShutdown = 0,
    cBufMiscOpUpdateAuFormat,
    cBufMiscOpCount,
};

/// @brief Abort host msg sub operation code
enum
{
    cAbortMsgByFunId = 0,      ///< Abort host message by Function ID sub operation code
    cAbortMsgByCmdId,        ///< Abort host message by command ID sub operation code
    cAbortIdsByCmdId,        ///< Abort IDS by command ID sub operation code
};


//Extra Msg Opcode
enum
{
    cExtraOpTcgSend,          //0
    cExtraOpTcgReceive,       //1
    // cExtraOpDataReceive,      //2  cSfnSyncDataReceive
    cExtraOpTelemetry,
    cExtraOpDstTheraml,
    cExtraOpDstPlpTest,       //5  Device self test
    cExtraOpWorkLoadLog,      //6  WorkLoadLog
    cExtraOpDASblink,         //7
    cExtraOpMiAdmin,          //8
    cExtraOpPurgeMp,          //9
    cExtraOpFormat,           //10
    cExtraOpFdeSanitize,      //11
    cExtraOpHctm,             //12
    cExtraOpPowerState,       //13
    cExtraOpProcAdminCmd,     //14
    cExtraTcgHardReset,       //15
    cExtraSyncTcgStatus,      //16
    cExtraOpSvcPlp,           //17
};


// Admin Msg OpCode
enum
{
    cAdminOpGetLogPage=0,       // 0
    cAdminOpCommitAction,       // 1
    CAdminOpSanitize,           // 2
    cAdminOpCount,              // 3
    cAdminOpPcieEyeScan,        // 4
    cAdminOpcWorkLoadLog,       // 5
    cAdminOpcSmart,             // 6
    cAdminOpcThmlShutdown,      // 7
    cAdminOpcSysinfoSync,       // 8
    cAdminOpLbaAsynchronousEvent, // 9
    cAdminOpTcgReadLaa,         // 10
    cAdminOpTcgWriteLaa,        // 11
    cAdminOpTcgRdWrLaaDone,     // 12
};

//Host to Admin I/O Cmd OpCode
enum
{
    cHostOpTrim = 0,    //0
    //cHostOpWunc = 0,
    cHostOpResetCpl,
    cHostOpReWrite,
    cHost2AdminOpCount,
};

#if CO_SUPPORT_LOGPAGE_SMART
//Smart option
typedef enum
{
        SMART_INIT_ADDR,
        SMART_GETLOGE,
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        SMART_SNAPSHOT,
#endif
        SMART_BACKUP,
        SMART_CLEAR, //vendor cmd ClEAR SMART
        SMART_SHUTDOWN,
}GetLogPage_SMART_OPTION;
#endif

typedef enum{
    LATENCYMON_SETFEATURE_SET,
    LATENCYMON_SETFEATURE_CLEARDEBUGLOG,
    LATENCYMON_SETFEATURE_SETANDCLEARDEBUGLOG,
    LATENCYMON_GETLOG,
    LATENCYMON_TIMEOUT,
    LATENCYMON_IDLEPOWERTIMEOUT,
    LATENCYMONFLUSH_GETLOG,
    LATENCYMONFLUSH_TIMEOUT,
    LATENCYMONFLUSH_IDLEPOWERTIMEOUT
}LatencyMon_OPTION;

typedef uint32_t (*IpcCallbackState_t)(void* pHostCmd, void* pIpcEntry);
typedef void (*IpcCallback_t)(void* pIpcEntry);
typedef void (*HcmdHandler_t)(void* pHostCmd);

typedef union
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
        uint32_t     uatrim     :1;
        uint32_t     rsvd0      :4;
        uint32_t     nsId       :5;                ///< name space identifier (zero based) to support 16NS or stream
        uint32_t     wdrCnt     :3;
    };
} IpcWriteEntry_t;
COMPILE_ASSERT((sizeof(IpcWriteEntry_t) == 4),"FtlWriteEntry_t == 4 bytes");

// #ifdef NEW_IPCC_FORMAT
typedef struct
{
    #if (MULTI_CHUNK_ENABLE == TRUE)
    //DW 0
    uint32_t     opCode     : 8;
    uint32_t     vfId       : 7;
    uint32_t     totalNlb   :17;
    //DW 1
    uint32_t     laa;
    //DW 2
    uint32_t     direction  : 1;
    uint32_t     rand4k     : 1;
    uint32_t     xferflag   : 1;
    uint32_t     nb         : 8;                ///< number of block (unit size depends on address type), or laa length
    uint32_t     hostCmdId  : 9;
    uint32_t     dataFormat : 6;                ///< LBAF
    uint32_t     nsId       : 5;                ///< name space identifier (zero based) to support 16NS or stream
    uint32_t     fua        : 1;                ///< Force Unit Access
    //DW 3
    uint32_t     initialLbaRefTag;              ///< Expected Initial Lba Reference Tag
    #else
    //DW 0
    uint32_t     opCode     : 8;
    uint32_t     vfId       : 7;
    uint32_t     fua        : 1;                ///< Force Unit Access
    uint32_t     totalNlb   :16;
    //DW 1
    uint32_t     laa;
    //DW 2
    uint32_t     nsId       :16;                ///< name space identifier (zero based) to support 16NS or stream
    uint32_t     direction  : 1;
    uint32_t     xferflag   : 1;
    uint32_t     dataFormat : 6;                ///< LBAF
    uint32_t     rand4k     : 1;
    uint32_t     uatrim     : 7;                ///<unalign trim flag
    //DW 3
    uint32_t     nb         :16;                ///< number of block (unit size depends on address type), or laa length
    uint32_t     hostCmdId  :16;
    #endif

    union
    {
        uint32_t dw[2];
        struct
        {
            // uint32_t    dspec       :16;
            uint32_t    sLaaofst    :16;
            uint32_t    eLaaofst    :16;
            uint32_t    lbaNb       :16; //lbacnt
            // uint32_t    dType       : 4;
            // uint32_t    pstream     : 1;
            // uint32_t    stream      : 1;
            // uint32_t    close       : 1;
            uint32_t    pendIngBmp  : 2;
            uint32_t    waitDma     : 1;
            uint32_t    noXfer      : 1;
            uint32_t    updateDone  : 1;
            uint32_t    abortCMD    : 1;
            uint32_t    wXferWait   : 1;
            uint32_t    stream      : 2; // 512, 4K: 0, 4K+8: 1, 512+8, 4K+64: 2
            uint32_t    rmwdrop     : 1;
            uint32_t    trimFree    : 1;
            uint32_t    trimdiv     : 2;
            uint32_t    trimsrv     : 2;
            uint32_t    trimchk     : 1;
        } ioWt;
        struct
        {
            uint32_t    sLaaofst    : 8;
            uint32_t    eLaaofst    : 8;
            uint32_t    lbaNb       :16;//lbacnt
            uint32_t    sqId        : 8;
            uint32_t    unaligned   : 1;
            uint32_t    mcodMode    :23;
        } ioRd;
        struct
        {
            uint32_t    trimBufAddr;
            uint32_t    wunc        : 1;
            uint32_t    entryCnt    :15; //max: 256.
            uint32_t    reqCnt      :16; //max: 256 entry * 2 taa count = 512
        } ioTrim;
        struct
        {
            uint32_t    plmtID;
            uint32_t    cnt;
        } ioFlush;
        #if (TCG_ENABLE)
        struct
        {
            uint32_t    buffer;
            uint32_t    bitmap;
        } TcgRead;
        #endif
   };
} IpcIoCmdEntry_t;
COMPILE_ASSERT((sizeof(IpcIoCmdEntry_t) == 24),"IpcIoCmdEntry_t == 24 bytes");

typedef union
{
    uint32_t dw[8];
    struct
    {
        // DW 0
        IpcWriteEntry_t data;
        // DW 1
        uint32_t     laa;
        // DW 2-7
        uint32_t     PbaBuff[5];
        uint32_t     PbaBuff1   :8;
        uint32_t     rsvd1      :24;
    };
} IpcUpdtL2P_t;
COMPILE_ASSERT((sizeof(IpcUpdtL2P_t) == 32),"IpcIoCmdEntry_t == 32 bytes");

typedef union
{
    uint32_t dw[8];
    struct
    {
        // DW 0
        IpcWriteEntry_t data;
        // DW 1
        uint32_t trimBufAddr;
        uint32_t entryCnt;
        // DW 3-7
        uint32_t reqCnt;
        uint32_t rsvdDw[4];
    };
} IpcTrimCmd_t;
COMPILE_ASSERT((sizeof(IpcTrimCmd_t) == 32), "IpcTrimCmd_t == 32 bytes");

typedef union
{
    uint32_t dw[4];
    struct
    {
        // DW 0
        uint32_t opCode    : 8;
        uint32_t nsId      : 5; ///< name space identifier (zero based) to support 16NS or stream
        uint32_t msbId     : 1;
        uint32_t msgId     : 9;
        uint32_t rsvd0     : 9;
        // DW 1
        uint32_t laa;
        // DW 2-3
        uint32_t L2pPba;
        uint32_t FragId;
    };
} IpcRwUpdtL2P_t;
COMPILE_ASSERT((sizeof(IpcRwUpdtL2P_t) == 16), "IpcRwUpdtL2P_t == 16 bytes");

typedef union
{
    uint32_t dw[8];
    struct
    {
        // DW 0
        uint32_t opCode     : 8;
        uint32_t hostCmdId  : 9;
        uint32_t rand4k     : 1;
        uint32_t multiChunk : 1;
        uint32_t stream   : 5;
        uint32_t nsId       : 5; ///< name space identifier (zero based) to support 16NS or stream
        uint32_t wdrCnt     : 3;
        // DW 1
        uint32_t laa;
        // DW 2-3
        uint32_t PbaBuff[2];
    };
} IpcUpdtFrag_t;
COMPILE_ASSERT((sizeof(IpcUpdtFrag_t) == 32), "IpcIoCmdEntry_t == 32 bytes");

typedef union
{
    uint32_t dw[8];
    struct
    {
        // DW 0
        uint32_t opCode    : 8;
        uint32_t hostCmdId : 9;
        uint32_t rand4k    : 1;
        uint32_t multiChunk : 1;
        uint32_t stream : 5;
        uint32_t nsId     : 5; ///< name space identifier (zero based) to support 16NS or stream
        uint32_t msbId    : 1;
        uint32_t rsvd0    : 2;
        // DW 1
        uint32_t laa;
        // DW 2-3
        uint32_t newPba;
        uint32_t FragId;
        uint32_t oldPba;
        uint32_t reserve[3];
    };
} IpcRwUpdtMSB_t;
COMPILE_ASSERT((sizeof(IpcRwUpdtMSB_t) == 32), "IpcRwUpdtMSB_t == 32 bytes");

#define LUT2DATAL2PUPDT_DW0(O, NSID, MSB, MID)    ((O) | ((NSID) << 8) | ((MSB) << 13) | ((MID) << 14))

typedef union
{
    uint32_t dw;
    struct
    {
        // DW 0
        uint32_t     opCode     : OP_IPCBITS;
        uint32_t     sru        : RU_IPCBITS;
        uint32_t     puId       : OTHER_IPCBITS;
    };
} IpcReleaseBlock_t;
COMPILE_ASSERT((sizeof(IpcReleaseBlock_t) == 4),"IpcReleaseBlock_t == 4 bytes");

typedef union
{
    uint32_t dw[2];
    struct
    {
        uint32_t    opCode    : 8;
        uint32_t    reserved0 : 24;
        uint32_t    ru        : 16;
        uint32_t    pu        : 9;
        uint32_t    len       : 7;
    };
} IpcReadUncInfo_t;
COMPILE_ASSERT((sizeof(IpcReadUncInfo_t) == 8),"IpcReadUncInfo_t == 8 bytes");

typedef union
{
    uint32_t dw;
    struct
    {
        // DW 0
        uint32_t     opCode     : OP_IPCBITS;
        uint32_t     sru        : RU_IPCBITS;
        uint32_t     puId       : CANDPU_IPCBITS;
        uint32_t     lm         : CANDSEL_IPCBITS;
    };
} IpcPushCandBlock_t;
COMPILE_ASSERT((sizeof(IpcPushCandBlock_t) == 4),"IpcPushCandBlock_t == 4 bytes");

typedef union
{
    uint32_t dw;
    struct
    {
        // DW 0
        uint32_t     opCode     : OP_IPCBITS;       // 8
        uint32_t     ru         : ERR_RU_IPCBITS;   // 11
        uint32_t     puId       : ERR_PU_IPCBITS;   // 8
        uint32_t     plane      : ERR_PL_IPCBITS;   // 2
        uint32_t     hLPool     : ERR_HL_IPCBITS;   // 1
        uint32_t     mark       : ERR_MK_IPCBITS;   // 1
        uint32_t     reserve    : 1;                // 1
    };
} IpcPushErrorBlock_t;
COMPILE_ASSERT((sizeof(IpcPushErrorBlock_t) == 4), "IpcPushErrorBlock_t == 4 bytes");

typedef union
{
    uint32_t dw;
    struct
    {
        // DW 0
        uint32_t     opCode     : OP_IPCBITS;//8
        uint32_t     ru         : RU_IPCBITS;//11
        uint32_t     puId       : 8;
        uint32_t     plane      : 2;
        uint32_t     reserve    : 3;
    };
} IpcSetBadBlock_t;
COMPILE_ASSERT((sizeof(IpcSetBadBlock_t) == 4),"IpcReleaseBlock_t == 4 bytes");


typedef union
{
    uint32_t dw;
    struct
    {
        // DW 0
        uint32_t     opCode     :8;
        uint32_t     buffIdx    :16;
        uint32_t     rsvd       :8;
    };
} IpcReleaseBuff_t;
COMPILE_ASSERT((sizeof(IpcReleaseBuff_t) == 4),"IpcReleaseBuff_t == 4 bytes");


typedef union
{
    uint32_t dw;

    struct
    {
        // DW 0
        uint32_t     opCode     : OP_IPCBITS;
        uint32_t     sru        : RU_IPCBITS;
        uint32_t     count      : OTHER_IPCBITS;
    };
} IpcUpdateVac_t;
COMPILE_ASSERT((sizeof(IpcUpdateVac_t) == 4),"IpcUpdateVac_t == 4 bytes");

typedef union
{
    uint32_t dw[2];

    struct
    {
        // DW 0
        uint32_t     opCode     : 8;
        uint32_t     subopCode  : 5;
        uint32_t     inverse    : 1;
        uint32_t     rsvd       : 18;
        // DW 1
        uint32_t     pattern;
    };
} IpcSanitize_t;
COMPILE_ASSERT((sizeof(IpcSanitize_t) == 8),"IpcSanitize_t == 8 bytes");

typedef union
{
    uint32_t dw;

    struct
    {
        // DW 0
        uint32_t     opCode     : OP_IPCBITS;
        uint32_t     sru        : RU_IPCBITS;
        uint32_t     wl         : WL_IPCBITS;
        uint32_t     core       : CORE_IPCBITS; // 0:Data0 1:Data1 2:NULL 3:RMW
    };
} IpcCloseWL_t;
COMPILE_ASSERT((sizeof(IpcCloseWL_t) == 4),"IpcCloseWL_t == 4 bytes");

typedef union
{
    uint32_t dw;

    struct
    {
        // DW 0
        uint32_t     opCode  : 8;
        uint32_t     puId    : 8;
        uint32_t     bufIdx  : 16;
    };
} IpcBufCopy_t;
COMPILE_ASSERT((sizeof(IpcBufCopy_t) == 4),"IpcBufCopy_t == 4 bytes");

// #endif
typedef union IoStatusAttribute_t
{
    uint16_t  all;
    struct
    {
        uint16_t zoneCapacityChanged    : 1;                    ///<the complete parameter of zone management send command
                                                                ///<If set to  1,    then a zone capacity has changed
                                                                ///<If cleared to 0, then a zone capacity has not changed
        uint16_t rsvd0                  :14;
        uint16_t doNotUse               : 1;
    };
}IoStatusAttribute_t;

/// Entry type definition for the IPC queue used to submit Admin command from 1st level FE core to the Media side
typedef struct
{
    uint32_t            opCode       :  8;
    uint32_t            hostCmdId    : 10;                      ///< [26:16]host command index ID
    uint32_t            rsvd0        : 11;                      ///< [28:17] Reserved for the future
    uint32_t            isMiCmd      :  1;
    uint32_t            internalOnly :  1;                      ///< [30]    for internal use only
    uint32_t            phaseBit     :  1;                      ///< [31]    Phase Bit

    union
    {
        IpcCallback_t       pCallBack;
        IpcCallbackState_t  pCallBackState;
    };


    union
    {
        uint32_t dw[6];
        struct
        {
            uint32_t vuCdbAddress;                              ///< address of MrvlVuCdb_t
            uint32_t rsvd1[5];
        } vu;
                                                  ///< IpcAdminCmdEntry_t.internalOnly = 0, NVMe VU command information
        struct
        {
            uint32_t  opCode;
            union
            {
                uint32_t dw[5];
                struct
                {
                    uint32_t      param[3];         ///< test function specific parameter 1..6
                    uint32_t      subOpCode :16;
                    uint32_t      ssdIndex  :16;    ///< SSD index
                    PVOID         pBuffer;          ///< buffer pointer
                };
                struct
                {

                    uint32_t      length;           ///< ByteCnt for NVMe
                    uint32_t      secCmdStage;      ///<
                    uint32_t      laaS;             ///< for smbr ds commit and clear.
                    uint32_t      nsid;
                    uint16_t      comID;
                    uint8_t       protocolID;       ///< 0x01, 0x02, or 0x06
                };
            };
        } tcg;

        struct
        {
            union
            {
                uint32_t dw[6];
                struct                        /// Get Log PU
                {
                    uint64_t  XferSize;
                    uint32_t  NSID;
                    uint32_t  Offest_L;
                    uint32_t  Offest_U;
                    uint32_t  rsvd1[0];
                };
                struct                        /// I/O Trim
                {
                    uint32_t trimBufAddr;
                    uint32_t entryCnt :16;
                    uint32_t wunc     : 1;
                    uint32_t rsvd2    :15;
                    uint32_t nsid0;
                    uint32_t rsvd[2];
                };
                struct                        /// shutdown skip
                {
                    uint32_t skipDone : 1;
                    uint32_t uartSD   : 1;
                    uint32_t rsvd3    :30;
                    uint32_t rsvd4[5];
                };
            };
        } lut;

        struct
        {
            uint32_t nsid;
            uint32_t dw10;
            uint32_t flag;
            uint32_t rsvd1[3];
        } fde;
        struct
        {
            uint32_t nsid;
            uint32_t dw10;
            uint32_t rsvd1[4];
        } nscreate;

        struct
        {
            uint32_t isEnable;
            uint32_t mt1Temp;
            uint32_t mt2Temp;
            uint32_t rsvd[2];
        } hctm;

        struct
        {
            uint32_t stateLevel;
            uint32_t rsvd[5];
        } pwrSt;

        struct
        {
            IpcOpc_t opc        :8;                         ///< internal op code per IpcOpc_t
            uint8_t pauseClearSetting;                      ///< For 8C error handling
            uint8_t reqOpc;
            uint8_t reqSubOpc;
            union
            {
                uint32_t msg[5];                                ///< message content
                struct                     /// Telemetry
                {
                    uint8_t* JsonBufferAdr;
                    uint8_t* teleBufferAdr;
                    uint8_t* badBlockTableAdr;
                    uint32_t pageOffset;
                    uint32_t cReserved[1];
                };
                struct                     /// VUCommand
                {
                    void* buffer;
                    void* vuentry;
                    uint32_t size;
                    uint32_t offset;
                    uint32_t vumsg[1];
                };

                struct                     /// Abort
                {
                    uint16_t fId;
                    uint16_t cmdId;
                    uint16_t sqId;
                    uint16_t abortRsvd[7];
                };
                struct                     /// FW Commit
                {
                    uint32_t FS        :  3;
                    uint32_t CA        :  3;
                    uint32_t skipFwChk :  1;
                    uint32_t fwRsrv    : 25;
                    uint32_t imageSize;
                    void*    pentry;
                    uint32_t fwmsg[2];
                };
                struct                     /// FW reboot
                {
                    uint32_t rebootMode :  3;
                    uint32_t bootState  :  3;
                    uint32_t bootRsrv   : 26;
                    uint32_t bootmsg[4];
                };
                struct                     /// I/O Trim
                {
                    uint32_t trimBufAddr;
                    uint32_t entryCnt :9;
                    uint32_t reqCnt :7;
                    uint32_t wunc     :1;
                    uint32_t rsvd2    :15;
                    uint32_t nsid0;
                    uint32_t rsvd[2];
                };

                struct   ///Sanitize
                {
                    union
                    {
                        uint32_t sanitizeDW10;
                        struct
                        {
                            uint32_t sanact           : 3;
                            uint32_t ause             : 1;
                            uint32_t owpass           : 4;
                            uint32_t oipbp            : 1;
                            uint32_t noDealllocate    : 1;
                            uint32_t rsvd31_10        : 22;
                        };
                    };

                    uint32_t overwritePattern;
                    uint32_t type                     : 2;
                    uint32_t sstatus                  : 2;
                    uint32_t firstSanitize            : 1;
                    uint32_t logTask                  : 1;
                    uint32_t dw3rsrv30_4              : 26;
                    uint32_t dw4[2];
                }sanitizeReq;
                struct
                {
                    uint32_t FC;
                    uint32_t value;
                }DASblink;
                union
                {
                    struct                 /// Format
                    {
                        uint32_t lbaf     : 4;
                        uint32_t nsId0    : 8;
                        uint32_t secType  : 3;
                        uint32_t type     : 4;
                        uint32_t entryCnt : 9;
                        uint32_t delType  : 2;
                        uint32_t rsvd2    : 2;
                        uint32_t laaS_L;
                        uint32_t laaS_U;
                        uint32_t laaE_L;
                        uint32_t laaE_U;
                        // uint32_t rsvd3[4];
                    }toLut;
                    struct
                    {
                        uint32_t lbaf;
                        uint32_t nsId0;
                        uint32_t ms;
                        uint32_t pi;
                        uint32_t pil;
                    }toHost;
                }formatMsg;
                struct                     /// SRS VUC Phy NAND Access
                {
                    // dw 0
                    uint32_t cmd                : 8;
                    uint32_t planes             : 3; //Plane to operate
                    uint32_t channel            : 5;
                    uint32_t ce                 : 4;
                    uint32_t lun                : 3;
                    uint32_t subPage            : 4;
                    uint32_t chainType          : 2;
                    uint32_t opMode             : 1; // 0 for TLC Mode , 1 for SLC Mode
                    uint32_t ecc                : 1;
                    uint32_t scramblerswitch    : 1;

                    // dw 1
                    uint32_t wl                 :16;
                    uint32_t plane              : 3;
                    uint32_t block              :13;

                    // dw 2
                    uint32_t xferCnt            : 6; ///< [5 : 0] Transfer unit (AU/Block count or bytes)
                    uint32_t startOffset        : 2; ///< [6 : 5] Start offset (AU/Block or bytes)
                    uint32_t SbMode             : 2; ///< [8 : 7] Soft Bit Decode Mode
                    uint32_t LlrTable           : 2; ///< [10: 9] LLR Table
                    uint32_t DLA                : 1; ///< [11] DLA Enable
                    uint32_t SB_DUMP            : 1; ///< [12] Output data
                    uint32_t rsvd0              :18; ///< [31:13] RSVD0 (AU/Block or bytes)

                    // dw 3
                    uint32_t* bufferAddress;    ///< [31: 0] Return to pc Buffer address

                    //dw4
                    union
                    {
                        uint32_t shiftReadVal;
                        struct
                        {
                            uint32_t   shiftReadD0      :8;
                            uint32_t   shiftReadD1      :8;
                            uint32_t   shiftReadD2      :8;
                            uint32_t   shiftReadD3      :8;
                        };
                    };

                }nandCmd;
                struct
                {
                     uint32_t errCode;
                     uint32_t rsvd[4];
                }hwErrAbort;

                struct   // Smart Add
                {
                    uint32_t tranferSize;
                    uint32_t rsvd[4];
                }SmartAdd;
            };
        } internal;                                         ///< IpcAdminCmdEntry_t.internalOnly=1, Host internal command
    };
} IpcAdminCmdEntry_t;
COMPILE_ASSERT((sizeof(IpcAdminCmdEntry_t) == 32),"IpcAdminCmdEntry_t == 32 bytes");

/// Entry type definition for the IPC queue used to return status from Media side to Frontend
typedef struct
{
    uint32_t            hostCmdId   : 16;               ///< Host Command Index 0~511
    uint32_t            rsvd0       : 15;               ///< reserved for furture usage
    uint32_t            phaseBit    : 1;                ///< Phase Bit use to speed up the discovery of new entry
    Error_t             error;                          ///< error code
} IpcIoStatusEntry_t;
COMPILE_ASSERT((sizeof(IpcIoStatusEntry_t) == 8),"IpcIoStatusEntry_t == 8 bytes");

typedef struct
{
    uint32_t                opcode      : 8;                ///< [7:0]  opcode
    uint32_t                hostCmdId   : 10;               ///< [17:8] host command index ID
    uint32_t                status      : 4;                ///< [21:18]Status 0:pass, 1:fail
    uint32_t                clusterId   : 2;                ///< [23:22]VSC target cpu Id
    uint32_t                coreId      : 2;                ///< [25:24]VSC target Core Id
    uint32_t                plpTest     : 1;                ///< [26]   plp selftest
    uint32_t                state       : 1;                ///< [27]
    uint32_t                nandTest    : 1;                ///< [28]   reserved  ///< VUC test
    uint32_t                isMiCmd     : 1;                ///< [29]
    uint32_t                internalOnly: 1;                ///< [30]
    uint32_t                phaseBit    : 1;                ///< [31]   Status 0:pass, 1:fail
    union
    {
        IpcCallbackState_t  pCallBackState;
        IpcCallback_t       pCallBack;                      ///< From IpcAdminCmdEntry_t
    };

    union
    {
        uint32_t                param0;                         ///< Parameter 0
        struct
        {
            uint16_t    sanitizeProg;
            union
            {
                uint16_t sanitizeStatus;
                struct
                {
                    uint16_t sstatus    : 3;
                    uint16_t number     : 5;
                    uint16_t gDataErase : 1;
                    uint16_t rsvd       : 7;
                };
            };
        }sanitize_cpl_sts;   //Sanitize cpl status

        struct
        {
            uint32_t length  :16;
            uint32_t result  :16;
        } security;

        struct
        {
            uint32_t tel_Bitmap  :8;
            uint32_t rsvd3       :24;
        };
    };

    uint32_t                param1;                         ///< Parameter 1
    uint32_t                param2;                         ///< Parameter 2
    uint32_t                param3;                         ///< Parameter 3
    Error_t                 error;
    uint32_t                rsvd[1];
} IpcAdminStatusEntry_t;
COMPILE_ASSERT((sizeof(IpcAdminStatusEntry_t) == 32),"IpcAdminStatusEntry_t == 32 bytes");

///@brief io data tranfer command Data Structure  from pp core to admin core
typedef struct
{
    uint32_t                hostCmdId;         ///< host command index ID
    uint32_t                Prp1Lo;            ///< PRP Entry 1 Low DW in the host
    uint32_t                Prp1Hi;            ///< PRP Entry 1 High DW in the host
    uint32_t                numberofDword;     ///< transfer Number of Dwords
    uint32_t                bufferAddress;     ///< source address in the pp core
    uint16_t                funId;
    uint8_t                 Reserved1[2];
    uint8_t                 Reserved2[8];
} IpcIoDataTransferCmdEntry_t;
COMPILE_ASSERT((sizeof(IpcIoDataTransferCmdEntry_t) == 32), "IpcIoDataTransferCmdEntry_t size shall be 32");

typedef struct
{
    uint32_t sqNum;
    uint32_t cqNum;
    uint32_t sqCnt;
    uint32_t cqCnt;
    HalFwQueueMgr64B_t** sqMgr;
    HalFwQueueMgr64B_t** cqMgr;
} IpccQueueMgr_t;

typedef enum AutoFreeBuffer_t
{
    cNoAutoFreeBuffer,     ///< do not free the supplied buffer
    cAutoFreeBuffer        ///< free the supplied buffer after the command has finished
} AutoFreeBuffer_t;

typedef enum XferEoc_t
{
   cXferEocAfterNotification,               ///< EOC shall be reported after the command callback function has been called.
   cXferEocImmediate,                       ///< EOC shall be reported immediately after transfer done.
   cXferEocManual,                          ///< EOC shall be reported manually.
   cXferEocInvalid
} XferEoc_t;

typedef union HcmdAttr_t
{
    uint32_t all;
    struct
    {
        bool                perfCmd             : 1;            ///< performance command
        uint16_t            errorPosted         : 1;            ///< error posted flag
        bool                overlapped          : 1;            ///< Overlapped command processing
        AutoFreeBuffer_t    autoFreeBuffer      : 1;            ///< automatic buffer deallocation before command completion
        uint16_t            xferMode            : 2;            ///< Interface dependent transfer mode
        XferEoc_t           xferEoC             : 2;            ///< host data transfer done command completion options
        HostXferDirection_t xferDir             : 2;            ///< data transfer direction (0=D2H, 1=H2D, 2=)
        uint16_t            type                : 2;            ///< command type
        bool                lba64               : 1;            ///< ATTR_LBA64
        bool                nsCheck             : 1;            ///< NS check (ATTR_NSID)
        uint16_t            DuSizeSetByFw       : 1;            ///< FW set Data Unit size for Compare command.
        uint16_t            wp                  : 1;            ///< Reserved
        uint16_t            adminMode           : 1;            ///< Admin mode check
        uint16_t            sanInProgress       : 1;            ///< Sanitize in progress
        uint16_t            notReady            : 1;            ///< Namespace Not Ready
        uint16_t            formatInProgress    : 1;            ///< Format in progress
        uint16_t            rsrv                :12;
    } b;
} HcmdAttr_t;
COMPILE_ASSERT(sizeof(HcmdAttr_t) == 4, "Should be 4 bytes");
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  One-time initialization routine of IPC Queue.

    @details
            - Disable IPC engines before set up IPC queue.
            - Reset write and read pointer of all the IPC queues.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Ipc_OneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    @brief  Get IPC queue location.

    @param[in]  void

    @return     IpccQueueLocation_t index of the location
**/
//-----------------------------------------------------------------------------
IpccQueueLocation_t Ipc_GetLocation(void);

//-----------------------------------------------------------------------------
/**
    @brief  update IPC Queue bitmap.

    @param[in]  qType                   Queue type
    @param[in]  qId                     Queue ID

    @return     void
**/
//-----------------------------------------------------------------------------
void Ipc_SetQueueBmp(IpccQueueType_t qType, uint32_t qId);

//-----------------------------------------------------------------------------
/**
    @brief  Set IPC Queue initialization done bitmap.
    1 DW per core, totally 10 DWs for 8*R8, 2*M7

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Ipc_SetQueueInitDoneBmp(void);

//-----------------------------------------------------------------------------
/**
    @brief  Set IPC Queue initialization done bitmap.
    1 DW per core, totally 10 DWs for 8*R8, 2*M7, the dedicated DW is set to 1h
    when the core complete its IPCC queue initialization.

    @param[in]  qInfo               Queue Info
    @param[in]  queueMgr            Queue Manger for local

    @return     void
**/
//-----------------------------------------------------------------------------
void SetupIpccQueue(const IpccQueueInfo_t* qInfo, IpccQueueMgr_t* queueMgr);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
