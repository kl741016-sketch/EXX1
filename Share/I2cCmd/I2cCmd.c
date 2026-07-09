/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "Debug.h"
#include "I2cCmd.h"
#include "MemAlloc.h"
#include "MemIo.h"
#if (_CLUSTER_ == _EX_CLUSTER_)
#include "HalIrqNvic.h"
#else
#include "HalIrqGic.h"
#endif
#include "HalCpu.h"
#include "MemorySection.h"

//-----------------------------------------------------------------------------
// Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Variable Definitions
//-----------------------------------------------------------------------------
#if (THERMAL_BLOCKING_MODE != TRUE)
static I2cCmdInfo_t gI2cDevice[cI2cNumberOfDevice] =
{
    {I2C_ADDR_TMP_NAND,     I2C_CMD_POOL_TMP112_0},
    {I2C_ADDR_TMP_DRAM,     I2C_CMD_POOL_TMP112_1},
    {I2C_ADDR_TMP_BTM_NAND, I2C_CMD_POOL_TMP112_2},
    {I2C_ADDR_TMP_BTM,      I2C_CMD_POOL_TMP112_3},
};

static I2cIrqHandler_t gI2cIrqHandler[cNumberOfI2cIrq] = {NULL};

I2cCmdBufInfo_t gI2cCmdBufInfo;
I2cCmdBuf_t*    gFlyCmd;

//-----------------------------------------------------------------------------
// Public Function Definitions
//-----------------------------------------------------------------------------
DRAM_CODE void I2cCmd_OneTimeInit (void)
{
    ///Init I2c cmd buf
    I2cCmd_BufInit();
    gI2cCmdBufInfo.status = I2C_STATUS_IDLE;

    ///Init I2c port0
    HalI2c_PortInit(cI2cPort0, cI2cMaster, cI2cAddr7Bits, 0x00, cI2cPortSpeed100k);

    ///register Irq handler and Enable I2c0 Irq
    HalI2c_DisableIntr(cI2cPort0, cNumberOfI2cIrq);
    I2cCmd_EnableIrq();
    #if (_CLUSTER_ == _EX_CLUSTER_)
    HalIrqNvic_Enable(cIrqI2c0);
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief I2c cmd buffer init.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void I2cCmd_BufInit (void)
{
    I2cCmdBuf_t* pBuf = NULL;

    pBuf = (I2cCmdBuf_t*) MEM_AllocDtcm(sizeof(I2cCmdBuf_t) * I2C_CMD_BUF_SIZE, 8);
    MEM_CLR(pBuf, sizeof(I2cCmdBuf_t) * I2C_CMD_BUF_SIZE);

    gFlyCmd = NULL;

    MEM_CLR(&gI2cCmdBufInfo, sizeof(I2cCmdBufInfo_t));

    for (uint8_t idx = 0; idx < I2C_CMD_BUF_SIZE; idx++)
    {
        I2cCmd_PushTail(I2C_CMD_POOL_FREE, &pBuf[idx]);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Push i2c cmd into specific pool head

    @param[in]  pool        specific pool

    @param[in]  pBuf        buffer point

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void I2cCmd_PushHead (I2cCmdBufPool_t pool, I2cCmdBuf_t* pBuf)
{
    if (gI2cCmdBufInfo.bufTail[pool] == NULL)
    {
        gI2cCmdBufInfo.bufHead[pool] = gI2cCmdBufInfo.bufTail[pool] = pBuf;
    }
    else
    {
        pBuf->next = gI2cCmdBufInfo.bufHead[pool];
        gI2cCmdBufInfo.bufHead[pool] = pBuf;
    }

    gI2cCmdBufInfo.bufCnt[pool]++;
}

//-----------------------------------------------------------------------------
/**
    @brief  Push i2c cmd into specific pool tail

    @param[in]  pool        specific pool

    @param[in]  pBuf        buffer point

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void I2cCmd_PushTail (I2cCmdBufPool_t pool, I2cCmdBuf_t* pBuf)
{
    if (gI2cCmdBufInfo.bufTail[pool] == NULL)
    {
        gI2cCmdBufInfo.bufHead[pool] = gI2cCmdBufInfo.bufTail[pool] = pBuf;
    }
    else
    {
        gI2cCmdBufInfo.bufTail[pool]->next = pBuf;
        gI2cCmdBufInfo.bufTail[pool] = pBuf;
    }

    gI2cCmdBufInfo.bufCnt[pool]++;
}

//-----------------------------------------------------------------------------
/**
    @brief  Pop i2c cmd from specific pool

    @param[in]  pool      specific pool

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE I2cCmdBuf_t* I2cCmd_PopHead (I2cCmdBufPool_t pool)
{
    I2cCmdBuf_t* pBuf = NULL;

    if (gI2cCmdBufInfo.bufCnt[pool])
    {
        pBuf = gI2cCmdBufInfo.bufHead[pool];

        if (pBuf == gI2cCmdBufInfo.bufTail[pool])
        {
            gI2cCmdBufInfo.bufHead[pool] = gI2cCmdBufInfo.bufTail[pool] = NULL;
        }
        else
        {
            gI2cCmdBufInfo.bufHead[pool] = pBuf->next;
        }

        pBuf->next = NULL;
        gI2cCmdBufInfo.bufCnt[pool]--;
    }

    return pBuf;
}

//-----------------------------------------------------------------------------
/**
    @brief Check I2c cmd buffer

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
void I2cCmd_CheckI2cCmdBuf (void)
{
    if (gI2cCmdBufInfo.status == I2C_STATUS_IDLE)
    {
        if (gI2cCmdBufInfo.bufCnt[I2C_CMD_POOL_TMP112_0] > 0)  I2cCmd_IssueCmd(I2C_CMD_POOL_TMP112_0);
        else if (gI2cCmdBufInfo.bufCnt[I2C_CMD_POOL_TMP112_1] > 0)  I2cCmd_IssueCmd(I2C_CMD_POOL_TMP112_1);
    }

    ///Check I2c cmd done pool
    if (gI2cCmdBufInfo.bufCnt[I2C_CMD_POOL_DONE] > 0)
    {
        I2cCmdBuf_t* pBuf = NULL;
        pBuf = I2cCmd_PopHead(I2C_CMD_POOL_DONE);

        if (pBuf->pHandler != NULL)
        {
            pBuf->pHandler(pBuf->i2cDevice);
        }

        if (gI2cCmdBufInfo.status == I2C_STATUS_WAIT && pBuf->devCmd == cI2cMasterRx)
        {
            gI2cCmdBufInfo.status = I2C_STATUS_IDLE;
            HalI2c_EnableIntr(cI2cPort0, cI2cIrqRxFull);
        }

        MEM_CLR(pBuf, sizeof(I2cCmdBuf_t));
        I2cCmd_PushTail(I2C_CMD_POOL_FREE, pBuf);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Issue I2c cmd

    @param[in]  pool      specific pool

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void I2cCmd_IssueCmd (I2cCmdBufPool_t pool)
{
    I2cCmdBuf_t* pBuf = NULL;
    pBuf = I2cCmd_PopHead(pool);

    if (pBuf->devCmd == cI2cMasterTx)
    {
        HalI2c_MasterWrite(cI2cPort0, gI2cDevice[pBuf->i2cDevice].slaveAddr, pBuf->pData, pBuf->writeLength, false);
    }
    else if (pBuf->devCmd == cI2cMasterRx)
    {
        HalI2c_MasterRead(cI2cPort0, gI2cDevice[pBuf->i2cDevice].slaveAddr, pBuf->pData, pBuf->readLength, false);
    }

    gFlyCmd = pBuf;
    gI2cCmdBufInfo.status = I2C_STATUS_BUSY;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable I2c Irq and register Irq handler

    @param[in] none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void I2cCmd_EnableIrq (void)
{
    ///Enable Irq
    HalI2c_EnableIntr(cI2cPort0, cI2cIrqRxFull);
    HalI2c_EnableIntr(cI2cPort0, cI2cIrqTxAbrt);
    HalI2c_EnableIntr(cI2cPort0, cI2cIrqStopDet);

    ///Register Irq handler
    I2cCmd_RegisterIrqHandler(cI2cIrqRxFull, I2cCmd_RxFullHandler);
    I2cCmd_RegisterIrqHandler(cI2cIrqTxAbrt, I2cCmd_TxAbrtHandler);
    I2cCmd_RegisterIrqHandler(cI2cIrqStopDet, I2cCmd_StopDetHandler);
}

//-----------------------------------------------------------------------------
/**
    @brief Register I2c Irq handler

    @param[in]  IrqId      I2c Irq Id

    @param[in]  pHandler

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t I2cCmd_RegisterIrqHandler (I2cIrq_t irqId, I2cIrqHandler_t pHandler)
{
    if (irqId >= cNumberOfI2cIrq)
    {
        return cEcOutOfRange;
    }
    gI2cIrqHandler[irqId] = pHandler;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief I2c Irq handler

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void I2cCmd_IrqHandler (void)
{
    uint32_t irqStatus;

    irqStatus = HalI2c_GetIrqStatus(cI2cPort0);

    for (I2cIrq_t irqId = cI2cIrqRxUnder; irqId < cNumberOfI2cIrq; irqId++)
    {
        if (irqStatus & BIT(irqId))
        {
            if (gI2cIrqHandler[irqId] != NULL)
            {
                gI2cIrqHandler[irqId]();
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief I2c Stop detect Isr handler.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void I2cCmd_StopDetHandler (void)
{
    HalI2c_ClrIrqStatus(cI2cPort0, cI2cIrqStopDet);

    I2cCmd_CmdDone();

    if (gI2cCmdBufInfo.status != I2C_STATUS_WAIT)
    {
        gI2cCmdBufInfo.status = I2C_STATUS_IDLE;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Transmit abort Isr handler.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void I2cCmd_TxAbrtHandler (void)
{
    I2cCmdBuf_t* pBuf = NULL;
    pBuf = gFlyCmd;

    ///Retry I2c cmd
    if (pBuf != NULL && pBuf->devCmd == cI2cMasterTx)
    {
        I2cCmd_PushHead(gI2cDevice[pBuf->devCmd].pool, pBuf);
        gFlyCmd = NULL;
    }

    HalI2c_ClrIrqStatus(cI2cPort0, cI2cIrqTxAbrt);
    gI2cCmdBufInfo.status = I2C_STATUS_IDLE;
}

//-----------------------------------------------------------------------------
/**
    @brief Rx buffer full Isr handler.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void I2cCmd_RxFullHandler (void)
{
    HalI2c_DisableIntr(cI2cPort0, cI2cIrqRxFull);
    gI2cCmdBufInfo.status = I2C_STATUS_WAIT;
}

//-----------------------------------------------------------------------------
/**
    @brief Push i2c cmd into pool.

    @param[in]  device              i2c device
    @param[in]  cmd                 i2c cmd
    @param[in]  pHandler            call back function
    @param[in]  writeLength         Tx data length

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void I2cCmd_PushPool (I2cDevice_t device, I2cDeviceCmd_t cmd, I2cCmdDoneHandlerPtr_t pHandler, uint8_t writeLength, uint8_t readLength, uint8_t* pData)
{
    I2cCmdBuf_t* pBuf = NULL;

    pBuf = I2cCmd_PopHead(I2C_CMD_POOL_FREE);

    if (pBuf != NULL)
    {
        pBuf->i2cDevice = device;
        pBuf->devCmd = cmd;
        pBuf->pHandler = pHandler;
        pBuf->writeLength = writeLength;
        pBuf->readLength = readLength;
        pBuf->pData = pData;
        I2cCmd_PushTail(gI2cDevice[device].pool, pBuf);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief I2c cmd done handler.

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void I2cCmd_CmdDone (void)
{
    I2cCmdBuf_t* pBuf = NULL;
    pBuf = gFlyCmd;

    if (pBuf != NULL)
    {
        if (pBuf->devCmd == cI2cMasterRx)
        {
            for (uint32_t idx = 0; idx < pBuf->readLength; idx++)
            {
                pBuf->pData[idx] = HalI2c_ReadData(cI2cPort0);
            }
        }

        I2cCmd_PushTail(I2C_CMD_POOL_DONE, pBuf);
        gFlyCmd = NULL;
    }
}
#endif
//-----------------------------------------------------------------------------
// Private Function Definitions
//-----------------------------------------------------------------------------

