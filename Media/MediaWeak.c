// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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
//! @file MediaWeak.c
//! @brief Source file for Media.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "NandPkg.h"
#include "HalTimer.h"
#include "Debug.h"
#include "Media.h"
#include "HalCpu.h"
#include "MediaIpc.h"
#include "FclLibFlc.h"
#include "SharedVarsSoc.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
#define GET_NAND_TOPO_TIMEOUT_CNT         20000000
#define GET_FLC_TOPO_TIMEOUT_CNT          10000000
#define GET_DSM_INFO_TIMEOUT_CNT          10000000


#define GET_NAND_TOPO_TIMEOUT_US          4000
#define GET_FLC_TOPO_TIMEOUT_MS           8000
#define GET_DSM_INFO_TIMEOUT_US           200000 // 16000 //(8000)

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
ATTR_WEAK EcuAuFmt_t gEcuFmtList[cMediaAuEcuFmtEnd];

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
extern Fcl_t gFcl;

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief - One time initialization of DSM module.\n
    Global settings for DSM, CPU0 Core0 will do this job, other Backend cores(CPU0 Core1/2/3)
    only initialize DSM Queues by itself

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void FclLib_DsmInit(void) // ATTR_WEAK
{
    TimerTick_t DsmInitTime;
    TimerTick_t lastTick;
    lastTick = HalTimer_ReadGlobalTimerTick();

    do
    {
        if (smMediaFctInitInfo == 1)
        {
            DsmInitTime = HalTimer_GetElapsedTimeUsec(lastTick);
            Debug_Log(cLogMediaFlc, cLogInfo, ("Get the DSM info from BE Core0 done! DsmInitTime=%d%d (usec)\n",U64_TO_U32_H(DsmInitTime), U64_TO_U32_L(DsmInitTime)));
            break;
        }

        if (HalTimer_GetElapsedTimeUsec(lastTick) >= GET_DSM_INFO_TIMEOUT_US) // workaround for the timeout issue
        {
            Debug_Log(cLogMediaNandCh, cLogError, ("Error: Get the DSM info from BE Core0 timeout!\n"));
            break;
            // ASSERT(FALSE);
        }
    } while (TRUE);
}

//-----------------------------------------------------------------------------
/**
    @brief - One time initialization.\n
    1. This fuction only provide the function name, not the implement.
    The core0 of CPU1 has been implement the function, other core only need the function name.
    The purpose prevent the link error when the fucntion is called by MdlFctInit function which is compliered by both cores.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void FclLib_NfidInit(void)
{
    Debug_Log(cLogMedia, cLogInfo, ("Msg:No NFID!\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief - FCT One time initialization.\n

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void FclLib_FctInit(void)
{
    Debug_Log(cLogMedia, cLogInfo, ("Msg:No FCT TOP!\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief - NandPkg One time initialization.\n
    CPU1 CORE0 do the nand discover flow, anther cores do not do that flow, but
    the anther cores need to know the nand flash topo which scan by cpu1, core0,
    than, cpu0, core0 send the nand flash topo information to anther cores throngh
    the IPC

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void FclLib_NandPkgInit(void)
{
    TimerTick_t lastTick;
    lastTick = HalTimer_ReadGlobalTimerTick();

    // BE Core1-3 get the NAND physical information through the IPC queue
    do
    {
        IpcAdminCmdEntry_t* pAdminCmd = (IpcAdminCmdEntry_t*)HalIpcc_PopConsumerQueueEntry(gBeIpccCqMgr[cBwBx_CqSyncCmd], sizeof(IpcAdminCmdEntry_t));

        if (pAdminCmd != NULL)
        {
            if (cIpcOpcBeNandInfo == pAdminCmd->internal.opc)
            {
                MEM_COPY((void *)&gFcl.nandPkgTopoInfo, ((uint32_t*)pAdminCmd->internal.msg[0]), sizeof(NandPkgTopInfo_t));

                // Update read pointer
                HalIpcc_UpdateConsumerQueueRdPtr(gBeIpccCqMgr[cBwBx_CqSyncCmd], sizeof(IpcAdminCmdEntry_t));
                Debug_Log(cLogMediaFlc, cLogInfo, ("Get the NAND info from BE!\n"));
                break;
            }
            else
            {
                Debug_Log(cLogMediaNandCh, cLogError, ("FclLib_NandPkgInit|%d\n", pAdminCmd->internal.opc));
                ASSERT(FALSE);
            }
        }

        // if (HalTimer_GetElapsedTick(lastTick) >= GET_NAND_TOPO_TIMEOUT_CNT)
        if (HalTimer_GetElapsedTimeMsec(lastTick) >= GET_NAND_TOPO_TIMEOUT_US)
        {
            Debug_Log(cLogMediaNandCh, cLogError, ("Error: Get the NAND info from BE Core0 timeout!\n"));
            ASSERT(FALSE);
        }
    } while (TRUE);
}

//-----------------------------------------------------------------------------
/**
    @brief - FLC One time initialization.\n
    CPU1 CORE0 do the ssd memory allocation flow, anther cores do not do that flow, but
    the anther cores need to know the memory infor which allocat by core0,
    than,core0 send the ssd memory topo information to anther cores throngh
    the IPC

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void FclLib_FlcInit(void)
{
    TimerTick_t lastTick;
    lastTick = HalTimer_ReadGlobalTimerTick();

    // BE Core1-3 get the SSD table information through the IPC queue
    do
    {
        IpcAdminCmdEntry_t* pAdminCmd = (IpcAdminCmdEntry_t*)HalIpcc_PopConsumerQueueEntry(gBeIpccCqMgr[cBwBx_CqSyncCmd], sizeof(IpcAdminCmdEntry_t));

        if (pAdminCmd != NULL)
        {
            if (cIpcOpcBeFlcInfo == pAdminCmd->internal.opc)
            {
                MEM_COPY((void *)&gFcl.flcTopInfo, ((uint32_t*)pAdminCmd->internal.msg[0]), sizeof(FclLibFlcInfo_t));

                // Update read pointer
                HalIpcc_UpdateConsumerQueueRdPtr(gBeIpccCqMgr[cBwBx_CqSyncCmd], sizeof(IpcAdminCmdEntry_t));
                Debug_Log(cLogMediaFlc, cLogInfo, ("Get SsdInfo BE done!\n"));
                break;
            }
            else
            {
                Debug_Log(cLogMediaNandCh, cLogError, ("FclLib_FlcInit|%d\n", pAdminCmd->internal.opc));
                ASSERT(FALSE);
            }
        }

        if (HalTimer_GetElapsedTick(lastTick) >= GET_FLC_TOPO_TIMEOUT_CNT)
        {
            Debug_Log(cLogMediaFlc, cLogError, ("Error: Get the ssd info from BE Core0 timeout!\n"));
            ASSERT(FALSE);
        }
    } while (TRUE);

    FclLib_SetupFlcSsdTable(WRITE_SSD_NUM_PER_CORE, READ_SSD_NUM_PER_CORE);
}

//-----------------------------------------------------------------------------
/**
    @brief - Ecu One time initialization.\n
    1. This fuction only provide the function name, not the implement.
    The core0 of CPU1 has been implement the function, other core only need the function name.
    The purpose prevent the link error when the fucntion is called by MdlFctInit function which is compliered by both cores.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void FclLib_EcuInit(void)
{
    TimerTick_t lastTick;
    lastTick = HalTimer_ReadGlobalTimerTick();

    // BE Core1-3 get the SSD table information through the IPC queue
    do
    {
        IpcAdminCmdEntry_t* pAdminCmd = (IpcAdminCmdEntry_t*)HalIpcc_PopConsumerQueueEntry(gBeIpccCqMgr[cBwBx_CqSyncCmd], sizeof(IpcAdminCmdEntry_t));

        if (pAdminCmd != NULL)
        {
            if (cIpcOpcBeEcuAuFmtInfo == pAdminCmd->internal.opc)
            {
                MEM_COPY((void *)&gFcl.fclEcuMaxAuSize, ((uint32_t*)pAdminCmd->internal.msg[0]), (sizeof(gFcl.fclEcuMaxAuSize)));
                MEM_COPY((void *)&gFcl.flcEcuAuFmtInfo, ((uint32_t*)pAdminCmd->internal.msg[1]), (sizeof(gFcl.flcEcuAuFmtInfo)));

                // Update read pointer
                HalIpcc_UpdateConsumerQueueRdPtr(gBeIpccCqMgr[cBwBx_CqSyncCmd], sizeof(IpcAdminCmdEntry_t));
                Debug_Log(cLogMediaFlc, cLogInfo, ("Get ECU AUFmt from BE Core0 done!\n"));
                break;
            }
            else
            {
                Debug_Log(cLogMediaNandCh, cLogError, ("FclLib_EcuInit|%d\n", pAdminCmd->internal.opc));
                ASSERT(FALSE);
            }
        }

        if (HalTimer_GetElapsedTimeMsec(lastTick) >= GET_FLC_TOPO_TIMEOUT_MS)
        {
            Debug_Log(cLogMediaFlc, cLogError, ("Error: Get ECU from BE Core0 timeout!\n"));
            ASSERT(FALSE);
        }
    } while (TRUE);
}

//-----------------------------------------------------------------------------
/**
    @brief One-time initialization of Backend Data Storage(BDS).\n

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void FclLib_BdsInit(void)
{
    Debug_Log(cLogMedia, cLogInfo, ("Msg:No BDS!\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief configure the FCT soft reset, after doing these, the FCT will be reset.

    @param[in] none

    @return    none
**/
//-----------------------------------------------------------------------------
void FclLib_FctSoftReset(void)
{
    Debug_Log(cLogMedia, cLogInfo, ("Msg:No FCT soft reset is handled by this core!\n"));
}
