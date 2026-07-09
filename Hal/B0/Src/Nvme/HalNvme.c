//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file HalNvme.c
//! @brief NVMe Command handler implementation
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_ITCM

#include "MrvlGen.h"
#include "ArmIntrinsics.h"
#include "HalNvmeCsrm.h"
#include "RegNvmeDatm.h"
#include "RegNvmeBsrm.h"
#include "HalNvmeDatm.h"
#include "HalNvmeBsrm.h"
#include "HalNvmeCreg.h"
#include "HalNvmeController.h"
#include "HalNvmeCent.h"
#include "HalNvme.h"
#include "HalCpu.h"
#include "NvmeSramData.h"
#include "HalNvmeCmdf.h"
#include "HalTimer.h"
#include "RegNvmeStsm.h"
#include "MemIo.h"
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
#define WAIT_FIFO_TIMEOUT_USEC              (10000)
#define NVME_VOID

#define CHECK_INPUT_PTR(ptr, ret)           do\
{                                             \
    if (NULL == (ptr))                        \
    {                                         \
        return (ret);                         \
    }                                         \
} while(0)

#define HW_IO_DW0_CD                        (BIT(3))
#define HW_IO_DW0_MC                        (BIT(5))
#define HW_IO_DW11_MULTICHUNK_MASK          (0x38F80000)
#define HW_IO_DW15_REMAINING_BLOCK_OFFSET   (16)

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
static void ConstructCqEntry(uint16_t cmdId, NvmeSdb_t const* pSdbBuf, NvmeManualCqeMode_t cqeMode, uint32_t reqId, StatManagerFifoWritePort_t fifo[]);
static uint32_t GetFreeMcqIndex(void);
static void ReleaseAdminCommand(uint32_t adminCmdIndex);
static void ReleaseIoCommand(uint16_t ioCommandIndex, bool isCommandActivated);
static ATTR_ALWAYS_INLINE Error_t ActivateIoDataTransfer(const XferRequest_t* pRequest, uint16_t ioCmdIndex);
static ATTR_ALWAYS_INLINE Error_t FwiaActivateIoDataTransfer(const XferRequest_t* pRequest, HalFwQueueMgr_t *pQueueInfo);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
uint32_t mcqInUseBitmap = 0;     ///< MCQ in use bitmap, (0 means not used, 1 means that may be used, should look at MCQ_DONE HW register)
uint32_t gCABMRecord[NUMBER_OF_HW_IO_CMD / 32];

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief Reqeust Data transfer for an Admin command

    @param[in] pRequest     data transfer request structure

    @return    Error_t
**/
//-----------------------------------------------------------------------------
IDS_CODE
Error_t HalNvme_TransferAdminCmdData(const XferRequest_t* pRequest)
{
    uint16_t cmdIndex = pRequest->attr.b.cmdId;
    uint16_t funId = pRequest->attr.b.fid;
    volatile NvmeHwAdmCmd_t*  pHwAdmCmd = HalNvme_CsrmGetHwAdminCmdEntry(cmdIndex);

    CHECK_INPUT_PTR(pHwAdmCmd, cEcOutOfRange);

    pHwAdmCmd->AB = 0;                                          // it may be set in somewhere
    pHwAdmCmd->RWMODE = (uint32_t)pRequest->attr.b.direction;   // Read/Write operation, 0 = Read, 1 = Write.
    pHwAdmCmd->SM = pRequest->attr.b.sizeMode;                  // unit of NDW, 0 = DW, 1 = byte
    pHwAdmCmd->RM = 1;
    pHwAdmCmd->WM = 1;                                          // Use SSD
    pHwAdmCmd->JU = 1;                                          // Use R1.0 type SSD
    pHwAdmCmd->POINTER = (uint32_t)pRequest->bufDesc.ssdIndex;
    pHwAdmCmd->NDW = pRequest->xferCount;                       // Transfer Count, unit is specified in SM
    pHwAdmCmd->FID = funId;

    //Activate Admin Command data transfer
    HalNvme_DatmActivateAdminCommand(cmdIndex);

    return cEcNoError;
}

IDS_CODE
/*Error_t HalNvme_TransferTrimData(const XferRequest_t* pRequest)
{
    uint16_t ioCmdIndex = pRequest->attr.b.cmdId;
    uint16_t cmdIndex = 0;
    uint16_t funId = pRequest->attr.b.fid;

    cmdIndex = HalNvme_DatmGetAvailableAdminCommandIndex();
    HalNvme_DatmSetAdminCommandCiabm(cmdIndex);

    volatile NvmeHwAdmCmd_t*  pHwAdmCmd = HalNvme_CsrmGetHwAdminCmdEntry(cmdIndex);
    volatile NvmeHwIoCmd_t*      pHwIoCmd  = (NvmeHwIoCmd_t*) &rNvmeHwIoCmd[ioCmdIndex];

    CHECK_INPUT_PTR(pHwAdmCmd, cEcOutOfRange);

    pHwAdmCmd->PRP1_LO = pHwIoCmd->PRP1_LO;
    pHwAdmCmd->PRP1_HI = pHwIoCmd->PRP1_HI;
    pHwAdmCmd->PRP2_LO = pHwIoCmd->PRP2_LO;
    pHwAdmCmd->PRP2_HI = pHwIoCmd->PRP2_HI;


    pHwAdmCmd->AB = 0;                                          //it may be set in somewhere
    pHwAdmCmd->RWMODE = (uint32_t)pRequest->attr.b.direction;   // Read/Write operation, 0 = Read, 1 = Write.
    pHwAdmCmd->RM = 1;
    pHwAdmCmd->WM = 1;                                          // Use SSD
    pHwAdmCmd->JU = 1;                                          // Use R1.0 type SSD
    pHwAdmCmd->POINTER = (uint32_t)pRequest->bufDesc.ssdIndex;
    pHwAdmCmd->NDW = pRequest->xferCount;                       // Transfer DW Count
    pHwAdmCmd->FID = funId;

    //Activate Admin Command data transfer
    HalNvme_DatmActivateAdminCommand(cmdIndex);

    return cEcNoError;
}*/

uint16_t HalNvme_TransferTrimData(const XferRequest_t* pRequest)
{
    uint16_t ioCmdIndex = pRequest->attr.b.cmdId;
    uint16_t cmdIndex = 0;
    uint16_t funId = pRequest->attr.b.fid;

    cmdIndex = HalNvme_DatmGetAvailableAdminCommandIndex();

    HalNvme_DatmSetAdminCommandCiabm(cmdIndex);

    volatile NvmeHwAdmCmd_t*  pHwAdmCmd = HalNvme_CsrmGetHwAdminCmdEntry(cmdIndex);
    volatile NvmeHwIoCmd_t*      pHwIoCmd  = (NvmeHwIoCmd_t*) &rNvmeHwIoCmd[ioCmdIndex];

    //CHECK_INPUT_PTR(pHwAdmCmd, cEcOutOfRange);
    if(pHwAdmCmd == NULL)
    {
        ASSERT(0);
    }

    pHwAdmCmd->PRP1_LO = pHwIoCmd->PRP1_LO;
    pHwAdmCmd->PRP1_HI = pHwIoCmd->PRP1_HI;
    pHwAdmCmd->PRP2_LO = pHwIoCmd->PRP2_LO;
    pHwAdmCmd->PRP2_HI = pHwIoCmd->PRP2_HI;


    pHwAdmCmd->AB = 0;                                          //it may be set in somewhere
    pHwAdmCmd->RWMODE = (uint32_t)pRequest->attr.b.direction;   // Read/Write operation, 0 = Read, 1 = Write.
    pHwAdmCmd->RM = 1;
    pHwAdmCmd->WM = 1;                                          // Use SSD
    pHwAdmCmd->JU = 1;                                          // Use R1.0 type SSD
    pHwAdmCmd->POINTER = (uint32_t)pRequest->bufDesc.ssdIndex;
    pHwAdmCmd->NDW = pRequest->xferCount;                       // Transfer DW Count
    pHwAdmCmd->FID = funId;

    //Activate Admin Command data transfer
    HalNvme_DatmActivateAdminCommand(cmdIndex);

    return cmdIndex;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the HW IO SRAM fields per command index, DW index and mask

    @param[in] cmdIndex         Command Index
    @param[in] dwIndex          DW index in selected HW IO SRAM entry per cmdIndex
    @param[in] data             data to be written into the HW IO SRAM per mask
    @param[in] mask             mask the data bits

    @return    error codes      If success, return cEcNoError
                                If fail, return cEcOutOfResources.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ProgramHwIoSramByFifo(uint32_t cmdIndex, uint32_t dwIndex, uint32_t data, uint32_t mask)
{
    if ((cmdIndex >= NUMBER_OF_HW_IO_CMD) || (dwIndex >= sizeof(NvmeHwIoCmd_t) / 4))
    {
        return cEcOutOfResources;
    }

    volatile uint32_t*  pHwIoCmd = (volatile uint32_t*)HalNvme_CsrmGetHwIoCmdEntry(cmdIndex);

    pHwIoCmd[dwIndex] &= ~mask;
    pHwIoCmd[dwIndex] |= (data & mask);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Swap the HW IO SRAM ELBATM field for WA

    @param[in] cmdIndex         Command Index

    @return    error codes      If success, return cEcNoError
                                If fail, return cEcOutOfResources.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_SwapHwIoSramElbatm(uint32_t cmdIndex)
{
    if (cmdIndex >= NUMBER_OF_HW_IO_CMD)
    {
        return cEcOutOfResources;
    }

    rNvmeHwIoCmd[cmdIndex].ELBAT = Mrvl_SwapEndianness16Bit(rNvmeHwIoCmd[cmdIndex].ELBAT);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Request Data transfer for an I/O command

    @param[in] pRequest     data transfer request structure

    @return    error codes   If success, return cEcOutOfResources
                             If fail, return cEcOutOfResources.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_TransferIoCmdDataByFifo(const XferRequest_t* pRequest)
{
    bool bTimeout;
    Error_t ret;
    uint16_t cmdIndex = pRequest->attr.b.cmdId;

    // Wait In-Order Activation FIFO Resource Available for 10ms, Or timeout
    ret = ActivateIoDataTransfer(pRequest, cmdIndex);
    if(ret == cEcOutOfResources)
    {
        Mrvl_WaitUntil(((ret = ActivateIoDataTransfer(pRequest, cmdIndex)) == cEcNoError), WAIT_FIFO_TIMEOUT_USEC, &bTimeout);
        if(bTimeout == true)
        {
            //HalNvme_DebugDump(Debug_Printf, cDumpNvmeAll);
        }
    }

    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief Transfers data from device to host via the IDS buffer.

    @param[in] pRequest     data transfer request structure

    @return    error codes   If success, return cEcOutOfResources
                             If fail, return cEcOutOfResources.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_TransferHwllReadDataByFifo(const XferRequest_t* pRequest)
{
    bool bTimeout;
    Error_t ret;
    uint16_t cmdIndex = pRequest->attr.b.cmdId;

    ret = ActivateIoDataTransfer(pRequest, cmdIndex);
    if(ret == cEcOutOfResources)
    {
        Mrvl_WaitUntil(((ret = ActivateIoDataTransfer(pRequest, cmdIndex)) == cEcNoError), WAIT_FIFO_TIMEOUT_USEC, &bTimeout);
        if(bTimeout == true)
        {
            //HalNvme_DebugDump(Debug_Printf, cDumpNvmeAll);
        }
    }

    return ret;
}
//-----------------------------------------------------------------------------
/**
    @brief  Push the manual cq request to manual cq fifo

    @param[in]  cmdId               hardware command identifier, only available for IO command in HW I O CQE mode
    @param[in]  pSdb                Status data buffer pointer
    @param[in]  cqeMode             CQE mode
    @param[in]  pMcqId              MCQ Id pointer
    @param[in]  pFifo               State Manager FIFO pointer

    @return     Error code          cEcNoError: No Error
                                    cEcOutOfResources: No available MRQ entry
**/
//-----------------------------------------------------------------------------
IDS_CODE
void HalNvme_PostNvmeCqByFifo(uint32_t cmdId,const NvmeSdb_t *pSdb, NvmeManualCqeMode_t cqeMode, uint32_t mcqIndex, uint32_t* pFifo)
{
    ConstructCqEntry(cmdId, pSdb, cqeMode, mcqIndex, (StatManagerFifoWritePort_t *)pFifo);

    rNvmeMrFifo0[0] = pFifo[0];
    rNvmeMrFifo0[1] = pFifo[1];
    rNvmeMrFifo0[2] = pFifo[2];
    rNvmeMrFifo0[3] = pFifo[3];
}

IDS_CODE
void HalNvme_RepostNvmeCqByFifo(uint32_t* pFifo)
{
    rNvmeMrFifo0[0] = pFifo[0];
    rNvmeMrFifo0[1] = pFifo[1];
    rNvmeMrFifo0[2] = pFifo[2];
    rNvmeMrFifo0[3] = pFifo[3];
}

//-----------------------------------------------------------------------------
/**
    @brief Request Data transfer for an I/O command through Nvme Fwia

    @param[in] pRequest     data transfer request structure
    @param[in] pQueueInfo   SQ information

    @return    Error code   cEcNoError: No Error
                            cEcInvalidParameter: Null pointer
                            cEcOutOfResources: No valid entry
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_TransferIoCmdDataByFwia(const XferRequest_t* pRequest, HalFwQueueMgr_t *pQueueInfo)
{
    CHECK_INPUT_PTR(pRequest, cEcInvalidParameter);
    CHECK_INPUT_PTR(pQueueInfo, cEcInvalidParameter);

    uint16_t cmdIndex = pRequest->attr.b.cmdId;

    // NvmeFwiaFwllXferEntry_t *pCmd = (NvmeFwiaFwllXferEntry_t *)HalNvme_FwiaRequestSqEntry(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t));
    NvmeFwiaFwllXferEntry_t *pCmd = (NvmeFwiaFwllXferEntry_t *)HALNVME_FWIA_REQ_SQ_ENTRY(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t));
    if (pCmd == NULL)
    {
        return cEcOutOfResources;
    }

    // Program cmd
    pCmd->dw1.cmdId = cmdIndex;
    // pCmd->dw1.data = (pRequest->bufDesc.ssdIndex) | (pRequest->bufDesc.ssdBlockOffset << 16) | (pRequest->bufDesc.segment << 24);
    pCmd->dw1.data  = pRequest->bufDesc.dword1;

    // Active cmd
    if (cXferH2d == pRequest->attr.b.direction)
    {
        pCmd->rcaWca.did = cWcaFifo;
    }
    else
    {
        pCmd->rcaWca.did = cRcaFifo;
    }
    pCmd->rcaWca.cmdIdx = cmdIndex;
    // HalNvme_FwiaUpdateSqWritePointer(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t));
    HALNVME_FWIA_UPDT_SQ_WRPTR(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Transfers data from device to host via the hwll through Nvme Fwia.

    @param[in] pRequest     data transfer request structure
    @param[in] pQueueInfo   SQ information

    @return    Error code   cEcNoError: No Error
                            cEcInvalidParameter: Null pointer
                            cEcOutOfResources: No valid entry
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_TransferHwllReadDataByFwia(const XferRequest_t* pRequest, HalFwQueueMgr_t *pQueueInfo)
{
    CHECK_INPUT_PTR(pRequest, cEcInvalidParameter);
    CHECK_INPUT_PTR(pQueueInfo, cEcInvalidParameter);

    uint16_t cmdIndex = pRequest->attr.b.cmdId;

    NvmeFwiaHwllXferEntry_t *pCmd = (NvmeFwiaHwllXferEntry_t *)HalNvme_FwiaRequestSqEntry(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaHwllXferEntry_t));
    if (pCmd == NULL)
    {
        // D_PRINTF("[NVME] fwia queue: OutOfResources\n");
        return cEcOutOfResources;
    }

    //active cmd
    pCmd->rca.cmdIdx = cmdIndex;

    HalNvme_FwiaUpdateSqWritePointer(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaHwllXferEntry_t));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Nvme Bitmap Sram W1S/W1C through Fwia, only available for 1333 B0

    @param[in] cmdIndex     Hardware Io Command Index
    @param[in] pQueueInfo   SQ information
    @param[in] bsrmType     Fwia access nvme bitmap type

    @return    Error code   cEcNoError: No Error
                            cEcInvalidParameter: Null pointer or bsrmType value not valid
                            cEcOutOfResources: No valid entry
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_SetBsrmByFwia(uint16_t cmdIndex, HalFwQueueMgr_t *pQueueInfo, NvmeFwiaBsrmEntryFormat_t bsrmType)
{
    CHECK_HW_IO_CMD_RANGE(cmdIndex, cEcInvalidParameter);
    CHECK_INPUT_PTR(pQueueInfo, cEcInvalidParameter);

    if(bsrmType >= cFwiaBsrmEntryFmtInvalid)
    {
        return cEcInvalidParameter;
    }

    NvmeFwiaBsrmEntry_t *pCmd = (NvmeFwiaBsrmEntry_t *)HalNvme_FwiaRequestSqEntry(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaBsrmEntry_t));
    if (NULL == pCmd)
    {
        return cEcOutOfResources;
    }

    pCmd->nvmeBsrm.format = bsrmType;
    pCmd->nvmeBsrm.did = cBsrmW1s;

    pCmd->nvmeBsrm.dwId = cmdIndex / 32;
    pCmd->nvmeBsrm.data0 = BIT(cmdIndex % 32);
    HalNvme_FwiaUpdateSqWritePointer(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaBsrmEntry_t));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear Nvme Bitmap Sram W1S/W1C through Fwia, only available for 1333 B0

    @param[in] cmdIndex     Hardware Io Command Index
    @param[in] pQueueInfo   SQ information
    @param[in] bsrmType     Fwia access nvme bitmap type

    @return    Error code   cEcNoError: No Error
                            cEcInvalidParameter: Null pointer or bsrmType value not valid
                            cEcOutOfResources: No valid entry
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ClrBsrmByFwia(uint16_t cmdIndex, HalFwQueueMgr_t *pQueueInfo, NvmeFwiaBsrmEntryFormat_t bsrmType)
{
    CHECK_HW_IO_CMD_RANGE(cmdIndex, cEcInvalidParameter);
    CHECK_INPUT_PTR(pQueueInfo, cEcInvalidParameter);

    if(bsrmType >= cFwiaBsrmEntryFmtInvalid)
    {
        return cEcInvalidParameter;
    }

    NvmeFwiaBsrmEntry_t *pCmd = (NvmeFwiaBsrmEntry_t *)HalNvme_FwiaRequestSqEntry(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaBsrmEntry_t));
    if (NULL == pCmd)
    {
        return cEcOutOfResources;
    }

    pCmd->nvmeBsrm.format = bsrmType;
    pCmd->nvmeBsrm.did = cBsrmW1c;

    pCmd->nvmeBsrm.dwId = cmdIndex / 32;
    pCmd->nvmeBsrm.data0 = BIT(cmdIndex % 32);
    HalNvme_FwiaUpdateSqWritePointer(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaBsrmEntry_t));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Update HW_IO_SRAM directly for multi-chunk command

    @param[in] pRequest     data transfer request structure

    @return    Error code   cEcNoError: No Error
                            cEcInvalidParameter: Null pointer
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_UpdateHwIoSramForMultiChunk(const XferRequest_t* pRequest)
{
    CHECK_INPUT_PTR(pRequest, cEcInvalidParameter);
    uint16_t cmdIndex = pRequest->attr.b.cmdId, timeOutLoop = 0;
    bool bTimeout;

    if (pRequest->attr.b.multiChunk == 0)
    {
        return cEcInvalidParameter;
    }
    else
    {
        //DW 0
        if ((pRequest->bufDesc.multiChunkDesc.chunkMode == cFirstChunk))
        { // CD = 1 (bit 3: Auto CQ disable), MC = 1 (bit 5: Part of multi chunk command)
            rNvmeHwIoCmd[cmdIndex].dw0.b.CD = 1;
            rNvmeHwIoCmd[cmdIndex].dw0.b.MC = 1;
        }
        else if (pRequest->bufDesc.multiChunkDesc.chunkMode == cLastChunk)
        {
            do
            {
                Mrvl_WaitUntil((HalNvme_BsrmIsDtdbmSet(cmdIndex) == 0) , 10000, &bTimeout);
                if (bTimeout)
                {
                    timeOutLoop++;
                    if (timeOutLoop>10)
                    {
                        #if (_CLUSTER_ != 2)
                        Debug_Log(cLogHost, cLogError, ("%s DTDBM not Clr hId:%d loop:%d\n", __FUNCTION__, cmdIndex, timeOutLoop));
                        #endif
                        break;
                    }
                }
                else
                {
                    break;
                }

            } while (TRUE);
            // CD = 0 (Auto CQ enable)
            rNvmeHwIoCmd[cmdIndex].CP = 0;
            rNvmeHwIoCmd[cmdIndex].dw0.b.CD = 0;
        }
        else
        {
            rNvmeHwIoCmd[cmdIndex].dw0.b.CD = 1;
        }
        
        // if (cXferD2h == pRequest->attr.b.direction)
        // {
        //     //DW 7, 8
        //     rNvmeHwIoCmd[cmdIndex].MPTR_LO = GET_B31_00(pRequest->bufDesc.multiChunkDesc.metadataPointer);
        //     rNvmeHwIoCmd[cmdIndex].MPTR_HI = GET_B63_32(pRequest->bufDesc.multiChunkDesc.metadataPointer);
        // }
        
        //DW 9
        rNvmeHwIoCmd[cmdIndex].SLBA_LO_CDW10 = LOW32(pRequest->bufDesc.multiChunkDesc.startLba);
        rNvmeHwIoCmd[cmdIndex].SLBA_HI_CDW11 = HIGH32(pRequest->bufDesc.multiChunkDesc.startLba);

        //DW 11
        if (pRequest->bufDesc.multiChunkDesc.chunkMode != cFirstChunk)
        {
            
            if ((cXferD2h == pRequest->attr.b.direction) && pRequest->bufDesc.multiChunkDesc.metaPtrAdjust && (rNvmeHwIoCmd[cmdIndex].dw0.b.MS==0))
            {
                uint32_t addr = rNvmeHwIoCmd[cmdIndex].MPTR_LO;
                //DW 7, 8
                addr += pRequest->bufDesc.multiChunkDesc.metaPtrAdjust;
                rNvmeHwIoCmd[cmdIndex].MPTR_LO = addr;
                if(addr < pRequest->bufDesc.multiChunkDesc.metaPtrAdjust)
                    rNvmeHwIoCmd[cmdIndex].MPTR_HI++;
            }
            

            rNvmeHwIoCmd[cmdIndex].dw11.b.NB    = 1;   ///<BIT [31] New Block (0 = Not newly Create, 1 = Newly Create)
            if (pRequest->attr.b.direction == cXferD2h)
            {
                rNvmeHwIoCmd[cmdIndex].dw11.b.PNB   = 0;   ///<BIT [30] PRP New Block
                rNvmeHwIoCmd[cmdIndex].dw11.b.PF2   = 0;   ///<BIT [26] PRP Fetched 2
                rNvmeHwIoCmd[cmdIndex].dw11.b.PF1   = 0;   ///<BIT [25] PRP Fetched 1
                rNvmeHwIoCmd[cmdIndex].dw11.b.SG    = 0;   ///<BIT [24] Single AU
                rNvmeHwIoCmd[cmdIndex].dw11.b.ERROR = 0;   ///<BIT [18] Error Bit
                rNvmeHwIoCmd[cmdIndex].dw11.b.SA    = 0;   ///<BIT [17] Starting LBA Aligned
                if (rNvmeHwIoCmd[cmdIndex].dw11.b.CT == 0)
                {
                    rNvmeHwIoCmd[cmdIndex].dw11.b.CT = 1;
                }
            }
            else
            {
                rNvmeHwIoCmd[cmdIndex].dw11.b.ERROR = 0;
            }
			// Need check for B0: metadata of read cmd, only for sep read
        }
        rNvmeHwIoCmd[cmdIndex].dw11.b.NRB = (uint32_t)pRequest->bufDesc.multiChunkDesc.nlbCurrentChunk;

        //DW 12
        rNvmeHwIoCmd[cmdIndex].EXPECTED_ILBRT = pRequest->bufDesc.multiChunkDesc.expectedIlbrt;

        //DW 15
        rNvmeHwIoCmd[cmdIndex].MRB = pRequest->bufDesc.multiChunkDesc.remainBlockCount;

        return cEcNoError;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Abort Nvme I/O command

    @param[in] cmdIndex     Abort command identifier
    @param[in] pauseClearSetting         the value of pauseClearSetting from NVMe Error code 0x8C FIFO's DW0

    @return    Error_t
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_AbortCommand(uint16_t cmdIndex, uint8_t pauseClearSetting)
{
    CHECK_HW_IO_CMD_RANGE(cmdIndex, cEcOutOfRange);
    bool isWrCmd = rNvmeHwIoCmd[cmdIndex].dw0.b.RWMODE;

    if(isWrCmd)
    {
        if (!BA_TESTB_U32_L2M(rNvmeBitmap.ABBM, cmdIndex))
        {
            BA_WR1_U32_L2M(rNvmeBitmapW1s.ABBM, cmdIndex);
            if (pauseClearSetting != 0)
            {
                HalNvme_ClrPauseSetting(pauseClearSetting);
            }
        }
    }
    else
    {
        if (BA_TESTB_U32_L2M(rNvmeBitmap.ABBM, cmdIndex))
        {
            return cEcNoError;
        }

        // 1. Clear the associated bit in RDRBM0
        // 2. set ABBM which is associated to a command index.
        // 3. Set PF1, PF2
        // 4. Set the associated bit in RDRBM0
        // 5. Clear ABBM which is associated to a command index after the Status Manager reports the Aborted Done for the clean-up.
        uint32_t pf1 = rNvmeHwIoCmd[cmdIndex].dw11.b.PF1;
        uint32_t pf2 = rNvmeHwIoCmd[cmdIndex].dw11.b.PF2;
        // D_PRINTF("NVME abort CID|%3d CT|%d pf1.pf2|%d.%d\n", cmdIndex, rNvmeHwIoCmd[cmdIndex].dw11.b.CT, pf1, pf2);
        BA_WR1_U32_L2M(rNvmeBitmapW1c.RDRBM0, cmdIndex);
        // Due to a known HW limitation, when a NVMe good command (no error detected by NVMe IP) is aborted while
        // the PRP fetch operation is progress, the PRP entries corresponding to the command do not get cleared
        // from PRP CAM. NVMe abort handling sequence is updated to address this scenario.
        // With updated seqeucne, FW will wait for PRP fetching round to complete before asserting the ABBM.
        if(rNvmeHwIoCmd[cmdIndex].dw11.b.SG == 0)
        {
            if (rNvmeHwIoCmd[cmdIndex].dw11.b.CT == 1)   // normal, small command
            {
                bool bTimeout;
                Mrvl_WaitUntil((rNvmeHwIoCmd[cmdIndex].dw11.b.PF1 == 1), 2000, &bTimeout);
                if (bTimeout)
                {
                    D_PRINTF("PF1 timeout CID|%3d\n", cmdIndex);
                }
            }
            else if (rNvmeHwIoCmd[cmdIndex].dw11.b.CT == 2)   // large command
            {
                if (rNvmeDatm.datmLcCfg0.b.LC_MODE == 1)
                {
                    // If LC_MODE = 1, HW only sets PF1 not PF2
                    Mrvl_WaitUntil((rNvmeHwIoCmd[cmdIndex].dw11.b.PF1 == 1), 2000, NULL);
                }
                else
                {
                    Mrvl_WaitUntil((rNvmeHwIoCmd[cmdIndex].dw11.b.PF2 == 1), 2000, NULL);
                }
            }
        }

        BA_WR1_U32_L2M(rNvmeBitmapW1s.ABBM, cmdIndex);
        // To make sure PF1&PF2 will not be set before ABBM is set
        HalCpu_DelayUsec(2);

        if (rNvmeHwIoCmd[cmdIndex].dw11.b.CT == 1 && pf1 == 0) // normal small command
        {
            rNvmeHwIoCmd[cmdIndex].dw11.b.PF1 = 1;
        }
        else if (rNvmeHwIoCmd[cmdIndex].dw11.b.CT == 2) // large command
        {
            if (pf1 == 0)
            {
                rNvmeHwIoCmd[cmdIndex].dw11.b.PF1 = 1;
            }

            if (pf2 == 0)
            {
                rNvmeHwIoCmd[cmdIndex].dw11.b.PF2 = 1;
            }
        }

        BA_WR1_U32_L2M(rNvmeBitmapW1s.RDRBM0, cmdIndex);
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Abort Nvme Admin command

    @param[in] cmdIndex    Abort admin command identifier

    @return    Error_t     cEcOutOfRange    Admin cmd index out of range
                           cEcNoError       Admin cmd abort execute success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_AbortAdminCommand(uint16_t adminCmdIndex)
{
    CHECK_HW_ADMIN_CMD_RANGE(adminCmdIndex, cEcOutOfRange);

    // Admin cmd Abort flow:
    // 1.FW clear DATM_ACMD_ACBM = 0 for the hanged cmd_idx
    // 2.FW Set AB bit = 1
    // 3.FW set DATM_ACMD_ACBM =1 for the same cmd_idx again
    // 4.FW polling for DATM_ACMD_ATDBM = 1
    // 5.FW Clear DATM_ACMD_ATDBM
    // 6.Clear AB bit (It is not required but good to have)

    BIT_CLR(rNvmeDatm.dataManagerControlRegister0.b.DATM_ACMD_ACBM, BIT(adminCmdIndex));   // CLEAR
    rNvmeHwAdmCmd[adminCmdIndex].AB = 1;
    BIT_SET(rNvmeDatm.dataManagerControlRegister0.b.DATM_ACMD_ACBM, BIT(adminCmdIndex));   // SET

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Submit Manual Request

    @param[in]  cmdId               hardware command identifier, only available for IO command in HW I O CQE mode
    @param[in]  pSdb                Status data buffer pointer
    @param[in]  cqeMode             CQE mode
    @param[in]  pQueueInfo          SQ information
    @param[in]  pMcqId              MCQ Id pointer
    @param[in]  pFifo               State Manager FIFO pointer

    @return     Error code          cEcNoError: No Error
                                    cEcInvalidParameter: Null pointer
                                    cEcOutOfResources: No valid entry
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PostNvmeCqByFwia(uint32_t cmdId, const NvmeSdb_t *pSdb, NvmeManualCqeMode_t cqeMode, HalFwQueueMgr_t *pQueueInfo, uint32_t mcqIndex, uint32_t* pFifo)
{
    CHECK_INPUT_PTR(pQueueInfo, cEcInvalidParameter);
    StatManagerFifoWritePort_t *sPtr = (StatManagerFifoWritePort_t *)pFifo;
    //manual cq need program dw0, dw1, dw2, dw3, need 2 MR entry
    NvmeFwiaMrEntry_t *pCmd = (NvmeFwiaMrEntry_t *)HalNvme_FwiaRequestSqEntry(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaMrEntry_t));
    if (pCmd == NULL)
    {
        mcqInUseBitmap &= ~(BIT(mcqIndex));
        D_PRINTF("Err2\n");
        return cEcOutOfResources;
    }
    // ConstructCqEntry(cmdId, pSdb, cqeMode, mcqIndex, (StatManagerFifoWritePort_t *)pFifo);
    MAKE_CQ_ENTRY(cmdId, pSdb, cqeMode, mcqIndex, sPtr)

    //Entry0: dw0, dw1
    pCmd->entry[0].did = cMrFifo;
    // pCmd->entry[0].data0 = pFifo[0];
    // pCmd->entry[0].data1 = pFifo[1];
    MEM_COPY(&pCmd->entry[0].data0, &pFifo[0], 8);

    //Entry1: dw2, dw3
    pCmd->entry[1].did = cMrFifo;
    // pCmd->entry[1].data0 = pFifo[2];
    // pCmd->entry[1].data1 = pFifo[3];
    MEM_COPY(&pCmd->entry[1].data0, &pFifo[2], 8);


    HalNvme_FwiaUpdateSqWritePointer(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaMrEntry_t));

    return cEcNoError;
}

Error_t HalNvme_RepostNvmeCqByFwia(HalFwQueueMgr_t *pQueueInfo, uint32_t* pFifo)
{
    CHECK_INPUT_PTR(pQueueInfo, cEcInvalidParameter);

    //manual cq need program dw0, dw1, dw2, dw3, need 2 MR entry
    NvmeFwiaMrEntry_t *pCmd = (NvmeFwiaMrEntry_t *)HalNvme_FwiaRequestSqEntry(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaMrEntry_t));
    if (NULL == pCmd)
    {
        return cEcOutOfResources;
    }

    //Entry0: dw0, dw1
    pCmd->entry[0].did = cMrFifo;
    pCmd->entry[0].data0 = pFifo[0];
    pCmd->entry[0].data1 = pFifo[1];

    //Entry1: dw2, dw3
    pCmd->entry[1].did = cMrFifo;
    pCmd->entry[1].data0 = pFifo[2];
    pCmd->entry[1].data1 = pFifo[3];

    HalNvme_FwiaUpdateSqWritePointer(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaMrEntry_t));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the command completion ID or command data transfer done ID according to upper layer's set

    @param[in]  pQueueInfo      SQ information

    @return     request index if success; invalid request index if failed
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_GetCmdCcDtdIndexByFwia(HalFwQueueMgr_t *pQueueInfo)
{
    CHECK_INPUT_PTR(pQueueInfo, NVME_INVALID_CMD_INDEX);

    NvmeFwiaCqCcDtdEntry_t *pCcDtdEntry = (NvmeFwiaCqCcDtdEntry_t *)HalNvme_FwiaPopCqEntry(pQueueInfo);
    if (NULL == pCcDtdEntry)
    {
        return NVME_INVALID_CMD_INDEX;
    }

    uint32_t cmdIdx = pCcDtdEntry->cmdIdx;
    HalNvme_FwiaUpdateCqReadPointer(pQueueInfo, 1);

    return cmdIdx;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the manual request done command request id.

    @param[in]  pQueueInfo      SQ information

    @return     request index if success; invalid request index if failed
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_GetCmdManualRequestDoneStatusByFwia(HalFwQueueMgr_t *pQueueInfo)
{
    CHECK_INPUT_PTR(pQueueInfo, NVME_INVALID_CMD_INDEX);

    NvmeFwiaCqMrdEntry_t *pMrdEntry = (NvmeFwiaCqMrdEntry_t *)HalNvme_FwiaPopCqEntry(pQueueInfo);

    if (NULL == pMrdEntry)
    {
        return NVME_INVALID_CMD_INDEX;
    }

    uint32_t reqIdx = pMrdEntry->reqIdx;
    HalNvme_FwiaUpdateCqReadPointer(pQueueInfo, 1);

    return reqIdx;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the Range of Namespace.

    @param[in]  nsId       Namespace ID
    @return     uint64_t   The Range of Namespace.
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint64_t HalNvme_GetNamespaceRange(uint16_t nsId)
{
    if (nsId >= NUMBER_OF_HW_NS)
    {
        return 0;
    }
    else
    {
        return (HalNvme_ControllerGetNamespaceBaseLba(nsId) + HalNvme_ControllerGetNamespaceSize(nsId));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Release a specified command

    @param[in]  isIoCmd           admin cmd or io cmd
    @param[in]  cmdId             command identifier

    @return  Error_t              cEcOutOfRange:command ID out of range
                                  cEcNoError:no error
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ReleaseCommand(bool isIoCmd, uint32_t cmdId)
{
    if (!isIoCmd)
    {
        CHECK_HW_ADMIN_CMD_RANGE(cmdId, cEcOutOfRange);
        ReleaseAdminCommand(cmdId);
    }
    else
    {
        CHECK_HW_IO_CMD_RANGE(cmdId, cEcOutOfRange);
        bool isCommandActivated = HalNvme_BsrmIsCabmSet(cmdId);
        bool isCABMRecordSet    = BA_TESTB_U32_L2M(gCABMRecord, cmdId);//If 1 :Bypass release command
        // D_PRINTF("release CID|%3d Act|%d\n", cmdId, isCommandActivated);
        if (isCABMRecordSet)
        {
            // D_PRINTF("Bypass release and clear gCABMRecord CID|%3d\n", cmdId);
            BA_CLR_U32_L2M(gCABMRecord, cmdId);
            return cEcNoError;
        }
        ReleaseIoCommand(cmdId, isCommandActivated);
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Update MCQ in use bitmap

    @param[in] None

    @return  none
**/
//-----------------------------------------------------------------------------
void HalNvme_UpdateMcqIndexByFifo(void)
{
    uint32_t mcqDoneBitmap = 0;
    uint32_t mrdFifoCount = HalNvme_CsrmGetMrdFifoCount();

    for (uint32_t count = 0; count < mrdFifoCount; count++)
    {
        mcqDoneBitmap |= BIT(HalNvme_CsrmPopCmdIndexFromMrdFifo());
    }
    mcqInUseBitmap &= ~mcqDoneBitmap;           // Release avaiable variable bitmaps
}

//-----------------------------------------------------------------------------
/**
    @brief  Update MCQ in use bitmap for FWIA mode

    @param[in]  pMrdQueue  MRD queue address
    @param[in]  pMcqDoneBitmap  MRD Bitmap pointer, each bit represent the Request ID from 0 to 31.

    @return  none
**/
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
void HalNvme_UpdateMcqIndexByFwia(void *pMrdQueue, uint32_t* mcqDoneBitmap)
{
    NvmeFwiaCqMrdEntry_t *pEntry = NULL;
    HalFwQueueMgr_t* pQueue = (HalFwQueueMgr_t *)pMrdQueue;

    while ((pEntry = (NvmeFwiaCqMrdEntry_t *)FWIA_POP_CQ_ENTRY(pQueue, 1)) != NULL)
    {
        *mcqDoneBitmap |= BIT(pEntry->reqIdx);
        HALNVME_FWIA_UPDT_CQ_RPTR(pQueue, 1);
    }

    mcqInUseBitmap &= ~(*mcqDoneBitmap);             // Release avaiable variable bitmaps
    // mcqInUseBitmap &= BITS_REVERSE_U32(*mcqDoneBitmap); // Release avaiable variable bitmaps
}
#else
void HalNvme_UpdateMcqIndexByFwia(void *pMrdQueue, uint32_t* mcqDoneBitmap)
{
    NvmeFwiaCqMrdEntry_t *pEntry = NULL;

    pEntry = (NvmeFwiaCqMrdEntry_t *)HalNvme_FwiaPopCqEntry((HalFwQueueMgr_t *)pMrdQueue);
    while (NULL != pEntry)
    {
        *mcqDoneBitmap |= BIT(pEntry->reqIdx);
        HalNvme_FwiaUpdateCqReadPointer((HalFwQueueMgr_t *)pMrdQueue, 1);
        pEntry = (NvmeFwiaCqMrdEntry_t *)HalNvme_FwiaPopCqEntry((HalFwQueueMgr_t *)pMrdQueue);
    }

    mcqInUseBitmap &= ~(*mcqDoneBitmap);           // Release avaiable variable bitmaps
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief  Initialize Manual CQ in use bitmap.(Used in the case of multiple cores do the manual CQ posting through manual request FIFO)
            When do the MCQ, FW need allocate the manual request ID according to the Manual CQ in use bitmap.
            The request ID count is up to 32 from 0 to 31. The HW manual CQ FIFO entry count is up to 8.
            1.Only used when manual CQ posting is required for multiple cores to indicate the available request ID(s).
            2.Each core that needs to do manual CQ posting must call this API during one time init to indicate the available manual request IDs in this core.
            3.Each bit represents an request ID. The bit clear to 0 means the ID is available.(eg. bit2=0 means request ID 2 is available)
            4.The available request IDs can't overlap among the multiple cores.

    @param[in] bitmap   MCQ in use bitmap. If the bit is set, means not available. If the bit clear to 0, means available.
                        eg. 0xFFFFFF00, means ID 0-7 are available.
                        0x0 means ID 0-31 are available.

    @return  none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalNvme_InitMcqBitmap(uint32_t bitmap)
{
    mcqInUseBitmap = bitmap;
}

//-----------------------------------------------------------------------------
/**
    @brief  Release MCQ Id in use bitmap

    @param[in] mcqId  MCQ Id

    @return  none
**/
//-----------------------------------------------------------------------------
void HalNvme_FreeMcqIndex(uint32_t mcqId)
{
    BIT_CLR(mcqInUseBitmap, BIT(mcqId));
}

//-----------------------------------------------------------------------------
/**
    @brief FW uses less or max FIFO count, so there is no FIFO full condition.\n
    Don't need to check FIFO full

    @param[in] pMrdQueue  MRD queue address if FWIA is enable
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_GetFreeMcqIndex(void)
{
    uint32_t mcqIndex;

    if (mcqInUseBitmap == U32_ALL_BIT_SET)
    {
        return U32_MAX;
    }
    // find manual CQ index from bitmap variable
    mcqIndex = 31-__clz(~mcqInUseBitmap);

    BIT_SET(mcqInUseBitmap, BIT(mcqIndex));

    return mcqIndex;
}

//-----------------------------------------------------------------------------
/**
    @brief  Send status to host, Completion of Host command.

    @param[in]  cmdId               hardware command identifier, only available for IO command in HW I O CQE mode
    @param[in]  pSdbBuf             Status data buffer pointer
    @param[in]  isIoCmd             admin cmd or io cmd
    @param[in]  cqeMode             CQE mode
    @param[in]  reqId               Request ID
    @param[out]  fifo               pointer to fifo

    @return  none
**/
//-----------------------------------------------------------------------------
void ConstructCqEntry(uint16_t cmdId, NvmeSdb_t const* pSdbBuf, NvmeManualCqeMode_t cqeMode, uint32_t reqId, StatManagerFifoWritePort_t fifo[])
{
    fifo[0].all = 0;
    fifo[1].dw1.MCQ_CMD_SPC = pSdbBuf->DW0;        // Command Specific
                                                // BIT[02:00] 0: ?
                                                // BIT[15:08] ?: Asynchronous Event Information
                                                // BIT[23:16] ?: Associated Log Page, Error Information
    fifo[3].all = 0;
    if (cqeMode == cCqeDefault)
    {
        // Default CQE mode The firmware provides the FID, SQID, and CID.
        fifo[0].defCqeDw0.MCQ_REQ_ID = reqId;
        fifo[0].defCqeDw0.WAIT = 1;
        fifo[0].defCqeDw0.MCQ_FUNC_ID = pSdbBuf->FID;
        fifo[0].defCqeDw0.CQE_MODE = (uint32_t) cqeMode; // CQE Transfer mode
        fifo[0].defCqeDw0.MCQ_STATUS = (pSdbBuf->DW3)>>17;   // Status field
        fifo[2].dw2.MCQ_SQ_ID = pSdbBuf->SQID;
        fifo[2].dw2.MCQ_CMD_ID = pSdbBuf->CID;  // NVMe Host Command Id
    }
    else
    {
        // HW_I/O CQE mode
        fifo[0].hwCqeDw0.MCQ_REQ_ID = reqId;
        fifo[0].hwCqeDw0.WAIT = 1;
        fifo[0].hwCqeDw0.HW_CMD_ID = cmdId;
        fifo[0].hwCqeDw0.CQE_MODE = (uint32_t) cqeMode; // CQE Transfer mode
        fifo[0].hwCqeDw0.MCQ_STATUS = (pSdbBuf->DW3) >> 17;   // Status field
        fifo[2].all = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Release resource associated with Admin Command index

    @param[in]  adminCmdIndex    admin command index

    @return  none
**/
//-----------------------------------------------------------------------------
IDS_CODE
static void ReleaseAdminCommand(uint32_t adminCmdIndex)
{
    //if (adminCmdIndex < NUMBER_OF_HW_ADMIN_CMD)
    {
        if(rNvmeHwAdmCmd[adminCmdIndex].AB == 1)
        {
            rNvmeHwAdmCmd[adminCmdIndex].AB = 0;
        }
    }
    HalNvme_DatmReleaseAdminCommand(adminCmdIndex);   // CLEAR
    HalNvme_DatmClrAdminCommandCiabm(adminCmdIndex);
}

//-----------------------------------------------------------------------------
/**
    @brief  Release resource associated with IO Command index

    @param[in]  ioCommandIndex    io command index

    @return  none
**/
//-----------------------------------------------------------------------------
static void ReleaseIoCommand(uint16_t ioCommandIndex, bool isCommandActivated)
{
    if (!isCommandActivated)
    {
       // not needed since auto clear is enabled
        if(HalNvme_BsrmIsCiabmSet(ioCommandIndex))
        {
            // D_PRINTF("CIABM Clr|%d\n", ioCommandIndex);
            HalNvme_BsrmClrCiabm(ioCommandIndex);
        }
        if (HalNvme_BsrmIsCirbmSet(ioCommandIndex))
        {
            // D_PRINTF("Clr CIRBM:%d\n", ioCommandIndex);
            HalNvme_BsrmClrCirbm(ioCommandIndex);
        }
    }
    else
    {
        HalNvme_BsrmClrCabm0(ioCommandIndex);
        #if (BE_WRITE_DONE_EN == TRUE)
        HalNvme_BsrmClrDtdbm(ioCommandIndex);
        #else
        HalNvme_BsrmClrCcbm(ioCommandIndex);
        #endif
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Activate Data transfer descriptor

    @param[in] pRequest     data transfer request structure

    @return    error codes  If fail, return cEcOutOfResources.
                            If success, return cEcNoError.
**/
//-----------------------------------------------------------------------------
static ATTR_ALWAYS_INLINE Error_t ActivateIoDataTransfer(const XferRequest_t* pRequest, uint16_t ioCmdIndex)
{
    if (pRequest->attr.b.direction == (uint32_t)cXferD2h)  // Read command
    {
        if(HalNvme_CsrmIsRcaFifoFull())
        {
            return cEcOutOfResources;
        }
        //Set the Read Command In-Order Activation FIFO
        HalNvme_CsrmActivateReadCmdInOrder(ioCmdIndex);
    }
    else                                                   // Write command
    {
        if(HalNvme_CsrmIsWcaFifoFull())
        {
            return cEcOutOfResources;
        }
        //Set the Write Command In-Order Activation FIFO
        HalNvme_CsrmActivateWriteCmdInOrder(ioCmdIndex);
    }

    return cEcNoError;
}
