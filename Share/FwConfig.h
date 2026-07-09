/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*
* @file FwConfig.h
*
* Define FW Support Feature List.
*
***********************************************************************************/
#pragma once
#include "BuildCommon.h"
#include "SysTypes.h"
///< PCI SubSys, Vendor and Device Ids
#define PCI_VENDOR_ID                           (0x1E95)    //(VID)   sstc:1E95 kic:1E0F       //identify:Byte0
#define PCI_VENDOR_ID_BIGEND                    (0x951E)    //(VID)   sstc:1E95 kic:1E0F for smbus BM Big End   //identify:Byte0

#define PCI_SUBSYS_VENDOR_ID                    (0x1E95)    //(SSVID) sstc:1E95 kic:1E0F       //identify:Byte2
#define PCI_DEVICE_ID                           (0x100F)    //(DID)   sstc:100F kic:0024

#define TOTAL_CORE_NUMBER                       (10)
//-----------------------------------------------------------------------------
// IO command and feature
//-----------------------------------------------------------------------------
#define RAM_DRIVE                               (FALSE)     // E2E
// #define RAM_DRIVE                            (TRUE)      // RAM
#define FTL_UPDATE_L2P                          (TRUE)
#define FTL_UPDATE_VAC                          (TRUE)
#define AUX_DEBUG                               (FALSE)
#define MINISRU_ENABLE                          (TRUE)
#define ENABLE_SQ_PAUSE                         (TRUE)
#define SYSINFO_PLP_READ                        (TRUE)
#define ERROR_BITMAP_POR_SPOR_TEST              (FALSE)
#define P2L_DEBUG_SHUTDOWN                      (TRUE)
#define SPOR_P2L_DEBUG_LOG                      (FALSE)
#define SPOR_P2L_SET_ERROR                      (FALSE)
#define P2L_SPOR_RB_OPT                         (TRUE)

#define BUF_ENABLE_POR                          (TRUE)
#define LUT_ENABLE_POR                          (TRUE)
#define SD_RESET_ENABLE                         (TRUE)
#define SPOR_TEST                               (FALSE)
#define REBUILD_DEBUG                           (FALSE)
#define HOST_FEATURE_MULTI_CHUNK                (DISABLE)    ///< Multi-chunk Read/Write
#define MULTI_WRITE_CH_ENABLE                   (ENABLE)
//#define RAW_SIZE_13_OP                          (ENABLE)
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define VPINFO_ENABLE                           (TRUE)
#else
#define VPINFO_ENABLE                           (FALSE)
#endif

#define RESET_DATA_DEGUG                        (FALSE)
#define HOST_TRACELOG_ENABLE                    (TRUE)
#define BUF_TRACELOG_ENABLE                     (TRUE)
#define LUT_TRACELOG_ENABLE                     (TRUE)
#define SYSINFO_TRACELOG_ENABLE                 (TRUE)
#define DFW_TRACELOG_ENABLE                     (TRUE)
#define BOOT_TRACELOG_ENABLE                    (TRUE)
#define PI_TRACELOG_ENABLE                      (TRUE)
//RAID Recovery
#define RAID_RECOV_DATA_DEGUG                   (FALSE)
#define RAID_RECOV_DEGUG_TEST                   (FALSE)
#define RAID_RECOV_DEGUG_TEST_HWLL              (FALSE)
#define POR_RAID_RECOV_DEBUG_TEST               (FALSE)
#define POR_FTL_RAID_RECOV_DEBUG_TEST           (FALSE)

#define BOOT_LOG_DEBUG                          (FALSE)
#define WFF_DEBUG                               (FALSE)
#define BLKLIST_DEBUG                           (TRUE)

// #define BCRC_FUNC_SUPPORT                       (FALSE)
#define METADATA_FUNC_SUPPORT                   (TRUE)
#define METADATA_DEBUG                          (FALSE)
#define PI_ERRSTA_ENABLE                        (TRUE)      // IOL 3.2.1

#define UNC_TABLE_ENABLE                        (TRUE)
//-----------------------------------------------------------------------------
// NVMe command and feature
//-----------------------------------------------------------------------------
/// Optional Asynchronous Events Supported (OAES) (IDFY 92_95)
#define CO_SUPPORT_NAMESPACE_ATTRIBUTE          TRUE

/// Optional Admin Command Support (OACS) (IDFY 256)
#define CO_SUPPORT_SECURITY                     (TCG_ENABLE)
#define CO_SUPPORT_FORMAT                       TRUE
#define CO_SUPPORT_FW_DOWNLOAD                  TRUE
#define CO_SUPPORT_NAMESPACE_MANAGEMENT         TRUE
#define CO_SUPPORT_DEVICE_SELF_TEST             TRUE
#define CO_SUPPORT_DIRECTIVES                   FALSE //TRUE
#define CO_SUPPORT_NVME_MI                      TRUE
#define CO_SUPPORT_VIRTUALIZATION               TRUE
#define CO_SUPPORT_GET_LBA_STATUS               FALSE

#define NVME_MI_DOWNFW_SUPPORT                  TRUE

/// Log Page Attributes (LPA) (IDFY 261)
#define CO_SUPPORT_LOGPAGE_PER_NAMESPACE        FALSE
#define CO_SUPPORT_LOGPAGE_COMMAND_EFFECTS      TRUE
#define CO_SUPPORT_LOGPAGE_TELEMETRY            TRUE
#define CO_SUPPORT_LOGPAGE_PERSISTENTLOG        TRUE

/// Admin Vendor Specific Command Configuration (AVSCC) (IDFY 264)
#define CO_SUPPORT_VENDORCMD                    TRUE

/// Host Controller Thermal Management Attributes (HCTMA) (IDFY 322)
#define CO_SUPPORT_THERMAL_MANAGEMENT           TRUE
//#define HCTMA_MIN_THERMAL_MANA                  76 + 273
//#define HCTMA_MAX_THERMAL_MANA                  85 + 273

/// Sanitize Capabilities (SANICAP) (IDFY 328)
#define CO_SUPPORT_SANITIZE                     TRUE

/// Optional NVM Command Support (ONCS) (IDFY 520)
#define CO_SUPPORT_COMPARE                      FALSE
#define CO_SUPPORT_WRITE_UNCORRECTABLE          TRUE
#define CO_SUPPORT_WUNC_SIZE                    TRUE

#define CO_SUPPORT_DATASET_MANAGEMENT           TRUE      // (TRUE : Trim/ReWrite)
#define CO_SUPPORT_WRITE_ZEROES                 FALSE
#define CO_SUPPORT_FEATURES_SELECT_SAVE         TRUE
#define CO_SUPPORT_RESERVATIONS                 FALSE
#define CO_SUPPORT_FEATURE_TIMESTAMP            TRUE
#define CO_SUPPORT_VERIFY                       TRUE
#define CO_SUPPORT_VERIFY_SIZE                  TRUE

/// Volatile Write Cache (VWC) (IDFY 525)
#define CO_SUPPORT_VOLATILE_WRITE_CACHE         FALSE

//Power State
#define CO_SUPPORT_POWER_STATE                  5

/// SRS VUC
#define CO_SUPPORT_SRS_KIOXIA_VUC               FALSE

/// SUPPORT DIRECTIVE
#define CO_SUPPORT_STREAM_DIRECTIVE             (FALSE)
#define CO_SUPPORT_PLACEMENT_DIRECTIVE          (FALSE)
#define CO_SUPPORT_YASTREAM_DIRECTIVE           (FALSE)

#define CO_SUPPORT_ENDURANCE                    (FALSE)
#define CO_SUPPORT_PCIE_EYE_SCAN                (FALSE)
#define CO_SUPPORT_LOGPAGE_SMART                (TRUE)
#define CO_SUPPORT_OCP_LATENCYMON               (TRUE)
#define CO_SUPPORT_LATENCYMON_FLUSH             (FALSE)
#define CO_SUPPORT_HOST_IF_LOG                  (FALSE)
#define CO_SUPPORT_HOST_IF_FEATURE              (FALSE)
//-----------------------------------------------------------------------------
//  Set feature
//-----------------------------------------------------------------------------
#define NUMBER_OF_FW_IO_QUEUE                   (128)       //SRS:128  //R.NVME2.2:256

#define CO_SUPPORT_META_EXTENDED_MODE           TRUE
#define CO_SUPPORT_META_SEPERATE_MODE           TRUE
#define CO_SUPPORT_META_P1_MODE                 TRUE
#define CO_SUPPORT_META_P2_MODE                 TRUE
#define CO_SUPPORT_META_P3_MODE                 TRUE
#define CO_SUPPORT_META_FIRST_BYTES             FALSE //TRUE
#define CO_SUPPORT_META_LAST8_BYTES             TRUE

#define CO_SUPPORT_NAMESPACE_WRITE_PROTECTION   FALSE
#define CO_SUPPORT_ERROR_INJECTION              FALSE

//-----------------------------------------------------------------------------
// NVMe command and Data core fetch command cnt
//-----------------------------------------------------------------------------
#define MAX_CMD_COUNT_ONE_SHOT                  (32)

//-----------------------------------------------------------------------------
//  Security
//-----------------------------------------------------------------------------
// #define TCG_NONE                                0
// #define TCG_OPAL                                1
// #define TCG_EDRV                                2
// #define TCG_PYRITE                              3

#if _TCG_ != TCG_NONE
#define TCG_ENABLE                              (TRUE)
#else
#define TCG_ENABLE                              (FALSE)
#endif

#if TCG_ENABLE
#define CO_SUPPORT_FDE                          (FALSE)
#else
#define CO_SUPPORT_FDE                          (TRUE)
#endif

#define CO_SUPPORT_AES                          (TRUE)
#define CO_SUPPORT_KEY_WRAP                     (TRUE)
#define CO_SUPPORT_PSID                         (TRUE)
#define CO_SUPPORT_BLOCK_SID_AUTH               (TCG_FS_BLOCK_SID_AUTH)
#if _TCG_ != TCG_PYRITE
#define CO_SUPPORT_CNL                          (FALSE)
#else
#define CO_SUPPORT_CNL                          (FALSE)
#endif

//-----------------------------------------------------------------------------
//  Aging
//-----------------------------------------------------------------------------
#if CHK_FW_TYPE(FW_MAF)
#define DRAM_CA_TRAINING                        (FALSE)
#define FT0_SUPPORT_SCAN_IBB                    (FALSE)
#define FT0_SUPPORT_SCAN_CHIPID                 (FALSE)
#else
#define DRAM_CA_TRAINING                        (TRUE)
#define FT0_SUPPORT_SCAN_IBB                    (FALSE)
#define FT0_SUPPORT_SCAN_CHIPID                 (FALSE)
#endif

#if CHK_FW_TYPE(FW_AGING)
#define AGING_MST_UART_ENABLE                   (TRUE)
#define AGING_EOL_ENABLE                        (FALSE)
#else
#define AGING_MST_UART_ENABLE                   (FALSE)
#define AGING_EOL_ENABLE                        (FALSE)
#endif
//-----------------------------------------------------------------------------
//  Get Log Page
//-----------------------------------------------------------------------------
#define NVME_ERROR_LOG_ENTIRIES                 0x80      ///< Error Log Page Entries (IDFY 262)
#if CHK_FW_TYPE(FW_NORMAL)
#define CO_SUPPORT_SMART_ADD                    TRUE
#else
#define CO_SUPPORT_SMART_ADD                    FALSE
#endif
#define SMART_ADD_SOLIDIGM                      FALSE

//-----------------------------------------------------------------------------
//  Namespace Management
//-----------------------------------------------------------------------------
#define DPC_TYPE1                               B_0
#define DPC_TYPE2                               B_1
#define DPC_TYPE3                               B_2
#define DPC_FIRST                               B_3
#define DPC_LAST                                B_4

#define NVME_DATA_PROT_CAPS                     (DPC_LAST|DPC_TYPE3|DPC_TYPE2|DPC_TYPE1)
//-----------------------------------------------------------------------------
//  Power Management
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Thermal Throttle
//-----------------------------------------------------------------------------
#define THERMAL_BLOCKING_MODE                   (TRUE)
#define THERMAL_THROTTLING_CONTROL              (TRUE)
#define THERMAL_DRAM_DOWNCLOCK_ENABLE           (FALSE)
#define THERMAL_16T_25W_RESTRICTION             (TRUE)
//-----------------------------------------------------------------------------
//  Debug feature
//-----------------------------------------------------------------------------
#if (CHK_FW_TYPE(FW_AGING))
#define DEBUGDUMP_ENABLE                        (FALSE)
#define FULLDUMP_ENABLE                         (FALSE)
#else
#define DEBUGDUMP_ENABLE                        (TRUE)
#define FULLDUMP_ENABLE                         (FALSE)
#endif
#define WORKLOADLOG_ENABLE                      (TRUE)
#define ADMIN_RECOVERY_ENABLE                   (TRUE)

#if ((CHK_FW_TYPE(FW_AGING)) || (CHK_FW_TYPE(FW_MAF)))
#if (_MODEL_TYPE_ == TYPE_U2)
#define UART_LOG_ENABLE                         (TRUE)
#else
#define UART_LOG_ENABLE                         (TRUE)
#endif
#else
#define UART_LOG_ENABLE                         (TRUE)
#endif
#define UART_SWITCH_PASSWORD                    (0x2946)
//-----------------------------------------------------------------------------
//  Media and Nand Error Recovery
//-----------------------------------------------------------------------------
#define MEDIA_DRR_ENABLE                        (FALSE)
#define MEDIA_SUSPEND                           (TRUE)
#define ELS_PROGRAM_ENABLE                      (_DAT_)

#if ((_GENERATION_ == GENERATION_VAIL_B0) && (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G))
    #define RAID_FEATURE_ENABLE                 (ENABLE)
#else
    #define RAID_FEATURE_ENABLE                 (DISABLE)
#endif

#if (RAID_FEATURE_ENABLE == ENABLE)
    #define LUT_RAID_ENABLE                     (TRUE)      // if true, then raid must be true
#else
    #define LUT_RAID_ENABLE                     (FALSE)
#endif

#ifdef MEDIA_SUSPEND
#define MEDIA_SUSPEND_DBG                       (FALSE)
#endif

#define PLPSIRECOVERY_ENABLE                    (FALSE)

#define HOST_FLUSH_ENABLE                       (TRUE)
#define RMW_ENABLE                              (TRUE)
#define FCL_POWERCREDIT_ENABLE                  (TRUE)
#define MEDIA_OPENROW_ENABLE                    (FALSE)

#define MEDIA_ERROR_INJECTION_EW_ENABLE         (FALSE) // Eease, Write error injection is enabled
#define MEDIA_ERROR_INJECTION_READ_ENABLE       (FALSE) // Read error injection is enabled
#define MEDIA_ERROR_INJECTION_RAID_ERR_ENABLE   (FALSE) // RAID read recovery error injection is enabled

#define MEDIA_ERROR_INJECTION_FREQ              (0x1FFF)
#define MEDIA_ERROR_INJECTION_RRCNT             (0x9)   // 0x9: TLC read fail, 0x7: SLC read fail

#define MEDIA_EMPTY_IN_BAD_DIE                  (TRUE)  // if true, Data core can do raid recovery (avoid write fail die)
#define MEDIA_READRETRY                         (TRUE)

#if MEDIA_READRETRY
    #define RR_DATA_DRAM                        (FALSE)
    #if (CHK_FW_TYPE(FW_NORMAL))
        #define RR_VTH_TRACK                    (TRUE)
        #define RR_SOFT_DECODE                  (TRUE)
        #define RR_TLC_FSB                      (FALSE)
        #define RR_SLC_SHIFT_RD                 (TRUE)
        #define RR_SLC_VTH_SB                   (FALSE)
    #else
        #define RR_VTH_TRACK                    (FALSE)
        #if (CHK_FW_TYPE(FW_AGING))
        #define RR_SOFT_DECODE                  (FALSE)
        #else
        #define RR_SOFT_DECODE                  (TRUE)
        #endif
        #define RR_TLC_FSB                      (FALSE)
        #define RR_SLC_SHIFT_RD                 (TRUE)
        #define RR_SLC_VTH_SB                   (FALSE)
    #endif
#else
    #define RR_DATA_DRAM                        (FALSE)
    #define RR_VTH_TRACK                        (FALSE)
    #define RR_SOFT_DECODE                      (FALSE)
    #define RR_TLC_FSB                          (FALSE)
    #define RR_SLC_SHIFT_RD                     (FALSE)
    #define RR_SLC_VTH_SB                       (FALSE)
#endif

#if (LOADER == DISABLE)
#define SRS_NANDVUC_BLKMGRINFO                  (TRUE)
#else
#define SRS_NANDVUC_BLKMGRINFO                  (FALSE)
#endif

#if (CHK_FW_TYPE(FW_NORMAL))
#define MEDIA_TRACELOG                          (TRUE)
#define MEDIA_BYPASS_ASSERT                     (TRUE)
#else
#define MEDIA_TRACELOG                          (FALSE)
#define MEDIA_BYPASS_ASSERT                     (FALSE)
#endif

#if(LOADER == DISABLE) && (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
#define NAND_TEMPERATURE_DETECT                 (FALSE)
#else
#define NAND_TEMPERATURE_DETECT                 (FALSE)
#endif

//-----------------------------------------------------------------------------
//  NPD Feature Enable
//-----------------------------------------------------------------------------
#if ((CHK_FW_TYPE(FW_NORMAL)) && (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G) && (LOADER == DISABLE))
#define NPD_FEATURE_ENABLE                      (ENABLE)
#define NPD_FEATURE_TEST                        (DISABLE)
#else
#define NPD_FEATURE_ENABLE                      (DISABLE)
#define NPD_FEATURE_TEST                        (DISABLE)
#endif

#if NPD_FEATURE_ENABLE
#define NPD_FEATURE_PATROL_READ_ENABLE          (TRUE)
#define NPD_FEATURE_RUNTIME_PR_ENABLE           (FALSE)
#define NPD_FEATURE_READ_DISTURB_ENABLE         (TRUE)
#define NPD_FEATURE_TOUCH_READ_ENABLE           (TRUE)
#define NPD_FEATURE_REFRESH_CRITERIA_ENABLE     (TRUE)
#define RR_HISTORY                              (TRUE)
#define RR_HISTORY_INDEX_BACK                   (TRUE)
#else
#define NPD_FEATURE_PATROL_READ_ENABLE          (FALSE)
#define NPD_FEATURE_RUNTIME_PR_ENABLE           (FALSE)
#define NPD_FEATURE_READ_DISTURB_ENABLE         (FALSE)
#define NPD_FEATURE_TOUCH_READ_ENABLE           (FALSE)
#define NPD_FEATURE_REFRESH_CRITERIA_ENABLE     (FALSE)
#define RR_HISTORY                              (FALSE)
#define RR_HISTORY_INDEX_BACK                   (FALSE)
#endif

#if NPD_FEATURE_ENABLE
#define NPD_NO_MARK_BAD_TEST_DEFINE             (FALSE)
#endif

#if (NPD_FEATURE_ENABLE) && (NPD_FEATURE_TEST)
#define NPD_READ_DISTURB_TEST_DEFINE            (TRUE)
#define NPD_READ_DISTURB_LIMIT_TEST_DEFINE      (TRUE)
#define NPD_WEAKBLOCKBMP_TEST_DEFINE            (TRUE)
#else
#define NPD_READ_DISTURB_TEST_DEFINE            (FALSE)
#define NPD_READ_DISTURB_LIMIT_TEST_DEFINE      (FALSE)
#define NPD_WEAKBLOCKBMP_TEST_DEFINE            (FALSE)
#endif

//-----------------------------------------------------------------------------
// FTL/GC Settings
//-----------------------------------------------------------------------------
#define NORMAL_STREAM_COUNT                     (3) // 4K, 4K+8, 4K+64
#define GC_STREAM_COUNT                         (1)
#define MAX_STREAM_NUM                          (NORMAL_STREAM_COUNT + GC_STREAM_COUNT)
#define HOST_FLUSH_STREAM_ID                    (0)
#define GC_FLUSH_STREAM_ID                      (1)
#define MAX_FLUSH_STREAM_CNT                    (2) // HOST + GC
#if CHK_FW_TYPE(FW_AGING)
#define ENABLE_GC                               (DISABLE)
#else
#define ENABLE_GC                               (ENABLE)
#endif
#define SUPPORT_READ_ONLY_MODE                  (TRUE)
#define SUPPORT_NVMEQRWT_WORKAROUND             (TRUE)
#define CQ_BMP_GROUP_CNT                        (NUMBER_OF_FW_IO_QUEUE / 32)
#define FTL_MSB_ENABLE                          (FALSE)
#define SMALL_SIZE_TEST                         (DISABLE)
#define PU_TEST_CNT                             (126)
#define GC_OP                                   (25)
#define AUXREAD_ENABLE                          (TRUE)
#define GC_SET_UNC                              (TRUE)
#if (SMALL_SIZE_TEST == DISABLE)
#define PUSH_RU_TO_DEFECT                       (TRUE)
#else
#define PUSH_RU_TO_DEFECT                       (FALSE)
#endif
#define BUFF_PERF_MEDIA_CHK                     (FALSE)
#define MEDIA_TRACK_JOB_TIME                    (FALSE)
#define TEST_GC_NO_WRITE                        (FALSE)
#define TEST_GC_NO_READ                         (FALSE)
#define TEST_ERASE_FAIL                         (FALSE)
#define TEST_P2L_INFO_FAIL                      (FALSE)
#define TEST_P2L_FAIL                           (FALSE)
#define TEST_SEQ_P2L_FAIL                       (FALSE)
#define TEST_RANDOM_FAIL                        (FALSE)
#define TEST_WEAR_LEVELING                      (FALSE)
#define TEST_GCR_FAIL                           (FALSE)
#define TEST_GCW_FAIL                           (FALSE)
#define TEST_GCW_FAIL_AT_SHUTDOWN               (FALSE)
#define TEST_AUX                                (FALSE)
#define TEST_GCW_FAIL_AUX                       (FALSE)     // dest prog fail --> p2l read fail --> aux flow
#define TEST_RW_FAIL                            (FALSE)
#define TEST_W_FAIL                             (FALSE)
#define TEST_NAND_INFO                          (FALSE)
#define TEST_RMW_READ_FAIL                      (FALSE)
#define TEST_RANDOM_STREAM                      (FALSE)
#define TEST_R_FAIL_INSERT_UNC                  (FALSE)
#define TEST_HWLLERR_NO_RAID                    (FALSE)

//-----------------------------------------------------------------------------
//Temp used when tuning finish remove it
//-----------------------------------------------------------------------------
#define PERFORMANCE_TUNING_ENABLE               (TRUE)
#define SUPPORT_FAST_WRITE_BUF                  (ENABLE)
// KIC improve
// #define KIC_IMPROVE_PUSH_POP
// #define KIC_IMPROVE_MSG_FETCH
// #define KIC_IMPROVE_MCOD_COMP_FETCH

//-----------------------------------------------------------------------------
//  Scan Defect Record good/Bad Block Settings
//-----------------------------------------------------------------------------
#define TEMP_WORKAROUND_DISABLE_PLIST           (TRUE)
#define SCANDEFCT_RECORD_GOODBK_ENABLE          (FALSE)
#define BLOCKLIST_INIT_ENABLE                   (TRUE)

//-----------------------------------------------------------------------------
//  Frontend decode/transfer related
//-----------------------------------------------------------------------------
#define MULTI_CHUNK_ENABLE                      (FALSE)
#define AUTO_CABM_ENABLE                        (TRUE)
/////////////////////////////////////Workaround For HW Issue///////////////////////////////////////
#define WORKAROUND_PRP_STARVATION_SSDD_20844    (TRUE)      //A1 will fix it
#define WORKAROUND_SSDD_23326                   (TRUE)      //Limit Fwll command count (FWLL + ZL + ZC)
#define FRC_ENABLE                              (TRUE)
#define REWRITE_SEND_CQ_IMMEDIATELY             (FALSE)
#define REWRITE_SEND_CQ_AFTER_XFER_DONE         (FALSE)
#define DATA_SRS_STATISTICS                     (TRUE)
#define DATA_TRACELOG_ENABLE                    (TRUE)
/////////////////////////////////////Workaround For FW Issue///////////////////////////////////////



/////////////////////////////////////Workaround For HW Issue SSSTC edit///////////////////////////////////////
#if (_GENERATION_ == GENERATION_VAIL_B0)
#define WORKAROUND_DOUBLE_COMPLETE_QUEUE        (TRUE)
#define WORKAROUND_PCIE_MISS_DETECTE_ISSUE      (FALSE)
#else
#define WORKAROUND_DOUBLE_COMPLETE_QUEUE        (FALSE)
#define WORKAROUND_PCIE_MISS_DETECTE_ISSUE      (TRUE)
#endif

//-----------------------------------------------------------------------------
//  MCOD Enable
//  Queue 0:Host / 1:Data0 / 2:Lut / 3:Data1
//
//  MCOD Flow:
//  Write->Host@Insert, Lut@Delete
//  Read->Data@Check
//-----------------------------------------------------------------------------

#define MCOD_WRITE_ENABLE                       (TRUE)
#define MCOD_READ_ENABLE                        (TRUE)
//-----------------------------------------------------------------------------
//  Workaround Item
//-----------------------------------------------------------------------------
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define NORMAL_URGENT_CAM_NUM                   (1506)
#else
#define NORMAL_URGENT_CAM_NUM                   (1024)
#endif
#define FORCE_UPDATE_RANDOM_SN                  (FALSE)
//-----------------------------------------------------------------------------
//  Experimental Features
//-----------------------------------------------------------------------------
// Capacity setting
#define RAMDISK_CAP                             (512 * MBYTE)   // ben
#define E2EDISK_CAP                             (uint64_t)186 * GBYTE

// Trim
#define TRIM_MAX_LBA_RANGE                      (256)
#define TRIM_BUFFER_SIZE                        (4 * KBYTE)
#define RANGE_BUFFER_SIZE                       (4 * KBYTE)
#define TRIM_UNALIGN_ENABLE                     (TRUE)

// Bellrock 1 support 3.84TB and/or 7.68TB at OP 7%. TNVMCAP for each capacity would be:
#if (_DWPD_ == DWPD1)
#define E2EDISK_CAP_DAT3_4TB                    (uint64_t)(3840755982336)
#define E2EDISK_CAP_DAT3_8TB                    (uint64_t)(7681501126656)
#define E2EDISK_CAP_DAT3_16TB                   (uint64_t)(15360950534144)
#else // (_DWPD_ == DWPD3)
#define E2EDISK_CAP_DAT3_4TB                    (uint64_t)(3200631791616)
#define E2EDISK_CAP_DAT3_8TB                    (uint64_t)(6401252745216)
#define E2EDISK_CAP_DAT3_16TB                   (uint64_t)(12800076283904)
#endif

#if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
#define DIE_NUM_4T                              (32)
#define DIE_NUM_8T                              (64)
#define DIE_NUM_16T                             (128)
#else
#define DIE_NUM_4T                              (64)
#define DIE_NUM_8T                              (128)
#define DIE_NUM_16T                             (256)
#endif

#define NVM_CAP_012                             (gNfInfo.numDie / DIE_NUM_8T)
#define NVM_CAP_124                             (gNfInfo.numDie / DIE_NUM_4T)

//for SRS
#define User_Capacity_4TB_OP7                   (uint64_t)3809  * GBYTE //  4096 GB * 0.93
#define User_Capacity_8TB_OP7                   (uint64_t)7618  * GBYTE //  8192 GB * 0.93
#define User_Capacity_16TB_OP7                  (uint64_t)15236 * GBYTE // 16384 GB * 0.93
#define User_Capacity_OP7                       ((NVM_CAP_124) * (User_Capacity_4TB_OP7))
//-----------------------------------------------------------------------------
// while time out value
//-----------------------------------------------------------------------------
#define WHILE_TIMEOUT_US(C, TO)                 {HwTimerTick_t tick = HalTimer_ReadTick(); while (C) {ASSERT(HalTimer_GetElapsedTimeUsec(tick) < TO);}}
#define WHILE_TIMEOUT_US_AND_PLP(C,TO)          {HwTimerTick_t tick = HalTimer_ReadTick(); while (C && PLP_GET_STATUS()) {ASSERT(HalTimer_GetElapsedTimeUsec(tick) < TO);}}
#define RESET_TIMEOUT_US                        (60  * 1000 * 1000) // 60s  Reset Time Out
#define PCIe_CNT_TIMEOUT_MS                     (2000)
#define PCIe_CNT_WAITPLP_MS                     (250)
//-----------------------------------------------------------------------------
// PLP Service
//-----------------------------------------------------------------------------
#define PLP_SERVICE_TEST                        (TRUE)
#define PLP_SERVICE_LOOP_TEST                   (FALSE)
#define PLP_PARTIAL_DEBUG                       (FALSE)
#define PLP_PLATFORM_PLOSS_CHECK_TIME           (250) // 250ms
#define PLP_3PLANE_TEST                         (FALSE)
#define PLP_GC_PLMT_MOVE                        (FALSE)
#if (DEBUGDUMP_ENABLE)
    #define PLP_FAIL_FACTOR                     (TRUE)
#else
    #define PLP_FAIL_FACTOR                     (FALSE)
#endif
#define PLP_REL_DEBUG                           (TRUE)
#define PLP_PARTIAL_RB_TEST                     (FALSE)
#if (RAID_FEATURE_ENABLE == ENABLE)
    #define PLP_TEST_READ_FAIL                  (DISABLE)
    #define PLP_TEST_XOR_FAIL                   (DISABLE)
#else
    #define PLP_TEST_READ_FAIL                  (DISABLE)
    #define PLP_TEST_XOR_FAIL                   (DISABLE)
#endif
#if (PLP_TEST_READ_FAIL == ENABLE)
    #define PLP_SET_BAD_BLOCK                   (FALSE)
#else
    #define PLP_SET_BAD_BLOCK                   (TRUE)
#endif
#if (CHK_FW_TYPE(FW_AGING))
#define PLP_TRACELOG                          (FALSE)
#else
#define PLP_TRACELOG                          (TRUE)
#endif
#define CHECK_VALID_STREAM                    (FALSE) // Might effect performance, plz disable if testing performance
#define PLP_NVME_ERROR_HANDLE                 (TRUE)
//-----------------------------------------------------------------------------
// TraceLog Service
//-----------------------------------------------------------------------------
#if (CHK_FW_TYPE(FW_AGING))
#define TRACELOG_SLOT0_ENABLE                   (FALSE)
#define TRACELOG_SLOT1_ENABLE                   (FALSE)
#else
#define TRACELOG_SLOT0_ENABLE                   (TRUE)
#define TRACELOG_SLOT1_ENABLE                   (TRUE)
#endif

//-----------------------------------------------------------------------------
//  Errata Workarounds
//-----------------------------------------------------------------------------
#define ERRTA_SSDD_22181                         (TRUE)

//-----------------------------------------------------------------------------
//  Nvme Recovery Service
//-----------------------------------------------------------------------------
#define NVME_RECOVERY_ENABLE                    (FALSE)

//-----------------------------------------------------------------------------
//  SMBus ARP Support
//-----------------------------------------------------------------------------
#define SMBus_ARP_ENABLE                        (ENABLE)

//-----------------------------------------------------------------------------
//  Svc Support
//-----------------------------------------------------------------------------
#define SVC_SUPPORT                             (TRUE)

//-----------------------------------------------------------------------------
//  Mute Specific Debug Message
//-----------------------------------------------------------------------------
#if (_MODEL_TYPE_ == TYPE_E3S)
    #define PLP_LOG_MUTE                                 (TRUE) // Mute PLP, Reset, NvmeError log
#else
    #define PLP_LOG_MUTE                                 (FALSE)
#endif
