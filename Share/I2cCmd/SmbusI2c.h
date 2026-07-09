/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalI2c.h"
#if (_CLUSTER_ == _EX_CLUSTER_)
#include "HalIrqNvic.h"
// #include "Telemetry.h"
#endif
#include "ErrorCodes.h"
#include "HalNvmeMi.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define SMBUS_RETRY_TEST                (FALSE)
#define SMBUS_MI_ADDRESS                (0x1D)
#define SMBUS_VPD_ADDRESS               (0x53)
#define SMBUS_BM_ADDRESS                (0x6A)

#define SMBUS_BLOCK_MAX_SIZE            (256)
#define SMBUS_BLOCK_NUMS                (2)
#define SMBUS_BUF_MAX_SIZE              NVME_MI_MAX_BUF_SIZE
#define SMBUS_BUF_LOADER_MAX_SIZE       (SMBUS_BUF_MAX_SIZE)
#define SMBUS_I2C_BUF_SIZE              (128)
#define SMBUS_NO_PACKET                 (0)

#define BM_CRC_CMD_LENGTH                         (0x03)
#define BM_CMDCODE_RST_ARBIT                      (0xFF)
#define BM_LENGTH_BASIC_CMD0                      (0x6)     // 6
#define BM_LENGTH_BASIC_CMD8                      (0x16)    // 22
#define BM_LENGTH_BASIC_CMD32                     (0x10)    // 16
#define BM_LENGTH_BASIC_CMD50                     (0x26)    // 38
#define BM_LENGTH_BASIC_CMD90                     (0x4)     // 4
#define BM_LENGTH_BASIC_CMD96                     (0x37)    // 55, change to (0x37), Avoid show FW '-' version
#define BM_LENGTH_BASIC_CMD154                    (0xB)     // 11
#define BM_LENGTH_BASIC_CMD167                    (0x20)    // 32
#define BM_LENGTH_BASIC_CMD201                    (0x27)    // 39
#define BM_LENGTH_BASIC_CMD242                    (0x4)     // 4
#define BM_LENGTH_BASIC_CMD248                    (0x6)     // 6
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef void (*SmbusIrqHandler_t) (void);
typedef void (*ArpIrqHandler_t) (void);

typedef enum
{
    SMBUS_ADDR_MI = 0,
    SMBUS_ADDR_VPD,
    SMBUS_ADDR_BM,
    SMBUS_ELEMENT_CNT
} SmbusAddrIndex_t;

typedef enum
{
    SMBUS_STATUS_IDLE = 0,
    SMBUS_STATUS_BUSY,  //Host read / Z170 mode host write
    SMBUS_STATUS_WAIT,  //Host write(Rx full handle)
    SMBUS_STATUS_HOLD   //Device write / Host read(Z170 mode)
} SmbusStatus_t;

typedef enum
{
    SMBUS_I2C_POOL_FREE = 0,
    SMBUS_I2C_POOL_RECV,  //Rx
    SMBUS_I2C_POOL_SEND,  //Tx
    SMBUS_I2C_POOL_VPD,
    SMBUS_I2C_POOL_BM,
    SMBUS_I2C_POOL_COUNT

} SmbusI2cPool_t;

enum
{
    SMBUS_BM_CMD_WRITE = 0x00,
    SMBUS_BM_CMD_READ
};

/// @brief SmBus Slave Read Status
enum
{
    SMBUS_ARBIT_CLR     =  0x0,
    SMBUS_ARBIT_SET     =  0x1
};

enum
{
    BM_LSB_CMD0   = 7,
    BM_LSB_CMD8   = 31,
    BM_LSB_CMD32  = 49,
    BM_LSB_CMD50  = 89,
    BM_LSB_CMD90  = 95,
    BM_LSB_CMD96  = 153,
    BM_LSB_CMD154 = 166,
    BM_LSB_CMD167 = 200,
    BM_LSB_CMD242 = 247,
    BM_LSB_CMD248 = 255
};

/// @brief Trace log format of Smbus TX abort
typedef struct
{
    uint32_t smbControl;
    uint32_t smbStatus[3];
    uint32_t abortSource;
} SmbErrTraceLog;

typedef struct
{
    union{
        uint8_t all[48];
        struct{
            uint8_t   cmdCode;
            uint8_t   slaveAddr;
            uint16_t  txDataLen;
            uint8_t   dpSN[20];
            uint8_t   sendSN[20];
            uint32_t  mode;
        }d;
    };
} SmbBmVpdTraceLog_t;
COMPILE_ASSERT(sizeof(SmbBmVpdTraceLog_t)==48, "SmbBmVpdTraceLog shall be 48");


typedef struct _SmbusI2cBuf_t
{
    uint32_t               length;
    uint32_t               start;
    struct _SmbusI2cBuf_t*   next;
    uint8_t*                pData;
    uint16_t            slaveAddr;
    #if (SMBUS_RETRY_TEST)
    uint16_t          tempSlvAddr;
    #endif

}SmbusI2cBuf_t;

typedef struct
{
    SmbusI2cBuf_t* bufHead[SMBUS_I2C_POOL_COUNT];
    SmbusI2cBuf_t* bufTail[SMBUS_I2C_POOL_COUNT];
    uint32_t       bufCnt[SMBUS_I2C_POOL_COUNT];
    SmbusStatus_t  status;

}SmbusI2cInfo_t;

extern uint8_t* gSmbusI2cRxBuf;
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
void SmbusI2c_OneTimeInit (void);
void SmbusI2c_EnableIrq (void);
void SmbusI2c_IrqHandler (void);
void SmbusI2c_RxFullHandler (void);
void SmbusI2c_StopHandler(void);
void SmbusI2c_BufOneTimeInit (void);
void SmbusI2c_TxAbrtHandler (void);
void SmbusI2c_RdReqHandler(void);
void SmbusI2c_StartHandler(void);
#if (_CLUSTER_ == _EX_CLUSTER_)
void SmbusI2c_SclLowHandler(void);
void VPD_OneTimeInit();
uint8_t MiCheckSumCalculator(uint16_t offset, uint16_t end);
#endif
# if (SMBUS_MCTP_TEST)
#else
void SmbusI2c_CheckI2cTxBuf (void);
void SmbusI2c_Slv2VPDHandler(void);
void SmbusI2c_Slv3BMHandler(void);
void SmbusArp_AssignAddrHandler (void);
void SmbusArp_PECNackHandler (void);
void SmbusArp_SuspendHandler (void);
void SmbusArp_AlertHandler (void);
#endif
void SmbusI2c_SetI2cTxBuf (uint8_t* pData, uint32_t length, uint16_t slaveAddr);
void SmbusI2c_SetVPDBuf (void* pData);
void SmbusI2c_SetBMBuf (uint8_t* pData);
void SmbusI2c_PushTail (SmbusI2cPool_t pool, SmbusI2cBuf_t* pBuf);
void SmbusI2c_GetI2cRxDataSize (SmbusI2cBuf_t* pRxInfo);
SmbusI2cBuf_t* SmbusI2c_PopHead (SmbusI2cPool_t pool);
Error_t SmbusI2c_RegisterIrqHandler (I2cIrq_t irqId, SmbusIrqHandler_t pHandler);
Error_t SmbusArp_RegisterIrqHandler (SmbusIrqStatus_t irqId, ArpIrqHandler_t pHandler);



