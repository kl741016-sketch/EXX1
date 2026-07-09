/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file  TraceLogWindow.c
//! @brief Window managemant code for TraceLog
//!
//=============================================================================

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "Debug.h"
#include "MemorySection.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "TraceLogWindow.h" 
#include "DeviceTypes.h"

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
#define TRACELOG_CPU_SLOT_ID(cpuId, slotId) ((cpuId) * 0x10 + (slotId))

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
DRAM_CODE
void TraceLogWindow_OneTimeInit(void)
{
    return;
}

// DRAM_CODE
TraceLogWindowSet_t* TraceLogWindow_AllocateWindows(uint32_t initBootMode)
{
   TraceLogWindowSet_t* pWinHead;
   TraceLogWindowSet_t* pWin;
   uint8_t              slotId;
   uint8_t              cpuId;

    pWinHead = (TraceLogWindowSet_t*)HW_DDR_R8TRACELOG_ADDR;
    
    #if (LOADER != DISABLE)
    if ((initBootMode != cInitBootFwUpdated) && (initBootMode != cInitBootRecovery))
    {
        MEM_CLR((void *)pWinHead, HW_DDR_TRACELOG_SIZE);
        pWin = pWinHead;
        for (cpuId = 0; cpuId < TRACELOG_NUM_OF_CPU; cpuId++)
        {
            for (slotId = 0; slotId < TRACELOG_NUM_OF_SLOT; slotId++)
            {
                MEM_SET(pWin, TRACELOG_CPU_SLOT_ID(cpuId, slotId), sizeof(TraceLogWindowSet_t));
                TraceLogWindow_InitializeHeader((TraceLogWindow_t*)pWin, cpuId, slotId);
                pWin++;
            }
        }
    }
    #endif
    pWinHead = (TraceLogWindowSet_t*)TRACELOG_DDR_REMAP(pWinHead);

    return pWinHead;
}


// DRAM_CODE
TraceLogWinInfo_t* TraceLogWindow_AllocateWindowInfo(uint32_t initBootMode)
{
    TraceLogWinInfo_t*   pWinInfoHead;
    TraceLogWinInfo_t*   pWinInfo;
    uint8_t              slotId;
    uint8_t              cpuId;

    pWinInfoHead = (TraceLogWinInfo_t*)HW_DDR_R8TRACELOG_INFO_ADDR;
    
    #if (LOADER == ENABLE)
    if ((initBootMode != cInitBootFwUpdated) && (initBootMode != cInitBootRecovery))
    {
        MEM_CLR((void *)pWinInfoHead, HW_DDR_TRACELOG_SS_SIZE);
        pWinInfo = pWinInfoHead;
        for (cpuId = 0; cpuId < TRACELOG_NUM_OF_CPU; cpuId++)
        {
            for (slotId = 0; slotId < TRACELOG_NUM_OF_SLOT; slotId++)
            {
                MEM_SET(pWinInfo, TRACELOG_CPU_SLOT_ID(cpuId, slotId), sizeof(TraceLogWinInfo_t));
                pWinInfo->head   = 0;
                pWinInfo->tail   = 0;
                pWinInfo->offset = sizeof(TraceLogWinHeader_t);
                pWinInfo++;
            }
        }
    }
    #endif

    pWinInfoHead = (TraceLogWinInfo_t*)TRACELOG_DDR_REMAP((uint32_t)pWinInfoHead);

    return pWinInfoHead;
}

DRAM_CODE
bool TraceLogWindow_InitializeHeader(TraceLogWindow_t* pWin, uint32_t cpuId, uint32_t slotId)
{
//    TraceLogWindow_t* pWin;
    TraceLogWinHeader_t* pWinHeader;

    if (pWin == NULL) {
        return false;
    }
    if (cpuId > 9 ) {
        return false;
    }
    if (slotId >= TRACELOG_NUM_OF_SLOT ) {
        return false;
    }
    
    pWinHeader = (TraceLogWinHeader_t*)pWin;
    
    pWinHeader->signature[3] = 'W';
    pWinHeader->signature[2] = 'D';
    pWinHeader->signature[1] = '0' + (char)cpuId;
    pWinHeader->signature[0] = '0' + (char)slotId;
    pWinHeader->serialNo            = TRACELOG_UNFILLED_SERIAL_NUM;
    pWinHeader->numberOfRecords     = 0;
    pWinHeader->dropCntOfRecord     = 0;
    pWinHeader->dropCntOfFullWindow = 0;

    return true;
}

/** @note: TraceLogWindow_SwitchWindow() must be called in excluded timing */
DRAM_CODE
Error_t TraceLogWindow_SwitchWindow(uint32_t cpuId, uint32_t slotId)
{
    uint32_t                tail;
    TraceLogWindow_t*       pWin;
    Error_t                 result;
    
    tail = TRACELOG_CPU_WIN_TAIL(cpuId, slotId);
    Debug_Log(cLogTraceLog, cLogDebug, ("Before switch WIN_ID :[%x]\n",tail));
    if (tail + 1 >= TRACELOG_NUM_OF_WIN)
    {
        tail = 0;
    }
    else 
    {
        tail++;
    }
    
    if (tail == TRACELOG_CPU_WIN_HEAD(cpuId, slotId))
    {
        return cEcOutOfMemory;
    }
 

    pWin  = (TraceLogWindow_t*)&TRACELOG_CPU_WIN_SET_ADDR(cpuId, slotId) + tail;
    result = TraceLogWindow_InitializeHeader(pWin, cpuId, slotId);
    ASSERT(result);

    TRACELOG_CPU_WIN_TAIL(cpuId, slotId)   = tail;
    TRACELOG_CPU_WIN_OFFSET(cpuId, slotId) = sizeof(TraceLogWinHeader_t);
    Debug_Log(cLogTraceLog, cLogDebug, ("After switch WIN_ID :[%x] OFFSET:[%x]\n",TRACELOG_CPU_WIN_TAIL(cpuId, slotId),TRACELOG_CPU_WIN_OFFSET(cpuId, slotId)));
    return cEcNoError;
}

DRAM_CODE
Error_t TraceLogWindow_SwitchLocalWindow(uint32_t slotId)
{
    return TraceLogWindow_SwitchWindow(TRACELOG_CPU_ID, slotId);
}

DRAM_CODE
uint32_t TraceLogWindow_GetNextHead(uint32_t cpuId, uint32_t slotId)
{
    uint32_t                head;
    
    head = TRACELOG_CPU_WIN_HEAD(cpuId, slotId);
    if (TRACELOG_CPU_WIN_TAIL(cpuId, slotId) == head)
    {
        return head;
    }
    if (head + 1 >= TRACELOG_NUM_OF_WIN)
    {
        head = 0;
    }
    else 
    {
        head++;
    }
    
    return head;
}

DRAM_CODE
bool TraceLogWindow_HaveFullWindow(uint32_t cpuId, uint32_t slotId)
{
    return TRACELOG_CPU_WIN_HEAD(cpuId, slotId) != TRACELOG_CPU_WIN_TAIL(cpuId, slotId);
}

DRAM_CODE
bool TraceLogWindow_IsDataInActiveWindow(uint32_t cpuId, uint32_t slotId)
{
    return TRACELOG_CPU_WIN_OFFSET(cpuId, slotId) > sizeof(TraceLogWinHeader_t);
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
