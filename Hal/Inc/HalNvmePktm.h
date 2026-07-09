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
* @file HalNvmePktm.h
*
* Pure HAL API definition for PktMngr(NVMe PCIe Package Manager).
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
#include "RegNvmeControllerStandard.h"
#include "NvmeSramData.h"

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

/// @brief Nvme Error Message structure for NVMe PktMngr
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
} NvmePktmErrorMsg_t;
COMPILE_ASSERT(sizeof(NvmePktmErrorMsg_t) == (8), "The size of NvmePktmErrorMsg_t shall be 8");

//  CMB support Data types in Controller Memory Buffer
typedef enum
{
    cNvmeCmbSq               = 0,      ///< CMB Submission Queue Support
    cNvmeCmbSqMixed          = 1,      ///< CMB Submission Queue Mixed Memory Support
    cNvmeCmbSqPrp            = 2,      ///< CMB Submission Queue Support and CMB PRP Support
    cNvmeCmbPrpRData         = 3,      ///< CMB PRP Support and CMB read data support
    cNvmeCmbPrpWData         = 4,      ///< CMB PRP Support and CMB write data support
    cNvmeCmbPrpRwData        = 5,      ///< CMB PRP Support and CMB read&write data support
    cNvmeCmbSqPrpRData       = 6,      ///< CMB Submission Queue Support,CMB PRP Support and CMB read data support
    cNvmeCmbSqPrpWData       = 7,      ///< CMB Submission Queue Support,CMB PRP Support and CMB write data support
    cNvmeCmbSqPrpRwData      = 8,      ///< CMB Submission Queue Support,CMB PRP Support and CMB read&write data support
    cNvmeCmbSqCqPrpRData     = 9,      ///< CMB Submission Queue Support,CMB Completion Queue Support,CMB PRP Support and CMB read data support
    cNvmeCmbSqCqPrpWData     =10,      ///< CMB Submission Queue Support,CMB Completion Queue Support,CMB PRP Support and CMB write data support
    cNvmeCmbSqCqPrpRwData    =11,      ///< CMB Submission Queue Support,CMB Completion Queue Support,CMB PRP Support and CMB read&write data support
    cNvmeCmbSqCqPrp          =12,      ///  SRS 0.1.1 Support SQS,CQS,LISTS

    cNvmeCmbDataTypesInvalid =13
}NvmeCmbSupportDataTypes_t;

///@brief PKTM ecc error type,only used for B0.
typedef enum
{
    cPktmEccErrorTypeSbe               = (0x00),        ///< ecc single bit error.
    cPktmEccErrorTypeDbe,                               ///< ecc double bit error.
}PktmEccErrorType_t;

///@brief ECC type for operation,only used for B0.
typedef enum
{
    cPktmInjectReadEccError                 = (0x00),              ///< inject read ecc error to PKTM SRAM related to WE
    cPktmInjectWriteEccError,                                      ///< inject write ecc error to PKTM SRAM related to RE
}PktmInjectRdWrEccError_t;

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Enable or disable abort PKTM read/write PCIe requests.For read,Abort PKTM read from PCIe path.
           For write,Abort PKTM write to PCIe path

    @param[in]             TRUE:enable PKTM abort.
                           FALSE:disable PKTM abort.

    @return                None
**/
//-----------------------------------------------------------------------------
void HalNvme_PktmEnableAbortPCIeReq(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Read the NVMe PCIe Package Manager error FIFO counter to get the number of error message
           avaiable in the PKTM's Error FIFO

    @param[in]             None

    @return                The number of the error message the in the FIFO counter
**/
//-----------------------------------------------------------------------------
uint8_t HalNvme_PktmGetErrorFifoCnt(void);

//-----------------------------------------------------------------------------
/**
    @brief Retrieve a 64-bit PKTM error FIFO message

    @param[in] msg         None

    @return                NvmePktmErrorMsg_t  error FIFO message
**/
//-----------------------------------------------------------------------------
NvmePktmErrorMsg_t HalNvme_PktmRetrieveErrorMsg(void);

//-----------------------------------------------------------------------------
/**
    @brief Configure DAB1 CR Maximum outstanding Read Request

    @param[in]  maxRdReq    DAB1 CR Maximum outstanding Read Request

    @return     Error_t  cEcOutOfRange: Input out of range.
                            cEcNoError:    Configuration success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PktmConfigureDabMaxReadReq(uint8_t maxRdReq);

//-----------------------------------------------------------------------------
/**
    @brief Configure DAB1 CR Length Read

    @param[in]             None

    @return     Error_t  cEcOutOfRange: Input out of range.
                            cEcNoError:    Configuration success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PktmConfigureDabLengthRead(void);

//-----------------------------------------------------------------------------
/**
    @brief Configure the virtual start address of the Controller Memory Buffer in HOST

    @param[in]  addrHigh    First 32 bits [63:32]
    @param[in]  addrLow     Last 32 bits [31:0]

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_PktmConfigureCmbHostVfBaseAddress(uint32_t addrHigh, uint32_t addrLow);

//-----------------------------------------------------------------------------
/**
    @brief Configure the physical start address of the Controller Memory Buffer in HOST

    @param[in]  addrHigh    First 32 bits [63:32]
    @param[in]  addrLow     Last 32 bits [31:0]

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_PktmConfigureCmbHostPfBaseAddress(uint32_t addrHigh, uint32_t addrLow);

//-----------------------------------------------------------------------------
/**
    @brief Configure the virtual start address of the Controller Memory Buffer in CMB

    @param[in]  addrHigh    First 32 bits [63:32]
    @param[in]  addrLow     Last 32 bits [31:0]

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_PktmConfigureCmbVfBaseAddress(uint32_t addrHigh, uint32_t addrLow);

//-----------------------------------------------------------------------------
/**
    @brief Configure the physical start address of the Controller Memory Buffer in CMB

    @param[in]  addrHigh    First 32 bits [63:32]
    @param[in]  addrLow     Last 32 bits [31:0]

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_PktmConfigureCmbPfBaseAddress(uint32_t addrHigh, uint32_t addrLow);

//-----------------------------------------------------------------------------
/**
    @brief Configure the Controller Memory Buffer Size

    @param[in]  size      Indicates the size of the Controller Memory Buffer available for use by the host.
                          The size is in multiples of the Size Unit
    @param[in]  sizeUnit  Indicates the granularity of the Size field

    @return     Error_t   cEcInvalidParameter : size unit is invalid
                          cEcNoError : configure success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PktmConfigureCmbBufferSize(uint32_t size, NvmeCmbSizeUnitMode_t sizeUnit);

//-----------------------------------------------------------------------------
/**
    @brief Configure the data types which are supported to be placed in the Controller Memory Buffer.

    @param[in]  dataTypes CMB support Data types in Controller Memory Buffers

    @return     Error_t   cEcInvalidParameter : dataTypes is invalid
                          cEcNoError : configure success
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PktmConfigureCmbDataTypes(uint32_t dataTypes);

//-----------------------------------------------------------------------------
/**
    @brief Configure the Controller Memory Buffer offset

    @param[in]  offset    CMB offset

    @return     Error_t   cEcOutOfRange : offset is out of range
                          cEcNoError : configure success

**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PktmConfigureCmbOffset(uint32_t offset);

//-----------------------------------------------------------------------------
/**
    @brief enable or disable the Controller Memory Buffer Bypass

    @param[in]  enable      enable or disable CMB bypass
                            TRUE: Bypass CMB
                            FALSE: Do not bypass CMB

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_PktmEnableCmbBypass(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief config pmr registers in PKTM module

    @param[in]  uint32_t PmrBarAddr
    @param[in]  uint64_t * pPmrInternalBufAddr
    @param[in]  uint32_t bufSize

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_PktmConfigurePmr(uint32_t pmrBarAddr, uint64_t * pPmrInternalBufAddr, uint32_t bufSize);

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
Error_t HalNvme_PktmInjectError(PktmInjectRdWrEccError_t opType,PktmEccErrorType_t errorType,bool enable);

//-----------------------------------------------------------------------------
/**
    @brief finish overkill command

    @param[in]  void

    @return     Error_t
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_PktmClrWriteError(void);

#ifdef __cplusplus
}
#endif

