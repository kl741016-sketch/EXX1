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
* @file Debug.c
*
* The Debug module source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#if _CLUSTER_ == 2
    MODULE_SECTION_IDS
#endif
#include "TargetRef.h"
#include "Cpu.h"
#include "HalUart.h"
#include "MemIo.h"
#include "CharIo.h"
#include "Uart.h"
#include "Debug.h"
#include "AutoInit.h"
#include "HalApb.h"
#include "FirmwareInformation.h"
#include "Timer.h"
#include "MemoryMapR8.h"
#include "DebugDump.h"
#include "SharedVarsSoc.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static const uint32_t cOutputbufferSize = 256;

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define CLUSTER0_UART_OUT_PORT      0       ///< UART output port number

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
static void AddToCharBuffer(const StrOutUart_t* pUartStr, const char value);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// Character streaming
#if (STDIO_SEMI_HOSTING==ENABLE)
static StrOutArm_t  armOut;
#endif
static StrOutUart_t uartOut;        ///< Uart output stream
void* stdOut;                       ///< Standard normal message output stream pointer

static StrOutUart_t charBufferOut;
static void* bufferOut;

/// Character buffer define
static char outputbuffer[cOutputbufferSize];
static uint32_t outputbufferIndex;

static char* pSysLog = NULL;
static uint32_t sysLogLineIndex = 0;
static uint32_t sysLogLineNum = 0;
uint32_t gStackPointer  = DWORD_MASK;
uint32_t gReturnAddress = DWORD_MASK;
uint32_t gLine          = DWORD_MASK;
uint8_t  gFileName[32]  = {0};
/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/
bool gbDisableCpuTag = false;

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
    @brief One-time initialization of Debug module.\n
              - set standard, debug and Error output stream to UART.
              - set all debug option variables.

    @param[in]  pLogAddress         memory to store log, each line store up to SYSLOG_LEN_PER_LINE chars (8DWs),
                                    if NULL, then output to UART, otherwise store into memory
    @param[in]  lineNum             number of lines of the pLogAddress

    @return     void
**/
//-----------------------------------------------------------------------------
IDS_CODE void Debug_OneTimeInit(uint32_t* pLogAddress, uint32_t lineNum)
{
#if (STDIO_SEMI_HOSTING == ENABLE)
    armOut.fptr = PutCharArm;
    stdOut = &armOut;
#else
    uartOut.fptr = PutCharUart;
    uartOut.portNum = CLUSTER0_UART_OUT_PORT;
    stdOut = &uartOut;
#endif

    charBufferOut.fptr = AddToCharBuffer;
    bufferOut = &charBufferOut;

    #if (UART_LOG_ENABLE == DISABLE)
    bufferOut = NULL;
    #endif

    if ((pLogAddress != NULL) && (lineNum > 0))
    {
        pSysLog = (char*)pLogAddress;
        sysLogLineNum = lineNum;
    }
}

DRAM_CODE void Debug_BuffClear(void)
{
    MEM_CLR(&uartOut, sizeof(StrOutUart_t));
    MEM_CLR(outputbuffer, cOutputbufferSize);
}
DRAM_CODE void Debug_BufferOutCtrl(uint8_t enable)
{
    if(enable == ENABLE)
    {
        charBufferOut.fptr = AddToCharBuffer;
        bufferOut = &charBufferOut;
    }
    else if(enable == DISABLE)
    {
        bufferOut = NULL;
        MEM_CLR(outputbuffer, cOutputbufferSize);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Print formatted output to standard output stream with resource sharing mechanism.

    @param[in] fmtStr   format control string
    @param[in] ...      variable arguments, depends on format

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_Printf(Cstr_t fmtStr, ...)
{
    if (bufferOut == NULL) return;

    char* pStr = outputbuffer;
    va_list varArg = { 0 };
    va_start(varArg, fmtStr);

    if (pSysLog != NULL)
    {
        outputbufferIndex = 0;
        PutFormatVarFile(bufferOut, fmtStr, varArg);

        if (outputbufferIndex > SYSLOG_LEN_PER_LINE)
        {
            outputbufferIndex = SYSLOG_LEN_PER_LINE;
        }

        MEM_COPY((pSysLog + (SYSLOG_LEN_PER_LINE * sysLogLineIndex)), outputbuffer, outputbufferIndex);
        sysLogLineIndex++;
        sysLogLineIndex = (sysLogLineIndex) % sysLogLineNum;

        return;
    }

    /// Lock the UART
    BEGIN_MULTI_CS((uint32_t)cSpinLockPrintf);

    outputbufferIndex = 0;
    PutFormatVarFile(bufferOut, fmtStr, varArg);

    /// Print out the new-line charactor at begin of the string.
    while (*pStr == 0x0D && *(pStr + 1) == 0x0A)
    {
        if(gbDisableCpuTag == false)
        {
            HalUart_PrintTag();
        }
        Uart_SendString(pStr, 2);

        pStr += 2;
        outputbufferIndex -= 2;
    }

    /// Print out the remaining characters
    if (outputbufferIndex > 0)
    {
        if(gbDisableCpuTag == false)
        {
            HalUart_PrintTag();
        }
        Uart_SendString(pStr, outputbufferIndex);
    }

    /// Unlock the UART
    END_MULTI_CS((uint32_t)cSpinLockPrintf);
}

//-----------------------------------------------------------------------------
/**
    @brief  Print formatted output to standard output stream with resource sharing mechanism.

    @param[in] fmtStr   format control string
    @param[in] ...      variable arguments, depends on format

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_Printf_WO_Tag(Cstr_t fmtStr, ...) // Remove it later
{
    if (bufferOut == NULL) return;

    char* pStr = outputbuffer;
    va_list varArg = { 0 };
    va_start(varArg, fmtStr);

    if (pSysLog != NULL)
    {
        outputbufferIndex = 0;
        PutFormatVarFile(bufferOut, fmtStr, varArg);

        if (outputbufferIndex > SYSLOG_LEN_PER_LINE)
        {
            outputbufferIndex = SYSLOG_LEN_PER_LINE;
        }

        MEM_COPY((pSysLog + (SYSLOG_LEN_PER_LINE * sysLogLineIndex)), outputbuffer, outputbufferIndex);
        sysLogLineIndex++;
        sysLogLineIndex = (sysLogLineIndex) % sysLogLineNum;

        return;
    }

    /// Lock the UART
    BEGIN_MULTI_CS((uint32_t)cSpinLockPrintf);

    outputbufferIndex = 0;
    PutFormatVarFile(bufferOut, fmtStr, varArg);

    /// Print out the new-line charactor at begin of the string.
    while (*pStr == 0x0D && *(pStr + 1) == 0x0A)
    {
        //HalUart_PrintTag();
        Uart_SendString(pStr, 2);

        pStr += 2;
        outputbufferIndex -= 2;
    }

    /// Print out the remaining characters
    if (outputbufferIndex > 0)
    {
        //HalUart_PrintTag();
        Uart_SendString(pStr, outputbufferIndex);
    }

    /// Unlock the UART
    END_MULTI_CS((uint32_t)cSpinLockPrintf);
}

//-----------------------------------------------------------------------------
/**
    @brief  Print formatted output to standard output stream with resource sharing mechanism.

    @param[in] fmtStr   format control string
    @param[in] ...      variable arguments, depends on format

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_PrintfNolock(Cstr_t fmtStr, ...)
{
    if (bufferOut == NULL) return;

    va_list varArg = { 0 };
    va_start(varArg, fmtStr);

    outputbufferIndex = 0;
    PutFormatVarFile(bufferOut, fmtStr, varArg);
    Uart_SendString(outputbuffer, outputbufferIndex);
}
//-----------------------------------------------------------------------------
/**
    @brief Dump memory data as 8bit hexa format.

    @param[in]  address         data address
    @param[in]  dumpByteSize    byte size to dump

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_DumpMemU8(uint32_t address, uint32_t dumpByteSize)
{
    PutData('M', address, dumpByteSize / sizeof(uint8_t), sizeof(uint8_t), MemReadU8);
}

//-----------------------------------------------------------------------------
/**
    @brief  Dump memory data as 16bit hexa format.

    @param[in]  address         data address
    @param[in]  dumpByteSize    byte size to dump

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_DumpMemU16(uint32_t address, uint32_t dumpByteSize)
{
    PutData('M', address, dumpByteSize / sizeof(uint16_t), sizeof(uint16_t), MemReadU16);
}

//-----------------------------------------------------------------------------
/**
    @brief  Dump memory data as 32bit hexa format.

    @param[in]  address         data address
    @param[in]  dumpByteSize    byte size to dump

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_DumpMemU32(uint32_t address, uint32_t dumpByteSize)
{
    PutData('M', address, dumpByteSize / sizeof(uint32_t), sizeof(uint32_t), MemReadU32);
}

//-----------------------------------------------------------------------------
/**
    @brief  Dump memory data cross one AU as 32bit hexa format.

    @param[in]  addr             The begining addr of the au.
    @param[in]  auSize           Au Size
    @param[in]  dumpByteSize     Byte size to dump the Beginning and Ending Bytes of one AU

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_DumpMemU32CrossAu(uint32_t addr, uint32_t auSize,uint32_t dumpByteSize)
{
    bool dumpComplFlag = TRUE;
    uint32_t i;
    uint32_t *beginningaddr = (uint32_t *)addr;
    uint32_t *endingaddr = (uint32_t *)(addr + auSize - dumpByteSize);
    uint32_t dwLength = dumpByteSize / 4;
    BEGIN_MULTI_CS((uint32_t)cSpinLockPrintf);
    while (dumpComplFlag)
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
            DEBUG_PRINTF_NOLOCK("M: %X", beginningaddr);
        }

        for (i = 0; i < dwLength;  i++)
        {
            DEBUG_PRINTF_NOLOCK(" %X", *beginningaddr);
            beginningaddr++;
        }
        DEBUG_PRINTF_NOLOCK(" .......");

        for (i = 0; i < dwLength;  i++)
        {
            DEBUG_PRINTF_NOLOCK(" %X", *endingaddr);
            endingaddr++;
        }
        DEBUG_PRINTF_NOLOCK("\n");
        dumpComplFlag = FALSE;
    }
    END_MULTI_CS((uint32_t)cSpinLockPrintf);
}

//-----------------------------------------------------------------------------
/**
    @brief  Dump memory data as 32bit hexa format with bytes per line.

    @param[in]  address         data address
    @param[in]  dumpByteSize    byte size to dump
    @param[in]  bytesPerLine    byte size to dump per line

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_DumpMemU32PerLine(uint32_t address, uint32_t dumpByteSize, uint32_t bytesPerLine)
{
    PutDataEx('M', address, dumpByteSize / sizeof(uint32_t), sizeof(uint32_t), MemReadU32, 0, bytesPerLine);
}


void Debug_DumpInformationOnCriticalError(void)
{
    /// Dump current CLUSTER information
    // Debug_DumpCore();
}

void Debug_DumpCore(void)
{
    // uint32_t currentStackPointer = __current_sp();
    // uint32_t returnAddress;

    // __asm volatile(
    //     "MOV %[result], lr          \n"
    //     :[result] "=&r" (returnAddress)
    // );
    // Debug_Log(cLogCommon, cLogInfo, ("[CURRENT CLUSTER=%X, Core=%X, MODE=%2X, SP=%X, LR=%X]\n",     \
    //                                 HalCpu_GetClusterId(), HalCpu_GetCoreId(), HalCpu_GetMode(),    \
    //                                 currentStackPointer, returnAddress));

    // Kernel_DumpInfo();
}

void Debug_AssertFail(Cstr_t assertTest, Cstr_t fileName, uint32_t line, uint32_t callerAddress, bool panic)
{
    uint32_t returnAddress, stackPtr;
    gStackPointer = __current_sp();

    __asm volatile(
        "MOV %[result],       lr    \n"
        "MOV %[stackPointer], sp    \n"
        :[result]       "=&r" (returnAddress),
         [stackPointer] "=&r" (stackPtr)
    );
    Debug_Log(cLogCommon, cLogError, ("<ERROR:0x%X> ASSERTION at %s\n", cEcAssertFail, assertTest));
    Debug_Log(cLogCommon, cLogError, ("PC=0x%X, LR=0x%X, FILE=%s, LINE=%d\n\n", returnAddress, callerAddress, fileName, line));

    // Debug_DumpInformationOnCriticalError();
    #if (DEBUGDUMP_ENABLE == TRUE)
        uint8_t symbol;
        symbol = (panic != true) ? MAIN_STOP_EXCEPTION : MAIN_STOP_PANIC;
        DebugDump_Trigger(symbol, returnAddress, stackPtr, fileName, line);
    #endif
    MEM_COPY((void*)gFileName, (void*)fileName, 32);
    gReturnAddress = returnAddress;
    gLine          = line;

    #if (_CPU_FUNC_ != CPU_FUNC_ADMIN_MAIN)
    smAdminRecoveryFlag = 0;
    while (true)
    {
        if (smAdminRecoveryFlag)
        {
            break;
        }
        HalCpu_DelayMsec(1);
    }
    #endif
}
DRAM_CODE void Debug_DumpAssertInfo(void)
{
    uint32_t* stack;

    D_PRINTF("Addr|0X%X SP|0X%X FileName|%s Line|%d\n", gReturnAddress, gStackPointer, (Cstr_t)(&gFileName), gLine);

    if (gStackPointer != DWORD_MASK)
    {
        D_PRINTF("Decrement\n");
        for (uint16_t idx = 0; idx < 200; idx += 4)
        {
            stack = (uint32_t*)(gStackPointer - idx);
            D_PRINTF("%X:%X\n", (uint32_t)stack, *stack);
        }
        D_PRINTF("Increment\n");
        for (uint16_t idx = 0; idx < 200; idx += 4)
        {
            stack = (uint32_t*)(gStackPointer + idx);
            D_PRINTF("%X:%X\n", (uint32_t)stack, *stack);
        }
    }
}
void Debug_CheckStackGuardAssertFail(Cstr_t assertTest, Cstr_t fileName, uint32_t line, Cstr_t stackName, uint32_t callerAddress)
{
    Debug_Log(cLogCommon, cLogError, ("stack %s overflow!!!\n", stackName));
    Debug_AssertFail(assertTest, fileName, line, callerAddress, false);
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  Add a char to streaming buffer.

    @param[in] pUartStr     Uart stream
    @param[in] ...          variable arguments, depends on format

    @return     void
**/
//-----------------------------------------------------------------------------
static void AddToCharBuffer(const StrOutUart_t* pUartStr, const char value)
{
    if (outputbufferIndex < cOutputbufferSize)
    {
        outputbuffer[outputbufferIndex] = (char)value;
        outputbufferIndex++;
    }
}

#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
void Debug_DumpFirmwareVersion(void)
{
    D_PRINTF("\n[VERS]");
    D_PRINTF(" SoC|%s(%4u)|R%2X %s\n", SOC_NICK_NAME, SOC_NAME, HalApb_GetRevision(), _BLD_STR_);
    D_PRINTF("[VERS]");
    D_PRINTF(" FW|%s Time|%s Date|%s\n", _SRC_REV_, __TIME__, __DATE__);
}
#endif
//DEFINE_INIT_ENTRY(Debug_OneTimeInit, ORDER_DEBUG);
