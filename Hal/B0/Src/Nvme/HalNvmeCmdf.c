//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file HalNvmeCmdf.c
*
* The NVME command fetcher module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "RegNvmeCmdf.h"
#include "RegNvmeCsrm.h"
#include "RegNvmeCent.h"
#include "ErrorCodes.h"
#include "MrvlGen.h"
#include "HalClock.h"
#include "HalNvmeCmdf.h"
#include "HalNvmeFwia.h"
#include "NvmeSramData.h"
#include "HalNvmeCent.h"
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
uint32_t gCmdFmtSize =0;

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
    @brief Configure the arbitration Operation mode.

    @param[in]  mode            the arbitration operation mode

    @return     Error_t         cEcOutOfRange: input out of range.
                                cEcNoError: configure the arbitration Operation mode is success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CmdfSetOpMode(NvmeCmdfArbOpMode_t mode)
{
    if(mode > cNvmeCmdfArbOpManual)
    {
        return cEcOutOfRange;
    }
    else
    {
        rNvmeCmdf.cmdfCfg.b.OPMODE = mode;
        return cEcNoError;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set I/O cmd destination mode. The destination mode determines if the original I/O command \n
           is also transferred to an external command buffer, such as DDR or internal SRAM. \n
           The Command Buffer size requirement is 256x72 bytes (where 256 is the total command index).

    @param[in]  enalbe       TURE: enable I/O cmd destination mode. FALSE: disable I/O cmd destination mode
    @param[in]  addr         the base addresss of the command preservation buffer.

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfSetIoCmdDestMode(bool enable, uint32_t addr)
{
    rNvmeCmdf.cmdfCfg.b.DESTMODE = enable ? 1 : 0;
    if(enable)
    {
        rNvmeCmdf.cmdfAxiBufAddr = addr;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set Command Format Mode

    @param[in]  mode        the command format mode
    @param[in]  dwCnt       the DW count of the original I/O command should be pushed into FW IO Command    \n
                            FIFO,This is only valid when cNvmeCmdfCmdFmtMix
    @param[in]  dwBitmap    the enable bits determines which of DW15-DW0 of the original I/O command should \n
                            be pushed,This is only valid when cNvmeCmdfCmdFmtMix

    @return     Error_t  cEcOutOfRange: input out of range.
                            cEcNoError: configure Command Format Mode is success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CmdfSetCmdFmtMode(NvmeCmdfCmdFmtMode_t mode, uint8_t dwCnt, uint16_t dwBitmap)
{
    if(mode > cNvmeCmdfCmdFmtMix)
    {
        return cEcOutOfRange;
    }

    rNvmeCmdf.cmdfCfg.b.FOMTMODE = mode;

    /*if (HalNvme_CentralControlIsConsistentCmplEnabled())
    {
        //BIT(1) :NSID value is come from DW1 in the nvme interface DW0~DW15
        gCmdFmtSize = Mrvl_CountOneBit(dwBitmap) + sizeof(NvmeFwIoCmdFmtConsistentCmplDWs_t)/4;
    }
    else
    {
        gCmdFmtSize = Mrvl_CountOneBit(dwBitmap)+ sizeof(NvmeFwIoCmdFmt5DWs_t)/4;
    }*/

    if (mode == cNvmeCmdfCmdFmtMix)
    {
        //if (dwCnt != HalNvme_GetCmdFmtSize())
		if (dwCnt != (Mrvl_CountOneBit(dwBitmap) + (sizeof(NvmeFwIoCmdFmt5DWs_t) / 4)))
        {
            return cEcInvalidParameter;
        }
        rNvmeCmdf.cmdfDwBitmapEn.b.NVME_CMDF_DW_BITMAP_EN = dwBitmap;
        rNvmeCmdf.cmdfDwBitmapEn.b.NVME_CMDF_FW_DW_CNT = dwCnt;
    }
    rNvmeCsrm.csrmIoCommandFifoEntrySize.b.ENTRY_SIZE = dwCnt;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or Disable Cmdf Pause on Error. When this function enable, the command fetcher can be paused \n
           when the PCIe related data transfer error occurs during command fetching.

    @param[in]  enalbe       TURE:Enable pause on error. FALSE: Disable pause on error.

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfEnablePauseOnErr(bool enable)
{
    rNvmeCmdf.cmdfCfg.b.PAUSEONERR = enable ? 1 : 0;
}
//-----------------------------------------------------------------------------
/**
    @brief After errors that paused the command fetcher are resolved, resume command fetcher.

    @param[in]  None

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfResumeFetchCmd(void)
{
    rNvmeCmdf.cmdfCmd.b.RESUME = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Set CSRAM DW0/DW1 preset values from the following Cmdf registers(CMDF_WR_CMD_PRESET_DW0 CMDF_WR_CMD_PRESET_DW1 \n
           CMDF_RD_CMD_PRESET_DW0 CMDF_RD_CMD_PRESET_DW1)

    @param[in]  wrDw0           determins the write command preset Dword 0 CMDF_WR_CMD_PRESET_DW0
    @param[in]  wrDw1           determins the write command preset Dword 1 CMDF_WR_CMD_PRESET_DW1
    @param[in]  rdDw0           determins the read command preset Dword 0 CMDF_RD_CMD_PRESET_DW0
    @param[in]  rdDw1           determins the read command preset Dword 1 CMDF_RD_CMD_PRESET_DW1

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfSetPresetContentFromRegister(uint32_t wrDw0, uint32_t wrDw1, uint32_t rdDw0, uint32_t rdDw1)
{
    rNvmeCmdf.cmdfWrCmdPresetDw[0] = wrDw0;
    rNvmeCmdf.cmdfWrCmdPresetDw[1] = wrDw1;
    rNvmeCmdf.cmdfRdCmdPresetDw[0] = rdDw0;
    rNvmeCmdf.cmdfRdCmdPresetDw[1] = rdDw1;
}

//-----------------------------------------------------------------------------
/**
    @brief Get CSRAM DW0/DW1 preset values from the following Cmdf registers(CMDF_WR_CMD_PRESET_DW0 CMDF_WR_CMD_PRESET_DW1 \n
           CMDF_RD_CMD_PRESET_DW0 CMDF_RD_CMD_PRESET_DW1)

    @param[out]  wrDw0          output informations: the write command preset Dword 0 CMDF_WR_CMD_PRESET_DW0
    @param[out]  wrDw1          output informations: the write command preset Dword 1 CMDF_WR_CMD_PRESET_DW1
    @param[out]  rdDw0          output informations: the read command preset Dword 0 CMDF_RD_CMD_PRESET_DW0
    @param[out]  rdDw1          output informations: the read command preset Dword 1 CMDF_RD_CMD_PRESET_DW1

    @return     Error_t        cEcNoError: no error
                               cEcInvalidParameter: input parameter NULL
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CmdfGetPresetContentFromRegister(uint32_t* wrDw0, uint32_t* wrDw1, uint32_t* rdDw0, uint32_t* rdDw1)
{
    if ((NULL != wrDw0) && (NULL != wrDw1) && (NULL != rdDw0) && (NULL != rdDw1))
    {
        *wrDw0 = rNvmeCmdf.cmdfWrCmdPresetDw[0];
        *wrDw1 = rNvmeCmdf.cmdfWrCmdPresetDw[1];
        *rdDw0 = rNvmeCmdf.cmdfRdCmdPresetDw[0];
        *rdDw1 = rNvmeCmdf.cmdfRdCmdPresetDw[1];
        return cEcNoError;
    }
    return cEcInvalidParameter;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the maximum namespace id, If NSID is greater than this register but not FFFF_FFFFh then HW generate erro

    @param[in] maxNsId      Determine which bit of NSPreset in NS Table need to be written to HW_IO_CMD

    @return    None
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfSetMaxNsId(uint32_t maxNsId)
{
    rNvmeCmdf.cmdfMaxNsid.b.CMDF_MAX_NSID = maxNsId;
}

//-----------------------------------------------------------------------------
/**
    @brief Set CSRAM DW0 preset values from the Preset Namespace Table information and determines \n
           the LBAF, MS, PI, PIL, RM, and CD preset values
    @param[in] lbafSrc          LBAF and MS source:
                                                    cNvmeCmdfFromRegister - CMDF Register 60h or 68h,
                                                    cNvmeCmdfFromNsTable - Namespace table per NSID
    @param[in] enhancedSrc      PI and PIL source:
                                                    cNvmeCmdfFromRegister - CMDF Register 60h or 68h,
                                                    cNvmeCmdfFromNsTable - Namespace table per NSID
    @param[in] nsPresetMsk      Determine which bit of NSPreset in NS Table need to be written to HW_IO_CMD

    @return    None
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfSetPresetMode(NvmeCmdfPresetSrc_t lbafSrc, NvmeCmdfPresetSrc_t enhancedSrc, uint32_t nsPresetMsk)
{
    rNvmeCmdf.cmdfCfg.b.PRESETMODE = lbafSrc;
    rNvmeCmdf.cmdfCfg.b.NSPRESETMODE = enhancedSrc;
    rNvmeCmdf.cmdfNsPresetMask = nsPresetMsk;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Cmdf Data Unit Preset by NVMe hardward for each read and write command. \n
           By the way, the compare command is always handled by firmware.

    @param[in]  enalbe         TURE:Enable hardware preset. FALSE: Disable hardware preset.

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfEnableDuPreset(bool enable)
{
    rNvmeCmdf.cmdfCfg.b.DUPRESETMODE = enable ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Cmdf Data Unit Size for Data Manager Data Count. This statistic of Data Count are measured in the size of input.

    @param[in]  dataUnitSize   The data unit size, the value include:
                               0 : 512 Bytes
                               3 : 4 K Bytes

    @return     Error_t         Error_t  cEcOutOfRange: dataUnitSize mode out of range
                                            cEcNoError: configure Cmdf Data Unit Size is success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CmdfSetDuSize(NvmeCmdfDataUnitSize_t dataUnitSize)
{
    if(dataUnitSize > cNvmeCmdfDataUnitSize_4K)
    {
        return cEcOutOfRange;
    }
    else
    {
        rNvmeCmdf.cmdfCfg.b.DATAUNITSIZE = dataUnitSize;

        return cEcNoError;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable FW to update Data Unit Table.

    @param[in]  enable   true: FW update DU table; false: CMDF update DU table

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfEnableFwUpdateDuTable(bool enable)
{
    if (enable)
    {
        rNvmeCmdf.cmdfCfg.b.TH_PUT_FW_DU_UP_EN = 1;
    }
    else
    {
        rNvmeCmdf.cmdfCfg.b.TH_PUT_FW_DU_UP_EN = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Host Command DW12/DW13 store. Enable the corresponding bit would allow the firmware receiving DW12/DW13 \n
           of the Host Command in the Firmware IO Command FIFO.

    @param[in]  dw12         Determine DW12 of the host command in FW IO Command FIFO
    @param[in]  dw13         Determine DW13 of the host command in FW IO Command FIFO

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfEnableDwStore(bool dw12, bool dw13)
{
    rNvmeCmdf.cmdfCfg.b.NVME_CMDF_DW12_EN = dw12;
    rNvmeCmdf.cmdfCfg.b.NVME_CMDF_DW13_EN = dw13;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable Host Command structure check

    @param[in]  checkInfo    The value of NvmeCmdfCmdCheckInfo_t which is the union of NvmeCmdfCmdCheck_t

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfEnableCmdCheck(NvmeCmdfCmdCheckInfo_t checkInfo)
{
    rNvmeCmdf.cmdfCmdChkEn.all = checkInfo.all & 0x1FFF;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Host Command structure check information

    @param[in]  None

    @return    Host Command structure check information
**/
//-----------------------------------------------------------------------------
NvmeCmdfCmdCheckInfo_t HalNvme_CmdfGetCmdCheckInfo(void)
{
    return (NvmeCmdfCmdCheckInfo_t)(rNvmeCmdf.cmdfCmdChkEn.all);
}

//-----------------------------------------------------------------------------
/**
    @brief In Manual command fetching mode, Configure the the dedicated FID/FQID that win arbitration and \n
           the Number of host commands to Configure fetcher. Need to Configure the Arbitration Operation Mode \n
           to be Manual command fetching mode in HalNvme_CmdfSetArbOpMode before call this API.

    @param[in] fid         Function ID.
    @param[in] fqid        The Submission Queue ID of the specific function that win the current arbitration.
    @param[in] fetchNum    Number of host commands to fetch

    @return    Error_t  cEcOutOfRange: invalid function ID or Queue ID.
                           cEcNoError: configure success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CmdfConfigureArb(uint32_t fid, uint32_t fqid, uint32_t fetchNum)
{
    CHECK_FID_RANGE(fid, cEcOutOfRange);
    CHECK_FQID_RANGE(fqid, cEcOutOfRange);

    rNvmeCmdf.cmdfFwArbId.b.FID = fid;
    rNvmeCmdf.cmdfFwArbId.b.QID = fqid;
    rNvmeCmdf.cmdfFwArbNum.b.FETNUM = fetchNum;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Trigger Command Fetcher to fetch the host command when the firmware fetchs manually

    @param[in]  None

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfTriggerFetchCmd(void)
{
    rNvmeCmdf.cmdfCmd.b.START = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if the Command Fetcher have Done fetching the Host Command which is requested by firmware.

    @param[in]  None

    @return     bool        TRUE:  Fetching complete.
                            FALSE: Fetching incomplete.
**/
//-----------------------------------------------------------------------------
bool HalNvme_CmdfIsFetchCmdDone(void)
{
    return (rNvmeCmdf.cmdfEngStatus.b.DONE == 1);
}

//-----------------------------------------------------------------------------
/**
    @brief Set the timeout length of the Command Fetcher timer.If the CMDF internal counter reaches the threshold       \n
           specified in this field and hardware resource is still not available, the Command Fetcher aborts the current \n
           fetching and generate command fetching time-out event.

    @param[in]  timeOut     The Command Fetcher TimeOut length in ms. If Set 0 ,the timer be disable. The timer also \n
                            would be disable when timeOut is so large that make tickerNum exceed the allowable threshold (0<tickerNum <0xffff). \n

    @return     None
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalNvme_CmdfSetFetcherTimerThreshold(uint16_t timeOut)
{
    uint32_t nvmeFreqHz;
    uint64_t ms2Tick;
    uint32_t tickerNum;

    if (timeOut == 0)
    {
        rNvmeCmdf.cmdfFetTimer.b.THRESHOLD = 0xFFFF;
        return;
    }

    nvmeFreqHz = HalClock_GetNvmeClock() * MHZ;
    ms2Tick =(uint64_t)(timeOut) * nvmeFreqHz / 1000;
    tickerNum = ms2Tick / rNvmeCent.centTimerCtrl.b.NUMCLK;

    if (tickerNum > 0xFFFF)
    {
        tickerNum = 0xFFFF;
    }

    rNvmeCmdf.cmdfFetTimer.b.THRESHOLD = tickerNum;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if the Command Fetcher State is idle

    @param[in]            None

    @return               TRUE: idle, FALSE: busy
**/
//-----------------------------------------------------------------------------
bool HalNvme_CmdfIsIdle(void)
{
    return (rNvmeCmdf.cmdfEngStatus.b.CTRLSTATE == 0);
}

//-----------------------------------------------------------------------------
/**
    @brief Abort all the AXI pending write requests in the AXI master, \n
           need to call HalNvme_CmdfIsAxiReqAbortDone to check if the abort is complete.

    @param[in]              None

    @return                 None
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfAbortAxiReq(void)
{
    rNvmeCmdf.cmdfAxiCtrl.b.ABORT = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if the Command Fetcher AXI Abort Request is Done, if the abort complete, \n
           then clear AXI Request Abort(0x15010044[0]).

    @param[in]             None

    @return                TRUE:  Abort done, AXI master has successfully dropped all the pending write requests
                           FALSE: Not done
**/
//-----------------------------------------------------------------------------
bool HalNvme_CmdfIsAxiReqAbortDone(void)
{
    if (rNvmeCmdf.cmdfAxiStatus.b.ABORTDONE == 1)
    {
        rNvmeCmdf.cmdfAxiCtrl.b.ABORT = 0;

        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Read the Command Fetcher error FIFO counter

    @param[in]   None

    @return      uint32_t  The error FIFO count
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CmdfGetErrorFifoCnt(void)
{
    return rNvmeCmdf.cmdfErrFifoCnt.b.COUNTER;
}

//-----------------------------------------------------------------------------
/**
    @brief Retrieve a 64-bit Command Fetcher error FIFO message

    @param[in]  None

    @return     NvmeCmdfErrorMsg_t  error FIFO message
**/
//-----------------------------------------------------------------------------
NvmeCmdfErrorMsg_t HalNvme_CmdfRetrieveErrorMsg(void)
{
    uint32_t cmdfErrFifoDw1 = rNvmeCmdf.cmdfErrFifoDw[1];
    uint32_t cmdfErrFifoDw0 = rNvmeCmdf.cmdfErrFifoDw[0];
    return (NvmeCmdfErrorMsg_t)MAKE_U64(cmdfErrFifoDw1, cmdfErrFifoDw0);
}

//-----------------------------------------------------------------------------
/**
    @brief Set the CMDF_RD_CMD_DU_WEIGHT that calculated Cur_Du in function ID
          mapping table when read command is received.

    @param[in] weight that that calculated Cur_Du for read command in function ID mapping table

    @return  None
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfSetRdCmdDuWeight(uint16_t weight)
{
    if(weight > 0xF)
    {
        weight = 0xF;
    }

    rNvmeCmdf.cmdfCmdDuWeight.b.RD_CMD_DU_WEIGHT = weight;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the CMDF_WR_CMD_DU_WEIGHT that calculated Cur_Du in function ID
          mapping table when write command is received.

    @param[in] weight that that calculated Cur_Du for write command in function ID mapping table

    @return None
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfSetWrCmdDuWeight(uint16_t weight)
{
    if(weight > 0xF)
    {
        weight = 0xF;
    }

    rNvmeCmdf.cmdfCmdDuWeight.b.WR_CMD_DU_WEIGHT = weight;
}

//-----------------------------------------------------------------------------
/**
    @brief hw have configured fw io command format size

    @param[in]  None

    @return     uint32_t  fw io command format size
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_GetCmdFmtSize(void)
{
    return gCmdFmtSize;
}
