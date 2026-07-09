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
*
* @file HalNvmePktM.c
*
* The NVMe PCIe Package Manager module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegNvmePktm.h"
#include "HalNvmePktm.h"
#include "RegPcie.h"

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
    @brief Enable or disable abort PKTM read/write PCIe requests.For read,Abort PKTM read from PCIe path. \n
           For write,Abort PKTM write to PCIe path

    @param[in]             TRUE:enable PKTM abort.
                           FALSE:disable PKTM abort.

    @return                None
**/
//-----------------------------------------------------------------------------
void HalNvme_PktmEnableAbortPCIeReq(bool enable)
{
    rNvmePktm.pktmAbort.b.WRITE = enable ? 1 : 0;
    rNvmePktm.pktmAbort.b.READ = enable ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Read the NVMe PCIe Package Manager error FIFO counter to get the number of error message \n
           avaiable in the PKTM's Error FIFO

    @param[in]             None

    @return                The number of the error message the in the FIFO counter
**/
//-----------------------------------------------------------------------------
uint8_t HalNvme_PktmGetErrorFifoCnt(void)
{
    return rNvmePktm.pktmErrFifoCnt.b.COUNTER;
}

//-----------------------------------------------------------------------------
/**
    @brief Retrieve a 64-bit PKTM error FIFO message

    @param[in] msg         None

    @return                NvmePktmErrorMsg_t  error FIFO message
**/
//-----------------------------------------------------------------------------
NvmePktmErrorMsg_t HalNvme_PktmRetrieveErrorMsg(void)
{
    uint32_t pktmErrFifoDw1 = rNvmePktm.pktmErrFifoDw[1];
    uint32_t pktmErrFifoDw0 = rNvmePktm.pktmErrFifoDw[0];

    return (NvmePktmErrorMsg_t)MAKE_U64(pktmErrFifoDw1, pktmErrFifoDw0);
}

//-----------------------------------------------------------------------------
/**
    @brief Configure DAB1 CR Maximum outstanding Read Request

    @param[in]  maxRdReq    DAB1 CR Maximum outstanding Read Request

    @return     Error_t  cEcOutOfRange: Input out of range.
                            cEcNoError:    Configuration success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PktmConfigureDabMaxReadReq(uint8_t maxRdReq)
{
    if (maxRdReq > 0x3F)
    {
        return cEcOutOfRange;
    }

    rNvmePktm.pcieDab1ReadCfg.b.DAB1_CR_MAXREQ = maxRdReq;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure DAB1 CR Length Read

    @param[in]  None

    @return     Error_t  cEcOutOfRange: Input out of range.
                            cEcNoError:    Configuration success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PktmConfigureDabLengthRead(void)
{
    Error_t retErrCode = cEcNoError;

    uint8_t  maxRdReqSize = rPciePfX4.pciePfX4DeviceControlDeviceStatus.b.PCIE_CAP_MAX_READ_REQ_SIZE;
    if (maxRdReqSize == 0x0)
    {
        // 128-byte
        rNvmePktm.pcieDab1ReadCfg.b.DAB1_CR_LEN = 0x3;
    }
    else if (maxRdReqSize == 0x1)
    {
        // 256-byte
        rNvmePktm.pcieDab1ReadCfg.b.DAB1_CR_LEN = 0x7;
    }
    else if (maxRdReqSize == 0x2)
    {
        // 512-byte
        rNvmePktm.pcieDab1ReadCfg.b.DAB1_CR_LEN = 0xF;
    }
    else
    {
        // MRRS > 512-byte, everything else,
        // DAB1_CR_LEN can not exceed 0xF https://essjira.marvell.com/browse/FLASHAE-4139
        // Server BIOS could set MRRS to 4096B but DAB1_CR_LEN <= 512B

        // MRRS was defined to 512B in the Vail PRD, and
        // we configured AXI port in PCIe aligned with it.
        // If NVMe generates bigger than 512B request, it will make PCIe MAC malfunction
        // (we actually could use 1024B but still should follow our product definition, 512B).
        // even though host set MRRS bigger number, NVMe should use <= 512B because
        // it is how we configured PCIe. so using bigger MRRS does not help anything
        // because PCIe will generate 512B max as NVMe requested
        //
        // else if (maxRdReqSize == 0x3)
        // {
        //     // 1024-byte
        //     rNvmePktm.pcieDab1ReadCfg.b.DAB1_CR_LEN = 0x1F;
        // }
        // else if (maxRdReqSize == 0x4)
        // {
        //     // 2048-byte
        //     rNvmePktm.pcieDab1ReadCfg.b.DAB1_CR_LEN = 0x3F;
        // }
        // else if (maxRdReqSize == 0x5)
        // {
        //     // 4096-byte
        //     rNvmePktm.pcieDab1ReadCfg.b.DAB1_CR_LEN = 0x7F;
        // }
        // else
        // {
        //     retErrCode = cEcOutOfRange;
        // }
        rNvmePktm.pcieDab1ReadCfg.b.DAB1_CR_LEN = 0xF;
    }

    return retErrCode;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the virtual start address of the Controller Memory Buffer in HOST

    @param[in]  addrHigh    First 32 bits [63:32]
    @param[in]  addrLow     Last 32 bits [31:0]

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_PktmConfigureCmbHostVfBaseAddress(uint32_t addrHigh, uint32_t addrLow)
{
    rNvmePktm.pktmVfAddr[0] = addrHigh;
    rNvmePktm.pktmVfAddr[1] = addrLow;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the physical start address of the Controller Memory Buffer in HOST

    @param[in]  addrHigh    First 32 bits [63:32]
    @param[in]  addrLow     Last 32 bits [31:0]

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_PktmConfigureCmbHostPfBaseAddress(uint32_t addrHigh, uint32_t addrLow)
{
    rNvmePktm.pktmPfAddr[0] = addrHigh;
    rNvmePktm.pktmPfAddr[1] = addrLow;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the virtual start address of the Controller Memory Buffer in CMB

    @param[in]  addrHigh    First 32 bits [63:32]
    @param[in]  addrLow     Last 32 bits [31:0]

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_PktmConfigureCmbVfBaseAddress(uint32_t addrHigh, uint32_t addrLow)
{
    rNvmePktm.pktmVfBase[0] = addrHigh;
    rNvmePktm.pktmVfBase[1] = addrLow;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the physical start address of the Controller Memory Buffer in CMB

    @param[in]  addrHigh    First 32 bits [63:32]
    @param[in]  addrLow     Last 32 bits [31:0]

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_PktmConfigureCmbPfBaseAddress(uint32_t addrHigh, uint32_t addrLow)
{
    rNvmePktm.pktmPfBase[0] = addrHigh;
    rNvmePktm.pktmPfBase[1] = addrLow;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the Controller Memory Buffer Size

    @param[in]  size      Indicates the size of the Controller Memory Buffer available for use by the host.
                          The size is in multiples of the Size Unit.
                          The total CMB memory buffer size = size * sizeUnit in bytes.
    @param[in]  sizeUnit  Indicates the granularity of the Size field

    @return     Error_t   cEcInvalidParameter : size unit is invalid
                          cEcNoError : configure success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PktmConfigureCmbBufferSize(uint32_t size, NvmeCmbSizeUnitMode_t sizeUnit)
{
    if (sizeUnit >= cCmbSizeUnitInvalid)
    {
        return cEcInvalidParameter;
    }

    rNvmePktm.pktmCmbSize.b.SZU = sizeUnit;
    rNvmePktm.pktmCmbSize.b.SZ = size;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the data types which are supported to be placed in the Controller Memory Buffer.

    @param[in]  dataTypes CMB support Data types in Controller Memory Buffer

    @return     Error_t   cEcInvalidParameter : dataTypes is invalid
                          cEcNoError : configure success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PktmConfigureCmbDataTypes(NvmeCmbSupportDataTypes_t dataTypes)
{
    PktmCmbSize_t pktmCmbSize = {0};
    if(dataTypes >= cNvmeCmbDataTypesInvalid)
    {
        return cEcInvalidParameter;
    }

    switch(dataTypes)
    {
    case cNvmeCmbSq:
    case cNvmeCmbSqMixed:
         pktmCmbSize.b.SQS = 1;
         break;

    case cNvmeCmbSqPrp:
        pktmCmbSize.b.SQS = 1;
        pktmCmbSize.b.LISTS = 1;
        break;

     case cNvmeCmbPrpRData:
         pktmCmbSize.b.LISTS = 1;
         pktmCmbSize.b.RDS = 1;
         break;

    case cNvmeCmbPrpWData:
         pktmCmbSize.b.LISTS = 1;
         pktmCmbSize.b.WDS = 1;
         break;

     case cNvmeCmbPrpRwData:
         pktmCmbSize.b.LISTS = 1;
         pktmCmbSize.b.WDS = 1;
         pktmCmbSize.b.RDS = 1;
         break;

     case cNvmeCmbSqPrpRData:
         pktmCmbSize.b.SQS = 1;
         pktmCmbSize.b.LISTS = 1;
         pktmCmbSize.b.RDS = 1;
         break;

     case cNvmeCmbSqPrpRwData:
         pktmCmbSize.b.SQS = 1;
         pktmCmbSize.b.LISTS = 1;
         pktmCmbSize.b.WDS = 1;
         pktmCmbSize.b.RDS = 1;
         break;

     case cNvmeCmbSqCqPrpRData:
         pktmCmbSize.b.SQS = 1;
         pktmCmbSize.b.CQS = 1;
         pktmCmbSize.b.LISTS = 1;
         pktmCmbSize.b.RDS = 1;
         break;

     case cNvmeCmbSqCqPrpWData:
         pktmCmbSize.b.SQS = 1;
         pktmCmbSize.b.CQS = 1;
         pktmCmbSize.b.LISTS = 1;
         pktmCmbSize.b.WDS = 1;
         break;

     case cNvmeCmbSqCqPrpRwData:
         pktmCmbSize.b.SQS = 1;
         pktmCmbSize.b.CQS = 1;
         pktmCmbSize.b.LISTS = 1;
         pktmCmbSize.b.RDS = 1;
         pktmCmbSize.b.WDS = 1;
         break;

     default:
         break;
    }

    rNvmePktm.pktmCmbSize.all |= pktmCmbSize.all;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the Controller Memory Buffer offset

    @param[in]  offset    CMB offset

    @return     Error_t   cEcOutOfRange : offset is out of range
                          cEcNoError : configure success

**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PktmConfigureCmbOffset(uint32_t offset)
{
    if(offset >= 0x100000)
    {
        return cEcOutOfRange;
    }

    rNvmePktm.cmbSize2.b.OFFSET = offset;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief enable or disable the Controller Memory Buffer Bypass

    @param[in]  enable      enable or disable CMB bypass
                            TRUE: Bypass CMB
                            FALSE: Do not bypass CMB

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_PktmEnableCmbBypass(bool enable)
{
    rNvmePktm.pktmCmbErr.b.BYPASS = enable;
}

void HalNvme_PktmConfigurePmr(uint32_t pmrBarAddr, uint64_t * pPmrInternalBufAddr, uint32_t bufSize)
{
    //config host start addr
    rNvmePktm.pktmPmrHostStartAddr[0] = pmrBarAddr;
    rNvmePktm.pktmPmrHostStartAddr[1] = 0;

    //config host end addr
    rNvmePktm.pktmPmrHostEndAddr[0] = pmrBarAddr + bufSize;
    rNvmePktm.pktmPmrHostEndAddr[1] = 0;

    //config ddr base addr
    rNvmePktm.pktmPmrBase[0] = LOW32(pPmrInternalBufAddr[0]);
    rNvmePktm.pktmPmrBase[1] = HIGH32(pPmrInternalBufAddr[0]);

    //not bypass PMR
    PktmPmrErr_t pktmPmrErr = {0};
    pktmPmrErr.b.BYPASS = 0;
    rNvmePktm.pktmPmrErr.all = pktmPmrErr.all;

    //config elasticity buffer
    PktmPmrSize_t pktmPmrSize = {0};
    pktmPmrSize.b.SZU = 0;
    pktmPmrSize.b.WBZ = 1;
    rNvmePktm.pktmPmrSize.all = pktmPmrSize.all;
}

//-----------------------------------------------------------------------------
/**
    @brief inject ecc error to pktm

    @param[in]  opType      read/write operaion
    @param[in]  errorType   sbe(single bit error)/dbe(double bit error)
    @param[in]  enable      enable or disable inject ecc error
                            TRUE: enable
                            FALSE: disable

    @return     Error_t
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PktmInjectError(PktmInjectRdWrEccError_t opType,PktmEccErrorType_t errorType,bool enable)
{
    uint32_t idx = 0;
    uint32_t value = 0;

    if((opType > cPktmInjectWriteEccError) || (errorType > cPktmEccErrorTypeDbe))
    {
        return cEcInvalidParameter;
    }

    if(enable)
    {
        //0h: No error.1h: One-bit.2h: Two-bit.3h: Reserved
        value = errorType + 1;
    }

    if(opType == cPktmInjectReadEccError)
    {
        rNvmePktm.pktmErrCtrl.b.INJECTREADPERR = value;
    }
    else
    {
        rNvmePktm.pktmErrCtrl.b.INJECTWRITEPERR = value;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief finish overkill command

    @param[in]  void

    @return     Error_t
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PktmClrWriteError(void)
{
    rNvmePktm.pktmErrCtrl.b.CLEARWRITEPERR = 1;
    return cEcNoError;
}

