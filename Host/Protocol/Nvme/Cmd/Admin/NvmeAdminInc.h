/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
/*
//! @file
//! @brief Shared variables declaration
//!
    FILE:   NvmeAdminInc.h

    BRIEF:  SSSTC MODIFIED dedicated version for VAIL
            Shared Memory Addressing Define

    STRUCTURE

*/
//
//=============================================================================
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
//#include "LinkList.h"


/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define ADMIN_TRIM_PERF_EN                          (TRUE)
#define ADMIN_VERLAP_COUNTER_EN                     (TRUE)
#if ADMIN_TRIM_PERF_EN == TRUE
#define ADMIN_PERF_REQ()                            (gAdminIfMgr.perfReqCnt++)
#define ADMIN_PERF_DONE()                           (gAdminIfMgr.perfReqCnt--)
#else
#define ADMIN_PERF_REQ()
#define ADMIN_PERF_DONE()
#endif

#if ADMIN_VERLAP_COUNTER_EN == TRUE
#define ADMIN_OVERLAP_REQ()                         (gAdminIfMgr.adminOverlapCnt++)
#define ADMIN_OVERLAP_DONE()                        (gAdminIfMgr.adminOverlapCnt--)
#else
#define ADMIN_OVERLAP_REQ()
#define ADMIN_OVERLAP_DONE()
#endif
/***********************************************************************************
*                                                                                  *
* Type Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/



//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------

