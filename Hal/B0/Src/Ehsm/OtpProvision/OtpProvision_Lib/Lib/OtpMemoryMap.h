//-----------------------------------------------------------------------------
//
// Copyright (c) 2021 Marvell. All rights reserved. The following file is
// subject to the limited use license agreement by and between Marvell and
// you, your employer or other entity on behalf of whom you act. In the
// absence of such license agreement the following file is subject to
// Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief Memory mapping definitions \n
//!
//=============================================================================

#pragma once

#ifndef _OTP_MEMORYMAP_H_
#define _OTP_MEMORYMAP_H_

// TODO:
#if defined(__clang__) // 1333
#define SHARED_IDS_ADDR 0x1b000000
#define SHARED_IDS_SIZE (1024 * 1024 * 4)
#define OTP_IMG_DOWNLOAD_BUFFER_ADDR (SHARED_IDS_ADDR + (SHARED_IDS_SIZE / 2))
#define OTP_IMG_DOWNLOAD_BUFFER_SZ (64 * 1024)
#define OTP_EHSM_SCRATCH_MEM_BASE_ADDR (OTP_IMG_DOWNLOAD_BUFFER_ADDR + OTP_IMG_DOWNLOAD_BUFFER_SZ)
#else // 1098
#define OTP_SHARED_TCM_ADDR 0x00900000
#define OTP_SHARED_TCM_SIZE (64 * 1024)
#define OTP_EHSM_SCRATCH_MEM_BASE_ADDR                                                                                 \
    (OTP_SHARED_TCM_ADDR + OTP_SHARED_TCM_SIZE - sizeof(OtpProvisionEhsmScratchMem_t))
#endif

#define BASE_BIU_ADDR 0x19000000
#define EHSM_MAILBOX_ADDR 0x19000000

#endif //_OTP_MEMORYMAP_H_
