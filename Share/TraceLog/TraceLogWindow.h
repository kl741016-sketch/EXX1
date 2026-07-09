/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
/***********************************************************************************
*
* @file TraceLogWindow.h
*
* Header file for Window control in TraceLog module.
*s
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemoryMapShared.h"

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
#define TRACELOG_NUM_OF_CPU                                 10
#define TRACELOG_NUM_OF_CORE                                4
#define TRACELOG_NUM_OF_WIN                                 3
#define TRACELOG_NUM_OF_SLOT                                2
#define TRACELOG_WIN_SIZE                                   (16 * 1024)   /** fit in page size */

#define TRACELOG_CPU_ID                 (_CLUSTER_ * TRACELOG_NUM_OF_CORE + _CORE_)
#define TRACELOG_GET_CORE_ID(cpuId)     ((cpuId) % TRACELOG_NUM_OF_CORE)
#define TRACELOG_GET_CLUSTER_ID(cpuId)  ((cpuId) / TRACELOG_NUM_OF_CORE)

#define TRACELOG_DDR_M7_TO_R8_REMAP_BIT (HW_DDR_R8_ADDR ^ HW_DDR_M7_ADDR)
#define TRACELOG_DDR_REMAP(x)           (_CLUSTER_ == 2 ? ((uint32_t)(x) | TRACELOG_DDR_M7_TO_R8_REMAP_BIT) : (uint32_t)(x))

#define TRACELOG_UNFILLED_SERIAL_NUM    0xFFFFFFFF
#define TRACELOG_READ_ERROR_MSG         "FAIL"
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef uint8_t             TraceLogWindow_t[TRACELOG_WIN_SIZE];
typedef TraceLogWindow_t    TraceLogWindowSet_t[TRACELOG_NUM_OF_WIN];
typedef struct {
    uint32_t    head;
    uint32_t    rsv0[7];
    uint32_t    tail;
    uint32_t    offset;
    uint32_t    rsv1[6];
} TraceLogWinInfo_t;
COMPILE_ASSERT((sizeof(TraceLogWinInfo_t) == 32 * 2), "shall be 64 bytes size");
COMPILE_ASSERT(offsetof(TraceLogWinInfo_t,head)== 0,"check register structure offset");
COMPILE_ASSERT(offsetof(TraceLogWinInfo_t,tail)==32,"check register structure offset");

typedef struct{
    char        signature[4];
    uint32_t    serialNo;
    uint16_t    numberOfRecords;
    uint16_t    dropCntOfFullWindow;
    uint16_t    dropCntOfRecord;
    uint8_t     rsv0[2];
} TraceLogWinHeader_t;
COMPILE_ASSERT((sizeof(TraceLogWinHeader_t) == 16), "shall be 16 bytes size");

typedef struct{
    uint64_t    time;
    uint16_t    logId;
    uint16_t    size;
    uint32_t    initCnt;
} TraceLogRecordHeader_t;
COMPILE_ASSERT((sizeof(TraceLogRecordHeader_t) == 16), "shall be 16 bytes size");

extern  TraceLogWindowSet_t* smpTraceLogWinAddr;
extern  TraceLogWinInfo_t*   smpTraceLogWinInfoAddr;

#define TRACELOG_CPU_WIN_SET_ADDR(cpuId, slotId)   (((TraceLogWindowSet_t*)TRACELOG_DDR_REMAP(smpTraceLogWinAddr))[cpuId * TRACELOG_NUM_OF_SLOT + (slotId)])
#define TRACELOG_CPU_WIN_OFFSET(cpuId, slotId)     (((TraceLogWinInfo_t*)TRACELOG_DDR_REMAP(smpTraceLogWinInfoAddr))[cpuId * TRACELOG_NUM_OF_SLOT + (slotId)].offset)
#define TRACELOG_CPU_WIN_TAIL(cpuId, slotId)       (((TraceLogWinInfo_t*)TRACELOG_DDR_REMAP(smpTraceLogWinInfoAddr))[cpuId * TRACELOG_NUM_OF_SLOT + (slotId)].tail)
#define TRACELOG_CPU_WIN_HEAD(cpuId, slotId)       (((TraceLogWinInfo_t*)TRACELOG_DDR_REMAP(smpTraceLogWinInfoAddr))[cpuId * TRACELOG_NUM_OF_SLOT + (slotId)].head)

/**
 * @brief below macros will be replaced as
 *      #define TRACELOG_WIN_SET_ADDR(slotId)   (TRACELOG_CPU_WIN_SET_ADDR(TRACELOG_CPU_ID, slotId))
 *      #define TRACELOG_WIN_OFFSET(slotId)     (TRACELOG_CPU_WIN_OFFSET(TRACELOG_CPU_ID, slotId))
 * :
 */
#define TRACELOG_WIN_SET_ADDR(slotId)   (((TraceLogWindowSet_t*)TRACELOG_DDR_REMAP(smpTraceLogWinAddr))[TRACELOG_CPU_ID * TRACELOG_NUM_OF_SLOT + (slotId)])
#define TRACELOG_WIN_OFFSET(slotId)     (((TraceLogWinInfo_t*)TRACELOG_DDR_REMAP(smpTraceLogWinInfoAddr))[TRACELOG_CPU_ID * TRACELOG_NUM_OF_SLOT + (slotId)].offset)
#define TRACELOG_WIN_TAIL(slotId)       (((TraceLogWinInfo_t*)TRACELOG_DDR_REMAP(smpTraceLogWinInfoAddr))[TRACELOG_CPU_ID * TRACELOG_NUM_OF_SLOT + (slotId)].tail)
#define TRACELOG_WIN_HEAD(slotId)       (((TraceLogWinInfo_t*)TRACELOG_DDR_REMAP(smpTraceLogWinInfoAddr))[TRACELOG_CPU_ID * TRACELOG_NUM_OF_SLOT + (slotId)].head)

#define TRACELOG_WIN_TAIL_BIT(cpuId, slotId)        (0x1U << (uint32_t)(TRACELOG_CPU_ID * TRACELOG_NUM_OF_WIN + TRACELOG_WIN_TAIL(slotId)))
#define TRACELOG_WIN_HEAD_BIT(cpuId, slotId)        (0x1U << (uint32_t)(TRACELOG_CPU_ID * TRACELOG_NUM_OF_WIN + TRACELOG_WIN_HEAD(slotId)))
#define TRACELOG_LOCAL_WIN_TAIL_BIT(slotId)         (TRACELOG_WIN_TAIL_BIT(TRACELOG_CPU_ID, slotId))
#define TRACELOG_LOCAL_WIN_HEAD_BIT(slotId)         (TRACELOG_WIN_HEAD_BIT(TRACELOG_CPU_ID, slotId))
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
/**
    @brief  One-time initialization of TraceLog.

    @details
            
    @param[in]  void

    @return     void
**/
DRAM_CODE
void TraceLogWindow_OneTimeInit(void);

/**
    @brief  Allocate set of Windows.

    @details
            - Allocate set of Windows for all CPUs and slots
            - Each area is consecutive region.
            - Accocated area is initilized.

    @param[in]  void

    @return     pointer to alloacated windows in R8 DDR addres system
**/
DRAM_CODE
TraceLogWindowSet_t* TraceLogWindow_AllocateWindows(uint32_t initBootMode);

/**
    @brief  Allocate set of Window Information.

    @details
            - Allocate window information set of Window sets
            - Each area is consecutive region.
            - Accocated area is initilized.

    @param[in]  void

    @return     pointer to alloacated windows information in R8 DDR addres system
**/
DRAM_CODE
TraceLogWinInfo_t* TraceLogWindow_AllocateWindowInfo(uint32_t initBootMode);

/**
    @brief  Initialize Header of Window.

    @details
            - Allocate set of Windows for all CPUs and slots
            - Each area is consecutive region.]
            - Accocated area is initilized.

    @param[in]  pWin:   pointer to Window
    @param[in]  cpuId:  cpu Index
    @param[in]  slotId: slot index

    @return     True: success
                False: not success
**/
DRAM_CODE
bool TraceLogWindow_InitializeHeader(TraceLogWindow_t* pWin, uint32_t cpuId, uint32_t slotId);


/**
    @brief  Switch Window.

    @details
            - Check if windows is free
            - Initialize new window
            - If window is full, return error.

    @param[in]  cpuId:  Cpu index
    @param[in]  slotId: Slot index

    @return     True: success
                False: not success
**/
Error_t TraceLogWindow_SwitchLocalWindow(uint32_t slotId);
Error_t TraceLogWindow_SwitchWindow(uint32_t cpuId, uint32_t slotId);

/**
    @brief  Get next head pointer to indicated Window.

    @note
            - Check if overtake of head will occur by using TraceLogWindow_HaveFullWindow() beforehead

    @param[in]  cpuId:  CPU index
    @param[in]  slotId: slot index

    @return     next head pointer
**/
uint32_t TraceLogWindow_GetNextHead(uint32_t cpuId, uint32_t slotId);

/**
    @brief  Check if data filled Window is in WindowSet.

    @note
            - If there is TraceLog data only in active window, return 'false'

    @param[in]  cpuId:  CPU index
    @param[in]  slotId: Slot index

    @retval     true:  There is full data Window
    @retval     false: others
**/
bool TraceLogWindow_HaveFullWindow(uint32_t cpuId, uint32_t slotId);

/**
    @brief  Check if programmable TraceLog data is in active Window.

    @note
            - If there is only window header in active Window, return 'false'

    @param[in]  cpuId:  CPU index
    @param[in]  slotId: Slot index

    @retval     true:  programmable date is in active Window
    @retval     false: others
**/
bool TraceLogWindow_IsDataInActiveWindow(uint32_t cpuId, uint32_t slotId);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

