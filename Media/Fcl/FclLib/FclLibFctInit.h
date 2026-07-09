// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file FclLibFctInit.h
*
* <API of Middler Layer Initialization source file>
*
***********************************************************************************/

#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief - One time initialization of DSM module.\n
    Global settings for DSM, CLUSTER0 Core0 will do this job, other Backend cores(CLUSTER0 Core1/2/3)
    only initialize DSM Queues by itself

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void FclLib_DsmInit(void);

//-----------------------------------------------------------------------------
/**
    @brief - One time initialization, only core0 needs to compiler the function.\n
    1. copy the Micro Sequence from DTCM to Operation Memory. The data of Micro Sequence is put
    in the source file of the each NAND Pakage. For example, the data of Micro Sequence about TSB
    is in the TSB_3D_TLC.c

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void FclLib_NfidInit(void);

//-----------------------------------------------------------------------------
/**
    @brief - NandPkg One time initialization.\n
    CLUSTER1 CORE0 do the nand discover flow, anther cores do not do that flow, but
    the anther cores need to know the nand flash topo which scan by cpu1, core0,
    than, cpu0, core0 send the nand flash topo information to anther cores throngh
    the IPC

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void FclLib_NandPkgInit(void);

//-----------------------------------------------------------------------------
/**
    @brief - FLC One time initialization.\n
    CLUSTER1 CORE0 do the ssd memory allocation flow, anther cores do not do that flow, but
    the anther cores need to know the memory infor which allocat by core0,
    than,core0 send the ssd memory topo information to anther cores throngh
    the IPC

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void FclLib_FlcInit(void);

//-----------------------------------------------------------------------------
/**
    @brief - Ecu One time initialization.\n
    Ecu au format decide the data transfer size in write/read path, so when ECU
    set up process, FW shoude set up the ecu au format for back end and end to
    end.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void FclLib_EcuInit(void);

//-----------------------------------------------------------------------------
/**
    @brief - FCT One time initialization.\n

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void FclLib_FctInit(void);

//-----------------------------------------------------------------------------
/**
    @brief configure the FCT soft reset, after doing these, the FCT will be reset.

    @param[in] none

    @return    none
**/
//-----------------------------------------------------------------------------
void FclLib_FctSoftReset(void);

//-----------------------------------------------------------------------------
/**
    @brief - FCT Lib One time initialization.\n

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void FclLibFctInit(void);
