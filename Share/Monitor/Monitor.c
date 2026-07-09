// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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
* @file Monitor.c
*
* @brief Source of Serial monitor.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_CODE_DRAM

#include "MemIo.h"
#include "HalIrqGic.h"
#include "HalUart.h"
#include "CharIo.h"
#include "ErrorCodes.h"
#include "KernelUser.h"
#include "AutoInit.h"
#include "Debug.h"
#include "Uart.h"
#include "Monitor.h"
#include "HalFwQueueMgr.h"
#include "HalIpcc.h"
#include "Ipc.h"
#include "MemAlloc.h"
#include "MonitorIpcc.h"
#include "Timer.h"
#include "SharedVarsSoc.h"
#include "IdlePowerDown.h"
#include "HalSflash.h"
#include "SerialFlash.h"
#include "DeviceProperty.h"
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
#define MON_CMD_BUFFER_SIZE             128     ///< Size of command string buffer
#define MON_CMD_MAX_TABLE_LIST          16      ///< Maximum number of command table list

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
static const MonCmdTbl_t* DecodeCmd(const MonCmdTbl_t* pTable, Cstr_t pCmdStr, Cstr_t* pArgStr);
static Error_t DecodeArg(Cstr_t pArgStr, uint32_t maxArgc, uint32_t* pArgc, uint32_t* pArgv);
static void IpcInitQueues(void);
void MonCmdHost_UpdateSN(uint8_t* snStr, uint32_t size);
void MonCmdHost_UpdateEUI64(uint8_t* snStr, uint32_t size);
/***********************************************************************************
*                                                                                  *
* Public or Private Variable Definitions                                           *
*                                                                                  *
***********************************************************************************/
static const     MonCmdTbl_t* cmdTableList[MON_CMD_MAX_TABLE_LIST];

static           uint8_t MonTaskStack[1024] ATTR_ALIGNED(16);     ///< Stack and TCB for monitor task

static           char gCmdBuffer[MON_CMD_BUFFER_SIZE];            ///< command string buffer
static           uint32_t gCmdBufferIndex;                        ///< command index
static volatile  bool cmdPending;                                 ///< command pending flag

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
extern void MonCmd_OneTimeInit(void);
extern void MonMediaCmds_OneTimeInit(void);
extern void MonHostCmds_OneTimeInit(void);

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  One-timie initialization of monitor component.
            - Clear the monitor commands list buffer.
            - Create the monitor commands task.
            - And the monitor initialization should be later than other modules.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Monitor_OneTimeInit(void)
{
    if (HalCpu_GetClusterId() == cCluster0 && HalCpu_GetCoreId() == cCore0)
    {
        /// Init the command buffer
        MEM_CLR(gCmdBuffer, sizeof(gCmdBuffer));
        gCmdBufferIndex = 0;
        cmdPending = FALSE;

        /// Clear command table list.
        MEM_CLR(cmdTableList, sizeof(cmdTableList));

        /// Register Host commands to command table.
        // MonHostCmds_OneTimeInit();

        /// Register System commands to command table.
        MonCmd_OneTimeInit();
#if (_MEDIA_ == MEDIA_NAND)
        /// Register Media commands to command table.
#if 0
        MonMediaCmds_OneTimeInit();
#endif
#endif

#if 0
        Monitor_IpcInitQueue();
#endif
        /// Create the monitor task.
        Kernel_InitEventFlags(EVENT_OBJ_MON_MONITOR, cNoSpinlock);
        Kernel_CreateTask(Monitor_Task, MonTaskStack, sizeof(MonTaskStack), 0, "Monitor");

        /// Register Uart receive ISR
        HalIrqGic_SetTargetsAndPriority(cIrqUartRx, cIrqTargetCore0, cIrqPriorityLevel3);
        HalIrqGic_RegisterHandler(cIrqUartRx, Monitor_UartRxIsr, ENABLE);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Monitor command serivce loop.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Monitor_Task(void)
{
    Error_t error;
    extern uint32_t gIdlePwrdnDis;

    while (TRUE)
    {
        Monitor_PrintPrompt();

        Kernel_WaitEventFlags(EVENT_OBJ_MON_MONITOR, EVENT_MONITOR_CMD_IN, KERNEL_NO_TIMEOUT);

		gIdleCount=0;
        smIdlePwrDnDisable=1;    // 230320: any rx will disable auto power down, since new power down affect baud so drive can't see correct rx
                            //         anyway, "pd" will enable auto power down

        error = Monitor_ExecuteCmd(gCmdBuffer);

        /// Enable RX interrupt
        cmdPending = FALSE;
        HalIrqGic_Enable(cIrqUartRx);

        if (error != cEcNoError)
        {
            // M_PRINTF("\nE:%X\n", error);
            M_PRINTF("\nrv:%X\n", error);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Register monitor commands.

    @param[in]  pCmdTable   command table pointer to register

    @return     Error_t     return cEcError if command registration failed
**/
//-----------------------------------------------------------------------------
Error_t Monitor_RegisterCmdList(const MonCmdTbl_t* pCmdTable)
{
    uint32_t i;

    for (i = 0; i < MON_CMD_MAX_TABLE_LIST; i++)
    {
        if (cmdTableList[i] == NULL)
        {
            cmdTableList[i] = pCmdTable;

            return cEcNoError;
        }
    }

    return cEcError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Print the list of commands and usage.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Monitor_PrintCmdList(void)
{
    uint32_t i;
    const MonCmdTbl_t* pTable;

    for (i = 0; i < MON_CMD_MAX_TABLE_LIST; i++)
    {
        pTable = cmdTableList[i];

        while ((pTable != NULL) && (pTable->pFunc != NULL))
        {
            M_PRINTF("%16s %s\n", pTable->cmdStr, pTable->helpStr);
            pTable++;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Print a monitor prompt "MON>".

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Monitor_PrintPrompt(void)
{
    M_PRINTF("MON>");
}

//-----------------------------------------------------------------------------
/**
    @brief  Execute a monitor command.

    @param[in]  pCmdStr     command string buffer pointer

    @return     Error_t     return the error code for command excute
**/
//-----------------------------------------------------------------------------
Error_t Monitor_ExecuteCmd(Cstr_t pCmdStr)
{
    uint32_t i;
    uint32_t argc = 0;
    uint32_t argv[16];
    uint8_t  snStr[24];
    const char cmdstrSN[] = "UPSN";
    const char cmdstrEUI[] = "UPEUI";
//    HwTimerTick_t lastTick;
//    uint32_t exeTimeUsec;
    Cstr_t pArgStr = NULL;
    const MonCmdTbl_t* pTable;

    /// Remove space in command string.
    pCmdStr = SkipChars(pCmdStr, ' ');
    if (*pCmdStr == ASC_NULL)
    {
        return cEcNoError;
    }

    if (StrIcmpMove(pCmdStr, cmdstrSN) != NULL)
    {
        MonCmdHost_UpdateSN((uint8_t*)(pCmdStr + 5), strlen(pCmdStr) - 5);
        return cEcNoError;
    }
    else if (StrIcmpMove(pCmdStr, cmdstrEUI) != NULL)
    {
        MonCmdHost_UpdateEUI64((uint8_t*)(pCmdStr + 6), strlen(pCmdStr) - 6);
        return cEcNoError;
    }
    /// Search command string in all registered command tables
    for (i = 0; i < MON_CMD_MAX_TABLE_LIST; i++)
    {
        /// Find the command
        pTable = DecodeCmd(cmdTableList[i], pCmdStr, &pArgStr);
        if (pTable != NULL)
        {
            break;
        }
    }

    if (pTable == NULL)
    {
        return cEcMonitorInvalidCommand;
    }

    /// Convert argument string to number if auto decoding option is enabled.
    if (pTable->autoDec)
    {
        MEM_CLR(argv,sizeof(argv));

        DecodeArg(pArgStr, sizeof(argv)/sizeof(uint32_t), &argc, argv);

        if (argc < pTable->minArgc)
        {
            M_PRINTF("%s\n", pTable->usageStr);
            return cEcMissingParam;
        }
    }

    /// Read timer tick to dump command execution time later
//    lastTick = HalTimer_ReadTick();

    pTable->pFunc(pCmdStr, argc, argv);
    // M_PRINTF("\nrv:%X\n", cEcNoError);

    /// Read the command costed time.
//    exeTimeUsec = HalTimer_GetElapsedTimeUsec(lastTick);
//    if (pTable->exeTimePrint)
//    {
//        M_PRINTF("EXE TIME(usec) = %u\n", exeTimeUsec);
//    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  UART data receive interrupt service routine.\n
            Put user input character to command line buffer and echo back.\n
            Don't get character from Rx FIFO if command is pending.\n

    @param[in]  irqId   Irq ID

    @return     void
**/
//-----------------------------------------------------------------------------
void Monitor_UartRxIsr(uint32_t irqId)
{
    uint8_t ch;

    while (!cmdPending && HalUart_IsRxReady())
    {
        /// Read the char in uart receive buffer.
        ch = HalUart_Receive();
        /// Echo
        PutChar((char)ch);

        switch (ch)
        {
            case ASC_BACKSPACE:
                if (gCmdBufferIndex > 0)
                {
                    gCmdBufferIndex--;
                }

                break;

            case ASC_RETURN:
                /// Command receive finished.
                PutChar(ASC_LINEFEED);
                gCmdBuffer[gCmdBufferIndex++] = ASC_NULL;

                /// Disable RX interrupt during cmdPending is true, or RX interrupt happens forever.
                HalIrqGic_Disable(cIrqUartRx);

                cmdPending = TRUE;
                gCmdBufferIndex = 0;

                /// Post the Monitor task.
                Kernel_SetEventFlags(EVENT_OBJ_MON_MONITOR, EVENT_MONITOR_CMD_IN);

                break;

            default:
                if (gCmdBufferIndex < MON_CMD_BUFFER_SIZE - 1)
                {
                    gCmdBuffer[gCmdBufferIndex++] = (char)ch;
                }

                break;
        }
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  Decode a command and return decoding table pointer.

    @param[in]  pTable          command decoding table pointer
    @param[in]  pCmdStr         command line string pointer to decode
    @param[out] pArgStr         argument list start pointer in command line string buffer

    @return     MonCmdTbl_t*    NULL if not supported command, else command decoding table pointer
**/
//-----------------------------------------------------------------------------
static const MonCmdTbl_t* DecodeCmd(const MonCmdTbl_t* pTable, Cstr_t pCmdStr, Cstr_t* pArgStr)
{
    /// Compare command string in command table
    while (pTable != NULL && pTable->pFunc != NULL)
    {
        if ((*pArgStr = StrIcmpMove(pCmdStr, pTable->cmdStr)) != NULL)
        {
            if (*pArgStr[0] == ASC_NULL || *pArgStr[0] == ' ')
            {
                return pTable;
            }
        }
        pTable++;
    }

    return NULL;
}

//-----------------------------------------------------------------------------
/**
    @brief  Decode arguments - convert string to numbers with space separator.

    @param[in]  pArgStr     pointer to argument string
    @param[in]  maxArgc     maximum number of arguments
    @param[out] pArgc       number of decoded arguments
    @param[out] pArgv       argument value list pointer

    @return     Error_t     error code  (cEcError can't conver to the number because of non-hexa character.)
**/
//-----------------------------------------------------------------------------
static Error_t DecodeArg(Cstr_t pArgStr, uint32_t maxArgc, uint32_t* pArgc, uint32_t* pArgv)
{
    *pArgc = 0;

    while (*pArgc < maxArgc)
    {
        pArgStr = SkipChars(pArgStr,' ');

        if (*pArgStr == ASC_NULL)
        {
            break;
        }
        if (!IS_HEX_DIGIT(*pArgStr))
        {
            return cEcError;
        }

        pArgStr = StrToNum(pArgStr, pArgv);

        pArgv++;
        (*pArgc)++;
    }

    return cEcNoError;
}

void MonCmdHost_UpdateSN(uint8_t* snStr, uint32_t size)
{
    gDeviceproperty = (DeviceProperty_t*) HW_DDR_R8DP_ADDR;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    
    MEM_CLR((void*)&gDeviceproperty->productInfo.serialNumber.serialNumber[0], sizeof(SerialNumber_t));
    devProp_Read(deviceId, (uint32_t)gDeviceproperty, sizeof(DeviceProperty_t), pSfDevices);
    MEM_COPY((void*)gDeviceproperty->productInfo.serialNumber.serialNumber, (void*)snStr, size);
    devProp_Write(deviceId, (uint32_t)gDeviceproperty, sizeof(DeviceProperty_t), pSfDevices);
}

void MonCmdHost_UpdateEUI64(uint8_t* snStr, uint32_t size)
{
    gDeviceproperty = (DeviceProperty_t*) HW_DDR_R8DP_ADDR;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    MEM_CLR((void*)gDeviceproperty, sizeof(DeviceProperty_t));
    devProp_Read(deviceId, (uint32_t)gDeviceproperty, sizeof(DeviceProperty_t), pSfDevices);
    D_PRINTF("Original EUI64|0x");
    for (uint8_t j = 0; j < 8; j++)
    {
        D_PRINTF("%2X", gDeviceproperty->productInfo.eui64.eui_64[j]);
    }
    D_PRINTF("\n");
    uint8_t eui64[16] = {0};
    uint8_t oreui[8]  = {0};
    for (uint8_t i = 0; i < 16; i++)
    {
        eui64[i] = AscToNum(snStr[i]);
        if (i % 2 == 1)
        {
            oreui[i/2] = (AscToNum(snStr[i - 1]) << 4 | AscToNum(snStr[i]));
            MEM_COPY((void*)&gDeviceproperty->productInfo.eui64.eui_64[i/2], (void*)&oreui[i/2], sizeof(uint8_t));
        }
    }
    D_PRINTF("Update EUI64|0x");
    for (uint8_t j = 0; j < 8; j++)
    {
        D_PRINTF("%2X", gDeviceproperty->productInfo.eui64.eui_64[j]);
    }
    D_PRINTF("\n");
    devProp_Write(deviceId, (uint32_t)gDeviceproperty, sizeof(DeviceProperty_t), pSfDevices);
}
/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/

