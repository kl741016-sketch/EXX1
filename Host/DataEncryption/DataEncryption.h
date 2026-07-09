//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

#pragma once

//=============================================================================
//
//! @file
//! @brief NVME module middle layer APIs
//!
//=============================================================================
#include "HalNvmeQArb.h"
#include "Debug.h"
#include "HalCpu.h"
#include "HalEhsmIromWrapper.h"
#include "HalEhsmMediaWrapper.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define BCM_DATA_ALIGN                   8   // DATA to be handled in BCM should by 8 byte-aligned.
#define AES_IV_MODE                      ccAesModeNone
#define __ALIGNED(x)                     __attribute__((aligned(x)))
#define MAX_KEY_BUF_SIZE_WORD            384 // 1.5KB
#define MAX_SIG_BUF_SIZE_WORD            128 // 0.5KB
#define MAX_ENCYRPTION_NS_NUMBER              (300)

#define DEFAULT_ENCRYPTION_NSID_MASK          0x7FFFFFFFFFFFFF

#define DEFAULT_ENCRYPTION_NSID               1
#define DEFAULT_ENCRYPTION_START_RANGE_INDEX  0
#define DEFAULT_ENCRYPTION_RANGE_COUNT        1
#define DEFAULT_ENCRYPTION_START_LBA          0
#define DEFAULT_ENCRYPTION_LBA_COUNT          0xffffffff

#define FDE_KEY_ARRAY_LEN           8
#define FDE_IV_ARRAY_LEN            4
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

typedef struct
{
    uint32_t AESKey[FDE_KEY_ARRAY_LEN]; // 256 bits
    uint32_t XTSKey[FDE_KEY_ARRAY_LEN]; // 256 bits
    uint32_t IV[FDE_IV_ARRAY_LEN];      // 128 bits
} KEY_INFO_t;

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @ brief Init the data encryption for hardware

    @param[in]   None

    @return      None
**/
//-----------------------------------------------------------------------------
// void DataEncryption_Init(void);
void DataEncryption_Init1(void);
// void SetMaesLookupTable(void);

/**
    @ brief Init the maes

    @param[in]
    uint32_t namespaceIndex --name space Index (zero base)
    uint32_t startRangeIndex -- starting range index (ns internal starting index)
    uint32_t rangeCount -- range count
    uint64_t lbaStartAddress -- starting lba
    uint64_t lbaCount -- lba count

    @return      None
**/
//-----------------------------------------------------------------------------
void DataEncryption_MaesInit(uint32_t namespaceIndex, uint32_t startRangeIndex, uint32_t rangeCount, uint64_t lbaStartAddress, uint64_t lbaCount);
void EhsmErom_Init(void);
