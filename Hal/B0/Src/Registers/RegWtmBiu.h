//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//!
//! @brief BIU Registers
//!
//=============================================================================

// Generated with Dullahan v1.4.4.62b2c23

#pragma once

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------

#include <stddef.h>
#include <stdint.h>
#include "SharedStruct.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMD                         :16;     ///<BIT [15:0] CMD
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} SecureProcessorCommand_t;

/// @brief 0xC4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMD_CNTR                    :3;      ///<BIT [2:0] CMD_CNTR
        uint32_t RSVD_3_7                    :5;      ///<BIT [7:3] Reserved
        uint32_t CMD_STATUS                  :8;      ///<BIT [15:8] CMD_STATUS
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] Reserved
    } b;
} CommandFifoStatus_t;

/// @brief 0xC8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SP_CMD_CMPLT                :1;      ///<BIT [0] SP_CMD_CMPLT
        uint32_t BCM_MEM_FAIL                :1;      ///<BIT [1] BCM_MEM_FAIL
        uint32_t RSVD_2_15                   :14;     ///<BIT [15:2] Reserved
        uint32_t HST_ADDR_RANGE              :1;      ///<BIT [16] HST_ADDR_RANGE
        uint32_t HST_QUEUE_FULL_ACCESS       :1;      ///<BIT [17] HST_QUEUE_FULL_ACCESS
        uint32_t HST_QUEUE_FULL              :1;      ///<BIT [18] HST_QUEUE_FULL
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] Reserved
    } b;
} HostIntrReset_t;

/// @brief 0xF8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALID                       :1;      ///<BIT [0] VALID
        uint32_t PARITY                      :18;     ///<BIT [18:1] PARITY
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] RESERVED
    } b;
} UuidErrorCorrectionControl_t;

/// @brief 0xFC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CORRECTION_DONE             :1;      ///<BIT [0] CORRECTION_DONE
        uint32_t UNCORRECTABLE_ERROR         :1;      ///<BIT [1] UNCORRECTABLE_ERROR
        uint32_t RSVD_2_31                   :30;     ///<BIT [31:2] RESERVED
    } b;
} UuidStatus_t;

/// @brief 0x100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] RESERVED
        uint32_t LCS_VALID                   :1;      ///<BIT [1] LCS_VALID
        uint32_t CM3_SLEEPING                :1;      ///<BIT [2] CM3_SLEEPING
        uint32_t CM3_SLEEPDEEP               :1;      ///<BIT [3] CM3_SLEEPDEEP
        uint32_t CM3_SRAM_SD                 :1;      ///<BIT [4] CM3_SRAM_SD
        uint32_t VDD_GATE                    :1;      ///<BIT [5] VDD_GATE
        uint32_t CLK_GATE                    :1;      ///<BIT [6] CLK_GATE
        uint32_t CM3_ROM_FAIL                :1;      ///<BIT [7] CM3_ROM_FAIL
        uint32_t CM3_RAM_FAIL                :1;      ///<BIT [8] CM3_RAM_FAIL
        uint32_t SPAD_MEM_FAIL               :1;      ///<BIT [9] SPAD_MEM_FAIL
        uint32_t RSVD_10_13                  :4;      ///<BIT [13:10] RESERVED
        uint32_t COM_ROM_CRC_MISMATCH        :1;      ///<BIT [14] COM_ROM_CRC_MISMATCH
        uint32_t RSVD_15_31                  :17;     ///<BIT [31:15] RESERVED
    } b;
} WtmBiuShadowStatus_t;

/// @brief 0x114
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LIFE_CYCLE_STATE            :4;      ///<BIT [3:0] life_cycle_state
        uint32_t PERMNT_DIS_UART             :1;      ///<BIT [4] permnt_dis_uart
        uint32_t PERMNT_DIS_SOC_JTAG         :1;      ///<BIT [5] permnt_dis_soc_jtag
        uint32_t PERMNT_DIS_BCM_JTAG         :1;      ///<BIT [6] permnt_dis_bcm_jtag
        uint32_t DIS_UART_STATE              :1;      ///<BIT [7] dis_uart_state
        uint32_t DIS_SOC_JTAG_STATE          :1;      ///<BIT [8] dis_soc_jtag_state
        uint32_t DIS_BCM_JTAG_STATE          :1;      ///<BIT [9] dis_bcm_jtag_state
        uint32_t REMAINING_UART_CONFIG       :4;      ///<BIT [13:10] remaining_uart_config
        uint32_t REMAINING_SOC_JTAG_CONFIG   :4;      ///<BIT [17:14] remaining_soc_jtag_config
        uint32_t REMAINING_BCM_JTAG_CONFIG   :4;      ///<BIT [21:18] remaining_bcm_jtag_config
        uint32_t RSVD_22_31                  :10;     ///<BIT [31:22] RESERVED
    } b;
} DeviceLcsAndDebugPortAccessStatus_t;

/// @brief 0x118
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DISABLE_BOOT_STRAP0         :1;      ///<BIT [0] disable_boot_strap0
        uint32_t DISABLE_BOOT_STRAP1         :1;      ///<BIT [1] disable_boot_strap1
        uint32_t DISABLE_BOOT_STRAP2         :1;      ///<BIT [2] disable_boot_strap2
        uint32_t DISABLE_BOOT_STRAP3         :1;      ///<BIT [3] disable_boot_strap3
        uint32_t DISABLE_BOOT_STRAP4         :1;      ///<BIT [4] disable_boot_strap4
        uint32_t DISABLE_BOOT_STRAP5         :1;      ///<BIT [5] disable_boot_strap5
        uint32_t DISABLE_BOOT_STRAP6         :1;      ///<BIT [6] disable_boot_strap6
        uint32_t SECURE_BOOT                 :1;      ///<BIT [7] secure_boot
        uint32_t ENCRYPTED_BOOT              :1;      ///<BIT [8] encrypted_boot
        uint32_t MEASURED_BOOT               :1;      ///<BIT [9] measured_boot
        uint32_t SECURE_BOOT_LOCK            :1;      ///<BIT [10] secure_boot_lock
        uint32_t ENCRYPTED_BOOT_LOCK         :1;      ///<BIT [11] encrypted_boot_lock
        uint32_t MEASURED_BOOT_LOCK          :1;      ///<BIT [12] measured_boot_lock
        uint32_t DSA_SCHEME_ID               :3;      ///<BIT [15:13] dsa_scheme_id
        uint32_t AES_SCHEME_ID               :4;      ///<BIT [19:16] aes_scheme_id
        uint32_t RSVD_20_31                  :12;     ///<BIT [31:20] RESERVED
    } b;
} BootromCfgStatus_t;

/// @brief 0x11C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECP_SUPPORT                 :1;      ///<BIT [0] ecp_support
        uint32_t FIPS_MODE                   :1;      ///<BIT [1] fips_mode
        uint32_t L0_FW_AES_KEY_READ_DIS      :1;      ///<BIT [2] L0_fw_aes_key_read_dis
        uint32_t UDS_READ_DISABLE            :1;      ///<BIT [3] uds_read_disable
        uint32_t RKEK_READ_DISABLE           :1;      ///<BIT [4] rkek_read_disable
        uint32_t RKEK_LOCK                   :1;      ///<BIT [5] rkek_lock
        uint32_t UUID_LOCK                   :1;      ///<BIT [6] uuid_lock
        uint32_t DISABLE_BCM_CRYPTO          :1;      ///<BIT [7] disable_bcm_crypto
        uint32_t DISABLE_BCM_SELF_TEST       :1;      ///<BIT [8] disable_bcm_self_test
        uint32_t DISABLE_SOC_CRYPTO          :1;      ///<BIT [9] disable_soc_crypto
        uint32_t AUTH_CMD_MODE               :1;      ///<BIT [10] auth_cmd_mode
        uint32_t KAK0_BINDING_DIGEST_PROVISIONED :1;      ///<BIT [11] kak0_binding_digest_provisioned
        uint32_t KAK1_BINDING_DIGEST_PROVISIONED :1;      ///<BIT [12] kak1_binding_digest_provisioned
        uint32_t KAK2_BINDING_DIGEST_PROVISIONED :1;      ///<BIT [13] kak2_binding_digest_provisioned
        uint32_t KAK3_BINDING_DIGEST_PROVISIONED :1;      ///<BIT [14] kak3_binding_digest_provisioned
        uint32_t L0_FW_AES_KEY0_PROVISIONED  :1;      ///<BIT [15] L0_fw_aes_key0_provisioned
        uint32_t L0_FW_AES_KEY1_PROVISIONED  :1;      ///<BIT [16] L0_fw_aes_key1_provisioned
        uint32_t L0_FW_AES_KEY2_PROVISIONED  :1;      ///<BIT [17] L0_fw_aes_key2_provisioned
        uint32_t L0_FW_AES_KEY3_PROVISIONED  :1;      ///<BIT [18] L0_fw_aes_key3_provisioned
        uint32_t UDS_PROVISIONED             :1;      ///<BIT [19] uds_provisioned
        uint32_t RKEK_PROVISIONED            :1;      ///<BIT [20] rkek_provisioned
        uint32_t PIE_LOAD_STATUS             :1;      ///<BIT [21] pie_load_status
        uint32_t RSVD_22                     :1;      ///<BIT [22] RESERVED
        uint32_t KEY_MANIFEST_LOAD_STATUS    :1;      ///<BIT [23] key_manifest_load_status
        uint32_t BCM_PANIC_STATE             :1;      ///<BIT [24] bcm_panic_state
        uint32_t EBG_START_UP_HEALTH_TEST_FAIL :1;      ///<BIT [25] EBG_start_up_health_test_fail
        uint32_t EBG_START_UP_HEALTH_TEST_DONE :1;      ///<BIT [26] EBG_start_up_health_test_done
        uint32_t EBG_CONTINUOUS_HEALTH_TEST_FAIL :1;      ///<BIT [27] EBG_continuous_health_test_fail
        uint32_t UDS_LOCK_STATUS             :1;      ///<BIT [28] uds_lock_status
        uint32_t PIE_LOCK_STATUS             :1;      ///<BIT [29] pie_lock_status
        uint32_t KEY_MANIFEST_LOCK_STATUS    :1;      ///<BIT [30] key_manifest_lock_status
        uint32_t RSVD_31                     :1;      ///<BIT [31] RESERVED
    } b;
} RootOfTrustSetupStatus_t;

/// @brief 0x120
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t KEY_MANIFEST_VERSION_CONTROL :16;     ///<BIT [15:0] key_manifest_version_control
        uint32_t KEY_REVOCATION_CONTROL      :3;      ///<BIT [18:16] key_revocation_control
        uint32_t RSVD_19_31                  :13;     ///<BIT [31:19] RESERVED
    } b;
} KeyRevokeStatus_t;

/// @brief 0x124
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LOADER_FW_SECURITY_VERSION  :4;      ///<BIT [3:0] loader_fw_security_version
        uint32_t MAIN_FW_SECURITY_VERSION    :5;      ///<BIT [8:4] main_fw_security_version
        uint32_t RSVD_9_31                   :23;     ///<BIT [31:9] RESERVED
    } b;
} FirmwareSecurityVersion_t;

/// @brief 0x134
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CORRECTION_DONE             :1;      ///<BIT [0] CORRECTION_DONE
        uint32_t UNCORRECTABLE_ERROR         :1;      ///<BIT [1] UNCORRECTABLE_ERROR
        uint32_t ADAPTIVE_CUTOFF_VALUE       :11;     ///<BIT [12:2] ADAPTIVE_CUTOFF_VALUE
        uint32_t REPITITION_CUTOFF_VALUE     :9;      ///<BIT [21:13] REPITITION_CUTOFF_VALUE
        uint32_t RSVD_22_30                  :9;      ///<BIT [30:22] RESERVED
        uint32_t LOCK                        :1;      ///<BIT [31] LOCK
    } b;
} EbgSettingStatus_t;

/// @brief 0x148
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MEASURED_UNENFORCED         :1;      ///<BIT [0] measured_unenforced
        uint32_t RS_MVB1                     :1;      ///<BIT [1] rs_mvb1
        uint32_t DISABLE_ELA                 :1;      ///<BIT [2] disable_ela
        uint32_t RS_MVB3                     :1;      ///<BIT [3] rs_mvb3
        uint32_t RS_MVB4                     :1;      ///<BIT [4] rs_mvb4
        uint32_t RS_MVB5                     :1;      ///<BIT [5] rs_mvb5
        uint32_t DEVICE_ID_KEY_SIZE          :1;      ///<BIT [6] device_id_key_size
        uint32_t DEVICE_ID_KEY_SEQB          :1;      ///<BIT [7] device_id_key_seqB
        uint32_t RS_MVB8                     :1;      ///<BIT [8] rs_mvb8
        uint32_t RS_MVB9                     :1;      ///<BIT [9] rs_mvb9
        uint32_t RSVD_10_31                  :22;     ///<BIT [31:10] RESERVED
    } b;
} AdditionalOtpStatusRegister_t;

typedef struct
{
    uint32_t commandParameter[16];                                          // 0x0 : CMD_PARAM0 / Command Parameter 0
    SecureProcessorCommand_t secureProcessorCommand;                        // 0x40 : CMD / Secure Processor Command
    uint8_t rsvd44[60];                                                     // 0x44 : rsvd_44 / rsvd_44
    uint32_t commandReturnStatus;                                           // 0x80 : CMD_RET_STATUS / Command Return Status
    uint32_t commandStatus[16];                                             // 0x84 : CMD_STATUS0 / Command Status 0
    CommandFifoStatus_t commandFifoStatus;                                  // 0xC4 : CMD_FIFO_STATUS / Command FIFO Status
    HostIntrReset_t hostIntrReset;                                          // 0xC8 : HST_INTERRUPT_RST / Host Interrupt Reset
    uint32_t hostIntrMask;                                                  // 0xCC : HST_INTERRUPT_MASK / Host Interrupt Mask
    uint32_t hostExceptionAddress;                                          // 0xD0 : HST_EXCEPT_ADDR / Host Exception Address
    uint32_t secureProcessorTrustRegister;                                  // 0xD4 : HST_TRUST / Secure Processor Trust Register
    uint32_t ehsmId;                                                        // 0xD8 : BCM_ID / eHSM ID
    uint32_t ehsmRevision;                                                  // 0xDC : BCM_REV / eHSM Revision
    uint32_t contextStatus;                                                 // 0xE0 : CONTEXT_STATUS / Context Status
    uint8_t rsvdE4[20];                                                     // 0xE4 : rsvd_e4 / rsvd_e4
    UuidErrorCorrectionControl_t uuidErrorCorrectionControl;                // 0xF8 : UUID_ECC / UUID Error Correction Control
    UuidStatus_t uuidStatus;                                                // 0xFC : UUID_STATUS / UUID Status
    WtmBiuShadowStatus_t wtmBiuShadowStatus;                                // 0x100 : SHADOW_REG_STATUS / SHADOW_REG_STATUS
    uint32_t uuid[4];                                                       // 0x104 : UUID_0 / UUID 0
    DeviceLcsAndDebugPortAccessStatus_t deviceLcsAndDebugPortAccessStatus;  // 0x114 : LCS_DEBUG_PORT_STATUS / Device LCS and Debug Port Access Status
    BootromCfgStatus_t bootromCfgStatus;                                    // 0x118 : BOOTROM_CONFIG_STATUS / BootROM Configuration Status
    RootOfTrustSetupStatus_t rootOfTrustSetupStatus;                        // 0x11C : ROOT_OF_TRUST_STATUS / Root of Trust Setup Status
    KeyRevokeStatus_t keyRevokeStatus;                                      // 0x120 : KEY_REVOC_STATUS / Key Revoke Status
    FirmwareSecurityVersion_t firmwareSecurityVersion;                      // 0x124 : FW_SECURITY_VERSION / Firmware Security Version
    uint8_t rsvd128[12];                                                    // 0x128 : rsvd_128 / rsvd_128
    EbgSettingStatus_t ebgSettingStatus;                                    // 0x134 : EBG_SETTING_STATUS / EBG Setting Status
    uint8_t rsvd138[16];                                                    // 0x138 : rsvd_138 / rsvd_138
    AdditionalOtpStatusRegister_t additionalOtpStatusRegister;              // 0x148 : ADDITIONAL_OTP_STATUS / Additional OTP Status Register
} WtmBiu_t;

COMPILE_ASSERT(offsetof(WtmBiu_t,commandParameter)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,secureProcessorCommand)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,commandReturnStatus)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,commandStatus)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,commandFifoStatus)==0xC4,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,hostIntrReset)==0xC8,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,hostIntrMask)==0xCC,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,hostExceptionAddress)==0xD0,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,secureProcessorTrustRegister)==0xD4,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,ehsmId)==0xD8,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,ehsmRevision)==0xDC,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,contextStatus)==0xE0,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,uuidErrorCorrectionControl)==0xF8,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,uuidStatus)==0xFC,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,wtmBiuShadowStatus)==0x100,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,uuid)==0x104,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,deviceLcsAndDebugPortAccessStatus)==0x114,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,bootromCfgStatus)==0x118,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,rootOfTrustSetupStatus)==0x11C,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,keyRevokeStatus)==0x120,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,firmwareSecurityVersion)==0x124,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,ebgSettingStatus)==0x134,"check register structure offset");
COMPILE_ASSERT(offsetof(WtmBiu_t,additionalOtpStatusRegister)==0x148,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile WtmBiu_t rBiu; ///< 0x19000000
