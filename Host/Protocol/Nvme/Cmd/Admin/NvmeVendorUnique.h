/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

#pragma once


//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "NvmeAdminCommands.h"
#include "AdminProcessorIpc.h"
#include "SysTypes.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------



#define SIGNATURE_CHK            0x4356544C // "LTVC" Little India)
#define SECURE_PROVISION         0x50524F56 // "PROV" for secure boot provision
#define SECURE_DEPLOY            0x44455059 // "DEPY" for secure boot deploy
#define ERASE_COUNT         2
#define VALID_COUNT         4

#define SN_BUFF_ADDR        0x4C
#define EUI64_BUFF_ADDR     0x68
#define MPINFO_SN_OFFSET    0x80C0
#define MPINFO_EUI64_OFFSET 0x80B8
#define MPINFO_FC_OFFSET    0x8108

#define PREFORMAT_ERROR     0x8070 // Preformat Error(PF)
//-----------------------------------------------------------------------------
//  VSC Function definitions:
//-----------------------------------------------------------------------------
typedef enum
{
    Vsc_NonSupport              = 0,
    Vsc_DeviceHWCheck           = 0x10,
    Vsc_DeviceFWCheck           = 0x11,
    Vsc_SysInfoOperation        = 0x12,
    Vsc_PurageOperation         = 0x13,
    Vsc_AgingOnlyOperation      = 0x14,
    Vsc_FTLRelatedOperation     = 0x15,
    Vsc_InternalTableOperation  = 0x16,
    Vsc_DebugOperation          = 0x17,
    Vsc_NvmeAlternative         = 0x18,
    Vsc_AgingSwpSetting         = 0x19,
    Vsc_SecurityOperation       = 0x1A,
    Vsc_AEREventTriger          = 0x1B,
} VscFunctionList_t;

//VscDeviceHWCheck
enum
{
    VSC_HW_READ_FLASHID       = 0x00,
    VSC_HW_READ_SFLASHID      = 0x01,
    VSC_HW_PCIE_CONFIG        = 0x10,
    VSC_HW_PCIE_DID_VID       = 0x11,
    VSC_HW_CHECK_PLP          = 0x20,
    VSC_HW_CHECK_PLP_PCCNT    = 0x21,
    VSC_HW_CHECK_SOC_TYPE     = 0x40,
    VSC_HW_VPD_INITIAL        = 0x50,
    VSC_HW_VPD_WRTIE          = 0x58,
    VSC_HW_VPD_READ           = 0x59,
    VSC_HW_READ_DRAM_DLL      = 0x60,
    VSC_HW_NOR_TEST           = 0x61,
    VSC_HW_NAND_TEST          = 0x62,
    VSC_HW_DRAM_VENDOR        = 0x63,
    VSC_HW_DRAM_ECC_TEST      = 0x64,
    VSC_HW_DRAM_ECC_CHECK     = 0x65
};

//VscDeviceFWCheck
enum
{
    VSC_FW_READFWCONFIG       = 0x00,
    VSC_FW_READ_FW_VERSION    = 0x40,
    VSC_FW_READ_BOOT_VERSION  = 0x80,
    VSC_FW_READ_HEALTH_CHECK  = 0x81
};

//SysInfo Read / Write Operation
enum
{
    VSC_SI_READ             = 0x00,
    VSC_SI_WIRTE            = 0x01
};

//Purge Operation
enum
{
    VSC_PG_FORMAT_MP        = 0x00,
    VSC_PG_FORMAT_FOB       = 0x01,
    VSC_PG_FORMAT_PCINFO    = 0x02,
    VSC_PG_VUC_DISABLE      = 0x40 
};

//VscAgingOperation
enum
{
    VSC_AG_ERASE_NANDFLASH  = 0x00,
    VSC_AG_SCAN_DEFECT      = 0x01,
    VSC_AG_AGING_BATCH      = 0x02,
    VSC_AG_PLIST_OP         = 0x03,
    VSC_AG_THRESHOLD        = 0x04,
    VSC_AG_CLEARTCG         = 0x05,
    VSC_AG_PLPTHRESHOLD     = 0x06,
    VSC_AG_ERDT_BATCH       = 0x07
};

//FTL-Related Operation
enum
{
    VSC_FTL_DISK_LOCK       = 0x00,
    VSC_FTL_DISK_UNLOCK     = 0x01,
    VSC_FTL_NAND_FLUSH_CNT  = 0x08,
    VSC_FTL_UNCT_INSERT     = 0x10,
    VSC_FTL_UNCT_DELETE     = 0x11,
    VSC_FTL_UNCT_RESET      = 0x12
};

//VscInternalTableOperation
enum
{
    VSC_TB_READ_ERASE_CNT   = 0x00,
    VSC_TB_READ_VAILD_CNT   = 0x01,
    VSC_TB_READ_GLIST       = 0x02,
    VSC_TB_READ_UNCTB       = 0x03,
    VSC_TB_READ_GLIST_wCntTotal = 0x04,
    VSC_TB_CLEAR_GLIST      = 0x10
};

//VscAgingDramOperation
enum
{
    VSC_DRAM_DLL_INTER      = 0x00,
    VSC_DRAM_SWEEPDLL       = 0x01,
    VSC_DRAM_CLEARDEPLOY    = 0x02,
    VSC_DRAM_DLL_DEFAULT    = 0x03,
    VSC_DRAM_CLEAR_DLL      = 0x04
};

//VscSecurityOperation
enum
{
    VSC_SECUREBOOTENABLE    = 0x20,
    VSC_SECUREBOOTSTATE     = 0x21,
};

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

typedef union
{
    U32 all;
    struct{
        U8       VscFunction;     ///< DW12 Byte 0 Function
        U8       VscMode;         ///< DW12 Byte 1 Mode
        U8       Dw12Byte2;       ///< DW12 Byte 2 Other
        U8       Dw12Byte3;       ///< DW12 Byte 3 Other
    };
} VscCommandMode_t;

/// @brief NVMe Admin Vendor Specific Command structure
typedef struct
{
    AdminCommandCommon_t    DW9_0;    ///< DW0 to DW9
    uint32_t                NDT;      ///< DW10
    uint32_t                NDM;      ///< DW11
    VscCommandMode_t        VscDW12;  ///< DW12
    uint32_t                VscDW13;  ///< DW13
    uint32_t                VscDW14;  ///< DW14
    uint32_t                Signature;///< DW15
} VscAdminCommand_t;


typedef struct
{
    VscAdminCommand_t*  pCdb;
    //MsgVsc_t*           pVscMsg;
    U8*                 pVenBuffer;
    U32                 xferSize;
} VscInternalInfo_t;

typedef Error_t (*VscCommandFunction_t)(HostAdminCmdCtx_t*, VscInternalInfo_t* pVscInternalInfo);

typedef struct
{
    VscCommandFunction_t    Fnt;
    U8                      cmdCode;
} VscFunction_t;


//-----------------------------------------------------------------------------
// VSC FW config structure
//-----------------------------------------------------------------------------
typedef struct
{
    U8      FatalErrorHeader[16];
    U32     AsicErrorCode;
    U32     NandErrorCode;
    U32     DramErrorCode;
    U32     SpiErrorCode;
    U32     OthersErrorCode;
} VscFatalError_t;

typedef struct
{
    U8      ClusterHeader[16];
    U32     ClusterType;
    U8      Reserved21_32[12];
    U32     ClusterCountIntrinsic;
    U32     ClusterCountCurrent;
    U32     ClusterCountMinimum;
    U32     ClusterUnitSizeInMB;
    U32     EraseCountEntrySize;
    U8      Reserved53_64[12];
    U32     ValidCountEntrySize;
    U8      Reserved69_80[12];
} VscCluster_t;

typedef struct
{
    U8      NandHeader[16];
    U8      NandFlashId[16];
    U32     ChCnt;
    U32     CeCnt;
    U32     LunCnt;
    U32     DieCnt;
    U32     PlaneWrite;
    U32     PlaneRead;
    U32     LaaSizeByte;
    U32     Reserved61_64;
    U32     PageSizeInByte;
    U32     PageCntInBlk;
    U32     UnitWriteSizeInKByte;
    U32     Reserved77_80;
} VscNandInfo_t;

typedef struct
{
    U8      DramHeader[16];
    U32     DramSizeInMB;
    U32     DramNumberOfCs;
    U32     Reserved[2];
} VscDramInfo_t;

typedef struct
{
    U8                  FwConfigHeader[16];
    U8                  AsicNickName[16];
    U8                  AsicRevision[16];
    U64                 AgingHeader;
    U32                 AgingRevision;
    U32                 IsAgingFw;
    U8                  VscBufferSizeInByte[16];
    U8                  SysinfoBufferSizeInByte[16];
    U8                  PcbaSn[16];
    U8                  DriveSn[20];
    U8                  reserved0[12];
    U8                  FwSvnRevision[16];
    U8                  reserved1[32];
    VscFatalError_t     FatalError;
    U8                  reserved2[28];
    VscCluster_t        Cluster;
    U8                  reserved3[48];
    VscNandInfo_t       NandInfo;
    U8                  reserved4[16];
    VscDramInfo_t       DramInfo;
} VscFwConfig_t;

//-----------------------------------------------------------------------------
//  DW13.DW14 Data Structure
//-----------------------------------------------------------------------------
typedef union
{
    U32 all32[2];
    struct{
        U32        VscHwOffset;
        U32        VscHwOpLen;
    }hw;
    struct{
        U32        VscfwOp;
        U32        reserved;
    }fw;
    struct{
        U32        VscSiOffset;
        U32        VscSiOpLen;
    }si;
    struct{
        U8         VscAgEn;
        U8         VscAgSettingOdt;
        U16        VscAgLoop;
        U8         VscAgGLevelLoop;
        U8         VscAgMode;
        U8         VscAgDieCheck;
        U8         VscAgDataCycle;
    }ag;
    struct{
        U32        VscTbOffset;
        U32        VscTbHeadTag;
    }tb;
    struct{
        U32        VscEccLba;
        U32        VscEccLen;
    }ft;
    struct{
        U16        VscSave;
        U16        VscThresholdCnt;
        U32        VscSaveOffset;
    }plp;
    struct{
        U16        VscThresholdSbkOp;
        U8         VscThresholdMaxRRC;
        U8         VscSuspendWlCycle;
        U8         reserved[4];
    }thshd;
    struct{
        U8         VscDLLPositiveDefault[4];
        U8         VscDLLNegativeDefault[4];
    }dll;
    struct{
        U32        VscNorTestTag;
        U32        VscNorTestTimes;
    }nor;
    struct{
        U32        VscDlogPageOffset;
        U32        VscDlogPageIdx;
    }dlog;
    struct{
        U8         VscDLLInterval;
        U8         VscDLLShift;
        U8         VscDLLTimes;
        U8         reserved[5];
    }swp;
    struct{
        U16        VscErdtRatio;
        U16        reserved[3];
    }erdt;
} VscSubData_t;

//-----------------------------------------------------------------------------
//  VSC Read FW Model String
//-----------------------------------------------------------------------------
typedef struct
{
    const U16 Info_Add;
    const U8  ModelInfo[16];
} VscMenuItem_t;

typedef struct
{
    const VscMenuItem_t *pMenuItems;
    const U8            nItems;
} VscMenu_t;

static VscMenuItem_t pMenuItems[] =
{
    {0x000,    "LITE-ON NVMe VSC"},
    {0x010,    "VAIL"},
    {0x020,    "A1"},
    {0x030,    "Aging"},
    {0x0C0,    "Fatal Error"},
    {0x100,    "Cluster"},
    {0x180,    "NAND Flash"},
    {0x1E0,    "DRAM"}
};
static VscMenu_t pMenu = {pMenuItems,sizeof(pMenuItems) / sizeof(pMenuItems[0])};

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------


