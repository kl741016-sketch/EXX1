// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to writtenF
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file FclLibFlc.h
*
* <MdlFLC(Middle Flash Linked List Contoller)>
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
#define BDS_TOTAL_SLOT_NUM                    (0x0D * BDS_MEM_GROUP_NUM) ///< Slot number of Backend Data Storage per CAM group * Num CAM group
#define BDS_SLOT_SIZE                         0x1518                     ///< Dedicate Backend Data Storage buffer unit size.
#define BDS_SHARED_PROGRAM_SLOT_NUM           0x14                       ///< support shared program slot number
#define BDS_SHARED_READ_SLOT_NUM              0x14                       ///< support shared read slot number

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief One-time initialization of Backend Data Storage(BDS).\n

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
void FclLib_BdsInit(void);
