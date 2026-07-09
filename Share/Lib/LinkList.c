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

/***********************************************************************************
*
* @file LinkList.c
*
* Link list management code.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "LinkList.h"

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
    @brief Doublly linked list iteratation call back.

    @param[in]  pList           List start pointer
    @param[in]  callBack        call back function while iteration
    @param[in]  offset          structure offset of link entry

    @return  none
**/
//-----------------------------------------------------------------------------
void DlForEachCallBack(const LinkHeadTail_t* pList, LlCallBack_t callBack, uint32_t offset)
{
    DlinkEntry_t* pEntry;

    DL_FOR_EACH(pEntry, pList)
    {
        callBack((void*)((uint8_t *)pEntry-offset));
    }
}

//-----------------------------------------------------------------------------
/**
    @Brief Single linked list iteratation call back.

    @param[in]  pList           List start pointer
    @param[in]  callBack        call back function while iteration
    @param[in]  offset          structure offset of link entry

    @return  none
**/
//-----------------------------------------------------------------------------
void SlForEachCallBack(const LinkHeadTail_t* pList, LlCallBack_t callBack, uint32_t offset)
{
    SlinkEntry_t* pEntry;

    SL_FOR_EACH(pEntry, pList)
    {
        callBack((void*)((uint8_t *)pEntry-offset));
    }
}
