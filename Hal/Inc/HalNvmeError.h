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
* @file HalNvmeError.h
*
* <HAL NVMe I/F spec and NVMe specific HW control header>
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "RegNvmeStsm.h"

/***********************************************************************************
* *                                                                                *
* Macros Definitions *                                                             *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Constant Definitions *                                                           *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Public Data Type Definitions                                                     *
* *                                                                                *
***********************************************************************************/
/// @brief Nvme Controller FIFO Error Sub Code definition
typedef enum
{
    cCregCmdfQarbQueueStatusParity       = 0x00, /// 0x00 CREG, CMDF, QARB - Queue Status Table Parity
    cCregCmdPrpTableParity               = 0x01, /// 0x01 CREG - CMD PRP Table Parity Error
    cCmdfCurPrpTableParity               = 0x02, /// 0x02 CMDF - Current PRP Table Parity Error
    cStsmNvmeRegParityError              = 0x04, /// 0x04 CREG, STSM - NVMe Config Register / MSI-X Table Parity Error
    cCregDbOnNonExistQueue               = 0x05, /// 0x05 CREG - Doorbell on non-exist Queue NVMe CSRM Parity Error
    cCregInvalidDoorbell                 = 0x06, /// 0x06 CREG - Invalid Doorbell
    cCmdfCiabmReadParity                 = 0x07, /// 0x07 CMDF - CIABM Read Parity Error
    cCmdfCiabmRmwParity                  = 0x08, /// 0x08 CMDF - CIABM Read-Modify-Write Parity Error
    cStsmDtdbmReadParityError            = 0x09, /// 0x09 STSM - NVMe DTDBM read parity error
    cStsmDtdbmReadModifyWriteParityError = 0x0A, /// 0x0A STSM - NVMe DTDBM read modify write parity error
    cStsmCcbmReadModifyWriteParityError  = 0x0B, /// 0x0B STSM - NVMe CCBM read modify write parity error
    cCmdfPcieTransferError               = 0x0C, /// 0x0C CMDF - PCIE Transfer Error
    cStsmPcieReadError                   = 0x0D, /// 0x0D STSM - PCIe Read error
    cCmdfAxiTransferError                = 0x0E, /// 0x0E CMDF - AXI Transfer Error
    cStsmCabmReadModifyWriteParityError  = 0x0F, /// 0x0F STSM - NVMe CABM read modify write parity error
    cStsmAbortedCommand                  = 0x10, /// 0x10 STSM - Aborted Command
    //cCdmfDtdbmParityError              = 0x10, /// 0x10 CMDF - DTDBM parity error
    cCmdfTimeOut                         = 0x10, /// 0x10 CMDF - Command Fetching Timeout Error
    cStsmCsrmParityError                 = 0x11, /// 0x11 STSM - NVMe Command SRAM parity error
    cStsmSeqIdNotValid                   = 0x12, /// 0x12 STSM - Sequence ID Not Valid
    cStsmInvalidQueue                    = 0x13, /// 0x13 STSM - Invalid Queue
    cStsmCqFull                          = 0x14, /// 0x14 STSM - CQ Full
    cStsmPrpNotReady                     = 0x15, /// 0x15 STSM - PRP Not Ready
    cStsmPcieWriteError                  = 0x16, /// 0x16 STSM - PCIe write error
    cCmdfTimeoutDueToNoResource          = 0x17, /// 0x17 CMDF - Command Fetching Timeout Error - Due to No Resource
    cStsmPcieWrIntrError                 = 0x17, /// 0x17 STSM - Pcie Write Interrupt Error, only available for 1333 B0
    cCmdfCirbmReadParityError            = 0x18, /// 0x18 CMDF - CIRBM Read Parity Error
    cQarbLastDbTimeTableParityError      = 0x1B, /// 0x1B QARB - Last Doorbell Time Table Parity Error, only available for 1333 B0

    cDatmCabm0ParityError                = 0x20, /// 0x20 DATM (PRP Setup Engine) - CABM0 Parity Error
    cDatmCabm1DeactParityError           = 0x21, /// 0x21 DATM (PRP Setup Engine) - CABM1 (Deactivate) Parity Error
    cDatmCabm1ActParityError             = 0x22, /// 0x22 DATM (PRP Setup Engine) - CABM1 (Activate) Parity Error
    cDatmCiabmRmwParityError             = 0x23, /// 0x23 DATM (PRP Setup Engine) - CIAMB Read-Modify-Write Parity Error
    cDatmCabm1MskRmwParityError          = 0x24, /// 0x24 DATM (PRP Setup Engine) - CABM1 MSK Read-Modify-Write Parity Error
    cDatmCabm1MskReadParityError         = 0x25, /// 0x25 DATM (PRP Setup Engine) - CABM1 MSK Read Parity Error
    cDatmDtdbmParityError                = 0x26, /// 0x26 DATM (PRP Setup Engine) - DTDBM Parity Error
    cDatmPrbmR0ParityError               = 0x27, /// 0x27 DATM (PRP Setup Engine) - PRPBM R0 Parity Error
    cDatmPrbmW0ParityError               = 0x28, /// 0x28 DATM (PRP Setup Engine) - PRPBM W0 Parity Error
    cDatmCmdSramParityError              = 0x29, /// 0x29 DATM (PRP Setup Engine) - CMD SRAM Parity Error
    cDatmLceSramParityError              = 0x2A, /// 0x2A DATM (PRP Setup Engine) - LCE SRAM Parity Error
    cDatmCabm0RcaFifoParityError         = 0x2B, /// 0x2B DATM (PRP Setup Engine) - CAMB0 RCA FIFO CMD Parity Error
    cDatmCabm1RcaFifoParityError         = 0x2C, /// 0x2C DATM (PRP Setup Engine) - CAMB1 RCA FIFO CMD Parity Error
    cDatmCabm1MskRcaFifoParityError      = 0x2D, /// 0x2D DATM (PRP Setup Engine) - CAMB1 MSK RCA FIFO CMD Parity Error

    cDatmPrpfPrbmR0ParityError           = 0x40, /// 0x40 DATM (PRP Fetcher) - PRBM R0 Parity Error
    cDatmPrpfPrbmR1ParityError           = 0x41, /// 0x41 DATM (PRP Fetcher) - PRBM R1 Parity Error
    cDatmPrpfCmdSramReadCmdParityError   = 0x42, /// 0x42 DATM (PRP Fetcher) - CMD SRAM Read Cmd Parity Error
    cDatmPrpfPrbmClrR0ParityError        = 0x45, /// 0x45 DATM (PRP Fetcher) - PRBM CLR R0 Parity Error
    cDatmPrpfPrbmW0ParityError           = 0x48, /// 0x48 DATM (PRP Fetcher) - PRBM W0 Parity Error
    cDatmPrpfPrbmW1ParityError           = 0x49, /// 0x49 DATM (PRP Fetcher) - PRBM W1 Parity Error
    cDatmPrpfCmdSramWriteCmdParityError  = 0x4A, /// 0x4A DATM (PRP Fetcher) - CMD SRAM Write Cmd Parity Error
    cDatmPrpfPacketManagerError          = 0x4B, /// 0x4B DATM (PRP Fetcher) - Packet Manager Error
    cDatmPrpfPrpEntryIllegalError        = 0x4C, /// 0x4B DATM (PRP Fetcher) - PRP entry illegal
    cDatmPrpfPrbmClrW0ParityError        = 0x4D, /// 0x4D DATM (PRP Fetcher) - PRBM CLR W0 Parity Error
    cDatmPrpfDtdbmParityError            = 0x4E, /// 0x4E DATM (PRP Fetcher) - DTDBM Parity Error
    cDatmPrpfCabm1MskWcaFifoParityError  = 0x50, /// 0x50 DATM (PRP Fetcher) - CABM1 MSK (WCA FIFO CMD Parity Error)
    cDatmPrpfCabm1WcaFifoParityError     = 0x51, /// 0x51 DATM (PRP Fetcher) - CABM1 (WCA FIFO CMD Parity Error)
    cDatmPrpfCabm0WcaFifoParityError     = 0x52, /// 0x52 DATM (PRP Fetcher) - CABM0 (WCA FIFO CMD Parity Error)

    cDatmReRdrbmMskParityError           = 0x60, /// 0x60 DATM (Read Engine) - RDRBM0, RDRBM1, RDRBM1 MSK Parity Error
    cDatmReSglPktmError                  = 0x61, /// 0x61 DATM (Read Engine) - SGL Packet manager error, only available for 1333 B0
    cDatmReCmdSramParityError            = 0x62, /// 0x62 DATM (Read Engine) - CMD SRAM Parity Error
    cDatmReSglAxiError                   = 0x63, /// 0x63 DATM (Read Engine) - SGL Axi Error, only available for 1333 B0
    cDatmReSglTblReadFormatError         = 0x64, /// 0x64 DATM (Read Engine) - SGL Table Read Format Error, only available for 1333 B0
    cDatmReAxiIfErrorFromSsdFetcher      = 0x68, /// 0x68 DATM (Read Engine) - AXI Interface Error from SSD Fetcher
    cDatmReDtdbmParityError              = 0x6A, /// 0x6A DATM (Read Engine) - DTDBM Parity Error
    cDatmReE2eDppErrors                  = 0x6C, /// 0x6C DATM (Read Engine) - End-to-end / Data Path Protection Errors
    cDatmReE2eDppAesErrors               = 0x6D, /// 0x6D DATM (Read Engine) - End-to-end / Data Path Protection Errors (AES)
    cDatmRePacketManagerIfError          = 0x6E, /// 0x6E DATM (Read Engine) - Packet Manager Interface Error
    cDatmWeCmdSramParityError            = 0x80, /// 0x80 DATM (Write Engine) - CMD SRAM Parity Error
    cDatmWeAxiErrorFromSsdFetcher        = 0x81, /// 0x81 DATM (Write Engine) - AXI Error from SSD Fetcher
    cDatmWeBadbmParityError              = 0x82, /// 0x82 DATM (Write Engine) - BADBM Parity Error
    cDatmWePacketManagerIfError          = 0x83, /// 0x83 DATM (Write Engine) - Packet Manager Interface Error
    cDatmWeE2eDppAesErrors               = 0x85, /// 0x85 DATM (Write Engine) - End-to-end / Data Path Protection Errors including AES
    cDatmWeAxiErrorFromUmc               = 0x87, /// 0x87 DATM (Write Engine) - AXI Error from UMC
    cDatmWeDataFifoParityError           = 0x88, /// 0x88 DATM (Write Engine) - Data FIFO Parity Error
    cDatmWePrpfPrpOffsetError            = 0x8C, /// 0x4B DATM (Write Engine) - PRP offset

    cPktmReadReqTableParityError         = 0xA0, /// 0xA0 PKTM - Read Request Table Parity Error
    cPktmPcieError                       = 0xA1, /// 0xA1 PKTM - PCIe Error
    cPktmPcieWriteError                  = 0xA2, /// 0xA2 PKTM - PCIe Write Error

    cHwllActiveReqTableParityError       = 0xC1, /// 0xC1 HWLL - Active Request Table Parity Error
    cHwllWtdHeadTailTableParityError     = 0xC2, /// 0xC2 HWLL - Head Tail Table Parity Error (write transfer done phase)
    cHwllWtdLinkArrayParityError         = 0xC3, /// 0xC3 HWLL - Link Array Parity Error (write transfer done phase)
    cHwllRdrbmParityError                = 0xC4, /// 0xC4 HWLL - RDRBM Parity Error
    cHwllLkHeadTailTableParityError      = 0xC5, /// 0xC5 HWLL - Head Tail Table Parity Error (link kill operation)
    cHwllLkLinkArrayParityError          = 0xC6, /// 0xC6 HWLL - Link Array parity error (link kill operation)
    cHwllHrHeadTailTableParityError      = 0xC7, /// 0xC7 HWLL - Head Tail Table Parity Error (host request phase)
    cHwllHrLinkArrayParityError          = 0xC8, /// 0xC8 HWLL - Link Array Parity Error (host request phase)
    cHwllRtdHeadTailTableParityError     = 0xC9, /// 0xC9 HWLL - Head Tail Parity Error (read transfer done phase)
    cHwllRtdLinkArrayParityError         = 0xCA, /// 0xCA HWLL - Link Array Parity Error (read transfer done phase)
    cHwllLinkArrayEntryNotValid          = 0xCB, /// 0xCB HWLL - Link Array Entry Not Valid
    cHwllAhbAccessparityError            = 0xCC, /// 0xCC HWLL - AHB Access Parity Error
    cHwllFatalError                      = 0xCD, /// 0xCD HWLL - Fatal Error

    cPcieVdmIbPayldMismatchError         = 0x00,  /// 0x00 PCIe VDM - HW Payload Mismatch Error, only available for 1333 B0.
    cPcieVdmIbPayldAxiError              = 0x01,  /// 0x01 PCIe VDM - HW Payload AXI Error, only available for 1333 B0.
    cPcieVdmIbMsgSomToPendingError       = 0x07,  /// 0x07 PCIe VDM - HW Message Som to pending Error, only available for 1333 B0.
    cPcieVdmIbNonMsgReceivedError        = 0x08,  /// 0x08 PCIe VDM - HW Non message received Error, only available for 1333 B0.
    cPcieVdmIbUnexpectedPacketInError    = 0x0A,  /// 0x0A PCIe VDM - Unexpected Middle or End of Packet, only available for 1333 B0.
    cPcieVdmIbNewMsgBreakInError         = 0x0C,  /// 0x0C PCIe VDM - Interleaving message-BreakIn Error, only available for 1333 B0.
    cPcieVdmIbPktSeqMismatchError        = 0x0D,  /// 0x0D PCIe VDM - Interleaving message-Sequency Mismatch Error, only available for 1333 B0.
} NvmeControllerError_t;

#ifdef __cplusplus
}
#endif
