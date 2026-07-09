// =================================================================================
//
//  Copyright (C) 2021 Marvell International Ltd.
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
//! @file TestTaa.c
//! @brief Source file for Test TAA.
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "TestTaa.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "HalTimer.h"
#include "HalTaa.h"
#include "Debug.h"
#include "HalCpu.h"
#include "Taa.h"
#include "SharedRegion.h"

//-----------------------------------------------------------------------------
//  Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------
static void FillBuffer(uint32_t *pAddr, uint32_t startValue);
static uint32_t TaaWaitRandomCompletion(void);
static uint32_t TaaWaitListCompletion(void);
static void RandomWrite(uint64_t dramAddr, uint32_t value);
static void RandomRead(uint64_t dramAddr);
static void RandomExchange(uint64_t dramAddr, uint32_t value);
static void RandomTestSetReturn(uint64_t dramAddr, uint32_t expValue, uint32_t newVaule);
static void ListWrite(uint64_t tcmAddr, uint64_t dramAddr, uint32_t listCount);
static void ListRead(uint64_t tcmAddr, uint64_t dramAddr, uint32_t listCount);
static void ListExchage(uint64_t tcmAddr, uint64_t newAddr, uint64_t dramAddr, uint32_t listCount);
static void ListTestCheck(uint64_t tcmAddr0, uint64_t tcmAddr1, uint32_t listCount);
static void ListTestSet(uint64_t tcmAddr0, uint64_t tcmAddr1, uint64_t tcmAddr2, uint32_t listCount);
static void ListTestSetReturn(uint64_t tcmAddr0, uint64_t tcmAddr1, uint64_t tcmAddr2, uint64_t tcmAddr3, uint32_t listCount);

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function definitions
//-----------------------------------------------------------------------------
/**
 *   Random access function - write command.
 *
 *   @param[in]  dramAddr        DRAM start address (40 bits) to which the value is written.
 *   @param[in]  value           Value to be written to address.
 *
 *   @return     none
*/
static void RandomWrite(uint64_t dramAddr, uint32_t value)
{
    TaaSqEntry_t* pTaaSq = NULL;
    TaaCqEntry_t* pTaaCq = NULL;

    pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
    pTaaSq->field.FUNCTION = cTaaRandomWrite;
    pTaaSq->field.CMD_ID = 0;
    pTaaSq->field.ADDR_0 = (uint32_t)dramAddr;
    pTaaSq->field.ADDR_0_HI = (uint32_t)(dramAddr >> 32);
    pTaaSq->field.WR_RD_DATA_OR_MASK = value;
    HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

    pTaaCq = TaaQueueWaitCompletion();
    if (pTaaCq != NULL)
    {
        Debug_Log(cLogMedia, cLogInfo, ("TAA execute random write queue %s!!\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail"));
    }
}

/**
 *   Random access function - read command.
 *
 *   @param[in]  dramAddr        DRAM start address (40 bits) to which the value is written.
 *
 *   @return     none
*/
static void RandomRead(uint64_t dramAddr)
{
    TaaSqEntry_t* pTaaSq = NULL;
    TaaCqEntry_t* pTaaCq = NULL;

    pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
    pTaaSq->field.FUNCTION = cTaaRandomRead;
    pTaaSq->field.CMD_ID = 1;
    pTaaSq->field.ADDR_0 = (uint32_t)dramAddr;
    pTaaSq->field.ADDR_0_HI = (uint32_t)(dramAddr >> 32);
    HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

    pTaaCq = TaaQueueWaitCompletion();
    if (pTaaCq != NULL)
    {
        Debug_Log(cLogMedia, cLogInfo, ("TAA execute random read queue %s!! read data:%X\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail", pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA));
    }
}

/**
 *   Random access function - Exchange command.
 *
 *   @param[in]  dramAddr        DRAM start address (40 bits) to which the value is written.
 *   @param[in]  value           Value to be written to address.
 *
 *   @return     none
 */
static void RandomExchange(uint64_t dramAddr, uint32_t value)
{
    TaaSqEntry_t* pTaaSq = NULL;
    TaaCqEntry_t* pTaaCq = NULL;

    pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
    pTaaSq->field.FUNCTION = cTaaRandomExchange;
    pTaaSq->field.CMD_ID = 2;
    pTaaSq->field.ADDR_0 = (uint32_t)dramAddr;
    pTaaSq->field.ADDR_0_HI = (uint32_t)(dramAddr >> 32);
    pTaaSq->field.WR_RD_DATA_OR_MASK = value;
    HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

    pTaaCq = TaaQueueWaitCompletion();

    if (pTaaCq != NULL)
    {
        Debug_Log(cLogMedia, cLogInfo, ("TAA execute random exchange queue %s!! read data:%X, new data:%X\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail",pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA,*(uint32_t*)dramAddr));
    }
}

/**
 *   Random access function - test set return command. Only queue mode
 *
 *   @param[in]  dramAddr        DRAM start address (40 bits) to which the value is written.
 *   @param[in]  expValue        expect value is compared with the value of DRAM
 *   @param[in]  newVaule        new value is writtrn to DRAM if compare matches
 *
 *   @return     none
 */
static void RandomTestSetReturn(uint64_t dramAddr, uint32_t expValue, uint32_t newVaule)
{
    TaaSqEntry_t* pTaaSq = NULL;
    TaaCqEntry_t* pTaaCq = NULL;

    pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
    pTaaSq->field.FUNCTION = cTaaTestRandomSetReturn;
    pTaaSq->field.CMD_ID = 3;
    pTaaSq->field.ADDR_0 = (uint32_t)dramAddr;
    pTaaSq->field.ADDR_0_HI = (uint32_t)(dramAddr >> 32);
    pTaaSq->field.ADDR_3_OR_RANDOM_REPLACE_ENTRY = newVaule;
    pTaaSq->field.RAND_EXP_DATA = expValue;
    HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

    pTaaCq = TaaQueueWaitCompletion();
    if (pTaaCq != NULL)
    {
        Debug_Log(cLogMedia, cLogInfo, ("TAA execute random test set return queue %s!!\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail"));
        Debug_Log(cLogMedia, cLogInfo, ("Read data:%X, Dram data:%X!!\n", pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA, *(uint32_t*)dramAddr));
    }
}

/**
 *   List-based access function - write command.
 *
 *   @param[in]  tcmAddr0         TCM start address (40 bits) that stores the new data.
 *   @param[in]  dramAddr         DRAM start address (40 bits) to which the new data retrieved from srcAddr is written.
 *   @param[in]  listCount        Transfer length (up to 32 entries). Each entry stores 32 bits of data.
 *
 *   @return     none
 */
static void ListWrite(uint64_t tcmAddr, uint64_t dramAddr, uint32_t listCount)
{
    TaaSqEntry_t* pTaaSq = NULL;
    TaaCqEntry_t* pTaaCq = NULL;

    pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
    pTaaSq->field.FUNCTION = cTaaListWrite;
    pTaaSq->field.LIST_LEN = listCount;
    pTaaSq->field.CMD_ID = 4;
    pTaaSq->field.ADDR_0 = (uint32_t)dramAddr;
    pTaaSq->field.ADDR_1 = (uint32_t)tcmAddr;
    pTaaSq->field.ADDR_0_HI = (uint32_t)(dramAddr >> 32);
    pTaaSq->field.ADDR_1_HI = (uint32_t)(tcmAddr >> 32);
    HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

    pTaaCq = TaaQueueWaitCompletion();
    if (pTaaCq != NULL)
    {
        Debug_Log(cLogMedia, cLogInfo, ("TAA execute list write queue %s!!\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail"));
    }
}

/**
 *    List-based access function - read command.
 *
 *   @param[in]  tcmAddr0         TCM start address (40 bits) that stores the data read from dramAddr.
 *   @param[in]  dramAddr         DRAM start address (40 bits) from which the data is read out.Then the data will be stored in tcmAddr0.
 *   @param[in]  listCount        Transfer length (up to 32 entries). Each entry stores 32 bits of data.
 *
 *   @return     none
 */
static void ListRead(uint64_t tcmAddr, uint64_t dramAddr, uint32_t listCount)
{
    TaaSqEntry_t* pTaaSq = NULL;
    TaaCqEntry_t* pTaaCq = NULL;

    pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
    pTaaSq->field.FUNCTION = cTaaListRead;
    pTaaSq->field.LIST_LEN = listCount;
    pTaaSq->field.CMD_ID = 5;
    pTaaSq->field.ADDR_0 = (uint32_t)dramAddr;
    pTaaSq->field.ADDR_1 = (uint32_t)tcmAddr;
    pTaaSq->field.ADDR_0_HI = (uint32_t)(dramAddr >> 32);
    pTaaSq->field.ADDR_1_HI = (uint32_t)(tcmAddr >> 32);
    HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

    pTaaCq = TaaQueueWaitCompletion();
    if (pTaaCq != NULL)
    {
        Debug_Log(cLogMedia, cLogInfo, ("TAA execute list read queue %s!!\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail"));
    }
}

/**
 *    List-based access function - read command.
 *
 *   @param[in]  tcmAddr0         TCM start address (40 bits) that stores the old data read from the dramAddr parameter.
 *   @param[in]  dramAddr         DRAM start address (40 bits):
 *                                From which the old data is read out and these old data will be stored in the tcmAddr0 parameter.
 *                                To which the new data retrieved from the newAddr parameter will be written.
 *   @param[in]  newAddr          TCM start address (40 bits) that stores the new data to be written to the desAddr parameter.
 *   @param[in]  listCount        Transfer length (up to 32 entries). Each entry stores 32 bits of data.
 *
 *   @return     none
 */
static void ListExchage(uint64_t tcmAddr, uint64_t newAddr, uint64_t dramAddr, uint32_t listCount)
{
    TaaSqEntry_t* pTaaSq = NULL;
    TaaCqEntry_t* pTaaCq = NULL;

    pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
    pTaaSq->field.FUNCTION = cTaaListExchange;
    pTaaSq->field.LIST_LEN = listCount;
    pTaaSq->field.CMD_ID = 6;
    pTaaSq->field.ADDR_0 = (uint32_t)dramAddr;
    pTaaSq->field.ADDR_1 = (uint32_t)tcmAddr;
    pTaaSq->field.ADDR_2 = (uint32_t)newAddr;
    pTaaSq->field.ADDR_0_HI = (uint32_t)(dramAddr >> 32);
    pTaaSq->field.ADDR_1_HI = (uint32_t)(tcmAddr >> 32);
    pTaaSq->field.ADDR_2_HI = (uint32_t)(newAddr >> 32);
    HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

    pTaaCq = TaaQueueWaitCompletion();
    if (pTaaCq != NULL)
    {
        Debug_Log(cLogMedia, cLogInfo, ("TAA execute list exchage queue %s!!\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail"));
    }
}

/**
 *   List-based access function - read command.
 *
 *   @param[in]  tcmAddr0         TCM start address (40 bits) where the list of buffer memory addresses resides.
 *   @param[in]  tcmAddr1         TCM start address (40 bits) where the list of expected values resides.
 *   @param[in]  listCount        Transfer length (up to 32 entries). Each entry stores 32 bits of data.
 *
 *   @return     none
 */
static void ListTestCheck(uint64_t tcmAddr0, uint64_t tcmAddr1, uint32_t listCount)
{
    TaaSqEntry_t* pTaaSq = NULL;
    TaaCqEntry_t* pTaaCq = NULL;

    pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
    pTaaSq->field.FUNCTION = cTaaListTestCheck;
    pTaaSq->field.LIST_LEN = listCount;
    pTaaSq->field.CMD_ID = 7;
    pTaaSq->field.ADDR_0 = (uint32_t)tcmAddr0;
    pTaaSq->field.ADDR_1 = (uint32_t)tcmAddr1;
    pTaaSq->field.ADDR_0_HI = (uint32_t)(tcmAddr0 >> 32);
    pTaaSq->field.ADDR_1_HI = (uint32_t)(tcmAddr1 >> 32);
    HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

    pTaaCq = TaaQueueWaitCompletion();
    if (pTaaCq != NULL)
    {
        Debug_Log(cLogMedia, cLogInfo, ("TAA execute list test check queue %s!!\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail"));
    }
}

/**
 *    List-based access function - read command.
 *
 *   @param[in]  tcmAddr0         TCM start address (40 bits) where the list of buffer memory addresses resides.
 *   @param[in]  tcmAddr1         TCM start address (40 bits) where the list of expected values resides.
 *   @param[in]  tcmAddr2         TCM start address (40 bits) where the list of new values resides.
 *   @param[in]  listCount        Transfer length (up to 32 entries). Each entry stores 32 bits of data.
 *
 *   @return     none
 */
static void ListTestSet(uint64_t tcmAddr0, uint64_t tcmAddr1, uint64_t tcmAddr2, uint32_t listCount)
{
    TaaSqEntry_t* pTaaSq = NULL;
    TaaCqEntry_t* pTaaCq = NULL;

    pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
    pTaaSq->field.FUNCTION = cTaaListTestSet;
    pTaaSq->field.LIST_LEN = listCount;
    pTaaSq->field.CMD_ID = 8;
    pTaaSq->field.ADDR_0 = (uint32_t)tcmAddr0;
    pTaaSq->field.ADDR_1 = (uint32_t)tcmAddr1;
    pTaaSq->field.ADDR_2 = (uint32_t)tcmAddr2;
    pTaaSq->field.ADDR_0_HI = (uint32_t)(tcmAddr0 >> 32);
    pTaaSq->field.ADDR_1_HI = (uint32_t)(tcmAddr1 >> 32);
    pTaaSq->field.ADDR_2_HI = (uint32_t)(tcmAddr2 >> 32);
    HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

    pTaaCq = TaaQueueWaitCompletion();
    if (pTaaCq != NULL)
    {
        Debug_Log(cLogMedia, cLogInfo, ("TAA execute list Test set queue %s!!\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail"));
    }
}

/**
 *    List-based access function - read command.
 *
 *   @param[in]  tcmAddr0         TCM start address (40 bits) where the list of buffer memory addresses resides.
 *   @param[in]  tcmAddr1         TCM start address (40 bits) where the list of expected values resides.
 *   @param[in]  tcmAddr2         TCM start address (40 bits) where the list of new values resides.
 *   @param[in]  tcmAddr3         TCM start address (40 bits) where the list of old values resides, when the value of buffer memory
 *                                does not match the expected value
 *   @param[in]  listCount        Transfer length (up to 32 entries). Each entry stores 32 bits of data.
 *
 *   @return     none
 */
static void ListTestSetReturn(uint64_t tcmAddr0, uint64_t tcmAddr1, uint64_t tcmAddr2, uint64_t tcmAddr3, uint32_t listCount)
{
    TaaSqEntry_t* pTaaSq = NULL;
    TaaCqEntry_t* pTaaCq = NULL;

    pTaaSq = HalTaa_RequestSqEntry(gTaaQueueMgr.pNormalSq);
    pTaaSq->field.FUNCTION = cTaaTestListSetReturn;
    pTaaSq->field.LIST_LEN = listCount;
    pTaaSq->field.CMD_ID = 9;
    pTaaSq->field.ADDR_0 = (uint32_t)tcmAddr0;
    pTaaSq->field.ADDR_1 = (uint32_t)tcmAddr1;
    pTaaSq->field.ADDR_2 = (uint32_t)tcmAddr2;
    pTaaSq->field.ADDR_3_OR_RANDOM_REPLACE_ENTRY = (uint32_t)tcmAddr3;
    pTaaSq->field.ADDR_0_HI = (uint32_t)(tcmAddr0 >> 32);
    pTaaSq->field.ADDR_1_HI = (uint32_t)(tcmAddr1 >> 32);
    pTaaSq->field.ADDR_2_HI = (uint32_t)(tcmAddr2 >> 32);
    pTaaSq->field.ADDR_3_HI = (uint32_t)(tcmAddr3 >> 32);
    HalTaa_UpdateSqTailPointer(gTaaQueueMgr.pNormalSq, 1);

    pTaaCq = TaaQueueWaitCompletion();
    if (pTaaCq != NULL)
    {
        Debug_Log(cLogMedia, cLogInfo, ("TAA execute list test set return %s!!\n", (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail"));
    }
}

/**
 *  fill buffer
 *
 *   @param[in]  pAddr             fill the value address
 *   @param[in]  startValue        the start value of the address
 *
 *   @return     the result of the current operation
 */
static void FillBuffer(uint32_t *pAddr, uint32_t startValue)
{
    uint32_t index;

    for (index = 0; index < 32; index++)
    {
        pAddr[index] = startValue + index;
    }
}

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------
void TaaTest_BasicTaaUt(bool taaDumpMask)
{
    uint32_t tcmAddr0 = (uint32_t)HalCpu_GetAxiAddr((uint64_t)MEM_AllocDtcm(256, 4));
    uint32_t tcmAddr1 = (uint32_t)HalCpu_GetAxiAddr((uint64_t)MEM_AllocDtcm(256, 4));
    uint32_t tcmAddr2 = (uint32_t)HalCpu_GetAxiAddr((uint64_t)MEM_AllocDtcm(256, 4));
    uint32_t tcmAddr3 = (uint32_t)HalCpu_GetAxiAddr((uint64_t)MEM_AllocDtcm(256, 4));
    uint32_t dramAddr = (uint32_t)DDR_AllocBuffer("TaaTest Dram Buffer", 128, 8);
    ASSERT(dramAddr != NULL);
    MEM_CLR((void *)dramAddr , ALIGN_CEIL(128 , 8));

    uint32_t list_count = 32;
    uint32_t data = 0x12345678;
    uint32_t newData = 0xABCDEF;
    uint32_t pattern;
    uint32_t offset;
    uint32_t count;

    //-----------------------------------------------------------------------------
    /**  The bitmap is using for opening each TAA function to execute.
     *   BIT[0]:Random Write, BIT[1]:Random Read, BIT[2]:Random Exchange
     *   BIT[3]:Random Test Set Return, BIT[4]:List Write, BIT[5]:List Read
     *   BIT[6]:List Exchange, BIT[7]:List Test Check, BIT[8]:List Test Set
     *   BIT[9]:List Test Set Return, BIT[10]:Communication Counter
     *   BIT[11]:Treatment Counter
    **/
    //-----------------------------------------------------------------------------
    uint32_t func_bitmap = 0xFFFF;

    // Random Write
    if (GET_BIT(func_bitmap, 0))
    {
        RandomWrite(dramAddr, 0x12345678);
    }

    // Random Read
    if (GET_BIT(func_bitmap, 1))
    {
        RandomRead(dramAddr);
    }

    // Random Exchange
    if (GET_BIT(func_bitmap, 2))
    {
        RandomExchange(dramAddr, 0xAABBCCDD);
    }

    // Random Test Set Return
    if (GET_BIT(func_bitmap, 3))
    {
        *(uint32_t*)dramAddr = 0xabcd3210;
        RandomTestSetReturn(dramAddr, 0xabcd3210, 0x0980afef);
    }

    // List Write
    if (GET_BIT(func_bitmap, 4))
    {
        FillBuffer((uint32_t*)tcmAddr0, 0);
        MEM_CLR((void*)dramAddr, 128);
        if (taaDumpMask == TRUE)
        {
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Write: TCM0:%X\n",(uint32_t)tcmAddr0));
            Debug_DumpMemU32(tcmAddr0, 32*4);
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Write: DRAM:%X\n",dramAddr));
            Debug_DumpMemU32(dramAddr, 32*4);
        }

        ListWrite(tcmAddr0, dramAddr, list_count);

        if (taaDumpMask == TRUE)
        {
            Debug_Log(cLogMedia, cLogInfo, ("After TAA List Write: DRAM:%X\n",dramAddr));
            Debug_DumpMemU32(dramAddr, 32*4);
        }
    }

    // List Read
    if (GET_BIT(func_bitmap, 5))
    {
        MEM_CLR((void*)tcmAddr0, 128);
        MEM_CLR((void*)dramAddr, 128);
        FillBuffer((uint32_t*)dramAddr, 5);
        if (taaDumpMask == TRUE)
        {
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Read: TCM0:%X\n",(uint32_t)tcmAddr0));
            Debug_DumpMemU32(tcmAddr0, 32*4);
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Read: DRAM:%X\n",dramAddr));
            Debug_DumpMemU32(dramAddr, 32*4);
        }

        ListRead(tcmAddr0, dramAddr, list_count);

        if (taaDumpMask == TRUE)
        {
            Debug_Log(cLogMedia, cLogInfo, ("After TAA List Read: TCM0:%X\n",(uint32_t)tcmAddr0));
            Debug_DumpMemU32((uint32_t)tcmAddr0, 32*4);
        }
    }

    // List Exchange
    if (GET_BIT(func_bitmap, 6))
    {
        MEM_CLR((void*)tcmAddr0, 128);
        FillBuffer((uint32_t*)tcmAddr1, 32);

        if (taaDumpMask == TRUE)
        {
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Exchange: TCM0:%X\n",(uint32_t)tcmAddr0));
            Debug_DumpMemU32((uint32_t)tcmAddr0, 32*4);
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Exchange: TCM1:%X\n",(uint32_t)tcmAddr1));
            Debug_DumpMemU32((uint32_t)tcmAddr1, 32*4);
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Exchange: DRAM:%X\n",(uint32_t)dramAddr));
            Debug_DumpMemU32((uint32_t)dramAddr, 32*4);
        }

        ListExchage(tcmAddr0, tcmAddr1, dramAddr, list_count);

        if (taaDumpMask == TRUE)
        {
            Debug_Log(cLogMedia, cLogInfo, ("After TAA List Exchange: TCM0:%X\n",(uint32_t)tcmAddr0));
            Debug_DumpMemU32((uint32_t)tcmAddr0, 32*4);
            Debug_Log(cLogMedia, cLogInfo, ("After TAA List Exchange: DRAM:%X\n",(uint32_t)dramAddr));
            Debug_DumpMemU32((uint32_t)dramAddr, 32*4);
        }
    }

    // List Test Check
    if (GET_BIT(func_bitmap, 7))
    {
        MEM_CLR((void*)tcmAddr0, 256);
        MEM_CLR((void*)tcmAddr1, 128);
        MEM_CLR((void*)dramAddr, 128);

        pattern = dramAddr;
        offset = 0;
        for (count = 0; count < list_count; count++)
        {
            *(uint32_t*)(tcmAddr0 + offset) = pattern;
            *(uint32_t*)(tcmAddr0 + offset + 4) = 0;
            offset += 8;
            pattern += 4;
        }

        pattern = data;
        offset = 0;
        for (count = 0; count < list_count; count++)
        {
            *(uint32_t*)(tcmAddr1 + offset) = pattern;
            offset += 4;
            pattern += 1;
        }

        pattern = data;
        offset = 0;
        for (count = 0; count < list_count; count++)
        {
            *(uint32_t*)(dramAddr + offset) = pattern;
            offset += 4;
            pattern += 1;
        }

        if (taaDumpMask == TRUE)
        {
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Test Check: TCM0:%X\n",(uint32_t)tcmAddr0));
            Debug_DumpMemU32((uint32_t)tcmAddr0, 32*4*2);
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Test Check: TCM1:%X\n",(uint32_t)tcmAddr1));
            Debug_DumpMemU32((uint32_t)tcmAddr1, 32*4);
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Test Check: DRAM:%X\n",(uint32_t)dramAddr));
            Debug_DumpMemU32((uint32_t)dramAddr, 32*4);
        }

        ListTestCheck(tcmAddr0, tcmAddr1, list_count);
    }

    // List Test Set
    if (GET_BIT(func_bitmap, 8))
    {
        MEM_CLR((void*)tcmAddr0, 256);
        MEM_CLR((void*)tcmAddr1, 128);
        MEM_CLR((void*)tcmAddr2, 128);
        MEM_CLR((void*)dramAddr, 128);

        pattern = dramAddr;
        offset = 0;
        for (count = 0; count < list_count; count++)
        {
            *(uint32_t*)(tcmAddr0 + offset) = pattern;
            *(uint32_t*)(tcmAddr0 + offset + 4) = 0;
            offset += 8;
            pattern += 4;
        }

        pattern = data;
        offset = 0;
        for (count = 0; count < list_count; count++)
        {
            *(uint32_t*)(tcmAddr1 + offset) = pattern;
            offset += 4;
            pattern += 1;
        }

        pattern = newData;
        offset = 0;
        for (count = 0; count < list_count; count++)
        {
            *(uint32_t*)(tcmAddr2 + offset) = pattern;
            offset += 4;
            pattern += 1;
        }

        pattern = data;
        offset = 0;
        for (count = 0; count < list_count; count++)
        {
            *(uint32_t*)(dramAddr + offset) = pattern;
            offset += 4;
            pattern += 1;
        }

        if (taaDumpMask == TRUE)
        {
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Test Set: TCM0:%X\n",(uint32_t)tcmAddr0));
            Debug_DumpMemU32((uint32_t)tcmAddr0, 32*4*2);
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Test Set: TCM1:%X\n",(uint32_t)tcmAddr1));
            Debug_DumpMemU32((uint32_t)tcmAddr1, 32*4);
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Test Set: TCM2:%X\n",(uint32_t)tcmAddr2));
            Debug_DumpMemU32((uint32_t)tcmAddr2, 32*4);
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Test Set: DRAM:%X\n",(uint32_t)dramAddr));
            Debug_DumpMemU32((uint32_t)dramAddr, 32*4);
        }

        ListTestSet(tcmAddr0, tcmAddr1, tcmAddr2, list_count);

        if (taaDumpMask == TRUE)
        {
            Debug_Log(cLogMedia, cLogInfo, ("After TAA List Test Set: DRAM:%X\n",(uint32_t)dramAddr));
            Debug_DumpMemU32((uint32_t)dramAddr, 32*4);
        }
    }

    // List Test Set Return
    if (GET_BIT(func_bitmap, 9))
    {
        MEM_CLR((void*)tcmAddr0, 256);
        MEM_CLR((void*)tcmAddr1, 128);
        MEM_CLR((void*)tcmAddr2, 128);
        MEM_CLR((void*)tcmAddr3, 128);
        MEM_CLR((void*)dramAddr, 128);

        pattern = dramAddr;
        offset = 0;
        for (count = 0; count < list_count; count++)
        {
            *(uint32_t*)(tcmAddr0 + offset) = pattern;
            *(uint32_t*)(tcmAddr0 + offset + 4) = 0;
            offset += 8;
            pattern += 4;
        }

        pattern = data;
        offset = 0;
        for (count = 0; count < list_count; count++)
        {
            *(uint32_t*)(tcmAddr1 + offset) = pattern;
            offset += 4;
            pattern += 1;
        }

        pattern = newData;
        offset = 0;
        for (count = 0; count < list_count; count++)
        {
            *(uint32_t*)(tcmAddr2 + offset) = pattern;
            offset += 4;
            pattern += 1;
        }

        pattern = data;
        offset = 0;
        for (count = 0; count < list_count; count++)
        {
            *(uint32_t*)(dramAddr + offset) = pattern;
            offset += 4;
            pattern += 1;
        }

        *(uint32_t*)(dramAddr + 8) = 0x55;
        *(uint32_t*)(dramAddr + 20) = 0x66;

        if (taaDumpMask == TRUE)
        {
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Test Set Return: TCM0:%X\n",(uint32_t)tcmAddr0));
            Debug_DumpMemU32((uint32_t)tcmAddr0, 32*4*2);
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Test Set Return: TCM1:%X\n",(uint32_t)tcmAddr1));
            Debug_DumpMemU32((uint32_t)tcmAddr1, 32*4);
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Test Set Return: TCM2:%X\n",(uint32_t)tcmAddr2));
            Debug_DumpMemU32((uint32_t)tcmAddr2, 32*4);
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Test Set Return: TCM3:%X\n",(uint32_t)tcmAddr3));
            Debug_DumpMemU32((uint32_t)tcmAddr3, 32*4);
            Debug_Log(cLogMedia, cLogInfo, ("Before TAA List Test Set Return: DRAM:%X\n",(uint32_t)dramAddr));
            Debug_DumpMemU32((uint32_t)dramAddr, 32*4);
        }

        ListTestSetReturn(tcmAddr0, tcmAddr1, tcmAddr2, tcmAddr3, list_count);

        if (taaDumpMask == TRUE)
        {
            Debug_Log(cLogMedia, cLogInfo, ("After TAA List Test Set Return: TCM3:%X\n",(uint32_t)tcmAddr3));
            Debug_DumpMemU32((uint32_t)tcmAddr3, 32*4);
            Debug_Log(cLogMedia, cLogInfo, ("After TAA List Test Set Return: DRAM:%X\n",(uint32_t)dramAddr));
            Debug_DumpMemU32((uint32_t)dramAddr, 32*4);
        }
    }

    // Communication Counter
    if (GET_BIT(func_bitmap, 10))
    {
        gTaaCounterUpdateEnable = 1;
        TaaCommCounterCtx_t* pCommCtx = (TaaCommCounterCtx_t*)DDR_AllocBuffer("TaaTest CommCounterCtx", sizeof(TaaCommCounterCtx_t), 8);
        if (pCommCtx==NULL)
        {
            Debug_Log(cLogMedia, cLogInfo, ("Allocate communiction counter context fail!!\n"));
        }
        else
        {
            MEM_CLR((void*)pCommCtx , ALIGN_CEIL(sizeof(TaaCommCounterCtx_t) , 8));
            pCommCtx->field.COUNTER_VALID = 0x1;
            pCommCtx->field.LOW_THRESHOLD = 0x3;
            pCommCtx->field.HIGH_THRESHOLD = 0x10;
            pCommCtx->field.COUNTER_VAL = 0x8;
            CommunicationCouterUpdate((uint64_t)pCommCtx, cTaaIncrement, 0x10);
        }

        TaaCommCounterCtx_t* pFcCommCtx = (TaaCommCounterCtx_t*)DDR_AllocBuffer("TaaTest CommCounterCtx1", sizeof(TaaCommCounterCtx_t), 8);

        if (pFcCommCtx==NULL)
        {
            Debug_Log(cLogMedia, cLogInfo, ("Allocate communiction counter context fail!!\n"));
        }
        else
        {
            MEM_CLR((void*)pFcCommCtx , ALIGN_CEIL(sizeof(TaaCommCounterCtx_t) , 8));
            pFcCommCtx->field.COUNTER_VALID = 0x1;
            pFcCommCtx->field.LOW_THRESHOLD = 0x3;
            pFcCommCtx->field.HIGH_THRESHOLD = 0x10;
            pFcCommCtx->field.COUNTER_VAL = 0x8;
            FastCommunicationCouterUpdate((uint64_t)pFcCommCtx, cTaaIncrement, 0x10);
        }
    }

    // Treatment Counter
    if (HalCpu_GetClusterId() == 0 && HalCpu_GetCoreId() == 0)
    {
        if (GET_BIT(func_bitmap, 11))
        {
            gTaaCounterUpdateEnable = 1;
            uint32_t counterCnt = 2;
            TaaTreatCounterCtx_t* pTemTreatCtx = NULL;
            TaaTreatCounterCtx_t* pTreatCtx = (TaaTreatCounterCtx_t*)DDR_AllocBuffer("TaaTest TreatCounterCtx", counterCnt*sizeof(TaaTreatCounterCtx_t), 8);
            if (pTreatCtx==NULL)
            {
                Debug_Log(cLogMedia, cLogInfo, ("Allocate treatment counter context fail!!\n"));
            }
            else
            {
                MEM_CLR((void*)pTreatCtx , ALIGN_CEIL(counterCnt*sizeof(TaaTreatCounterCtx_t) , 8));
                pTemTreatCtx = pTreatCtx;
                pTemTreatCtx->field.COUNTER_VALID = 1;
                pTemTreatCtx->field.UP_DOWN_COUNT = 1;
                pTemTreatCtx->field.INCR_DECR_RATE = 0x10;
                pTemTreatCtx->field.LOW_THRESHOLD = 0x3;
                pTemTreatCtx->field.HIGH_THRESHOLD = 0x10;
                pTemTreatCtx->field.COUNTER_VAL = 0x8;
                pTemTreatCtx++;
                pTemTreatCtx->field.COUNTER_VALID = 1;
                pTemTreatCtx->field.UP_DOWN_COUNT = 0;
                pTemTreatCtx->field.INCR_DECR_RATE = 1;
                pTemTreatCtx->field.LOW_THRESHOLD = 0x6;
                pTemTreatCtx->field.HIGH_THRESHOLD = 0x200;
                pTemTreatCtx->field.COUNTER_VAL = 0x13;

                HalTaa_InitTreatmentCounter((uint64_t)pTreatCtx,counterCnt,TRUE,0x500,0);
            }
        }
    }
}
