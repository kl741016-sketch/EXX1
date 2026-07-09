/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

//-----------------------------------------------------------------------------
// Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "HalCpuSysTickM7.h"
#include "HalI2c.h"
#include "ErrorCodes.h"
#include "FwConfig.h"
#include "HwConfig.h"

//-----------------------------------------------------------------------------
// Public Constant Definitions
//-----------------------------------------------------------------------------
#if (THERMAL_BLOCKING_MODE != TRUE)
/// I2c cmd buffer pool
typedef enum
{
    I2C_CMD_POOL_FREE = 0,
    I2C_CMD_POOL_TMP112_0,
    I2C_CMD_POOL_TMP112_1,
    I2C_CMD_POOL_TMP112_2,
    I2C_CMD_POOL_TMP112_3,
    I2C_CMD_POOL_DONE,
    I2C_CMD_POOL_COUNT
}I2cCmdBufPool_t;

typedef enum
{
    I2C_STATUS_IDLE = 0,
    I2C_STATUS_BUSY,
    I2C_STATUS_WAIT
}I2cCmdStatus_t;
#endif

//-----------------------------------------------------------------------------
// Public Macros Definitions
//-----------------------------------------------------------------------------
#define I2C_CMD_BUF_SIZE                        (10)
#define ONE_BYTE                                (1)
#define TWO_BYTES                               (2)

#define I2C_ADDR_TMP_NAND                       (0x48)
#define I2C_ADDR_TMP_DRAM                       (0x49)
#define I2C_ADDR_TMP_BTM_NAND                   (0x4A)
#define I2C_ADDR_TMP_BTM                        (0x4B)

#if (THERMAL_BLOCKING_MODE != TRUE)
//-----------------------------------------------------------------------------
// Public Data Type Definitions
//-----------------------------------------------------------------------------
typedef void (*I2cIrqHandler_t) (void);
typedef void (*I2cCmdDoneHandlerPtr_t)(I2cDevice_t device);

typedef enum
{
    cI2cMasterTx = 0,
    cI2cMasterRx,
    cI2cSlaveTx,
    cI2cSlaveRx
}I2cDeviceCmd_t;

typedef struct
{
    uint16_t        slaveAddr;
    I2cCmdBufPool_t pool;
}I2cCmdInfo_t;


typedef struct _I2cCmdBuf_t
{
    I2cDevice_t             i2cDevice;
    I2cDeviceCmd_t          devCmd;
    I2cCmdDoneHandlerPtr_t  pHandler;
    uint8_t                 writeLength;
    uint8_t                 readLength;
    uint8_t*                pData;
    struct _I2cCmdBuf_t*    next;
}I2cCmdBuf_t;

typedef struct
{
    I2cCmdBuf_t*    bufHead[I2C_CMD_POOL_COUNT];
    I2cCmdBuf_t*    bufTail[I2C_CMD_POOL_COUNT];
    uint8_t         bufCnt[I2C_CMD_POOL_COUNT];
    I2cCmdStatus_t  status;

}I2cCmdBufInfo_t;


//-----------------------------------------------------------------------------
// Public functions
//-----------------------------------------------------------------------------
void I2cCmd_OneTimeInit (void);
void I2cCmd_BufInit (void);
void I2cCmd_CheckI2cCmdBuf (void);
void I2cCmd_CmdDone (void);
void I2cCmd_IrqHandler (void);
void I2cCmd_PushHead (I2cCmdBufPool_t pool, I2cCmdBuf_t* pBuf);
void I2cCmd_PushTail (I2cCmdBufPool_t pool, I2cCmdBuf_t* pBuf);
void I2cCmd_PushPool (I2cDevice_t device, I2cDeviceCmd_t cmd, I2cCmdDoneHandlerPtr_t pHandler, uint8_t writeLength, uint8_t readLength, uint8_t* pData);
void I2cCmd_EnableIrq (void);
void I2cCmd_StopDetHandler (void);
void I2cCmd_TxAbrtHandler (void);
void I2cCmd_RxFullHandler (void);
void I2cCmd_IssueCmd (I2cCmdBufPool_t pool);
I2cCmdBuf_t* I2cCmd_PopHead (I2cCmdBufPool_t pool);
Error_t I2cCmd_RegisterIrqHandler (I2cIrq_t irqId, I2cIrqHandler_t pHandler);
#endif
//-----------------------------------------------------------------------------
// Inline functions
//-----------------------------------------------------------------------------
