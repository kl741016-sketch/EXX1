//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

#ifndef _EHSM_64_H_
#define _EHSM_64_H_

// #include "Typedef.h"

// eHSM 64-bit DMA mapping values.  If bit 63 is set then the lower 32-bit
// address is a direct physical memory address.  If it is unset then the address
// is virtual
#define DIRECT_ADDR_MAPPING 0x80000000
#define EHSM_MAIN_FW_MASK              0x000003F0

typedef struct _LINKED_LIST_NODE64
{
    U32 TransferAddr_Lo; // lower 32-bit address for the transfer buffer for current node
    U32 TransferAddr_Hi; // high 32-bit address for the transfer buffer for current node
    unsigned long long int transferLenWords;
    //struct _LINKED_LIST_NODE64 *pNext;  // NULL pointer for ending node
    UINT64_T pNext;                  // pNext is a 64-bit pointer to the next linked list item
    unsigned long long int reserved; // 64-bit reserved field
} LINKED_LIST_NODE64;                // 8 32-bit-words

UINT32_T eHSM_ReadReg32(UINT64_T addr);
#endif
