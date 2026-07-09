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
* @file CharIo.c
*
* The character input, output and manipulation.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include <stdio.h>
#include "HalUart.h"
#include "CharIo.h"
#include "Debug.h"
#include "Cpu.h"
#include "Uart.h"
#include "FwConfig.h"
// ------------Undef------------
#define STDIO_SEMI_HOSTING (0)
// -----------------------------
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define ACQUIRE_UART_SLOCK(S)         (HalCpu_SpinLock(S))
#define RELEASE_UART_SLOCK(S)         (HalCpu_SpinUnlock(S))

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    Convert number to hexa decimal ascii code.\n
    This code doesn't check the range of number.

    @param[in]  value    value to convert

    @return    ascii code
**/
//-----------------------------------------------------------------------------
char NumToAsc(uint8_t value)
{
    value &= 0xF;

    return (value >= 10) ? (((char)value - 10) + 'A') : ((char)value + '0');
}

//-----------------------------------------------------------------------------
/**
    Convert hexa decimal ascii code to number

    @param[in]  asc      ascii code value

    @return    16 if not hexa-decimal ascii, else converted number
**/
//-----------------------------------------------------------------------------
uint8_t AscToNum(const char asc)
{
    if ('0' <= asc && asc <= '9') return ((uint8_t)(asc - '0'));

    if ('A' <= asc && asc <= 'F') return ((uint8_t)((asc - 'A') + 10));

    if ('a' <= asc && asc <= 'f') return ((uint8_t)((asc - 'a') + 10));

    return 16;    // error
}

//-----------------------------------------------------------------------------
/**
    Convert lowercase character to uppercase.

    @param[in]  asc    ascii code to convert

    @return    uppercase character code
**/
//-----------------------------------------------------------------------------
char ToUpper(const char asc)
{
    return IS_LOWER(asc) ? asc+'A'-'a' : asc;
}

//-----------------------------------------------------------------------------
/**
    Skip characters in string

    @param[in]  pStr     pointer to string
    @param[in]  ch       character to skip

    @return    pointer to the first occurrence of not matched character in the string
**/
//-----------------------------------------------------------------------------
Cstr_t SkipChars(Cstr_t pStr, const char ch)
{
    while (*pStr == ch)
    {
        pStr++;
    }

    return pStr;
}

//-----------------------------------------------------------------------------
/**
    Convert hexa decimal string to number.\n
    This code doesn't check the error, stop convertion immediatly at the position of error\n.

    @param[in]  pStr     pointer to hexa decimal string
    @param[out] pNum     converted hexa decimal number

    @return    pointer to the first occurrence of non hexa decimal character in the string
**/
//-----------------------------------------------------------------------------
Cstr_t StrToNum(Cstr_t pStr, uint32_t* pNum)
{
    uint32_t num   = AscToNum(*pStr);
    uint32_t value = 0;

    while (num < 16)
    {
        value = (value << 4) + num;
        pStr++;
        num = AscToNum(*pStr);
    }

    *pNum = value;

    return pStr;
}

//-----------------------------------------------------------------------------
/**
    Compare string without case sensitivity and move string pointer if matched.

    @param[in]  pStr1   string to be scanned
    @param[in]  pStr2   string to compare

    @return     NULL if not matched
**/
//-----------------------------------------------------------------------------
Cstr_t StrIcmpMove(Cstr_t pStr1, Cstr_t pStr2)
{
    while (*pStr2 != ASC_NULL)
    {
        bool foundMiscompare = (ToUpper(*pStr1) != ToUpper(*pStr2));
        pStr1++;
        pStr2++;

        if (foundMiscompare)
        {
            return NULL;
        }
    }

    return pStr1;
}

//-----------------------------------------------------------------------------
/**
    Print a character to UART.

    @param[in] stream     output stream pointer (UART)
    @param[in] value      character data to print out
**/
//-----------------------------------------------------------------------------
void PutCharUart(const StrOutUart_t* pUartStr, const char value)
{
    //uint8_t portNum = pUartStr->portNum;

    while (!HalUart_IsTxReady())
    {
        // wait for Tx Ready
    }

    HalUart_Transmit((unsigned char)value);
}

//-----------------------------------------------------------------------------
/**
    Print a character to memory buffer.

    @param[out] pMemStr   pointer to memory stream output
    @param[in]  value     character data to print out
**/
//-----------------------------------------------------------------------------
void PutCharMem(StrOutMem_t* pMemStr, char ch)
{
    if (pMemStr->length < pMemStr->size)
    {
        *(pMemStr->pBuffer + pMemStr->length) = ch;
    }
    pMemStr->length++;
}

//-----------------------------------------------------------------------------
/**
    Print a character to ARM STDIO.

    @param[in] stream     output stream pointer (ARM STDIO)
    @param[in] value      character data to print out
**/
//-----------------------------------------------------------------------------
#if (STDIO_SEMI_HOSTING == ENABLE)
void PutCharArm(StrOutArm_t* pArmStr, uint8_t value)
{
    putchar(value);
}
#endif

//-----------------------------------------------------------------------------
/**
    Print a character to stream.

    @param[out] stream    pointer to stream output
    @param[in]  value     character data to print out
**/
//-----------------------------------------------------------------------------
void PutCharFile(void* stream, const char value)
{
    if (stream == NULL)
    {
        return;
    }

    ((StrOut_t *)stream)->fptr(stream, value);
}

//-----------------------------------------------------------------------------
/**
    Print a string to stream.

    @param[out] stream    pointer to stream output
    @param[in]  pStr      pointer to string to print out

    @return number of printed out characters
**/
//-----------------------------------------------------------------------------
uint32_t PutStrFile(void* stream, Cstr_t pStr)
{
    uint32_t length = 0;

    while (*pStr != ASC_NULL)
    {
        PutCharFile(stream, *pStr);
        pStr++;
        length++;
    }

    return length;
}

//-----------------------------------------------------------------------------
/**
    Print a string to stream.\n

    @param[out] stream    pointer to stream output
    @param[in]  pStr      pointer to string to print out
    @param[in]  width     number of characters to be printed

    @return number of printed out characters
**/
//-----------------------------------------------------------------------------
uint32_t PutStrnFile(void* stream, Cstr_t pStr, uint32_t width)
{
    uint32_t length;

    length = PutStrFile(stream, pStr);

    for ( ; length<width; length++ )
    {
        PutCharFile(stream, ' ');
    }

    return length;
}

//-----------------------------------------------------------------------------
/**
    Print new line characters "\r\n" to stream.

    @param  void

    @see PutCharFile, PutHex, PutStr
    @callgraph
**/
//-----------------------------------------------------------------------------
void PutNewLineFile(void* stream)
{
    PutStrFile(stream, "\r\n");
}

//-----------------------------------------------------------------------------
/**
    Print data as hexa digit formatted to stream.\n

    @param[out] stream    pointer to stream output
    @param[in]  value     data value
    @param[in]  width     number of characters to be printed

    @return number of printed out characters
**/
//-----------------------------------------------------------------------------
uint32_t PutHexFile(void* stream, uint32_t value, uint32_t width)
{
    char hexChar;
    uint32_t bitIndex;

    if (width == 0) width=8;

    bitIndex = 4*width; // convert to bit index from hexa width

    do
    {
        hexChar = NumToAsc((uint8_t)(value >> (bitIndex - 4)));
        PutCharFile(stream, hexChar);
        bitIndex -= 4;
    } while (bitIndex != 0);

    return width;
}

//-----------------------------------------------------------------------------
/**
    Print data as decimal digit formatted to stream.

    @param[out] stream    pointer to stream output
    @param[in]  value     data value
    @param[in]  width     number of characters to be printed
    @param[in]  signChar  sign character

    @return number of printed out characters
**/
//-----------------------------------------------------------------------------
uint32_t PutDecFile(void* stream, uint32_t value, uint32_t width, char signChar)
{
    uint32_t digitValue;
    char     quotient;
    uint32_t actualWidth;

    digitValue = 1000000000;
    actualWidth = 10;

    // compute actual number of digit
    while (value < digitValue && digitValue > 1)
    {
        digitValue /= 10;
        actualWidth--;
    }

    // print space
    if (width > actualWidth)
    {
        PutStrnFile(stream, "", width-actualWidth);
    }

    // print sign character if necessary
    if (signChar)
    {
        PutCharFile(stream, signChar);
    }

    while (digitValue > 0)
    {
        quotient = (char)(value / digitValue);
        value = value % digitValue;

        digitValue /= 10;

        PutCharFile(stream, '0' + quotient);
    }

    return width;
}

//-----------------------------------------------------------------------------
/**
    Print data as signed decimal digit formatted to stream.

    @param[out] stream    pointer to stream output
    @param[in]  value     data value
    @param[in]  width     number of characters to be printed

    @return number of printed out characters
**/
//-----------------------------------------------------------------------------
uint32_t PutSdecFile(void* stream, int32_t value, uint32_t width)
{
    uint32_t absoluteValue;
    char signChar;

    if (value < 0)
    {
        signChar = '-';
        absoluteValue = (uint32_t)(-value);
    }
    else
    {
        signChar = 0;
        absoluteValue = (uint32_t)(+value);
    }

    return PutDecFile(stream, absoluteValue, width, signChar);
}

//-----------------------------------------------------------------------------
/**
    Print variable data type to stream.

    @param[out] stream     pointer to stream output
    @param[in]  formatChar printed format character
    @param[in]  value      data value (real type depends on format character)
    @param[in]  width      width to print out

    @return number of characters to be printed
**/
//-----------------------------------------------------------------------------
uint32_t PutVarFile(void* stream, const char formatChar, uint32_t value, uint32_t width)
{
    switch(ToUpper(formatChar))
    {
        case 'S':
            return PutStrnFile(stream, (Cstr_t)value, width);
            break;
        case 'D':
            return PutSdecFile(stream, (int)value, width);
            break;
        case 'U':
            return PutDecFile(stream, value, width, 0);
            break;
        case 'X':
            return PutHexFile(stream, value, width);
            break;
        case 'C':
            break;
        default:
            value = (unsigned char)formatChar;
            break;
    }

    PutCharFile(stream, (char)value);

    return 1;
}

//-----------------------------------------------------------------------------
/**
    Print formatted output to stream.\n
    very limited version of real printf in C-library.\n
    support \%s, \%d, \%u and \%X format only.\n
    may not properly dispay with width identifier such as \%3, \%09 and so on.

    @param[out] stream     pointer to stream output
    @param[in]  fmtStr     format control string
    @param[in]  ...        variable arguments, depends on format

    @return number of characters to be printed
**/
//-----------------------------------------------------------------------------
uint32_t PutFormatVarFile(void* stream, Cstr_t fmtStr, va_list varArg)
{
    char formatChar;
    uint32_t width;
    uint32_t value;
    uint32_t totalCharOut = 0;

    if (stream == NULL) return totalCharOut;

    while ((formatChar = *fmtStr) != ASC_NULL)
    {
        fmtStr++;

        switch (formatChar)
        {
            case '%':
                formatChar = *fmtStr;
                fmtStr++;
                width = 0;
                while (IS_DIGIT(formatChar))
                {
                    width = width*10 + AscToNum(formatChar);
                    formatChar = *fmtStr;
                    fmtStr++;
                }

                value = va_arg(varArg, uint32_t);
                totalCharOut += PutVarFile(stream, formatChar, value, width);
                break;

            case ASC_LINEFEED:
                PutNewLineFile(stream);
                totalCharOut++;
                break;

            default:
                PutCharFile(stream, formatChar);
                totalCharOut++;
                break;
        }
    }

    return totalCharOut;
}

//-----------------------------------------------------------------------------
/**
    Print formatted output to stream.\n
    very limited implementation of printf in C-library.\n
    support \%s, \%d, \%u and \%X format only.\n
    may not properly dispay with width identifier such as \%3, \%09 and so on.

    @param[out] stream     pointer to stream output
    @param[in]  fmtStr     format control string
    @param[in]  ...        variable arguments, depends on format

    @return number of characters to be printed
**/
//-----------------------------------------------------------------------------
uint32_t PutFormatFile(void* stream, Cstr_t fmtStr, ...)
{
    va_list varArg = { 0 };

    va_start(varArg, fmtStr);

    return PutFormatVarFile(stream, fmtStr, varArg);
}

//-----------------------------------------------------------------------------
/**
    Put series of data to seial stream.\n

    @param[in]  ch              address character
    @param[in]  address         data address
    @param[in]  count           number of data to print
    @param[in]  dataSize        byte size of data
    @param[in]  ReadData        Call back function pointer to read data
    @param[in]  offset          address offset
    @param[in]  bytesPerLine    bytes per line

    @return     void
**/
//-----------------------------------------------------------------------------
void PutDataFile(const char ch, uint32_t address, uint32_t count, uint32_t dataSize, uint32_t (*ReadData)(uint32_t), uint32_t offset, uint32_t bytesPerLine)
{
    uint32_t i;
    uint32_t itemPerLine;
    uint32_t value;

    itemPerLine = bytesPerLine / dataSize;  // bytes per line

    BEGIN_MULTI_CS((uint32_t)cSpinLockPrintf);

    while (count > 0)
    {
        if (uartEN == ENABLE)
        {
            char preLog = '[';
            Uart_SendString(&preLog, 1);
            preLog = 'C';
            Uart_SendString(&preLog, 1);
            preLog = (char)(HalCpu_GetClusterId() + '0');
            Uart_SendString(&preLog, 1);
            preLog = 'C';
            Uart_SendString(&preLog, 1);
            preLog = (char)(HalCpu_GetCoreId() + '0');
            Uart_SendString(&preLog, 1);
            preLog = ']';
            Uart_SendString(&preLog, 1);
        }

        for (i = 0; count > 0 && i < itemPerLine; count--, i++)
        {
            if (i == 0)
            {
                DEBUG_PRINTF_NOLOCK ("%c:%x", ch , address);
            }

            value = ReadData(address + offset);

            if (dataSize == 1)
            {
                DEBUG_PRINTF_NOLOCK(" %02x", value);
            }
            else if (dataSize == 2)
            {
                DEBUG_PRINTF_NOLOCK(" %04x", value);
            }
            else
            {
                DEBUG_PRINTF_NOLOCK(" %08x", value);
            }

            if ((i == itemPerLine - 1) || (count == 1))
            {
                DEBUG_PRINTF_NOLOCK("\n");
            }

            address += dataSize;
        }
    }

    END_MULTI_CS((uint32_t)cSpinLockPrintf);
}

//-----------------------------------------------------------------------------
/**
    Print formatted output to buffer.\n
    very limited implementation of printf in C-library.\n
    support \%s, \%d, \%u and \%X format only.\n
    may not properly dispay with width identifier such as \%3, \%09 and so on.

    @param[in] pBuffer    pointer to buffer memory
    @param[in] size       buffer byte size
    @param[in] fmtStr     format control string
    @param[in] ...        variable arguments, depends on format

    @return number of characters to be printed
**/
//-----------------------------------------------------------------------------
uint32_t MemPrintf(void* pBuffer, uint32_t size, Cstr_t fmtStr, ...)
{
    StrOutMem_t memStr;
    va_list varArg = { 0 };

    va_start(varArg, fmtStr);

    memStr.fptr = PutCharMem;
    memStr.pBuffer = pBuffer;
    memStr.size = size;
    memStr.length = 0;

    PutFormatVarFile(&memStr, fmtStr, varArg);

    return memStr.length;
}

/**
 *  Convert u32 to ASCII
 *
 *  @param[in] priValue    The primary number to be converted
 *  @param[in] string      The target character
 *
 *  @returns  Error Code
**/
Error_t Itoa(uint32_t priValue, signed char* string)
{
    if ((string) == NULL)
    {
        return cEcInvalidParameter;
    }

    uint32_t power = 0;
    uint32_t temp = 0;

    temp = priValue;

    for (power = 1; temp >= 10; temp /= 10)
    {
        power *= 10;
    }

    for (; power > 0; power /= 10)
    {
        *string++ ='0' + (uint8_t)(priValue / power);
        priValue %= power;
    }

    *string = '\0';

    return cEcNoError;
}

signed char *CharCohesion(signed char *dest, const signed char *src)
{
    signed char *p = dest;
    ASSERT((dest != NULL) && (src != NULL));

    while (*dest != '\0')
    {
        dest++;
    }

    while ((*dest++ = *src++) != '\0');

    return p;
}
