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
#include "SysTypes.h"
#include "FwConfig.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
typedef enum
{
    cLevel_0    = 0x00,
    cLevel_1    = 0x01,
    cLevel_2    = 0x02,
} GetLogPageSRSLevel_t;


typedef enum
{
    cVUCMode                = 0x00,
    //cFWOperationMode        = 0x01,
    //cSkipFWVersionCheck     = 0x02,
    //cSLCBufferControl       = 0x03,
    cRegisterBadBlock       = 0x04,
    cChangePercentage       = 0x05,
    cPatrolCycleTime        = 0x06,
    cPersLogSmartIntTime    = 0x07,
    cFakeTemparatureStart   = 0x08,
    cFakeTemparatureChange  = 0x09,
    cFakeTemparatureStop    = 0x0A,
    cRefreshFeatureControl  = 0x0B,
    cWriteMFGdata           = 0x0C,
    cRootPointerClear       = 0x0D,
    cBEControl              = 0x0E,
    cDriveStatus            = 0x0F,
    //cFirmwareInformation    = 0x10,
    cNandSetParameter       = 0x11,
    cNandAccessData         = 0x12,
    cDisableFWCompatibility = 0x13,
    cAnalyzeNand            = 0x14,

    //cGetBadBlockStatus      = 0x40,
    cEraseCount             = 0x41,
    cGetDeviceProperty      = 0x42,
    cGetManufacturingInfo   = 0x43,

    cPLPCapacitorDiagnosis  = 0xA0,
    cEraseDumpData          = 0xA1,
    cManufacturingMode      = 0xA2,
    cSetWLLIntervalTime     = 0xA3,
    cDASBlinkingMonitor     = 0xA4,
    cPlpPatrolCycleTime     = 0xA5,

} SRSVendorCmdActionCode_t;

typedef enum
{
    cClearSmart                = 0x00,
    cNoClearSmart              = 0x01,
    cFirstBoot                 = 0x100,
} SRSVendorCmdRootPointerClearCode_t;

typedef enum
{
    cBE_Standby = 0x00,
    cBE_Active  = 0x01,
} BackEndState_t;

typedef enum
{
    EccON  = 0x00,
    EccOFF = 0x01,
} SRSCmdEccEnable_t;

typedef enum
{
    ScramblerON  = 0x00,
    ScramblerOFF = 0x01,
} SRSCmdScramblerEnable_t;


typedef enum
{
    cNAND_Block_Manage_Info_Retrieve     = 0x01,
    cNAND_Read_By_Physical_Addr          = 0x02,
    cNAND_Write_By_Physical_Addr         = 0x03,
    cNAND_Erase_By_Physical_Addr         = 0x04,
    cNAND_Retry_Read_By_Physical_Addr    = 0x06,
    cNAND_SB_Retry_Read_By_Physical_Addr = 0x0A,
    cNAND_Command_Response               = 0x07,
} Set_Parameter_Physical_NAND_FC_t;

typedef enum
{
    cNAND_Diagnosis_Get_Result,
    cNAND_Block_Diagnosis,                
    cNAND_Column_Diagnosis,              
} Set_Parameter_Analyze_NAND_FC_t;
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe Admin Vendor Specific Command structure
#if CO_SUPPORT_SRS_KIOXIA_VUC
typedef struct
{
    AdminCommandCommon_t    DW9_0;             ///< DW0 to DW9
    uint32_t                NUMD;              ///< DW10
    uint32_t                OFST;              ///< DW11 Data Offset
    uint32_t                VscDW12;           ///< DW12
    uint32_t                VscDW13;           ///< DW13
    uint32_t                VscDW14;           ///< DW14
    uint32_t                ActionCodeSub :8;  ///< DW15 bits[7:0]
    uint32_t                ActionCodeMain:8;  ///< DW15 bits[15:8]
    uint32_t                FunctionCode  :16; ///< DW15 bits[31:16]
} VscAdminCommand_t;
#endif


/// @brief Register specific Bad Block(1 Block consume 8 bytes)
typedef  struct
{
    uint32_t defectType  :8;
    uint32_t dieNumber   :24;
    uint32_t blockNumber;
} BadBlockFormat_t;

typedef  struct
{
    BadBlockFormat_t   regSpecBadBlock[512];
} RegSpecBadBlock_t;

/// @brief SRS NVMe VUC - Write MFG Data 512bytes (Set Features)
//#pragma pack(1)
typedef  struct
{
    uint16_t Revision;      ///< Word 0
    uint16_t rsvd0;         ///< Word 1
    union
    {
        uint32_t ModifyFlag1;   ///< Word 2-3
        struct
        {
            uint32_t rsvd_f1_0                    :1; ///<bit [0]  reserved
            uint32_t modelNum                     :1; ///<bit [1]  Model Number
            uint32_t serialNum                    :1; ///<bit [2]  Serial Number
            uint32_t pcieDID                      :1; ///<bit [3]  PCIe Device ID
            uint32_t pcieVID                      :1; ///<bit [4]  PCIe Vendor ID
            uint32_t pcieSSDID                    :1; ///<bit [5]  PCIe Subsystem Device ID
            uint32_t pcieSSVID                    :1; ///<bit [6]  PCIe Subsystem Vendor ID
            uint32_t ieee                         :1; ///<bit [7]  EUI64
            uint32_t rsvd_f1_8                    :1; ///<bit [8]  reserved
            uint32_t totalNVMCap                  :1; ///<bit [9]  Totoal NVME Capacity
            uint32_t rsvd_f1_10                   :1; ///<bit [10] reserved
            uint32_t theThresholdOfBadBlockFirst  :1; ///<bit [11] The Threshold of Logical BadBlock When First Boot
            uint32_t theThresholdOfBadBlock       :1; ///<bit [12] The Threshold of Logical BadBlock
            uint32_t rsvd_f1_13                   :1; ///<bit [13] reserved
            uint32_t rsvd_f1_14                   :1; ///<bit [14] reserved
            uint32_t rsvd_f1_15                   :1; ///<bit [15] reserved
            uint32_t limitWEcount                 :1; ///<bit [16] Limit W/E Count of TLC Block
            uint32_t rsvd_f1_17                   :1; ///<bit [17] reserved
            uint32_t hostIFSpeed                  :1; ///<bit [18] Host I/F Speed
            uint32_t pcieLanes                    :1; ///<bit [19] The Number of PCIe Lanes
            uint32_t udid                         :1; ///<bit [20] UDID
            uint32_t UUID_U                       :1; ///<bit [21] UUID Upper
            uint32_t UUID_L                       :1; ///<bit [22] UUID Lower
            uint32_t rsvd_f1_2                    :9; ///<bit [23:31] reserved
        } f1;
    };
    union
    {
        uint32_t ModifyFlag2;   ///< Word 4-5
        struct
        {
            uint32_t rsvd_f2_0               :1;
            uint32_t SOCTempThresholdCrit    :1;
            uint32_t NANDTempThresholdCrit   :1;
            uint32_t DRAMTempThresholdCrit   :1;
            uint32_t TempThresholdThrottling :1;
            uint32_t rsvd_f2_5_31            :27;
        } f2;
    };
    uint32_t ModifyFlag3;   ///< Word 6-7
    uint32_t ModifyFlag4;   ///< Word 8-9
    uint16_t rsvd10[8];     ///< Word 10-17

    uint8_t  ModelNum[40];  ///< Word 18-37
    uint8_t  SerialNum[20];  ///< Word 38-47

    uint16_t DID;            // PCI_DEVICE_ID
    uint16_t VID;            // PCI_VENDOR_ID
    uint16_t SSID;           // PCI_SUBSYS_ID
    uint16_t SSVID;          // PCI_SUBSYS_VENDOR_ID
    uint8_t  IEEE[8];           ///< Word 52-55

    uint16_t rsvd56[64];         ///< Word 56-119
    uint64_t TotalNVMCapacity; //[2];     ///< Word 120-123

    uint16_t rsvd124;
    uint16_t TheThresholdOfBadBlockFirst;
    uint16_t TheThresholdOfBadBlock;
    uint16_t rsvd127[5];              ///< Word 127-131

    uint32_t LimitWEcount;
    uint32_t rsvd134;
    uint16_t HostIfSpeed;
    uint16_t PCIeLanes;
    uint32_t UDID;
    uint64_t UUIDUpper;            ///< Word 140-147
    uint64_t UUIDLower;            ///< Word 148-155
    uint16_t rsvd156[16];          ///< Word 156-163              

    uint16_t SRIS;
    uint16_t SSC;
    uint16_t rsvd166[4];              ///< Word 166-169

    uint16_t SOCTempThresholdCrit;    ///< Word 170
    uint16_t NANDTempThresholdCrit;   ///< Word 171
    uint16_t DRAMTempThresholdCrit;   ///< Word 172
    uint16_t TempThresholdThrottling; ///< Word 173
    uint16_t rsvd174[81];             ///< Word 174-254
    uint8_t  Signature;
    uint8_t  Checksum;

} SRSNvmeVucWriteMFGcommand_t;
//#pragma pack()
COMPILE_ASSERT(sizeof(SRSNvmeVucWriteMFGcommand_t)==512, "Write MFG Data shall be 512");


typedef struct
{
    uint8_t In_Revision[8];       //Internal revision
    uint8_t Ex_Revision[8];       //External revision

    // FirmWare ID
    uint16_t FW_Data;           //Data Struction Info
    uint16_t FW_Customize;      //Customize Info
    uint16_t FW_Hardware;
    uint16_t FW_Major;
    uint16_t FW_Minor;
    uint8_t FW_Reserved[2];

    uint8_t Reserved[228];
}FW_Property_Fleld_t;
COMPILE_ASSERT(sizeof(FW_Property_Fleld_t)==256, "FW_Property_Fleld_t be 256");

typedef struct
{
    uint8_t Version;
    uint8_t Revision;
    uint8_t VUCMode;
    uint8_t BootReason;
    //uint8_t OperationMode;
    uint8_t Reserved4;
    uint8_t Reserved5;
    uint8_t Thermal;
    uint8_t reserved7;
    uint8_t PatrolReadProgress[4];
    uint32_t Reserved[125];
}Drive_Status_Field_t;
COMPILE_ASSERT(sizeof(Drive_Status_Field_t)==512, "Drive_Status_Field_t be 512");

typedef struct
{
    uint32_t ActivateFWSlotNum;
    uint32_t Reserved1[7];
    uint32_t Slot1_FWRevision_External[8];
    uint32_t Slot1_FWRevision_Internal[8];
    uint32_t Slot1_FW_GUID[16];
    uint32_t Slot1_FWRevision_Extra[16];
    uint32_t Reserved56[12];
    uint32_t Slot2_FWRevision_External[8];
    uint32_t Slot2_FWRevision_Internal[8];
    uint32_t Slot2_FW_GUID[16];
    uint32_t Slot2_FWRevision_Extra[16];
    uint32_t Reserved116[12];
}Firmware_Information_t;
COMPILE_ASSERT(sizeof(Firmware_Information_t)==512, "Drive_Status_Field_t be 512");

typedef struct ATTR_PACKED
{
    uint32_t Namespace_ID;
    uint64_t LBA;
    uint16_t Global_Channel_Number;
    uint16_t CE_Num;
    uint16_t Lun_Num;
    uint16_t Plane_Num;
    uint16_t Nand_Block_Address; // phiscal address
    uint16_t Capacity_Mode;      // 0h for TLC mode, 1h for SLC mode
    uint16_t WL_Number;
    uint16_t Read_Mode;          // 0h for Lower page , 1h for Middle page , 2h for Upper page
    uint16_t Randomize_Mode;
    uint16_t Randomize_Key_Mode;
    uint32_t Randomize_Key;
    uint16_t ECC;                //0h for ECC ON , 1h for OFF
    uint16_t ECC_Frame_Format;
    uint16_t Shift_Value_A_Read;
    uint16_t Shift_Value_B_Read;
    uint16_t Shift_Value_C_Read;
    uint16_t Shift_Value_D_Read;
    uint16_t Shift_Value_E_Read;
    uint16_t Shift_Value_F_Read;
    uint16_t Shift_Value_G_Read;
    uint16_t Shift_Value_S8_Read;
    uint16_t Shift_Value_S9_Read;
    uint16_t Shift_Value_S10_Read;
    uint16_t Shift_Value_S11_Read;
    uint16_t Shift_Value_S12_Read;
    uint16_t Shift_Value_S13_Read;
    uint16_t Shift_Value_S14_Read;
    uint16_t Shift_Value_S15_Read;
    uint16_t Shift_Value_pSLC_Or_LM_Mode;
    uint16_t Command_Sequence;
    uint16_t Command_Data1;
    uint16_t Sb_Dump;
    uint16_t Sb_Mode;           // 0h: HSB/1h: FSB/2h: FSB+DLA
    uint16_t DLA;
    uint16_t LlrTableNum;       // 0h: Table num 0/1h: Table num 1/2h: Table num 2
    uint16_t cluster_offset;    // 0h-3h
    uint16_t Reserved39[213];
} Set_Parameter_Physical_NAND_t;
COMPILE_ASSERT(sizeof(Set_Parameter_Physical_NAND_t)==512, "Set_Parameter_Physical_NAND_t be 512");

typedef struct ATTR_PACKED
{
    uint16_t Channel_Num;
    uint16_t CE_Num;
    uint16_t Lun_Num;
    uint16_t Plane_Num;
    uint32_t Nand_Block_Address;    // phiscal address
    union
    {
        uint16_t WL_Num;
        struct
        {
            uint16_t string     : 2; ///bits[1:0]
            uint16_t WL         : 8; ///bits[9:2]
            uint16_t rsvd       : 6; ///bits[15:10]
        };
    };
    uint32_t DacValue;               ///<　Vth
    uint16_t Capacity_Mode;          /// 0h for TLC mode, 1h for SLC mode
    uint16_t Rsvd[246];

} Set_Parameter_Analyze_NAND_t;
COMPILE_ASSERT(sizeof(Set_Parameter_Analyze_NAND_t) == 512, "Set_Parameter_Physical_NAND_t be 512");

typedef struct
{
    uint32_t Slot0;
    uint32_t Slot1;
    uint32_t Slot2;
    uint32_t Reserved39[125];
} Set_Parameter_PR_CYCLE_t;
COMPILE_ASSERT(sizeof(Set_Parameter_PR_CYCLE_t) == 512, "Set_Parameter_PR_CYCLE_t be 512");

typedef struct
{
    uint32_t BlinkingCnt;
    uint32_t BlinkingTime;
    uint8_t  rsvd504[504];
}DAS_Monitor_Data_t;
COMPILE_ASSERT(sizeof(DAS_Monitor_Data_t)==512, "DAS_Monitor_Data_t be 512");
typedef struct ATTR_PACKED
{
    /// page0 //
    uint32_t Signature[4];
    uint32_t CRC0;
    uint32_t CRC1;
    uint32_t CRC2;
    uint32_t Reserved1;
    S8       Model_Version[4];
    uint32_t Reserved2[3];
    S8       MST_FW_Version[8];
    S8       HRT_Version[8];
    uint32_t DeviceProperty_Version;
    uint32_t NAND_Capacity;
    uint8_t  Reserved3[12216];
    /// page1 //
    uint8_t   Nand_Chip_ID[8192];
    uint64_t  NANDID[64];
    uint8_t   Controller_Chip_ID[32];
    uint8_t   ASIC_Revision[2];
    uint8_t   Reserved4[3550];
    /// page2 //
    uint8_t   Reserved5[12288];
    /// page3 - page23 //
    uint8_t   BadBlockTable[258048];
    /// page24 //
    uint8_t   Reserved6[12288];
    /// page25 - page46 //
    uint8_t   Screening_Log_Information[516020];
    uint8_t   Reserved7[76];
} Manufacturing_Information_t;
COMPILE_ASSERT(sizeof(Manufacturing_Information_t) == 823296, "Manufacturing_Information_t be 823296");

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------

// SRS Vendor Command E0
extern void SRSVendorCmdInit(void);
extern void GetLogPageSRSVendorCmd(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_SetFeatureSRSVendorCmd(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_GetFeatureSRSVendorCmd(HostAdminCmdCtx_t* pHostCmd);
