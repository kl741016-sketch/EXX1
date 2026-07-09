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
* @file MediaSsdMgr.h
*
* <Header files of MediaSSdMgr Msg >
*
***********************************************************************************/
#pragma once
#include "HalFlc.h"
#include "FclLibFlc.h"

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
#define SSD_DUMP_ALL (0xA)

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define GET_MSSD_PTR_FROM_INDEX(I)  (&smMediaSSD[I])
#define GET_MSSD_INDEX_FROM_PTR(P)  (P - smMediaSSD)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
// SSD
extern  FlcSsdEntry_t*  smMediaSSD;
/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
void        MediaSsdMgr_OneTimeInit(void);
void        MediaSsdMgr_InitSsd(FlcSsdEntry_t* pSsd, uint16_t numberOfSsd);
void        MediaSsdMgr_SetSsd(FlcSsdEntry_t* pSsd, uint64_t startAddr, uint64_t endAddr);
