// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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

//=============================================================================
//
//! @file FclLibNfid.c
//! @brief Source file for NFID.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "FclLibNfid.h"
#include "NandPkg.h"
#include "Media.h"
#include "HalApb.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------
#define TESTMODE_S1_PARAM_BiCS5         (0x2D)
#define TESTMODE_S1_OFFSET_BiCS5        (0x3F)

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
#define MAX_SUPPORTED_CH_PER_CORE          4
#define GET_SOC_DRV(freq, ch)              SOC_##freq##M_SOC_DRV_CH##ch
#define GET_CMD_ODT(freq, ch)              SOC_##freq##M_ODT_CMD_CH##ch
#define GET_RE_ODT(freq, ch)               SOC_##freq##M_ODT_REB_CH##ch
#define GET_DATA_ODT(freq, ch)             SOC_##freq##M_ODT_DATA_CH##ch
#define GET_PHSEL0(freq, ch)               SOC_##freq##M_PHSEL0_CH##ch
#define GET_PHSEL1(freq, ch)               SOC_##freq##M_PHSEL1_CH##ch
#define GET_ZP(freq, ch)                   SOC_##freq##M_ZP_CH##ch
#define GET_ZN(freq, ch)                   SOC_##freq##M_ZN_CH##ch
#define GET_ZPNODT(freq, ch)               SOC_##freq##M_ZPNODT_CH##ch

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
Error_t ManualIoWriteCommand(const ManualIoAddress_t* pNandAddr, uint32_t cmd);
Error_t ManualIoWriteAddress(const ManualIoAddress_t* pNandAddr, uint8_t address);
Error_t ManualIoWriteData(const ManualIoAddress_t* pNandAddr, uint8_t data);
Error_t ManualIoReadData(const ManualIoAddress_t* pNandAddr, uint32_t* pData);
Error_t ManualIoNandReadStatus(const ManualIoAddress_t* pNandAddr, uint32_t* pStatus);
void ManualIoDisable(const ManualIoAddress_t* pNandAddr);
Error_t ManualIoReadDataPinLow(const ManualIoAddress_t* pNandAddr, uint32_t* pData);
Error_t ManualIoReadDataPinHigh(const ManualIoAddress_t* pNandAddr, uint32_t* pData);
Error_t ManualIoWriteDataPinLow(ManualIoAddress_t* pNandAddr, uint8_t data);
Error_t ManualIoWritreDataTriggerbyWE(const ManualIoAddress_t* pNandAddr, uint32_t cmd);

#if 0
Error_t Pkg_UROM_Read_ChipID(ManualIoAddress_t* pNandAddr,uint8_t*bufaddr);
uint8_t ReverseDq(uint8_t data);
#endif
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
FclLibNfidNandPhyInfo_t gNfidNandPhyInfo[MAX_HW_CHANNEL_NUM];

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
extern Fcl_t gFcl;

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function definitions
//-----------------------------------------------------------------------------
/**
    FclLib - Some NAND PHY information should be initlize before any other operation
    such as command signal odt, RE signal odt, data signal odt, rising edge of DQS for
    read sampling etcs.

    @param[in] ifSpeed            Nand interface speed

    @return None
**/
//-----------------------------------------------------------------------------
NandPhyClockFreq_t InitNandPhyInfo(uint32_t ifSpeed)
{
    Error_t error = cEcNoError;
    NandPhyClockFreq_t freqMhz;

    if (ifSpeed < cNandPkgIfSpeed4)
    {
        error = cEcError;
        ASSERT(FALSE);
    }

    switch (ifSpeed)
    {
        case cNandPkgIfSpeed4:
        {
            gNfidNandPhyInfo[0] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 0),  GET_CMD_ODT(100, 0),   GET_RE_ODT(100, 0),  GET_DATA_ODT(100, 0),  GET_PHSEL0(100, 0),  GET_PHSEL1(100, 0),  GET_ZP(100, 0),  GET_ZN(100, 0),  GET_ZPNODT(100, 0)};
            gNfidNandPhyInfo[1] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 1),  GET_CMD_ODT(100, 1),   GET_RE_ODT(100, 1),  GET_DATA_ODT(100, 1),  GET_PHSEL0(100, 1),  GET_PHSEL1(100, 1),  GET_ZP(100, 1),  GET_ZN(100, 1),  GET_ZPNODT(100, 1)};
            gNfidNandPhyInfo[2] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 2),  GET_CMD_ODT(100, 2),   GET_RE_ODT(100, 2),  GET_DATA_ODT(100, 2),  GET_PHSEL0(100, 2),  GET_PHSEL1(100, 2),  GET_ZP(100, 2),  GET_ZN(100, 2),  GET_ZPNODT(100, 2)};
            gNfidNandPhyInfo[3] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 3),  GET_CMD_ODT(100, 3),   GET_RE_ODT(100, 3),  GET_DATA_ODT(100, 3),  GET_PHSEL0(100, 3),  GET_PHSEL1(100, 3),  GET_ZP(100, 3),  GET_ZN(100, 3),  GET_ZPNODT(100, 3)};
            gNfidNandPhyInfo[4] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 4),  GET_CMD_ODT(100, 4),   GET_RE_ODT(100, 4),  GET_DATA_ODT(100, 4),  GET_PHSEL0(100, 4),  GET_PHSEL1(100, 4),  GET_ZP(100, 4),  GET_ZN(100, 4),  GET_ZPNODT(100, 4)};
            gNfidNandPhyInfo[5] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 5),  GET_CMD_ODT(100, 5),   GET_RE_ODT(100, 5),  GET_DATA_ODT(100, 5),  GET_PHSEL0(100, 5),  GET_PHSEL1(100, 5),  GET_ZP(100, 5),  GET_ZN(100, 5),  GET_ZPNODT(100, 5)};
            gNfidNandPhyInfo[6] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 6),  GET_CMD_ODT(100, 6),   GET_RE_ODT(100, 6),  GET_DATA_ODT(100, 6),  GET_PHSEL0(100, 6),  GET_PHSEL1(100, 6),  GET_ZP(100, 6),  GET_ZN(100, 6),  GET_ZPNODT(100, 6)};
            gNfidNandPhyInfo[7] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 7),  GET_CMD_ODT(100, 7),   GET_RE_ODT(100, 7),  GET_DATA_ODT(100, 7),  GET_PHSEL0(100, 7),  GET_PHSEL1(100, 7),  GET_ZP(100, 7),  GET_ZN(100, 7),  GET_ZPNODT(100, 7)};
            gNfidNandPhyInfo[8] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 8),  GET_CMD_ODT(100, 8),   GET_RE_ODT(100, 8),  GET_DATA_ODT(100, 8),  GET_PHSEL0(100, 8),  GET_PHSEL1(100, 8),  GET_ZP(100, 8),  GET_ZN(100, 8),  GET_ZPNODT(100, 8)};
            gNfidNandPhyInfo[9] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 9),  GET_CMD_ODT(100, 9),   GET_RE_ODT(100, 9),  GET_DATA_ODT(100, 9),  GET_PHSEL0(100, 9),  GET_PHSEL1(100, 9),  GET_ZP(100, 9),  GET_ZN(100, 9),  GET_ZPNODT(100, 9)};
            gNfidNandPhyInfo[10] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 10), GET_CMD_ODT(100, 10),  GET_RE_ODT(100, 10), GET_DATA_ODT(100, 10), GET_PHSEL0(100, 10), GET_PHSEL1(100, 10), GET_ZP(100, 10), GET_ZN(100, 10), GET_ZPNODT(100, 10)};
            gNfidNandPhyInfo[11] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 11), GET_CMD_ODT(100, 11),  GET_RE_ODT(100, 11), GET_DATA_ODT(100, 11), GET_PHSEL0(100, 11), GET_PHSEL1(100, 11), GET_ZP(100, 11), GET_ZN(100, 11), GET_ZPNODT(100, 11)};
            gNfidNandPhyInfo[12] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 12), GET_CMD_ODT(100, 12),  GET_RE_ODT(100, 12), GET_DATA_ODT(100, 12), GET_PHSEL0(100, 12), GET_PHSEL1(100, 12), GET_ZP(100, 12), GET_ZN(100, 12), GET_ZPNODT(100, 12)};
            gNfidNandPhyInfo[13] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 13), GET_CMD_ODT(100, 13),  GET_RE_ODT(100, 13), GET_DATA_ODT(100, 13), GET_PHSEL0(100, 13), GET_PHSEL1(100, 13), GET_ZP(100, 13), GET_ZN(100, 13), GET_ZPNODT(100, 13)};
            gNfidNandPhyInfo[14] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 14), GET_CMD_ODT(100, 14),  GET_RE_ODT(100, 14), GET_DATA_ODT(100, 14), GET_PHSEL0(100, 14), GET_PHSEL1(100, 14), GET_ZP(100, 14), GET_ZN(100, 14), GET_ZPNODT(100, 14)};
            gNfidNandPhyInfo[15] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(100, 15), GET_CMD_ODT(100, 15),  GET_RE_ODT(100, 15), GET_DATA_ODT(100, 15), GET_PHSEL0(100, 15), GET_PHSEL1(100, 15), GET_ZP(100, 15), GET_ZN(100, 15), GET_ZPNODT(100, 15)};
            freqMhz = cNandPhyClockFreq400Mhz;
            Debug_Log(cLogMedia, cLogInfo, ("Set NAND IF SPEED:200MT/s, NAND PHY CLOCK:%dMhz\n", freqMhz));
            break;
        }

        case cNandPkgIfSpeed5:
        {
            gNfidNandPhyInfo[0] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 0),  GET_CMD_ODT(133, 0),  GET_RE_ODT(133, 0),  GET_DATA_ODT(133, 0),  GET_PHSEL0(133, 0),  GET_PHSEL1(133, 0),  GET_ZP(133, 0),  GET_ZN(133, 0),  GET_ZPNODT(133, 0)};
            gNfidNandPhyInfo[1] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 1),  GET_CMD_ODT(133, 1),  GET_RE_ODT(133, 1),  GET_DATA_ODT(133, 1),  GET_PHSEL0(133, 1),  GET_PHSEL1(133, 1),  GET_ZP(133, 1),  GET_ZN(133, 1),  GET_ZPNODT(133, 1)};
            gNfidNandPhyInfo[2] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 2),  GET_CMD_ODT(133, 2),  GET_RE_ODT(133, 2),  GET_DATA_ODT(133, 2),  GET_PHSEL0(133, 2),  GET_PHSEL1(133, 2),  GET_ZP(133, 2),  GET_ZN(133, 2),  GET_ZPNODT(133, 2)};
            gNfidNandPhyInfo[3] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 3),  GET_CMD_ODT(133, 3),  GET_RE_ODT(133, 3),  GET_DATA_ODT(133, 3),  GET_PHSEL0(133, 3),  GET_PHSEL1(133, 3),  GET_ZP(133, 3),  GET_ZN(133, 3),  GET_ZPNODT(133, 3)};
            gNfidNandPhyInfo[4] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 4),  GET_CMD_ODT(133, 4),  GET_RE_ODT(133, 4),  GET_DATA_ODT(133, 4),  GET_PHSEL0(133, 4),  GET_PHSEL1(133, 4),  GET_ZP(133, 4),  GET_ZN(133, 4),  GET_ZPNODT(133, 4)};
            gNfidNandPhyInfo[5] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 5),  GET_CMD_ODT(133, 5),  GET_RE_ODT(133, 5),  GET_DATA_ODT(133, 5),  GET_PHSEL0(133, 5),  GET_PHSEL1(133, 5),  GET_ZP(133, 5),  GET_ZN(133, 5),  GET_ZPNODT(133, 5)};
            gNfidNandPhyInfo[6] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 6),  GET_CMD_ODT(133, 6),  GET_RE_ODT(133, 6),  GET_DATA_ODT(133, 6),  GET_PHSEL0(133, 6),  GET_PHSEL1(133, 6),  GET_ZP(133, 6),  GET_ZN(133, 6),  GET_ZPNODT(133, 6)};
            gNfidNandPhyInfo[7] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 7),  GET_CMD_ODT(133, 7),  GET_RE_ODT(133, 7),  GET_DATA_ODT(133, 7),  GET_PHSEL0(133, 7),  GET_PHSEL1(133, 7),  GET_ZP(133, 7),  GET_ZN(133, 7),  GET_ZPNODT(133, 7)};
            gNfidNandPhyInfo[8] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 8),  GET_CMD_ODT(133, 8),  GET_RE_ODT(133, 8),  GET_DATA_ODT(133, 8),  GET_PHSEL0(133, 8),  GET_PHSEL1(133, 8),  GET_ZP(133, 8),  GET_ZN(133, 8),  GET_ZPNODT(133, 8)};
            gNfidNandPhyInfo[9] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 9),  GET_CMD_ODT(133, 9),  GET_RE_ODT(133, 9),  GET_DATA_ODT(133, 9),  GET_PHSEL0(133, 9),  GET_PHSEL1(133, 9),  GET_ZP(133, 9),  GET_ZN(133, 9),  GET_ZPNODT(133, 9)};
            gNfidNandPhyInfo[10] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 10), GET_CMD_ODT(133, 10), GET_RE_ODT(133, 10), GET_DATA_ODT(133, 10), GET_PHSEL0(133, 10), GET_PHSEL1(133, 10), GET_ZP(133, 10), GET_ZN(133, 10), GET_ZPNODT(133, 10)};
            gNfidNandPhyInfo[11] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 11), GET_CMD_ODT(133, 11), GET_RE_ODT(133, 11), GET_DATA_ODT(133, 11), GET_PHSEL0(133, 11), GET_PHSEL1(133, 11), GET_ZP(133, 11), GET_ZN(133, 11), GET_ZPNODT(133, 11)};
            gNfidNandPhyInfo[12] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 12), GET_CMD_ODT(133, 12), GET_RE_ODT(133, 12), GET_DATA_ODT(133, 12), GET_PHSEL0(133, 12), GET_PHSEL1(133, 12), GET_ZP(133, 12), GET_ZN(133, 12), GET_ZPNODT(133, 12)};
            gNfidNandPhyInfo[13] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 13), GET_CMD_ODT(133, 13), GET_RE_ODT(133, 13), GET_DATA_ODT(133, 13), GET_PHSEL0(133, 13), GET_PHSEL1(133, 13), GET_ZP(133, 13), GET_ZN(133, 13), GET_ZPNODT(133, 13)};
            gNfidNandPhyInfo[14] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 14), GET_CMD_ODT(133, 14), GET_RE_ODT(133, 14), GET_DATA_ODT(133, 14), GET_PHSEL0(133, 14), GET_PHSEL1(133, 14), GET_ZP(133, 14), GET_ZN(133, 14), GET_ZPNODT(133, 14)};
            gNfidNandPhyInfo[15] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(133, 15), GET_CMD_ODT(133, 15), GET_RE_ODT(133, 15), GET_DATA_ODT(133, 15), GET_PHSEL0(133, 15), GET_PHSEL1(133, 15), GET_ZP(133, 15), GET_ZN(133, 15), GET_ZPNODT(133, 15)};
            freqMhz = cNandPhyClockFreq533Mhz;
            Debug_Log(cLogMedia, cLogInfo, ("Set NAND IF SPEED:266MT/s, NAND PHY CLOCK:%dMhz\n", freqMhz));
            break;
        }

        case cNandPkgIfSpeed6:
        {
            gNfidNandPhyInfo[0] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 0),  GET_CMD_ODT(166, 0),  GET_RE_ODT(166, 0),  GET_DATA_ODT(166, 0),  GET_PHSEL0(166, 0),  GET_PHSEL1(166, 0),  GET_ZP(166, 0),  GET_ZN(166, 0),  GET_ZPNODT(166, 0)};
            gNfidNandPhyInfo[1] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 1),  GET_CMD_ODT(166, 1),  GET_RE_ODT(166, 1),  GET_DATA_ODT(166, 1),  GET_PHSEL0(166, 1),  GET_PHSEL1(166, 1),  GET_ZP(166, 1),  GET_ZN(166, 1),  GET_ZPNODT(166, 1)};
            gNfidNandPhyInfo[2] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 2),  GET_CMD_ODT(166, 2),  GET_RE_ODT(166, 2),  GET_DATA_ODT(166, 2),  GET_PHSEL0(166, 2),  GET_PHSEL1(166, 2),  GET_ZP(166, 2),  GET_ZN(166, 2),  GET_ZPNODT(166, 2)};
            gNfidNandPhyInfo[3] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 3),  GET_CMD_ODT(166, 3),  GET_RE_ODT(166, 3),  GET_DATA_ODT(166, 3),  GET_PHSEL0(166, 3),  GET_PHSEL1(166, 3),  GET_ZP(166, 3),  GET_ZN(166, 3),  GET_ZPNODT(166, 3)};
            gNfidNandPhyInfo[4] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 4),  GET_CMD_ODT(166, 4),  GET_RE_ODT(166, 4),  GET_DATA_ODT(166, 4),  GET_PHSEL0(166, 4),  GET_PHSEL1(166, 4),  GET_ZP(166, 4),  GET_ZN(166, 4),  GET_ZPNODT(166, 4)};
            gNfidNandPhyInfo[5] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 5),  GET_CMD_ODT(166, 5),  GET_RE_ODT(166, 5),  GET_DATA_ODT(166, 5),  GET_PHSEL0(166, 5),  GET_PHSEL1(166, 5),  GET_ZP(166, 5),  GET_ZN(166, 5),  GET_ZPNODT(166, 5)};
            gNfidNandPhyInfo[6] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 6),  GET_CMD_ODT(166, 6),  GET_RE_ODT(166, 6),  GET_DATA_ODT(166, 6),  GET_PHSEL0(166, 6),  GET_PHSEL1(166, 6),  GET_ZP(166, 6),  GET_ZN(166, 6),  GET_ZPNODT(166, 6)};
            gNfidNandPhyInfo[7] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 7),  GET_CMD_ODT(166, 7),  GET_RE_ODT(166, 7),  GET_DATA_ODT(166, 7),  GET_PHSEL0(166, 7),  GET_PHSEL1(166, 7),  GET_ZP(166, 7),  GET_ZN(166, 7),  GET_ZPNODT(166, 7)};
            gNfidNandPhyInfo[8] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 8),  GET_CMD_ODT(166, 8),  GET_RE_ODT(166, 8),  GET_DATA_ODT(166, 8),  GET_PHSEL0(166, 8),  GET_PHSEL1(166, 8),  GET_ZP(166, 8),  GET_ZN(166, 8),  GET_ZPNODT(166, 8)};
            gNfidNandPhyInfo[9] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 9),  GET_CMD_ODT(166, 9),  GET_RE_ODT(166, 9),  GET_DATA_ODT(166, 9),  GET_PHSEL0(166, 9),  GET_PHSEL1(166, 9),  GET_ZP(166, 9),  GET_ZN(166, 9),  GET_ZPNODT(166, 9)};
            gNfidNandPhyInfo[10] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 10), GET_CMD_ODT(166, 10), GET_RE_ODT(166, 10), GET_DATA_ODT(166, 10), GET_PHSEL0(166, 10), GET_PHSEL1(166, 10), GET_ZP(166, 10), GET_ZN(166, 10), GET_ZPNODT(166, 10)};
            gNfidNandPhyInfo[11] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 11), GET_CMD_ODT(166, 11), GET_RE_ODT(166, 11), GET_DATA_ODT(166, 11), GET_PHSEL0(166, 11), GET_PHSEL1(166, 11), GET_ZP(166, 11), GET_ZN(166, 11), GET_ZPNODT(166, 11)};
            gNfidNandPhyInfo[12] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 12), GET_CMD_ODT(166, 12), GET_RE_ODT(166, 12), GET_DATA_ODT(166, 12), GET_PHSEL0(166, 12), GET_PHSEL1(166, 12), GET_ZP(166, 12), GET_ZN(166, 12), GET_ZPNODT(166, 12)};
            gNfidNandPhyInfo[13] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 13), GET_CMD_ODT(166, 13), GET_RE_ODT(166, 13), GET_DATA_ODT(166, 13), GET_PHSEL0(166, 13), GET_PHSEL1(166, 13), GET_ZP(166, 13), GET_ZN(166, 13), GET_ZPNODT(166, 13)};
            gNfidNandPhyInfo[14] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 14), GET_CMD_ODT(166, 14), GET_RE_ODT(166, 14), GET_DATA_ODT(166, 14), GET_PHSEL0(166, 14), GET_PHSEL1(166, 14), GET_ZP(166, 14), GET_ZN(166, 14), GET_ZPNODT(166, 14)};
            gNfidNandPhyInfo[15] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(166, 15), GET_CMD_ODT(166, 15), GET_RE_ODT(166, 15), GET_DATA_ODT(166, 15), GET_PHSEL0(166, 15), GET_PHSEL1(166, 15), GET_ZP(166, 15), GET_ZN(166, 15), GET_ZPNODT(166, 15)};
            freqMhz = cNandPhyClockFreq667Mhz;
            Debug_Log(cLogMedia, cLogInfo, ("Set NAND IF SPEED:333MT/s, NAND PHY CLOCK:%dMhz\n", freqMhz));
            break;
        }

        case cNandPkgIfSpeed7:
        {
            gNfidNandPhyInfo[0] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 0),  GET_CMD_ODT(200, 0),  GET_RE_ODT(200, 0),  GET_DATA_ODT(200, 0),  GET_PHSEL0(200, 0),  GET_PHSEL1(200, 0),  GET_ZP(200, 0),  GET_ZN(200, 0),  GET_ZPNODT(200, 0)};
            gNfidNandPhyInfo[1] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 1),  GET_CMD_ODT(200, 1),  GET_RE_ODT(200, 1),  GET_DATA_ODT(200, 1),  GET_PHSEL0(200, 1),  GET_PHSEL1(200, 1),  GET_ZP(200, 1),  GET_ZN(200, 1),  GET_ZPNODT(200, 1)};
            gNfidNandPhyInfo[2] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 2),  GET_CMD_ODT(200, 2),  GET_RE_ODT(200, 2),  GET_DATA_ODT(200, 2),  GET_PHSEL0(200, 2),  GET_PHSEL1(200, 2),  GET_ZP(200, 2),  GET_ZN(200, 2),  GET_ZPNODT(200, 2)};
            gNfidNandPhyInfo[3] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 3),  GET_CMD_ODT(200, 3),  GET_RE_ODT(200, 3),  GET_DATA_ODT(200, 3),  GET_PHSEL0(200, 3),  GET_PHSEL1(200, 3),  GET_ZP(200, 3),  GET_ZN(200, 3),  GET_ZPNODT(200, 3)};
            gNfidNandPhyInfo[4] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 4),  GET_CMD_ODT(200, 4),  GET_RE_ODT(200, 4),  GET_DATA_ODT(200, 4),  GET_PHSEL0(200, 4),  GET_PHSEL1(200, 4),  GET_ZP(200, 4),  GET_ZN(200, 4),  GET_ZPNODT(200, 4)};
            gNfidNandPhyInfo[5] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 5),  GET_CMD_ODT(200, 5),  GET_RE_ODT(200, 5),  GET_DATA_ODT(200, 5),  GET_PHSEL0(200, 5),  GET_PHSEL1(200, 5),  GET_ZP(200, 5),  GET_ZN(200, 5),  GET_ZPNODT(200, 5)};
            gNfidNandPhyInfo[6] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 6),  GET_CMD_ODT(200, 6),  GET_RE_ODT(200, 6),  GET_DATA_ODT(200, 6),  GET_PHSEL0(200, 6),  GET_PHSEL1(200, 6),  GET_ZP(200, 6),  GET_ZN(200, 6),  GET_ZPNODT(200, 6)};
            gNfidNandPhyInfo[7] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 7),  GET_CMD_ODT(200, 7),  GET_RE_ODT(200, 7),  GET_DATA_ODT(200, 7),  GET_PHSEL0(200, 7),  GET_PHSEL1(200, 7),  GET_ZP(200, 7),  GET_ZN(200, 7),  GET_ZPNODT(200, 7)};
            gNfidNandPhyInfo[8] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 8),  GET_CMD_ODT(200, 8),  GET_RE_ODT(200, 8),  GET_DATA_ODT(200, 8),  GET_PHSEL0(200, 8),  GET_PHSEL1(200, 8),  GET_ZP(200, 8),  GET_ZN(200, 8),  GET_ZPNODT(200, 8)};
            gNfidNandPhyInfo[9] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 9),  GET_CMD_ODT(200, 9),  GET_RE_ODT(200, 9),  GET_DATA_ODT(200, 9),  GET_PHSEL0(200, 9),  GET_PHSEL1(200, 9),  GET_ZP(200, 9),  GET_ZN(200, 9),  GET_ZPNODT(200, 9)};
            gNfidNandPhyInfo[10] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 10), GET_CMD_ODT(200, 10), GET_RE_ODT(200, 10), GET_DATA_ODT(200, 10), GET_PHSEL0(200, 10), GET_PHSEL1(200, 10), GET_ZP(200, 10), GET_ZN(200, 10), GET_ZPNODT(200, 10)};
            gNfidNandPhyInfo[11] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 11), GET_CMD_ODT(200, 11), GET_RE_ODT(200, 11), GET_DATA_ODT(200, 11), GET_PHSEL0(200, 11), GET_PHSEL1(200, 11), GET_ZP(200, 11), GET_ZN(200, 11), GET_ZPNODT(200, 11)};
            gNfidNandPhyInfo[12] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 12), GET_CMD_ODT(200, 12), GET_RE_ODT(200, 12), GET_DATA_ODT(200, 12), GET_PHSEL0(200, 12), GET_PHSEL1(200, 12), GET_ZP(200, 12), GET_ZN(200, 12), GET_ZPNODT(200, 12)};
            gNfidNandPhyInfo[13] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 13), GET_CMD_ODT(200, 13), GET_RE_ODT(200, 13), GET_DATA_ODT(200, 13), GET_PHSEL0(200, 13), GET_PHSEL1(200, 13), GET_ZP(200, 13), GET_ZN(200, 13), GET_ZPNODT(200, 13)};
            gNfidNandPhyInfo[14] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 14), GET_CMD_ODT(200, 14), GET_RE_ODT(200, 14), GET_DATA_ODT(200, 14), GET_PHSEL0(200, 14), GET_PHSEL1(200, 14), GET_ZP(200, 14), GET_ZN(200, 14), GET_ZPNODT(200, 14)};
            gNfidNandPhyInfo[15] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(200, 15), GET_CMD_ODT(200, 15), GET_RE_ODT(200, 15), GET_DATA_ODT(200, 15), GET_PHSEL0(200, 15), GET_PHSEL1(200, 15), GET_ZP(200, 15), GET_ZN(200, 15), GET_ZPNODT(200, 15)};
            freqMhz = cNandPhyClockFreq800Mhz;
            Debug_Log(cLogMedia, cLogInfo, ("Set NAND IF SPEED:400MT/s, NAND PHY CLOCK:%dMhz\n", freqMhz));
            break;
        }

        case cNandPkgIfSpeed8:
        {
            gNfidNandPhyInfo[0] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 0),  GET_CMD_ODT(266, 0),  GET_RE_ODT(266, 0),  GET_DATA_ODT(266, 0),  GET_PHSEL0(266, 0),  GET_PHSEL1(266, 0),  GET_ZP(266, 0),  GET_ZN(266, 0),  GET_ZPNODT(266, 0)};
            gNfidNandPhyInfo[1] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 1),  GET_CMD_ODT(266, 1),  GET_RE_ODT(266, 1),  GET_DATA_ODT(266, 1),  GET_PHSEL0(266, 1),  GET_PHSEL1(266, 1),  GET_ZP(266, 1),  GET_ZN(266, 1),  GET_ZPNODT(266, 1)};
            gNfidNandPhyInfo[2] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 2),  GET_CMD_ODT(266, 2),  GET_RE_ODT(266, 2),  GET_DATA_ODT(266, 2),  GET_PHSEL0(266, 2),  GET_PHSEL1(266, 2),  GET_ZP(266, 2),  GET_ZN(266, 2),  GET_ZPNODT(266, 2)};
            gNfidNandPhyInfo[3] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 3),  GET_CMD_ODT(266, 3),  GET_RE_ODT(266, 3),  GET_DATA_ODT(266, 3),  GET_PHSEL0(266, 3),  GET_PHSEL1(266, 3),  GET_ZP(266, 3),  GET_ZN(266, 3),  GET_ZPNODT(266, 3)};
            gNfidNandPhyInfo[4] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 4),  GET_CMD_ODT(266, 4),  GET_RE_ODT(266, 4),  GET_DATA_ODT(266, 4),  GET_PHSEL0(266, 4),  GET_PHSEL1(266, 4),  GET_ZP(266, 4),  GET_ZN(266, 4),  GET_ZPNODT(266, 4)};
            gNfidNandPhyInfo[5] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 5),  GET_CMD_ODT(266, 5),  GET_RE_ODT(266, 5),  GET_DATA_ODT(266, 5),  GET_PHSEL0(266, 5),  GET_PHSEL1(266, 5),  GET_ZP(266, 5),  GET_ZN(266, 5),  GET_ZPNODT(266, 5)};
            gNfidNandPhyInfo[6] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 6),  GET_CMD_ODT(266, 6),  GET_RE_ODT(266, 6),  GET_DATA_ODT(266, 6),  GET_PHSEL0(266, 6),  GET_PHSEL1(266, 6),  GET_ZP(266, 6),  GET_ZN(266, 6),  GET_ZPNODT(266, 6)};
            gNfidNandPhyInfo[7] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 7),  GET_CMD_ODT(266, 7),  GET_RE_ODT(266, 7),  GET_DATA_ODT(266, 7),  GET_PHSEL0(266, 7),  GET_PHSEL1(266, 7),  GET_ZP(266, 7),  GET_ZN(266, 7),  GET_ZPNODT(266, 7)};
            gNfidNandPhyInfo[8] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 8),  GET_CMD_ODT(266, 8),  GET_RE_ODT(266, 8),  GET_DATA_ODT(266, 8),  GET_PHSEL0(266, 8),  GET_PHSEL1(266, 8),  GET_ZP(266, 8),  GET_ZN(266, 8),  GET_ZPNODT(266, 8)};
            gNfidNandPhyInfo[9] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 9),  GET_CMD_ODT(266, 9),  GET_RE_ODT(266, 9),  GET_DATA_ODT(266, 9),  GET_PHSEL0(266, 9),  GET_PHSEL1(266, 9),  GET_ZP(266, 9),  GET_ZN(266, 9),  GET_ZPNODT(266, 9)};
            gNfidNandPhyInfo[10] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 10), GET_CMD_ODT(266, 10), GET_RE_ODT(266, 10), GET_DATA_ODT(266, 10), GET_PHSEL0(266, 10), GET_PHSEL1(266, 10), GET_ZP(266, 10), GET_ZN(266, 10), GET_ZPNODT(266, 10)};
            gNfidNandPhyInfo[11] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 11), GET_CMD_ODT(266, 11), GET_RE_ODT(266, 11), GET_DATA_ODT(266, 11), GET_PHSEL0(266, 11), GET_PHSEL1(266, 11), GET_ZP(266, 11), GET_ZN(266, 11), GET_ZPNODT(266, 11)};
            gNfidNandPhyInfo[12] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 12), GET_CMD_ODT(266, 12), GET_RE_ODT(266, 12), GET_DATA_ODT(266, 12), GET_PHSEL0(266, 12), GET_PHSEL1(266, 12), GET_ZP(266, 12), GET_ZN(266, 12), GET_ZPNODT(266, 12)};
            gNfidNandPhyInfo[13] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 13), GET_CMD_ODT(266, 13), GET_RE_ODT(266, 13), GET_DATA_ODT(266, 13), GET_PHSEL0(266, 13), GET_PHSEL1(266, 13), GET_ZP(266, 13), GET_ZN(266, 13), GET_ZPNODT(266, 13)};
            gNfidNandPhyInfo[14] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 14), GET_CMD_ODT(266, 14), GET_RE_ODT(266, 14), GET_DATA_ODT(266, 14), GET_PHSEL0(266, 14), GET_PHSEL1(266, 14), GET_ZP(266, 14), GET_ZN(266, 14), GET_ZPNODT(266, 14)};
            gNfidNandPhyInfo[15] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(266, 15), GET_CMD_ODT(266, 15), GET_RE_ODT(266, 15), GET_DATA_ODT(266, 15), GET_PHSEL0(266, 15), GET_PHSEL1(266, 15), GET_ZP(266, 15), GET_ZN(266, 15), GET_ZPNODT(266, 15)};
            freqMhz = cNandPhyClockFreq1066Mhz;
            Debug_Log(cLogMedia, cLogInfo, ("Set NAND IF SPEED:533MT/s, NAND PHY CLOCK:%dMhz\n", freqMhz));
            break;
        }

        case cNandPkgIfSpeed9:
        {
            gNfidNandPhyInfo[0] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 0),  GET_CMD_ODT(333, 0),  GET_RE_ODT(333, 0),  GET_DATA_ODT(333, 0),  GET_PHSEL0(333, 0),  GET_PHSEL1(333, 0),  GET_ZP(333, 0),  GET_ZN(333, 0),  GET_ZPNODT(333, 0)};
            gNfidNandPhyInfo[1] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 1),  GET_CMD_ODT(333, 1),  GET_RE_ODT(333, 1),  GET_DATA_ODT(333, 1),  GET_PHSEL0(333, 1),  GET_PHSEL1(333, 1),  GET_ZP(333, 1),  GET_ZN(333, 1),  GET_ZPNODT(333, 1)};
            gNfidNandPhyInfo[2] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 2),  GET_CMD_ODT(333, 2),  GET_RE_ODT(333, 2),  GET_DATA_ODT(333, 2),  GET_PHSEL0(333, 2),  GET_PHSEL1(333, 2),  GET_ZP(333, 2),  GET_ZN(333, 2),  GET_ZPNODT(333, 2)};
            gNfidNandPhyInfo[3] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 3),  GET_CMD_ODT(333, 3),  GET_RE_ODT(333, 3),  GET_DATA_ODT(333, 3),  GET_PHSEL0(333, 3),  GET_PHSEL1(333, 3),  GET_ZP(333, 3),  GET_ZN(333, 3),  GET_ZPNODT(333, 3)};
            gNfidNandPhyInfo[4] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 4),  GET_CMD_ODT(333, 4),  GET_RE_ODT(333, 4),  GET_DATA_ODT(333, 4),  GET_PHSEL0(333, 4),  GET_PHSEL1(333, 4),  GET_ZP(333, 4),  GET_ZN(333, 4),  GET_ZPNODT(333, 4)};
            gNfidNandPhyInfo[5] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 5),  GET_CMD_ODT(333, 5),  GET_RE_ODT(333, 5),  GET_DATA_ODT(333, 5),  GET_PHSEL0(333, 5),  GET_PHSEL1(333, 5),  GET_ZP(333, 5),  GET_ZN(333, 5),  GET_ZPNODT(333, 5)};
            gNfidNandPhyInfo[6] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 6),  GET_CMD_ODT(333, 6),  GET_RE_ODT(333, 6),  GET_DATA_ODT(333, 6),  GET_PHSEL0(333, 6),  GET_PHSEL1(333, 6),  GET_ZP(333, 6),  GET_ZN(333, 6),  GET_ZPNODT(333, 6)};
            gNfidNandPhyInfo[7] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 7),  GET_CMD_ODT(333, 7),  GET_RE_ODT(333, 7),  GET_DATA_ODT(333, 7),  GET_PHSEL0(333, 7),  GET_PHSEL1(333, 7),  GET_ZP(333, 7),  GET_ZN(333, 7),  GET_ZPNODT(333, 7)};
            gNfidNandPhyInfo[8] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 8),  GET_CMD_ODT(333, 8),  GET_RE_ODT(333, 8),  GET_DATA_ODT(333, 8),  GET_PHSEL0(333, 8),  GET_PHSEL1(333, 8),  GET_ZP(333, 8),  GET_ZN(333, 8),  GET_ZPNODT(333, 8)};
            gNfidNandPhyInfo[9] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 9),  GET_CMD_ODT(333, 9),  GET_RE_ODT(333, 9),  GET_DATA_ODT(333, 9),  GET_PHSEL0(333, 9),  GET_PHSEL1(333, 9),  GET_ZP(333, 9),  GET_ZN(333, 9),  GET_ZPNODT(333, 9)};
            gNfidNandPhyInfo[10] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 10), GET_CMD_ODT(333, 10), GET_RE_ODT(333, 10), GET_DATA_ODT(333, 10), GET_PHSEL0(333, 10), GET_PHSEL1(333, 10), GET_ZP(333, 10), GET_ZN(333, 10), GET_ZPNODT(333, 10)};
            gNfidNandPhyInfo[11] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 11), GET_CMD_ODT(333, 11), GET_RE_ODT(333, 11), GET_DATA_ODT(333, 11), GET_PHSEL0(333, 11), GET_PHSEL1(333, 11), GET_ZP(333, 11), GET_ZN(333, 11), GET_ZPNODT(333, 11)};
            gNfidNandPhyInfo[12] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 12), GET_CMD_ODT(333, 12), GET_RE_ODT(333, 12), GET_DATA_ODT(333, 12), GET_PHSEL0(333, 12), GET_PHSEL1(333, 12), GET_ZP(333, 12), GET_ZN(333, 12), GET_ZPNODT(333, 12)};
            gNfidNandPhyInfo[13] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 13), GET_CMD_ODT(333, 13), GET_RE_ODT(333, 13), GET_DATA_ODT(333, 13), GET_PHSEL0(333, 13), GET_PHSEL1(333, 13), GET_ZP(333, 13), GET_ZN(333, 13), GET_ZPNODT(333, 13)};
            gNfidNandPhyInfo[14] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 14), GET_CMD_ODT(333, 14), GET_RE_ODT(333, 14), GET_DATA_ODT(333, 14), GET_PHSEL0(333, 14), GET_PHSEL1(333, 14), GET_ZP(333, 14), GET_ZN(333, 14), GET_ZPNODT(333, 14)};
            gNfidNandPhyInfo[15] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(333, 15), GET_CMD_ODT(333, 15), GET_RE_ODT(333, 15), GET_DATA_ODT(333, 15), GET_PHSEL0(333, 15), GET_PHSEL1(333, 15), GET_ZP(333, 15), GET_ZN(333, 15), GET_ZPNODT(333, 15)};
            freqMhz = cNandPhyClockFreq1333Mhz;
            Debug_Log(cLogMedia, cLogInfo, ("Set NAND IF SPEED:666MT/s, NAND PHY CLOCK:%dMhz\n", freqMhz));
            break;
        }

        case cNandPkgIfSpeed10:
        {
            gNfidNandPhyInfo[0] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 0),  GET_CMD_ODT(400, 0),  GET_RE_ODT(400, 0),  GET_DATA_ODT(400, 0),  GET_PHSEL0(400, 0),  GET_PHSEL1(400, 0),  GET_ZP(400, 0),  GET_ZN(400, 0),  GET_ZPNODT(400, 0)};
            gNfidNandPhyInfo[1] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 1),  GET_CMD_ODT(400, 1),  GET_RE_ODT(400, 1),  GET_DATA_ODT(400, 1),  GET_PHSEL0(400, 1),  GET_PHSEL1(400, 1),  GET_ZP(400, 1),  GET_ZN(400, 1),  GET_ZPNODT(400, 1)};
            gNfidNandPhyInfo[2] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 2),  GET_CMD_ODT(400, 2),  GET_RE_ODT(400, 2),  GET_DATA_ODT(400, 2),  GET_PHSEL0(400, 2),  GET_PHSEL1(400, 2),  GET_ZP(400, 2),  GET_ZN(400, 2),  GET_ZPNODT(400, 2)};
            gNfidNandPhyInfo[3] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 3),  GET_CMD_ODT(400, 3),  GET_RE_ODT(400, 3),  GET_DATA_ODT(400, 3),  GET_PHSEL0(400, 3),  GET_PHSEL1(400, 3),  GET_ZP(400, 3),  GET_ZN(400, 3),  GET_ZPNODT(400, 3)};
            gNfidNandPhyInfo[4] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 4),  GET_CMD_ODT(400, 4),  GET_RE_ODT(400, 4),  GET_DATA_ODT(400, 4),  GET_PHSEL0(400, 4),  GET_PHSEL1(400, 4),  GET_ZP(400, 4),  GET_ZN(400, 4),  GET_ZPNODT(400, 4)};
            gNfidNandPhyInfo[5] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 5),  GET_CMD_ODT(400, 5),  GET_RE_ODT(400, 5),  GET_DATA_ODT(400, 5),  GET_PHSEL0(400, 5),  GET_PHSEL1(400, 5),  GET_ZP(400, 5),  GET_ZN(400, 5),  GET_ZPNODT(400, 5)};
            gNfidNandPhyInfo[6] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 6),  GET_CMD_ODT(400, 6),  GET_RE_ODT(400, 6),  GET_DATA_ODT(400, 6),  GET_PHSEL0(400, 6),  GET_PHSEL1(400, 6),  GET_ZP(400, 6),  GET_ZN(400, 6),  GET_ZPNODT(400, 6)};
            gNfidNandPhyInfo[7] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 7),  GET_CMD_ODT(400, 7),  GET_RE_ODT(400, 7),  GET_DATA_ODT(400, 7),  GET_PHSEL0(400, 7),  GET_PHSEL1(400, 7),  GET_ZP(400, 7),  GET_ZN(400, 7),  GET_ZPNODT(400, 7)};
            gNfidNandPhyInfo[8] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 8),  GET_CMD_ODT(400, 8),  GET_RE_ODT(400, 8),  GET_DATA_ODT(400, 8),  GET_PHSEL0(400, 8),  GET_PHSEL1(400, 8),  GET_ZP(400, 8),  GET_ZN(400, 8),  GET_ZPNODT(400, 8)};
            gNfidNandPhyInfo[9] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 9),  GET_CMD_ODT(400, 9),  GET_RE_ODT(400, 9),  GET_DATA_ODT(400, 9),  GET_PHSEL0(400, 9),  GET_PHSEL1(400, 9),  GET_ZP(400, 9),  GET_ZN(400, 9),  GET_ZPNODT(400, 9)};
            gNfidNandPhyInfo[10] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 10), GET_CMD_ODT(400, 10), GET_RE_ODT(400, 10), GET_DATA_ODT(400, 10), GET_PHSEL0(400, 10), GET_PHSEL1(400, 10), GET_ZP(400, 10), GET_ZN(400, 10), GET_ZPNODT(400, 10)};
            gNfidNandPhyInfo[11] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 11), GET_CMD_ODT(400, 11), GET_RE_ODT(400, 11), GET_DATA_ODT(400, 11), GET_PHSEL0(400, 11), GET_PHSEL1(400, 11), GET_ZP(400, 11), GET_ZN(400, 11), GET_ZPNODT(400, 11)};
            gNfidNandPhyInfo[12] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 12), GET_CMD_ODT(400, 12), GET_RE_ODT(400, 12), GET_DATA_ODT(400, 12), GET_PHSEL0(400, 12), GET_PHSEL1(400, 12), GET_ZP(400, 12), GET_ZN(400, 12), GET_ZPNODT(400, 12)};
            gNfidNandPhyInfo[13] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 13), GET_CMD_ODT(400, 13), GET_RE_ODT(400, 13), GET_DATA_ODT(400, 13), GET_PHSEL0(400, 13), GET_PHSEL1(400, 13), GET_ZP(400, 13), GET_ZN(400, 13), GET_ZPNODT(400, 13)};
            gNfidNandPhyInfo[14] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 14), GET_CMD_ODT(400, 14), GET_RE_ODT(400, 14), GET_DATA_ODT(400, 14), GET_PHSEL0(400, 14), GET_PHSEL1(400, 14), GET_ZP(400, 14), GET_ZN(400, 14), GET_ZPNODT(400, 14)};
            gNfidNandPhyInfo[15] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(400, 15), GET_CMD_ODT(400, 15), GET_RE_ODT(400, 15), GET_DATA_ODT(400, 15), GET_PHSEL0(400, 15), GET_PHSEL1(400, 15), GET_ZP(400, 15), GET_ZN(400, 15), GET_ZPNODT(400, 15)};
            freqMhz = cNandPhyClockFreq1600Mhz;
            Debug_Log(cLogMedia, cLogInfo, ("Set NAND IF SPEED:800MT/s, NAND PHY CLOCK:%dMhz\n", freqMhz));
            break;
        }

        case cNandPkgIfSpeed11:
        {
            gNfidNandPhyInfo[0] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 0),  GET_CMD_ODT(533, 0),  GET_RE_ODT(533, 0),  GET_DATA_ODT(533, 0),  GET_PHSEL0(533, 0),  GET_PHSEL1(533, 0),  GET_ZP(533, 0),  GET_ZN(533, 0),  GET_ZPNODT(533, 0)};
            gNfidNandPhyInfo[1] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 1),  GET_CMD_ODT(533, 1),  GET_RE_ODT(533, 1),  GET_DATA_ODT(533, 1),  GET_PHSEL0(533, 1),  GET_PHSEL1(533, 1),  GET_ZP(533, 1),  GET_ZN(533, 1),  GET_ZPNODT(533, 1)};
            gNfidNandPhyInfo[2] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 2),  GET_CMD_ODT(533, 2),  GET_RE_ODT(533, 2),  GET_DATA_ODT(533, 2),  GET_PHSEL0(533, 2),  GET_PHSEL1(533, 2),  GET_ZP(533, 2),  GET_ZN(533, 2),  GET_ZPNODT(533, 2)};
            gNfidNandPhyInfo[3] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 3),  GET_CMD_ODT(533, 3),  GET_RE_ODT(533, 3),  GET_DATA_ODT(533, 3),  GET_PHSEL0(533, 3),  GET_PHSEL1(533, 3),  GET_ZP(533, 3),  GET_ZN(533, 3),  GET_ZPNODT(533, 3)};
            gNfidNandPhyInfo[4] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 4),  GET_CMD_ODT(533, 4),  GET_RE_ODT(533, 4),  GET_DATA_ODT(533, 4),  GET_PHSEL0(533, 4),  GET_PHSEL1(533, 4),  GET_ZP(533, 4),  GET_ZN(533, 4),  GET_ZPNODT(533, 4)};
            gNfidNandPhyInfo[5] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 5),  GET_CMD_ODT(533, 5),  GET_RE_ODT(533, 5),  GET_DATA_ODT(533, 5),  GET_PHSEL0(533, 5),  GET_PHSEL1(533, 5),  GET_ZP(533, 5),  GET_ZN(533, 5),  GET_ZPNODT(533, 5)};
            gNfidNandPhyInfo[6] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 6),  GET_CMD_ODT(533, 6),  GET_RE_ODT(533, 6),  GET_DATA_ODT(533, 6),  GET_PHSEL0(533, 6),  GET_PHSEL1(533, 6),  GET_ZP(533, 6),  GET_ZN(533, 6),  GET_ZPNODT(533, 6)};
            gNfidNandPhyInfo[7] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 7),  GET_CMD_ODT(533, 7),  GET_RE_ODT(533, 7),  GET_DATA_ODT(533, 7),  GET_PHSEL0(533, 7),  GET_PHSEL1(533, 7),  GET_ZP(533, 7),  GET_ZN(533, 7),  GET_ZPNODT(533, 7)};
            gNfidNandPhyInfo[8] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 8),  GET_CMD_ODT(533, 8),  GET_RE_ODT(533, 8),  GET_DATA_ODT(533, 8),  GET_PHSEL0(533, 8),  GET_PHSEL1(533, 8),  GET_ZP(533, 8),  GET_ZN(533, 8),  GET_ZPNODT(533, 8)};
            gNfidNandPhyInfo[9] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 9),  GET_CMD_ODT(533, 9),  GET_RE_ODT(533, 9),  GET_DATA_ODT(533, 9),  GET_PHSEL0(533, 9),  GET_PHSEL1(533, 9),  GET_ZP(533, 9),  GET_ZN(533, 9),  GET_ZPNODT(533, 9)};
            gNfidNandPhyInfo[10] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 10), GET_CMD_ODT(533, 10), GET_RE_ODT(533, 10), GET_DATA_ODT(533, 10), GET_PHSEL0(533, 10), GET_PHSEL1(533, 10), GET_ZP(533, 10), GET_ZN(533, 10), GET_ZPNODT(533, 10)};
            gNfidNandPhyInfo[11] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 11), GET_CMD_ODT(533, 11), GET_RE_ODT(533, 11), GET_DATA_ODT(533, 11), GET_PHSEL0(533, 11), GET_PHSEL1(533, 11), GET_ZP(533, 11), GET_ZN(533, 11), GET_ZPNODT(533, 11)};
            gNfidNandPhyInfo[12] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 12), GET_CMD_ODT(533, 12), GET_RE_ODT(533, 12), GET_DATA_ODT(533, 12), GET_PHSEL0(533, 12), GET_PHSEL1(533, 12), GET_ZP(533, 12), GET_ZN(533, 12), GET_ZPNODT(533, 12)};
            gNfidNandPhyInfo[13] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 13), GET_CMD_ODT(533, 13), GET_RE_ODT(533, 13), GET_DATA_ODT(533, 13), GET_PHSEL0(533, 13), GET_PHSEL1(533, 13), GET_ZP(533, 13), GET_ZN(533, 13), GET_ZPNODT(533, 13)};
            gNfidNandPhyInfo[14] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 14), GET_CMD_ODT(533, 14), GET_RE_ODT(533, 14), GET_DATA_ODT(533, 14), GET_PHSEL0(533, 14), GET_PHSEL1(533, 14), GET_ZP(533, 14), GET_ZN(533, 14), GET_ZPNODT(533, 14)};
            gNfidNandPhyInfo[15] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(533, 15), GET_CMD_ODT(533, 15), GET_RE_ODT(533, 15), GET_DATA_ODT(533, 15), GET_PHSEL0(533, 15), GET_PHSEL1(533, 15), GET_ZP(533, 15), GET_ZN(533, 15), GET_ZPNODT(533, 15)};
            freqMhz = cNandPhyClockFreq2133Mhz;
            Debug_Log(cLogMedia, cLogInfo, ("Set NAND IF SPEED:1066MT/s, NAND PHY CLOCK:%dMhz\n", freqMhz));
            break;
        }

        case cNandPkgIfSpeed12:
        {
            gNfidNandPhyInfo[0] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 0),  GET_CMD_ODT(600, 0),  GET_RE_ODT(600, 0),  GET_DATA_ODT(600, 0),  GET_PHSEL0(600, 0),  GET_PHSEL1(600, 0),  GET_ZP(600, 0),  GET_ZN(600, 0),  GET_ZPNODT(600, 0)};
            gNfidNandPhyInfo[1] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 1),  GET_CMD_ODT(600, 1),  GET_RE_ODT(600, 1),  GET_DATA_ODT(600, 1),  GET_PHSEL0(600, 1),  GET_PHSEL1(600, 1),  GET_ZP(600, 1),  GET_ZN(600, 1),  GET_ZPNODT(600, 1)};
            gNfidNandPhyInfo[2] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 2),  GET_CMD_ODT(600, 2),  GET_RE_ODT(600, 2),  GET_DATA_ODT(600, 2),  GET_PHSEL0(600, 2),  GET_PHSEL1(600, 2),  GET_ZP(600, 2),  GET_ZN(600, 2),  GET_ZPNODT(600, 2)};
            gNfidNandPhyInfo[3] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 3),  GET_CMD_ODT(600, 3),  GET_RE_ODT(600, 3),  GET_DATA_ODT(600, 3),  GET_PHSEL0(600, 3),  GET_PHSEL1(600, 3),  GET_ZP(600, 3),  GET_ZN(600, 3),  GET_ZPNODT(600, 3)};
            gNfidNandPhyInfo[4] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 4),  GET_CMD_ODT(600, 4),  GET_RE_ODT(600, 4),  GET_DATA_ODT(600, 4),  GET_PHSEL0(600, 4),  GET_PHSEL1(600, 4),  GET_ZP(600, 4),  GET_ZN(600, 4),  GET_ZPNODT(600, 4)};
            gNfidNandPhyInfo[5] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 5),  GET_CMD_ODT(600, 5),  GET_RE_ODT(600, 5),  GET_DATA_ODT(600, 5),  GET_PHSEL0(600, 5),  GET_PHSEL1(600, 5),  GET_ZP(600, 5),  GET_ZN(600, 5),  GET_ZPNODT(600, 5)};
            gNfidNandPhyInfo[6] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 6),  GET_CMD_ODT(600, 6),  GET_RE_ODT(600, 6),  GET_DATA_ODT(600, 6),  GET_PHSEL0(600, 6),  GET_PHSEL1(600, 6),  GET_ZP(600, 6),  GET_ZN(600, 6),  GET_ZPNODT(600, 6)};
            gNfidNandPhyInfo[7] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 7),  GET_CMD_ODT(600, 7),  GET_RE_ODT(600, 7),  GET_DATA_ODT(600, 7),  GET_PHSEL0(600, 7),  GET_PHSEL1(600, 7),  GET_ZP(600, 7),  GET_ZN(600, 7),  GET_ZPNODT(600, 7)};
            gNfidNandPhyInfo[8] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 8),  GET_CMD_ODT(600, 8),  GET_RE_ODT(600, 8),  GET_DATA_ODT(600, 8),  GET_PHSEL0(600, 8),  GET_PHSEL1(600, 8),  GET_ZP(600, 8),  GET_ZN(600, 8),  GET_ZPNODT(600, 8)};
            gNfidNandPhyInfo[9] =  (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 9),  GET_CMD_ODT(600, 9),  GET_RE_ODT(600, 9),  GET_DATA_ODT(600, 9),  GET_PHSEL0(600, 9),  GET_PHSEL1(600, 9),  GET_ZP(600, 9),  GET_ZN(600, 9),  GET_ZPNODT(600, 9)};
            gNfidNandPhyInfo[10] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 10), GET_CMD_ODT(600, 10), GET_RE_ODT(600, 10), GET_DATA_ODT(600, 10), GET_PHSEL0(600, 10), GET_PHSEL1(600, 10), GET_ZP(600, 10), GET_ZN(600, 10), GET_ZPNODT(600, 10)};
            gNfidNandPhyInfo[11] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 11), GET_CMD_ODT(600, 11), GET_RE_ODT(600, 11), GET_DATA_ODT(600, 11), GET_PHSEL0(600, 11), GET_PHSEL1(600, 11), GET_ZP(600, 11), GET_ZN(600, 11), GET_ZPNODT(600, 11)};
            gNfidNandPhyInfo[12] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 12), GET_CMD_ODT(600, 12), GET_RE_ODT(600, 12), GET_DATA_ODT(600, 12), GET_PHSEL0(600, 12), GET_PHSEL1(600, 12), GET_ZP(600, 12), GET_ZN(600, 12), GET_ZPNODT(600, 12)};
            gNfidNandPhyInfo[13] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 13), GET_CMD_ODT(600, 13), GET_RE_ODT(600, 13), GET_DATA_ODT(600, 13), GET_PHSEL0(600, 13), GET_PHSEL1(600, 13), GET_ZP(600, 13), GET_ZN(600, 13), GET_ZPNODT(600, 13)};
            gNfidNandPhyInfo[14] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 14), GET_CMD_ODT(600, 14), GET_RE_ODT(600, 14), GET_DATA_ODT(600, 14), GET_PHSEL0(600, 14), GET_PHSEL1(600, 14), GET_ZP(600, 14), GET_ZN(600, 14), GET_ZPNODT(600, 14)};
            gNfidNandPhyInfo[15] = (FclLibNfidNandPhyInfo_t){GET_SOC_DRV(600, 15), GET_CMD_ODT(600, 15), GET_RE_ODT(600, 15), GET_DATA_ODT(600, 15), GET_PHSEL0(600, 15), GET_PHSEL1(600, 15), GET_ZP(600, 15), GET_ZN(600, 15), GET_ZPNODT(600, 15)};
            freqMhz = cNandPhyClockFreq2400Mhz;
            Debug_Log(cLogMedia, cLogInfo, ("Set NAND IF SPEED:1200MT/s, NAND PHY CLOCK:%dMhz\n", freqMhz));
            break;
        }

        default:
            break;
    }

    return freqMhz;
}

//-----------------------------------------------------------------------------
/**
    @brief HW can max support four LDPC sheduler file to encode/decode the codes, LDPC scheduler
file shoud be down load to the HW memory before any other operation.

    @param[in]  None

    @return     Error code
**/
//-----------------------------------------------------------------------------
Error_t NandPhyInit(uint32_t ch, uint32_t powerOnMode, NandPhyClockFreq_t freqMhz)
{
    Error_t error = cEcNoError;
    uint32_t socVersion = HalApb_GetRevision();

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    error = HalNfid_EnableNandPhyAsyncMode(ch, 1);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    error = HalNfid_NandPhyWrldRstCfg(ch, 1);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    error = HalNfid_EnableNandPhyOutputDriver(ch, 0);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    error = HalNfid_NandPhySyncResetPhaseSel(ch, 2);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    HalCpu_DelayUsec(1);
    error = HalNfid_SetNandPhySyncResetPerCh(ch, 0);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    HalCpu_DelayUsec(1);
    error = HalNfid_SetNandPhySyncResetPerCh(ch, 1);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    error = HalNfid_SetNandPhySyncEnablePerCh(ch, 1);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    HalCpu_DelayUsec(1);
    error = HalNfid_SetNandPhySyncEnablePerCh(ch, 0);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    error = HalNfid_EnableNandPhyOutputDriver(ch, 1);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    error = HalNfid_EnDisableDllBypassPerCh(ch, 0);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    error = HalNfid_EnableDllTestModePerCh(ch, 0);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    if (socVersion > SOC_REV_A0)
    {
        error = HalNfid_ConfigureDllGainCtrl(ch, freqMhz);
        if (cEcNoError != error)
        {
            ASSERT(0);
        }
    }

    // error = HalNfid_SetFlashDllPerCh(ch, dllPhase0Val[ch], dllPhase1Val[ch]);
    error = HalNfid_SetFlashDllPerCh(ch, gNfidNandPhyInfo[ch].phsel0, gNfidNandPhyInfo[ch].phsel1);
    // D_PRINTF("dll:PH0|%d.PH1|%d\n", dllPhase0Val[ch], dllPhase1Val[ch]);
    // D_PRINTF("INFO:PH0|%d.PH1|%d\n", gNfidNandPhyInfo[ch].phsel0, gNfidNandPhyInfo[ch].phsel1);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    if (NAND_PHY_EXT_VDAC_USED)
    {
        error = HalNfid_ConfigNandPhyVdac(ch, 50);

        if (error != cEcNoError)
        {
            ASSERT(FALSE);
        }
    }
    else
    {
        error = HalNfid_ConfigNandPhyVdac(ch, 0);

        if (error != cEcNoError)
        {
            ASSERT(FALSE);
        }
    }

    error = HalNfid_DisableReComplement(ch, 0);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    if (powerOnMode < cNandPkgIfOnfiSdr)
    {
        error = HalNfid_ConfigDqDqsReceiverSetting(ch, 1, 1, 2, 0);

        if (error != cEcNoError)
        {
            ASSERT(FALSE);
        }
    }
    else
    {
        error = HalNfid_ConfigDqDqsReceiverSetting(ch, 0, 0, 2, 0); // NFID_DQ_VREF_SEL = 2(Default)

        if (error != cEcNoError)
        {
            ASSERT(FALSE);
        }

        error = HalNfid_ConfigWeReceiverSetting(ch, 1, 0);

        if (error != cEcNoError)
        {
            ASSERT(FALSE);
        }

        error = HalNfid_ConfigReReceiverSetting(ch, 0, 0);

        if (error != cEcNoError)
        {
            ASSERT(FALSE);
        }

        error = HalNfid_ConfigCmdReceiverSetting(ch, 1, 0); // NFID_C_VREF_SEL = 0(Default)

        if (error != cEcNoError)
        {
            ASSERT(FALSE);
        }
    }

    if (gNandCap == cNandCap_16T)
    {
        error = HalNfid_SetSocDrvPerCh(ch, 5);
        gNfidNandPhyInfo[ch].socDrv = 0x5;
    }
    else
        error = HalNfid_SetSocDrvPerCh(ch, gNfidNandPhyInfo[ch].socDrv);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    // error = HalNfid_SetZnrZprPerCh(ch, 0x15, 0x15);
    error = HalNfid_SetZnrZprPerCh(ch, gNfidNandPhyInfo[ch].zn, gNfidNandPhyInfo[ch].zp);
    // D_PRINTF("[0x15] ZN|0x%x.ZP|0x%x\n", gNfidNandPhyInfo[ch].zn, gNfidNandPhyInfo[ch].zp);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    // error = HalNfid_SetZpnOdtPerCh(ch, 6);
    error = HalNfid_SetZpnOdtPerCh(ch, gNfidNandPhyInfo[ch].zpnOdt);
    // D_PRINTF("[6] ZPNODT|0x%x\n", gNfidNandPhyInfo[ch].zpnOdt);

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    if (gNandCap == cNandCap_16T)
    {
        error = HalNfid_SetPhyOdtPerCh(ch, 0, 5, 0); // NFID_C_ODT_SEL = 0(Default), NFID_RE_ODT_SEL = 0(Default)
        gNfidNandPhyInfo[ch].dataOdt = 0x5;
    }
    else
        error = HalNfid_SetPhyOdtPerCh(ch, gNfidNandPhyInfo[ch].cmdOdt, gNfidNandPhyInfo[ch].dataOdt, gNfidNandPhyInfo[ch].reOdt); // NFID_C_ODT_SEL = 0(Default), NFID_RE_ODT_SEL = 0(Default)

    if (error != cEcNoError)
    {
        ASSERT(FALSE);
    }

    return error;
}

#if 0
Error_t FclLib_ManualIoSetFeature(const ManualIoAddress_t* pNandAddr, uint32_t cmd, uint32_t featureAddr, uint8_t const* pValue)
{
    uint32_t status = 0;
    uint32_t idx;

    ManualIoWriteCommand(pNandAddr, (cmd & 0xFF));

    if (cmd == NFID_MIO_SET_LUN_FEATURE)
    {
        ManualIoWriteAddress(pNandAddr, pNandAddr->lun);
    }

    ManualIoWriteAddress(pNandAddr, featureAddr);

    for (idx = 0; idx < sizeof(uint32_t); idx++)
    {
        ManualIoWriteData(pNandAddr, pValue[idx]);
    }

    HalCpu_DelayUsec(NFID_MIO_TFEAT);

    ManualIoNandReadStatus(pNandAddr, &status);
    ManualIoDisable(pNandAddr);

    return cEcNoError;
}

Error_t FclLib_ManualIoGetFeature(const ManualIoAddress_t* pNandAddr, uint32_t cmd, uint32_t featureAddr, uint8_t* pValue)
{
    uint32_t status = 0;
    uint32_t retData;
    uint32_t idx;

    ManualIoWriteCommand(pNandAddr, (cmd & 0xFF));

    if (cmd == NFID_MIO_GET_LUN_FEATURE)
    {
        ManualIoWriteAddress(pNandAddr, pNandAddr->lun);
    }
    ManualIoWriteAddress(pNandAddr, featureAddr);

    HalCpu_DelayUsec(NFID_MIO_TFEAT);

    // TODO: warm up cycle

    for (idx = 0; idx < sizeof(uint32_t); idx++)
    {
        ManualIoReadData(pNandAddr, &retData);
        pValue[idx] = (uint8_t)(retData);
    }

    ManualIoNandReadStatus(pNandAddr, &status);
    ManualIoDisable(pNandAddr);

    return cEcNoError;
}

DRAM_CODE Error_t FclLib_ManualIoZQCalibration(ManualIoAddress_t* pNandAddr, uint32_t cmd)
{
    Error_t  error  = cEcNoError;
    uint32_t status = 0;
    uint32_t retData;
    uint32_t idx;

    ManualIoWriteCommand(pNandAddr, (cmd & 0xFF));

    ManualIoWriteAddress(pNandAddr, pNandAddr->lun);

    HalCpu_DelayUsec(NFID_MIO_ZQCL);

    ManualIoNandReadStatus(pNandAddr, &status);
    ManualIoDisable(pNandAddr);

    // D_PRINTF("ch|0x%x ce|0x%x lun|0x%x status|0x%x\n", pNandAddr->channel, pNandAddr->ce, pNandAddr->lun,status);
    if ((status & B_0)) error = cEcError;  // Check Pass or Fail

    return error;
}
#endif

#if ((LOADER == DISABLE))
DRAM_CODE Error_t FclLib_ManualIoDefaultReadLevel_TLC(ManualIoAddress_t* pNandAddr, int8_t* pAReadLevelByDie)
{
    Error_t error = cEcNoError;
    uint32_t rowaddress, Address;
    uint16_t coladdress, die, idx;
    uint8_t ch, dev, lun, plane, prefix, index1;
    uint8_t pBuffer[4];
    uint32_t status = 0;
    uint32_t retData;
    int32_t TLC_ReadLevelParam[7] = {4, 4, 64, 128, 192, 256, 320};
    int32_t TLC_ReadLevelOffset[7] = {-47, -53, -53, -53, -53, -61, -69};
    int32_t TLC_ReadLevel[7]={0};

    ch  = pNandAddr->channel;
    dev = pNandAddr->ce;
    lun = pNandAddr->lun;
    ///From LEH_TO_DIE(L,E,H) (((L)<<gNfInfo.bitsChCe)|((E)<<gNfInfo.bitsCh)|(H)) but gNfInfo not setting///
    die = ( ((lun)<<(gFcl.nandPkgTopoInfo.chCntBits+gFcl.nandPkgTopoInfo.ceCntBits)) | ((dev)<<gFcl.nandPkgTopoInfo.chCntBits) | (ch) );

    //Paramemeter Setting Mode Entry
    ManualIoWriteCommand(pNandAddr, (0x5C & 0xFF));
    ManualIoWriteCommand(pNandAddr, (0xC5 & 0xFF));
    ManualIoWriteCommand(pNandAddr, (0xF0+(pNandAddr->lun)+1) );
    ManualIoWriteCommand(pNandAddr, (0x56 & 0xFF));
    ManualIoWriteAddress(pNandAddr, (0x00& 0xFF));
	ManualIoWritreDataTriggerbyWE(pNandAddr, 0x01);

    index1 = 0; //Only A state
    //for(index1 = 0; index1 < 7; index1++) //A~G level
    {
        //Initial Parameter Output

        Address = index1 + TESTMODE_S1_PARAM_BiCS5;
        ManualIoWriteCommand(pNandAddr, (0xF0+(pNandAddr->lun)+1) );
        ManualIoWriteCommand(pNandAddr, (0x56 & 0xFF));
        ManualIoWriteAddress(pNandAddr, (0x01& 0xFF));
		ManualIoWritreDataTriggerbyWE(pNandAddr, 0x36);
        ManualIoWriteCommand(pNandAddr, (0x00 & 0xFF));
        ManualIoWriteAddress(pNandAddr, (Address& 0xFF));
        ManualIoWriteCommand(pNandAddr, (0x5F & 0xFF));
        HalCpu_DelayUsec(2);

        for (idx = 0; idx <  2; idx++)
        {
            if ((idx%2) == 0)
            {
                ManualIoReadDataPinLow(pNandAddr, &retData);
            }
            else
            {
                ManualIoReadDataPinHigh(pNandAddr, &retData);
            }
            pBuffer[0]= (uint8_t)(retData);
        }

        TLC_ReadLevelParam[index1] += (int32_t)(pBuffer[0]);
        //A~G offset
        Address = index1 + TESTMODE_S1_OFFSET_BiCS5;
        ManualIoWriteCommand(pNandAddr, (0xF0+(pNandAddr->lun)+1) );
        ManualIoWriteCommand(pNandAddr, (0x56 & 0xFF));
        ManualIoWriteAddress(pNandAddr, (0x01& 0xFF));
		ManualIoWritreDataTriggerbyWE(pNandAddr, 0x36);
        ManualIoWriteCommand(pNandAddr, (0x00 & 0xFF));
        ManualIoWriteAddress(pNandAddr, (Address& 0xFF));
        ManualIoWriteCommand(pNandAddr, (0x5F & 0xFF));
        HalCpu_DelayUsec(2);

        for (idx = 0; idx <  2; idx++)
        {
            if ((idx%2) == 0)
            {
                ManualIoReadDataPinLow(pNandAddr, &retData);
            }
            else
            {
                ManualIoReadDataPinHigh(pNandAddr, &retData);
            }
            pBuffer[0]= (uint8_t)(retData & 0x3F);
        }
        TLC_ReadLevelOffset[index1] += (int32_t)(pBuffer[0]);
        TLC_ReadLevel[index1] = TLC_ReadLevelParam[index1] + TLC_ReadLevelOffset[index1];
        if (index1==0)
        {
            pAReadLevelByDie[die] = (int8_t)TLC_ReadLevel[index1];
        }
        //D_PRINTF("TLC_ReadLevel[%d]:%d pAReadLevelByDie[%d]:%d @0x%x\n",index1,TLC_ReadLevel[index1],die,pAReadLevelByDie[die],pAReadLevelByDie);
    }

    //Parameter Setting Mode Exit
    ManualIoWriteCommand(pNandAddr, (0xF0+(pNandAddr->lun)+1) );
    ManualIoWriteCommand(pNandAddr, (0x56 & 0xFF));
    ManualIoWriteAddress(pNandAddr, (0x01& 0xFF));
	ManualIoWritreDataTriggerbyWE(pNandAddr, 0x00);
    ManualIoWriteCommand(pNandAddr, (0xF0+(pNandAddr->lun)+1) );
    ManualIoWriteCommand(pNandAddr, (0x56 & 0xFF));
    ManualIoWriteAddress(pNandAddr, (0x00& 0xFF));
	ManualIoWritreDataTriggerbyWE(pNandAddr, 0x00);
    ManualIoWriteCommand(pNandAddr, (0xFF & 0xFF));
    HalCpu_DelayUsec(100);

    ManualIoDisable(pNandAddr);

    return cEcNoError;
}
#endif

Error_t ManualIoWriteCommand(const ManualIoAddress_t* pNandAddr, uint32_t cmd)
{
    NfidManualNandIoCtrl_t mIoCtrl;

    mIoCtrl.all         = 0;
    mIoCtrl.field.ME    = 1;
    mIoCtrl.field.CLE   = 1;
    mIoCtrl.field.ALE   = 0;
    mIoCtrl.field.WP    = 1;
    mIoCtrl.field.WE    = 0;
    mIoCtrl.field.DOE   = 0;
    mIoCtrl.field.RE    = 1;
    mIoCtrl.field.DQS   = 1;
    mIoCtrl.field.CE    = 0xFF & (~(1 << pNandAddr->ce));

    HalNfid_FillOneByteManualIoData(pNandAddr->channel, cmd);
    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    /// delay time (TODO: check the value)
    HalCpu_DelayUsec(NFID_MIO_TWP);

    mIoCtrl.field.WE = 1;
    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    mIoCtrl.field.CLE = 0;

    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    return cEcNoError;
}

Error_t ManualIoWriteAddress(const ManualIoAddress_t* pNandAddr, uint8_t address)
{
    NfidManualNandIoCtrl_t mIoCtrl;

    mIoCtrl.all         = 0;
    mIoCtrl.field.ME    = 1;
    mIoCtrl.field.CLE   = 0;
    mIoCtrl.field.ALE   = 1;
    mIoCtrl.field.WP    = 1;
    mIoCtrl.field.WE    = 0;
    mIoCtrl.field.DOE   = 0;
    mIoCtrl.field.RE    = 1;
    mIoCtrl.field.DQS   = 1;
    mIoCtrl.field.CE    = 0xFF & (~(1 << pNandAddr->ce));

    HalNfid_FillOneByteManualIoData(pNandAddr->channel, (uint32_t)(address));
    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    HalCpu_DelayUsec(NFID_MIO_TWP); ///< delay time

    mIoCtrl.field.WE = 1;
    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    mIoCtrl.field.ALE = 0;
    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    return cEcNoError;
}

Error_t ManualIoWriteData(const ManualIoAddress_t* pNandAddr, uint8_t data)
{
    NfidManualNandIoCtrl_t mIoCtrl;

    mIoCtrl.all = 0;
    HalNfid_FillOneByteManualIoData(pNandAddr->channel, (uint32_t)(data));

    mIoCtrl.field.ME    = 1;
    mIoCtrl.field.CLE   = 0;
    mIoCtrl.field.ALE   = 0;
    mIoCtrl.field.WP    = 0;
    mIoCtrl.field.WE    = 1;
    mIoCtrl.field.DOE   = 0;
    mIoCtrl.field.RE    = 3;
    mIoCtrl.field.DQS   = 3;
    mIoCtrl.field.CE    = 0xFF & (~(1 << pNandAddr->ce));

    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    HalCpu_DelayUsec(NFID_MIO_TWP);

    mIoCtrl.field.DQS   = 0;

    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    return cEcNoError;
}

Error_t ManualIoReadData(const ManualIoAddress_t* pNandAddr, uint32_t* pData)
{
    NfidManualNandIoCtrl_t mIoCtrl;

    mIoCtrl.all         = 0;

    mIoCtrl.field.ME    = 1;
    mIoCtrl.field.CLE   = 0;
    mIoCtrl.field.ALE   = 0;
    mIoCtrl.field.WP    = 1;
    mIoCtrl.field.WE    = 1;
    mIoCtrl.field.DOE   = 1;
    mIoCtrl.field.RE    = 2;
    mIoCtrl.field.DQS   = 2;
    mIoCtrl.field.CE    = 0xFF & (~(1 << pNandAddr->ce));

    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    mIoCtrl.field.RE = 1;

    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    HalCpu_DelayUsec(NFID_MIO_TRP);

    HalNfid_GetOneByteManualIoData(pNandAddr->channel, pData);

    return cEcNoError;
}

Error_t ManualIoNandReadStatus(const ManualIoAddress_t* pNandAddr, uint32_t* pStatus)
{
    do
    {  
        ManualIoWriteCommand(pNandAddr, NFID_MIO_READ_STATUS);
        HalNfid_FillOneByteManualIoData(pNandAddr->channel, 0);

        HalCpu_DelayUsec(NFID_MIO_TWHR);
        ManualIoReadData(pNandAddr, pStatus);
        ManualIoDisable(pNandAddr);
    }
    while ((*pStatus & 0x40) == 0); //DQ6

    return cEcNoError;
}

void ManualIoDisable(const ManualIoAddress_t* pNandAddr)
{
    NfidManualNandIoCtrl_t mIoCtrl;

    mIoCtrl.all         = 0;
    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);
}

Error_t ManualIoReadDataPinLow(const ManualIoAddress_t* pNandAddr, uint32_t* pData)
{
    NfidManualNandIoCtrl_t mIoCtrl;

    mIoCtrl.all         = 0;

    mIoCtrl.field.ME    = 1;
    mIoCtrl.field.CLE   = 0;
    mIoCtrl.field.ALE   = 0;
    mIoCtrl.field.WP    = 1;
    mIoCtrl.field.WE    = 1;
    mIoCtrl.field.DOE   = 1;
    mIoCtrl.field.RE    = 2;
    mIoCtrl.field.DQS   = 1;
    mIoCtrl.field.CE    = 0xFF & (~(1 << pNandAddr->ce));

    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    mIoCtrl.field.RE = 1;

    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    HalCpu_DelayUsec(NFID_MIO_TRP);

    HalNfid_GetOneByteManualIoData(pNandAddr->channel, pData);

    return cEcNoError;
}

Error_t ManualIoReadDataPinHigh(const ManualIoAddress_t* pNandAddr, uint32_t* pData)
{
    NfidManualNandIoCtrl_t mIoCtrl;

    mIoCtrl.all         = 0;

    mIoCtrl.field.ME    = 1;
    mIoCtrl.field.CLE   = 0;
    mIoCtrl.field.ALE   = 0;
    mIoCtrl.field.WP    = 1;
    mIoCtrl.field.WE    = 1;
    mIoCtrl.field.DOE   = 1;
    mIoCtrl.field.RE    = 1;
    mIoCtrl.field.DQS   = 1;
    mIoCtrl.field.CE    = 0xFF & (~(1 << pNandAddr->ce));

    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    mIoCtrl.field.RE = 2;

    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    HalCpu_DelayUsec(NFID_MIO_TRP);

    HalNfid_GetOneByteManualIoData(pNandAddr->channel, pData);

    return cEcNoError;
}

Error_t ManualIoWriteDataPinLow(ManualIoAddress_t* pNandAddr, uint8_t data)
{
    NfidManualNandIoCtrl_t mIoCtrl;

    mIoCtrl.all = 0;
    HalNfid_FillOneByteManualIoData(pNandAddr->channel, (uint32_t)(data));

    mIoCtrl.field.ME    = 1;
    mIoCtrl.field.CLE   = 0;
    mIoCtrl.field.ALE   = 0;
    mIoCtrl.field.WP    = 1;
    mIoCtrl.field.WE    = 0;
    mIoCtrl.field.DOE   = 0;
    mIoCtrl.field.RE    = 1;
    //mIoCtrl.field.DQS   = 2;
    mIoCtrl.field.DQS   = 0;
    mIoCtrl.field.CE    = 0xFF & (~(1 << pNandAddr->ce));

    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);
    HalCpu_DelayUsec(NFID_MIO_TWP);
    //mIoCtrl.field.DQS	= 1;
    mIoCtrl.field.WE    = 1;
    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    return cEcNoError;

}

Error_t ManualIoWritreDataTriggerbyWE(const ManualIoAddress_t* pNandAddr, uint32_t cmd)
{
    NfidManualNandIoCtrl_t mIoCtrl;

    mIoCtrl.all         = 0;
    mIoCtrl.field.ME    = 1;
    mIoCtrl.field.CLE   = 0;
    mIoCtrl.field.ALE   = 0;
    mIoCtrl.field.WP    = 1;
    mIoCtrl.field.WE    = 0;
    mIoCtrl.field.DOE   = 0;
    mIoCtrl.field.RE    = 1;
    mIoCtrl.field.DQS   = 1;
    mIoCtrl.field.CE    = 0xFF & (~(1 << pNandAddr->ce));

    HalNfid_FillOneByteManualIoData(pNandAddr->channel, cmd);
    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    /// delay time (TODO: check the value)
    HalCpu_DelayUsec(NFID_MIO_TWP);

    mIoCtrl.field.WE = 1;
    HalNfid_ConfigManualIoCtrl(pNandAddr->channel, mIoCtrl);

    return cEcNoError;
}

#if 0
Error_t ManualIoNandReadStatus_71h(const ManualIoAddress_t* pNandAddr, uint32_t* pStatus)
{
    ManualIoWriteCommand(pNandAddr, 0x71);
    HalNfid_FillOneByteManualIoData(pNandAddr->channel, 0);

    HalCpu_DelayUsec(1);
    ManualIoReadData(pNandAddr, pStatus);
    ManualIoDisable(pNandAddr);

    return cEcNoError;
}
#endif

#if 0
Error_t Pkg_UROM_Read_ChipID(ManualIoAddress_t* pNandAddr,uint8_t*bufaddr)
{
    Error_t error = cEcNoError;
    uint32_t retData;
	uint16_t coladdress = 0x0000;
	uint16_t idx;
	uint8_t  Rstcmd = 0xFF;

//...............ManualIO Reset..........................
	ManualIoWriteCommand(pNandAddr, Rstcmd);
	HalCpu_DelayUsec(200);
    
#if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
if (gNfInfo.numCe == 4)//For 16T need to reverse DQ
{
//...............Test Mode Entry..........................

    ManualIoWriteCommand(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x61 : ReverseDq(0x61));
	ManualIoWriteCommand(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x40 : ReverseDq(0x40));
	ManualIoWriteCommand(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x8F : ReverseDq(0x8F));

	ManualIoWriteCommand(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x55 : ReverseDq(0x55));
	ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x00 : ReverseDq(0x00));
	ManualIoWritreDataTriggerbyWE(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x01 : ReverseDq(0x01));

//...............Read UROM1 ChipID......................
	ManualIoWriteCommand(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x5A : ReverseDq(0x5A));
	ManualIoWriteCommand(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0xBE : ReverseDq(0xBE));

	ManualIoWriteCommand(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x00 : ReverseDq(0x00));
	ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x00 : ReverseDq(0x00));
	ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x00 : ReverseDq(0x00));
	ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x36 : ReverseDq(0x36));
	ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x02 : ReverseDq(0x02));

    if(pNandAddr->lun == 0)
    {
        ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x00 : ReverseDq(0x00));
    }
    else if(pNandAddr->lun == 1)
    {
        ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x20 : ReverseDq(0x20));
    }
    else if(pNandAddr->lun == 2)
    {
        ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x40 : ReverseDq(0x40));
    }
    else if(pNandAddr->lun == 3)
    {
        ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x60 : ReverseDq(0x60));
    }

	ManualIoWriteCommand(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x30 : ReverseDq(0x30));
	HalCpu_DelayUsec(200);

	ManualIoWriteCommand(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x05 : ReverseDq(0x05));
	ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? coladdress : ReverseDq(coladdress));
    ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? coladdress >> 8 : ReverseDq(coladdress >> 8));
	ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x36 : ReverseDq(0x36));
	ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x02 : ReverseDq(0x02));
    if(pNandAddr->lun == 0)
    {
        ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x00 : ReverseDq(0x00));
    }
    else if(pNandAddr->lun == 1)
    {
        ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x20 : ReverseDq(0x20));
    }
    else if(pNandAddr->lun == 2)
    {
        ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x40 : ReverseDq(0x40));
    }
    else if(pNandAddr->lun == 3)
    {
        ManualIoWriteAddress(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0x60 : ReverseDq(0x60));
    }
    ManualIoWriteCommand(pNandAddr,((pNandAddr->ce & 0x01) == 0)? 0xE0 : ReverseDq(0xE0)); 
}
else
{
//...............Test Mode Entry..........................

    ManualIoWriteCommand(pNandAddr,0x61);
	ManualIoWriteCommand(pNandAddr,0x40);
	ManualIoWriteCommand(pNandAddr,0x8F);

	ManualIoWriteCommand(pNandAddr,0x55);
	ManualIoWriteAddress(pNandAddr,0x00);
	ManualIoWritreDataTriggerbyWE(pNandAddr,0x01);

//...............Read UROM1 ChipID......................
	ManualIoWriteCommand(pNandAddr,0x5A);
	ManualIoWriteCommand(pNandAddr,0xBE);

	ManualIoWriteCommand(pNandAddr,0x00);
	ManualIoWriteAddress(pNandAddr,0x00);
	ManualIoWriteAddress(pNandAddr,0x00);
	ManualIoWriteAddress(pNandAddr,0x36);
	ManualIoWriteAddress(pNandAddr,0x02);

    if(pNandAddr->lun == 0)
    {
        ManualIoWriteAddress(pNandAddr,0x00);
    }
    else if(pNandAddr->lun == 1)
    {
        ManualIoWriteAddress(pNandAddr,0x20);
    }
    else if(pNandAddr->lun == 2)
    {
        ManualIoWriteAddress(pNandAddr,0x40);
    }
    else if(pNandAddr->lun == 3)
    {
        ManualIoWriteAddress(pNandAddr,0x60);
    }

	ManualIoWriteCommand(pNandAddr,0x30);
	HalCpu_DelayUsec(200);

	ManualIoWriteCommand(pNandAddr,0x05);
	ManualIoWriteAddress(pNandAddr,coladdress);
    ManualIoWriteAddress(pNandAddr,coladdress >> 8);
	ManualIoWriteAddress(pNandAddr,0x36);
	ManualIoWriteAddress(pNandAddr,0x02);
    if(pNandAddr->lun == 0)
    {
        ManualIoWriteAddress(pNandAddr,0x00);
    }
    else if(pNandAddr->lun == 1)
    {
        ManualIoWriteAddress(pNandAddr,0x20);
    }
    else if(pNandAddr->lun == 2)
    {
        ManualIoWriteAddress(pNandAddr,0x40);
    }
    else if(pNandAddr->lun == 3)
    {
        ManualIoWriteAddress(pNandAddr,0x60);
    }  
    ManualIoWriteCommand(pNandAddr,0xE0);  
}

#else
//...............Test Mode Entry..........................
	ManualIoWriteCommand(pNandAddr,0x17);
	ManualIoWriteCommand(pNandAddr,0x8F);
	ManualIoWriteCommand(pNandAddr,0xD6);

    if(pNandAddr->ce == 0)
    {
        ManualIoWriteCommand(pNandAddr,0xF0);
    }
    else
    {
        ManualIoWriteCommand(pNandAddr,0xF1);
    }

	ManualIoWriteCommand(pNandAddr,0x56);
	ManualIoWriteAddress(pNandAddr,0xFF);
	ManualIoWritreDataTriggerbyWE(pNandAddr,0x00);

    if(pNandAddr->ce == 0)
    {
        ManualIoWriteCommand(pNandAddr,0xF0);
    }
    else
    {
        ManualIoWriteCommand(pNandAddr,0xF1);
    }

	ManualIoWriteCommand(pNandAddr,0x56);
	ManualIoWriteAddress(pNandAddr,0x00);
	ManualIoWritreDataTriggerbyWE(pNandAddr,0x01);
//...............Read UROM1 ChipID......................
	ManualIoWriteCommand(pNandAddr,0x5A);
	ManualIoWriteCommand(pNandAddr,0xBE);

	ManualIoWriteCommand(pNandAddr,0x00);
	ManualIoWriteAddress(pNandAddr,0x00);
	ManualIoWriteAddress(pNandAddr,0x00);
	ManualIoWriteAddress(pNandAddr,0x6A);
	ManualIoWriteAddress(pNandAddr,0x08);

    if(pNandAddr->lun == 0)
    {
        ManualIoWriteAddress(pNandAddr,0x00);
    }
    else if(pNandAddr->lun == 1)
    {
        ManualIoWriteAddress(pNandAddr,0x80);
    }

	ManualIoWriteAddress(pNandAddr,0x00);
	ManualIoWriteCommand(pNandAddr,0x30);
	HalCpu_DelayUsec(200);

	ManualIoWriteCommand(pNandAddr,0x05);
	ManualIoWriteAddress(pNandAddr,coladdress);
	ManualIoWriteAddress(pNandAddr,coladdress>>8);
	ManualIoWriteAddress(pNandAddr,0x6A);
	ManualIoWriteAddress(pNandAddr,0x08);
    if(pNandAddr->lun == 0)
    {
        ManualIoWriteAddress(pNandAddr,0x00);
    }
    else if(pNandAddr->lun == 1)
    {
        ManualIoWriteAddress(pNandAddr,0x80);
    }
	ManualIoWriteAddress(pNandAddr,0x00);
#endif
	
	HalCpu_DelayUsec(50);
	// D_PRINTF("UROM1 Read ChipID =\n");
    for (idx = 0; idx <  500; idx++)
    {
        if ((idx % 16)==0) D_PRINTF("\n");


        if ((idx%2) == 0)
            ManualIoReadDataPinLow(pNandAddr, &retData);
        else
            ManualIoReadDataPinHigh(pNandAddr, &retData);

        D_PRINTF("%2x   ", retData);
        *(bufaddr+idx) = retData;
    }
    D_PRINTF("\n\n");
//...............ManualIO Reset..........................
	ManualIoWriteCommand(pNandAddr,Rstcmd);
	HalCpu_DelayUsec(200);
    ManualIoDisable(pNandAddr);
    // if(((*(bufaddr+0)) == 0xFF)&&((*(bufaddr+1)) == 0xFF)&&((*(bufaddr+2)) == 0xFF))return cEcError;

    return cEcNoError;
}


DRAM_CODE Error_t Pkg_Defective_BBCheck(ManualIoAddress_t* pNandAddr, uint32_t lun, uint32_t plane)
{
    Error_t error = cEcNoError;
    uint32_t Rstcmd = 0xFF, block=0x14, wl=0x0;
    uint32_t rowaddress, status = 0, count = 0;
    uint16_t coladdress = 0x00;

    rowaddress = (lun << NAND_LUN_LSB) | (block << NAND_BLOCK_LSB) | (plane << NAND_PLANE_LSB) | wl;
//  Reset
    // ManualIoWriteCommand(pNandAddr, (Rstcmd & 0xFF));
	// HalCpu_DelayUsec(200);
#if 1
//  Test Mode Entry
    ManualIoWriteCommand(pNandAddr, (Rstcmd & 0xFF));
    HalCpu_DelayUsec(200);
//  Test Mode Entry
    ManualIoWriteCommand(pNandAddr, (0x61 & 0xFF));
    ManualIoWriteCommand(pNandAddr, (0x40 & 0xFF));
    ManualIoWriteCommand(pNandAddr, (0x8F & 0xFF));
    // seq mode to here, OK
    ManualIoWriteCommand(pNandAddr, (0x55 & 0xFF));
    ManualIoWriteAddress(pNandAddr, 0xFF& 0xFF);
    ManualIoWritreDataTriggerbyWE(pNandAddr, 0x00);

    ManualIoWriteCommand(pNandAddr, (0x55 & 0xFF));
    ManualIoWriteAddress(pNandAddr, 0x00& 0xFF);
    ManualIoWritreDataTriggerbyWE(pNandAddr, 0x01);
//  Defective Bad Block Check
    ManualIoWriteCommand(pNandAddr, (0x55 & 0xFF));
    ManualIoWriteAddress(pNandAddr, 0x01& 0xFF);
    ManualIoWritreDataTriggerbyWE(pNandAddr, 0x00);

    ManualIoWriteCommand(pNandAddr, (0xBB & 0xFF));
	HalCpu_DelayUsec(200);
    ManualIoWriteCommand(pNandAddr, (0x2A & 0xFF));

    ManualIoWriteCommand(pNandAddr, (0x55 & 0xFF));
    ManualIoWriteAddress(pNandAddr, 0x01& 0xFF);
	ManualIoWritreDataTriggerbyWE(pNandAddr, 0x18);

    D_PRINTF("Direct Mode");

	ManualIoWriteCommand(pNandAddr, 0x00);
	ManualIoWriteAddress(pNandAddr, coladdress & 0xFF);
	ManualIoWriteAddress(pNandAddr, (coladdress >> 8) & 0xFF);
    ManualIoWriteAddress(pNandAddr, rowaddress & 0xFF);
	ManualIoWriteAddress(pNandAddr, (rowaddress >> 8) & 0xFF);
	ManualIoWriteAddress(pNandAddr, (rowaddress >> 16) & 0xFF);
	HalCpu_DelayUsec(20000);
#endif
#if 1
    D_PRINTF("Direct Mode");
    for (block = 0;block < gNfInfo.numBlockLogical;block++){
        ManualIoWriteCommand(pNandAddr, (0xBB & 0xFF));
	    ManualIoNandReadStatus_71h(pNandAddr, &status);
        if (status != 0xE0){
            D_PRINTF("CH : %d CE : %d LUN : %d Plane : %d BLK : %d Status : %2x \n ", pNandAddr->channel, pNandAddr->ce, lun, plane, block,status);
        }
    }
#endif
    // D_PRINTF("Direct Mode End !!");
    ManualIoWriteCommand(pNandAddr, (Rstcmd & 0xFF));
	HalCpu_DelayUsec(200);
    return cEcNoError;
}

uint8_t ReverseDq(uint8_t data) // Reverse for one Byte
{
    data = (data << 4) | (data >> 4);
    data = ((data << 2) & 0xcc) | ((data >> 2) & 0x33);
    data = ((data << 1) & 0xaa) | ((data >> 1) & 0x55);

    return data;
}
#endif

#if (LOADER == DISABLE) && (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
//----------------------0-255 each number 1's CNT-----------------//

U16 CountOne[256] = {0,1,1,2,1,2,2,3,1,2,2,3,2,3,3,4,1,2,2,3,2,3,3,4,2,3,3,4,3,4,4,5,
1,2,2,3,2,3,3,4,2,3,3,4,3,4,4,5,2,3,3,4,3,4,4,5,3,4,4,5,4,5,5,6,1,2,2,3,2,3,3,4,2,
3,3,4,3,4,4,5,2,3,3,4,3,4,4,5,3,4,4,5,4,5,5,6,2,3,3,4,3,4,4,5,3,4,4,5,4,5,5,6,3,4,4,5,4
,5,5,6,4,5,5,6,5,6,6,7,1,2,2,3,2,3,3,4,2,3,3,4,3,4,4,5,2,3,3,4,3,4,4,5,3,4,4,5,4,5,5,6,2,3,3,4,3
,4,4,5,3,4,4,5,4,5,5,6,3,4,4,5,4,5,5,6,4,5,5,6,5,6,6,7,2,3,3,4,3,4,4,5,3,4,4,5,4,5,5,6,3,4,
4,5,4,5,5,6,4,5,5,6,5,6,6,7,3,4,4,5,4,5,5,6,4,5,5,6,5,6,6,7,4,5,5,6,5,6,6,7,5,6,6,7,6,7,7,8};

//---------------------------------------//
Error_t Pkg_PreCondition_Data(ManualIoAddress_t* pNandAddr, uint32_t InitialReadLevel0, uint32_t InitialReadLevel1, uint32_t StepUpValue)
{
    ManualIoWriteCommand(pNandAddr, 0x55);
    ManualIoWriteAddress(pNandAddr, 0x03);
    ManualIoWritreDataTriggerbyWE(pNandAddr, InitialReadLevel0);
    ManualIoWriteCommand(pNandAddr, 0x55);
    ManualIoWriteAddress(pNandAddr, 0x04);
    ManualIoWritreDataTriggerbyWE(pNandAddr, InitialReadLevel1);
    ManualIoWriteCommand(pNandAddr, 0x55);
    ManualIoWriteAddress(pNandAddr, 0x05);
    ManualIoWritreDataTriggerbyWE(pNandAddr, StepUpValue);
	
	return cEcNoError;
}
//--------Nand Block Diagnosis-----------//
DRAM_CODE Error_t Pkg_DistributionRead(ManualIoAddress_t* pNandAddr, uint32_t plane, uint32_t block, uint32_t wl, uint32_t attribute)
{
    Error_t error = cEcNoError;

    TimerTick_t tick;
    TimerTick_t ioTransferTime;

    uint32_t rowaddress, retData=0, DAC, oneofnumber, MaxDAC;
    uint16_t coladdress=0, page, idx;
	uint8_t pBuffer[4], StepUpValue, addr, xlcMode, debugMode, dumpAllInfo;
	uint32_t status = 0;
	MaxDAC = 552;
	StepUpValue = 0x04; //0x04 0x01

    xlcMode     = (attribute & BIT(0))   ? cSlcMode : cNonSlcMode;
    dumpAllInfo = (attribute & BIT(15))  ? 1 : 0;
    debugMode   = (attribute & BIT(19))  ? 1 : 0;

    // rowaddress = ((pNandAddr->lun) << NAND_LUN_LSB) | (block << NAND_BLOCK_LSB) | (plane << NAND_PLANE_LSB) | wl;
	Debug_Log(cLogMedia, cLogDebug, ("[R] ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X wl:0x%X attributes:%xh\n", pNandAddr->channel, pNandAddr->ce, pNandAddr->lun, plane, block, wl, attribute));

    if(xlcMode == cSlcMode) Debug_Log(cLogMedia, cLogInfo, ("Block Diagnosis SLC Mode\n"));

    tick    = HalTimer_ReadGlobalTimerTick();

    if(dumpAllInfo)
    {
        if (wl != 0)
        {
           D_PRINTF("wl must be start from 0! Current wl|%d \n", wl);
           return error;
        }

        D_PRINTF("wl|%d Start! \n", wl);
        for (uint16_t wIdx = wl;wIdx < gNfInfo.numWl;wIdx++ ) ///< gNfInfo.numWl
        {
            rowaddress = ((pNandAddr->lun) << NAND_LUN_LSB) | (block << NAND_BLOCK_LSB) | (plane << NAND_PLANE_LSB) | wl;
            //Pre-condition
            ManualIoWriteCommand(pNandAddr, 0x5C);
            ManualIoWriteCommand(pNandAddr, 0xC5);
            Pkg_PreCondition_Data(pNandAddr, 0x00, 0x00, StepUpValue);

            //Command Sequence
            ManualIoWriteCommand(pNandAddr, 0xBC);
            if(xlcMode == cSlcMode) ManualIoWriteCommand(pNandAddr, 0xA2);
            ManualIoWriteCommand(pNandAddr, 0x00);
            ManualIoWriteAddress(pNandAddr, coladdress & 0xFF);
            ManualIoWriteAddress(pNandAddr, (coladdress >> 8) & 0xFF);
            ManualIoWriteAddress(pNandAddr, rowaddress & 0xFF);
            ManualIoWriteAddress(pNandAddr, (rowaddress >> 8) & 0xFF);
            ManualIoWriteAddress(pNandAddr, (rowaddress >> 16) & 0xFF);
            ManualIoWriteCommand(pNandAddr, 0xAE);
            ManualIoNandReadStatus(pNandAddr, &status);

            for (DAC=0; DAC<(MaxDAC/StepUpValue);DAC++) //StepUpValue: 4, for loop: 0~138 ;StepUpValue: 1, for loop: 0~522
            {
                if(xlcMode == cSlcMode) ManualIoWriteCommand(pNandAddr, 0xA2);
                ManualIoWriteCommand(pNandAddr, 0x3D);
                ManualIoNandReadStatus(pNandAddr, &status);
                ManualIoWriteCommand(pNandAddr, 0x05);
                ManualIoWriteAddress(pNandAddr, coladdress & 0xFF);
                ManualIoWriteAddress(pNandAddr, (coladdress >> 8) & 0xFF);
                ManualIoWriteAddress(pNandAddr, rowaddress & 0xFF);
                ManualIoWriteAddress(pNandAddr, (rowaddress >> 8) & 0xFF);
                ManualIoWriteAddress(pNandAddr, (rowaddress >> 16) & 0xFF);
                ManualIoWriteCommand(pNandAddr, 0xE0);

                //DataOut -> Accumulate 1's number
                oneofnumber = 0;
                for (idx = 0; idx < (NAND_PAGE_SIZE); idx++)
                {
                    if ((idx%2) == 0)
                    {
                        ManualIoReadDataPinLow(pNandAddr, &retData);
                    }
                    else
                    {
                        ManualIoReadDataPinHigh(pNandAddr, &retData);
                    }
                    oneofnumber += CountOne[(uint8_t)(retData)];
                }
                // D_PRINTF("%d\n", oneofnumber);

                #if (LOADER == DISABLE)
                gNandAnalysis->wl.dac[DAC] = oneofnumber;
                #endif
            }
            ManualIoWriteCommand(pNandAddr, 0xFF);
            ManualIoNandReadStatus(pNandAddr, &status);

            //Pre-Condition Reset
            ManualIoWriteCommand(pNandAddr, 0x5C);
            ManualIoWriteCommand(pNandAddr, 0xC5);
            Pkg_PreCondition_Data(pNandAddr, 0x00, 0x00, 0x00);
            ManualIoWriteCommand(pNandAddr, 0xFF);
            ManualIoNandReadStatus(pNandAddr, &status);

            ManualIoDisable(pNandAddr);

            D_PRINTF("wl%d Done! \n", wl);
            if( wl <gNfInfo.numWl-1)
            {
                wl++;
            }
        }
    }
    else
    {
        rowaddress = ((pNandAddr->lun) << NAND_LUN_LSB) | (block << NAND_BLOCK_LSB) | (plane << NAND_PLANE_LSB) | wl;
        //Pre-condition
        ManualIoWriteCommand(pNandAddr, 0x5C);
        ManualIoWriteCommand(pNandAddr, 0xC5);
        Pkg_PreCondition_Data(pNandAddr, 0x00, 0x00, StepUpValue);

        //Command Sequence
        ManualIoWriteCommand(pNandAddr, 0xBC);
        if(xlcMode == cSlcMode) ManualIoWriteCommand(pNandAddr, 0xA2);
        ManualIoWriteCommand(pNandAddr, 0x00);
        ManualIoWriteAddress(pNandAddr, coladdress & 0xFF);
        ManualIoWriteAddress(pNandAddr, (coladdress >> 8) & 0xFF);
        ManualIoWriteAddress(pNandAddr, rowaddress & 0xFF);
        ManualIoWriteAddress(pNandAddr, (rowaddress >> 8) & 0xFF);
        ManualIoWriteAddress(pNandAddr, (rowaddress >> 16) & 0xFF);
        ManualIoWriteCommand(pNandAddr, 0xAE);
        ManualIoNandReadStatus(pNandAddr, &status);

        for (DAC=0; DAC<(MaxDAC/StepUpValue);DAC++) //StepUpValue: 4, for loop: 0~138 ;StepUpValue: 1, for loop: 0~522
        {
            if(xlcMode == cSlcMode) ManualIoWriteCommand(pNandAddr, 0xA2);
            ManualIoWriteCommand(pNandAddr, 0x3D);
            ManualIoNandReadStatus(pNandAddr, &status);
            ManualIoWriteCommand(pNandAddr, 0x05);
            ManualIoWriteAddress(pNandAddr, coladdress & 0xFF);
            ManualIoWriteAddress(pNandAddr, (coladdress >> 8) & 0xFF);
            ManualIoWriteAddress(pNandAddr, rowaddress & 0xFF);
            ManualIoWriteAddress(pNandAddr, (rowaddress >> 8) & 0xFF);
            ManualIoWriteAddress(pNandAddr, (rowaddress >> 16) & 0xFF);
            ManualIoWriteCommand(pNandAddr, 0xE0);

            //DataOut -> Accumulate 1's number
            oneofnumber = 0;
            for (idx = 0; idx < (NAND_PAGE_SIZE); idx++)
            {
                if ((idx%2) == 0)
                {
                    ManualIoReadDataPinLow(pNandAddr, &retData);
                }
                else
                {
                    ManualIoReadDataPinHigh(pNandAddr, &retData);
                }
                oneofnumber += CountOne[(uint8_t)(retData)];
            }
            // D_PRINTF("%d\n", oneofnumber);

            #if (LOADER == DISABLE)
            gNandAnalysis->wl.dac[DAC] = oneofnumber;
            #endif
        }
        ManualIoWriteCommand(pNandAddr, 0xFF);
        ManualIoNandReadStatus(pNandAddr, &status);

        //Pre-Condition Reset
        ManualIoWriteCommand(pNandAddr, 0x5C);
        ManualIoWriteCommand(pNandAddr, 0xC5);
        Pkg_PreCondition_Data(pNandAddr, 0x00, 0x00, 0x00);
        ManualIoWriteCommand(pNandAddr, 0xFF);
        ManualIoNandReadStatus(pNandAddr, &status);

        ManualIoDisable(pNandAddr);
        D_PRINTF("wl|%d Done! \n", wl);
    }

    ioTransferTime = HalTimer_GetElapsedTimeUsec(tick);
    Debug_Log(cLogMedia, cLogInfo, ("DistributionRead ioTransferTime=%d%d(usec)\n", U64_TO_U32_H(ioTransferTime), U64_TO_U32_L(ioTransferTime)));

    #if (LOADER == DISABLE)
    if (debugMode)
    {
        for(uint16_t i =0;i<(MaxDAC/StepUpValue);i++)
        {
            D_PRINTF("%d\n", gNandAnalysis->wl.dac[i]);
        }
    }
    #endif

    return error;
}

//--------Nand Column Diagnosis-----------//
DRAM_CODE Error_t Pkg_Column_Diagnosis(ManualIoAddress_t* pNandAddr, uint32_t plane, uint32_t block, uint32_t wl, uint32_t attribute, uint32_t dacVal)
{
    Error_t error = cEcNoError;
    TimerTick_t tick;
    TimerTick_t ioTransferTime;

    uint32_t oneofnumber;
    uint32_t rowaddress, retData=0, DAC, MaxDAC;
    uint16_t coladdress=0, page, idx, Rstcmd = 0xFF;
	uint8_t pBuffer[4], addr, xlcMode, debugMode, dumpAllInfo;
	uint32_t status = 0, DataOutByteSize;
	DataOutByteSize = 18960;
	MaxDAC = 552;
    rowaddress = ((pNandAddr->lun) << NAND_LUN_LSB) | (block << NAND_BLOCK_LSB) | (plane << NAND_PLANE_LSB) | wl;
    Debug_Log(cLogMedia, cLogDebug, ("[R] ch:0x%X ce:0x%X lun:0x%X plane:0x%X block:0x%X wl:0x%X attribute:%Xh\n", pNandAddr->channel, pNandAddr->ce, pNandAddr->lun, plane, block, wl, attribute));

    xlcMode     = (attribute & BIT(0))   ? cSlcMode : cNonSlcMode;
    dumpAllInfo = (attribute & BIT(15))  ? 1 : 0;
    debugMode   = (attribute & BIT(19))  ? 1 : 0;

    if(xlcMode == cSlcMode) D_PRINTF("Column Diagnosis SLC Mode \n");

    tick    = HalTimer_ReadGlobalTimerTick();

    DAC = dacVal;
    //Test Mode Entry
    ManualIoWriteCommand(pNandAddr, (0xF0+(pNandAddr->lun)+1));
    ManualIoWriteCommand(pNandAddr, 0x5C);
    ManualIoWriteCommand(pNandAddr, 0xC5);
    ManualIoWriteCommand(pNandAddr, 0x4C);

    Pkg_PreCondition_Data(pNandAddr, (DAC & 0xFF), ((DAC >> 8) & 0x03), 0x00);  //0~552 DAC

    //Command Sequence
    ManualIoWriteCommand(pNandAddr, 0xBC);
    if(xlcMode == cSlcMode) ManualIoWriteCommand(pNandAddr, 0xA2);
    ManualIoWriteCommand(pNandAddr, 0x00);
    ManualIoWriteAddress(pNandAddr, coladdress & 0xFF);
    ManualIoWriteAddress(pNandAddr, (coladdress >> 8) & 0xFF);
    ManualIoWriteAddress(pNandAddr, rowaddress & 0xFF);
    ManualIoWriteAddress(pNandAddr, (rowaddress >> 8) & 0xFF);
    ManualIoWriteAddress(pNandAddr, (rowaddress >> 16) & 0xFF);
    ManualIoWriteCommand(pNandAddr, 0xAE);
    ManualIoNandReadStatus(pNandAddr, &status);
        
    if(xlcMode == cSlcMode) ManualIoWriteCommand(pNandAddr, 0xA2);
    ManualIoWriteCommand(pNandAddr, 0x3D);
    ManualIoNandReadStatus(pNandAddr, &status);
    ManualIoWriteCommand(pNandAddr, 0x05);
    ManualIoWriteAddress(pNandAddr, coladdress & 0xFF);
    ManualIoWriteAddress(pNandAddr, (coladdress >> 8) & 0xFF);
    ManualIoWriteAddress(pNandAddr, rowaddress & 0xFF);
    ManualIoWriteAddress(pNandAddr, (rowaddress >> 8) & 0xFF);
    ManualIoWriteAddress(pNandAddr, (rowaddress >> 16) & 0xFF);
    ManualIoWriteCommand(pNandAddr, 0xE0);
    HalCpu_DelayUsec(1);

    //DataOut
    oneofnumber = 0;
    for (idx = 0; idx <  DataOutByteSize; idx++)
    {
        if ((idx%2) == 0)
        {
            ManualIoReadDataPinLow(pNandAddr, &retData);
        }
        else 
        {
            ManualIoReadDataPinHigh(pNandAddr, &retData);
        }
        // D_PRINTF("%2x ",(uint8_t)(retData));
        // if ((idx % 16)==15) D_PRINTF("\n");

        #if (LOADER == DISABLE)
        gNandAnalysis->dac.value[idx] = (uint8_t)(retData);
        #endif
        oneofnumber += CountOne[(uint8_t)(retData)];
    }
    D_PRINTF("countOne = %d\n", oneofnumber);
    //PreCondition Reset
    Pkg_PreCondition_Data(pNandAddr, 0x00, 0x00, 0x00);
    ManualIoWriteCommand(pNandAddr, (Rstcmd & 0xFF));
    ManualIoNandReadStatus(pNandAddr, &status);
    Debug_Log(cLogMedia, cLogInfo,("wl|%d DAC|%d Done!\n", wl, DAC));

    ManualIoDisable(pNandAddr);

    ioTransferTime = HalTimer_GetElapsedTimeUsec(tick);
    Debug_Log(cLogMedia, cLogInfo, ("Column_Diagnosis ioTransferTime=%d%d(usec)\n", U64_TO_U32_H(ioTransferTime), U64_TO_U32_L(ioTransferTime)));

    #if (LOADER == DISABLE) && (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
    if(debugMode)
    {
        D_PRINTF("Specific DAC|%d\n", dacVal);
        for (idx = 0; idx <  DataOutByteSize; idx++)
        {
            D_PRINTF("%2x ", gNandAnalysis->dac.value[idx]);
            if ((idx % 16)==15) D_PRINTF("\n");
        }
    }
    #endif

    return error;
}
#endif

