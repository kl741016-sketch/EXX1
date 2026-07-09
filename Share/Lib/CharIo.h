// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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
* @file CharIo.h
*
* Header file for Character I/O
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include "ErrorCodes.h"
#include "SysTypes.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define ASC_ESCAPE          '\e'
#define ASC_BACKSPACE       '\b'
#define ASC_LINEFEED        '\n'
#define ASC_RETURN          '\r'
#define ASC_NULL            '\0'

#define IS_DIGIT(X)         (('0' <= (X)) && ((X) <= '9'))  ///< is decimal digit
#define IS_UPPER(X)         (('A' <= (X)) && ((X) <= 'z'))  ///< is uppercase character
#define IS_LOWER(X)         (('a' <= (X)) && ((X) <= 'z'))  ///< is lowercase character
#define IS_HEX_DIGIT(X)     (AscToNum(X) < 16)              ///< is hexa digit

#define PutChar(value)                                          (PutCharFile(stdOut, (value)))
#define PutNewLine()                                            (PutNewLineFile(stdOut))
#define PutStr(pStr)                                            (PutStrFile(stdOut, (pStr)))
#define PutStrn(pStr, width)                                    (PutStrnFile(stdOut, (pStr), (width)))
#define PutHex(value, width)                                    (PutHexFile(stdOut, (value), (width)))
#define PutSdec(value, width)                                   (PutSdecFile(stdOut, (value), (width)))
#define PutUdec(value, width)                                   (PutUdecFile(stdOut, (value), (width)))
#define PutData(ch, addr, cnt, size, fptr)                      (PutDataFile((ch), (addr), (cnt), (size), (fptr), 0, 16))
#define PutDataEx(ch, addr, cnt, size, fptr, offset, bytes)     (PutDataFile((ch), (addr), (cnt), (size), (fptr), (offset), (bytes)))

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief character stream output (generic)
typedef struct
{
    void (*fptr)(void* stream, const char ch);
} StrOut_t;

/// @brief character stream output to UART
typedef struct tagSTR_OUT_UART StrOutUart_t;
struct tagSTR_OUT_UART
{
    void (*fptr)(const StrOutUart_t* pUartStr, const char ch);
    uint8_t portNum;
};

/// @brief character stream output to memory buffer
typedef struct tagSTR_OUT_MEM StrOutMem_t;
struct tagSTR_OUT_MEM
{
    void (*fptr)(StrOutMem_t* pMemStr, const char ch); ///< output function
    char* pBuffer;                                     ///< buffer pointer
    uint32_t size;                                     ///< buffer byte size
    uint32_t length;                                   ///< output length
};

/// @brief character stream output to STDIO using semi-hosting
typedef struct tagSTR_OUT_ARM StrOutArm_t;
struct tagSTR_OUT_ARM
{
    void (*fptr)(StrOutArm_t* pArmStr, const char ch); ///< output function
};

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
char NumToAsc(uint8_t value);
uint8_t AscToNum(const char asc);
char ToUpper(const char asc);

Cstr_t SkipChars(Cstr_t pStr, const char ch);
Cstr_t StrToNum(Cstr_t pStr, uint32_t* pNum);
Cstr_t StrIcmpMove(Cstr_t pStr, Cstr_t pPatternStr);

void PutCharUart(const StrOutUart_t* pUartStr, const char value);
void PutCharArm(StrOutArm_t* pArmStr, const char value);
void PutCharMem(StrOutMem_t* pMemStr, const char ch);

void PutCharFile(void* stream, const char value);
void PutNewLineFile(void* stream);
uint32_t PutStrFile(void* stream, Cstr_t pStr);
uint32_t PutStrnFile(void* stream, Cstr_t pStr, uint32_t width);

uint32_t PutHexFile(void* stream, uint32_t value, uint32_t width);
uint32_t PutSdecFile(void* stream, int32_t value, uint32_t width);
uint32_t PutUdecFile(void* stream, uint32_t value, uint32_t width);

uint32_t PutFormatFile(void* stream, Cstr_t fmtStr, ...);
uint32_t PutFormatVarFile(void* stream, Cstr_t fmtStr, va_list varArg);
void PutDataFile(const char ch, uint32_t address, uint32_t dumpCount, uint32_t itemSize, uint32_t (*ReadData)(uint32_t), uint32_t prtAddrOffset, uint32_t bytesPerLine);

uint32_t MemPrintf(void* pBuffer, uint32_t size, Cstr_t fmtStr, ...);

Error_t Itoa(uint32_t priValue, signed char* string);
signed char *CharCohesion(signed char *dest, const signed char *src);
