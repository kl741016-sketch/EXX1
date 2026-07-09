//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/****************************************************************************************
*                                                                                       *
* This file contains the definitions for the callbacks a firmware image should          *
* implement when linking in the TIM library                                             *
*****************************************************************************************/
// #include "Typedef.h"
#include "SysTypes.h"

typedef UINT32_T (*CbGET_CPU_ID)();
typedef UINT32_T (*CbeHSM_Command)();
typedef UINT8_T *(*CbSecurityConvertAddr)(UINT8_T *buffer, UINT32_T cpuID);
typedef UINT32_T (*CbGET_EHSM_BASE_ADDR)();
typedef VOID_PTR (*CbAllocateBuffer)(UINT32_T bufferSize);
typedef void (*CbDeallocateBuffer)(VOID_PTR pBuffer);
#if eHSM == 64
typedef UINT32_T(*CbCSR_READ32)(UINT64_T ptr);
#endif

struct TIMlib_Callbacks_s
{
    CbGET_CPU_ID GET_CPU_IDHandler;
    CbeHSM_Command eHSM_CommandHandler;
    CbSecurityConvertAddr SecurityConvertAddrHandler;
    CbGET_EHSM_BASE_ADDR GET_EHSM_BASE_ADDRHandler;
    CbAllocateBuffer AllocateBufferHandler;
    CbDeallocateBuffer DeallocateBufferHandler;
    //
#if eHSM == 64
    CbCSR_READ32 CSR_READ32Handler;
#endif
};

UINT32_T GET_CPU_ID();
UINT32_T eHSM_Command();
UINT8_T *SecurityConvertAddr(UINT8_T *pBuffer, UINT32_T cpuID);
UINT32_T GET_EHSM_BASE_ADDR();
VOID_PTR AllocateBuffer(UINT32_T bufferSize);
void DeallocateBuffer(VOID_PTR pBuffer);
#if eHSM == 64
UINT32_T CSR_READ32(UINT64_T ptr);
#endif
