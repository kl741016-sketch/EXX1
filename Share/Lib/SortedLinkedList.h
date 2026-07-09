//-----------------------------------------------------------------------------
//
// Copyright (c) 2017 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

#pragma once

/*******************************************************************************//**
 *
 *  @file
 *
 *  Sorted Linked List
 *
 ***********************************************************************************/

#include "LinkList.h"
#include <stdbool.h>
#include <stdint.h>

/***********************************************************************************
 *                                                                                 *
 *  Dependencies                                                                   *
 *                                                                                 *
 ***********************************************************************************/

/***********************************************************************************
 *                                                                                 *
 *  Public Constant Definitions                                                    *
 *                                                                                 *
 ***********************************************************************************/

/***********************************************************************************
 *                                                                                 *
 *  Public Data Type Definitions                                                   *
 *                                                                                 *
 ***********************************************************************************/

/// A sorted linked list entry
typedef DlinkEntry_t SortedLinkedListEntry_t;

/**
 * Compares 2 entries.
 *
 * @param[in]  pEntryA  First entry
 * @param[in]  pEntryB  Second entry
 * @return              0 if equal. 1 if pEntryA is greater than pEntryB. -1 if pEntryB is greater than pEntryA
 */
typedef int32_t (*SortedLinkedListCompareEntriesFptr_t)(SortedLinkedListEntry_t* pEntryA, SortedLinkedListEntry_t* pEntryB);

/// Sorted linked list.
typedef struct SortedLinkedList_t
{
    LinkHeadTail_t                       list;
    SortedLinkedListCompareEntriesFptr_t compareFptr;
} SortedLinkedList_t;

/***********************************************************************************
 *                                                                                 *
 *  Public Function Declarations                                                   *
 *                                                                                 *
 ***********************************************************************************/

/**
 * Initializes a SortedLinkList
 *
 * @param[out]  pList        Sorted linked list
 * @param[in]   compareFptr  Compare function
 */
ATTR_ALWAYS_INLINE static void SortedLinkedList_Initialize(SortedLinkedList_t* pList, SortedLinkedListCompareEntriesFptr_t compareFptr);

/**
 * Adds an entry to the list.
 *
 * @param[out]  pList   Sorted linked list
 * @param[in]   pEntry  Sorted linked list entry
 */
ATTR_ALWAYS_INLINE static void SortedLinkedList_Add(const SortedLinkedList_t* pList, SortedLinkedListEntry_t* pEntry);

/**
 * Removes a entry from the list.
 *
 * @param[in]  pEntry  Sorted linked list entry.
 */
ATTR_ALWAYS_INLINE static void SortedLinkedList_Remove(SortedLinkedListEntry_t* pEntry);

/**
 * Pops the first entry from the list.
 *
 * @param[in]  pList  Sorted linked list
 * @return            The first entry from the list if one exists. NULL otherwise.
 */
ATTR_ALWAYS_INLINE static SortedLinkedListEntry_t* SortedLinkedList_PopFromHead(SortedLinkedList_t* pList);

/**
 * Gets the first entry from the list without modifying the list.
 *
 * @param[in]  pList  Sorted linked list
 * @return            The first entry from the list if one exists. NULL otherwise.
 */
ATTR_ALWAYS_INLINE static SortedLinkedListEntry_t* SortedLinkedList_First(const SortedLinkedList_t* pList);

/**
 * Checks if the list is empty.
 *
 * @param[in]  pList  Sorted linked list
 * @return            True if empty. False otherwise.
 */
ATTR_ALWAYS_INLINE static bool SortedLinkedList_IsEmpty(const SortedLinkedList_t* pList);

/***********************************************************************************
 *                                                                                 *
 *  Public Inline Function Definitions                                             *
 *                                                                                 *
 ***********************************************************************************/

ATTR_ALWAYS_INLINE static void SortedLinkedList_Initialize(SortedLinkedList_t* pList, SortedLinkedListCompareEntriesFptr_t compareFptr)
{
    DlInit(&pList->list);

    pList->compareFptr = compareFptr;
}

ATTR_ALWAYS_INLINE static void SortedLinkedList_Add(const SortedLinkedList_t* pList, SortedLinkedListEntry_t* pEntry)
{
    bool added = false;

    DlinkEntry_t* pCurrentEntry;
    DL_FOR_EACH(pCurrentEntry, &pList->list)
    {
        if (pList->compareFptr(pCurrentEntry, pEntry) > 0)
        {
            // The compare returned 1, so pCurrentEntry is bigger than pEntry.
            // Therefore add pEntry before pCurrentEntry.

            DlAddToPrev(pEntry, pCurrentEntry);
            added = true;
            break;
        }
    }

    if (!added)
    {
        // Either the list was empty or pEntry should be the last entry.
        DlAddToTail(&pList->list, pEntry);
    }
}

ATTR_ALWAYS_INLINE static void SortedLinkedList_Remove(SortedLinkedListEntry_t* pEntry)
{
    DlRemove(pEntry);
}

ATTR_ALWAYS_INLINE static SortedLinkedListEntry_t* SortedLinkedList_PopFromHead(SortedLinkedList_t* pList)
{
    return SortedLinkedList_IsEmpty(pList) ? NULL : (SortedLinkedListEntry_t*)DlPopFromHead(&pList->list);
}

ATTR_ALWAYS_INLINE static SortedLinkedListEntry_t* SortedLinkedList_First(const SortedLinkedList_t* pList)
{
    return SortedLinkedList_IsEmpty(pList) ? NULL : DL_FIRST_ENTRY(&pList->list);
}

ATTR_ALWAYS_INLINE static bool SortedLinkedList_IsEmpty(const SortedLinkedList_t* pList)
{
    return DlIsEmpty(&pList->list);
}
