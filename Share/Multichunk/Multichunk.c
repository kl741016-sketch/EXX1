/*
�   **********************************************************
�   (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
�   Confidential.
�   **********************************************************
*/
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "MemIo.h"
#include "Multichunk.h"
#include "HalNvmeBsrm.h"
#include "NvmeIdentify.h"
#include "HalNvmeCsrm.h"
//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------
uint8_t gMultichunkDebug = 0;
uint8_t gNumAuPerChunkforR     = ONE_CHUNK_READ_UNIT;   // 0x20 (unit: 4KB) => 128 KB, FW should make sure each chunk is equal or smaller than 64 AU (256 KB)
//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ != CPU_FUNC_ADMIN_MAIN && _CPU_FUNC_ != CPU_FUNC_EXTRA_MAIN && _CPU_FUNC_ != CPU_FUNC_HOST_MAIN)

#if (HOST_FEATURE_MULTI_CHUNK == ENABLE)
/**
 *  Handle Multi-Chunk command after data transfer done.
 *
 *  @param[in] cmdId  command Id for IO command
 *  @return    None
 */
ATTR_ALWAYS_INLINE void TransferDataDoneHandleMultiChunk(uint32_t cmdId, MsgRW_t* pHostCmd, uint32_t autoEoc)
{
    if (cmdId >= NUMBER_OF_HW_IO_CMD)
    {
        Debug_Log(cLogHost, cLogError, ("cmdID range exceed cmdId=%d\n", cmdId));
        ASSERT(0);
    }
    MultiChunkRequest_t* pMultiChunkRequest = (MultiChunkRequest_t*)&pHostCmd->chunkInfo;
    bool bTimeout = false;


    if (pMultiChunkRequest->chunkMode == (uint32_t)cFirstChunk || pMultiChunkRequest->chunkMode == (uint32_t)cMiddleChunk)
    {
        ASSERT(HalNvme_BsrmIsCabmSet(cmdId));
        HalNvme_BsrmClrCabm0(cmdId);

        Mrvl_WaitUntil(!HalNvme_BsrmIsCabm1MskSet(cmdId), 100000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogHost, cLogError, ("MultiChunk check Cabm1Mask ==0  timeouted cmdId=%d\n", cmdId));
        }
    }
    else if (pMultiChunkRequest->chunkMode == (uint32_t)cLastChunk)
    {
        if (autoEoc == TRUE)
        {
            Mrvl_WaitUntil(!HalNvme_BsrmIsCabm1MskSet(cmdId), 100000, &bTimeout);
            if (bTimeout)
            {
                Debug_Log(cLogHost, cLogError, ("MultiChunk check1 Cabm1Mask ==0  timeouted cmdId=%d\n", cmdId));
            }
        }
    }
}
#endif

ATTR_ALWAYS_INLINE void MultiChunk_IssueCheck(MsgRW_t* pHostCmd)
{
    #if (MULTI_CHUNK_ENABLE)
    MultiChunkRequest_t* pMultiChunkRequest = (MultiChunkRequest_t*)&pHostCmd->chunkInfo;
    uint32_t numberBlockPerChunk, cmdidx = pHostCmd->xferEntry.hostCmdId;
    if (pHostCmd->xferEntry.direction == cXferD2h)//Read
        numberBlockPerChunk = gNumAuPerChunkforR;// * DeviceDataFormat_GetAuRatio(pHostCmd->xferEntry.dataFormat);
    else
        numberBlockPerChunk = ONE_CHUNK_WRITE_UNIT;// * DeviceDataFormat_GetAuRatio(pHostCmd->xferEntry.dataFormat);

    if (pMultiChunkRequest->multiChunk)
    {
        
        #if (METADATA_FUNC_SUPPORT == TRUE)
            uint32_t pi = rNvmeHwIoCmd[cmdidx].dw0.b.PI;   // so that lbafmt can easily change by tool
        #else
            uint32_t pi = NvmeIdentifyNamespace_GetPI(pHostCmd->xferEntry.nsId - 1);
        #endif

        //uint64_t metadataPointer = MAKE_U64(pHostCmd->metaPtrH, pHostCmd->metaPtrL);
    #if (HOST_FEATURE_MULTI_CHUNK == FALSE)
        if(HalNvme_BsrmIsCcbmSet(cmdidx))
        {
            HalNvme_BsrmClrCcbm(cmdidx);
        }
    #endif

        pHostCmd->xferEntry.laa += numberBlockPerChunk;//laa++

        pMultiChunkRequest->chunkId ++;
        if ((pi == cNvmeDataProtectionType1) || (pi == cNvmeDataProtectionType2))
        {
            pHostCmd->xferEntry.initialLbaRefTag += numberBlockPerChunk;
        }
        //metadataPointer += (((numberBlockPerChunk * 4096) / DeviceDataFormat_GetLbaDataSize(pHostCmd->xferEntry.dataFormat)) * DeviceDataFormat_GetLbaMetaDataSize(pHostCmd->xferEntry.dataFormat));
        //pHostCmd->metaPtrH = U64_TO_U32_H(metadataPointer);
        //pHostCmd->metaPtrL = U64_TO_U32_L(metadataPointer);
        if (pMultiChunkRequest->leftNlb > numberBlockPerChunk)
        { // Middle Multi-Chunk
            pMultiChunkRequest->chunkMode = (uint32_t)cMiddleChunk;
            pMultiChunkRequest->leftNlb  -= numberBlockPerChunk;
            //if (gMultichunkDebug)    D_PRINTF("[Chunk] Midd[%3d] -ID[%3d] lba[%x] left[%3d] nb[%d]\n", pMultiChunkRequest->chunkId, pHostCmd->xferEntry.hostCmdId, pHostCmd->xferEntry.laa, pMultiChunkRequest->leftNlb, pHostCmd->xferEntry.nb);
        }
        else
        { // Last Multi-Chunk
        #if (HOST_FEATURE_MULTI_CHUNK == ENABLE)
            HalNvme_BsrmClrCirbm(cmdidx);
        #endif
            pHostCmd->xferEntry.nb        = pMultiChunkRequest->leftNlb;
            pMultiChunkRequest->chunkMode = (uint32_t)cLastChunk;
            pMultiChunkRequest->leftNlb   = 0;
            //if (gMultichunkDebug)    D_PRINTF("[Chunk] Last[%3d] -ID[%3d] lba[%x] left[%3d] nb[%d]\n", pMultiChunkRequest->chunkId, pHostCmd->xferEntry.hostCmdId, pHostCmd->xferEntry.laa, pMultiChunkRequest->leftNlb, pHostCmd->xferEntry.nb);
        }
    }
    else //if ((pHostCmd->xferEntry.totalNlb == pHostCmd->xferEntry.nb) && (pHostCmd->xferEntry.nb > (numberBlockPerChunk)))
    { // First Multi-Chunk
        uint32_t metasize = 0;
        pMultiChunkRequest->multiChunk = 1;

    #if (HOST_FEATURE_MULTI_CHUNK == ENABLE)
        HalNvme_BsrmSetCirbm(cmdidx);
    #else
        if(HalNvme_BsrmIsCcbmSet(cmdidx))
        {
            HalNvme_BsrmClrCcbm(cmdidx);
        }
    #endif

        pMultiChunkRequest->chunkMode  = (uint32_t)cFirstChunk;
        pMultiChunkRequest->chunkId    = 0;
        pMultiChunkRequest->leftNlb    = pHostCmd->xferEntry.totalNlb - numberBlockPerChunk;
        pHostCmd->xferEntry.initialLbaRefTag = HalNvme_CsrmGetCurrentCommandIlbrt(cmdidx);
        //pHostCmd->metaPtrH = HalNvme_CsrmGetHwIoCmdDw(cmdidx, 8);
        //pHostCmd->metaPtrL = HalNvme_CsrmGetHwIoCmdDw(cmdidx, 7);
        pHostCmd->xferEntry.nb = numberBlockPerChunk;
        // if (gMultichunkDebug)    D_PRINTF("[Chunk] Firs[%3d] -ID[%3d] lba[%x] left[%3d] nb[%d] metaperAu[%d]\n", pMultiChunkRequest->chunkId, pHostCmd->xferEntry.hostCmdId, pHostCmd->xferEntry.laa, pMultiChunkRequest->leftNlb, pHostCmd->xferEntry.nb, pMultiChunkRequest->metaPerAu);
    }
    #endif
}

ATTR_ALWAYS_INLINE void Multichunk_Check_Rel(uint16_t cmdIndex)
{
    bool     bTimeout = FALSE;
    uint32_t timeOutLoop = 0;
    if(HalNvme_BsrmIsCcbmSet(cmdIndex))
    {
        HalNvme_BsrmClrCcbm(cmdIndex);
    }

    do
    {
        Mrvl_WaitUntil((HalNvme_BsrmIsDtdbmSet(cmdIndex) == 0) , 10000, &bTimeout);
        if (bTimeout)
        {
            timeOutLoop++;
            if (timeOutLoop>10)
            {
                Debug_Log(cLogHost, cLogError, ("%s DTDBM not Clr hId:%d loop:%d\n", __FUNCTION__, cmdIndex, timeOutLoop));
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


ATTR_ALWAYS_INLINE void Multichunk_TransDoneCheck(MsgRW_t* pHcmdQ)
{
    #if (MULTI_CHUNK_ENABLE)
    MultiChunkRequest_t* pMultiChunkRequest = (MultiChunkRequest_t*)&pHcmdQ->chunkInfo;

    if (gMultichunkDebug)    D_PRINTF("[Chunk] XferDone ID[%3d] Chunk[%d] left[%d] nb[%d]\n", pHcmdQ->xferEntry.hostCmdId, pMultiChunkRequest->chunkMode, pMultiChunkRequest->leftNlb, pHcmdQ->xferEntry.nb);
    if (pMultiChunkRequest->multiChunk)
    {
        if (pMultiChunkRequest->chunkMode == cLastChunk)
        {
            pMultiChunkRequest->multiChunk = 0;
            pHcmdQ->xferEntry.nb = 0;//Cmd Chunk Done
        }
    }
    #endif
}
#endif
