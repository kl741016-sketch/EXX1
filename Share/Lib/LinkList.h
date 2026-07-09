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
* @file LinkList.h
*
* Header file for link list buffer management.
*
***********************************************************************************/
#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include <stdbool.h>
#include <stdint.h>
#include "SysTypes.h"
#include "Debug.h"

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
#define DL_FIRST_ENTRY(pDl)             ((pDl)->head)
#define DL_LAST_ENTRY(pDl)              ((pDl)->tail)
#define DL_IS_NULL(pDl, pEntry)         (REINTERPRET_CAST(void*, (pDl)) == REINTERPRET_CAST(void*, (pEntry)))
#define DL_GET_PREV(pEntry)             ((pEntry)->prev)
#define DL_GET_NEXT(pEntry)             ((pEntry)->next)
#define DL_HT_PTR(X)                    ((LinkHeadTail_t *)(X))
#define DL_ET_PTR(X)                    ((DlinkEntry_t *)(X))
#define DL_HT_CLEAR(X)                  {(X).prev = NULL; (X).next = NULL;}

#define DL_FOR_EACH(pEntry, pDl) \
    for (pEntry = (DlinkEntry_t*)DL_FIRST_ENTRY(pDl); !DL_IS_NULL((pDl), (pEntry)); pEntry = (DlinkEntry_t*)DL_GET_NEXT(pEntry))

#define DL_FOR_EACH_BACKWARD(pEntry, pDl) \
    for (pEntry = (DlinkEntry_t*)DL_LAST_ENTRY(pDl); !DL_IS_NULL((pDl), (pEntry)); pEntry = (DlinkEntry_t*)DL_GET_PREV(pEntry))

#define DL_FOR_EACH_FROM(pEntry, pDl) \
    for (; !DL_IS_NULL((pDl), (pEntry)); pEntry = (DlinkEntry_t*)DL_GET_NEXT(pEntry))

#define DL_FOR_EACH_BACKWARD_FROM(pEntry, pDl) \
    for (; !DL_IS_NULL((pDl), (pEntry)); pEntry = (DlinkEntry_t*)DL_GET_PREV(pEntry))

#define SL_FIRST_ENTRY(pSl)             ((pSl)->head)
#define SL_LAST_ENTRY(pSl)              ((pSl)->tail)
#define SL_IS_NULL(pSl, pEntry)         ((NULL) == (void*)(pEntry))
#define SL_GET_NEXT(pEntry)             ((pEntry)->next)
#define SL_HT_PTR(X)                    ((LinkHeadTail_t *)(X))
#define SL_ET_PTR(X)                    ((SlinkEntry_t *)(X))
#define SL_HT_CLEAR(X)                  { (X).next = NULL; }

#define SL_FOR_EACH(pEntry, pSl) \
    for (pEntry = (SlinkEntry_t*)SL_FIRST_ENTRY(pSl); !SL_IS_NULL(pSl, pEntry); pEntry = (SlinkEntry_t*)SL_GET_NEXT(pEntry))

#define SL_FOR_EACH_FROM(pEntry, pSl) \
    for (; !SL_IS_NULL(pSl, pEntry); pEntry = (SlinkEntry_t*)SL_GET_NEXT(pEntry))

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/// @brief Doubly Linked List
typedef struct DlinkEntry_t
{
    void* prev;     ///< previous pointer (tail pointer)
    void* next;     ///< next pointer (head pointer)
} DlinkEntry_t;

/// @brief Singly Linked List
typedef struct SlinkEntry_t
{
    struct SlinkEntry_t* next;     ///< next pointer
} SlinkEntry_t;

/// @brief List head and tail
typedef struct
{
    void* tail;     ///< tail pointer
    void* head;     ///< head pointer
} LinkHeadTail_t;

/// @brief Doubly Linked List by 16 bits offset pointer (to reduce memory size)
typedef struct
{
    uint16_t prev; ///< low 16 bits offset of previous pointer
    uint16_t next; ///< low 16 bits offset of next pointer
} DlinkOffset_t;

/// @brief Singly Linked List by 16 bits offset pointer (to reduce memory size)
typedef struct
{
    uint16_t next; ///< low 16 bits offset of next pointer
} SlinkOffset_t;

/// @brief List head and tail by 16bit pointer (to reduce memory size)
typedef struct
{
    uint16_t tail;  ///< low 16 bits offset of tail pointer
    uint16_t head;  ///< low 16 bits offset of head pointer
} LinkHeadTailOffset_t;

typedef void (*LlCallBack_t)(void*);   ///< linked list call back type

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @Brief Doublly linked list iteratation call back.

    @param[in]  pList           List start pointer
    @param[in]  callBack        call back function while iteration
    @param[in]  offset          structure offset of link entry

    @return  none
**/
//-----------------------------------------------------------------------------
void DlForEachCallBack(const LinkHeadTail_t* pList, LlCallBack_t callBack, uint32_t offset);

//-----------------------------------------------------------------------------
/**
    @Brief Single linked list iteratation call back.

    @param[in]  pList           List start pointer
    @param[in]  callBack        call back function while iteration
    @param[in]  offset          structure offset of link entry

    @return  none
**/
//-----------------------------------------------------------------------------
void SlForEachCallBack(const LinkHeadTail_t* pList, LlCallBack_t callBack, uint32_t offset);

//-----------------------------------------------------------------------------
/**
    @Brief Initialize double link list.\n

     Linked list uses below link mechanism to make insertion and deletion simpler.\n
     (see Sentinel linked list)\n

     -------------------------------------+   \n
     |                                    |   \n
   head -> |--| -> |--| -> |--| -> |--|---|   \n
           |  |    |  |    |  |    |  |       \n
   tail <- |__| <- |__| <- |__| <- |__|<---   \n
     |                                    |   \n
     -------------------------------------|   \n

    @param[out]     pList       initialized list pointer

    @return  none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DlInit(LinkHeadTail_t* pList)
{
    pList->head = pList;
    pList->tail = pList;
}

//-----------------------------------------------------------------------------
/**
    @Brief Initializes a double link list entry.

    @param[out]  pEntry    link list entry

    @return  none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DlInitEntry(DlinkEntry_t* pEntry)
{
    pEntry->next = pEntry;
    pEntry->prev = pEntry;
}

//-----------------------------------------------------------------------------
/**
    @Brief Checks if the specified double linked list is empty.

    @param[in]  pList    double link list

    @return    true when empty, false otherwise
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static bool DlIsEmpty(const LinkHeadTail_t* pList)
{
    return (pList->head == pList);
}

//-----------------------------------------------------------------------------
/**
    @Brief Insert new entry to doubly linked list.

    @param[in]     pEntry      entry pointer to be inserted
    @param[in]     pPrev       Previous entry pointer
    @param[in]     pNext       Next entry pointer

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DlInsert(DlinkEntry_t* pEntry, DlinkEntry_t* pPrev, DlinkEntry_t* pNext)
{
    pEntry->next = pNext;
    pEntry->prev = pPrev;
    pNext->prev = pEntry;
    pPrev->next = pEntry;
}

//-----------------------------------------------------------------------------
/**
    @Brief Add new entry to next position of specified location

    @param[in]     pEntry      entry pointer to be added
    @param[in]     pLocation   location pointer

    @return        none
 **/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DlAddToNext(DlinkEntry_t* pEntry, DlinkEntry_t* pLocation)
{
    DlInsert(pEntry, pLocation, (DlinkEntry_t*)pLocation->next);
}

//-----------------------------------------------------------------------------
/**
    @Brief Add new entry to previous position  of specified location

    @param[in]     pEntry      entry pointer to be added
    @param[out]    pLocation   location pointer

    @return        none
 **/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DlAddToPrev(DlinkEntry_t* pEntry, DlinkEntry_t* pLocation)
{
    DlInsert(pEntry, (DlinkEntry_t*)pLocation->prev, pLocation);
}

//-----------------------------------------------------------------------------
/**
    @Brief Add new entry to head of list

    @param[out]     pList       list pointer
    @param[in]      pEntry      entry pointer to be added

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DlAddToHead(const LinkHeadTail_t* pList, DlinkEntry_t* pEntry)
{
    DlAddToPrev(pEntry, (DlinkEntry_t*)pList->head);
}

//-----------------------------------------------------------------------------
/**
    @Brief Add new entry to tail of list

    @param[out]     pList       list pointer
    @param[in]      pEntry      entry pointer to be added

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DlAddToTail(const LinkHeadTail_t* pList, DlinkEntry_t* pEntry)
{
    DlAddToNext(pEntry, (DlinkEntry_t*)pList->tail);
}

//-----------------------------------------------------------------------------
/**
    @Brief Adds a source list to the tail of the destination list.

    @param[in|out] pDestinationList    destination list
    @param[in]     pSourceList         source list

    @return        none
 **/
 //-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DlAddListToTail(LinkHeadTail_t* pDestinationList, const LinkHeadTail_t* pSourceList)
{
    if (DlIsEmpty(pDestinationList))
    {
        *pDestinationList = *pSourceList;
        ((DlinkEntry_t *)pDestinationList->head)->prev = pDestinationList;
    }
    else
    {
        ((DlinkEntry_t *)pDestinationList->tail)->next = pSourceList->head;
        pDestinationList->tail = pSourceList->tail;
    }

    ((DlinkEntry_t *)pDestinationList->tail)->next = pDestinationList;
}

//-----------------------------------------------------------------------------
/**
    @Brief Remove entry from list

    @param[in]      pEntry      entry pointer to be removed

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void DlRemove(DlinkEntry_t const* pEntry)
{
    ((DlinkEntry_t *)pEntry->prev)->next = pEntry->next;
    ((DlinkEntry_t *)pEntry->next)->prev = pEntry->prev;
}

//-----------------------------------------------------------------------------
/**
    @Brief Pops an entry from the head of list.

    Note : Although the entry has been popped from the list, the entry itself
          is still linked to the list entries. It is up to the caller to update
          the entry links.

    @param[in]     pList       list pointer

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void* DlPopFromHead(LinkHeadTail_t* pList)
{
    DlinkEntry_t* pEntry;

    pEntry = (DlinkEntry_t *)pList->head;

    ((DlinkEntry_t *)pEntry->next)->prev = pList;
    pList->head = pEntry->next;

    return pEntry;
}

//-----------------------------------------------------------------------------
/**
    @Brief Pops an entry from the tail of list.

    Note : Although the entry has been popped from the list, the entry itself
           is still linked to the list entries. It is up to the caller to update
           the entry links.

    @param[in]     pList       list pointer

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void* DlPopFromTail(LinkHeadTail_t* pList)
{
    DlinkEntry_t* pEntry;

    pEntry = (DlinkEntry_t *)pList->tail;

    ((DlinkEntry_t *)pEntry->prev)->next = pList;
    pList->tail = pEntry->prev;

    return pEntry;
}

ATTR_ALWAYS_INLINE static void DlMove(LinkHeadTail_t* pDestList, LinkHeadTail_t* pSrcList)
{
    if (DlIsEmpty(pSrcList))
    {
        DlInit(pDestList);
    }
    else
    {
        pDestList->head = pSrcList->head;
        pDestList->tail = pSrcList->tail;
        DlInit(pSrcList);
    }
}
//-----------------------------------------------------------------------------
/**
    @Brief Initialize single link list.\n

    Linked list uses below link mechanism to make insertion and deletion simpler.\n
   (http://www.brpreiss.com/books/opus4/html/page88.html (#b no-sentinel))

           |--|    |--|    |--|    |--|         \n
   head -> |  | -> |  | -> |  | -> |  | -> null \n
           |__|    |__|    |__|    |__|         \n
                                    ^
   tail ----------------------------|

    @param[out]     pList       initialized list pointer

    @return        none
**/
//-----------------------------------------------------------------------------
static void SlInit(LinkHeadTail_t* pList);

//-----------------------------------------------------------------------------
/**
    @Brief Checks if the specified singly linked list is empty.

    @param[in]  pList    double link list
    @return    true when empty, false otherwise

    @return        none
 */
//-----------------------------------------------------------------------------
static bool SlIsEmpty(const LinkHeadTail_t* pList);

//-----------------------------------------------------------------------------
/**
    @Brief Insert new entry to single linked list.

    @param[in]     pEntry      entry pointer to be inserted
    @param[in]     pPrev       Previous entry pointer
**/
//-----------------------------------------------------------------------------
static void SlInsert(LinkHeadTail_t* pList, SlinkEntry_t* pEntry, SlinkEntry_t* pPrev);

//-----------------------------------------------------------------------------
/**
    @Brief Add new entry to tail of single link list

    @param[out]     pList       list pointer
    @param[in]      pEntry      entry pointer to be added

    @return        none
**/
//-----------------------------------------------------------------------------
static void SlAddToTail(LinkHeadTail_t* pList, SlinkEntry_t* pEntry);

//-----------------------------------------------------------------------------
/**
    @Brief Add new entry to head of single link list

    @param[out]     pList       list pointer
    @param[in]      pEntry      entry pointer to be added

    @return        none
**/
//-----------------------------------------------------------------------------
static void SlAddToHead(LinkHeadTail_t* pList, SlinkEntry_t* pEntry);

//-----------------------------------------------------------------------------
/**
    @Brief Add a list to the tail of a single link list

    @param[out]     pDestinationList      destination list pointer
    @param[in]      pSourceList           source list pointer

    @return        none
**/
//-----------------------------------------------------------------------------
static void SlAddListToTail(LinkHeadTail_t* pDestinationList, const LinkHeadTail_t* pSourceList);

//-----------------------------------------------------------------------------
/**
    @Brief Add a list to the head of a single link list

    @param[out]     pDestinationList      destination list pointer
    @param[in]      pSourceList           source list pointer

    @return        none
**/
//-----------------------------------------------------------------------------
static void SlAddListToHead(LinkHeadTail_t* pDestinationList, const LinkHeadTail_t* pSourceList);

//-----------------------------------------------------------------------------
/**
    @Brief insert a link list to another link list after the entry

    @param[out]     pDestinationList      destination list pointer
    @param[in]      pEntry                entry pointer to be inserted after
    @param[in]      pSourceList           source list pointer

    @return        none
**/
//-----------------------------------------------------------------------------
static void SlInsertListAfterEntry(SlinkEntry_t* pEntry, LinkHeadTail_t* pDestinationList, const LinkHeadTail_t* pSourceList);

//-----------------------------------------------------------------------------
/**
    @Brief Pop a entry from head of single link list

    @param[in]     pList       list pointer

    @return        none
**/
//-----------------------------------------------------------------------------
static void* SlPopFromHead(LinkHeadTail_t* pList);

//-----------------------------------------------------------------------------
/**
    @Brief Initialize single link list.\n

    Linked list uses below link mechanism to make insertion and deletion simpler.\n
   (http://www.brpreiss.com/books/opus4/html/page88.html (#b no-sentinel))

           |--|    |--|    |--|    |--|         \n
   head -> |  | -> |  | -> |  | -> |  | -> null \n
           |__|    |__|    |__|    |__|         \n
                                    ^
   tail ----------------------------|

    @param[out]     pList       initialized list pointer

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void SlInit(LinkHeadTail_t* pList)
{
    pList->head = NULL;
    pList->tail = NULL;
}

//-----------------------------------------------------------------------------
/**
    @Brief Checks if the specified singly linked list is empty.

    @param[in]  pList    double link list
    @return    true when empty, false otherwise

    @return        none
 */
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static bool SlIsEmpty(const LinkHeadTail_t* pList)
{
    return (pList->head == NULL);
}

//-----------------------------------------------------------------------------
/**
    @Brief Insert new entry to single linked list.

    @param[in]     pList       Link list
    @param[in]     pEntry      entry pointer to be inserted
    @param[in]     pPrev       Previous entry pointer

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void SlInsert(LinkHeadTail_t* pList, SlinkEntry_t* pEntry, SlinkEntry_t* pPrev)
{
    if (pList->tail == pPrev)
    {
        pList->tail = pEntry;
    }
    pEntry->next = pPrev->next;
    pPrev->next  = pEntry;
}

//-----------------------------------------------------------------------------
/**
    @Brief Add new entry to tail of single link list

    @param[out]     pList       list pointer
    @param[in]      pEntry      entry pointer to be added

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void SlAddToTail(LinkHeadTail_t* pList, SlinkEntry_t* pEntry)
{
    if (SlIsEmpty(pList))
    {
        pList->head = pEntry;
    }
    else
    {
        ((SlinkEntry_t *)pList->tail)->next = pEntry;
    }
    pList->tail = pEntry;
    pEntry->next = NULL;
}

//-----------------------------------------------------------------------------
/**
    @Brief Add new entry to head of single link list

    @param[out]     pList       list pointer
    @param[in]      pEntry      entry pointer to be added

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void SlAddToHead(LinkHeadTail_t* pList, SlinkEntry_t* pEntry)
{
    if (SlIsEmpty(pList))
    {
        pList->tail = pEntry;
        pEntry->next = NULL;
    }
    else
    {
        pEntry->next = ((SlinkEntry_t*)pList->head);
    }
    pList->head  = pEntry;

}
//-----------------------------------------------------------------------------
/**
    @Brief Add a list to a single link list

    @param[out]     pDestinationList      destination list pointer
    @param[in]      pSourceList           source list pointer

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void SlAddListToTail(LinkHeadTail_t* pDestinationList, const LinkHeadTail_t* pSourceList)
{
    if (SlIsEmpty(pDestinationList))
    {
        *pDestinationList = *pSourceList;
    }
    else
    {
        ((SlinkEntry_t*)pDestinationList->tail)->next = (SlinkEntry_t*)pSourceList->head;
        pDestinationList->tail = pSourceList->tail;
    }
}

//-----------------------------------------------------------------------------
/**
    @Brief Add a list to a single link list

    @param[out]     pDestinationList      destination list pointer
    @param[in]      pSourceList           source list pointer

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void SlAddListToHead(LinkHeadTail_t* pDestinationList, const LinkHeadTail_t* pSourceList)
{
    if (SlIsEmpty(pDestinationList))
    {
        *pDestinationList = *pSourceList;
    }
    else
    {
        ((SlinkEntry_t*)pSourceList->tail)->next = (SlinkEntry_t*)pDestinationList->head;
        pDestinationList->head = pSourceList->head;
    }
}

//-----------------------------------------------------------------------------
/**
    @Brief Insert new entry to single linked list.

    @param[in]     pList       Link list
    @param[in]     pEntry      entry pointer to be inserted
    @param[in]     pPrev       Previous entry pointer

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void SlInsertListAfterEntry(SlinkEntry_t* pEntry, LinkHeadTail_t* pDestinationList, const LinkHeadTail_t* pSourceList)
{
    // ASSERT(pDestinationList->head != NULL);
    // ASSERT(pDestinationList->tail != NULL);
    // ASSERT(pEntry->next != NULL);
    // ASSERT(pSourceList->head != NULL);
    // ASSERT(pSourceList->tail != NULL);

    // the entry is the tail of the destination list
    if (pDestinationList->tail == pEntry)
    {
        // add source list to tail of destination list
        ((SlinkEntry_t*)pDestinationList->tail)->next = (SlinkEntry_t*)pSourceList->head;
        pDestinationList->tail = pSourceList->tail;
    }
    else
    {
        ((SlinkEntry_t*)pSourceList->tail)->next = pEntry->next;
        pEntry->next = (SlinkEntry_t*)pSourceList->head;
    }
}

//-----------------------------------------------------------------------------
/**
    @Brief Pop a entry from head of single link list

    @param[in]     pList       list pointer

    @return        none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static  void* SlPopFromHead(LinkHeadTail_t* pList)
{
    if (!SlIsEmpty(pList))
    {
        SlinkEntry_t* pEntry;

        pEntry = (SlinkEntry_t*)pList->head;
        pList->head = pEntry->next;
        return pEntry;
    }
    else
    {
        return NULL;
    }
}

//-----------------------------------------------------------------------------
/**
    @Brief Peak at head entry of single link list

    @param[in]     pList       list pointer

    @return        pEntry      single list entry, NULL if empty
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static  void* SlPeekHead(const LinkHeadTail_t* pList)
{
    if (!SlIsEmpty(pList))
    {
        SlinkEntry_t* pEntry;

        pEntry = (SlinkEntry_t*)pList->head;
        return pEntry;
    }
    else
    {
        return NULL;
    }
}

//-----------------------------------------------------------------------------
/**
    @Brief Peak at next entry of single link list

    @param[in]     pEntry      single list entry

    @return        pEntry      single list entry, NULL if empty
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static  void* SlPeekNext(const SlinkEntry_t* pEntry)
{
    SlinkEntry_t* pNext = (SlinkEntry_t*)pEntry->next;
    return pNext;
}

//-----------------------------------------------------------------------------
/**
    @Brief remove entry of single link list

    @param[out]     pList                 destination list pointer
    @param[in]      pEntry                entry pointer to be removed
    @param[in]      pPrev                 prev entry pointer

    @return        N/A
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void SlRemove(LinkHeadTail_t* pList, const SlinkEntry_t* pEntry, SlinkEntry_t* pPrev)
{
    pPrev->next = pEntry->next;
    if (pEntry->next == NULL)
    {
        pList->tail = pPrev;
    }
}

ATTR_ALWAYS_INLINE static void SlMove(LinkHeadTail_t* pDestList, LinkHeadTail_t* pSrcList)
{
    if (SlIsEmpty(pSrcList))
    {
        SlInit(pDestList);
    }
    else
    {
        pDestList->head = pSrcList->head;
        pDestList->tail = pSrcList->tail;
        SlInit(pSrcList);
    }
}

#ifdef __cplusplus
}
#endif
