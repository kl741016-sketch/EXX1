//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

#ifndef _EHSM_32_H_
#define _EHSM_32_H_

// #include "Typedef.h"

#define EHSM_MAIN_FW_MASK              0x000001F0
// Linked list struct.
struct DTD_S
{
    unsigned int transfer_address; // to/from address
    unsigned int transfer_size;    // words to transfer
    unsigned int next;             // pointer to next (or 0)
    unsigned int reserved;         // padding (should be 0)
};
typedef struct DTD_S DTD_T;

UINT32_T eHSM_ReadReg32(UINT32_T addr);

#endif
