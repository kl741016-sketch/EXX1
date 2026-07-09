//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

#ifndef __TYPEDEF_H__
#define __TYPEDEF_H__

#if defined(__GNUC__)
#include <stddef.h>
#else
#include <stdlib.h>
#include <stdint.h>
#endif

// Undefined Workaround
#ifndef eHSM
#define eHSM         (0)
#endif
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------
// #define TRUE 1
// #define FALSE 0
#define SIZE_2KBYTE 2048
#define BYTE_IN_WORD (4)
#define BIT_IN_BYTE (8)
#define BIT_IN_WORD (32)

// #define DISABLE 0
// #define ENABLE 1

// GNU tools already define NULL in stddef.h
#ifndef __GNUC__
#define NULL 0
#endif

#define PACKED __packed

//typedef unsigned int                                              size_t;
//typedef unsigned int                                              uint32_t;
typedef unsigned char U8;
typedef unsigned char UINT8_T;
typedef unsigned short UINT16_T;
typedef unsigned int UINT32_T;
typedef unsigned int U32;
typedef unsigned long long UINT64_T;
typedef unsigned int UINT_T;

typedef char INT8_T;
typedef short INT16_T;
typedef int INT32_T;
typedef long long INT64_T;
typedef long INTPTR_T;
typedef long S32;

typedef void *VOID_PTR;

typedef volatile unsigned char VUINT8_T;
typedef volatile unsigned short VUINT16_T;
typedef volatile unsigned int VUINT32_T;
typedef volatile unsigned long long VUINT64_T;

// Global typedefs for pointers to functions
//
typedef void (*PFV)(void); // parameterless void function

// Macros for register read/write.
#define REG8(x) ((*(volatile UINT8_T *)(x)))
#define REG16(x) ((*(volatile UINT16_T *)(x)))
#define REG32(x) ((*(volatile UINT32_T *)(x)))
#define REG64(x) ((*(volatile UINT64_T *)(x)))

#define ETRY(x) x
#define BYTE_ADDR(x) (x << 2)

// #define MAKE_U64(HIGH, LOW) (((UINT64_T)(HIGH) << 32) | (LOW)) ///< Make U64 with two U32 HIGH and LOW

// AC stands for "Address Cast"
#ifdef __aarch64__
#define AC(value) (value)
#else
#define AC(value) ((UINT32_T)(((unsigned long)(value)) & 0xFFFFFFFF))
#endif
/// Converts bit number to actual bit poisitions
#define BIT_RANGE(y, x) ((0xffffffff >> (31 - y)) & (0xffffffff << x))
// #define BIT(n) (1 << (n))
#define bit(n) (1 << (n))
// #define MIN(x, y) ((x) > (y) ? (y) : (x))
// #define MAX(x, y) ((x) > (y) ? (x) : (y))

#define BIT_0 (0x1)
#define BIT_1 (0x2)
#define BIT_2 (0x4)
#define BIT_3 (0x8)
#define BIT_4 (0x10)
#define BIT_5 (0x20)
#define BIT_6 (0x40)
#define BIT_7 (0x80)
#define BIT_8 (0x100)
#define BIT_9 (0x200)
#define BIT_10 (0x400)
#define BIT_11 (0x800)
#define BIT_12 (0x1000)
#define BIT_13 (0x2000)
#define BIT_14 (0x4000)
#define BIT_15 (0x8000)
#define BIT_16 (0x10000)
#define BIT_17 (0x20000)
#define BIT_18 (0x40000)
#define BIT_19 (0x80000)
#define BIT_20 (0x100000)
#define BIT_21 (0x200000)
#define BIT_22 (0x400000)
#define BIT_23 (0x800000)
#define BIT_24 (0x1000000)
#define BIT_25 (0x2000000)
#define BIT_26 (0x4000000)
#define BIT_27 (0x8000000)
#define BIT_28 (0x10000000)
#define BIT_29 (0x20000000)
#define BIT_30 (0x40000000)
#define BIT_31 (0x80000000)

#define SHIFT0(Val) ((UINT_T)(Val))
#define SHIFT1(Val) (((UINT_T)(Val)) << 1)
#define SHIFT2(Val) (((UINT_T)(Val)) << 2)
#define SHIFT3(Val) (((UINT_T)(Val)) << 3)
#define SHIFT4(Val) (((UINT_T)(Val)) << 4)
#define SHIFT5(Val) (((UINT_T)(Val)) << 5)
#define SHIFT6(Val) (((UINT_T)(Val)) << 6)
#define SHIFT7(Val) (((UINT_T)(Val)) << 7)
#define SHIFT8(Val) (((UINT_T)(Val)) << 8)
#define SHIFT9(Val) (((UINT_T)(Val)) << 9)
#define SHIFT10(Val) (((UINT_T)(Val)) << 10)
#define SHIFT11(Val) (((UINT_T)(Val)) << 11)
#define SHIFT12(Val) (((UINT_T)(Val)) << 12)
#define SHIFT13(Val) (((UINT_T)(Val)) << 13)
#define SHIFT14(Val) (((UINT_T)(Val)) << 14)
#define SHIFT15(Val) (((UINT_T)(Val)) << 15)
#define SHIFT16(Val) (((UINT_T)(Val)) << 16)
#define SHIFT17(Val) (((UINT_T)(Val)) << 17)
#define SHIFT18(Val) (((UINT_T)(Val)) << 18)
#define SHIFT19(Val) (((UINT_T)(Val)) << 19)
#define SHIFT20(Val) (((UINT_T)(Val)) << 20)
#define SHIFT21(Val) (((UINT_T)(Val)) << 21)
#define SHIFT22(Val) (((UINT_T)(Val)) << 22)
#define SHIFT23(Val) (((UINT_T)(Val)) << 23)
#define SHIFT24(Val) (((UINT_T)(Val)) << 24)
#define SHIFT25(Val) (((UINT_T)(Val)) << 25)
#define SHIFT26(Val) (((UINT_T)(Val)) << 26)
#define SHIFT27(Val) (((UINT_T)(Val)) << 27)
#define SHIFT28(Val) (((UINT_T)(Val)) << 28)
#define SHIFT29(Val) (((UINT_T)(Val)) << 29)
#define SHIFT30(Val) (((UINT_T)(Val)) << 30)
#define SHIFT31(Val) (((UINT_T)(Val)) << 31)

/// Macros for register structures:
#define __AT(X) __attribute__((at(X))) __attribute__((zero_init)) ///< locate at specified address
#define __AS(X) __attribute__((alias(X)))                                ///< name, type alias

// function pointer type
typedef void (*pFunction)(void);

#endif //__TYPEDEF_H__
