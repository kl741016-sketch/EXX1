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
* @file HalNvmeCmdf.h
*
* Pure HAL API definition for CMDf(NVMe Comand fetcher).
*
***********************************************************************************/

#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "ErrorCodes.h"
#include "SysTypes.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/// @brief Nvme Cmdf Arbitration Operation mode
typedef enum
{
    cNvmeCmdfArbOpAuto = 0,                              ///< auto command fetching mode
    cNvmeCmdfArbOpManual,                                ///< manual command fetching mode
    cNumOfArbOpMode                                      ///< threshold value
} NvmeCmdfArbOpMode_t;

/// @brief Nvme Cmdf LBAF Preset
typedef enum
{
    cNvmeCmdfFromRegister = 0,                          ///< CMDF will direct write the DW0 with value in 60h or 68h
    cNvmeCmdfFromNsTable                                ///< CMDF will write the DW0 with the LBAF and MS chosen by NSID, and the other fields will be from the value in 60h or 68h
} NvmeCmdfPresetSrc_t;

/// @brief Nvme Cmdf Command Format Mode
typedef enum
{
    cNvmeCmdfCmdFmt5DWs = 0,                            ///< use the format defined by the Command Sram, 5DWs
    cNvmeCmdfCmdFmt17DWs,                               ///< use the original host command format, 17DWs
    cNvmeCmdfCmdFmtMix,                                 ///< use the mixed command format, 5DWs + specified DWs
    cNumOfFmtMode                                       ///< threshold value
} NvmeCmdfCmdFmtMode_t;

/// @brief Nvme Cmdf Data Unit Size
typedef enum
{
    cNvmeCmdfDataUnitSize_512B = 0,                     ///< 512 Bytes
    cNvmeCmdfDataUnitSize_4K = 3,                       ///< 4K Bytes
    cNumOfDataUnitSizeType                              ///< threshold value
} NvmeCmdfDataUnitSize_t;

/// @brief Nvme Cmdf Command structure check
typedef enum
{
    cNvmeCmdfPRPCheck      = BIT(1),                                ///< Command Structure PRP Check
    cNvmeCmdfNSIDCheck     = BIT(2),                                ///< Command Structure NSID Check
    cNvmeCmdfSGLCheck      = BIT(3),                                ///< Command Structure SGL Check
    cNvmeCmdfReadCmdCheck  = BIT(4),                                ///< Command Structure Read Check
    cNvmeCmdfNSSZCheck     = BIT(5),                                ///< Command Structure Namespace Check
    cNvmeCmdfRangeCheck    = BIT(6),                                ///< Command Structure Reange Check
    cNvmeCmdfPSDTCheck     = BIT(7),                                ///< Command Structure PSDT Check
    cNvmeCmdfMDTSCheck     = BIT(8),                                ///< Command Structure MDTS Check
    cNvmeCmdfPICheck       = BIT(9),                                ///< Command Structure PI Check
    cNvmeCmdfMPTRCheck     = BIT(10),                               ///< Command Structure MPTR Check
    cNvmeCmdfNSWPCheck     = BIT(11),                               ///< Command Structure namespace write protect Check
    cNvmeCmdfNSOWNCheck    = BIT(12),                               ///< Command Structure namespace ownership Check
    cNvmeCmdfMAXNSIDCheck  = BIT(13),                               ///< Command Structure max NSID Check
} NvmeCmdfCmdCheck_t;

/// @brief Nvme Cmdf Command structure check info which is the union of NvmeCmdfCmdCheck_t
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t PRPCheck       :1;
        uint32_t NSIDCheck      :1;
        uint32_t SGLCheck       :1;
        uint32_t ReadCmdCheck   :1;
        uint32_t NSSZCheck      :1;
        uint32_t RangeCheck     :1;
        uint32_t PSDTCheck      :1;
        uint32_t MDTSCheck      :1;
        uint32_t PICheck        :1;
        uint32_t MPTRCheck      :1;
        uint32_t NSWPCheck      :1;
        uint32_t NSOWNCheck     :1;
        uint32_t MAXNSIDCheck   :1;
    } b;
} NvmeCmdfCmdCheckInfo_t;

/// @brief Error Code 0x07: CMDF - CIABM Read Parity Error
typedef struct
{
    uint32_t ENTRY_OFFSEST   :16;   ///<BIT [15:00] Bitmap Entry Offset
    uint32_t RSVD_16_30      :15;   ///<BIT [30:16] reserved
    uint32_t CI              : 1;   ///<BIT [31]    Correction Information (0: Uncorrectable, 1: Correctable)
    uint32_t RSVD_32_55      :24;   ///<BIT [55:32] reserved
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeCmdfCiabmReadParityError_t;
COMPILE_ASSERT(sizeof(NvmeCmdfCiabmReadParityError_t)==(2 * 4), "sizeof(NvmeCmdfCiabmReadParityError_t) shall be (2*4) byte size");


/// @brief Error Code 0x0C: CMDF - PCIE Transfer Error
typedef struct
{
    uint32_t RSVD0           : 1;   ///<BIT [00]    Reserved
    uint32_t PCI_CMD_ERR     : 2;   ///<BIT [02:01] Command Fetching error.
                                    ///<            Bit[2] = Error occurs during data transfer phase.
                                    ///<            Bit[1] = Error occurs during request phase.
    uint32_t RSVD_03_11      : 9;   ///<BIT [11:03] Reserved
    uint32_t PI              : 1;   ///<BIT [12]    Phase Indicator (0:Read Data Tx, 1: Write Data Tx)
    uint32_t RSVD_13_14      : 2;   ///<BIT [14:13] Reserved
    uint32_t HW_AUTO_RECOVER : 1;   ///<BIT [15]    HW Auto Recover (0: No HW Auto Recover, 1: HW Auto Recover)
    uint32_t RSVD_16_29      :14;   ///<BIT [29:16] reserved
    uint32_t QT              : 1;   ///<BIT [30]    Queue Type (0=SQ, 1=CQ)
    uint32_t RSVD31          : 1;   ///<BIT [31]    reserved
    uint32_t QID             :16;   ///<BIT [47:32] Queue ID
    uint32_t FID             : 7;   ///<BIT [54:48] Function ID
    uint32_t PID             : 1;   ///<BIT [55]    Port ID
    uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
} NvmeCmdfPcieTransferError_t;
COMPILE_ASSERT(sizeof(NvmeCmdfPcieTransferError_t)==(2 * 4), "sizeof(NvmeCmdfPcieTransferError_t) shall be (2*4) byte size");

/// @brief Nvme Error Message structure for NVMe Cmdf
typedef union
{
    uint64_t all;                                   ///< All 64 bits
    uint32_t dw[2];                                 ///< Access to each dwords
    struct
    {
        uint32_t VALUE       :32;                   ///<BIT [31:0]  depends on error code
        uint32_t QID         :16;                   ///<BIT [47:32] Queue ID
        uint32_t FID         : 8;                   ///<BIT [55:48] Functio ID
        uint32_t ERROR_CODE  : 8;                   ///<BIT [63:56] ErrorCode
    } b;
} NvmeCmdfErrorMsg_t;
COMPILE_ASSERT(sizeof(NvmeCmdfErrorMsg_t) == (8), "The size of NvmeCmdfErrorMsg_t shall be 8");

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
Error_t HalNvme_CmdfSetOpMode(NvmeCmdfArbOpMode_t mode);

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
void HalNvme_CmdfSetIoCmdDestMode(bool enable, uint32_t addr);

//-----------------------------------------------------------------------------
/**
    @brief Set Command Format Mode

    @param[in]  mode        the command format mode
    @param[in]  dwCnt       the DW count of the original I/O command should be pushed into FW IO Command    \n
                            FIFO,This is only valid when cNvmeCmdfCmdFmtMix
    @param[in]  dwBitmap    the enable bits determines which of DW15-DW0 of the original I/O command should \n
                            be pushed,This is only valid when cNvmeCmdfCmdFmtMix

    @return     Error_t     cEcOutOfRange: input out of range.
                            cEcNoError: configure Command Format Mode is success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CmdfSetCmdFmtMode(NvmeCmdfCmdFmtMode_t mode, uint8_t dwCnt, uint16_t dwBitmap);

//-----------------------------------------------------------------------------
/**
    @brief Enable or Disable Cmdf Pause on Error. When this function enable, the command fetcher can be paused \n
           when the PCIe related data transfer error occurs during command fetching.

    @param[in]  enalbe       TURE:Enable pause on error. FALSE: Disable pause on error.

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfEnablePauseOnErr(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Resume Command Fetcher when the command fetcher is paused by error.

    @param[in]  None

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfResumeFetchCmd(void);

//-----------------------------------------------------------------------------
/**
    @brief Set CSRAM DW0/DW1 preset values from the following Cmdf registers(CMDF_WR_CMD_PRESET_DW0 CMDF_WR_CMD_PRESET_DW1 \n
           CMDF_RD_CMD_PRESET_DW0 CMDF_RD_CMD_PRESET_DW1)

    @param[in]  wrDw0           Determins the write command preset Dword 0 CMDF_WR_CMD_PRESET_DW0
    @param[in]  wrDw1           Determins the write command preset Dword 1 CMDF_WR_CMD_PRESET_DW1
    @param[in]  rdDw0           Determins the read command preset Dword 0 CMDF_RD_CMD_PRESET_DW0
    @param[in]  rdDw1           Determins the read command preset Dword 1 CMDF_RD_CMD_PRESET_DW1

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfSetPresetContentFromRegister(uint32_t wrDw0, uint32_t wrDw1, uint32_t rdDw0, uint32_t rdDw1);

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
Error_t HalNvme_CmdfGetPresetContentFromRegister(uint32_t* wrDw0, uint32_t* wrDw1, uint32_t* rdDw0, uint32_t* rdDw1);

//-----------------------------------------------------------------------------
/**
    @brief Set the maximum namespace id, If NSID is greater than this register but not FFFF_FFFFh then HW generate erro

    @param[in] maxNsId      maximum namespace id

    @return    None
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfSetMaxNsId(uint32_t maxNsId);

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
void HalNvme_CmdfSetPresetMode(NvmeCmdfPresetSrc_t lbafSrc, NvmeCmdfPresetSrc_t enhancedSrc, uint32_t nsPresetMsk);

//-----------------------------------------------------------------------------
/**
    @brief Enable Cmdf Data Unit Preset by NVMe hardward for each read and write command. \n
           By the way, the compare command is always handled by firmware.

    @param[in]  enalbe         TURE:Enable hardware preset. FALSE: Disable hardware preset.

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfEnableDuPreset(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Set Cmdf Data Unit Size for Data Manager Data Count. This statistic of Data Count are measured in the size of input.

    @param[in]  dataUnitSize   The data unit size, the value include:
                               0 : 512 Bytes
                               3 : 4 K Bytes

    @return     Error_t         Error_t     cEcOutOfRange: dataUnitSize mode out of range
                                            cEcNoError: configure Cmdf Data Unit Size is success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CmdfSetDuSize(NvmeCmdfDataUnitSize_t dataUnitSize);

//-----------------------------------------------------------------------------
/**
    @brief Enable FW to update Data Unit Table.

    @param[in]  enable   true: FW update DU table; false: CMDF update DU table

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfEnableFwUpdateDuTable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable Host Command DW12/DW13 store. Enable the corresponding bit would allow the firmware receiving DW12/DW13 \n
           of the Host Command in the Firmware IO Command FIFO.

    @param[in]  dw12         Determine DW12 of the host command in FW IO Command FIFO
    @param[in]  dw13         Determine DW13 of the host command in FW IO Command FIFO

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfEnableDwStore(bool dw12, bool dw13);

//-----------------------------------------------------------------------------
/**
    @brief enable Host Command structure checks

    @param[in]  checkEnables   the union of the value of NvmeCmdfCmdCheck_t

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfEnableCmdCheck(NvmeCmdfCmdCheckInfo_t checkInfo);

//-----------------------------------------------------------------------------
/**
    @brief Get Host Command structure check information

    @param[in]  None

    @return    Host Command structure check information
**/
//-----------------------------------------------------------------------------
NvmeCmdfCmdCheckInfo_t HalNvme_CmdfGetCmdCheckInfo(void);

//-----------------------------------------------------------------------------
/**
    @brief In Manual command fetching mode, Configure the the dedicated FID/FQID that win arbitration and \n
           the Number of host commands to Configure fetcher. Need to Configure the Arbitration Operation Mode \n
           to be Manual command fetching mode in HalNvme_CmdfSetOpMode before call this API.

    @param[in] fid         Function ID.
    @param[in] fqid        The Submission Queue ID of the specific function that win the current arbitration.
    @param[in] fetchNum    Number of host commands to fetch

    @return    Error_t     cEcOutOfRange: invalid function ID or Queue ID.
                           cEcNoError: configure success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_CmdfConfigureArb(uint32_t fid, uint32_t fqid, uint32_t fetchNum);

//-----------------------------------------------------------------------------
/**
    @brief Trigger Command Fetcher to fetch the host command when the firmware fetchs manually

    @param[in]  None

    @return     None.
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfTriggerFetchCmd(void);

//-----------------------------------------------------------------------------
/**
    @brief Check if the Command Fetcher have Done fetching the Host Command which is requested by firmware.

    @param[in]  None

    @return     bool        TRUE: Fetching complete.
                            FALSE: Fetching incomplete.
**/
//-----------------------------------------------------------------------------
bool HalNvme_CmdfIsFetchCmdDone(void);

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
void HalNvme_CmdfSetFetcherTimerThreshold(uint16_t timeOut);

//-----------------------------------------------------------------------------
/**
    @brief Check if the Command Fetcher State is idle

    @param[in]            None

    @return               TRUE: idle, FALSE: busy
**/
//-----------------------------------------------------------------------------
bool HalNvme_CmdfIsIdle(void);

//-----------------------------------------------------------------------------
/**
    @brief Abort all the AXI pending write requests in the AXI master

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_CmdfAbortAxiReq(void);

//-----------------------------------------------------------------------------
/**
    @brief Check if the Command Fetcher AXI Abort Request is Done.

    @param[in]             None

    @return                TRUE: Done ,FALSE: not Done
**/
//-----------------------------------------------------------------------------
bool HalNvme_CmdfIsAxiReqAbortDone(void);

//-----------------------------------------------------------------------------
/**
    @brief Read the Command Fetcher error FIFO counter

    @param[in]   None

    @return      uint32_t  The error FIFO count
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_CmdfGetErrorFifoCnt(void);

//-----------------------------------------------------------------------------
/**
    @brief Retrieve a 64-bit Command Fetcher error FIFO message

    @param[in]  None

    @return     NvmeCmdfErrorMsg_t  error FIFO message
**/
//-----------------------------------------------------------------------------
NvmeCmdfErrorMsg_t HalNvme_CmdfRetrieveErrorMsg(void);

//-----------------------------------------------------------------------------
/**
    @brief hw have configured fw io command format size

    @param[in]  None

    @return     uint32_t  fw io command format size
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_GetCmdFmtSize(void);

#ifdef __cplusplus
}
#endif
