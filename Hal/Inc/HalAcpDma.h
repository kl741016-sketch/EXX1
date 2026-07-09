// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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

/*******************************************************************************
*
* @file HalAcpDma.h
*
* <ACP DMA API and Data Struct Declaration>
*
*******************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

/*******************************************************************************
*                                                                              *
* Dependencies                                                                 *
*                                                                              *
*******************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"

/*******************************************************************************
* *                                                                            *
* Constant Definitions *                                                       *
* *                                                                            *
*******************************************************************************/

/*******************************************************************************
* *                                                                            *
* Macros Definitions *                                                         *
* *                                                                            *
*******************************************************************************/
#define INVAILD_ACPDMA_ADDR                          (0xFFFFFFFF)

/*******************************************************************************
* *                                                                            *
* Data type definitions: typedef, struct or class *                            *
* *                                                                            *
*******************************************************************************/
/// @brief ACP DMAC data transfer path Function Encodings
typedef enum AcpDmacDataPath_t
{
    cAcpDmaAcpToTcm       = 0x2,      ///< R8 ACP to M7 TCM
    cAcpDmaTcmToAcp,                  ///< M7 TCM to R8 ACP
    cAcpDmaAcpToNvm,                  ///< R8 ACP to NVME registers
    cAcpDmaNvmToAcp,                  ///< NVME register to R8 ACP
    cAcpDmaTcmToNvm       = 0x8,      ///< M7 TCM to NVME registers
    cAcpDmaNvmToTcm,                  ///< NVME registers to M7 TCM
    cAcpDmaAcpToMem       = 0x10,     ///< R8 ACP to Local Memory
    cAcpDmaMemToAcp,                  ///< Local Memory to R8 ACP
    cAcpDmaTcmToMem,                  ///< M7 TCM to Local Memory
    cAcpDmaMemToTcm,                  ///< Local Memory to M7 TCM
    cAcpDmaNvmToMem,                  ///< NVME registers to Local Memory
    cAcpDmaMemToNvm,                  ///< Local Memory to NVME registers
    cNumOfPaths                       ///< the number of fuction encodings
}AcpDmacDataPath_t;

/// @brief ACP DMA index
typedef enum
{
    cAcpDmaId0       = 0,    ///< The first ACP DMA
    cAcpDmaId1
} AcpDmaId_t;

/// @brief R8 Cluster ACP port definition
typedef enum
{
    cR8Cluster0Acp   = 0x0,        ///< R8 Cluster0 ACP port
    cR8Cluster1Acp                 ///< R8 Cluster1 ACP port
} AcpDmaR8AcpPort_t;

/// @brief ACP DMA command definition
typedef struct
{
    uint32_t srcAddr;       ///< source address(must be multiple of 4)
    uint32_t destAddr;      ///< destination address(must be multiple of 4)
    uint16_t size;          ///< number of 32-bit words to transfer
    AcpDmaR8AcpPort_t acp;  ///< specified a R8 ACP port to be accessed
    AcpDmacDataPath_t path; ///< Transmission direction
} AcpDmaCommand_t;

/*******************************************************************************
* *                                                                            *
* Exported variable reference *                                                *
* *                                                                            *
*******************************************************************************/

/*******************************************************************************
* *                                                                            *
* Exported function reference *                                                *
* *                                                                            *
*******************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Starts perform a ACP DMA operation between R8 ACP and M7 TCM.
           Note: ensure inputed source/destination address within specified space, and all inputed address is R8 address

    @param[in]  dmaId         specified a ACP DMA to execute a DMA operation
    @param[in]  cmd           ACP DMA command's information needs to be configured by the application layer

    @return     Error_t       cEcNoError: configure success
                              cEcInvalidParameter: inputed addresses are unaligned with 4 bytes or inputed path not right
**/
//-----------------------------------------------------------------------------
Error_t HalAcpDma_StartTransAcpAndTcm(AcpDmaId_t dmaId, AcpDmaCommand_t const* cmd);

//-----------------------------------------------------------------------------
/**
    @brief Starts perform a ACP DMA operation between R8 ACP and NVME registers.
           Note: ensure inputed source/destination address within specified space, and all inputed address is R8 address

    @param[in]  dmaId         specified a ACP DMA to execute a DMA operation
    @param[in]  cmd           ACP DMA command's information needs to be configured by the application layer

    @return     Error_t       cEcNoError: configure success
                              cEcInvalidParameter: inputed addresses are unaligned with 4 bytes or inputed path not right
**/
//-----------------------------------------------------------------------------
Error_t HalAcpDma_StartTransAcpAndNvme(AcpDmaId_t dmaId, AcpDmaCommand_t const* cmd);

//-----------------------------------------------------------------------------
/**
    @brief Starts perform a ACP DMA operation between M7 TCM and NVME registers.
           Note: ensure inputed source/destination address within specified space, and all inputed address is R8 address

    @param[in]  dmaId         specified a ACP DMA to execute a DMA operation
    @param[in]  cmd           ACP DMA command's information needs to be configured by the application layer

    @return     Error_t       cEcNoError: configure success
                              cEcInvalidParameter: inputed addresses are unaligned with 4 bytes or inputed path not right
**/
//-----------------------------------------------------------------------------
Error_t HalAcpDma_StartTransTcmAndNvme(AcpDmaId_t dmaId, AcpDmaCommand_t const* cmd);

//-----------------------------------------------------------------------------
/**
    @brief Starts perform a ACP DMA operation between R8 ACP and ACP DMA local memory.
           Note: ensure inputed source/destination address within specified space, and all inputed address is R8 address

    @param[in]  dmaId         specified a ACP DMA to execute a DMA operation
    @param[in]  cmd           ACP DMA command's information needs to be configured by the application layer

    @return     Error_t       cEcNoError: configure success
                              cEcInvalidParameter: inputed addresses are unaligned with 4 bytes or inputed path not right
**/
//-----------------------------------------------------------------------------
Error_t HalAcpDma_StartTransAcpAndMem(AcpDmaId_t dmaId, AcpDmaCommand_t const* cmd);

//-----------------------------------------------------------------------------
/**
    @brief Starts perform a ACP DMA operation between M7 TCM and ACP DMA local memory.
           Note: ensure inputed source/destination address within specified space, and all inputed address is R8 address

    @param[in]  dmaId         specified a ACP DMA to execute a DMA operation
    @param[in]  cmd           ACP DMA command's information needs to be configured by the application layer

    @return     Error_t       cEcNoError: configure success
                              cEcInvalidParameter: inputed addresses are unaligned with 4 bytes or inputed path not right
**/
//-----------------------------------------------------------------------------
Error_t HalAcpDma_StartTransTcmAndMem(AcpDmaId_t dmaId, AcpDmaCommand_t const* cmd);

//-----------------------------------------------------------------------------
/**
    @brief Starts perform a ACP DMA operation between NVME registers and ACP DMA local memory.
           Note: ensure inputed source/destination address within specified space, and all inputed address is R8 address

    @param[in]  dmaId         specified a ACP DMA to execute a DMA operation
    @param[in]  cmd           ACP DMA command's information needs to be configured by the application layer

    @return     Error_t       cEcNoError: configure success
                              cEcInvalidParameter: inputed addresses are unaligned with 4 bytes or inputed path not right
**/
//-----------------------------------------------------------------------------
Error_t HalAcpDma_StartTransNvmAndMem(AcpDmaId_t dmaId, AcpDmaCommand_t const* cmd);

//-----------------------------------------------------------------------------
/**
    @brief Determine whether ACP DMA is currently in idle state.

    @param[in]  dmaId     specified a ACP DMA to execute a DMA operation

    @return     bool      TRUE: specified ACP DMA in idle state
                          FALSE: specified ACP DMA in busying state
**/
//-----------------------------------------------------------------------------
bool HalAcpDma_IsAcpDmaIdle(AcpDmaId_t dmaId);

//-----------------------------------------------------------------------------
/**
    @brief Get ACP DMA status.

    @param[in]  dmaId       specified a ACP DMA to execute a DMA operation

    @return     Error_t     cEcNoError: preceding DMA operation executed success
                            cEcInProgress: preceding DMA operation is in-progress
                            cEcError:  preceding DMA operation executed fail
**/
//-----------------------------------------------------------------------------
Error_t HalAcpDma_GetStatus(AcpDmaId_t dmaId);

//-----------------------------------------------------------------------------
/**
    @brief Get local memory physical address.

    @param[in]  dmaId       specified a ACP DMA to execute a DMA operation
    @param[in]  offset      the offset of local memory, the value rang is 0~127

    @return     uint32_t    the physical address of specified ACP DMA
                            INVAILD_ACPDMA_ADDR: inputed offset is out of range
**/
//-----------------------------------------------------------------------------
uint32_t HalAcpDma_GetLocalMemAddr(AcpDmaId_t dmaId, uint8_t offset);

//-----------------------------------------------------------------------------
/**
    @brief Get address of the last write to local memory.

    @param[in]  dmaId      specified a ACP DMA to execute a DMA operation

    @return     uint8_t    return the last write address, which is offset(0~127)
**/
//-----------------------------------------------------------------------------
uint8_t HalAcpDma_GetLastWriteAddr(AcpDmaId_t dmaId);

//-----------------------------------------------------------------------------
/**
    @brief Get size of the last write to local memory.

    @param[in]  dmaId      specified a ACP DMA to execute a DMA operation

    @return     uint8_t    return the last write size, the unit is byte
**/
//-----------------------------------------------------------------------------
uint8_t HalAcpDma_GetLastWriteSize(AcpDmaId_t dmaId);

#ifdef __cplusplus
}
#endif
