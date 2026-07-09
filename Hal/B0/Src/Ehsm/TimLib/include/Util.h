//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

#ifndef __UTIL_H__
#define __UTIL_H__
// #include "Typedef.h"
#include "tim_lib.h"

#if DEBUG == 1
#include "stdio.h"
#define DEBUG_PRINT(fmt, ...)     \
    printf((const char *)fmt, ##__VA_ARGS__);
#else
#define DEBUG_PRINT(fmt, ...) {}
#endif

UINT32_T LogError(ERROR_MODULE_T errorModule, UINT16_T localErrorCode);
VOID_PTR alignAddr(size_t addr);

#endif /* __UTIL_H__ */
