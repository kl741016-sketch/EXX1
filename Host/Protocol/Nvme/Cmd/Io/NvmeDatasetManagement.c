/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/


//=============================================================================
//
//! @file
//! @brief Data Set Management command handling code
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
#include "MemIo.h"

MODULE_SECTION_ITCM
#include "CacheInc.h"
#include "HostProtocol.h"
#include "HostCmd.h"
#include "MemAlloc.h"
#include "NvmeCmds.h"
#include "NvmeIoCmds.h"
#include "NvmeIoCommands.h"
#include "NvmeStatusCodes.h"
#include "ProtocolProcessorIpc.h"
#include "HostMain.h"
#include "Cache.h"
#include "UncTable.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//  @brief Check Valid Trim laa
#define TRIM_CHECK_VALID(s,e) ((e > s) ? TRUE : FALSE)

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// NVMe I/O Command structure - Dataset Management
typedef struct NvmeIoDsmCommand_t
{
    IoCommandCommon_t dw9_0;                    ///< DW9..0

    uint32_t nr                         : 8;    ///< Number of Ranges (DW10[7:0])
    uint32_t reserved10                 : 24;   ///< Reserved (DW10[31:8])

    uint32_t idr                        : 1;    ///< Attribute - Integral Dataset for Read (DW11[0])
    uint32_t idw                        : 1;    ///< Attribute - Integral Dataset for Write (DW11[1])
    uint32_t ad                         : 1;    ///< Attribute - Deallocate (DW11[2])
    uint32_t reserved11                 : 29;   ///< Reserved (DW11[31:3])
    uint32_t reserved12[4];                     ///< Dataset Management (DW15..12)

} NvmeIoDsmCommand_t;
COMPILE_ASSERT(sizeof(NvmeIoDsmCommand_t) == 64, "NVMe command size shall be 64");

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern NvmeIoCmdMgr_t sNvmeIoMgr;

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public functions
//-----------------------------------------------------------------------------
#define NVME_DSM_QUICKSORT_EN     (TRUE)

#if NVME_DSM_QUICKSORT_EN
ATTR_ALWAYS_INLINE void NvmeDataSetSorting(NvmeIoDsmRangeDefinition_t* pDsm, uint32_t len)
{
    uint32_t low, mid, high, k, start1, end1, start2, end2, seg, start, i;
    uint8_t* pFastDsm = (uint8_t*)pDsm;
    NvmeIoDsmRangeDefinition_t* a = pDsm;
    NvmeIoDsmRangeDefinition_t* b = (NvmeIoDsmRangeDefinition_t*)&pFastDsm[TRIM_BUFFER_SIZE/2];
    NvmeIoDsmRangeDefinition_t* temp;

    for (seg = 1; seg < len; seg += seg)
    {
        for (start = 0; start < len; start += seg * 2)
        {
            mid    = MIN(start + seg, len);
            high   = MIN(start + seg * 2, len);
            start1 = k    = low = start;
            start2 = end1 = mid;
            end2   = high;
            while (start1 < end1 && start2 < end2)
            {
                b[k++] = a[start1].startingLba < a[start2].startingLba ? a[start1++] : a[start2++];
            }
            while (start1 < end1)
            {
                b[k++] = a[start1++];
            }
            while (start2 < end2)
            {
                b[k++] = a[start2++];
            }
        }
        temp = a;
        a = b;
        b = temp;
    }
    if (a != pDsm)
    {
        // for (i = 0; i < len; i++)
        // {
        //     b[i] = a[i];
        // }
        MEM_COPY(b, a, len * sizeof(NvmeIoDsmRangeDefinition_t));
    }

}
#else
ATTR_ALWAYS_INLINE void NvmeDatasetLbaSorting(void* pBuffer, uint32_t entryCnt)
{
    NvmeIoDsmRangeDefinition_t    tempEntry;
    NvmeIoDsmRangeDefinition_t*   pDataset = (NvmeIoDsmRangeDefinition_t*)pBuffer;
    uint8_t         needSwap = TRUE;
    uint8_t         i,j;

    for (i = 0; (i < entryCnt - 1) && needSwap; i++)
    {
        needSwap = FALSE;
        for (j = 0; j < entryCnt - 1 - i; j++)
        {
            if (pDataset[j].startingLba > pDataset[j + 1].startingLba)
            {
                tempEntry = pDataset[i];
                pDataset[i] = pDataset[j];
                pDataset[j] = tempEntry;
                needSwap = TRUE;
            }
        }
    }
}
#endif

//-----------------------------------------------------------------------------
/**
    Rearrange data set management buffer.

    @param[in]  pSrcBuf    Original data set management buffer pointer
    @param[in]  pDestBuf   Re-arrange buffer pointer
    @param[in]  entryCnt   Data set management entry count
    @param[in]  pHcmdQ     Host command queue pointer
    @param[in]  nsId0      namespace id (zero base)
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint16_t NvmeDataSetParsebuf(uint8_t* pSrcBuf, uint8_t* pDestBuf, HostCmd_t* pHostCmd)
{
    uint64_t newLen, newLba;
    uint32_t entryCnt, nsId0;
    uint16_t lbaf, currIdx, newIdx;
    NvmeIoDsmRangeDefinition_t* pNvmeDataSet;
    FioTrimFmt_t* pFioDataSet;

    //TODO : need to sync namespace table

    newLen = newLba  = 0;
    newIdx = currIdx = lbaf = 0;
    pNvmeDataSet = (NvmeIoDsmRangeDefinition_t*)&gFastDataSetBuf[0];
    pFioDataSet  = (FioTrimFmt_t*)&gFastDataSetBuf[TRIM_BUFFER_SIZE/2];
    entryCnt     = pHostCmd->miscInfo.ioTrim.trimInfo.dw10.b.nr + 1;
    nsId0        = pHostCmd->xferEntry.nsId;
    pHostCmd->TrimTotalnb = 0;
    // MEM_CLR(pNvmeDataSet, TRIM_BUFFER_SIZE);
    MEM_COPY(pNvmeDataSet, pSrcBuf, entryCnt * sizeof(NvmeIoDsmRangeDefinition_t));
    if(entryCnt > 1)
    {
        #if NVME_DSM_QUICKSORT_EN
        NvmeDataSetSorting(pNvmeDataSet, entryCnt);
        #else
        NvmeDatasetLbaSorting(pNvmeDataSet, entryCnt);
        #endif
    }

    while (currIdx < entryCnt)
    {
        //Debug_Log(cLogHost, cLogAllLevels, ("[TRIM] NCAP|%X_%X  LBA|%X_%X NB|%X\n", GET_B63_32(sNvmeIoMgr.nsInfo.ns[nsId0].NCAP), GET_B31_00(sNvmeIoMgr.nsInfo.ns[nsId0].NCAP), GET_B63_32(pNvmeDataSet[currIdx].startingLba), GET_B31_00(pNvmeDataSet[currIdx].startingLba), pNvmeDataSet[currIdx].lengthInLogicalBlocks));
        #if (DEBUG_DSM_TIMING == ENABLE)
            Debug_Log(cLogHost, cLogAllLevels, ("[TRIM] NCAP|%X_%X  LBA|%X_%X NB|%X\n", GET_B63_32(sNvmeIoMgr.nsInfo.ns[nsId0].NCAP), GET_B31_00(sNvmeIoMgr.nsInfo.ns[nsId0].NCAP), GET_B63_32(pNvmeDataSet[currIdx].startingLba), GET_B31_00(pNvmeDataSet[currIdx].startingLba), pNvmeDataSet[currIdx].lengthInLogicalBlocks));
        #endif

        if (pNvmeDataSet[currIdx].contextAttributes.af > 5)  // 6h:Fh  Reserved
        {
            pHostCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return 0;
        }

        if ((pNvmeDataSet[currIdx].startingLba > sNvmeIoMgr.nsInfo.ns[nsId0].NCAP) || ((pNvmeDataSet[currIdx].startingLba + pNvmeDataSet[currIdx].lengthInLogicalBlocks) > sNvmeIoMgr.nsInfo.ns[nsId0].NCAP))
        {
            if (pNvmeDataSet[currIdx].startingLba >= sNvmeIoMgr.nsInfo.ns[nsId0].NCAP) // error parameter, SLBA or NLB ?
            {
                pHostCmd->error = Nvme_MakeGenericCommandErrorCode(cLbaOutOfRange, NO_MORE_STATUS_INFO, DO_NOT_RETRY);;
            }
            else
            {
                pHostCmd->error = Nvme_MakeGenericCommandErrorCode(cLbaOutOfRange, NO_MORE_STATUS_INFO, DO_NOT_RETRY);;
            }
            return 0;
        }
        pHostCmd->TrimTotalnb += pNvmeDataSet[currIdx].lengthInLogicalBlocks;
        if (currIdx == 0)
        {
            newLba = pNvmeDataSet[currIdx].startingLba;
            newLen = pNvmeDataSet[currIdx].lengthInLogicalBlocks;
        }
        else if ((newLba + newLen) == pNvmeDataSet[currIdx].startingLba)  // continue lba
        {
            newLen += pNvmeDataSet[currIdx].lengthInLogicalBlocks;
        }
        else
        {
            pFioDataSet[newIdx].laaStart = ((newLba + _deviceDataFormatList[lbaf].cau_mask) >> _deviceDataFormatList[lbaf].cau_shift) + sNvmeIoMgr.nsInfo.ns[nsId0].laa_start;
            pFioDataSet[newIdx].laaEnd   = ((newLba + newLen)                    >> _deviceDataFormatList[lbaf].cau_shift) + sNvmeIoMgr.nsInfo.ns[nsId0].laa_start;

            //TODO: UNCT need modfiy
            //UNCT_CHECK_DO_DELETE((newLba << _deviceDataFormatList[lbaf].hau_shift) + (gNvmeIfMgr.ns[nsId0].table.laa_start << HAU_PER_CAU_SFT), newLen << cLBAFTable[lbaf].hau_shift, DISABLE);

            if (TRIM_CHECK_VALID(pFioDataSet[newIdx].laaStart, pFioDataSet[newIdx].laaEnd))
            {
                newIdx++;
            }
            else
            {
                pFioDataSet[newIdx].laaStart = pFioDataSet[newIdx].laaEnd = 0;
            }

            newLba = pNvmeDataSet[currIdx].startingLba;
            newLen = pNvmeDataSet[currIdx].lengthInLogicalBlocks;
        }

        currIdx++;
    }

    pFioDataSet[newIdx].laaStart = ((newLba + _deviceDataFormatList[lbaf].cau_mask) >> _deviceDataFormatList[lbaf].cau_shift) + sNvmeIoMgr.nsInfo.ns[nsId0].laa_start;
    pFioDataSet[newIdx].laaEnd   = ((newLba + newLen)                    >> _deviceDataFormatList[lbaf].cau_shift) + sNvmeIoMgr.nsInfo.ns[nsId0].laa_start;

    //TODO: UNCT need modfiy
    //UNCT_CHECK_DO_DELETE((newLba << cLBAFTable[lbaf].hau_shift) + (gNvmeIfMgr.ns[nsId0].table.laa_start << HAU_PER_CAU_SFT), newLen << _deviceDataFormatList[lbaf].hau_shift, ENABLE);

    if (TRIM_CHECK_VALID(pFioDataSet[newIdx].laaStart, pFioDataSet[newIdx].laaEnd))
    {
        newIdx++;
    }

    MEM_COPY((PVOID)pDestBuf, (PVOID)pFioDataSet, sizeof(FioTrimFmt_t) * newIdx);

    return newIdx;
}


void NvmeCmd_DatasetManagement(HostCmd_t* pHostCmd)
{
    // MsgTrimCmd_t trimMsg = {0};
    Error_t result = cEcNoError;
    uint16_t numberOfRanges;

    pHostCmd->busy = cMsgAllocated;
    numberOfRanges = pHostCmd->miscInfo.ioTrim.trimInfo.dw10.b.nr + 1;
    pHostCmd->xferEntry.nb = pHostCmd->miscInfo.ioTrim.trimInfo.dw10.b.nr;
    pHostCmd->xferEntry.opCode = cBufferOpTrim;

    HOST_TRIM_SET_QD1(TRUE);
    if ((numberOfRanges != 0) && (pHostCmd->miscInfo.ioTrim.trimInfo.dw11.b.ad))
    {
        void *pEntry;
#if (DEBUG_DSM_TIMING == ENABLE)
        Debug_Log(cLogCommon, cLogAllLevels, ("[TRIM] Trim Buffer Transfer :%x\n", pHostCmd->xferEntry.hostCmdId));
#endif

        if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gPpIpccSqMgr[cHpBuffer_SqIoCmd], sizeof(IpcIOMsg_t))) != NULL)
        {
            IpcIOMsg_t IoMsg = {0};

            if (gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_IPCC_IO_TO_BUFF])
            {
                HostCmd_PushTail(HCMD_POOL_WAIT_IPCC_IO_TO_BUFF, pHostCmd);
                pHostCmd = HostCmd_PopHead(HCMD_POOL_WAIT_IPCC_IO_TO_BUFF);
            }

            IoMsg.xferEntry = pHostCmd->xferEntry;
            gHostProMgr.hostProcReqCnt[cBuffCommand]++; // TODO: Modify to cTrimCommand sync with writeUncorrectable command flow
            HCMD_SET_STATE(pHostCmd, cHcmdStateIpccToBuffer);
            MEM_COPY((uint8_t *)pEntry, (uint8_t *)&IoMsg, sizeof(IpcIOMsg_t));
            HALIPCC_UPDT_PQ_WR_PTR(gPpIpccSqMgr[cHpBuffer_SqIoCmd], sizeof(IpcIOMsg_t));
        }
        else
        {
            HostCmd_PushTail(HCMD_POOL_WAIT_IPCC_IO_TO_BUFF, pHostCmd);
        }
    }
    else
    {
// Send Complete directly
#if (DEBUG_DSM_TIMING == ENABLE)
        Debug_Log(cLogCommon, cLogAllLevels, ("[TRIM] Send Complete directly:%x\n", pHostCmd->xferEntry.hostCmdId));
#endif
        pHostCmd->state = cHcmdStatePostCQ;
        gHostProMgr.hostProcReqCnt[cBuffCommand]++; // TODO: Modify to cTrimCommand sync with writeUncorrectable command flow

        HostCmd_PushTail(HCMD_POOL_WAIT_TRIM_DONE, pHostCmd);
    }
}
