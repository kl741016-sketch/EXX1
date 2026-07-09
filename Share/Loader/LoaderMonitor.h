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
* @file Monitor.h
*
* The Header file for Serial montior.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"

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

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef Error_t (*tMON_CMD_FUNC)(uint32_t, const uint32_t*);
typedef void (*tMON_CMD_FUNCHLP)(void);

/// @brief monitor command decoding table
typedef struct
{
    uint8_t          cmd;       ///< command identify
    char*            helpStr;   ///< command help string
    tMON_CMD_FUNC    pFunc;     ///< function pointer to service command
    uint8_t          argc;      ///< argument count
    tMON_CMD_FUNCHLP pFuncHelp; ///< function pointer to service command
} tMON_CMD_TBL;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Start monitor program.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Mon_LoaderMonitor(void);

//-----------------------------------------------------------------------------
/**
    @brief Shows the menu.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Mon_ShowMenu(void);

//-----------------------------------------------------------------------------
/**
    @brief Execute monitor command.

    @param[in]  pCmdStr     command line string

    @return     void
**/
//-----------------------------------------------------------------------------
void Mon_ExecuteCmd(Cstr_t pCmdStr);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
