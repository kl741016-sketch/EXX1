/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

#pragma once
/***********************************************************************************
*
* @file tar.h
*
* <Header file for tar>
*
***********************************************************************************/
#include "SysTypes.h"
/**
 * @brief The ASCII value for '0'.
 */
#define ASCII_ZERO      0x30

/**
 * @brief The size, in bytes, of a TAR file record.
 */
#define TAR_RECORD_SIZE 512

#define TMAGIC   "ustar"	/* ustar and a null */

/**
 * @brief Storage for a TAR header
 */
typedef struct tar_header
{				/* byte offset */
  char name[100];		/*   0 */
  char mode[8];			/* 100 */
  char uid[8];			/* 108 */
  char gid[8];			/* 116 */
  char size[12];		/* 124 */
  char mtime[12];		/* 136 */
  char chksum[8];		/* 148 */
  char typeflag;		/* 156 */
  char linkname[100];		/* 157 */
  char magic[6];		/* 257 */
  char version[2];		/* 263 */
  char uname[32];		/* 265 */
  char gname[32];		/* 297 */
  char devmajor[8];		/* 329 */
  char devminor[8];		/* 337 */
  char prefix[155];		/* 345 */
				/* 500 */
} tar_header_t;

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
extern uint32_t getTarNumRecords(uint64_t tarAddress, uint32_t * tarSize);
extern uint64_t getTarRecordAddress(uint64_t tarAddress, uint32_t recordNumber);
extern uint32_t getRecordSize(tar_header_t *tarHeader);
// extern u32 getHeaderVersion(u64 tarAddress, version_info_t *info);
