//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/*******************************************************************************//**
*
* @file HalHwll.c
*
* <NVMe Hardware Linked List control API codes>
*
***********************************************************************************/
/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "SysTypes.h"
#include "MemoryMapR8.h"
#include "RegNvmeHwll.h"
#include "HalNvmeHwll.h"
#include "NvmeSramData.h"
#include "MrvlGen.h"
#include "MemorySection.h"
/***********************************************************************************
* *                                                                                *
* Constant Definitions *                                                           *
* *                                                                                *
***********************************************************************************/
static const uint32_t cMaxAuCount = 128;

/***********************************************************************************
* *                                                                                *
* Macros Definitions *                                                             *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Private Data Type Definitions *                                                  *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Private Function Proto-type Definitions *                                        *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Data declaration: Private or Public *                                            *
* *                                                                                *
***********************************************************************************/
static uint32_t hwllRerservedSlotEntryNumForFw = 0;

/***********************************************************************************
* *                                                                                *
* Imported Data Proto-type Without Header Include *                                *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Imported Function Proto-type Without Header Include *                            *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Public Function Definitions *                                                    *
* *                                                                                *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Intialize the Base Address of Hardware Link List primary/secondary memory, and   \n
           Set AU Memory Block Size and the number of AUs which can be stored in the memory.

    @param[in]  addrMode        Buffer Address Mode, this value are defined by NvmeHwllBaseAdrMode_t.
    @param[in]  priMemBaseAddr  Primary memory Address in IDS
    @param[in]  priMemSize      Primary memory size
    @param[in]  extMemBaseAddr  Hardware Linked List external Memory.(unit in Bytes)
    @param[in]  extMemSize      Hardware Link List External Memory Size(unit in Bytes).
    @param[in]  auSize          The AU memory block size for a single link entry(unit in Bytes).

    @return     Error_t         cEcNoError     Configuration successfully
                                cEcOutOfRange  AddrMode is invalid
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllSetMemAddress(NvmeHwllAddrMode_t addrMode, uint32_t priMemBaseAddr, uint32_t priMemSize, uint32_t extMemBaseAddr, uint32_t extMemSize, uint32_t auSize)
{
    if (addrMode > cDwordAddressMode)
    {
        return cEcOutOfRange;
    }

    rNvmeHwll.hwllCfg.b.BUF_ADDR_MODE = addrMode;

    if (addrMode == cByteAddressMode)
    {
        rNvmeHwll.hwllPriMemBaddr = (uint32_t)priMemBaseAddr;
        rNvmeHwll.hwllSecMemBaddr = (uint32_t)extMemBaseAddr;
    }
    else
    {
        rNvmeHwll.hwllPriMemBaddr = priMemBaseAddr >> 2;
        rNvmeHwll.hwllSecMemBaddr = (uint32_t)(extMemBaseAddr >> 2);
    }

    rNvmeHwll.hwllCfg.b.AU_MEM_BLK_SIZE = (auSize >> 2);
    rNvmeHwll.hwllMemAllocation.b.PRI_MEM_SIZE = priMemSize / auSize;

    rNvmeHwll.hwllMemAllocation.b.SEC_MEM_SIZE = MIN((extMemSize / auSize),(cMaxAuCount - (priMemSize / auSize)));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable Firmware Head/Tail Table Initialization Request.

    @param[in]  enable  TRUE:  Send a head/tail pointer initialization request to the hardware link list.
                        FALSE: Disable the request.

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_HwllEnableHTinitRequest(bool enable)
{
    rNvmeHwll.hwllEcuAccCtrl0.b.FW_MEM_INIT_REQ = enable;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the Firmware Head/Tail Initialization is completed.

    @param[in]  None

    @return     bool  TRUE:  Head/tail initialization is complete.
                      FALSE: Head/tail initialization is not complete.
**/
//-----------------------------------------------------------------------------
bool HalNvme_HwllIsHTinitDone(void)
{
    return (rNvmeHwll.hwllEcuAccCtrl0.b.FW_MEM_INIT_DONE == 1);
}

//-----------------------------------------------------------------------------
/**
    @brief Intialize the link search mode of Hardware Linklist.

    @param[in]  linkMode        Hardware Link List Link Search Mode, This value are defined byNvmeHwllLinkSearchMode_t.

    @return     Error_t         cEcNoError     Configuration successfully
                                cEcOutOfRange  AddrMode is invalid
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllSelectLinkSearchMode(NvmeHwllLinkSearchMode_t linkMode)
{
    if (linkMode > cLinkSearchMode2)
    {
        return cEcOutOfRange;
    }

    rNvmeHwll.hwllCfg.b.LNK_SEARCH_MODE = linkMode;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Clean Hardware Link List Hardware Command by Command Index.

    @param[in]  cmdIndex  Command index of hardware command.

    @return     Error_t      cEcNoError            Clean Hardware Link List Hardware Command successfully
                             cEcTimeOut            Clean Hardware Link List Hardware Command time out
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllClearHwCommand(uint16_t cmdIndex)
{
    rNvmeHwll.hwllErrCtrl.b.CMD_IDX = cmdIndex;
    rNvmeHwll.hwllErrCtrl.b.HW_CMD_CLEAR = 1;

    if (Mrvl_WaitValueU32((uint32_t)&rNvmeHwll.hwllErrStatus, 1, 1, 1000*1000) != cEcNoError)
    {
        return cEcTimeOut;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Intialize and Setup HWLL Link for Firmware Allocation usage

    @param[in]  slotNum    the nubmer of link list slot entry which will be reserved for Firmware usage

    @return     Error_t    cEcInvalidParameter: slotNum is out of the range
                           cEcNoError: successful
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllConfigSlotEntryNumForFw(uint32_t slotNum)
{
    uint32_t secMemSize = rNvmeHwll.hwllMemAllocation.b.SEC_MEM_SIZE;
    rNvmeHwll.hwllLinkAllocation0.b.LINK_ALLOCATION_ECU0 = 0;
    rNvmeHwll.hwllLinkAllocation0.b.ECU0_EN = 1;

    if(slotNum > secMemSize)
    {
        return cEcInvalidParameter;
    }

    hwllRerservedSlotEntryNumForFw = slotNum;
    //(PRI_MEM_SIZE + SEC_MEM_SIZE) will be the number of buffer slots exclusively for HW.
    //The remaining will be exclusively for FW.
    rNvmeHwll.hwllMemAllocation.b.SEC_MEM_SIZE = secMemSize - slotNum;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief assign an available link list slot entry for Firmware Allocation usage

    @param[in]  None

    @return     uint32    0~127: the index of link list entry
                          0xFFFF: if there is no availabe entry in link list array.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_HwllAssignHwllSlotEntryForFw(void)
{
    uint32_t hwHwllSlots = rNvmeHwll.hwllMemAllocation.b.PRI_MEM_SIZE + rNvmeHwll.hwllMemAllocation.b.SEC_MEM_SIZE;
    uint32_t totalHwllSlots = hwHwllSlots + hwllRerservedSlotEntryNumForFw;
    uint32_t pSlotData[4] = {0};
    uint32_t availSlotIndex = 0xFFFF;
    pSlotData[0] = rNvmeHwll.lnkAvalbS[0];
    pSlotData[1] = rNvmeHwll.lnkAvalbS[1];
    pSlotData[2] = rNvmeHwll.lnkAvalbS[2];
    pSlotData[3] = rNvmeHwll.lnkAvalbS[3];

    for(uint32_t slotIndex = hwHwllSlots; slotIndex < totalHwllSlots; slotIndex++)
    {
        if(0 == BA_TESTB_U32_L2M(pSlotData, slotIndex))
        {
            availSlotIndex = slotIndex;
            break;
        }
    }

    return availSlotIndex;
}

//-----------------------------------------------------------------------------
/**
    @brief builder request to Hwll manager by Firmware

    @param[in]  slotIndx    the slot entry accroding to the slotIndx will be used to builder request operations.

    @return     Error_t     cEcNoError: successful
                            cEcError: failed
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllBuilderRequestByFw(uint32_t slotIndx)
{
    Error_t ret;
    rNvmeHwll.hwllTableCtrl.b.FW_LNK_VLD_ADR = slotIndx;
    rNvmeHwll.hwllTableCtrl.b.FW_LNK_VLD_SET = 1;

    ret = Mrvl_WaitValueU32((uint32_t)&rNvmeHwll.hwllTableCtrl, BIT(2), BIT(2), 100000);

    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief get buffer address according the link list entry index starting from the address in HWLL_SEC_MEM_BASE_ADDR

    @param[in]  slotIndx    the slot entry index which will be used to acquired the buffer address in memory space.

    @return     uint32_t    the buffer address accroding to the slot entry index
                            U32_MAX: the slot index is out of range.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_HwllAcquireBufferAddr(uint32_t slotIndx)
{
    uint32_t hwHwllSlots = rNvmeHwll.hwllMemAllocation.b.PRI_MEM_SIZE + rNvmeHwll.hwllMemAllocation.b.SEC_MEM_SIZE;
    uint32_t totalHwllSlots = hwHwllSlots + hwllRerservedSlotEntryNumForFw;
    NvmeHwllAddrMode_t addrMode;
    uint32_t secMemoryBaseAddr;
    uint32_t auMemoryBlockSize;
    uint32_t bufferAddr;
    if(slotIndx < hwHwllSlots || slotIndx > totalHwllSlots)
    {
        return U32_MAX;
    }

    addrMode = rNvmeHwll.hwllCfg.b.BUF_ADDR_MODE;

    secMemoryBaseAddr = (addrMode == cByteAddressMode) ? rNvmeHwll.hwllSecMemBaddr : rNvmeHwll.hwllSecMemBaddr << 2;
    auMemoryBlockSize = rNvmeHwll.hwllCfg.b.AU_MEM_BLK_SIZE << 2;
    bufferAddr = secMemoryBaseAddr + auMemoryBlockSize * (slotIndx - rNvmeHwll.hwllMemAllocation.b.PRI_MEM_SIZE);
    return bufferAddr;
}

//-----------------------------------------------------------------------------
/**
    @brief builder write transfer done request to Hwll manager by Firmware

    @param[in]  slotIndx    the slot entry accroding to the slotIndx will be used to builder request operations.
    @param[in]  cmdIndx     the command index within the builder write transfer done request
    @param[in]  auIndx      the AU index within the builder write transfer done request
    @param[in]  zeroAu      flag for enabling/disabling HWLL_ZERO_AU feature of HWLL module,
                            if enabled indicates that the current AU is zero
                            and HW will automatically return zero-filled buffer for this AU.

    @return     Error_t     cEcNoError: successful
                            cEcError: failed
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllBuilderWriteXferDoneRequestByFw(uint32_t cmdIndx, uint32_t auIndx, uint32_t slotIndx, bool zeroAu)
{
    Error_t ret = cEcNoError;
    rNvmeHwll.hwllEcuAccCtrl1.b.CMD_IDX = cmdIndx;
    rNvmeHwll.hwllEcuAccCtrl1.b.AU_IDX = auIndx;
    rNvmeHwll.hwllEcuAccCtrl2.b.ATV_REQ_PTR = slotIndx;

    rNvmeHwll.hwllEcuAccCtrl0.b.ZERO_AU = zeroAu;
    rNvmeHwll.hwllEcuAccCtrl0.b.WXFER_DONE = 1;

    ret = Mrvl_WaitValueU32((uint32_t)&rNvmeHwll.hwllEcuAccCtrl0, BIT(4), BIT(4), 10000);
    if(cEcNoError == ret)
    {
        if(0 != rNvmeHwll.hwllEcuAccCtrl0.b.ECU_ACK_STATUS)
        {
            ret = cEcError;
        }
    }

    rNvmeHwll.hwllEcuAccCtrl0.all = 0;

    return ret;
}

//-----------------------------------------------------------------------------
/**
    @brief Looks up the HWLL HT table entry for command index.

    @param[in]  cmdIndex  Command index

    @return     uint32_t  HWLL HT table entry
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_HwllGetHtTableEntry(uint32_t cmdIndex)
{
    CHECK_HW_IO_CMD_RANGE(cmdIndex, U32_MAX);

    return  rNvmeHwllSram.hwllHtTable[cmdIndex];
}

//-----------------------------------------------------------------------------
/**
 *  @brief Get HWLL error count when HWLL error occur.
 *
 *  @return     uint32_t         HWLL error count
 */
//-----------------------------------------------------------------------------
uint32_t HalNvme_HwllGetErrorCount(void)
{
    return rNvmeHwll.hwllErrFifoCtrl.b.ERR_FIFO_CNT;
}

//-----------------------------------------------------------------------------
/**
 *  @brief Get HWLL error info when error occur
 *
 *  @param[out] nvmeHwllErrorMsg NVMe HWLL error messgae information
 *  @return     Error_t          cEcNoError: successful
 *                               cEcInvalidParameter: nvmeHwllErrorMsg is invalid
 */
//-----------------------------------------------------------------------------
Error_t HalNvme_HwllGetErrorInfo(NvmeHwllErrorMsg_t* nvmeHwllErrorMsg)
{
    CHECK_POINTER_VALUE(nvmeHwllErrorMsg, cEcInvalidParameter);
    rNvmeHwll.hwllErrFifoCtrl.b.ERR_FIFO_POP = 1;
    nvmeHwllErrorMsg->dw[1] =  rNvmeHwll.hwllErrFifoDw[1];
    nvmeHwllErrorMsg->dw[0] =  rNvmeHwll.hwllErrFifoDw[0];
    return cEcNoError;
}


DRAM_CODE uint32_t HalNvme_HwllInuseCnt(void)
{
    uint32_t pSlotData[4] = {0};
    uint32_t InuseCnt = 0;
    pSlotData[0] = rNvmeHwll.lnkAvalbS[0];
    pSlotData[1] = rNvmeHwll.lnkAvalbS[1];
    pSlotData[2] = rNvmeHwll.lnkAvalbS[2];
    pSlotData[3] = rNvmeHwll.lnkAvalbS[3];

    for (uint32_t slotIndex = 0; slotIndex < 128; slotIndex++)
    {
        if (BA_TESTB_U32_L2M(pSlotData, slotIndex))
        {
            InuseCnt++;
        }
    }
    return InuseCnt;
}
