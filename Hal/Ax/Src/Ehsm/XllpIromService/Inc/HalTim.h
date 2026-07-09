//-----------------------------------------------------------------------------
//
//  Copyright (C) 2021 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
//-----------------------------------------------------------------------------

#pragma once

//=============================================================================
//
//! @file
//! @brief TIM
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

#define PIE_IMAGE_MAGIC_WORD             0x30504945 // 0PIE
#define AUTH_CMD_PACKAGE_MAGIC_WORD      0x30434D44 // 0CMD
#define RSA_KEY_MAGIC_WORD               0x52534154 // RSAT
#define EC_KEY_MAGIC_WORD                0x45434B54 // ECKT
#define DS_MAGIC_WORD                    0x44534E54 // DSNT

#define MAX_KEY_BUF_SIZE_WORD            384 // 1.5KB
#define MAX_SIG_BUF_SIZE_WORD            128 // 0.5KB

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

typedef enum _TimKeyAlgorithm_t
{
	cTimKeyAlgorithmAes,
	cTimKeyAlgorithmRsa,
	cTimKeyAlgorithmEcdsa,
} TimKeyAlgorithm_t;

typedef enum _TimHashAlgorithm_t
{
	cTimHashCsum32  = 0x04,
	cTimHashSha256 = 0x20,
	cTimHashSha384 = 0x30,
	cTimHashSha512 = 0x40,
} TimHashAlgorithm_t;

typedef enum _TimRsaSub_t
{
	cTimPkcsV15 = 1,
	cTimPkcsV22 = 2,
} TimRsaSub_t;

typedef union _TimKeyId_t
{
	uint32_t keyID;
	struct
	{
		uint32_t cskID   : 24;  // [23:0]
		uint32_t kakID   :  7;  // [30:24]
		uint32_t keyType :  1;  // [31] 0 -- asymmetric key, 1 -- symmetric key
	} inBit;
} TimKeyId_t;

typedef struct _TimBlockHeader_t
{
	uint32_t structSignatureID;// An ASCII signature of 4 characters
	uint16_t opCode; // The Opcode that the BootROM will use.
	uint16_t blockSize; // The block size in bytes
} TimBlockHeader_t;

typedef struct _RsaKeyWithToken_t
{
	TimBlockHeader_t timHeader;
	TimKeyId_t keyID;
	uint32_t tokenLenByte;
	uint16_t keyAlgorithmID;
	uint16_t keySubTypeID;
	uint32_t hashAlgorithmID;
	uint32_t keySizebit;
	uint32_t key[1]; // Exponent || Modulus
	uint32_t token[1];
} RsaKeyWithToken_t;

typedef struct _EcKeyWithToken_t
{
	TimBlockHeader_t timHeader;
	TimKeyId_t keyID;
	uint32_t tokenLenByte;
	uint16_t keyAlgorithmID;
	uint16_t keySubTypeID;
	uint32_t hashAlgorithmID;
	uint32_t keySizebit;
	uint32_t key[1];
	uint32_t token[1];
} EcKeyWithToken_t;

typedef union _KeyBlock_t
{
	RsaKeyWithToken_t rsaKeyBlock;
	EcKeyWithToken_t  ecKeyBlock;
} KeyBlock_t;

typedef struct _DigitalSignatureNoToken_t
{
	TimBlockHeader_t timHeader;
	uint32_t TIM_KEY_ID;
	uint32_t hashAlgorithmID;
	uint32_t timVersion;
	uint32_t digitalSignature[1];
} DigitalSignatureNoToken_t;

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------

