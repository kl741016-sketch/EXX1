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
* @file Monitor.c
*
* The Loader monitor code.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "CharIo.h"
#include "MemIo.h"
#include "Uart.h"
#include "Debug.h"
#include "LoaderMonitor.h"
#include "NvmeMi.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#define MON_CMD_BUFFER_SIZE     80     ///< maximum number of command line buffer size

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/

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
static uint32_t GetCmdStr(char cmdStr[], uint32_t bufSize);
static Error_t DecodeArg(Cstr_t pArgStr, uint32_t maxArgc, uint32_t* pArgc, uint32_t* pArgv);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static char cmdBuffer[MON_CMD_BUFFER_SIZE];     ///< Command string buffer

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/
extern const tMON_CMD_TBL monCoreCmdList[];
extern const uint32_t cNumberOfCommands;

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
    @brief Start monitor program.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Mon_LoaderMonitor(void)
{
    uint32_t currentProgramCount = __current_pc();
    Debug_Log(cLogMonitor, cLogAllLevels, ("\nNow PC |%X Welcome to Loader:\n", currentProgramCount));

    while (TRUE)
    {
        /// 1. Show the Loader menu.
        Mon_ShowMenu();
        Debug_Log(cLogMonitor, cLogInfo, ("Input: "));

        /// 2. Blocked until get the command.
        GetCmdStr(cmdBuffer, sizeof(cmdBuffer)-1);

        /// 3. Executes the command.
        Mon_ExecuteCmd(cmdBuffer);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Shows the menu.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Mon_ShowMenu(void)
{
    uint32_t Index = 0;

    Debug_Log(cLogMonitor, cLogInfo,("\n"));
    while (monCoreCmdList[Index].pFunc != NULL)
    {
        Debug_Log(cLogMonitor, cLogInfo,("%2X - %s\n",  monCoreCmdList[Index].cmd, monCoreCmdList[Index].helpStr));
        Index++;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Execute monitor command.

    @param[in]  pCmdStr     command line string

    @return     void
**/
//-----------------------------------------------------------------------------
void Mon_ExecuteCmd(Cstr_t pCmdStr)
{
    uint32_t CmdIndex = 0xFF;
    uint32_t i;
    uint32_t argc = 0;
    uint32_t argv[16];
    Error_t error = cEcNoError;
    Cstr_t pCmdStrBak = pCmdStr;

    /// 1. Removes space from command string.
    pCmdStr = SkipChars(pCmdStr, ' ');
    if (*pCmdStr == ASC_NULL)
    {
        Debug_Log(cLogMonitor, cLogInfo,("Error: invalid command\n"));
        return;
    }

    /// 2. Gets the command index.
    pCmdStr = StrToNum(pCmdStr, &CmdIndex);
    if(pCmdStr == pCmdStrBak)
    {
        // No number char found
        Debug_Log(cLogMonitor, cLogInfo,("Error: invalid command\n"));
        return;
    }
    for (i = 0; i < cNumberOfCommands; i++)
    {
        if (CmdIndex == monCoreCmdList[i].cmd)
        {
            CmdIndex = i;
            break;
        }
    }
    if (i >= cNumberOfCommands)
    {
        Debug_Log(cLogMonitor, cLogInfo,("Error: invalid command %2X\n", CmdIndex));
        return;
    }

    /// 3. Parses the command optional.
    if (*pCmdStr != ASC_NULL)
    {
        MEM_CLR(argv, sizeof(argv));
        DecodeArg(pCmdStr, sizeof(argv)/sizeof(uint32_t), &argc, argv);
    }

    if (argc < monCoreCmdList[CmdIndex].argc)
    {
        Debug_Log(cLogMonitor, cLogInfo,("Incorrect number of parameters\n"));
        if (monCoreCmdList[CmdIndex].pFuncHelp != NULL)
        {
           monCoreCmdList[CmdIndex].pFuncHelp();
        }
        error = cEcMissingParam;
    }

    /// 4. Execute the command.
    if (error == cEcNoError)
    {
        error = monCoreCmdList[CmdIndex].pFunc(argc, argv);
    }

    Debug_Log(cLogMonitor, cLogInfo,("rv:%X\n", error));

    return;
}

//-----------------------------------------------------------------------------
/**
    @brief Get a command line string from user key input using polling method.

    @param[out] cmdStr      command string buffer
    @param[in]  bufSize     command string buffer

    @return     uint32_t    length of command line string
**/
//-----------------------------------------------------------------------------
static uint32_t GetCmdStr(char cmdStr[], uint32_t bufSize)
{
    char ch;
    uint32_t strIndex = 0;

    #if 0
    while ((ch = Uart_GetChar()) != ASC_RETURN)
    {
        switch (ch)
        {
            case ASC_BACKSPACE:
                if (strIndex > 0) strIndex--;
                break;

            default:
                if (strIndex < bufSize) cmdStr[strIndex++] = ch;
                break;
        }

        PutChar(ch);
    }

    #else
    while (TRUE)
    {
        while (!Uart_InKey(&ch))
        {
            SmbusI2c_IrqHandler();
            NvmeMi_RecvMsgHandler(cSmbus, &gMiMgr[cSmbus]);
        }

        if (ch == ASC_RETURN)
        {
            break;
        }

        switch (ch)
        {
            case ASC_BACKSPACE:
                if (strIndex > 0) strIndex--;
                break;

            default:
                if (strIndex < bufSize) cmdStr[strIndex++] = ch;
                break;
        }

        PutChar(ch);
    }
    #endif

    cmdStr[strIndex++] = ASC_NULL;

    PutNewLine();

    return strIndex;
}

//-----------------------------------------------------------------------------
/**
    @brief Decode arguments - convert string to numbers with space separator.

    @param[in]  pArgStr     pointer to argument string
    @param[in]  maxArgc     maximum number of arguments
    @param[out] pArgc       number of decoded arguments
    @param[out] pArgv       argument value

    @return     Error_t     cEcError can't convert to the number because of non-hexa character
**/
//-----------------------------------------------------------------------------
static Error_t DecodeArg(Cstr_t pArgStr, uint32_t maxArgc, uint32_t* pArgc, uint32_t* pArgv)
{
    *pArgc = 0;

    while (*pArgc < maxArgc)
    {
        pArgStr = SkipChars(pArgStr, ' ');

        if (*pArgStr == ASC_NULL) break;
        if (!IS_HEX_DIGIT(*pArgStr)) return cEcError;

        pArgStr = StrToNum(pArgStr, pArgv);

        pArgv++;
        (*pArgc)++;
    }

    return cEcNoError;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
