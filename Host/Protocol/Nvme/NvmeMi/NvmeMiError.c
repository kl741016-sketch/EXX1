// =================================================================================
//
//  Copyright (C) 2022 Marvell International Ltd.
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
* @file NvmeMiError.c
*
* The NVMe-MI Error Handling module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "Debug.h"
#include "SysTypes.h"
#include "Cpu.h"
#include "NvmeMi.h"
#include "NvmeMiError.h"
#include "HalNvmeCent.h"
#include "HalNvmeMi.h"
#include "IdlePowerDown.h"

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

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/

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
extern NvmeMiMgr_t gMiMgr[cMaxPortType+1];
extern NvmeMiCtx_t gMiErrRecvBuf;
extern uint16_t gRecvVdmMsg;

uint32_t gVdmIbRecvFlag = FALSE;

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/
extern Error_t PcieVdmRecvIbMsg(uint16_t portId);

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief NVMe-MI error message handling.

    @param[in]  irqId      Error message irq id.
    @param[in]

    @return    IrqHandler_t
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeMiError_IrqHandling(uint32_t irqId)
{
    Error_t error = cEcNoError;
    uint32_t vdmIntStatus = HalNvmeMi_GetIntrStatus();
    //NvmeMiCtx_t miCtx;
    //NvmeMiXferPortType_t xferPortType = cPcieVdm;

    HalNvme_CentralControlClearInterrupt(cNvmeIntrMsgIf);

    Debug_Log(cLogNvmeMI, cLogDebug, ("VDM Irq: 0x%x\n", vdmIntStatus));

    if (gIdleFlag) gIdleFlag = FALSE;

#if 1
    //D_PRINTF("*");

    if (vdmIntStatus & cIntIbError)
    {
        Debug_Log(cLogNvmeMI, cLogError, ("VDM ERROR Irq: 0x%x\n", vdmIntStatus));
        //ASSERT(0);

        #if 1
        {
            NvmeMiMgr_t* pMiMgr = &gMiMgr[cMaxPortType];
            uint32_t payloadSize = 0x0;
            uint32_t msgCnt = 0x0;

            MEM_SET(&gMiErrRecvBuf, 0x0, sizeof(NvmeMiCtx_t));
            gMiErrRecvBuf.msgInfo.portId = cInbound0;
            pMiMgr->miMctpOps.xferInfo = &gMiErrRecvBuf.msgInfo;

            /// Receive MCTP Packet
            Mctp_MsgRecvHandler(&pMiMgr->miMctpOps, &pMiMgr->mctpMsgList);
            HalNvme_CentralControlClearInterrupt(cNvmeIntrMsgIf);

            #if 0
            /// Check MI command is available
            msgCnt = Mctp_GetMsgCnt(&pMiMgr->mctpMsgList);
            if (msgCnt)
            {
                /// Allocate MI command buffer
                payloadSize = Mctp_GetMsgPloadSize(&pMiMgr->mctpMsgList);
                // miCtx.msg.payload = MEM_AllocBuffer(payloadSize, 0x4);
                //miCtx.msg.ploadSize = 0;
                // ASSERT(NULL != miCtx.msg.payload);

                /// Read MI command context
                error = NvmeMiReadMsg(pMiMgr, &gMiErrRecvBuf, 0);
                // if (cEcNoError == error)
                // {
                //     /// MI command handle
                //     error = NvmeMi_ProcessCmd(pMiMgr, &gMiErrRecvBuf);
                // }
                // MEM_FreeBuffer(miCtx.msg.payload);
            }
            #endif
        }
        #endif
    }

    if (vdmIntStatus & cIntIbP0ReceivedMsg)
    {
        gVdmIbRecvFlag = TRUE;
        HalNvmeMi_EnIntr(cIntIbP0ReceivedMsg, DISABLE);
        HalNvmeMi_ClearIntrStatus(cIntIbP0ReceivedMsg);
        HalNvme_CentralControlClearInterrupt(cNvmeIntrMsgIf);
    }

#endif

#if 0
    if (HalNvmeMi_IsIbP0ReceiveMsg())
    {
        PcieVdmRecvIbMsg(cInbound0);
        HalNvmeMi_ClearIntrStatus(cIntIbP0ReceivedMsg);

        HalNvme_CentralControlClearInterrupt(cNvmeIntrMsgIf);
        return;
    }
#endif
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/

