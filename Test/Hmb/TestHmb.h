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
/*******************************************************************************//**
*
* @file HalNvmeHmb.h
*
* <Header file for HMB (Host Memory Buffer)>
*
***********************************************************************************/

#pragma once

/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "HalNvmeHmb.h"
#include "HalNvmeHmbDma.h"
/***********************************************************************************
* *                                                                                *
* Constant Definitions *                                                           *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Macros Definitions *                                                             *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Public Data Type Definitions *                                                  *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *
* Public Function Declarations *
* *
***********************************************************************************/
void TestNvmeHmb_OneTimeinit(void);
void HandleSyncMsgHmbService(Msg_t* pMsg);
void TestCpuMultiReadWrite(HmbAccessDirection_t dir, uint32_t hmbAddr, uint32_t byteCount);
void TestHmbMultiDmaTransfer(HmbAccessDirection_t dir, uint32_t hmbAddr, uint32_t byteCount, uint32_t cmdCount);

