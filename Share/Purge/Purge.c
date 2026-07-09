// ============================================================================
//
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
/*
    This computer program contains confidential and proprietary information,
    and may NOT be reproduced or transmitted, in whole or in part, in any form,
    or by any means electronic, mechanical, photo-optical, or otherwise, and
    may NOT be translated into another language without the express written
    permission from LITEON Corporation.
*/
// ==        Copyright (c) LITEON Corporation  -  All rights reserved        ==
//
#include "MemorySection.h"
MODULE_SECTION_DRAM
#include "MessageTypes.h"
#include "Purge.h"



//=============================================================================
//
//! @file
//! @brief recliamUnit Manager API header
//!
//=============================================================================
	
//-----------------------------------------------------------------------------
//	Include files:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------



//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/*
  Description : HOST can handle function
*/
//-----------------------------------------------------------------------------
static void Purge_NOR(U64 PurgeBitMap)
{
}




#if _CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN
static void Purge_CPU0(U64 PurgeBitMap)
{
    //TODO: UNCT need modify.....
    //TODO: Need to clarify purge function usage
    //if (PurgeBitMap & PURGE_HOST_UNCT)      UNCT_CHECK_DO_RESET();
    if (PurgeBitMap & PURGE_MASK_NOR)       Purge_NOR(PurgeBitMap);
    //if (PurgeBitMap & PURGE_LOGINFO_ERROR) HandleErrorLogInit(cInitSyncForce);
    //if (PurgeBitMap & PURGE_LOGINFO_SMART) HandleSmartLogInit(cInitSyncForce);
    if (PurgeBitMap & PURGE_MASK_USER_DATA)
    {
        MsgFormat_t  formatMsg;

        formatMsg.secureType  = (PurgeBitMap & PURGE_USER_SECURITY) ? PURGE_SEC_FOBFORMAT : PURGE_SEC_DEFAULT;
        formatMsg.type        = (PurgeBitMap & PURGE_USER_COMPLETE) ? PURGE_FORMAT_ERASEALL : PURGE_FORMAT_ERASEUSED;
        //formatMsg->laaStartH   = 0;
        //formatMsg->laaStartL   = 0;
        //formatMsg->laaEndH     = 0xffffffff;
        //formatMsg->laaEndL     = 0xffffffff; // (last laa is not included)
        //formatMsg->timeStamp   = HalTimer_ReadTick();

        /*while (formatMsg->hdr.b.status != cMsgCompleted)
        {
            HalTimer_DelayMsec(200);
        }*/
    }
}
#endif

tPG_ERR Purge_Center(U64 PurgeBitMap)
{
    tPG_ERR error = PURGE_ERR_NON;

#if _CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN
    U32      timer = 0;

    if (PurgeBitMap & PURGE_MASK_CPU0)
    {
        Purge_CPU0(PurgeBitMap);
        BIT_CLR(PurgeBitMap, PURGE_MASK_CPU0);
    }

    if (PurgeBitMap)
    {
        //MsgPG_t* pHcmdMsg;

        //pHcmdMsg = (MsgPG_t*)Ipc_GetExtendMsg(cMcPurge);
        //pHcmdMsg->pgBmp = PurgeBitMap;

       //TODO Send Purge msg to other core
    }
#elif _CPU_FUNC_ == CPU_FUNC_LUT_MAIN
    //Purge_Core(PurgeBitMap);
    //Purge_NAND(PurgeBitMap);
    //Purge_NOR(PurgeBitMap);
    //Purge_SysInfo(PurgeBitMap);
#endif

    return error;
}

