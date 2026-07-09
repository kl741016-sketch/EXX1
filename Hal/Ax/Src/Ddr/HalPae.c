// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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
* @file HalPae.c
*
* The PAE module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalPae.h"
#include "RegPae.h"
#include "HalCpu.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define PAE_TEST_16MB_ALIGNED(X)                 (((uint64_t)(X) & 0xFFFFFF) == 0)              ///< Test uint64_t aligned with 16MB

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
///  @brief PAE Range Begin
typedef union
{
    uint32_t all;                                ///< All bits.
    struct
    {
        uint32_t enableCore          : 3;         ///<BIT [2:0] USERM.
        uint32_t rsvd                :21;         ///<BIT [23:3] Reserved.
        uint32_t beginAddr           : 8;         ///<BIT [31:24] PAE_Range_Begin.
    } b;
} PaeRangBegin_t;

///  @brief PAE Range End
typedef union
{
    uint32_t all;                                 ///< All bits.
    struct
    {
        uint32_t rsvd                :24;         ///<BIT [23:0] Reserved.
        uint32_t endAddr             : 8;         ///<BIT [31:24] PAE_Range_End.
    } b;
} PaeRangEnd_t;

///  @brief PAE Range Offset
typedef union
{
    uint32_t all;                                  ///< All bits.
    struct
    {
        uint32_t offset               :13;         ///<BIT [12:0] PAE_Range_Offset.
        uint32_t rsvd                 :19;         ///<BIT [31:13] Reserved.
    } b;
} PaeRangOffset_t;

///  @brief PAE Range Entry
typedef struct
{
    PaeRangBegin_t startAddr;          ///< PAE Start Address
    PaeRangEnd_t endAddr;              ///< PAE End Address
    PaeRangOffset_t rangeOffset;       ///< PAE Range Offset Value
    uint32_t rsvd;                     ///< reserved
} PaePageEntryReg_t;

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static bool IsPageEnableSuccess(PaePageId_t pageId, PaePageCore_t coreId);
static volatile PhysicalAddressExtension_t* GetPaeRegister(void);
static volatile PaePageEntryReg_t* GetPaePageRegister(volatile PhysicalAddressExtension_t const* pae, PaePageId_t pageId);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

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
    @brief Determine whether the specified PAE page is occupied by the core in the current CPU cluster.

    @param[in]  pageId    the index of PAE page

    @return     bool      TRUE: specified page is occupied or enabled
                          FALSE: specified page is not occupied or enabled
**/
//-----------------------------------------------------------------------------
bool HalPae_IsPageEnable(PaePageId_t pageId)
{
    volatile PhysicalAddressExtension_t* pPaeRegister;
    volatile PaePageEntryReg_t* pPage;
    uint8_t enableCore;
    uint8_t pageCore[5] = {0, 2, 4, 6, 1};

    pPaeRegister = GetPaeRegister();
    pPage = GetPaePageRegister(pPaeRegister, pageId);

    enableCore = (uint8_t)pPage->startAddr.b.enableCore;

    for (uint8_t coreId = 0; coreId < 5; coreId++)
    {
        if (enableCore == pageCore[coreId])
        {
            if (pPaeRegister->paeEntryEnable[coreId].b.EN & BIT(pageId))
            {
                return TRUE;
            }
        }
    }

    return FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief Set up a PAE page.

    @param[in]  paeCore     Specify the PAE page to be valid for access to a core or ACP port, two M7 cores are 'cM7core'
    @param[in]  pageId      PAE page index
    @param[in]  startAddr   the start address of a core address range(top 8 bits) to be remapped a new address,
                            the address is 16MB alignment
                            for example:
                                startAddr = 0x40xxxxxx, physical start address is 0x40000000
    @param[in]  endAddr     the end address of a core address range(top 8 bits) to be remapped a new address,
                            the address is 16MB alignment and bigger than start address
    @param[in]  remapAddr   the 37-bit address is mapped physical address, aligned with 16MB

    @return     Error_t    cEcNoError: set up success
                           cEcInvalidParameter: inputed address not aligned with 16MB
**/
//-----------------------------------------------------------------------------
Error_t HalPae_SetupPage(PaePageCore_t paeCore, PaePageId_t pageId, uint32_t startAddr, uint32_t endAddr, uint64_t remapAddr)
{
    if (!PAE_TEST_16MB_ALIGNED(startAddr) || !PAE_TEST_16MB_ALIGNED(endAddr) || !PAE_TEST_16MB_ALIGNED(remapAddr))
    {
        return cEcInvalidParameter;
    }

    volatile PhysicalAddressExtension_t* pPaeRegister;
    volatile PaePageEntryReg_t* pPaePage;
    uint8_t pageCore[5] = {0, 2, 4, 6, 1};

    pPaeRegister = GetPaeRegister();
    pPaePage = GetPaePageRegister(pPaeRegister, pageId);

    pPaePage->startAddr.b.beginAddr = (uint8_t)(startAddr >> 24);
    pPaePage->endAddr.b.endAddr = (uint8_t)((endAddr - 1) >> 24);
    pPaePage->rangeOffset.b.offset = (uint16_t)((remapAddr - startAddr) >> 24);

    pPaePage->startAddr.b.enableCore = pageCore[paeCore];   ///< page select which cores to enable

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable a PAE page to be valid for the specified core of current cluster.
           Note: before calling this API, you should call "HalPae_SetupPage"

    @param[in]  paeCore   select a core or ACP of current cluster to be valid to specified PAE page
    @param[in]  pageId    the index of PAE page
    @param[in]  enable    TRUE: enable this page for specified core
                          FALSE: disable this page for specified core

    @return     Error_t   cEcError: before enabling, not setup specified page by calling "HalPae_SetupPage"
                          cEcInvalidParameter: 1. setting up core is not core0 when input coreId is 'cPaeR8Acp'
                                               2. setting up cluster is cluster2 when input coreId is 'cPaeR8Acp'
                          cEcNoError: enable/disable success
**/
//-----------------------------------------------------------------------------
Error_t HalPae_PageEnable(PaePageCore_t paeCore, PaePageId_t pageId, bool enable)
{
    ClusterId_t clusterId;
    CoreId_t coreId;

    coreId = HalCpu_GetCoreId();
    clusterId = HalCpu_GetClusterId();

    if (paeCore == cPaeR8Acp)
    {
        if ((clusterId == cCluster2) || (coreId != cCore0))
        {
            return cEcInvalidParameter;
        }
    }

    volatile PhysicalAddressExtension_t* pPaeRegister;
    pPaeRegister = GetPaeRegister();

    if (enable)
    {
        pPaeRegister->paeEntryEnable[paeCore].b.EN |= BIT(pageId);
        if (!IsPageEnableSuccess(pageId, paeCore))
        {
            pPaeRegister->paeEntryEnable[paeCore].b.EN &= (~BIT(pageId));   ///< restore register value

            return cEcError;
        }
    }
    else
    {
        pPaeRegister->paeEntryEnable[paeCore].b.EN &= (~BIT(pageId));
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable interrupt due to PAE page setup incorrectly.
           Note: each CPU cluster corresponds to a PAE, each M7 core corresponds to a PAE, If you need to enable interrupts
                 for each CPU, you need a core of each cluster to enable interrupts

    @param     enable    TRUE: enable interrupt when access lead to 2 or more matching from one CPU address
                         FALSE: disable interrupt

    @return    void
**/
//-----------------------------------------------------------------------------
void HalPae_EnablePaeInt(bool enable)
{
    volatile PhysicalAddressExtension_t* pPaeRegister;

    pPaeRegister = GetPaeRegister();

    if (enable)
    {
        pPaeRegister->paeIntrEnable.b.EN = 1;
    }
    else
    {
        pPaeRegister->paeIntrEnable.b.EN = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Determine whether there is an error access when core's accessing leads to 2
            or more matching from one CPU address.

    @param[in]  void

    @return     bool        TRUE: firmware setup the PAE page registers incorrectly
                            FALSE: firmware setup the PAE page registers correctly
**/
//-----------------------------------------------------------------------------
bool HalPae_IsErrorStatus(void)
{
    volatile PhysicalAddressExtension_t* pPaeRegister;

    pPaeRegister = GetPaeRegister();

    return (pPaeRegister->paeIntrStat.b.STAT == 1 ? TRUE : FALSE);
}

//-----------------------------------------------------------------------------
/**
    @brief Clear PAE pending interrupt.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalPae_ClearIntStatus(void)
{
    volatile PhysicalAddressExtension_t* pPaeRegister;

    pPaeRegister = GetPaeRegister();

    pPaeRegister->paeIntrClear.b.CLEAR = 1;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//----------------------------------------------------------------------------------
/**
    @brief  Determine whether the PAE page is enabled successfully.

    @param[in]  pageId    the index of PAE page
    @param[in]  coeId     select a core of current cluster to be valid to specified PAE page

    @return     bool      TRUE: specified core enables specified PAE page
                          FALSE: specified core don't enables specified PAE page
**/
//----------------------------------------------------------------------------------
static bool IsPageEnableSuccess(PaePageId_t pageId, PaePageCore_t coreId)
{
    volatile PhysicalAddressExtension_t* pPaeRegister;
    volatile PaePageEntryReg_t* pPaePage;
    uint8_t pageCore[5] = {0, 2, 4, 6, 1};

    pPaeRegister = GetPaeRegister();
    pPaePage = GetPaePageRegister(pPaeRegister, pageId);

    if (pPaePage->startAddr.b.enableCore != pageCore[coreId])
    {
        return FALSE;
    }

    return TRUE;
}

//----------------------------------------------------------------------------------
/**
    @brief  Get PAE physical register pointer

    @param[in]  coreId       PAE core definition for different mapping ranges

    @return     PhysicalAddressExtension_t        PAE physical register addrress
**/
//----------------------------------------------------------------------------------
static volatile PhysicalAddressExtension_t* GetPaeRegister(void)
{
    ClusterId_t clusterId;
    CoreId_t coreId;

    coreId = HalCpu_GetCoreId();
    clusterId = HalCpu_GetClusterId();

    switch(clusterId)
    {
        case cCluster0:
            return &rPae[0];

        case cCluster1:
            return &rPae[1];

        case cCluster2:
            return ((coreId == cCore0) ? &rPae[0] : &rPae[1]);

        default:
            break;    ///< do nothing
    }

    return &rPae[0];
}

//----------------------------------------------------------------------------------
/**
    @brief Get PAE page range entry register address

    @param[in]  pae       Pae register address
    @param[in]  pageId    Pae physical page range entry index

    @return     PaePageEntryReg_t   get the pointer of Pae page entry success
                                    NULL:get the pointer of PAE page entry fail
**/
//----------------------------------------------------------------------------------
static volatile PaePageEntryReg_t* GetPaePageRegister(volatile PhysicalAddressExtension_t const* pae, PaePageId_t pageId)
{
    volatile PaePageEntryReg_t* page;

    page = NULL;
    if ((pae != NULL) && (pageId <= cPaePage15))
    {
        uint32_t addr = (uint32_t)(&(pae->paeRangeBegin0));
        page = (volatile PaePageEntryReg_t*)(addr + pageId * sizeof(PaePageEntryReg_t));
    }

    return page;
}
