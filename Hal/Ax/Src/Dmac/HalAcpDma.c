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
/***********************************************************************************
*
* @file HalAcpDma.c
*
* The ACP DMA module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalAcpDma.h"
#include "HalCpu.h"
#include "RegMcAux.h"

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
static volatile McAux_t* GetAcpDmaRegister(void);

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

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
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
Error_t  HalAcpDma_StartTransAcpAndTcm(AcpDmaId_t dmaId, AcpDmaCommand_t const* cmd)
{
    if (!TEST_ALIGNED(cmd->srcAddr, 4) || !TEST_ALIGNED(cmd->destAddr, 4))
    {
        return cEcInvalidParameter;
    }

    if ((cmd->path != cAcpDmaTcmToAcp) && (cmd->path != cAcpDmaAcpToTcm))
    {
        return cEcInvalidParameter;
    }

    volatile McAux_t* pAcpDma;

    pAcpDma = GetAcpDmaRegister();

    if (dmaId == cAcpDmaId0)
    {
        pAcpDma->acpdma0AcpAddrAcpAddr = (cmd->path == cAcpDmaAcpToTcm ? cmd->srcAddr : cmd->destAddr);
        pAcpDma->acpdma0TcmAddrTcmAddr = (cmd->path == cAcpDmaAcpToTcm ? cmd->destAddr : cmd->srcAddr);
        pAcpDma->acpdma0CmdCtrl0.b.REQ_FUNC = cmd->path;   ///< set up translate path
        pAcpDma->acpdma0XfrCnt.b.XFR_CNT = cmd->size;
        pAcpDma->acpdma0CmdCtrl0.b.ACP_SEL = cmd->acp;     ///< select R8 ACP port
        pAcpDma->acpdma0CmdCtrl0.b.REQ = 1;
    }
    else
    {
        pAcpDma->acpdma1AcpAddrAcpAddr = (cmd->path == cAcpDmaAcpToTcm ? cmd->srcAddr : cmd->destAddr);
        pAcpDma->acpdma1TcmAddrTcmAddr = (cmd->path == cAcpDmaAcpToTcm ? cmd->destAddr : cmd->srcAddr);
        pAcpDma->acpdma1CmdCtrl0.b.REQ_FUNC = cmd->path;   ///< set up translate path
        pAcpDma->acpdma1XfrCnt.b.XFR_CNT = cmd->size;
        pAcpDma->acpdma1CmdCtrl0.b.ACP_SEL = cmd->acp;
        pAcpDma->acpdma1CmdCtrl0.b.REQ = 1;
    }

    return cEcNoError;
}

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
Error_t HalAcpDma_StartTransAcpAndNvme(AcpDmaId_t dmaId, AcpDmaCommand_t const* cmd)
{
    if (!TEST_ALIGNED(cmd->srcAddr, 4) || !TEST_ALIGNED(cmd->destAddr, 4))
    {
        return cEcInvalidParameter;
    }

    if ((cmd->path != cAcpDmaNvmToAcp) && (cmd->path != cAcpDmaAcpToNvm))
    {
        return cEcInvalidParameter;
    }

    volatile McAux_t* pAcpDma;

    pAcpDma = GetAcpDmaRegister();

    if (dmaId == cAcpDmaId0)
    {
        pAcpDma->acpdma0AcpAddrAcpAddr = (cmd->path == cAcpDmaAcpToNvm ? cmd->srcAddr : cmd->destAddr);
        pAcpDma->acpdma0NvmAddrNvmAddr = (cmd->path == cAcpDmaAcpToNvm ? cmd->destAddr : cmd->srcAddr);
        pAcpDma->acpdma0CmdCtrl0.b.REQ_FUNC = cmd->path;   ///< set up translate path
        pAcpDma->acpdma0XfrCnt.b.XFR_CNT = cmd->size;
        pAcpDma->acpdma0CmdCtrl0.b.ACP_SEL = cmd->acp;     ///< select R8 ACP port
        pAcpDma->acpdma0CmdCtrl0.b.REQ = 1;
    }
    else
    {
        pAcpDma->acpdma1AcpAddrAcpAddr = (cmd->path == cAcpDmaAcpToNvm ? cmd->srcAddr : cmd->destAddr);
        pAcpDma->acpdma1NvmAddrNvmAddr = (cmd->path == cAcpDmaAcpToNvm ? cmd->destAddr : cmd->srcAddr);
        pAcpDma->acpdma1CmdCtrl0.b.REQ_FUNC = cmd->path;   ///< set up translate path
        pAcpDma->acpdma1XfrCnt.b.XFR_CNT = cmd->size;
        pAcpDma->acpdma1CmdCtrl0.b.ACP_SEL = cmd->acp;
        pAcpDma->acpdma1CmdCtrl0.b.REQ = 1;
    }

    return cEcNoError;
}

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
Error_t HalAcpDma_StartTransTcmAndNvme(AcpDmaId_t dmaId, AcpDmaCommand_t const* cmd)
{
    if (!TEST_ALIGNED(cmd->srcAddr, 4) || !TEST_ALIGNED(cmd->destAddr, 4))
    {
        return cEcInvalidParameter;
    }

    if ((cmd->path != cAcpDmaNvmToTcm) && (cmd->path != cAcpDmaTcmToNvm))
    {
        return cEcInvalidParameter;
    }

    volatile McAux_t* pAcpDma;

    pAcpDma = GetAcpDmaRegister();

    if (dmaId == cAcpDmaId0)
    {
        pAcpDma->acpdma0TcmAddrTcmAddr = (cmd->path == cAcpDmaTcmToNvm ? cmd->srcAddr : cmd->destAddr);
        pAcpDma->acpdma0NvmAddrNvmAddr = (cmd->path == cAcpDmaTcmToNvm ? cmd->destAddr : cmd->srcAddr);
        pAcpDma->acpdma0CmdCtrl0.b.REQ_FUNC = cmd->path;   ///< set up translate path
        pAcpDma->acpdma0XfrCnt.b.XFR_CNT = cmd->size;
        pAcpDma->acpdma0CmdCtrl0.b.ACP_SEL = cmd->acp;     ///< select R8 ACP port
        pAcpDma->acpdma0CmdCtrl0.b.REQ = 1;
    }
    else
    {
        pAcpDma->acpdma1TcmAddrTcmAddr = (cmd->path == cAcpDmaTcmToNvm ? cmd->srcAddr : cmd->destAddr);
        pAcpDma->acpdma1NvmAddrNvmAddr = (cmd->path == cAcpDmaTcmToNvm ? cmd->destAddr : cmd->srcAddr);
        pAcpDma->acpdma1CmdCtrl0.b.REQ_FUNC = cmd->path;   ///< set up translate path
        pAcpDma->acpdma1XfrCnt.b.XFR_CNT = cmd->size;
        pAcpDma->acpdma1CmdCtrl0.b.ACP_SEL = cmd->acp;
        pAcpDma->acpdma1CmdCtrl0.b.REQ = 1;
    }

    return cEcNoError;
}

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
Error_t HalAcpDma_StartTransAcpAndMem(AcpDmaId_t dmaId, AcpDmaCommand_t const* cmd)
{
    if (!TEST_ALIGNED(cmd->srcAddr, 4) || !TEST_ALIGNED(cmd->destAddr, 4))
    {
        return cEcInvalidParameter;
    }

    if ((cmd->path != cAcpDmaAcpToMem) && (cmd->path != cAcpDmaMemToAcp))
    {
        return cEcInvalidParameter;
    }

    volatile McAux_t* pAcpDma;

    pAcpDma = GetAcpDmaRegister();

    if (dmaId == cAcpDmaId0)
    {
        if (cmd->path == cAcpDmaMemToAcp)
        {
            pAcpDma->acpdma0MemCntr.b.MEM_CNTR = cmd->size;
            pAcpDma->acpdma0MemRaddr.b.MEM_RADDR = cmd->srcAddr;
        }
        else
        {
            pAcpDma->acpdma0MemWaddr.b.MEM_WADDR = cmd->destAddr;
        }

        pAcpDma->acpdma0AcpAddrAcpAddr = (cmd->path == cAcpDmaAcpToMem ? cmd->srcAddr : cmd->destAddr);
        pAcpDma->acpdma0CmdCtrl0.b.REQ_FUNC = cmd->path;   ///< set up translate path
        pAcpDma->acpdma0XfrCnt.b.XFR_CNT = cmd->size;
        pAcpDma->acpdma0CmdCtrl0.b.ACP_SEL = cmd->acp;     ///< select R8 ACP port
        pAcpDma->acpdma0CmdCtrl0.b.REQ = 1;
    }
    else
    {
        if (cmd->path == cAcpDmaMemToAcp)
        {
            pAcpDma->acpdma1MemCntr.b.MEM_CNTR = cmd->size;
            pAcpDma->acpdma1MemRaddr.b.MEM_RADDR = cmd->srcAddr;
        }
        else
        {
            pAcpDma->acpdma1MemWaddr.b.MEM_WADDR = cmd->destAddr;
        }

        pAcpDma->acpdma1AcpAddrAcpAddr = (cmd->path == cAcpDmaAcpToMem ? cmd->srcAddr : cmd->destAddr);
        pAcpDma->acpdma1CmdCtrl0.b.REQ_FUNC = cmd->path;   ///< set up translate path
        pAcpDma->acpdma1XfrCnt.b.XFR_CNT = cmd->size;
        pAcpDma->acpdma1CmdCtrl0.b.ACP_SEL = cmd->acp;
        pAcpDma->acpdma1CmdCtrl0.b.REQ = 1;
    }

    return cEcNoError;
}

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
Error_t HalAcpDma_StartTransTcmAndMem(AcpDmaId_t dmaId, AcpDmaCommand_t const* cmd)
{
    if (!TEST_ALIGNED(cmd->srcAddr, 4) || !TEST_ALIGNED(cmd->destAddr, 4))
    {
        return cEcInvalidParameter;
    }

    if ((cmd->path != cAcpDmaTcmToMem) && (cmd->path != cAcpDmaMemToTcm))
    {
        return cEcInvalidParameter;
    }

    volatile McAux_t* pAcpDma;

    pAcpDma = GetAcpDmaRegister();

    if (dmaId == cAcpDmaId0)
    {
        if (cmd->path == cAcpDmaMemToTcm)
        {
            pAcpDma->acpdma0MemCntr.b.MEM_CNTR = cmd->size;
            pAcpDma->acpdma0MemRaddr.b.MEM_RADDR = cmd->srcAddr;
        }
        else
        {
            pAcpDma->acpdma0MemWaddr.b.MEM_WADDR = cmd->destAddr;
        }

        pAcpDma->acpdma0TcmAddrTcmAddr = (cmd->path == cAcpDmaTcmToMem ? cmd->srcAddr : cmd->destAddr);
        pAcpDma->acpdma0CmdCtrl0.b.REQ_FUNC = cmd->path;   ///< set up translate path
        pAcpDma->acpdma0XfrCnt.b.XFR_CNT = cmd->size;
        pAcpDma->acpdma0CmdCtrl0.b.ACP_SEL = cmd->acp;     ///< select R8 ACP port
        pAcpDma->acpdma0CmdCtrl0.b.REQ = 1;
    }
    else
    {
        if (cmd->path == cAcpDmaMemToTcm)
        {
            pAcpDma->acpdma1MemCntr.b.MEM_CNTR = cmd->size;
            pAcpDma->acpdma1MemRaddr.b.MEM_RADDR = cmd->srcAddr;
        }
        else
        {
            pAcpDma->acpdma1MemWaddr.b.MEM_WADDR = cmd->destAddr;
        }

        pAcpDma->acpdma1TcmAddrTcmAddr = (cmd->path == cAcpDmaTcmToMem ? cmd->srcAddr : cmd->destAddr);
        pAcpDma->acpdma1CmdCtrl0.b.REQ_FUNC = cmd->path;   ///< set up translate path
        pAcpDma->acpdma1XfrCnt.b.XFR_CNT = cmd->size;
        pAcpDma->acpdma1CmdCtrl0.b.ACP_SEL = cmd->acp;
        pAcpDma->acpdma1CmdCtrl0.b.REQ = 1;
    }

    return cEcNoError;
}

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
Error_t HalAcpDma_StartTransNvmAndMem(AcpDmaId_t dmaId, AcpDmaCommand_t const* cmd)
{
    if (!TEST_ALIGNED(cmd->srcAddr, 4) || !TEST_ALIGNED(cmd->destAddr, 4))
    {
        return cEcInvalidParameter;
    }

    if ((cmd->path != cAcpDmaNvmToMem) && (cmd->path != cAcpDmaMemToNvm))
    {
        return cEcInvalidParameter;
    }

    volatile McAux_t* pAcpDma;

    pAcpDma = GetAcpDmaRegister();

    if (dmaId == cAcpDmaId0)
    {
        if (cmd->path == cAcpDmaMemToNvm)
        {
            pAcpDma->acpdma0MemCntr.b.MEM_CNTR = cmd->size;
            pAcpDma->acpdma0MemRaddr.b.MEM_RADDR = cmd->srcAddr;
        }
        else
        {
            pAcpDma->acpdma0MemWaddr.b.MEM_WADDR = cmd->destAddr;
        }

        pAcpDma->acpdma0NvmAddrNvmAddr = (cmd->path == cAcpDmaNvmToMem ? cmd->srcAddr : cmd->destAddr);
        pAcpDma->acpdma0CmdCtrl0.b.REQ_FUNC = cmd->path;   ///< set up translate path
        pAcpDma->acpdma0XfrCnt.b.XFR_CNT = cmd->size;
        pAcpDma->acpdma0CmdCtrl0.b.ACP_SEL = cmd->acp;     ///< select R8 ACP port
        pAcpDma->acpdma0CmdCtrl0.b.REQ = 1;
    }
    else
    {
        if (cmd->path == cAcpDmaMemToNvm)
        {
            pAcpDma->acpdma1MemCntr.b.MEM_CNTR = cmd->size;
            pAcpDma->acpdma1MemRaddr.b.MEM_RADDR = cmd->srcAddr;
        }
        else
        {
            pAcpDma->acpdma1MemWaddr.b.MEM_WADDR = cmd->destAddr;
        }

        pAcpDma->acpdma1NvmAddrNvmAddr = (cmd->path == cAcpDmaNvmToMem ? cmd->srcAddr : cmd->destAddr);
        pAcpDma->acpdma1CmdCtrl0.b.REQ_FUNC = cmd->path;   ///< set up translate path
        pAcpDma->acpdma1XfrCnt.b.XFR_CNT = cmd->size;
        pAcpDma->acpdma1CmdCtrl0.b.ACP_SEL = cmd->acp;
        pAcpDma->acpdma1CmdCtrl0.b.REQ = 1;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Determine whether ACP DMA is currently in idle state.

    @param[in]  dmaId     specified a ACP DMA to execute a DMA operation

    @return     bool      TRUE: specified ACP DMA in idle state
                          FALSE: specified ACP DMA in busying state
**/
//-----------------------------------------------------------------------------
bool HalAcpDma_IsAcpDmaIdle(AcpDmaId_t dmaId)
{
    volatile McAux_t* pAcpDma;

    pAcpDma = GetAcpDmaRegister();

    if (dmaId == cAcpDmaId0)
    {
        return (pAcpDma->acpdma0CmdStat0.b.DMA_CMPLT ? FALSE : pAcpDma->acpdma0CmdStat0.b.DMA_BSY);
    }
    else
    {
        return (pAcpDma->acpdma1CmdStat0.b.DMA_CMPLT ? FALSE : pAcpDma->acpdma1CmdStat0.b.DMA_BSY);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get ACP DMA status.

    @param[in]  dmaId       specified a ACP DMA to execute a DMA operation

    @return     Error_t     cEcNoError: preceding DMA operation executed success
                            cEcInProgress: preceding DMA operation is in-progress
                            cEcError:  preceding DMA operation executed fail
**/
//-----------------------------------------------------------------------------
Error_t HalAcpDma_GetStatus(AcpDmaId_t dmaId)
{
    volatile McAux_t* pAcpDma;

    pAcpDma = GetAcpDmaRegister();

    if (pAcpDma->acpdma0CmdStat0.b.DMA_BSY)
    {
        return cEcInProgress;
    }

    if (pAcpDma->acpdma0CmdStat0.b.DMA_CMPLT)
    {
        pAcpDma->acpdma0CmdStat0.b.DMA_CMPLT = 1;    ///< clear this bit
        if (pAcpDma->acpdma0CmdStat0.b.ACK_STATUS)
        {
            return cEcError;
        }
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get local memory physical address.

    @param[in]  dmaId       specified a ACP DMA to execute a DMA operation
    @param[in]  offset      the offset of local memory, the value rang is 0~127

    @return     uint32_t    the physical address of specified ACP DMA
                            INVAILD_ACPDMA_ADDR: inputed offset is out of range
**/
//-----------------------------------------------------------------------------
uint32_t HalAcpDma_GetLocalMemAddr(AcpDmaId_t dmaId, uint8_t offset)
{
    if (offset >= 0x80)
    {
        return INVAILD_ACPDMA_ADDR;
    }

    volatile McAux_t* pAcpDma;

    pAcpDma = GetAcpDmaRegister();

    if (dmaId == cAcpDmaId0)
    {
        return ((uint32_t)pAcpDma + 0x80 + offset);
    }
    else
    {
        return ((uint32_t)pAcpDma + 0x40080 + offset);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get address of the last write to local memory.

    @param[in]  dmaId      specified a ACP DMA to execute a DMA operation

    @return     uint8_t    return the last write address, which is offset(0~127)
**/
//-----------------------------------------------------------------------------
uint8_t HalAcpDma_GetLastWriteAddr(AcpDmaId_t dmaId)
{
    volatile McAux_t* pAcpDma;

    pAcpDma = GetAcpDmaRegister();

    if (dmaId == cAcpDmaId0)
    {
        return pAcpDma->acpdma0MemWaddr.b.MEM_WADDR;
    }
    else
    {
        return pAcpDma->acpdma1MemWaddr.b.MEM_WADDR;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get size of the last write to local memory.

    @param[in]  dmaId      specified a ACP DMA to execute a DMA operation

    @return     uint8_t    return the last write size, the unit is byte
**/
//-----------------------------------------------------------------------------
uint8_t HalAcpDma_GetLastWriteSize(AcpDmaId_t dmaId)
{
    volatile McAux_t* pAcpDma;

    pAcpDma = GetAcpDmaRegister();

    if (dmaId == cAcpDmaId0)
    {
        return (pAcpDma->acpdma0MemCntr.b.MEM_CNTR * 4);
    }
    else
    {
        return (pAcpDma->acpdma1MemCntr.b.MEM_CNTR * 4);
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//----------------------------------------------------------------------------------
/**
    @brief  Get ACP DMA physical register pointer

    @param[in]  void

    @return     McAux_t    ACP DMA physical register addrress
**/
//----------------------------------------------------------------------------------
static volatile McAux_t* GetAcpDmaRegister(void)
{
    CoreId_t coreId;

    coreId = HalCpu_GetCoreId();

    return ((coreId == cCore0) ? &rMcAux0 : &rMcAux1);
}
