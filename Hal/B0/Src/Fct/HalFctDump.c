//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file HalFctDump.c
*
* <FCT control API codes>
*
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "HalFctDump.h"
#include "HalEcu.h"
#include "HalDsm.h"
#include "HalFlc.h"
#include "HalNfid.h"
#include "HalBds.h"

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
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Function Proto-type Without Header Include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the FCT inforamtion.
    for example : dump the ECU bus monitor
      HalFct_DumpFctInfo(Debug_Printf, cDumpEcu, cEcuDumpBusMonitor)

    @param[in] printf           stand for that the 'printf' function will be input as an input parameter
    @param[in] module           Module to Dump
                                BIT(0):dump dsm
                                BIT(1):dump ecu
                                BIT(2):dump flc
                                BIT(3):dump nfid
                                BIT(4):dump bds
                                BIT(5):dump FCT top
    @param[in] dumpFlag         Each Bit of this value stands for different meaning for different modules
                                DsmDumpType_t
                                EcuDumpType_t
                                NfidDumpType_t
                                BdsDumpType_t
    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalFct_DumpFctInfo(FctPrintf_t printf, FctDumpModuleType_t module, uint32_t dumpFlag)
{
    FctDumpModuleType_t moduleType = cDumpDsm;

    for(uint32_t i = 0; i < AMOUNT_OF_FCT_MODE_TYPE; i++)
    {
        moduleType = (FctDumpModuleType_t)(module&BIT(i));
        switch (moduleType)
        {
            case cDumpDsm:
                HalDsm_DumpInfo(printf, dumpFlag);
                break;
            case cDumpEcu:
                HalEcu_DumpInfo(printf, dumpFlag);
                break;
            case cDumpFlc:
                HalFlc_DumpInfo(printf);
                break;
            case cDumpNfid:
                HalNfid_DumpInfo(printf, dumpFlag);
                break;
            case cDumpBds:
                HalBds_DumpInfo(printf, dumpFlag);
                break;
            case cDumpFctTop:
                HalFct_DumpInfo(printf);
                break;
            default:
                break;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the mem inforamtion.

    @param[in] printf                     stand for that the 'printf' function will be input as an input parameter
    @param[in] address                    start data address to dump
    @param[in] dumpByteSize               byte size to dump

    @return None.
**/
//-----------------------------------------------------------------------------
void HalFct_DumpMemU32(FctPrintf_t printf, uint32_t address, uint32_t dumpByteSize)
{
    uint32_t dwCount = 0, lineNum, lastLineDwNum;
    uint32_t itemPerLine = 4;   //display dwords per line
    uint32_t* pData = (uint32_t *)address;
    uint32_t i;

    dwCount = dumpByteSize / sizeof(uint32_t);
    lineNum = dwCount / itemPerLine;
    lastLineDwNum = dwCount % itemPerLine;
    for (i = 0 ; i <= lineNum ; i++ )
    {
        if (i == lineNum)
        {
            switch(lastLineDwNum)
            {
                case 1:
                    printf("0x%x: 0x%08x \n",(uint32_t)pData,*pData);
                break;
                case 2:
                    printf("0x%x: 0x%08x 0x%08x \n",(uint32_t)pData,*pData,*(pData + 1));
                break;
                case 3:
                    printf("0x%x: 0x%08x 0x%08x 0x%08x \n",(uint32_t)pData,*pData,*(pData + 1),*(pData + 2));
                break;
                default:
                break;
            }
        }
        else
        {
            printf("0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",(uint32_t)pData,*pData,*(pData + 1),*(pData + 2),*(pData + 3));
            pData = pData + 4;
        }
    }
}
//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the REG inforamtion.

    @param[in] printf                     stand for that the 'printf' function will be input as an input parameter
    @param[in] address                    start data address to dump
    @param[in] endAddr                    end data address to dump

    @return None.
**/
//-----------------------------------------------------------------------------
void HalFct_DumpRegU32(FctPrintf_t printf, uint32_t startAddr, uint32_t endAddr)
{
    HalFct_DumpMemU32(printf, startAddr, ((endAddr - startAddr) + 4));
}

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/

