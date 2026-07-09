#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalSflash.h"
#include "DeviceTypes.h"
#include "SerialFlash.h"
#include "BuildCommon.h"
#if (LOADER != DISABLE)
#include "Media.h"
#endif
//-----------------------------------------------------------------------------
//  Definitions: feature/function switch
//-----------------------------------------------------------------------------
#define SPI_BASE_ADDRESS        (HW_SPI_ADDR)
#define DP_VERSION              (0x05)

#define DISABLE_ZAO_DESIGN_CHANGES_MASK 0xFFF3FFFF      // Workaround for CORE CPU hang when FEATURE_NOT_SUPPORTED is enabled

#if (LOADER != DISABLE)
#define NUMOFCH                 gNfInfo.numCh
#define NUMOFBANK               gNfInfo.numBank
#define NUMOFPHYBLK             gNfInfo.numBlockPhysical
#define NUMOFPAGE               gNfInfo.numPage
#define NUMOFLUN                gNfInfo.numLun
#define NUMOFPLANE              gNfInfo.numPlane
#define CHIPDENSITY             1024
#define NANDODT                 0
#define NANDDRIVESTRENGTH       4
#define DEVODT                  5
#define DEVDRIVESTRENGTH        6

#define NANDCAP_4TB             4096  // G bytes units
#define NANDCAP_8TB             8192  // G bytes units
#define NANDCAP_16TB            16384 // G bytes units

#define NANDPHY_CLK_FREQ        2400  // MHz units

#define MFG_NAME_NUM            8
#define PDT_NAME_NUM            24
#define PCB_SERIAL_NUM          32
#define SERIAL_NUM              20
#define EUI_NUM                 8
#endif

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
void devProp_OnetimeInit(void);
void devProp_InitValue(void);
void devProp_DramTimingParameterInit(void);
void devProp_ProductInfoInit(void);
void devProp_UpdateRandSN(void);
uint32_t devProp_CheckValid(void);
Error_t devProp_Write(SfDeviceIndex_t deviceId, uint32_t dpbuffer, uint32_t size, SfDeviceCmdAndAttrTable_t *pSfDevices);
Error_t devProp_Read(SfDeviceIndex_t deviceId, uint32_t dpbuffer, uint32_t size, SfDeviceCmdAndAttrTable_t *pSfDevices);

// Device Property
/*===================================================================*/

// typedef struct SignatureInfo_t
// {
//     uint8_t signature[32];
// } SignatureInfo_t;

typedef struct Signature_t
{
    uint8_t         dpsignature[32];
    uint32_t        devicePropertyVersion;
    uint32_t        partitionRegistry[16];
    uint32_t        partitionBlockAddressTable[100];
    uint16_t        driveHwRevision;
    uint8_t         reserved_noCategory[26];
} Signature_t;
COMPILE_ASSERT((sizeof(Signature_t) == 528), "Signature_t shall be 528 bytes size"); 

typedef struct DramTimingParameter_t
{
    uint32_t freq_mhz;
    uint32_t ddr_type;
    uint32_t ddr_size;
    uint32_t burst_rdwr;
    uint32_t active_ranks;
    uint32_t device_config;
    uint32_t selfref_to_x32;
    uint32_t selfref_en;
    uint32_t powerDown_en;
    uint32_t deepPowerDown_en;
    uint32_t mr0_init;
    uint32_t mr1_init;
    uint32_t mr2_init;
    uint32_t mr3_init;
    uint32_t mr4_init;
    uint32_t mr5_init;
    uint32_t mr6_init;
    uint32_t idle_after_reset_x32;
    uint32_t min_stable_clock_x1;
    uint32_t max_rank_rd;
    uint32_t diff_rank_rd_gap;
    uint32_t diff_rank_wr_gap;
    uint32_t max_rank_wr;
    uint32_t ras_min;
    uint32_t ras_max;
    uint32_t faw;
    uint32_t wr2pre;
    uint32_t t_rc;
    uint32_t rd2pre;
    uint32_t t_xp;
    uint32_t wr2rd;
    uint32_t rd2wr;
    uint32_t readlatency;
    uint32_t writelatency;
    uint32_t t_mod;
    uint32_t t_mrd;
    uint32_t t_mrw;
    uint32_t t_rp;
    uint32_t t_rrd;
    uint32_t t_ccd;
    uint32_t t_cke;
    uint32_t t_rcd;
    uint32_t t_ckesr;
    uint32_t t_cksre;
    uint32_t t_cksrx;
    uint32_t t_ckcsx;
    uint32_t t_ckdpdx;
    uint32_t t_ckdpde;
    uint32_t t_ckpdx;
    uint32_t t_ckpde;
    uint32_t wr2rd_s;
    uint32_t t_rrd_s;
    uint32_t t_ccd_s;
    uint32_t tgear_hold;
    uint32_t tgear_setup;
    uint32_t tcmd_gear;
    uint32_t tsync_gear;
    uint32_t t_ckmpe;
    uint32_t t_mpx_s;
    uint32_t t_mpx_lh;
    uint32_t t_mrd_pda;
    uint32_t t_cmdcke;
    uint32_t t_wr_mpr;
    uint32_t t_ppd;
    uint32_t t_ccd_mw;
    uint32_t dfi_tphy_wrlat;
    uint32_t addrmap_cs_bit0;
    uint32_t addrmap_cs_bit1;
    uint32_t addrmap_bank_b0;
    uint32_t addrmap_bank_b1;
    uint32_t addrmap_bank_b2;
    uint32_t addrmap_col_b2;
    uint32_t addrmap_col_b3;
    uint32_t addrmap_col_b4;
    uint32_t addrmap_col_b5;
    uint32_t addrmap_col_b6;
    uint32_t addrmap_col_b7;
    uint32_t addrmap_col_b8;
    uint32_t addrmap_col_b9;
    uint32_t addrmap_col_b10;
    uint32_t addrmap_col_b11;
    uint32_t addrmap_row_b0;
    uint32_t addrmap_row_b1;
    uint32_t addrmap_row_b2_10;
    uint32_t addrmap_row_b11;
    uint32_t addrmap_row_b12;
    uint32_t addrmap_row_b13;
    uint32_t addrmap_row_b14;
    uint32_t addrmap_row_b15;
    uint32_t addrmap_row_b16;
    uint32_t addrmap_row_b17;
    uint32_t addrmap_bg_b0;
    uint32_t addrmap_bg_b1;
    uint32_t addrmap_row_b10;
    uint32_t rd_odt_delay;
    uint32_t rd_odt_hold;
    uint32_t wr_odt_delay;
    uint32_t wr_odt_hold;
    uint32_t rank0_wr_odt;
    uint32_t rank0_rd_odt;
    uint32_t rank1_wr_odt;
    uint32_t rank1_rd_odt;
    uint32_t rank2_wr_odt;
    uint32_t rank2_rd_odt;
    uint32_t rank3_wr_odt;
    uint32_t rank3_rd_odt;
    uint32_t vdac_vref_rnge;
    uint32_t vdac_vref_ctrl;
    uint32_t dq_zptrm;
    uint32_t dq_zntrm;
    uint32_t dq_zpdrv;
    uint32_t dq_zndrv;
    uint32_t ck_zpdrv;
    uint32_t ck_zndrv;
    uint32_t adcm_zptrm;
    uint32_t adcm_zntrm;
    uint32_t adcm_zpdrv;
    uint32_t adcm_zndrv;
    uint32_t plla_kvco;
    uint32_t plla_clkout_se_div_sel;
    uint8_t  reserved_dramparam[112];
} DramTimingParameter_t;
COMPILE_ASSERT((sizeof(DramTimingParameter_t) == 592), "DramTimingParameter_t shall be 592 bytes size"); 

typedef struct NandId_t
{
    uint8_t nandID[8];
    uint8_t reserved_nandID[8];
} NandId_t;
COMPILE_ASSERT((sizeof(NandId_t) == 16), "NandId_t shall be 16 bytes size"); 

typedef struct NandPublicConfigInDP_t
{
    uint32_t channelNum         :8;
    uint32_t bankNum            :8; // ce * lun
    uint32_t blockNum           :16;
    uint32_t pageNum            :16;
    uint32_t lunsPerTarget      :8;
    uint32_t alignment          :8;
    uint32_t nandODT;
    uint32_t nandDriveStrength;
    uint32_t devODT;
    uint32_t devDriveStrength;
    uint32_t chipDensity;
    uint8_t  reserved_1[16];
    uint32_t planeNum;
    uint8_t  reserved_NandConfig[32];
} NandPublicConfigInDP_t;
COMPILE_ASSERT((sizeof(NandPublicConfigInDP_t) == 80), "NandPublicConfigInDP_t shall be 80 bytes size"); 

typedef struct FilChannelContext_t
{
    uint32_t tPROG_TLC_Program      :16;
    uint32_t tPROG_pSLC_Program     :16;
    uint32_t tREAD_TLC_page         :8;
    uint32_t tREAD_pSLC_page        :8;
    uint32_t tREAD_fast_page        :8;
    uint32_t alignment              :8;
    uint32_t tErase_Interval        :8;
    uint32_t tPROG_Interval         :8;
    uint32_t tREAD_Interval         :8;
    uint32_t tRESET_Interval        :8;
    uint32_t tERASE                 :16;
    uint32_t tRST                   :16;
    uint32_t tEraseReset            :16;
    uint32_t tProgramReset          :16;
    uint32_t tEraseMaxSuspend       ;
    uint32_t tProgramMaxSuspend     ;
    uint32_t tDCBSYW2               :16;
    uint32_t tDCBSYW3               :16;
    uint8_t  reserved_FilChCntxt1[4];
} FilChannelContext_t;
COMPILE_ASSERT((sizeof(FilChannelContext_t) == 36), "FilChannelContext_t shall be 36 bytes size"); 

typedef struct DPFclLibNfidNandPhyInfo_t
{
    uint32_t  nandPhy_clk_freq;
    uint8_t   nandPhy_socDrv;
    uint8_t   nandPhy_cmdOdt;
    uint8_t   nandPhy_reOdt;
    uint8_t   nandPhy_weOdt;
    uint8_t   nandPhy_dataOdt;
    uint8_t   nandPhy_phsel0;
    uint8_t   nandPhy_phsel1;
    uint8_t   nandPhy_zp;
    uint8_t   nandPhy_zn;
    uint8_t   nandPhy_zpnOdt;
    uint8_t   reserved_nandPhyConfig[86];
} DPFclLibNfidNandPhyInfo_t;
COMPILE_ASSERT((sizeof(DPFclLibNfidNandPhyInfo_t) == 100), "DPFclLibNfidNandPhyInfo_t shall be 100 bytes size"); 

typedef struct CapacityInfo_t
{
    uint16_t nandCapacity;
    uint16_t dramCapacity;
    uint8_t  alignment[4];
    uint64_t totalNVMCapacity;
    uint8_t  reserved_CapacityInfo[16];
} CapacityInfo_t;
COMPILE_ASSERT((sizeof(CapacityInfo_t) == 32), "CapacityInfo_t shall be 32 bytes size");

typedef struct NANDReliabiltyInfo_t
{
    uint32_t maxDefectNumberAtFirst     :16;
    uint32_t maxDefectNumber            :16;
    uint32_t maxCount;
    uint32_t maxCountpSLC[2];
    uint8_t  reserved_NANDRely[32];
} NANDReliabiltyInfo_t;
COMPILE_ASSERT((sizeof(NANDReliabiltyInfo_t) == 48), "NANDReliabiltyInfo_t shall be 48 bytes size");

typedef struct FunctionalityOption_t
{
    uint8_t  hostIFSpeed;
    uint8_t  pcieLanesNum;
    uint8_t  PCIeVirtualFunctionNum;
    uint8_t  reserved_FuncOpt1[13];
} FunctionalityOption_t;
COMPILE_ASSERT((sizeof(FunctionalityOption_t) == 16), "FunctionalityOption_t shall be 16 bytes size");

typedef struct ManufacturerName_t
{
    uint8_t  manufacturerName[8];
} ManufacturerName_t;
typedef struct ProductName_t
{
    uint8_t  productName[24];
} ProductName_t;
typedef struct ProductVersion_t
{
    uint8_t  productVersion[2];
    uint8_t  reserved[6];
} ProductVersion_t;
typedef struct ControlModelNumber_t
{
    uint8_t  controlModelNumber[40];
} ControlModelNumber_t;
typedef struct SerialNumber_t
{
    uint8_t  serialNumber[20];
    uint8_t  reserved[4];
} SerialNumber_t;
typedef struct PcieVendorID_t
{
    uint16_t  pcieVendorID;
} PcieVendorID_t;
typedef struct PcieDeviceID_t
{
    uint16_t  pcieDeviceID;
} PcieDeviceID_t;
typedef struct PcieSubsystemVendorID_t
{
    uint16_t  pcieSubsystemVendorID;
} PcieSubsystemVendorID_t;
typedef struct PcieSubsystemID_t
{
    uint16_t  pcieSubsystemID;
} PcieSubsystemID_t;
typedef struct IeeeEui64_t
{
    union
    {
        uint64_t  eui64;
        struct
        {
          uint8_t  eui_64[8];
        };
    };
} IeeeEui64_t;
typedef struct PCBSerialNumber_t
{
    uint8_t  pcbSerialNumber[32];
} PCBSerialNumber_t;
typedef struct ProductInfo_t
{
    ManufacturerName_t       manufacturerName;
    ProductName_t            productName;
    ProductVersion_t         productVersion;
    ControlModelNumber_t     controlModelNumber;
    SerialNumber_t           serialNumber;
    PCBSerialNumber_t        pcbSN;
    PcieVendorID_t           massStoragePcieVendorID;
    PcieDeviceID_t           massStoragePcieDeviceID;
    PcieSubsystemVendorID_t  massStoragePcieSubsystemVendorID;
    PcieSubsystemID_t        massStoragePcieSubsystemID;
    PcieVendorID_t           simpleCtrlrPcieVendorID;
    PcieDeviceID_t           simpleCtrlrPcieDeviceID;
    PcieSubsystemVendorID_t  simpleCtrlrPcieSubsystemVendorID;
    PcieSubsystemID_t        simpleCtrlrPcieSubsystemID;
    uint32_t                 coreVoltage         :16;
    uint32_t                 coreVoltageForOTP   :16;
    uint32_t                 UDIDUniqueNumber;
    IeeeEui64_t              eui64;
    uint64_t                 UUIDUpper;
    uint64_t                 UUIDLower;
    uint8_t                  boardVariation;
    uint8_t                  reserved_ProductInfo[7];
} ProductInfo_t;
COMPILE_ASSERT((sizeof(ProductInfo_t) == 192), "ProductInfo_t shall be 192 bytes size");

typedef struct ThermalManager_t
{
    uint8_t  socTempThresholdCritical;
    uint8_t  nandTempThresholdCritical;
    uint8_t  dramTempThresholdCritical;
    uint8_t  thermalThrottlingThreshold;
    uint8_t  entryThermalThrottling;
    uint8_t  exitThermalThrottling;
    uint8_t  compositeTempCalibration;
    uint8_t  warningCompositeTemperatureThreshold;
    uint8_t  criticalCompositeTemperatureThreshold;
    uint8_t  reserved_thermal[23];
} ThermalManager_t;
COMPILE_ASSERT((sizeof(ThermalManager_t) == 32), "ThermalManager_t shall be 32 bytes size");

typedef struct NVMePowerManagement_t
{
    uint16_t powerState0MaxPower;
    uint16_t powerState0IdlePower;
    uint8_t  reserved_nvmepower[28];
} NVMePowerManagement_t;
COMPILE_ASSERT((sizeof(NVMePowerManagement_t) == 32), "NVMePowerManagement_t shall be 32 bytes size");

typedef struct PmicParameter_t
{
    uint16_t minimumCapacitanceuF;
    uint16_t mfgScreenCapacitanceuF;
    uint8_t  reserved_pmic[44];
} PmicParameter_t;
COMPILE_ASSERT((sizeof(PmicParameter_t) == 48), "PmicParameter_t shall be 48 bytes size");


typedef struct DeviceProperty_t
{   
    Signature_t               signature;
    DramTimingParameter_t     dramTimingParameter;
    NandId_t                  nandId;
    NandPublicConfigInDP_t    nandPublicConfigInDP;
    FilChannelContext_t       filChannelContext;
    DPFclLibNfidNandPhyInfo_t fclLibNfidNandPhyInfo;
    CapacityInfo_t            capacityInfo;
    NANDReliabiltyInfo_t      nandReliabiltyInfo;
    FunctionalityOption_t     functionalityOption;
    ProductInfo_t             productInfo;
    ThermalManager_t          thermalManager;
    NVMePowerManagement_t     nVMePowerManagement;
    PmicParameter_t           pmicParameter;
    uint8_t                   rsvd[2340];
    uint32_t                  dpCRC;
} DeviceProperty_t;
COMPILE_ASSERT((sizeof(DeviceProperty_t) == 4096), "DeviceProperty_t shall be less than 4096 bytes size");

typedef struct 
{
    uint8_t mfgName[8];
    uint8_t pdtName[24];
    uint8_t pcbSerialNum[32];
    uint8_t serialNum[20];
    uint8_t eui64[8];
}MfgInfo_t;


extern DeviceProperty_t*       gDeviceproperty;
extern uint32_t* gDP;

/*===================================================================*/

#ifdef __cplusplus
}
#endif

