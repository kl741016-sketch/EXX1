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
/***********************************************************************************
*
* @file FirmwareConfig.h
*
* Firmware configuration.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "MrvlGen.h"
#include "Dram.h"
#include "DeviceTypes.h"
#include "Svc.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

#if CHK_FW_TYPE(FW_NORMAL)
    #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
    #define SUPPORT_POWER_DOWN              (FALSE)
    #else
    #define SUPPORT_POWER_DOWN              (true)
    #endif
#else
#define SUPPORT_POWER_DOWN              (FALSE)
#endif
#if SUPPORT_POWER_DOWN
#define AUTO_IDLE_POWER_DOWN            (true)  // 0: "pd" to power down  1: auto
#endif

#define SUPPORT_SRIOV                   (true)  // sriov
#if SUPPORT_SRIOV
  #define PF_CNTID                      (1)
  #define VQ_VI_FRT                     (127)   // SRS_Identify.xlsx specifies the value of VQFRT/VIFRT is 0x7F
  #define VQ_VI_FRSM                    (65)    // MRD 1.01 : The Drive SHOULD support VQFRSM/VIFRSM of 65
  #define SSDD22260_MARVELL_WA          (true)  // This workaround is used to fix the bug that in Single AU cmd, VFN and PFN in CREG FID mapping table are swapped by NVMe before the request goes to PCIe
#else
  #define PF_CNTID                      (1)
#endif

#define SUPPORT_SRIOV_FOR_UBUNTU        (FALSE)
#define SUPPORT_IOL_TEST                (FALSE)
#define SUPPORT_PCIE_SIG                (FALSE)

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define SANITIZE_TYPE_CMD           (0)
#define SANITIZE_TYPE_LOG           (1)

#define SUP_CRYPTO_ERASE            0x01
#define SUP_BLOCK_ERASE             0x02
#define SUP_OVERWRITE               0x04

#define NVME_SANITIZE_CAP           (SUP_CRYPTO_ERASE | SUP_BLOCK_ERASE | SUP_OVERWRITE)

/**
 * Sanitize Action
 */
#define SANACT_EXIT_FAILURE  0x1
#define SANACT_BLOCK_ERASE   0x2
#define SANACT_OVER_WRITE    0x3
#define SANACT_CRYPTO_ERASE  0x4

/**
 * Sanitize Status
 */
#define SAN_STATUS_INIT      0x0
#define SAN_STATUS_SUCCESS   0x1
#define SAN_STATUS_OPERATION 0x2
#define SAN_STATUS_FAILED    0x3
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef struct DdrInfo_t
{
    uint8_t name[8];            ///< DDR name
    uint8_t vendor[16];         ///< DDR vendor
    uint32_t type;              ///< DDR type (DDR4, LPDDR4, DDR5, LPDDR5)

    uint32_t speed;             ///< DDR through put
    uint32_t size;              ///< DDR module size
    uint32_t numCS;             ///< DDR Chip Select(Rank) number

    uint32_t status;            ///< DDR init status
} DdrInfo_t;

typedef enum PcieInfo_t
{
    cSinglePf = 0,                 ///<enable single pf (default)
    cSriov,                        ///<enable 32 vf
    cMultiPf,                      ///<enable 16 pf
    cDualPort,                     ///<enable dual port
    cCmb,                          ///<enable cmb
    cPmr                           ///<enable pmr
} PcieInfo_t;

typedef union {
    uint8_t all[128];
    struct{
        U64             history[2];  //cSiNumberOfTrunk

        U32             mgrBitMap;
        U32             progIdx[2];
        U32             readIdx[2];
        U16             progDie[2];
        U16             readDie[2];

        U16             quickIdx[2];
        U16             quickSector[2];
        U32             bootFromPLPTag;
    } d;
} tSI_BOOT_INFO;

typedef enum Encryption_t
{
    cEncryptionDisable = 0,              ///<disable encryption (default)
    cEncryptionEnable  = 1               ///<enable encryption
} Encryption_t;

/// @brief  Firmware configuration table definition.
typedef struct FirmwareConfig_t
{
    /// Bytes 0  ~  255 for System.
    uint32_t signature;         /// Signature
    DdrInfo_t ddrInfo;          /// DDR information
    InitBootMode_t bootMode;
    uint8_t        bootState;
    SvcReturnStatus_t svcRtnSts;
    uint8_t reserve0[180];

    /// Bytes 256 ~ 511 for Front-end.
    PcieInfo_t pcieFeatureSelect; /// PCIe information
    uint8_t encryptEnable;                    /// Encryption enable
    uint8_t consistentCmplEnable;             ///enable Consistent Completion Latency

    uint8_t miOverSmbusEn;                    ///< Enable MI Over Smbus
    uint8_t miOverPcieEn;                     ///< Enable MI Over PCIe
    uint8_t bootPartitionEnable;              ///< Enable Boot Partition
    uint8_t znsEnable;                        ///< Enable zoned namespace
    uint8_t sglEnable;                        ///< Enable SGL
    uint8_t nvmeDstrd[32];                    ///< Doorbell stride
    uint8_t reserve1[213];

    /// Bytes 512 ~ 767 for Back-end.
    NfInfo_t gNfInfo; // nand flash info
    uint8_t reserve2[128];

    /// SysInfo
    tSI_BOOT_INFO gSiBootInfo;

    /// Bytes 896 ~ 959  Cmd support


    uint8_t directiveMode :2;
    uint8_t venReserve    :6;
    uint8_t reserve3[63];

    /// Reserved.
    uint8_t reserve4[63];
    uint8_t checksum;           /// Checksum
} FirmwareConfig_t;
COMPILE_ASSERT(sizeof(FirmwareConfig_t) == 0x400, "Check the size of FirmwareConfig_t structure!");

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//----------------------------------------------------------------------------------
/**
    @brief  Firmware configration table one time initialization.

    @param[in]  void

    @return     void
**/
//----------------------------------------------------------------------------------
void FirmwareConfig_OneTimeInit(void);

void FirmwareConfig_UpdateCRC(void);

//----------------------------------------------------------------------------------
/**
    @brief  Gets the pointer of firmware configration table.

    @param[in]  enChecksum true:enable;false:disable

    @return     FirmwareConfig_t*   Return the pointer of firmware configration table
**/
//----------------------------------------------------------------------------------
FirmwareConfig_t* FirmwareConfig_GetFirmwareConfigPtr(bool enChecksum);

//NfInfo_t* FirmwareConfig_GetNfinfoPtr(void);

//tSI_BOOT_INFO* FirmwareConfig_GetSyInBootInfoPtr(void);

#define FirmwareConfig_GetNfinfoPtr()  (&(FirmwareConfig_GetFirmwareConfigPtr(true)->gNfInfo))
#define FirmwareConfig_GetSyInBootInfoPtr()  (&(FirmwareConfig_GetFirmwareConfigPtr(true)->gSiBootInfo))

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
static FirmwareConfig_t* FirmwareConfig_GetConfigPtr(void)
{
    if (_CLUSTER_ == cCluster2)
    {
        return (FirmwareConfig_t*)(HW_IDS_M7_ADDR + HW_IDS_SHARED_SIZE - sizeof(FirmwareConfig_t));
    }
    else
    {
        return (FirmwareConfig_t*)(HW_IDS_R8_ADDR + HW_IDS_SHARED_SIZE - sizeof(FirmwareConfig_t));
    }
}

//----------------------------------------------------------------------------------
/**
    @brief Get Ddr size from the hardware information

    @param[in]  void

    @return     uint64_t      Return the DDR size.
**/
//----------------------------------------------------------------------------------
uint64_t Dram_GetSize(void);

