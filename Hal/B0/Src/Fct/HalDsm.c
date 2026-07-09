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
* @file HalDsm.c
*
* <Descriptor Manager API codes>
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_ITCM
#include "RegDsm.h"
#include "MrvlGen.h"
#include "HalDsm.h"
#include "HalCpu.h"
#include "HalApb.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
#define DSM_QUEUE_PACK_MAX_NUM                12
#define DSM_DESC_MAX_SIZE                     21               // 21 DWs
#define DSM_DCMDID_BIT_LEN                    13
#define DSM_TRK_STATUS_SFT_SIZE_DW            1024             // The Descriptor Status Flag Table occupies total 1024 Dwords
#define DSM_TRK_STATUS_SDT_SIZE_DW            2048             // The Descriptor Status Data Table occupies total 2048 Dwords
#define DSM_DUMP_TYPE_NUM                     16               // Number of dump categories in dsm
#define DSM_CHANNEL_CHECK(ch)                   do{                                             \
                                                    if ((ch) > 15)                              \
                                                    {                                           \
                                                        return cEcInvalidParameter;             \
                                                    }                                           \
                                                }while(0)
#define DSM_SETNUM_CHECK(setNum)                do{                                             \
                                                    if ((setNum) > 63)                          \
                                                    {                                           \
                                                        return cEcInvalidParameter;             \
                                                    }                                           \
                                                }while(0)
#define DSM_CREDITID_CHECK(creditId)            do{                                             \
                                                    if ((creditId) > 15)                        \
                                                    {                                           \
                                                        return cEcInvalidParameter;             \
                                                    }                                           \
                                                }while(0)
#define DSM_PACKID_CHECK(packId)                do{                                             \
                                                    if ((packId) >= cDsmSqCqPackIdEnd)          \
                                                    {                                           \
                                                        return cEcInvalidParameter;             \
                                                    }                                           \
                                                }while(0)
#define DSM_ABORTQID_CHECK(packId)              do{                                             \
                                                    if ((packId) >= cDsmAbortQidEnd)            \
                                                    {                                           \
                                                        return cEcInvalidParameter;             \
                                                    }                                           \
                                                }while(0)
#define DSM_TIMERID_CHECK(timerId)              do{                                             \
                                                    if ((timerId) >= cDsmTickTimerEnd)          \
                                                    {                                           \
                                                        return cEcInvalidParameter;             \
                                                    }                                           \
                                                }while(0)
#define DSM_QUEUEMODE_CHECK(qMode)              do{                                             \
                                                    if ((qMode) >= cDsmQueueuModeEnd)           \
                                                    {                                           \
                                                        return cEcHalFctDsmInvalidPackType;     \
                                                    }                                           \
                                                }while(0)
#define DSM_AIM_ENTRY_NUM_CHECK(aimNumEntry)    do{                                             \
                                                    if ((aimNumEntry) > DSM_AIM_ENTRY_NUM_MAX)  \
                                                    {                                           \
                                                        return cEcHalFctDsmAimEntryNumOutOfRange;\
                                                    }                                           \
                                                }while(0)

#ifdef UT_DEBUG
#define DSM_PACKID_CHECK_FOR_UT(packId)        do{                                              \
                                                    if ((packId) >= cDsmSqCqPackIdEnd)          \
                                                    {                                           \
                                                        return cEcInvalidParameter;             \
                                                    }                                           \
                                                }while(0)

#define DSM_PACKID_INVALID_CHECK_FOR_UT(packId) do{                                             \
                                                    if ((packId) >= cDsmSqCqPackIdEnd)          \
                                                    {                                           \
                                                        return DSM_INVALID_VALUE;               \
                                                    }                                           \
                                                }while(0)

#define DSM_POINTER_CHECK_RET_ERR(ptr)          do{                                             \
                                                    if ((ptr) == NULL)                          \
                                                    {                                           \
                                                        return cEcInvalidParameter;             \
                                                    }                                           \
                                                }while(0)
#define DSM_POINTER_CHECK_RET_NULL(ptr)         do{                                             \
                                                    if ((ptr) == NULL)                          \
                                                    {                                           \
                                                        return NULL;                            \
                                                    }                                           \
                                                 }while(0)
#define DSM_POINTER_CHECK_RET_FALSE(ptr)        do{                                             \
                                                    if ((ptr) == NULL)                          \
                                                    {                                           \
                                                        return FALSE;                           \
                                                    }                                           \
                                                }while(0)
#define DSM_POINTER_CHECK_RET_INVALID(ptr)     do{                                              \
                                                    if ((ptr) == NULL)                          \
                                                    {                                           \
                                                        return DSM_INVALID_VALUE;               \
                                                    }                                           \
                                                }while(0)
#else
#define DSM_PACKID_CHECK_FOR_UT(packId)
#define DSM_PACKID_INVALID_CHECK_FOR_UT(packId)
#define DSM_POINTER_CHECK_RET_ERR(ptr)
#define DSM_POINTER_CHECK_RET_NULL(ptr)
#define DSM_POINTER_CHECK_RET_FALSE(ptr)
#define DSM_POINTER_CHECK_RET_INVALID(ptr)
#endif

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
//---------------------------------Submission Queue Pack---------------------------//
/// @brief Submission Queue Descriptor FIFO Address
typedef struct
{
    uint32_t DSM_SQP_BADDR_FDES;                                      ///< 0x17100120 : Submission Queue Descriptor FIFO 0 Base Address Low
    SqDescFifo0BaseAddressHigh_t sqDescFifoBaseAddrHigh;              ///< 0x17100124 : Submission Queue Descriptor FIFO 0 Base Address High
} DsmSqDescFifoAddr_t;

/// @brief Submission Queue Descriptor FIFO Size
typedef struct
{
    uint32_t DSM_SQP_SIZE_FDES;                                        ///< 0x17100180 : Submission Queue Descriptor FIFO 0 Queue Size Low
    SqDescFifo0QueueSizeHigh_t sqDescFifoQueueSizeHigh;               ///< 0x17100184 : Submission Queue Descriptor FIFO 0 Queue Size High
} DsmSqDescFifoSize_t;

/// @brief Submission Read/Write Pointors
typedef struct
{
    uint32_t DSM_SQ_WPTR;                                                                           ///< 0x171001E0 : Submission Queue Descriptor FIFO 0 Write Pointer
    uint32_t DSM_SQ_RPTR;                                                                           ///< 0x171001E4 : Submission Queue Descriptor FIFO 0 Read Pointer
} DsmSqFifoPtr_t;
/// @brief Submission Queue Descriptor FIFO Read/Write Pointors
typedef DsmSqFifoPtr_t DsmSqDescFifoPtr_t;
/// @brief Submission Queue AUX FIFO Read/Write Pointors
typedef DsmSqFifoPtr_t DsmSqAuxFifoPtr_t;
/// @brief Submission Queue HLBA Compare FIFO Read/Write Pointors
typedef DsmSqFifoPtr_t DsmSqHlbaFifoPtr_t;
/// @brief Submission Queue EC Configure FIFO Read/Write Pointors
typedef DsmSqFifoPtr_t DsmSqEcCfgFifoPtr_t;

/// @brief Submission Queue AUX FIFO Address
typedef struct
{
    uint32_t DSM_SQP_BADDR_AUXD;                                          ///< 0x17100300 : Submission Queue Auxiliary FIFO 0 Base Address Low
    SqAuxFifo0BaseAddressHigh_t sqAuxFifoBaseAddrHigh;                   ///< 0x17100304 : Submission Queue Auxiliary FIFO 0 Base Address High
} DsmSqAuxFifoAddr_t;

/// @brief Submission Queue AUX FIFO Address
typedef struct
{
    uint32_t DSM_SQP_SIZE_AUXD;                                           ///< 0x17100360 : Submission Queue Auxiliary FIFO 0 Queue Size Low
    SqAuxFifo0QueueSizeHigh_t sqAuxFifoQueueSizeHigh;                    ///< 0x17100364 : Submission Queue Auxiliary FIFO 0 Queue Size High
} DsmSqAuxFifoSize_t;

/// @brief Submission Queue HLBA Compare FIFO Address
typedef struct
{
    uint32_t DSM_SQP_BADDR_LBAD;                                              ///< 0x171004A0 : Submission Queue HLBA Compare FIFO 0 Base Address Low
    SqHlbaCompareFifo0BaseAddressHigh_t sqHlbaCompareFifoBaseAddr;            ///< 0x171004A4 : Submission Queue HLBA Compare FIFO 0 Base Address High
} DsmSqHlbaFifoAddr_t;

/// @brief Submission Queue HLBA Compare FIFO Address
typedef struct
{
    uint32_t DSM_SQP_SIZE_LBAD;                                               ///< 0x17100500 : Submission Queue HLBA Compare FIFO 0 Queue Size Low
    SqHlbaCompareFifo0QueueSizeHigh_t sqHlbaCompareFifoQueueSize;             ///< 0x17100504 : Submission Queue HLBA Compare FIFO 0 Queue Size High
} DsmSqHlbaFifoSize_t;

/// @brief Submission Queue EC Configure FIFO Address
typedef struct
{
    uint32_t DSM_SQP_BADDR_ECFG;                                              ///< 0x17100620 : Submission Queue EC Configure FIFO 0 Base Address Low
    SqEcCfgFifo0BaseAddressHigh_t sqEcConfigurFifoBaseAddr;                   ///< 0x17100624 : Submission Queue EC Configure FIFO 0 Base Address High
} DsmSqEcCfgFifoAddr_t;

/// @brief Submission Queue EC Configure FIFO Address
typedef struct
{
    uint32_t DSM_SQP_SIZE_ECFG;                                               ///< 0x17100680 : Submission Queue EC Configure FIFO 0 Queue Size Low
    SqEcCfgFifo0QueueSizeHigh_t sqEcConfigurFifoQueueSize;                    ///< 0x17100684 : Submission Queue EC Configure FIFO 0 Queue Size High
} DsmSqEcCfgFifoSize_t;

//---------------------------------Completion Queue Pack---------------------------//
/// @brief Completion Queue Track Complete FIFO Address
typedef struct
{
    uint32_t DSM_CQP_BADDR_TRKC;                                              ///< 0x17100800 : Completion Queue Track Complete FIFO 0 Base Address Low
    CqTrackCompleteFifo0BaseAddressHigh_t cqTrkCompleteFifoBaseAddr;          ///< 0x17100804 : Completion Queue Track Complete FIFO 0 Base Address High
} DsmCqTrkCmplFifoAddr_t;

/// @brief Completion Queue Track Complete FIFO Size
typedef struct
{
    uint32_t DSM_CQP_SIZE_TRKC;                                               ///< 0x17100860 : Completion Queue Track Complete FIFO 0 Queue Size Low
    CqTrackCompleteFifo0QueueSizeHigh_t cqTrkCompleteFifoQueueSize;           ///< 0x17100864 : Completion Queue Track Complete FIFO 0 Queue Size High
} DsmCqTrkCmplFifoSize_t;

/// @brief Completion Queue FIFO Read/Write Pointors
typedef struct
{
    uint32_t DSM_CQ_WPTR;                                                                           ///< 0x17100920 : Completion Queue Track Complete FIFO 0 Write Pointer
    uint32_t DSM_CQ_RPTR;                                                                           ///< 0x17100924 : Completion Queue Track Complete FIFO 0 Read Pointer
} DsmCqFifoPtr_t;

/// @brief Completion Queue Track Complete FIFO Read/Write Pointors
typedef DsmCqFifoPtr_t DsmCqTrkCmplFifoPtr_t;
/// @brief Completion Queue Error FIFO Read/Write Pointors
typedef DsmCqFifoPtr_t DsmCqErrorFifoPtr_t;
/// @brief Completion Queue Notification FIFO Read/Write Pointors
typedef DsmCqFifoPtr_t DsmCqNotificationFifoPtr_t;
/// @brief Completion Queue Admin Data FIFO Read/Write Pointors
typedef DsmCqFifoPtr_t DsmCqAdminDataFifoPtr_t;
/// @brief Completion Queue Aux Extract FIFO Read/Write Pointors
typedef DsmCqFifoPtr_t DsmCqAuxExtractFifoPtr_t;

/// @brief Completion Queue Track Complete FIFO Valid Count
typedef CqTrackCompleteFifo0ValidCount_t CqTrkCompleteFifoValidCnt_t;

/// @brief Completion Queue Error FIFO Address
typedef struct
{
    uint32_t DSM_CQP_BADDR_ERRM;                                              ///< 0x17100A00 : Completion Queue Error FIFO 0 Base Address Low
    CqErrorFifo0BaseAddressHigh_t cqErrFifoBaseAddrHigh;                      ///< 0x17100A04 : Completion Queue Error FIFO 0 Base Address High
} DsmCqErrorFifoAddr_t;

/// @brief Completion Queue Error FIFO Size
typedef struct
{
    uint32_t DSM_CQP_SIZE_ERRM;                                               ///< 0x17100A60 : Completion Queue Error FIFO 0 Queue Size Low
    CqErrorFifo0QueueSizeHigh_t cqErrFifoQueueSizeHigh;                       ///< 0x17100A64 : Completion Queue Error FIFO 0 Queue Size High
} DsmCqErrorFifoSize_t;

/// @brief Completion Queue Error FIFO Valid Count
typedef CqErrorFifo0ValidCount_t CqErrorFifoValidCnt_t;

/// @brief Completion Queue Notification FIFO Address
typedef struct
{
    uint32_t DSM_CQP_BADDR_NOTI;                                        ///< 0x17100C00 : Completion Queue Notification FIFO 0 Base Address Low
    CqNotifFifo0BaseAddressHigh_t cqNotifFifoBaseAddrHigh;              ///< 0x17100C04 : Completion Queue Notification FIFO 0 Base Address High
} DsmCqNotificationFifoAddr_t;

/// @brief Completion Queue Notification FIFO Size
typedef struct
{
    uint32_t DSM_CQP_SIZE_NOTI;                                         ///< 0x17100C60 : Completion Queue Notification FIFO 0 Queue Size Low
    CqNotifFifo0QueueSizeHigh_t cqNotifFifoQueueSizeHigh;               ///< 0x17100C64 : Completion Queue Notification FIFO 0 Queue Size High
} DsmCqNotificationFifoSize_t;

/// @brief Completion Queue Notification FIFO Valid Count
typedef CqNotifFifo0ValidCount_t CqNotifFifoValidCnt_t;

/// @brief Completion Queue Admin Data FIFO Address
typedef struct
{
    uint32_t DSM_CQP_BADDR_ADMD;                                              ///< 0x17100E00 : Completion Queue Admin Data FIFO 0 Base Address Low
    CqAdminDataFifo0BaseAddressHigh_t cqAdminDataFifoBaseAddr;                ///< 0x17100E04 : Completion Queue Admin Data FIFO 0 Base Address High
} DsmCqAdminDataFifoAddr_t;

/// @brief Completion Queue Admin Data FIFO Size
typedef struct
{
    uint32_t DSM_CQP_SIZE_ADMD;                                               ///< 0x17100E60 : Completion Queue Admin Data FIFO 0 Queue Size Low
    CqAdminDataFifo0QueueSizeHigh_t cqAdminDataFifoQueueSize;                 ///< 0x17100E64 : Completion Queue Admin Data FIFO 0 Queue Size High
} DsmCqAdminDataFifoSize_t;

/// @brief Completion Queue Aux Extract FIFO Address
typedef struct
{
    uint32_t DSM_CQP_BADDR_AUXD;                                          ///< 0x17100F20 : Completion Queue Auxiliary Extract FIFO 0 Base Address Low
    CqAuxExtractFifo0BaseAddressHigh_t cqAuxExtractFifoBaseAddr;         ///< 0x17100F24 : Completion Queue Auxiliary Extract FIFO 0 Base Address High
} DsmCqAuxExtractFifoAddr_t;

/// @brief Completion Queue Aux Extract FIFO Size
typedef struct
{
    uint32_t DSM_CQP_SIZE_AUXD;                                           ///< 0x17100F80 : Completion Queue Auxiliary Extract FIFO 0 Queue Size Low
    CqAuxExtractFifo0QueueSizeHigh_t cqAuxExtractFifoQueueSize;          ///< 0x17100F84 : Completion Queue Auxiliary Extract FIFO 0 Queue Size High
} DsmCqAuxExtractFifoSize_t;

/// @brief AU Information Memory CIT Address
typedef struct
{
    uint32_t DSM_AIM_BADDR_CIT;                                                                     ///< 0x17100070 : AU Information Memory CIT Start Address Low
    AuInformationMemoryCitStartAddressHigh_t auInformatMemCitStartAddrHigh;                            ///< 0x17100074 : AU Information Memory CIT Start Address High
} DsmAuInfoMemCitAddr_t;

/// @brief AU Information Memory ATT Address
typedef struct
{
    uint32_t DSM_AIM_BADDR_ATT;                                                                     ///< 0x17100078 : AU Information Memory ATT Start Address Low
    AuInformationMemoryAttStartAddressHigh_t auInformatMemAttStartAddrHigh;                            ///< 0x1710007C : AU Information Memory ATT Start Address High
} DsmAuInfoMemAttAddr_t;

/// @brief AU Information Memory ECT Address
typedef struct
{
    uint32_t DSM_AIM_BADDR_ECT;                                                                     ///< 0x17100080 : AU Information Memory ECT Start Address Low
    AuInformationMemoryEctStartAddressHigh_t auInformatMemEctStartAddrHigh;                            ///< 0x17100084 : AU Information Memory ECT Start Address High
} DsmAuInfoMemEctAddr_t;

/// @brief Abort Request Queue FIFO Read/Write Pointer
typedef struct
{
    AbortRequestQueue0WritePointer_t abortRequestQueue0WritePointer;                                ///< 0x17101C58 : Abort Request Queue 0 Write Pointer
    AbortRequestQueue0ReadPointer_t abortRequestQueue0ReadPointer;                                  ///< 0x17101C5C : Abort Request Queue 0 Read Pointer
} DsmArqFifoPtr_t;

/// @brief Abort Request Queue AXI Address
typedef struct
{
    uint32_t DSM_ARQ_BADDR0;                                               ///< 0x17101C24 : Abort Request Queue 0 Base Address Low
    AbortRequestQueue0BaseAddressHigh_t abortRequestQueue0BaseAddressHigh; ///< 0x17101C28 : Abort Request Queue 0 Base Address High
} DsmArqFifoAddr_t;

/// @brief Abort Request Queue Size
typedef AbortRequestQueue0Size_t DsmArqFifoSize_t;

/// @brief Abort Completion Queue Valid Count
typedef AbortCqValidCounter_t AbortCqValidCnt_t;

/// @brief Abort Completion Queue AXI Address
typedef struct
{
    uint32_t DSM_ACQ_BADDR0;                                              ///< 0x17101C84 : Abort CQ 0 Base Address Low
    AbortCq0BaseAddressHigh_t abortCq0BaseAddressHigh;                    ///< 0x17101C88 : Abort CQ 0 Base Address High
} DsmAbortCqFifoAddr_t;

/// @brief Abort Completion Queue Size
typedef AbortCq0Size_t DsmAbortCqFifoSize_t;

/// @brief Abort Completion Queue FIFO Read/Write Pointer
typedef struct
{
    AbortCq0WritePointer_t abortCq0WritePointer;                          ///< 0x17101CB4 : Abort CQ 0 Write Pointer
    AbortCq0ReadPointer_t abortCq0ReadPointer;                            ///< 0x17101CB8 : Abort CQ 0 Read Pointer
} DsmAbortCqFifoPtr_t;

/// @brief Abort Bitmap data of luns in certain channel
typedef struct
{
    uint32_t abortBitmap310Ch0;
    uint32_t abortBitmap6332Ch0;
} DsmAbortBitmapLunProg_t;

/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/
ATTR_ALWAYS_INLINE static volatile DsmSqDescFifoAddr_t* GetRegistersOfSqDescFifoAddr(uint32_t sqPackId);
ATTR_ALWAYS_INLINE static volatile DsmSqDescFifoSize_t* GetRegistersOfSqDescFifoSize(uint32_t sqPackId);
ATTR_ALWAYS_INLINE static volatile DsmSqDescFifoPtr_t* GetRegistersOfSqDescFifoPtr(uint32_t sqPackId);
ATTR_ALWAYS_INLINE static volatile uint32_t* GetRegistersOfSqDescFifoVcnt(uint32_t sqPackId);
ATTR_ALWAYS_INLINE static volatile DsmSqAuxFifoAddr_t* GetRegistersOfSqAuxFifoAddr(uint32_t sqPackId);
ATTR_ALWAYS_INLINE static volatile DsmSqAuxFifoSize_t* GetRegistersOfSqAuxFifoSize(uint32_t sqPackId);
ATTR_ALWAYS_INLINE static volatile DsmSqAuxFifoPtr_t* GetRegistersOfSqAuxFifoPtr(uint32_t sqPackId);
ATTR_ALWAYS_INLINE static volatile DsmSqHlbaFifoAddr_t* GetRegistersOfSqHlbaFifoAddr(uint32_t sqPackId);
ATTR_ALWAYS_INLINE static volatile DsmSqHlbaFifoSize_t* GetRegistersOfSqHlbaFifoSize(uint32_t sqPackId);
ATTR_ALWAYS_INLINE static volatile DsmSqHlbaFifoPtr_t* GetRegistersOfSqHlbaFifoPtr(uint32_t sqPackId);
ATTR_ALWAYS_INLINE static volatile DsmSqEcCfgFifoAddr_t* GetRegistersOfSqEcCfgFifoAddr(uint32_t sqPackId);
ATTR_ALWAYS_INLINE static volatile DsmSqEcCfgFifoSize_t* GetRegistersOfSqEcCfgFifoSize(uint32_t sqPackId);
ATTR_ALWAYS_INLINE static volatile DsmSqEcCfgFifoPtr_t* GetRegistersOfSqEcCfgFifoPtr(uint32_t sqPackId);

ATTR_ALWAYS_INLINE static volatile DsmCqTrkCmplFifoAddr_t* GetRegistersOfCqTrkCmplFifoAddr(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqTrkCmplFifoSize_t* GetRegistersOfCqTrkCmplFifoSize(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqTrkCmplFifoPtr_t* GetRegistersOfCqTrkCmplFifoPtr(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile CqTrkCompleteFifoValidCnt_t* GetRegistersOfCqTrkCmplFifoVcnt(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile uint32_t* GetRegistersOfCqTrkCmplFifoTimerThr(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqErrorFifoAddr_t* GetRegistersOfCqErrorFifoAddr(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqErrorFifoSize_t* GetRegistersOfCqErrorFifoSize(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqErrorFifoPtr_t* GetRegistersOfCqErrorFifoPtr(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile CqErrorFifoValidCnt_t* GetRegistersOfCqErrorFifoVcnt(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile uint32_t* GetRegistersOfCqErrorFifoTimerThr(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqNotificationFifoAddr_t* GetRegistersOfCqNotificationFifoAddr(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqNotificationFifoSize_t* GetRegistersOfCqNotificationFifoSize(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqNotificationFifoPtr_t* GetRegistersOfCqNotificationFifoPtr(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile CqNotifFifoValidCnt_t* GetRegistersOfCqNotificationFifoVcnt(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile uint32_t* GetRegistersOfCqNotificationFifoTimerThr(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqAdminDataFifoAddr_t* GetRegistersOfCqAdminDataFifoAddr(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqAdminDataFifoSize_t* GetRegistersOfCqAdminDataFifoSize(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqAdminDataFifoPtr_t* GetRegistersOfCqAdminDataFifoPtr(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqAuxExtractFifoAddr_t* GetRegistersOfCqAuxExtractFifoAddr(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqAuxExtractFifoSize_t* GetRegistersOfCqAuxExtractFifoSize(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmCqAuxExtractFifoPtr_t* GetRegistersOfCqAuxExtractFifoPtr(uint32_t cqPackId);
ATTR_ALWAYS_INLINE static volatile DsmArqFifoAddr_t *GetRegistersOfArqFifoAddr(uint32_t abortReqQueueId);
ATTR_ALWAYS_INLINE static volatile DsmArqFifoSize_t *GetRegistersOfArqFifoSize(uint32_t abortReqQueueId);
ATTR_ALWAYS_INLINE static volatile DsmArqFifoPtr_t *GetRegistersOfArqFifoPtr(uint32_t abortReqQueueId);
ATTR_ALWAYS_INLINE static volatile DsmAbortCqFifoAddr_t *GetRegistersOfAbortCqFifoAddr(uint32_t abortCmpQueueId);
ATTR_ALWAYS_INLINE static volatile DsmAbortCqFifoSize_t *GetRegistersOfAbortCqFifoSize(uint32_t abortCmpQueueId);
ATTR_ALWAYS_INLINE static volatile DsmAbortCqFifoPtr_t *GetRegistersOfAbortCqFifoPtr(uint32_t abortCmpQueueId);
ATTR_ALWAYS_INLINE static volatile DsmAbortBitmapLunProg_t *GetRegistersOfAbmLunRw1SPtr(uint32_t ch);
ATTR_ALWAYS_INLINE static volatile DsmAbortBitmapLunProg_t *GetRegistersOfAbmLunRw1CPtr(uint32_t ch);
ATTR_ALWAYS_INLINE static volatile DsmAbortBitmapLunProg_t *GetRegistersOfAbmProgRw1SPtr(uint32_t ch);
ATTR_ALWAYS_INLINE static volatile DsmAbortBitmapLunProg_t *GetRegistersOfAbmProgRw1CPtr(uint32_t ch);
static void SetDescQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize);
static void SetHlbaQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize);
static void SetAuxDataQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize);
static void SetEcConfigQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize);
static void SetTrkCmplQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize);
static void SetAuxExtractQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize);
static void SetAdminDataQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize);
static void SetNotificationQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize);
static void SetErrorQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize);
static void SetAbortQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize);
static void SetArqTickSelAndTimeLimit(DsmTickTimerSel_t tickSel,uint32_t threshold);
static void SetAcqTickSelAndTimeLimit(DsmTickTimerSel_t tickSel,uint32_t threshold);
static void DsmDumpRegInfo(FctPrintf_t printf);
static void DsmDumpSqMemInfo(FctPrintf_t printf);
static void DsmDumpCqMemInfo(FctPrintf_t printf);
static void DsmDumpArqMemInfo(FctPrintf_t printf);
static void DsmDumpAcqMemInfo(FctPrintf_t printf);
static void DsmDumpArqLutInfo(FctPrintf_t printf);
static void DsmDumpAimMemInfo(FctPrintf_t printf);
static void DsmDumpBusMonitorInfo(FctPrintf_t printf);
static void DsmDumpAimLutInfo(FctPrintf_t printf);
static void DsmDumpAimEctLutInfo(FctPrintf_t printf);
static void DsmDumpRaidBuffCtrlTableInfo(FctPrintf_t printf);
static void DsmDumpSkippedFifoStatsMemInfo(FctPrintf_t printf);
static void DsmDumpSkippedDescriptorLutInfo(FctPrintf_t printf);
static void DsmDumpSkippedDescriptorMemInfo(FctPrintf_t printf);
static void DsmDumpAdttInfo(FctPrintf_t printf);
static void DsmDumpSdttInfo(FctPrintf_t printf);
static void IntToHexString(uint32_t intData, char* pHexString);
static Error_t SetAbortReqQueueAddrAndSize(DsmAbortQueueId_t acqId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize);
static Error_t SetAbortCmplQueueAddrAndSize(DsmAbortQueueId_t acqId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize);

/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/
uint32_t dsmWrOnlyRegAddrOffset[]=
    {
    0x60                   ,
    0x1A00                 ,
    0x1A14                 ,
    0x1A1C                 ,
    0x1A60                 ,
    0x1A70                 ,
    0x24A8                 ,
    0x24B0                 ,
    0x24B8                 ,
    0x24C0
    };
/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Function Proto-type Without Header Include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/

//----------------------------------------------------------------------------------
/**
    @brief DSM Reset.
    The DSM goes into the initial state by resetting state machines, counters, and status
    registers when the firmware writes a 1h to this bit. Other submodules that are part
    of the NAND flash controller including ECU, Flash Interface Driver, and Flow Controller
    are also reset. This bit is automatically cleared at the next clock cycle.
    As the same reset operation is performed when the DSM is enabled by calling HalDsm_Enable,
    do NOT use this bit unless absolutely necessary.

    @param[in]  enable                    TRUE: Do reset
                                          FALSE: Clear the reset bit
    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_Reset(bool enable)
{
    rDsm.dsmTopControl.b.DSM_TOP_CTRL_RST = ((enable) ? 1 : 0);
}

//----------------------------------------------------------------------------------
/**
    @brief Get the track ID and the descriptor ID of the given DCMD_ID.

    @param[in]  dCmdId                    The DCMD_ID
    @param[out] pTrkId                    The Track ID in dCmdId
    @param[out] pDescId                   The Descirtor ID in dCmdId

    @return                               The error code
**/
//----------------------------------------------------------------------------------
MODULE_SECTION_ITCM
Error_t HalDsm_GetTrkIdAndDescId(uint32_t dCmdId, uint32_t *pTrkId, uint32_t *pDescId)
{
    Error_t error = cEcNoError;
    uint32_t trkCfg = rDsm.dsmCfg.b.DSM_FDES_TRK_ID_LEN;
    uint32_t descBitsLen = 2 + trkCfg;

    if (trkCfg <= 6)
    {
        *pTrkId = (dCmdId >> descBitsLen) & MASK(DSM_DCMDID_BIT_LEN - descBitsLen);
        *pDescId = dCmdId & MASK(descBitsLen);
    }
    else if (trkCfg == 7)
    {
        *pTrkId = (dCmdId >> 10) & MASK(DSM_DCMDID_BIT_LEN - 10);
        *pDescId = dCmdId & MASK(10);
    }
    else
    {
        error = cEcError;
    }

    return error;
}

//----------------------------------------------------------------------------------
/**
    @brief Get the DCMD_ID according to the given track ID and descriptor ID.

    @param[in] trackId                    The Track ID
    @param[in] descriptorId              The Descirtor ID

    @return                              DCMD_ID
                                         -Non 0xFFFFFFFF: Valid DCMD_ID
                                         -0xFFFFFFFF: Invalid DCMD_ID
**/
//----------------------------------------------------------------------------------
uint32_t HalDsm_GetFwDcmdId(uint32_t trackId, uint32_t descriptorId)
{
    uint32_t trkCfg = rDsm.dsmCfg.b.DSM_FDES_TRK_ID_LEN;

    if (trkCfg <= 6)
    {
        return GET_BITS(((trackId << (trkCfg + 2)) | descriptorId), 12, 0);
    }
    else if (trkCfg == 7)
    {
        return GET_BITS(((trackId << 10) | descriptorId), 12, 0);
    }
    else
    {
        return U32_MAX;
    }
}

//----------------------------------------------------------------------------------
/**
    @brief LUN Available Counter Configuration

    @param[in]  normalPriJobThresh        The firmware programs the normal priority job threshold to indicate number of jobs for high priority
                                          and normal descriptors. Only high priority descriptors can be sent after threshold is reached. Valid
                                          entries include 0h - 8h (Maximum LUN Job Queue Depth). Others reserved.
    @param[in]  dje                       Number of Dedicated Job Memory Entry. Total Number of Job Memory entry that is reserved to each LUN.
                                          At least 1 entry must be reserved to each LUN. This is a 0 based value.
                                          Firmware must ensure NFID register NFID_JBM_NUM_ETRY >= DSM_LAC_NUM_DJE * 16 (# of LJP per Channel)
                                          - 0h: 1 entry reserved
                                          - 1h: 2 entries reserved
                                          - 2h: 3 entries reserved
                                          - 3h: 4 entries reserved
                                          - 4h: 5 entries reserved
                                          - 5h: 6 entries reserved
                                          - 6h: 7 entries reserved
                                          - 7h: 8 entries reserved

    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_ConfigureLunAvailableCounter(uint32_t normalPriJobThresh, uint32_t dje)
{
    rDsm.lunAvailableCounterCfg.b.DSM_LAC_NPJ_THR = normalPriJobThresh;
    rDsm.lunAvailableCounterCfg.b.DSM_LAC_NUM_DJE = dje;
}

//----------------------------------------------------------------------------------
/**
    @brief  Programs the row increment value

    @param[in]  incrementValue            The increment value

    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_SetRowIncrement(uint32_t incrementValue)
{
    rDsm.rowIncrementDsmFdesRraIncVal = incrementValue;
}

//----------------------------------------------------------------------------------
/**
    @brief Enable Skip fifo,and if enabled,configure the related feature.

    @param[in]  skipEnable                Skip Fifo enbale
                                          - 0h: Skip Fifo is disabled. Descriptors are sent in order and not skipped.
                                          - 1h: Descriptors are sent to skipped FIFO once NFID lun job processors are full.
                bcEnable                  Broadcast notification enable
                                          - TRUE: Enable Skip Descriptor Manager notification broadcast.
                                          - FALSE: Disable skip Descriptor Manager notification broadcast.
                skipTickTimerSel          Skip Descriptor Memory Skip Tick Timer Select
                                          - cDsmTickTimer0: FCT Tick Timer 0
                                          - cDsmTickTimer1: FCT Tick Timer 1
                                          - cDsmTickTimer2: FCT Tick Timer 2
                                          - cDsmTickTimer3: FCT Tick Timer 3
                descPriority              Descriptors(in Skip Descriptor FIFO) Priority
                                          - 0h: based on received order.
                                          - 1h: based on weighted round robin arbitration of high priority and normal descriptors.
                skipMemEntrySize          Skip Memory entry size, this must be programmed to the largest Job Memory Entry Size
                                          among all NAND Channels (refer to NFID_JBM_ETRY_SIZE)
                                          - Ah: 10 DWs
                                          - Bh: 11 DWs
                                          - Ch: 12 DWs
                                            ......
                                          - 12h: 18 DWs
                                          - Other: Reserved
                lpWt                      Low Priority Arbitration Weight
                hpWt                      High Priority Arbitration Weight

    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_ConfigureSkipDescMgr(uint32_t skipEnable, bool bcEnable, DsmTickTimerSel_t skipTickTimerSel, uint32_t descPriority,uint32_t skipMemEntrySize, uint32_t lpWt, uint32_t hpWt)
{
    if(skipEnable)
    {
        rDsm.skipDescManagerCfg.b.DSM_SDM_CFG_SKF_EN = skipEnable;
        rDsm.skipDescManagerCfg.b.DSM_SDM_CFG_TICK_TIME_SEL = skipTickTimerSel;
        rDsm.skipDescManagerCfg.b.DSM_SDM_CFG_PRI_DIS = descPriority;
        rDsm.skipDescManagerCfg.b.DSM_SDM_SKM_ETRY_SIZE = skipMemEntrySize;
        rDsm.skipDescManagerCfg.b.DSM_SDM_STM_NOTI_BEN = (bcEnable) ? 1 : 0;
        rDsm.skipDescManagerCfg.b.DSM_SDM_AWT_LOW = lpWt;
        rDsm.skipDescManagerCfg.b.DSM_SDM_AWT_HIG = hpWt;
    }
    else
    {
        rDsm.skipDescManagerCfg.b.DSM_SDM_CFG_SKF_EN = skipEnable;
    }
}

//----------------------------------------------------------------------------------
/**
    @brief Set the threshold and time limit which will trigger Skip Descriptor FIFO flushing

    @param[in]  threshold                 Threshold value of descriptors in Skip Descriptor FIFO(0-150)
    @param[in]  timeLimit                 The number of pulse signal (i.e. tick signal) that is generated by a Tick Timer.
                                          e.g.the selected Tick Timer can generate a pulse signal every 10
                                          microseconds and the Flash Time Limit is 3h, the time-out condition
                                          is 30 microseconds.

    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_SetSkipFifoFlushThresAndTimeLimit(uint32_t threshold, uint32_t timeLimit)
{
    rDsm.skipDescManagerSkipFifoThrCfg.b.DSM_SDM_FLS_THR = threshold;
    rDsm.skipDescManagerSkipTimerDsmSdmFlsTml = timeLimit; //shall select the Tick Timer through register, need update the interface when register header file updated.
}

//----------------------------------------------------------------------------------
/**
    @brief Set AU Information Memory related registers, including CIT/ATT/ECT memory address,
    AIM/ECT entry count, ATT entry size/count, and do the checking of the memory size.

    @param[in]  aimInfo                   Data structure contains all AIM settings

    @return                               The Error code
                                          - cEcHalFctDsmAimEntryNumOutOfRange
                                          - cEcHalFctDsmAimMemSizeTooSmall
                                          - cEcInvalidParameter:the input parameters aimInfo.attEntrySize is equal to 4.
                                          - cEcNoError
**/
//----------------------------------------------------------------------------------
Error_t HalDsm_ConfigAuInfoMem(DsmAimConfig_t aimInfo)
{
    DSM_AIM_ENTRY_NUM_CHECK(aimInfo.aimNumEntry);

    if ((aimInfo.attSetSize >= cDsmAimAttSetEnd)
        || (aimInfo.attMemSize < BIT(aimInfo.attSetSize) * aimInfo.aimNumEntry * aimInfo.attEntrySize * sizeof(uint32_t))
        || (aimInfo.citMemSize < (aimInfo.aimNumEntry * sizeof(DsmCitEntry_t)))
        || (aimInfo.ectMemSize < aimInfo.ectNumEntry * sizeof(DsmEctEntry_t)))
    {
        return cEcHalFctDsmAimMemSizeTooSmall;
    }

    uint32_t socVersion = HalApb_GetRevision();
    if (socVersion <= SOC_REV_A1)
    {
        //WA_VailA0_A1_SSDD-20511: ECU program path might stop servicing new AU and hang if DSM_AIM_ATT_ETRY_SIZE = 4h
        //Firmware should make sure the value of DSM_AIM_ATT_ENTRY_SIZE is set always larger or equal to 5h, even it is not using HLBA and AUX data.
        if(aimInfo.attEntrySize == 4)
        {
            return cEcInvalidParameter;
        }
    }
    volatile DsmAuInfoMemCitAddr_t* pDsmAuInfoMemCitAddrReg = (volatile DsmAuInfoMemCitAddr_t*)((uint32_t)&rDsm.auInformationMemoryCitStartAddressLowDsmAimBaddrCitLow);
    volatile DsmAuInfoMemAttAddr_t* pDsmAuInfoMemAttAddrReg = (volatile DsmAuInfoMemAttAddr_t*)((uint32_t)&rDsm.auInformationMemoryAttStartAddressLowDsmAimBaddrAttLow);
    volatile DsmAuInfoMemEctAddr_t* pDsmAuInfoMemEctAddrReg = (volatile DsmAuInfoMemEctAddr_t*)((uint32_t)&rDsm.auInformationMemoryEctStartAddressLowDsmAimBaddrEctLow);

    pDsmAuInfoMemCitAddrReg->DSM_AIM_BADDR_CIT = (uint32_t)aimInfo.citBaseAddr;
    pDsmAuInfoMemCitAddrReg->auInformatMemCitStartAddrHigh.b.DSM_AIM_BADDR_CIT_HIGH = (aimInfo.citBaseAddr >> 32) & U8_MAX;

    pDsmAuInfoMemAttAddrReg->DSM_AIM_BADDR_ATT = (uint32_t)aimInfo.attBaseAddr;
    pDsmAuInfoMemAttAddrReg->auInformatMemAttStartAddrHigh.b.DSM_AIM_BADDR_ATT_HIGH = (aimInfo.attBaseAddr >> 32) & U8_MAX;

    pDsmAuInfoMemEctAddrReg->DSM_AIM_BADDR_ECT = (uint32_t)aimInfo.ectBaseAddr;
    pDsmAuInfoMemEctAddrReg->auInformatMemEctStartAddrHigh.b.DSM_AIM_BADDR_ECT_HIGH = (aimInfo.ectBaseAddr >> 32) & U8_MAX;

    rDsm.auInformationMemorySizeCfg.b.DSM_AIM_ATT_ETRY_SIZE = (uint32_t)aimInfo.attEntrySize;
    rDsm.auInformationMemorySizeCfg.b.DSM_AIM_ATT_SET_SIZE = (uint32_t)aimInfo.attSetSize;
    rDsm.auInformationMemorySizeCfg.b.DSM_AIM_ECT_NUM_ETRY = (uint32_t)aimInfo.ectNumEntry;
    rDsm.dsmAimEntryNumber.b.DSM_AIM_NUM_ETRY = (uint32_t)aimInfo.aimNumEntry;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Maximum Power Credit Global Configuration

    @param[in]  maxNum                    The maximum number of available power credit
                                          that can be used for NFID activities in FCT.

    @return                               None
**/
//-----------------------------------------------------------------------------
void HalDsm_SetMaxGlobalPowerCredit(uint32_t maxNum)
{
    rDsm.powerManagerMaximumPowerCreditGlobalCfgDsmPwmMaxPcrGlb = maxNum;
}

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Get Maximum Power Credit Global Configuration

    @return uint32_t                      Maximum Power Credit Global
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetMaxGlobalPowerCredit(void)
{
    return rDsm.powerManagerMaximumPowerCreditGlobalCfgDsmPwmMaxPcrGlb;
}

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Maximum Power Credit Channel Configuration

    @param[in]  channel                   Channel num (0~15)
                maxValue                  The maximum power credit value for channel

    @return     Error_t                   The error code
                                          - cEcInvalidParameter: Invalid channel number
                                          - cEcNoError: the configuration operation succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetMaxPowerCreditPerChannel(uint32_t channel, uint32_t maxValue)
{
    DSM_CHANNEL_CHECK(channel);
    uint32_t baseAddr =(uint32_t)&rDsm.powerManagerMaximumPowerCreditChannel0CfgDsmPwmMaxPcrCh0;
    *((volatile uint32_t*)(baseAddr + channel * sizeof(uint32_t))) = maxValue;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Get Maximum Power Credit Channel Configuration

    @param channel                        Channel num (0~15)
    @return uint32_t                      Channel Maximum Power Credit
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetMaxChannelPowerCredit(uint32_t channel)
{
    DSM_CHANNEL_CHECK(channel);
    uint32_t baseAddr = (uint32_t)&rDsm.powerManagerMaximumPowerCreditChannel0CfgDsmPwmMaxPcrCh0;

    return *((uint32_t *)(baseAddr + channel * sizeof(uint32_t)));
}

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Maximum Power Credit Isolation Set Configuration

    @param[in]  setNum                    The set number (0~63)
                maxValue                  The maximum power credit value for the Isolation Set

    @return     Error_t                   The error code
                                          - cEcInvalidParameter: invalid set number
                                          - cEcNoError: the configuration operation succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetMaxPowerCreditPerIsolation(uint32_t setNum, uint32_t maxValue)
{
    DSM_SETNUM_CHECK(setNum);
    uint32_t baseAddr =(uint32_t)&rDsm.powerManagerMaximumPowerCreditIsolationSet0CfgDsmPwmMaxPcrSet0;
    *((volatile uint32_t*)(baseAddr + setNum * sizeof(uint32_t))) = maxValue;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Get Maximum Power Credit Isolation Set Configuration

    @param setNum                         The set number (0~63)
    @return uint32_t                      Isolation Set Maximum Power Credit
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetMaxIsolationPowerCredit(uint32_t setNum)
{
    DSM_SETNUM_CHECK(setNum);
    uint32_t baseAddr = (uint32_t)&rDsm.powerManagerMaximumPowerCreditIsolationSet0CfgDsmPwmMaxPcrSet0;
    return *((uint32_t *)(baseAddr + setNum * sizeof(uint32_t)));
}

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Maximum Power Credit Configuration.
    The DSM provides 16 DSM_PWM_PCR_* registers for firmware to define the Power Credit, this
    Credit value corresponds to the content of descriptor field Pointer Credit Pointer PC PTR x

    @param[in]  creditId                  The Credit register index (0~15)
                value                     Power Credit value

    @return     Error_t                   The error code
                                          - cEcInvalidParameter: invalid credit index
                                          - cEcNoError: the configuration operation succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ConfigurePowerCredit(uint32_t creditId, uint16_t value)
{
    DSM_CREDITID_CHECK(creditId);
    uint32_t baseAddr =(uint32_t)&rDsm.powerManagerPowerCredit0Cfg[0];
    *((volatile uint32_t*)(baseAddr + (creditId/2) * sizeof(uint32_t))) &= ~(U16_MAX << ((creditId%2) * 16));
    *((volatile uint32_t*)(baseAddr + (creditId/2) * sizeof(uint32_t))) |= (value << ((creditId%2) * 16));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Power Manager - Get Maximum Power Credit Configuration.
    The DSM provides 16 DSM_PWM_PCR_* registers for firmware to define the Power Credit, this
    Credit value corresponds to the content of descriptor field Pointer Credit Pointer PC PTR x

    @param creditId                       The Credit register index (0~15)
    @return uint32_t                      The value of Credit register
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetConfigurePowerCredit(uint32_t creditId)
{
    DSM_CREDITID_CHECK(creditId);
    uint32_t baseAddr = (uint32_t)&rDsm.powerManagerPowerCredit0Cfg;
    uint32_t value = *((uint32_t *)(baseAddr + (creditId / 2) * sizeof(uint32_t)));
    value = (value & (U16_MAX << ((creditId % 2) * 16))) >> ((creditId % 2) * 16);

    return value;
}

//----------------------------------------------------------------------------------
/**
    @brief DSM Power Credit Reset. DSM Power Credit Reset will reset all Power credit
    counters - including the Global counter, Channel counters, and Isolation set counters
    to 0 This is an auto clear register.

    @param[in]  enable                    TRUE: Do reset
                                          FALSE: no reset
    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_PowerCreditReset(bool enable)
{
    rDsm.dsmPowerCreditControl.b.DSM_PWM_CTRL_RST = ((enable) ? 1 : 0);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Power Credit Global Count.

    @param[in] none

    @return    uint32_t                  Power Credit Global Value
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetPowerCreditGlobalValue(void)
{
    return rDsm.powerManagerPowerCreditGlobalCountDsmPwmPcrGlbCnt;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Power Credit Channel Count

    @param[in] channelNum                channel number(0-15)

    @return    uint32_t                  Power Credit Channel Value
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetPowerCreditChannelValue(uint32_t channelNum)
{
    uint32_t* powerCreditChannelCountReg = (uint32_t*)((uint32_t)&rDsm.powerManagerPowerCreditChannel0CountDsmPwmPcrCntCh0 + channelNum * sizeof(uint32_t));
    return *powerCreditChannelCountReg;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Power Credit Isolation Set Count

    @param[in] setNum                    set number(0-63)

    @return    uint32_t                  Power Credit Isolation Set Value
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetPowerCreditIsolationSetValue(uint32_t setNum)
{
    uint32_t* powerCreditIsolationSetCountReg = (uint32_t*)((uint32_t)&rDsm.powerManagerPowerCreditIsolationSet0CountDsmPwmPcrCntSet0 + setNum * sizeof(uint32_t));
    return *powerCreditIsolationSetCountReg;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the base address and size of the queue per queue type, this API
    will access HW register to check if the Pointer Posting feature is enabled,
    so please make sure <HalDsm_EnableQueuePackPointerPosting> is called prior
    to this interface

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  queueType                 Queue Type
    @param[in]  pBuffInfo                 The pointer point to the memory(queue information memory + HW queue)
    @param[in]  buffSize                  Buffer Size = (sizeof(HalFwQueueMgr_t) + HW queue size),
                                          buffer unit size is per Byte

    @return                               error code
                                          - cEcInvalidParameter:the pBuffInfo is NULL
                                          - cEcNoError: No error
                                          - cEcNotAligned: the queueSize shall be entry allign
                                          - cEcHalFctDsmInvalidQueueType: Invalid queue type
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t HalDsm_SetQueueAddrAndSize(DsmSqCqPackId_t packId, DsmQueueType_t queueType, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize)
{
    DSM_POINTER_CHECK_RET_ERR(pBuffInfo);
    Error_t error = cEcNoError;
    //The Unit size is per DW
    //The address must defined in 8-byte boundary
    if (!(TEST_ALIGNED((uint64_t)pBuffInfo, 8) && TEST_U32_ALIGNED(buffSize)))
    {
        return cEcNotAligned;
    }

    switch (queueType)
    {
        case cDsmSqDescripterQueue:
            SetDescQueueAddrAndSize(packId, pBuffInfo, buffSize);
            break;

        case cDsmSqHlbaDataQueue:
            SetHlbaQueueAddrAndSize(packId, pBuffInfo, buffSize);
            break;

        case cDsmSqAuxDataQueue:
            SetAuxDataQueueAddrAndSize(packId, pBuffInfo, buffSize);
            break;

        case cDsmSqEcConfigureQueue:
            SetEcConfigQueueAddrAndSize(packId, pBuffInfo, buffSize);
            break;

        case cDsmCqTrackCompletionQueue:
            SetTrkCmplQueueAddrAndSize(packId, pBuffInfo, buffSize);
            break;

        case cDsmCqAuxDataQueue:
            SetAuxExtractQueueAddrAndSize(packId, pBuffInfo, buffSize);
            break;

        case cDsmCqAdminDataQueue:
            SetAdminDataQueueAddrAndSize(packId, pBuffInfo, buffSize);
            break;

        case cDsmCqNotificationQueue:
            SetNotificationQueueAddrAndSize(packId, pBuffInfo, buffSize);
            break;

        case cDsmCqErrorQueue:
            SetErrorQueueAddrAndSize(packId, pBuffInfo, buffSize);
            break;

        case cDsmAbortReqQueue:
            error = SetAbortReqQueueAddrAndSize((DsmAbortQueueId_t)packId, pBuffInfo, buffSize);
            break;

        case cDsmAbortCmplQueue:
            error = SetAbortCmplQueueAddrAndSize((DsmAbortQueueId_t)packId, pBuffInfo, buffSize);
            break;

        default:
            error = cEcHalFctDsmInvalidQueueType;
            break;
    }
    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the Descriptor queue Weight

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  weight                    the value of Descriptor Fifo Weight to configure

    @return     Error_t                   cEcInvalidParameter: invalid packId number
                                          cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetDescQueueWeight(DsmSqCqPackId_t packId, uint32_t weight)
{
    DSM_PACKID_CHECK(packId);
    if (packId < 8)
    {
        rDsm.sqDescFifo70Weight.all &= ~(0xF << (packId * 4));
        rDsm.sqDescFifo70Weight.all |= GET_BITS(weight, 3, 0) << (packId * 4);
    }
    else
    {
        rDsm.sqDescFifo118Weight.all &= ~(0xF << ((packId - 8) * 4));
        rDsm.sqDescFifo118Weight.all |= GET_BITS(weight, 3, 0) << ((packId - 8) * 4);
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the SQ/ARQ Pack associated CQ/ACQ Pack

    @param[in]  queuePack                 0:SQ, 2:Abort Queue, other:invalid
    @param[in]  sqPackId                  SQ ID:[0-11], ARQ ID:[0-3]
    @param[in]  cqPackId                  CQ ID:[0-11], ACQ ID:[0-3]

    @return     Error_t                   cEcInvalidParameter: invalid packId number
                                          cEcHalFctDsmInvalidPackType:invalid pack Type
                                          cEcNoError: Configuration scceed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetSqPackAssociatedCqPack(DsmQueueCategory_t queuePack, DsmSqCqPackId_t sqPackId, DsmSqCqPackId_t cqPackId)
{
    Error_t error = cEcNoError;

    if(cDsmPackTypeSq == queuePack)
    {
        DSM_PACKID_CHECK(sqPackId);
        DSM_PACKID_CHECK(cqPackId);

        if (sqPackId < 8)
        {
            rDsm.sqDescFifo70AssociatedCqId.all &= ~(0xF << (sqPackId * 4));
            rDsm.sqDescFifo70AssociatedCqId.all |= cqPackId << (sqPackId * 4);
        }
        else
        {
            rDsm.sqDescFifo118AssociatedCqId.all &= ~(0xF << ((sqPackId - 8) * 4));
            rDsm.sqDescFifo118AssociatedCqId.all |= cqPackId << ((sqPackId - 8) * 4);
        }
    }
    else if(cDsmPackTypeArq == queuePack) //abort queue / abort completion queue
    {
        DSM_ABORTQID_CHECK(sqPackId);
        DSM_ABORTQID_CHECK(cqPackId);
        rDsm.abortRequestQueueAssociatedCqId.all &= ~(0x3 << (sqPackId * 2));
        rDsm.abortRequestQueueAssociatedCqId.all |= cqPackId << (sqPackId * 2);
    }
    else
    {
        error = cEcHalFctDsmInvalidPackType;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable Pointer Posting, When the Pointer Posting feature is enabled,
    all the queues that are under the FCT SQ/CQ Pack are equipped with a Queue Header.

    @param[in]  queueCateg                DSM queue type
                                          cDsmPackTypeSq: Enable or Disable pointer posting for all FCT SQ pack and abort request queue.
                                          cDsmPackTypeCq: Enable or Disable pointer posting for all FCT CQ pack and abort completion queue.
    @param[in]  enable                    FALSE: disable
                                          TRUE: enable

    @return                               None
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_EnableQueuePackPointerPosting(DsmQueueCategory_t queueCateg, bool enable)
{
    if (queueCateg >= cDsmPackTypeEnd)
    {
        return cEcInvalidParameter;
    }

    if (queueCateg == cDsmPackTypeSq)
    {
        rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_SQ_PTRP_EN = ((enable) ? 1 : 0);
    }
    else if (queueCateg == cDsmPackTypeCq)
    {
        rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_CQ_PTRP_EN = ((enable) ? 1 : 0);
    }
    else
    {
        return cEcInvalidParameter;
    }

    return cEcNoError;

}

//-----------------------------------------------------------------------------
/**
    @brief DSM support two methods for interaction, one is pointer mode, anther
    one is counter mode, It's FW choise to select which mode for interaction.

    @param[in]  InteractionMode           cDsmInteractionPointer:Pointer mode, cDsmInteractionCounter:Counter mode, other:invalid

    @return     error                     cEcNoError: No error
                                          cEcHalFctDsmInvalidQueueType: Invalid Pack type: cEcHalFctDsmInvalidQueueType
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SelectInteractionMode(DsmInteractionMode_t InteractionMode)
{
    if (InteractionMode >= cDsmInteractionEnd)
    {
        return cEcInvalidParameter;
    }

    rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_ITA_MODE = InteractionMode;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is seting the register reporting mode for FCT CQ track completion
    queue and error queue.

    @param[in]  enable                    Enable or Disable CQ register reporting mode.
                                          true: Track  completion status is reported through registers.
                                          fale: Track completion sttaus is reproted through completion queue

    @return     None
**/
//-----------------------------------------------------------------------------
void HalDsm_EnableCqRegisterReportingMode(bool enable)
{
    rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_RRM_EN = ((enable) ? 1 : 0);
}

//-----------------------------------------------------------------------------
/**
    @brief Set the Entry Threshold and Tick Timer Select for a type of Queue
    to support Pointer Posting feature.
    This configuration are shared among the same type of Queues of all FCT SQ Packs.

    @param[in]  queueType                 Queue type select
    @param[in]  entryThreshold            Entry Threshold Data
    @param[in]  tickSel                   Tick Timer Select

    @return     error                     cEcNoError: No error
                                          cEcHalFctDsmInvalidQueueType: Invalid Pack type: cEcHalFctDsmInvalidQueueType
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetPtrPostEntryThresAndTickSel(DsmQueueType_t queueType, uint32_t entryThreshold, DsmTickTimerSel_t tickSel)
{
    Error_t error = cEcNoError;

    switch (queueType)
    {
        case cDsmSqDescripterQueue:
            rDsm.sqPackThrForTriggeringDescFifoPointerPosting.b.DSM_SQP_PTRP_ETRY_THR_FDES = GET_B15_00(entryThreshold);
            rDsm.sqPackTickTimerSelectForTriggeringPointerPosting.b.DSM_SQP_PTRP_TICK_TIME_SEL_FDES = GET_B03_B00(tickSel);
            break;

        case cDsmSqAuxDataQueue:
            rDsm.sqPackThrForTriggeringAuxliaryDataPointerPosting.b.DSM_SQP_PTRP_ETRY_THR_AUXD = GET_B15_00(entryThreshold);
            rDsm.sqPackTickTimerSelectForTriggeringPointerPosting.b.DSM_SQP_PTRP_TICK_TIME_SEL_AUXD = GET_B03_B00(tickSel);
            break;

        case cDsmSqHlbaDataQueue:
            rDsm.sqPackThrForTriggeringHlbaDataPointerPosting.b.DSM_SQP_PTRP_ETRY_THR_LBAD = GET_B15_00(entryThreshold);
            rDsm.sqPackTickTimerSelectForTriggeringPointerPosting.b.DSM_SQP_PTRP_TICK_TIME_SEL_LBAD = GET_B03_B00(tickSel);
            break;

        case cDsmSqEcConfigureQueue:
            rDsm.sqPackThrForTriggeringEcCfgPointerPosting.b.DSM_SQP_PTRP_ETRY_THR_ECFG = GET_B15_00(entryThreshold);
            rDsm.sqPackTickTimerSelectForTriggeringPointerPosting.b.DSM_SQP_PTRP_TICK_TIME_SEL_ECFG = GET_B03_B00(tickSel);
            break;

        case cDsmCqTrackCompletionQueue:
            rDsm.cqPackThrForTriggeringTrackCompleteFifoPointerPosting.b.DSM_CQP_PTRP_ETRY_THR_TRKC = GET_B15_00(entryThreshold);
            rDsm.cqPackTickTimerSelectForTriggeringPointerPosting.b.DSM_CQP_PTRP_TICK_TIME_SEL_TRKC = GET_B03_B00(tickSel);
            break;

        case cDsmCqErrorQueue:
            rDsm.cqPackThrForTriggeringErrorFifoPointerPosting.b.DSM_CQP_PTRP_ETRY_THR_ERRM = GET_B15_00(entryThreshold);
            rDsm.cqPackTickTimerSelectForTriggeringPointerPosting.b.DSM_CQP_PTRP_TICK_TIME_SEL_ERRM = GET_B03_B00(tickSel);
            break;

        case cDsmCqNotificationQueue:
            rDsm.cqPackThrForTriggeringNotifFifoPointerPosting.b.DSM_CQP_PTRP_ETRY_THR_NOTI = GET_B15_00(entryThreshold);
            rDsm.cqPackTickTimerSelectForTriggeringPointerPosting.b.DSM_CQP_PTRP_TICK_TIME_SEL_NOTI = GET_B03_B00(tickSel);
            break;

        case cDsmCqAuxDataQueue:
            rDsm.cqPackThrForTriggeringAuxExtractFifoPointerPosting.b.DSM_CQP_PTRP_ETRY_THR_AUXD = GET_B15_00(entryThreshold);
            rDsm.cqPackTickTimerSelectForTriggeringPointerPosting.b.DSM_CQP_PTRP_TICK_TIME_SEL_AUXD = GET_B03_B00(tickSel);
            break;

        case cDsmCqAdminDataQueue:
            rDsm.cqPackThrForTriggeringAdminDataFifoPointerPosting.b.DSM_CQP_PTRP_ETRY_THR_ADMD = GET_B15_00(entryThreshold);
            rDsm.cqPackTickTimerSelectForTriggeringPointerPosting.b.DSM_CQP_PTRP_TICK_TIME_SEL_ADMD = GET_B03_B00(tickSel);
            break;

        case cDsmAbortReqQueue:
            rDsm.abortRequestQueuePointerPostingEntryThr.b.DSM_ARQ_PTRP_ETRY_THR = GET_B07_00(entryThreshold);
            rDsm.abortRequestQueuePointerPostingTickTimerSelect.b.DSM_ARQ_PTRP_TICK_TIME_SEL = GET_B03_B00(tickSel);
            break;

        case cDsmAbortCmplQueue:
            rDsm.abortCqPointerPostingEntryThr.b.DSM_ACQ_PTRP_ETRY_THR = GET_B07_00(entryThreshold);
            rDsm.abortCqPointerPostingTickTimerSelect.b.DSM_ACQ_PTRP_TICK_TIME_SEL = GET_B03_B00(tickSel);
            break;

        default:
            error = cEcHalFctDsmInvalidQueueType;
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Increase the Valid Entry Count of the Descriptor queue in SQ pack.

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  value                     Increase the valid entry count with value

    @return     Error_t                   error code
                                          - cEcNoError:No error
                                          - cEcInvalidParameter:Invalid packId
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_IncreaseDescQueueValidEntryCount(DsmSqCqPackId_t packId, uint32_t value)
{
    DSM_PACKID_CHECK_FOR_UT(packId);
    volatile uint32_t* pDescFifoVcntReg = GetRegistersOfSqDescFifoVcnt(packId);
    *pDescFifoVcntReg = value;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the Valid count(entry number) of the Track Completion Queue per CQ pack ID.

    @param[in]  packId                    Pack ID in the range of 0-11

    @return                               error code
                                          - The valid entry count
                                          - DSM_INVALID_VALUE:Invalid packId
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetCqTrkCmplFifoVcnt(DsmSqCqPackId_t packId)
{
    DSM_PACKID_INVALID_CHECK_FOR_UT(packId);

    volatile CqTrkCompleteFifoValidCnt_t* pTrkCmplFifoVcntReg = GetRegistersOfCqTrkCmplFifoVcnt(packId);
    return pTrkCmplFifoVcntReg->b.DSM_CQP_VCNT_TRKC0;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the Valid count(entry number) of the Notification Queue per CQ pack ID.

    @param[in]  packId                    Pack ID in the range of 0-11

    @return                               error code
                                          - The valid entry count
                                          - DSM_INVALID_VALUE:Invalid packId
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetCqNotiFifoVcnt(DsmSqCqPackId_t packId)
{
    DSM_PACKID_INVALID_CHECK_FOR_UT(packId);

    volatile CqNotifFifoValidCnt_t* pNotiFifoVcntReg = GetRegistersOfCqNotificationFifoVcnt(packId);
    return pNotiFifoVcntReg->b.DSM_CQP_VCNT_NOTI0;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the Valid count(entry number) of the Error Queue per CQ pack ID.

    @param[in]  packId                    Pack ID in the range of 0-11

    @return                               error code
                                          - The valid entry count
                                          - DSM_INVALID_VALUE:Invalid packId
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetCqErrorFifoVcnt(DsmSqCqPackId_t packId)
{
    DSM_PACKID_INVALID_CHECK_FOR_UT(packId);

    volatile CqErrorFifoValidCnt_t* pErrorFifoVcntReg = GetRegistersOfCqErrorFifoVcnt(packId);

    return pErrorFifoVcntReg->b.DSM_CQP_VCNT_ERRM0;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Check if the Track Completion Queue interrupt is asserted according to
    the Pack ID.

    @param[in]  packId                    Pack ID in the range of 0-11

    @return     bool                      - TRUE: the Track Completion Queue Interrupt is asserted
                                          - FALSE: no Track Completion Queue Interrupt
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsTrkComplQueueIntr(DsmSqCqPackId_t packId)
{
    return (rDsm.dsmIntrStatusAndMask1.all >> packId) & 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if the Abort Completion Queue interrupt is asserted according to
    the Pack ID.

    @param[in]  packId                    Abort Pack ID in the range of 0-3

    @return     bool                      - TRUE: the Abort Completion Queue Interrupt is asserted
                                          - FALSE: no Abort Completion Queue Interrupt
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsAcqSttIntr(DsmAbortQueueId_t packId)
{
    return ((rDsm.abortCqIntr.b.DSM_ACQ_INTR_STT & BIT(packId)) == 0 ? false : true);
}

//-----------------------------------------------------------------------------
/**
    @brief Check if the Abort Completion Queue AXI write error interrupt is asserted
    according to the Pack ID.

    @param[in]  packId                    Abort Pack ID in the range of 0-3

    @return     bool                      - TRUE: the Abort Completion Queue AXI error Interrupt is asserted
                                          - FALSE: no Abort Completion Queue AXI error Interrupt
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsAcqAxiWriteErrIntr(DsmAbortQueueId_t packId)
{
    return ((rDsm.abortCqIntr.b.DSM_ACQ_INTR_QERR & BIT(packId + 8)) == 0 ? false : true);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Check if the Error Queue interrupt is asserted according to
    the Pack ID.

    @param[in]  packId                    Pack ID in the range of 0-11

    @return     bool                      - TRUE: the Error Queue Interrupt is asserted
                                          - FALSE: no Error Queue Interrupt
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsErrorQueueIntr(DsmSqCqPackId_t packId)
{
    return ((rDsm.dsmIntrStatusAndMask1.all >> 16) & BIT(packId)) ? true : false;
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Check if the Notification Queue interrupt is asserted according to
    the Pack ID.

    @param[in]  packId                    Pack ID in the range of 0-11

    @return     bool                      - TRUE: the Notification Queue Interrupt is asserted
                                          - FALSE: no Notification Queue Interrupt
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsNotiQueueIntr(DsmSqCqPackId_t packId)
{
    return (rDsm.dsmIntrStatusAndMask2.all & BIT(packId)) ? true : false;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the CQ Track Completion Queue interrupt related parameters.
    If firmware have enabled the completion queue interupt feature, then when the the number of valid
    queue entry is larger than or equal fo the entry threshold that is associated to the queue,or When the pulse
    signal that is generated by the Tick Timer is detected and the queue is not empty that will trigger
    HW interrupt, firmware can read this interrupt through DSM_CQP_INTR register.

    @param[in] packId                     Pack ID in the range of 0-11
    @param[in]  queueType                 Primary queue type belongs to CQ pack
    @param[in]  enable                    True: Enable the interrupt, False: Disable the interrupt

    @return                               error code
                                          - cEcNoError:no error
                                          - cEcInvalidParameter:invalid pack id
                                          - cEcHalFctDsmInvalidQueueType:invalid queue type
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetCqInterrupt(DsmSqCqPackId_t packId, DsmQueueType_t queueType, bool enable)
{
    DSM_PACKID_CHECK(packId);
    Error_t error = cEcNoError;

    if (enable)
    {
        switch(queueType)
        {
            case cDsmCqTrackCompletionQueue:
                rDsm.dsmIntrStatusAndMask3.all &= ~(1 << packId); //The lower 16 bits are the masks for Track Completion Queues Interrupt
                break;

            case cDsmCqNotificationQueue:
                rDsm.dsmIntrStatusAndMask4.all &= ~(1 << packId); //The lower 16 bits are the masks for Notification Queues Interrupt
                break;

            case cDsmCqErrorQueue:
                rDsm.dsmIntrStatusAndMask3.all &= ~((1 << packId) << 16); //The higher 16 bits are the masks for Error Queues Interrupt
                break;

            default:
                return cEcHalFctDsmInvalidQueueType;
                break;
        }
    }
    else
    {
        switch(queueType)
        {
            case cDsmCqTrackCompletionQueue:
                rDsm.dsmIntrStatusAndMask3.all |= (1 << packId); //The lower 16 bits are the masks for Track Completion Queues Interrupt
                break;

            case cDsmCqNotificationQueue:
                rDsm.dsmIntrStatusAndMask4.all |= (1 << packId); //The lower 16 bits are the masks for Notification Queues Interrupt
                break;

            case cDsmCqErrorQueue:
                rDsm.dsmIntrStatusAndMask3.all |= ((1 << packId) << 16); //The higher 16 bits are the masks for Error Queues Interrupt
                break;

            default:
                return cEcHalFctDsmInvalidQueueType;
                break;
        }
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the CQ Track Completion Queue interrupt status.

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  queueType                 Primary queue type belongs to CQ pack
    @param[out] pStatus                   Abort completion queue interrupt status
                                          0:interrupt is set
                                          1:interrupt is not set

    @return                               error code
                                          - cEcNoError:no error
                                          - cEcInvalidParameter:invalid pack id
                                          - cEcHalFctDsmInvalidQueueType:invalid queue type
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_GetCqInterruptStatus(DsmSqCqPackId_t packId, DsmQueueType_t queueType, uint32_t *pStatus)
{
    DSM_PACKID_CHECK(packId);
    Error_t error = cEcNoError;

    switch(queueType)
    {
        case cDsmCqTrackCompletionQueue:
            *pStatus = (rDsm.dsmIntrStatusAndMask3.all >>  packId); //The lower 16 bits are the masks for Track Completion Queues Interrupt
            break;

        case cDsmCqNotificationQueue:
            *pStatus = (rDsm.dsmIntrStatusAndMask4.all >>  packId); //The lower 16 bits are the masks for Notification Queues Interrupt
            break;

        case cDsmCqErrorQueue:
            *pStatus = ((rDsm.dsmIntrStatusAndMask3.all >>  packId) >> 16); //The higher 16 bits are the masks for Error Queues Interrupt
            break;

        default:
            error = cEcHalFctDsmInvalidQueueType;
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Every abort completion queue has its associated interrupt and interrupt
    mask. The interrupt can be set by 2 events, the first event occurs when the number
    of valid queue entry is larger than or equal to the Entry Threshold that is
    associated to the queue; the second event occurs when the hardware detects
    a pulse signal (i.e. tick signal) that is generated by a Tick Timer. This API is
    using to configure the abort completion queue interrupt setting.

    @param[in]  acqId                   Abort completion queue ID
    @param[in]  enable                    True: Enable the interrupt, False: Disable the interrupt

    @return                               error code
                                          - cEcNoError:no error
                                          - cEcHalFctDsmInvalidQueueType:invalid queue type

**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetAcqInterrupt(DsmAbortQueueId_t acqId, bool enable)
{
    DSM_ABORTQID_CHECK(acqId);

    if (enable)
    {
        rDsm.abortCqIntrMask.b.DSM_ACQ_INTR_MSK &= ~(1 << acqId);
    }
    else
    {
        rDsm.abortCqIntrMask.b.DSM_ACQ_INTR_MSK |= (1 << acqId);
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the abort completion queue interrupt status

    @param[in]  acqId                     Abort completion queue ID
    @param[out] pStatus                   Abort completion queue interrupt status
                                          0:interrupt is set
                                          1:interrupt is not set

    @return                               error code
                                          - cEcNoError:no error
                                          - cEcHalFctDsmInvalidQueueType:invalid queue type

**/
//-----------------------------------------------------------------------------
Error_t HalDsm_GetAcqInterruptStatus(DsmAbortQueueId_t acqId, uint32_t *pStatus)
{
    DSM_ABORTQID_CHECK(acqId);

    *pStatus = rDsm.abortCqIntrMask.b.DSM_ACQ_INTR_MSK >> acqId;

    return cEcNoError;
}

//----------------------------------------------------------------------------------
/**
    @brief This API is used to configure the entry threshold and tick timer for the completion queue.

    @param[in]  queueType                 Primary queue type belongs to CQ pack
    @param[in]  entryThresh               Entry Threshold value
    @param[in]  tickSel                   Tick Timer Select

    @return                               error code
                                          - cEcNoError:no error
                                          - cEcHalFctDsmInvalidQueueType:invalid queue type
**/
//----------------------------------------------------------------------------------
Error_t HalDsm_SetCqAcqTickSelAndEntryThreshold(DsmQueueType_t queueType, uint32_t entryThresh, DsmTickTimerSel_t tickSel)
{
    DSM_TIMERID_CHECK(tickSel);

    switch(queueType)
        {
            case cDsmCqTrackCompletionQueue:
                rDsm.cqTrackCompleteFifoEntryThr.b.DSM_CQP_INTR_ETRY_THR_TRKC = LOW16(entryThresh);
                rDsm.cqTrackCompleteFifoTickTimerSelect.b.DSM_CQP_INTR_TICK_TIME_SEL_TRKC = GET_B03_B00(tickSel);
                break;

            case cDsmCqNotificationQueue:
                rDsm.cqNotifFifoEntryThr.b.DSM_CQP_INTR_ETRY_THR_NOTI = LOW16(entryThresh);
                rDsm.cqNotifFifoTickTimerSelect.b.DSM_CQP_INTR_TICK_TIME_SEL_NOTI = GET_B03_B00(tickSel);
                break;

            case cDsmCqErrorQueue:
                rDsm.cqErrorFifoEntryThr.b.DSM_CQP_INTR_ETRY_THR_ERRM = LOW16(entryThresh);
                rDsm.cqErrorFifoTickTimerSelect.b.DSM_CQP_INTR_TICK_TIME_SEL_ERRM = GET_B03_B00(tickSel);
                break;

            case cDsmAbortCmplQueue:
                rDsm.abortCqIntrTickTimerSelect.b.DSM_ACQ_INTR_TICK_TIME_SEL = tickSel;
                rDsm.abortCqIntrEntryThr.b.DSM_ACQ_INTR_ETRY_THR = LOW8(entryThresh);
                break;

            default:
                return cEcHalFctDsmInvalidQueueType;
                break;
        }

    return cEcNoError;
}

//----------------------------------------------------------------------------------
/**
    @brief This field is valid only when DSM_AUX_SIZE is not equal to 0. This field provides bit-unit masking
    for bit 31 to 0 during auxiliary data or metadata comparison. When set to 1h, each bit prevents the
    comparison of the corresponding bit between reference data and auxiliary data or metadata. For example,
    bit 31 of Reference data is compared with bit 31 of auxiliary data or metadata, if bit 31 of this field is cleared
    to 0h. This comparison is masked if bit 31 of this field is set to 1h. Similarly, bit 0 comparison is masked by
    setting bit 0 of this field, AUX data sizes can up to 12 bytes, MASK_AUXD_1 is the masking for first dword AUX data
    MASK_AUXD_2 is the masking for second dword AUX data, MASK_AUXD_1 is the masking for third dword AUX data.

    @param[in]  sqAuxDataCmpMask1                 The mask of AUX/META DATA[31:0]
    @param[in]  sqAuxDataCmpMask2                 The mask of AUX/META DATA[63:32]
    @param[in]  sqAuxDataCmpMask3                 The mask of AUX/META DATA[95:64]

    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_SetSqAuxFifoDataCmpMask(uint32_t sqAuxDataCmpMask1, uint32_t sqAuxDataCmpMask2, uint32_t sqAuxDataCmpMask3)
{
    rDsm.sqAuxDataMask1DsmSqpCmpMaskAuxd1 = sqAuxDataCmpMask1;
    rDsm.sqAuxDataMask2DsmSqpCmpMaskAuxd2 = sqAuxDataCmpMask2;
    rDsm.sqAuxDataMask3DsmSqpCmpMaskAuxd3 = sqAuxDataCmpMask3;
}

//----------------------------------------------------------------------------------
/**
    @brief This function is used by upper layer to request buffer from Descriptor queue.

    @param[in]  pBuffInfo                 The pointer point to the buffer(queue information memory + HW queue)
    @param[in]  reqDwCnt                  Requested buffer size, DW Unit

    @return                               - Pointer to the allocated buffer
                                          - NULL, request failed
**/
//----------------------------------------------------------------------------------
MODULE_SECTION_ITCM
ATTR_ALWAYS_INLINE uint32_t* HalDsm_RequestDescQueueBuffer(HalFwQueueMgr_t* pBuffInfo, uint32_t reqDwCnt)
{
    DSM_POINTER_CHECK_RET_NULL(pBuffInfo);
    uint32_t hwRdPtr = (pBuffInfo->sq.enPtrPost ? pBuffInfo->sq.ptrPost0.rdPtr : (*(pBuffInfo->sq.noPtrPost.pHwRdPtr)));
    uint32_t* pEntry = NULL;

    if (pBuffInfo->sq.fwWrPtr >= hwRdPtr) //hwRdPtr can be get from queue header(enable Pointer Posting) or HW register
    {
        uint32_t curToTail =  pBuffInfo->sq.queueSize - pBuffInfo->sq.fwWrPtr;
        if ((reqDwCnt + 2) < curToTail)  //No need to skip
        {
            pEntry = (uint32_t*)(pBuffInfo->sq.fwWrPtr*4 + (uint32_t)pBuffInfo + sizeof(HalFwQueueMgr_t));
            pBuffInfo->sq.fwWrPtr += reqDwCnt;

            return pEntry;
        }
        else if (reqDwCnt < hwRdPtr)
        {
            pBuffInfo->sq.skipCnt = pBuffInfo->sq.queueSize - pBuffInfo->sq.fwWrPtr; //skipCnt: currently it's Byte Unit, HW designer will change it to DW for consistency
            //Fill a skip descriptor
            uint32_t* pSkipDesc = (uint32_t*)(pBuffInfo->sq.fwWrPtr*4 + (uint32_t)pBuffInfo + sizeof(HalFwQueueMgr_t));
            *pSkipDesc++ = 0x0;
            *pSkipDesc = cDsmDescTypeQueueFill;       //[3:0]=7 Queue Fill descriptor
            pBuffInfo->sq.fwWrPtr = reqDwCnt;
            return (uint32_t*)((uint32_t)pBuffInfo + sizeof(HalFwQueueMgr_t));
        }
        else
        {
            return NULL;
        }
    }
    else // fwWrPtr < hwRdPtr
    {
        if (reqDwCnt < (hwRdPtr - pBuffInfo->sq.fwWrPtr))
        {
            pEntry = ((uint32_t*)(pBuffInfo->sq.fwWrPtr*4 + (uint32_t)pBuffInfo + sizeof(HalFwQueueMgr_t)));
            pBuffInfo->sq.fwWrPtr += reqDwCnt;
            return pEntry;
        }
        else
        {
            return NULL;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief This function is used by upper layer to check buffer from Descriptor queue.

    @param pBuffInfo
    @param reqDwCnt
    @return uint32_t
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
ATTR_ALWAYS_INLINE uint32_t HalDsm_CheckDescQueueBuffer(HalFwQueueMgr_t *pBuffInfo, uint32_t reqDwCnt)
{
    DSM_POINTER_CHECK_RET_NULL(pBuffInfo);
    uint32_t hwRdPtr = (pBuffInfo->sq.enPtrPost ? pBuffInfo->sq.ptrPost0.rdPtr : (*(pBuffInfo->sq.noPtrPost.pHwRdPtr)));

    if (pBuffInfo->sq.fwWrPtr >= hwRdPtr) // hwRdPtr can be get from queue header(enable Pointer Posting) or HW register
    {
        uint32_t curToTail = pBuffInfo->sq.queueSize - pBuffInfo->sq.fwWrPtr;
        if ((reqDwCnt + 2) < curToTail) // No need to skip
        {
            return TRUE; // available
        }
        else if (reqDwCnt < hwRdPtr)
        {
            return TRUE; // do QueueFill & update to base addr
        }
        else
        {
            return FALSE;
        }
    }
    else // fwWrPtr < hwRdPtr
    {
        if (reqDwCnt < (hwRdPtr - pBuffInfo->sq.fwWrPtr))
        {
            return TRUE; // available
        }
        else
        {
            return FALSE;
        }
    }
}

//----------------------------------------------------------------------------------
/**
    @brief This function is used by upper layer to push the Data to the Extention Queues in SQ packs
    or the Abort Request queue

    @param[in]  pBuffInfo                 The pointer point to the buffer(queue information memory + HW queue)
    @param[in]  pData                     The pointer point to the Data addr.
    @param[in]  dataDwCnt                 Data size need to be pushed, DW Unit

    @return                               The status of the push operation
                                          - TRUE: operation succeed
                                          - FALSE: operation failed/pBuffInfo is NULL
**/
//----------------------------------------------------------------------------------
MODULE_SECTION_ITCM
ATTR_ALWAYS_INLINE bool HalDsm_PushDataToExtSqOrAbortQueue(HalFwQueueMgr_t* pBuffInfo, const uint32_t* pData, uint32_t dataDwCnt)
{
    DSM_POINTER_CHECK_RET_FALSE(pBuffInfo);

    uint32_t hwRdPtr = (pBuffInfo->sq.enPtrPost ? pBuffInfo->sq.ptrPost0.rdPtr : (*(pBuffInfo->sq.noPtrPost.pHwRdPtr)));
    uint32_t* pCur = (uint32_t*)(pBuffInfo->sq.fwWrPtr * (sizeof(uint32_t)) + (uint32_t)pBuffInfo + sizeof(HalFwQueueMgr_t));

    if (pBuffInfo->sq.fwWrPtr >= hwRdPtr)
    {
        uint32_t curToTail =  pBuffInfo->sq.queueSize - (pBuffInfo->sq.fwWrPtr);
        if (curToTail + hwRdPtr > dataDwCnt)
        {
            if (dataDwCnt <= curToTail)
            {
                Mrvl_MemCopyU32(pCur, pData, dataDwCnt);
                if (dataDwCnt == curToTail)
                {
                    pBuffInfo->sq.fwWrPtr = 0;
                }
                else
                {
                    pBuffInfo->sq.fwWrPtr += dataDwCnt;
                }
            }
            else
            {
                Mrvl_MemCopyU32(pCur, pData, curToTail);
                pCur = (uint32_t*)((uint32_t)pBuffInfo + sizeof(HalFwQueueMgr_t));
                pData += curToTail;
                Mrvl_MemCopyU32(pCur, pData, (dataDwCnt - curToTail));
                pBuffInfo->sq.fwWrPtr = dataDwCnt - curToTail;
            }
            return TRUE;
        }
        else
        {
            return FALSE;
        }
    }
    else //fwWrPtr < hwRdPtr
    {
        if (dataDwCnt < (hwRdPtr - pBuffInfo->sq.fwWrPtr))
        {
            Mrvl_MemCopyU32(pCur, pData, dataDwCnt);
            pBuffInfo->sq.fwWrPtr += dataDwCnt;
            return TRUE;
        }
        else
        {
            return FALSE;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Access the following abort bitmap memory: immediate Abort Bitmap (IABM), Pending Abort Bitmap (PABM),
    and Selective Abort Bitmap (SABM). All the bitmaps are 32-bit wide and each bitmap has 2 different regions
    in DSM register space which are read/write-one-set region and read/write-one-clear region. This API accesses
    these regions by using different access type (Set/Get/Clear). Each bit from LSB in abort bitmap data indidates
    the corresponding channel from channel 0 to channel 15.

    @param[in]  abortBitmapType           The abort bitmap type:
                                          - 0:cDsmImmediateAbortBitmap
                                          - 1:cDsmPendingAbortBitmap
                                          - 2:cDsmSelectiveAbortBitmap
    @param[in]  chBitMap                  The abort bitmap data,and the data means which channel to be operated
    @param[in]  accType                   Set or Clear the chBitMap

    @return     Error_t                   - cEcInvalidParameter: the parameter type is incorrect
                                          - cEcOutOfRange
                                          - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_AccessAbortBitmapPerCh(DsmChBasedAbortBitmapType_t abortBitmapType, DsmAbortBitmapChSelect_t chBitMap, DsmAbortBitmapAccType_t accType)
{
    uint32_t error = cEcNoError;

    switch(abortBitmapType)
    {
        case cDsmImmediateAbortBitmap:
            if (accType == cDsmAbortBitmapSet)
            {
                rDsm.immediateAbortBitmapWriteOneSet.b.DSM_ABTM_ABM_W1S_IABM = chBitMap.field.CH_ENABLE;
            }
            else if (accType == cDsmAbortBitmapClear)
            {
                rDsm.immediateAbortBitmapWriteOneClear.b.DSM_ABTM_ABM_W1C_IABM = chBitMap.field.CH_ENABLE;
            }
            else
            {
                error = cEcOutOfRange;
            }
            break;

        case cDsmPendingAbortBitmap:
            if (accType == cDsmAbortBitmapSet)
            {
                rDsm.pendingAbortBitmapWriteOneSet.b.DSM_ABTM_ABM_W1S_PABM = chBitMap.field.CH_ENABLE;
            }
            else if (accType == cDsmAbortBitmapClear)
            {
                rDsm.pendingAbortBitmapWriteOneClear.b.DSM_ABTM_ABM_W1C_PABM = chBitMap.field.CH_ENABLE;
            }
            else
            {
                error = cEcOutOfRange;
            }
            break;

        case cDsmSelectiveAbortBitmap:
            if (accType == cDsmAbortBitmapSet)
            {
                rDsm.selectiveAbortBitmapWriteOneSet.b.DSM_ABTM_ABM_W1S_SABM = chBitMap.field.CH_ENABLE;
            }
            else if (accType == cDsmAbortBitmapClear)
            {
                rDsm.selectiveAbortBitmapWriteOneClear.b.DSM_ABTM_ABM_W1C_SABM = chBitMap.field.CH_ENABLE;
            }
            else
            {
                error = cEcOutOfRange;
            }
            break;

        default:
            error = cEcInvalidParameter;
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Access the following abort bitmap memory: LUN Abort Bitmap (LABM) and Program Abort Bitmap (PABM).
    All the bitmaps are 64-bit wide and each bitmap has 2 different regions in DSM register space which are
    read/write-one-set region and read/write-one-clear region. This API accesses these regions by using
    different access type (Set/Get/Clear). Each bit from LSB in abort bitmap data indidates the corresponding
    lun in Nandflash from lun 0 to lun 63.

    @param[in]  abortBitmapType           The abort bitmap type:
                                          - 0h:cDsmLunAbortBitmap
                                          - 1h:cDsmProgramAbortBitmap
    @param[in]  channel                   The channel id (0-15)
    @param[in]  lunBitMap                 The abort bitmap data,and the data means which lun to be operated
    @param[in]  accType                   Set or Clear the chBitMap

    @return     Error_t                   - cEcInvalidParameter: the parameter type is incorrect
                                          - cEcOutOfRange
                                          - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_AccessAbortBitmapPerLun(DsmLunBasedAbortBitmapType_t abortBitmapType, uint32_t channel, DsmAbortBitmapLunSeclect_t lunBitMap, DsmAbortBitmapAccType_t accType)
{
    uint32_t error = cEcNoError;
    volatile DsmAbortBitmapLunProg_t *pAbortBitMapReg = NULL;
    DSM_CHANNEL_CHECK(channel);

    switch(abortBitmapType)
    {
        case cDsmLunAbortBitmap:
            if (accType == cDsmAbortBitmapSet)
            {
                pAbortBitMapReg = GetRegistersOfAbmLunRw1SPtr(channel);
                pAbortBitMapReg->abortBitmap310Ch0 = GET_B31_00(lunBitMap.LUN_ENABLE);
                pAbortBitMapReg->abortBitmap6332Ch0 = GET_B63_32(lunBitMap.LUN_ENABLE);
            }
            else if (accType == cDsmAbortBitmapClear)
            {
                pAbortBitMapReg = GetRegistersOfAbmLunRw1CPtr(channel);
                pAbortBitMapReg->abortBitmap310Ch0 = GET_B31_00(lunBitMap.LUN_ENABLE);
                pAbortBitMapReg->abortBitmap6332Ch0 = GET_B63_32(lunBitMap.LUN_ENABLE);
            }
            else
            {
                error = cEcOutOfRange;
            }
            break;

        case cDsmProgramAbortBitmap:
            if (accType == cDsmAbortBitmapSet)
            {
                pAbortBitMapReg = GetRegistersOfAbmProgRw1SPtr(channel);
                pAbortBitMapReg->abortBitmap310Ch0 = GET_B31_00(lunBitMap.LUN_ENABLE);
                pAbortBitMapReg->abortBitmap6332Ch0 = GET_B63_32(lunBitMap.LUN_ENABLE);
            }
            else if (accType == cDsmAbortBitmapClear)
            {
                pAbortBitMapReg = GetRegistersOfAbmProgRw1CPtr(channel);
                pAbortBitMapReg->abortBitmap310Ch0 = GET_B31_00(lunBitMap.LUN_ENABLE);
                pAbortBitMapReg->abortBitmap6332Ch0 = GET_B63_32(lunBitMap.LUN_ENABLE);
            }
            else
            {
                error = cEcOutOfRange;
            }
            break;

        default:
            error = cEcInvalidParameter;
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Update the Write pointer of the Extention Queue belongs to SQ pack or ARQ(Abort Request Queue)

    @param[in]  pBuffInfo                 The pointer point to the buffer(queue information memory + HW queue)
    @param[in]  dwCount                   Double-Word count

    @return     error                     - cEcInvalidParameter:the pBuffInfo is NULL
                                          - cEcInvalidParameter: the input dwCount of the buffer is larger than requested
                                          - cEcIllegalRequest: The current request is illegal
                                          - cEcNoError: Update operation succeed
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
ATTR_ALWAYS_INLINE Error_t HalDsm_UpdateExtSqWrPtr(HalFwQueueMgr_t* pBuffInfo, uint32_t dwCount)
{
    DSM_POINTER_CHECK_RET_ERR(pBuffInfo);
    HalCpu_InsertDataMemoryBarrier();

    if (pBuffInfo->sq.fwWrPtr > pBuffInfo->sq.hwWrPtr)
    {
        if (dwCount <= (pBuffInfo->sq.fwWrPtr - pBuffInfo->sq.hwWrPtr)) //to make sure: the updated dwCount of the pointer <= reqDwCnt(requested in SQ)
        {
            pBuffInfo->sq.hwWrPtr += dwCount;
            *(pBuffInfo->sq.pHwWrPtr) = pBuffInfo->sq.hwWrPtr;
            return cEcNoError;
        }
        else
        {
            return cEcInvalidParameter;
        }
    }
    else if (pBuffInfo->sq.fwWrPtr < pBuffInfo->sq.hwWrPtr)
    {
        uint32_t targetWrPtr = pBuffInfo->sq.hwWrPtr + dwCount;
        if (targetWrPtr <= (pBuffInfo->sq.queueSize + pBuffInfo->sq.fwWrPtr)) //to make sure: the updated dwCount of the pointer <= reqDwCnt(requested in SQ)
        {
            if (targetWrPtr < pBuffInfo->sq.queueSize) //HW Write pointer: NO wrap around
            {
                pBuffInfo->sq.hwWrPtr += dwCount;
            }
            else //HW Write pointer: Hit wrap around
            {
                if (targetWrPtr >= pBuffInfo->sq.queueSize)
                {
                    pBuffInfo->sq.hwWrPtr = targetWrPtr - pBuffInfo->sq.queueSize;
                }
                else
                {
                    pBuffInfo->sq.hwWrPtr = targetWrPtr;
                }
            }
            *(pBuffInfo->sq.pHwWrPtr) = pBuffInfo->sq.hwWrPtr;
            return cEcNoError;
        }
        else
        {
            return cEcInvalidParameter;
        }
    }
    else
    {
        return cEcIllegalRequest;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Update the Write pointer of the Descriptor Queue

    @param[in]  pBuffInfo                 The pointer point to the buffer(queue information memory + HW queue)
    @param[in]  dwCount                   Double-Word count

    @return                               - cEcInvalidParameter:the pBuffInfo is NULL
                                          - cEcInvalidParameter: the input dwCount of the buffer is larger than requested
                                          - cEcIllegalRequest: The current request is illegal
                                          - cEcNoError: Update operation succeed
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
Error_t HalDsm_UpdateDescQueueWrPtr(HalFwQueueMgr_t* pBuffInfo, uint32_t dwCount)
{
    DSM_POINTER_CHECK_RET_ERR(pBuffInfo);
    HalCpu_InsertDataMemoryBarrier();

    if (pBuffInfo->sq.fwWrPtr > pBuffInfo->sq.hwWrPtr)
    {
        if (dwCount <= (pBuffInfo->sq.fwWrPtr - pBuffInfo->sq.hwWrPtr)) //to make sure: the updated dwCount of the pointer <= reqDwCnt(requested in SQ)
        {
            pBuffInfo->sq.hwWrPtr += dwCount;
            *(pBuffInfo->sq.pHwWrPtr) = pBuffInfo->sq.hwWrPtr;
            return cEcNoError;
        }
        else
        {
            return cEcInvalidParameter;
        }
    }
    else if (pBuffInfo->sq.fwWrPtr < pBuffInfo->sq.hwWrPtr)
    {
        uint32_t targetWrPtr = pBuffInfo->sq.hwWrPtr + dwCount + pBuffInfo->sq.skipCnt;
        if (targetWrPtr <= (pBuffInfo->sq.queueSize + pBuffInfo->sq.fwWrPtr)) //to make sure: the updated dwCount of the pointer <= reqDwCnt(requested in SQ)
        {
            if (targetWrPtr < pBuffInfo->sq.queueSize) //HW Write pointer: NO wrap around
            {
                pBuffInfo->sq.hwWrPtr += dwCount;
            }
            else //HW Write pointer: Hit wrap around
            {
                if (targetWrPtr >= pBuffInfo->sq.queueSize)
                {
                    pBuffInfo->sq.hwWrPtr = targetWrPtr - pBuffInfo->sq.queueSize;
                }
                else
                {
                    pBuffInfo->sq.hwWrPtr = targetWrPtr;
                }
                pBuffInfo->sq.skipCnt = 0; //the Skipped DW count is consumed, clear it for next round usage
            }
            *(pBuffInfo->sq.pHwWrPtr) = pBuffInfo->sq.hwWrPtr;
            return cEcNoError;
        }
        else
        {
            return cEcInvalidParameter;
        }
    }
    else
    {
        return cEcIllegalRequest;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Update current read pointer of the Queue belongs to CQ Pack or ACQ(Abort Completion Queue)

    @param[in]  pBuffInfo                 The pointer point to the buffer(queue information memory + HW queue)
    @param[in]  dwCount                   Double-Word count

    @return                               - cEcInvalidParameter:the pBuffInfo is NULL
                                          - cEcInvalidParameter: the input dwCount of the buffer is larger than popped
                                          - cEcIllegalRequest: The current request is illegal
                                          - cEcNoError: Update operation succeed
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
Error_t HalDsm_UpdateCqRdPtr(HalFwQueueMgr_t* pBuffInfo, uint32_t dwCount)
{
    DSM_POINTER_CHECK_RET_ERR(pBuffInfo);
    if (pBuffInfo->cq.fwRdPtr > pBuffInfo->cq.hwRdPtr)
    {
        if (dwCount <= (pBuffInfo->cq.fwRdPtr - pBuffInfo->cq.hwRdPtr)) //to make sure: the updated dwCount of the pointer <= popDwCnt(Popped from CQ)
        {
            pBuffInfo->cq.hwRdPtr += dwCount;
            *(pBuffInfo->cq.pHwRdPtr) = pBuffInfo->cq.hwRdPtr;
            return cEcNoError;
        }
        else
        {
            return cEcInvalidParameter;
        }
    }
    else if (pBuffInfo->cq.fwRdPtr < pBuffInfo->cq.hwRdPtr)
    {
        uint32_t targetRdPtr = pBuffInfo->cq.hwRdPtr + dwCount;
        if (targetRdPtr <= (pBuffInfo->cq.queueSize + pBuffInfo->cq.fwRdPtr)) //to make sure: the updated dwCount of the pointer <= popDwCnt(Popped from CQ)
        {
            if (targetRdPtr >= pBuffInfo->cq.queueSize)
            {
                pBuffInfo->cq.hwRdPtr = targetRdPtr - pBuffInfo->cq.queueSize;
            }
            else
            {
                pBuffInfo->cq.hwRdPtr = targetRdPtr;
            }

            *(pBuffInfo->cq.pHwRdPtr) = pBuffInfo->cq.hwRdPtr;
            return cEcNoError;
        }
        else
        {
            return cEcInvalidParameter;
        }
    }
    else
    {
        return cEcIllegalRequest;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to config track ID's range and the max number of
    descriptors for each track.

    @param[in]  trkDescType              Configure the Descritpor and track length
                                         - 0: 2048 tracks, 4 descriptors
                                         - 1: 1024 tracks, 8 descriptors
                                         - 2: 512 tracks, 16 descriptors
                                         - 3: 256 tracks, 32 descriptors
                                         - 4: 128 tracks, 64 descriptors
                                         - 5: 64 tracks, 128 descriptors
                                         - 6: 32 tracks, 256 descriptors
                                         - 7: 8 tracks, 1024 descriptors

    @return                              None
**/
//-----------------------------------------------------------------------------
void HalDsm_SetTrkAndDescNum(DsmTrkNumVsDescNum_t trkDescType)
{
    rDsm.dsmCfg.b.DSM_FDES_TRK_ID_LEN = trkDescType;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to get track ID's range and the max number of
    descriptors for each track.

    @param[in]                          None

    @return                             current track id length
**/
//-----------------------------------------------------------------------------
DsmTrkNumVsDescNum_t HalDsm_GetTrkAndDescNum()
{
    return rDsm.dsmCfg.b.DSM_FDES_TRK_ID_LEN;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to config raw scrambler seed generation format

    @param[in]  rssGenFmt                Configure the raw scrambler seed generation format
                                         For B0   - cRssGenFmtRa:                     {Row Address[31:0]
                                                  - cRssGenFmtPartialRaPlss:          {Row Address[29:0], PLSS[1:0]}
                                                  - cRssGenFmtRaAussIdx:              {Row Address[31-n:0], AUSS IDX[n-1:0]}
                                                  - cRssGenFmtPartialRaPlssAussIdx:   {Row Address[29-n:0], PLSS[1:0], AUSS IDX[n-1:0]}
                                                  - cRssGenFmtWholeRaPlss:            {Row Address[31:0], PLSS[1:0]}
                                                  - cRssGenFmtPartialRaPlssAussIdx1:  {RA[31-n:0] + PLSS[1:0], AUSS IDX[n-1:0]}
    @param[in]  aussIdxLen               Configure the raw scrambler seed generation auss idx length
                                         - cAussIdxLen1bit: Reserve 1 bit for AUSS IDX
                                         - cAussIdxLen2bit: Reserve 2 bits for AUSS IDX
                                         - cAussIdxLen3bit: Reserve 3 bits for AUSS IDX
                                         - cAussIdxLen4bit: Reserve 4 bits for AUSS IDX (Reset Value)

    @return                             cEcInvalidParameter
                                        cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetRawScramblerSeedGenerationFormat(DsmRssGenFmt_t rssGenFmt, DsmRssGenAussIdxLen_t aussIdxLen)
{
    Error_t error = cEcNoError;

    if ((rssGenFmt >= cRssGenFmtRaEnd)||(aussIdxLen >= cAussIdxLenEnd))
    {
        return cEcInvalidParameter;
    }

    switch (rssGenFmt)
    {
    case cRssGenFmtRa:
        rDsm.dsmCfg.b.DSM_FDES_RSS_GEN_CFG_FMT = 0;
        break;
    case cRssGenFmtPartialRaPlss:
        rDsm.dsmCfg.b.DSM_FDES_RSS_GEN_CFG_FMT = 2;
        break;
    case cRssGenFmtRaAussIdx:
        rDsm.dsmCfg.b.DSM_FDES_RSS_GEN_CFG_FMT = 4;
        break;
    case cRssGenFmtPartialRaPlssAussIdx:
        rDsm.dsmCfg.b.DSM_FDES_RSS_GEN_CFG_FMT = 6;
        break;
    case cRssGenFmtWholeRaPlss:
        rDsm.dsmCfg.b.DSM_FDES_RSS_GEN_CFG_FMT = 1;
        break;
    case cRssGenFmtPartialRaPlssAussIdx1:
        rDsm.dsmCfg.b.DSM_FDES_RSS_GEN_CFG_FMT = 3;
        break;
    default:
        error = cEcInvalidParameter;
        break;
    }

    rDsm.dsmCfg.b.DSM_FDES_RSS_GEN_CFG_AUSS_IDX_LEN = aussIdxLen;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief This function is used to check whether there is new entry in the track completion
    queue through checking the phase bit, if yes retrun the new entry address to the upper layer,
    otherwise, return null.

    @param[in]  pBuffInfo                   The pointer point to the buffer(queue header information + queue memory)
    @param[in]  dwCount                     DW count to pop, typically (entry size / 4)

    @return                                 The pointer point to the new entry in current completion queue
                                            - NULL: There is no new entry in current completion queue/ input pBuffInfo is null
                                            - Other: There is new netry in current completion queue
**/
//-----------------------------------------------------------------------------
ITCM_CODE
ATTR_ALWAYS_INLINE void* HalDsm_PeekCqEntryUsePhaseBit(HalFwQueueMgr_t* pBuffInfo, uint32_t dwCount)
{
    DSM_POINTER_CHECK_RET_NULL(pBuffInfo);
    uint32_t *pCurEntry = (uint32_t*)((uint32_t)(pBuffInfo) + sizeof(HalFwQueueMgr_t) + (pBuffInfo->cq.fwRdPtr * sizeof(uint32_t)));

    if (GET_BIT(*pCurEntry, DSM_CQ_PHASE_BIT_POS) == pBuffInfo->cq.fwPhaseTag)
    {
        return pCurEntry;
    }
    return NULL;
}

//-----------------------------------------------------------------------------
/**
    @brief This function is used to check whether there is new entry in the track completion
    queue through checking the phase bit, if yes retrun the new entry address to the upper layer,
    otherwise, return null.

    @param[in]  pBuffInfo                   The pointer point to the buffer(queue header information + queue memory)
    @param[in]  dwCount                     DW count to pop, typically (entry size / 4)

    @return                                 The pointer point to the new entry in current completion queue
                                            - NULL: There is no new entry in current completion queue/ input pBuffInfo is null
                                            - Other: There is new netry in current completion queue
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
ATTR_ALWAYS_INLINE void* HalDsm_PopCqEntryUsePhaseBit(HalFwQueueMgr_t* pBuffInfo, uint32_t dwCount)
{
    DSM_POINTER_CHECK_RET_NULL(pBuffInfo);
    volatile uint32_t *pCurEntry = (volatile uint32_t*)((uint32_t)(pBuffInfo) + sizeof(HalFwQueueMgr_t) + (pBuffInfo->cq.fwRdPtr * sizeof(uint32_t)));

    if (GET_BIT(*pCurEntry, DSM_CQ_PHASE_BIT_POS) == pBuffInfo->cq.fwPhaseTag)
    {
        if ((pBuffInfo->cq.fwRdPtr + dwCount) >= pBuffInfo->cq.queueSize)
        {
            pBuffInfo->cq.fwRdPtr = (pBuffInfo->cq.fwRdPtr + dwCount) - pBuffInfo->cq.queueSize;
            pBuffInfo->cq.fwPhaseTag = ~(pBuffInfo->cq.fwPhaseTag);
        }
        else
        {
            pBuffInfo->cq.fwRdPtr = (pBuffInfo->cq.fwRdPtr + dwCount);
        }

        return (void*)pCurEntry;
    }

    return NULL;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the extension SQ current availiable buffer size.

    @param[in]  pBuffInfo              The pointer point to the buffer(queue information memory + HW queue)

    @return                            0xFFFFFFFF:input pointer is null
                                       others:The available Size,DW Unit
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
ATTR_ALWAYS_INLINE uint32_t HalDsm_GetExtSqAvailableSize(HalFwQueueMgr_t const *pBuffInfo)
{
    DSM_POINTER_CHECK_RET_INVALID(pBuffInfo);
    uint32_t hwRdPtr = (pBuffInfo->sq.enPtrPost ? pBuffInfo->sq.ptrPost0.rdPtr : (*(pBuffInfo->sq.noPtrPost.pHwRdPtr)));
    uint32_t availableSize = 0;

    if (pBuffInfo->sq.fwWrPtr >= hwRdPtr)
    {
        uint32_t curToTail =  pBuffInfo->sq.queueSize - (pBuffInfo->sq.fwWrPtr);
        availableSize = curToTail + hwRdPtr;
    }
    else
    {
        availableSize = hwRdPtr - pBuffInfo->sq.fwWrPtr;
    }

    return availableSize - 1;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for get the CQ current new entry size to be popped by firmware.

    @param[in]  pBuffInfo              The pointer point to the buffer(queue information memory + HW queue)

    @return                            0xFFFFFFFF:input pointer is null
                                       others:The available Size,DW Unit
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetCqAvailableSize(HalFwQueueMgr_t const* pBuffInfo)
{
    DSM_POINTER_CHECK_RET_INVALID(pBuffInfo);
    uint32_t hwWrtr = (pBuffInfo->cq.enPtrPost ? pBuffInfo->cq.ptrPost0.wrPtr : (*(pBuffInfo->cq.noPtrPost.pHwWrPtr)));
    uint32_t availableSize = 0;

    if (pBuffInfo->cq.fwRdPtr <= hwWrtr)
    {
        availableSize = hwWrtr - pBuffInfo->cq.fwRdPtr;
    }
    else if (pBuffInfo->cq.fwRdPtr > hwWrtr)
    {
        availableSize = (pBuffInfo->cq.queueSize - pBuffInfo->cq.fwRdPtr) + hwWrtr;
    }
    return availableSize;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the DSM inforamtion.

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @param[in] dumpFlag         Each Bit of this value stands for:
                                BIT(0): Dump REG info
                                BIT(1): Dump Bus monitor info
                                BIT(2): Dump Sq info
                                BIT(3): Dump Cq info
                                BIT(4): Dump Arq info
                                BIT(5): Dump Acq info
                                BIT(6): Dump Abort Request Queue Lut
                                BIT(7): Dump Aim info
                                BIT(8): Dump AimLut info
                                BIT(9): Dump Adtt info
                                BIT(10): Dump Sdtt info
                                BIT(11): Dump Aim Ect Lut
                                BIT(12): Dump Raid Buff Ctrl Table
                                BIT(13): Dump Skipped Fifo Stats Mem
                                BIT(14): Dump Skipped Descriptor Lut
                                BIT(15): Dump Skipped Descriptor Mem

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalDsm_DumpInfo(FctPrintf_t printf, uint32_t dumpFlag)
{
    DsmDumpType_t dumpType = cDsmDumpReg;
    for(uint32_t i = 0; i < DSM_DUMP_TYPE_NUM; i++)
    {
        dumpType = (DsmDumpType_t)(dumpFlag&BIT(i));
        switch (dumpType)
        {
            case cDsmDumpReg:
                DsmDumpRegInfo(printf);
                break;
            case cDsmDumpBusMonitor:
                DsmDumpBusMonitorInfo(printf);
                break;
            case cDsmDumpSq:
                DsmDumpSqMemInfo(printf);
                break;
            case cDsmDumpCq:
                DsmDumpCqMemInfo(printf);
                break;
            case cDsmDumpArq:
                DsmDumpArqMemInfo(printf);
                break;
            case cDsmDumpAcq:
                DsmDumpAcqMemInfo(printf);
                break;
            case cDsmDumpArqLut:
                DsmDumpArqLutInfo(printf);
                break;
            case cDsmDumpAimMem:
                DsmDumpAimMemInfo(printf);
                break;
            case cDsmDumpAimLut:
                DsmDumpAimLutInfo(printf);
                break;
            case cDsmDumpAdtt:
                DsmDumpAdttInfo(printf);
                break;
            case cDsmDumpSdtt:
                DsmDumpSdttInfo(printf);
                break;
            case cDsmDumpAimEctLut:
                DsmDumpAimEctLutInfo(printf);
                break;
            case cDsmDumpRaidBuffCtrlTable:
                DsmDumpRaidBuffCtrlTableInfo(printf);
                break;
            case cDsmDumpSkippedFifoStatsMem:
                DsmDumpSkippedFifoStatsMemInfo(printf);
                break;
            case cDsmDumpSkippedDescriptorLut:
                DsmDumpSkippedDescriptorLutInfo(printf);
                break;
            case cDsmDumpSkippedDescriptorMem:
                DsmDumpSkippedDescriptorMemInfo(printf);
                break;
            default:
                break;
        }
    }
}
//-----------------------------------------------------------------------------
/**
    @brief dump the DSM reg inforamtion.

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpRegInfo(FctPrintf_t printf)
{
    printf("##:: [DSM REG] ::##\n");
    printf("Address 0x%X - 0x%X\n", (uint32_t)&rDsm, (uint32_t)&rDsm + sizeof(rDsm));
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x0),  (uint32_t)&rDsm + 0xC);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x14), (uint32_t)&rDsm + 0x14);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1C), (uint32_t)&rDsm + 0x54);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x60), (uint32_t)&rDsm + 0x60);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x70), (uint32_t)&rDsm + 0x88);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x90), (uint32_t)&rDsm + 0x90);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x100),(uint32_t)&rDsm + 0x104);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x110),(uint32_t)&rDsm + 0x26C);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x300),(uint32_t)&rDsm + 0x428);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x4A0),(uint32_t)&rDsm + 0x5BC);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x620),(uint32_t)&rDsm + 0x73C);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x760),(uint32_t)&rDsm + 0x770);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x7F0),(uint32_t)&rDsm + 0x7F4);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x800),(uint32_t)&rDsm + 0x8EC);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x920),(uint32_t)&rDsm + 0x97C);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0xA00),(uint32_t)&rDsm + 0xAEC);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0xB20),(uint32_t)&rDsm + 0xB7C);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0xC00),(uint32_t)&rDsm + 0xCEC);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0xD20),(uint32_t)&rDsm + 0xD7C);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0xE00),(uint32_t)&rDsm + 0x103C);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1100),(uint32_t)&rDsm + 0x1108);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1118),(uint32_t)&rDsm + 0x1120);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1130),(uint32_t)&rDsm + 0x1140);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1150),(uint32_t)&rDsm + 0x1150);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1160),(uint32_t)&rDsm + 0x1160);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1400),(uint32_t)&rDsm + 0x1418);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x19FC),(uint32_t)&rDsm + 0x1A08);
    // HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1A10),(uint32_t)&rDsm + 0x1A20);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1A40),(uint32_t)&rDsm + 0x1A44);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1A50),(uint32_t)&rDsm + 0x1A54);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1A5C),(uint32_t)&rDsm + 0x1A64);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1A6C),(uint32_t)&rDsm + 0x1A74);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1AB0),(uint32_t)&rDsm + 0x1C10);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1C1C),(uint32_t)&rDsm + 0x1C74);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1C7C),(uint32_t)&rDsm + 0x1CEC);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1E00),(uint32_t)&rDsm + 0x1E00);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1E84),(uint32_t)&rDsm + 0x1E8C);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1F04),(uint32_t)&rDsm + 0x1F0C);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1F60),(uint32_t)&rDsm + 0x1F68);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1F74),(uint32_t)&rDsm + 0x1F74);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1F84),(uint32_t)&rDsm + 0x1FC4);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x1FE8),(uint32_t)&rDsm + 0x1FEC);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x2020),(uint32_t)&rDsm + 0x2068);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x2070),(uint32_t)&rDsm + 0x2074);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x2080),(uint32_t)&rDsm + 0x2098);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x2120),(uint32_t)&rDsm + 0x221C);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x22E0),(uint32_t)&rDsm + 0x23DC);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x23F0),(uint32_t)&rDsm + 0x23F4);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x2400),(uint32_t)&rDsm + 0x240C);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x2420),(uint32_t)&rDsm + 0x242C);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x2490),(uint32_t)&rDsm + 0x24D4);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x2500),(uint32_t)&rDsm + 0x250C);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x2600),(uint32_t)&rDsm + 0x2710);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x2800),(uint32_t)&rDsm + 0x2804);
    HalFct_DumpRegU32(printf,((uint32_t)&rDsm + 0x2810),(uint32_t)&rDsm + 0x294C);
}
//-----------------------------------------------------------------------------
/**
    @brief dump the DSM SQ memory inforamtion.

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpSqMemInfo(FctPrintf_t printf)
{
    for (uint32_t packId = 0; packId < 12; packId++)
    {
        printf("##:: [SQ PACK ID: 0x%x] ::## \n", packId);

        volatile DsmSqDescFifoAddr_t* pDescFifoAddrReg = GetRegistersOfSqDescFifoAddr(packId);
        volatile DsmSqDescFifoSize_t* pDescFifoSizeReg = GetRegistersOfSqDescFifoSize(packId);
        if(pDescFifoAddrReg->DSM_SQP_BADDR_FDES != 0)
        {
            printf("Desc Queue start addr: 0x%x  size: 0x%x \n", pDescFifoAddrReg->DSM_SQP_BADDR_FDES,(pDescFifoSizeReg->DSM_SQP_SIZE_FDES + 1) * sizeof(uint32_t));
            HalFct_DumpMemU32(printf,pDescFifoAddrReg->DSM_SQP_BADDR_FDES, (pDescFifoSizeReg->DSM_SQP_SIZE_FDES + 1) * sizeof(uint32_t));
        }
        else
        {
            printf("Desc Queue empty \n");
        }

        volatile DsmSqHlbaFifoAddr_t* pHlbaCmpFifoAddrReg = GetRegistersOfSqHlbaFifoAddr(packId);
        volatile DsmSqHlbaFifoSize_t* pHlbaCmpFifoSizeReg = GetRegistersOfSqHlbaFifoSize(packId);
        if(pHlbaCmpFifoAddrReg->DSM_SQP_BADDR_LBAD != 0)
        {
            printf("Hlba Queue start addr: 0x%x  size: 0x%x \n", pHlbaCmpFifoAddrReg->DSM_SQP_BADDR_LBAD,(pHlbaCmpFifoSizeReg->DSM_SQP_SIZE_LBAD + 1) * sizeof(uint32_t));
            HalFct_DumpMemU32(printf,pHlbaCmpFifoAddrReg->DSM_SQP_BADDR_LBAD, (pHlbaCmpFifoSizeReg->DSM_SQP_SIZE_LBAD + 1) * sizeof(uint32_t));
        }
        else
        {
            printf("Hlba Queue empty \n");
        }

        volatile DsmSqAuxFifoAddr_t* pAuxFifoAddrReg =  GetRegistersOfSqAuxFifoAddr(packId);
        volatile DsmSqAuxFifoSize_t* pAuxFifoSizeReg = GetRegistersOfSqAuxFifoSize(packId);
        if(pAuxFifoAddrReg->DSM_SQP_BADDR_AUXD != 0)
        {
            printf("Aux Queue start addr: 0x%x  size: 0x%x \n", pAuxFifoAddrReg->DSM_SQP_BADDR_AUXD,(pAuxFifoSizeReg->DSM_SQP_SIZE_AUXD + 1) * sizeof(uint32_t));
            HalFct_DumpMemU32(printf,pAuxFifoAddrReg->DSM_SQP_BADDR_AUXD, (pAuxFifoSizeReg->DSM_SQP_SIZE_AUXD + 1) * sizeof(uint32_t));
        }
        else
        {
            printf("Aux Queue empty \n");
        }

        volatile DsmSqEcCfgFifoAddr_t* pEcCfgFifoAddrReg = GetRegistersOfSqEcCfgFifoAddr(packId);
        volatile DsmSqEcCfgFifoSize_t* pEcCfgFifoSizeReg = GetRegistersOfSqEcCfgFifoSize(packId);
        if(pEcCfgFifoAddrReg->DSM_SQP_BADDR_ECFG != 0)
        {
            printf("Ec Queue start addr: 0x%x  size: 0x%x \n", pEcCfgFifoAddrReg->DSM_SQP_BADDR_ECFG,(pEcCfgFifoSizeReg->DSM_SQP_SIZE_ECFG + 1) * sizeof(uint32_t));
            HalFct_DumpMemU32(printf,pEcCfgFifoAddrReg->DSM_SQP_BADDR_ECFG, (pEcCfgFifoSizeReg->DSM_SQP_SIZE_ECFG + 1) * sizeof(uint32_t));
        }
        else
        {
            printf("Ec Queue empty \n");
        }
    }
}
//-----------------------------------------------------------------------------
/**
    @brief dumping the DSM CQ memory inforamtion.

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpCqMemInfo(FctPrintf_t printf)
{
    for (uint32_t packId = 0; packId < 12; packId++)
    {
        printf("##:: [CQ PACK ID: 0x%x] ::##\n", packId);
        volatile DsmCqTrkCmplFifoAddr_t* pTrkCmplFifoAddrReg = GetRegistersOfCqTrkCmplFifoAddr(packId);
        volatile DsmCqTrkCmplFifoSize_t* pTrkCmplFifoSizeReg = GetRegistersOfCqTrkCmplFifoSize(packId);
        if(pTrkCmplFifoAddrReg->DSM_CQP_BADDR_TRKC != 0)
        {
            printf("Track Comple Queue start addr: 0x%x  size: 0x%x \n", pTrkCmplFifoAddrReg->DSM_CQP_BADDR_TRKC,(pTrkCmplFifoSizeReg->DSM_CQP_SIZE_TRKC + 1) * sizeof(uint32_t));
            HalFct_DumpMemU32(printf,pTrkCmplFifoAddrReg->DSM_CQP_BADDR_TRKC, (pTrkCmplFifoSizeReg->DSM_CQP_SIZE_TRKC + 1) * sizeof(uint32_t));
        }
        else
        {
            printf("Track Comple Queue empty \n");
        }

        volatile DsmCqAuxExtractFifoAddr_t* pAuxExtractFifoAddrReg = GetRegistersOfCqAuxExtractFifoAddr(packId);
        volatile DsmCqAuxExtractFifoSize_t* pAuxExtractFifoSizeReg = GetRegistersOfCqAuxExtractFifoSize(packId);
        if(pAuxExtractFifoAddrReg->DSM_CQP_BADDR_AUXD != 0)
        {
            printf("Aux Extract Queue start addr: 0x%x  size: 0x%x \n", pAuxExtractFifoAddrReg->DSM_CQP_BADDR_AUXD , (pAuxExtractFifoSizeReg->DSM_CQP_SIZE_AUXD + 1) * sizeof(uint32_t));
            HalFct_DumpMemU32(printf,pAuxExtractFifoAddrReg->DSM_CQP_BADDR_AUXD, (pAuxExtractFifoSizeReg->DSM_CQP_SIZE_AUXD + 1) * sizeof(uint32_t));
        }
        else
        {
            printf("Aux Extract Queue empty \n");
        }

        volatile DsmCqAdminDataFifoAddr_t* pAdminDataFifoAddrReg = GetRegistersOfCqAdminDataFifoAddr(packId);
        volatile DsmCqAdminDataFifoSize_t* pAdminDataFifoSizeReg = GetRegistersOfCqAdminDataFifoSize(packId);
        if(pAdminDataFifoAddrReg->DSM_CQP_BADDR_ADMD != 0)
        {
            printf("Admin Data Queue start addr: 0x%x  size: 0x%x \n", pAdminDataFifoAddrReg->DSM_CQP_BADDR_ADMD ,(pAdminDataFifoSizeReg->DSM_CQP_SIZE_ADMD + 1) * sizeof(uint32_t));
            HalFct_DumpMemU32(printf,pAdminDataFifoAddrReg->DSM_CQP_BADDR_ADMD,(pAdminDataFifoSizeReg->DSM_CQP_SIZE_ADMD + 1) * sizeof(uint32_t));
        }
        else
        {
            printf("Admin Data Queue empty \n");
        }

        volatile DsmCqNotificationFifoAddr_t* pNotificationFifoAddrReg = GetRegistersOfCqNotificationFifoAddr(packId);
        volatile DsmCqNotificationFifoSize_t* pNotificationFifoSizeReg = GetRegistersOfCqNotificationFifoSize(packId);
        if(pNotificationFifoAddrReg->DSM_CQP_BADDR_NOTI != 0)
        {
            printf("Notification Queue start addr: 0x%x  size: 0x%x \n", pNotificationFifoAddrReg->DSM_CQP_BADDR_NOTI,(pNotificationFifoSizeReg->DSM_CQP_SIZE_NOTI + 1) * sizeof(uint32_t));
            HalFct_DumpMemU32(printf,pNotificationFifoAddrReg->DSM_CQP_BADDR_NOTI, (pNotificationFifoSizeReg->DSM_CQP_SIZE_NOTI + 1) * sizeof(uint32_t));
        }
        else
        {
            printf("Notification Queue empty \n");
        }

        volatile DsmCqErrorFifoAddr_t* pErrorFifoAddrReg = GetRegistersOfCqErrorFifoAddr(packId);
        volatile DsmCqErrorFifoSize_t* pErrorFifoSizeReg = GetRegistersOfCqErrorFifoSize(packId);
        if(pErrorFifoAddrReg->DSM_CQP_BADDR_ERRM != 0)
        {
            printf("Error Queue start addr: 0x%x  size: 0x%x \n", pErrorFifoAddrReg->DSM_CQP_BADDR_ERRM,(pErrorFifoSizeReg->DSM_CQP_SIZE_ERRM + 1) * sizeof(uint32_t));
            HalFct_DumpMemU32(printf,pErrorFifoAddrReg->DSM_CQP_BADDR_ERRM, (pErrorFifoSizeReg->DSM_CQP_SIZE_ERRM + 1) * sizeof(uint32_t));
        }
        else
        {
            printf("Error Queue empty \n");
        }
    }
}
//-----------------------------------------------------------------------------
/**
    @brief dump the DSM Abort request queue memory inforamtion.

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpArqMemInfo(FctPrintf_t printf)
{
    uint32_t acqId;
    for (acqId = 0; acqId < cDsmAbortQidEnd; acqId++)
    {
        printf("##:: [ABORT SQ PACK ID: 0x%x] ::## \n", acqId);
        volatile DsmArqFifoAddr_t *pArqFifoAddrReg = GetRegistersOfArqFifoAddr(acqId);
        volatile DsmArqFifoSize_t *pArqFifoSizeReg = GetRegistersOfArqFifoSize(acqId);
        printf("Abort Sq start addr: 0x%x  size: 0x%x \n", pArqFifoAddrReg->DSM_ARQ_BADDR0,(pArqFifoSizeReg->b.DSM_ARQ_SIZE0 + 1) * sizeof(uint32_t));
        HalFct_DumpMemU32(printf,pArqFifoAddrReg->DSM_ARQ_BADDR0, (pArqFifoSizeReg->b.DSM_ARQ_SIZE0 + 1) * sizeof(uint32_t));
    }
}
//-----------------------------------------------------------------------------
/**
    @brief dump the DSM Abort complete queue memory inforamtion.

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpAcqMemInfo(FctPrintf_t printf)
{
    uint32_t acqId;
    for (acqId = 0; acqId < cDsmAbortQidEnd; acqId++)
    {
        printf("##:: [ABORT CQ PACK ID : 0x%x] ::## \n", acqId);
        volatile DsmAbortCqFifoAddr_t* pAbortCqFifoAddrReg = GetRegistersOfAbortCqFifoAddr(acqId);
        volatile DsmAbortCqFifoSize_t* pAbortCqFifoSizeReg = GetRegistersOfAbortCqFifoSize(acqId);
        printf("Abort Cq start addr: 0x%x  size: 0x%x \n", pAbortCqFifoAddrReg->DSM_ACQ_BADDR0, (pAbortCqFifoSizeReg->b.DSM_ACQ_SIZE0 + 1) * sizeof(uint32_t));
        HalFct_DumpMemU32(printf,pAbortCqFifoAddrReg->DSM_ACQ_BADDR0, (pAbortCqFifoSizeReg->b.DSM_ACQ_SIZE0 + 1) * sizeof(uint32_t));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief dump the DSM Abort Lookup table inforamtion.

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpArqLutInfo(FctPrintf_t printf)
{
    uint32_t dsmRegBaseAddr =(uint32_t)&rDsm;
    printf("##:: [ABORT LOOKUP TABLE INFO] ::## \n");
    *(volatile uint32_t*)(dsmRegBaseAddr + 0x2500) = 0x0800;
    uint32_t activeBmp = (*(volatile uint32_t*)(dsmRegBaseAddr + 0x2520)) >> 16;
    printf("Abort Lookup Table Bmp: 0x%4x\n",activeBmp);
    printf("Active Abort Queue Entry\n");
    for(uint32_t i = 0 ; i< DSM_ACTIVE_ARQ_NUM_MAX ; i++)
    {
        if((activeBmp & BIT(i)) == 0)
        {
            printf("Read 0x%x:  0x%08x \n", dsmRegBaseAddr + 0x1F88 + i * 4, (*(volatile uint32_t*)(dsmRegBaseAddr + 0x1F88 + i * 4)));
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief dump the DSM AIM memory inforamtion.

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpAimMemInfo(FctPrintf_t printf)
{
    volatile DsmAuInfoMemCitAddr_t* pDsmAuInfoMemCitAddrReg = (volatile DsmAuInfoMemCitAddr_t*)((uint32_t)&rDsm.auInformationMemoryCitStartAddressLowDsmAimBaddrCitLow);
    volatile DsmAuInfoMemAttAddr_t* pDsmAuInfoMemAttAddrReg = (volatile DsmAuInfoMemAttAddr_t*)((uint32_t)&rDsm.auInformationMemoryAttStartAddressLowDsmAimBaddrAttLow);
    volatile DsmAuInfoMemEctAddr_t* pDsmAuInfoMemEctAddrReg = (volatile DsmAuInfoMemEctAddr_t*)((uint32_t)&rDsm.auInformationMemoryEctStartAddressLowDsmAimBaddrEctLow);
    uint32_t attEntrySize = (uint32_t)rDsm.auInformationMemorySizeCfg.b.DSM_AIM_ATT_ETRY_SIZE;
    uint32_t attSetSize = (uint32_t)rDsm.auInformationMemorySizeCfg.b.DSM_AIM_ATT_SET_SIZE;
    uint32_t ectNumEntry = (uint32_t)rDsm.auInformationMemorySizeCfg.b.DSM_AIM_ECT_NUM_ETRY;
    uint32_t aimNumEntry = (uint32_t)rDsm.dsmAimEntryNumber.b.DSM_AIM_NUM_ETRY;
    uint32_t citMemSize = aimNumEntry * sizeof(DsmCitEntry_t);
    uint32_t attMemSize = BIT(attSetSize) * aimNumEntry * (attEntrySize) * sizeof(uint32_t);
    uint32_t ectMemSize = ectNumEntry * sizeof(DsmEctEntry_t);
    printf("##:: [AIM MEM] ::## \n");
    printf("Cit Mem Size start addr: 0x%x  size: 0x%x \n", pDsmAuInfoMemCitAddrReg->DSM_AIM_BADDR_CIT,citMemSize);
    HalFct_DumpMemU32(printf,pDsmAuInfoMemCitAddrReg->DSM_AIM_BADDR_CIT, citMemSize);
    printf("Att Mem Size start addr: 0x%x  size: 0x%x \n", pDsmAuInfoMemAttAddrReg->DSM_AIM_BADDR_ATT,attMemSize);
    HalFct_DumpMemU32(printf,pDsmAuInfoMemAttAddrReg->DSM_AIM_BADDR_ATT, attMemSize);
    printf("Ect Mem Size start addr: 0x%x  size: 0x%x \n", pDsmAuInfoMemEctAddrReg->DSM_AIM_BADDR_ECT,ectMemSize);
    HalFct_DumpMemU32(printf,pDsmAuInfoMemEctAddrReg->DSM_AIM_BADDR_ECT, ectMemSize);
}

//-----------------------------------------------------------------------------
/**
    @brief dump the DSM Bus Monitor inforamtion.DSM TEST BUS. For monitor signals, please set 0x17102500,
    0x17102504 , 0x17102508 , 0x1710250C as monitor signals to following value and read 0x17102520, 0x17102524,
    0x17102528, 0x1710252C

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpBusMonitorInfo(FctPrintf_t printf)
{
    uint32_t NValueSelTable[16] = {4, 14, 54, 11, 10, 2, 0, 2, 8, 2, 20, 0, 3, 3, 2, 4};
    uint32_t val2500,val2504,val2508,val250c;
    uint32_t dsmRegBaseAddr =(uint32_t)&rDsm;
    printf("##:: [DSM MONITOR BUS DUMP] ::##\n");
    for (uint32_t i = 0; i < 0x10; i++)
    {
        printf("-----i= 0x%x ----\n", i);
        for (uint32_t j = 0; j <= NValueSelTable[i]; j++)
        {
            val2500 = (i << 8) | (j * 4 + 0);
            val2504 = (i << 8) | (j * 4 + 1);
            val2508 = (i << 8) | (j * 4 + 2);
            val250c = (i << 8) | (j * 4 + 3);
            MV_REG_WRITE_DWORD(dsmRegBaseAddr, 0x2500, val2500);
            MV_REG_WRITE_DWORD(dsmRegBaseAddr, 0x2504, val2504);
            MV_REG_WRITE_DWORD(dsmRegBaseAddr, 0x2508, val2508);
            MV_REG_WRITE_DWORD(dsmRegBaseAddr, 0x250c, val250c);
            printf("Program 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",dsmRegBaseAddr + 0x2500,
                                    MV_REG_READ_DWORD(dsmRegBaseAddr, 0x2500),
                                    MV_REG_READ_DWORD(dsmRegBaseAddr, 0x2504),
                                    MV_REG_READ_DWORD(dsmRegBaseAddr, 0x2508),
                                    MV_REG_READ_DWORD(dsmRegBaseAddr, 0x250c));

            printf("Read 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",dsmRegBaseAddr + 0x2520,
                                    MV_REG_READ_DWORD(dsmRegBaseAddr, 0x2520),
                                    MV_REG_READ_DWORD(dsmRegBaseAddr, 0x2524),
                                    MV_REG_READ_DWORD(dsmRegBaseAddr, 0x2528),
                                    MV_REG_READ_DWORD(dsmRegBaseAddr, 0x252c));
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief dump the DSM AIM LUT inforamtion.
    DSM AIM LOOKUP TABLE ACCESS. please set addr,direction as signals to following value and read 0x17102498

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpAimLutInfo(FctPrintf_t printf)
{
    uint32_t data;
    printf("##:: [AIM LOOKUP TABLE] ::## \n");
    printf("Read: DCMD[12:0]  SSDReadyBit[16]  EntryValidBit[18] \n");
    for (uint32_t addr = 0; addr < DSM_AIM_ENTRY_NUM_MAX; addr++)
    {
        HalDsm_AimLutCpuAccess(&data, addr,TRUE);
        printf("Read Entry Index 0x%x: 0x%08x \n", addr,data);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief dump the DSM AIM ECT LUT inforamtion.
    DSM AIM ECT LOOKUP TABLE ACCESS. please set addr,direction as signals to following value and read 0x171024A4

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpAimEctLutInfo(FctPrintf_t printf)
{
    uint32_t data;
    printf("##:: [AIM ECT LOOKUP TABLE] ::## \n");
    printf("Read: VALID_BIT[0] \n");
    uint32_t ectNumEntry = (uint32_t)rDsm.auInformationMemorySizeCfg.b.DSM_AIM_ECT_NUM_ETRY;
    for (uint32_t addr = 0; addr < ectNumEntry; addr++)
    {
        rDsm.auInformationMemoryEctLookupTableCpuAccessEnable.b.DSM_AIM_ELT_CPU_ACC_CTRL_EN = 1;
        rDsm.auInformationMemoryEctLookupTableCpuAccessAddress.b.DSM_AIM_ELT_CPU_ACC_CTRL_ADDR = addr;
        data = rDsm.auInformationMemoryEctLookupTableCpuAccessDataDsmAimEltCpuAccData;
        printf("Read Entry Index 0x%x: 0x%08x \n", addr,data);
        rDsm.auInformationMemoryEctLookupTableCpuAccessEnable.b.DSM_AIM_ELT_CPU_ACC_CTRL_EN = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief dump the RAID BUFFER CONTROL TABLE inforamtion.

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpRaidBuffCtrlTableInfo(FctPrintf_t printf)
{
    uint32_t w1r0 = 0;
    uint32_t autoIncrement= 0;
    uint32_t lock = 1;
     uint32_t signal = 0;
    printf("##:: [RAID BUFFER CONTROL TABLE ACCESS] ::## \n");
    printf("Program: DIR[2:0] LOCK[8] AUTO_INC[18] ADDR[30:20],Read: RAID_XOR[10:00] SKIP_FLAG[12] \n");
    for (uint32_t addr = 0; addr < 2048; addr++)
    {
        signal = (uint32_t)((addr << 20) | (autoIncrement << 18)| (lock << 8) | w1r0);
        *(volatile uint32_t*)0xF7101A1C = signal;
        printf("Program 0x%x:  0x%08x \n",(uint32_t)&rDsm + 0xF7101A1C, signal);
        Mrvl_WaitUntil(MV_REG_READ_DWORD(0xF7100000, 0x1A20) & 0x1, 10000, NULL);
        uint32_t data = (*(volatile uint32_t*)0xF7101A18);
        printf("Read 0x%x:  0x%08x \n", 0xF7101A18, data);
    }
    signal = (uint32_t)(0 << 8);
    *(volatile uint32_t*)0xF7101A1C = signal;
}

//-----------------------------------------------------------------------------
/**
    @brief dump the Skipped FIFO Statistic Memory inforamtion.

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpSkippedFifoStatsMemInfo(FctPrintf_t printf)
{
    uint32_t w1r0 = 0;
    uint32_t autoIncrement= 0;
    uint32_t enable = 1;
    uint32_t signal = 0;
    printf("##:: [SKIPPED FIFO STATISTIC MEMORY ACCESS] ::## \n");
    printf("Program: ADDR[9:0] ACC_EN[16] WR1_RD0[17] ADDR_AUTO_INC[18],Read: NOTI_ISSUED_BIT[8] LUN_CNT[7]\n");
    for (uint32_t addr = 0; addr < DSM_SKIP_DESC_NUM; addr++)
    {
        signal = (uint32_t)((addr) | (enable << 16)|(w1r0 << 17) | (autoIncrement << 18));
        *(volatile uint32_t*)0xF7101A60 = signal;
        printf("Program 0x%x: 0x%08x \n", 0xF7101A60, signal);
        printf("Read 0x%x:  0x%08x \n", 0xF7101A64, (*(volatile uint32_t*)0xF7101A64));
        *(volatile uint32_t*)0xF7101A60 = (~BIT(16) & signal);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief dump the Skipped Descriptor Lookup Table inforamtion.

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpSkippedDescriptorLutInfo(FctPrintf_t printf)
{
    uint32_t dataH,dataL;
    printf("##:: [SKIPPED DESCRIPTOR LOOKUP TABLE ACCESS] ::## \n");
    printf("Program: ADDR[9:0] ACC_EN[16] WR1_RD0[17] ADDR_AUTO_INC[18],Read: LUT_INFO[63:0] \n");
    for (uint32_t addr = 0; addr < DSM_SKIP_DESC_NUM; addr++)
    {
        rDsm.skipFifoCamAccessAddress.b.DSM_SKIP_FIFO_CAM_ADDR = addr;
        rDsm.skipFifoCamCpuAccessEnable.b.DSM_SKIP_FIFO_CAM_CPU_ACC_EN = 1;
        dataL = rDsm.skipFifoCamDataLowDsmSkipFifoCamData0;
        dataH = rDsm.skipFifoCamDataHighDsmSkipFifoCamData1;
        printf("Addr Index 0x%x: 0x%08x 0x%08x \n", addr,dataL,dataH);
        rDsm.skipFifoCamCpuAccessEnable.b.DSM_SKIP_FIFO_CAM_CPU_ACC_EN = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief dump the Skipped Descriptor Mem inforamtion.

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpSkippedDescriptorMemInfo(FctPrintf_t printf)
{
    uint32_t w1r0 = 0;
    uint32_t autoIncrement= 0;
    uint32_t enable = 1;
    uint32_t signal = 0;
    uint32_t addr = 0;
    uint32_t skipMemEntrySize = rDsm.skipDescManagerCfg.b.DSM_SDM_SKM_ETRY_SIZE;
    char skipMemEntryChar[0x15 * 11] = {'\0'};
    printf("##:: [SKIPPED DESCRIPTOR MEM ACCESS] ::## \n");
    printf("DESCIDX DESCINFO \n");
    for (uint32_t entryCnt = 0; entryCnt < DSM_SKIP_DESC_NUM; entryCnt++)
    {
        for(uint32_t offset = 0; offset < skipMemEntrySize; offset++)
        {
            addr = entryCnt * skipMemEntrySize + offset;
            signal = (uint32_t)((addr) | (enable << 16)|(w1r0 << 17) | (autoIncrement << 18));
            *(volatile uint32_t*)0xF7101A00 = signal;
            IntToHexString((*(volatile uint32_t*)0xF7101A04), skipMemEntryChar + offset * 11);
            *(volatile uint32_t*)0xF7101A00 = (~BIT(16) & signal);
        }
        printf("%2x     %s\n",entryCnt,skipMemEntryChar);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for convert Int value to hex string.

    @param[in] intData                     Int type data
    @param[in] pHexString                  Hex String pointer

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void IntToHexString(uint32_t intData, char* pHexString)
{
    Error_t error = cEcNoError;

    uint32_t  i = 0;
    uint32_t temp = 0;

    pHexString[0] = 32;
    pHexString[1] = '0';
    pHexString[2] = 'x';
    for(i = 3; i < 11; i++)
    {
        temp = (intData >> 28) & 0xF;
        intData = (intData << 4);
        if (temp < 10)
        {
            pHexString[i] = temp + '0';
        }
        else
        {
            pHexString[i] = temp - 10 + 'A';
        }
    }
}
//-----------------------------------------------------------------------------
/**
    @brief dump the DSM Adtt inforamtion. frist please set addr,lock as signals to 0x171024B0 and read 0x171024AC,
    then set addr,direction as signals to 0x17101A70 and read 0x17101A74

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpAdttInfo(FctPrintf_t printf)
{
    uint32_t enable= 1;
    uint32_t w1r0 = 0;
    uint32_t autoIncrement= 0;
    uint32_t signal = 0;
    uint32_t lock = 1;
    printf("##:: [ADTT & ADTM DUMP] ::## \n");
    printf("ADTT Program: DIR[2:0] LOCK[8] ADDR[30:20], Read: ENTRY_VALID_BIT[23] HW_DCMD_ID[12:00]\n");
    printf("ADTM Program: ADDR[11:0] ACC_EN[16] WR1_RD0[17] ADDR_AUTO_INC[18], Read: RW[16] NAS[15] EAS[14] AS[13] NTD[12] NCNT[9:8] ECNT[7:0]\n");
    for (uint32_t bitMapNum = 0; bitMapNum < 64; bitMapNum++)
    {
        volatile uint32_t* csmActivatedTrackTableEntryReg = (volatile uint32_t*)(0xF7102600 + bitMapNum * sizeof(uint32_t));
        for(uint32_t bitNum = 0; bitNum < 32; bitNum++)
        {
            uint32_t addr =  bitNum + bitMapNum * 32;
            uint32_t value = *csmActivatedTrackTableEntryReg;
            if( GET_BIT(value,bitNum) == 1)
            {
                signal = (uint32_t)((addr << 20) | (lock << 8));
                *(volatile uint32_t*)0xF71024B0 = signal;
                printf("Program 0x%x:  0x%08x \n",(uint32_t)&rDsm + 0x24B0, signal);
                Mrvl_WaitUntil(MV_REG_READ_DWORD(0xF7100000, 0x24B4) & 0x1, 10000, NULL);
                uint32_t data = (*(volatile uint32_t*)0xF71024AC);
                printf("Read 0x%x:  0x%08x \n", 0xF71024AC, data);
                signal = (uint32_t)((addr ) | (enable << 16)|(w1r0 << 17) | (autoIncrement << 18));
                *(volatile uint32_t*)0xF7101A70 = signal;
                printf("Program 0x%x:  0x%08x \n",0xF7101A70, signal);
                printf("Read 0x%x:  0x%08x \n", 0xF7101A74, (*(volatile uint32_t*)0xF7101A74));
                *(volatile uint32_t*)0xF7101A70 = (~BIT(16) & signal);
            }
        }
    }
    signal = (uint32_t)(0 << 8);
    *(volatile uint32_t*)0xF71024B0 = signal;
}

//-----------------------------------------------------------------------------
/**
    @brief dump the DSM Sdtt inforamtion.frist please set addr,lock as signals to 0x171024C0 and read 0x171024BC,
    then please set addr,direction as monitor signals to 0x17101A60 and read 0x17101A64

    @param[in]  printf         The function pointer point to the "print" function used in this API

    @return                            None
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void DsmDumpSdttInfo(FctPrintf_t printf)
{
    uint32_t signal = 0;
    uint32_t lock = 1;
    uint32_t value = 0;
    printf("##:: [SDTT DUMP] ::## \n");
    printf("Program: DIR[2:0] LOCK[8] ADDR[30:20], Read: ENTRY_VALID_BIT[23] HW_DCMD_ID[12:00]\n");
    for (uint32_t bitMapNum = 0; bitMapNum < 5; bitMapNum++)
    {
        volatile uint32_t* csmSkippedTrackTableEntryReg = (volatile uint32_t*)(0xF7102700 + bitMapNum * sizeof(uint32_t));
        for(uint32_t bitNum = 0; bitNum < 32; bitNum++)
        {
            value = *csmSkippedTrackTableEntryReg;
            if( GET_BIT(value,bitNum) == 1)
            {
                uint32_t addr =  bitNum + bitMapNum * 32;
                signal = (uint32_t)((addr << 20) | (lock << 8));
                *(volatile uint32_t*)0xF71024C0 = signal;
                printf("Program 0x%x:  0x%08x \n",(uint32_t)&rDsm + 0x24C0, signal);
                Mrvl_WaitUntil(MV_REG_READ_DWORD(0xF7100000, 0x24C4) & 0x1, 10000, NULL);
                uint32_t data = (*(volatile uint32_t*)0xF71024BC);
                printf("Read 0x%x:  0x%08x \n", 0xF71024BC, data);
            }
        }
    }
    signal = (uint32_t)(0 << 8);
    *(volatile uint32_t*)0xF71024C0 = signal;
}

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Get  the descriptor FIFO Address register per SQ pack ID.

    @param[in]  sqPackId                  HW SQ Pack ID (0~11)

    @return     DsmSqDescFifoAddr_t*      Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmSqDescFifoAddr_t* GetRegistersOfSqDescFifoAddr(uint32_t sqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.sqDescFifo0BaseAddressLowDsmSqpBaddrFdes0;
    return (volatile DsmSqDescFifoAddr_t*)(baseAddr + sizeof(DsmSqDescFifoAddr_t) * sqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the descriptor FIFO Size register per SQ pack ID.

    @param[in]  sqPackId                  HW SQ Pack ID (0~11)

    @return     DsmSqDescFifoSize_t*      Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmSqDescFifoSize_t* GetRegistersOfSqDescFifoSize(uint32_t sqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.sqDescFifo0QueueSizeLowDsmSqpSizeFdes0;
    return (volatile DsmSqDescFifoSize_t*)(baseAddr + sizeof(DsmSqDescFifoSize_t) * sqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get descriptor FIFO read/write pointer address per sq pack ID.

    @param[in]  sqPackId                  HW SQ Pack ID (0~11)

    @return     DsmSqDescFifoPtr_t*       Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmSqDescFifoPtr_t* GetRegistersOfSqDescFifoPtr(uint32_t sqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.sqDescFifo0WritePointerDsmSqpWptrFdes0;
    return (volatile DsmSqDescFifoPtr_t*)(baseAddr + sizeof(DsmSqDescFifoPtr_t) * sqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get descriptor FIFO VCNT(entry number) address per sq pack ID.

    @param[in]  sqPackId                  HW SQ Pack ID (0~11)

    @return     uint32_t*                 Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile uint32_t* GetRegistersOfSqDescFifoVcnt(uint32_t sqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.sqDescFifo0EntryNumberCfgDsmSqpVcntFdes0;
    return (volatile uint32_t*)(baseAddr + sizeof(uint32_t) * sqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the AUX FIFO Address register per sq pack ID.

    @param[in]  sqPackId                  HW SQ Pack ID (0~11)

    @return     DsmSqAuxFifoAddr_t*       Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmSqAuxFifoAddr_t* GetRegistersOfSqAuxFifoAddr(uint32_t sqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.sqAuxFifo0BaseAddressLowDsmSqpBaddrAuxd0;
    return (volatile DsmSqAuxFifoAddr_t*)(baseAddr + sizeof(DsmSqAuxFifoAddr_t) * sqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the AUX FIFO Size register per sq pack ID.

    @param[in]  sqPackId                  HW SQ Pack ID (0~11)

    @return     DsmSqAuxFifoSize_t*       Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmSqAuxFifoSize_t* GetRegistersOfSqAuxFifoSize(uint32_t sqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.sqAuxFifo0QueueSizeLowDsmSqpSizeAuxd0;
    return (volatile DsmSqAuxFifoSize_t*)(baseAddr + sizeof(DsmSqAuxFifoSize_t) * sqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get AUX FIFO read/write pointer address per sq pack ID.

    @param[in]  sqPackId                  HW SQ Pack ID (0~11)

    @return     DsmSqAuxFifoPtr_t*        Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmSqAuxFifoPtr_t* GetRegistersOfSqAuxFifoPtr(uint32_t sqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.sqAuxFifo0WritePointerDsmSqpWptrAuxd0;
    return (volatile DsmSqAuxFifoPtr_t*)(baseAddr + sizeof(DsmSqAuxFifoPtr_t) * sqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the HLBA Compare FIFO Address register per sq pack ID.

    @param[in]  sqPackId                  HW SQ Pack ID (0~11)

    @return     DsmSqHlbaFifoAddr_t*  Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmSqHlbaFifoAddr_t* GetRegistersOfSqHlbaFifoAddr(uint32_t sqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.sqHlbaCompareFifo0BaseAddressLowDsmSqpBaddrLbad0;
    return (volatile DsmSqHlbaFifoAddr_t*)(baseAddr + sizeof(DsmSqHlbaFifoAddr_t) * sqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the HLBA Compare FIFO Size register per sq pack ID.

    @param[in]  sqPackId                  HW SQ Pack ID (0~11)

    @return     DsmSqHlbaFifoSize_t*  Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmSqHlbaFifoSize_t* GetRegistersOfSqHlbaFifoSize(uint32_t sqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.sqHlbaCompareFifo0QueueSizeLowDsmSqpSizeLbad0;
    return (volatile DsmSqHlbaFifoSize_t*)(baseAddr + sizeof(DsmSqHlbaFifoSize_t) * sqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get HLBA Compare FIFO read/write pointer address per sq pack ID.

    @param[in]  sqPackId                  HW SQ Pack ID (0~11)

    @return     DsmSqHlbaCmplFifoPtr_t*   Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmSqHlbaFifoPtr_t* GetRegistersOfSqHlbaFifoPtr(uint32_t sqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.sqHlbaCompareFifo0WritePointerDsmSqpWptrLbad0;
    return (volatile DsmSqHlbaFifoPtr_t*)(baseAddr + sizeof(DsmSqHlbaFifoPtr_t) * sqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the EC Configure FIFO Address register per sq pack ID.

    @param[in]  sqPackId                  HW SQ Pack ID (0~11)

    @return     DsmSqEcCfgFifoAddr_t*     Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmSqEcCfgFifoAddr_t* GetRegistersOfSqEcCfgFifoAddr(uint32_t sqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.sqEcCfgFifo0BaseAddressLowDsmSqpBaddrEcfg0;
    return (volatile DsmSqEcCfgFifoAddr_t*)(baseAddr + sizeof(DsmSqEcCfgFifoAddr_t) * sqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the EC Configure FIFO Size register per sq pack ID.

    @param[in]  sqPackId                  HW SQ Pack ID (0~11)

    @return     DsmSqEcCfgFifoSize_t*     Address pointer to the register address
**/
//-----------------------------------------------------------------------------
 volatile DsmSqEcCfgFifoSize_t* GetRegistersOfSqEcCfgFifoSize(uint32_t sqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.sqEcCfgFifo0QueueSizeLowDsmSqpSizeEcfg0;
    return (volatile DsmSqEcCfgFifoSize_t*)(baseAddr + sizeof(DsmSqEcCfgFifoSize_t) * sqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get EC Configure FIFO read/write pointer address per sq pack ID.

    @param[in]  sqPackId                  HW SQ Pack ID (0~11)

    @return     DsmSqEcCfgFifoPtr_t*      Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmSqEcCfgFifoPtr_t* GetRegistersOfSqEcCfgFifoPtr(uint32_t sqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.sqEcCfgFifo0WritePointerDsmSqpWptrEcfg0;
    return (volatile DsmSqEcCfgFifoPtr_t*)(baseAddr + sizeof(DsmSqEcCfgFifoPtr_t) * sqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the Track Complete FIFO Address register per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqTrkCmplFifoAddr_t*   Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqTrkCmplFifoAddr_t* GetRegistersOfCqTrkCmplFifoAddr(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqTrackCompleteFifo0BaseAddressLowDsmCqpBaddrTrkc0;
    return (volatile DsmCqTrkCmplFifoAddr_t*)(baseAddr + sizeof(DsmCqTrkCmplFifoAddr_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the Track Complete FIFO Size register per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqTrkCmplFifoSize_t*   Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqTrkCmplFifoSize_t* GetRegistersOfCqTrkCmplFifoSize(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqTrackCompleteFifo0QueueSizeLowDsmCqpSizeTrkc0;
    return (volatile DsmCqTrkCmplFifoSize_t*)(baseAddr + sizeof(DsmCqTrkCmplFifoSize_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Track Complete FIFO read/write pointer address per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqTrkCmplFifoPtr_t*    Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqTrkCmplFifoPtr_t* GetRegistersOfCqTrkCmplFifoPtr(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqTrackCompleteFifo0WritePointerDsmCqpWptrTrkc0;
    return (volatile DsmCqTrkCmplFifoPtr_t*)(baseAddr + sizeof(DsmCqTrkCmplFifoPtr_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Track Complete FIFO VCNT(entry number) address per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     CompletiQueueTrkCompleteFifoValidCnt_t*       Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile CqTrkCompleteFifoValidCnt_t* GetRegistersOfCqTrkCmplFifoVcnt(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqTrackCompleteFifo0ValidCount;
    return (volatile CqTrkCompleteFifoValidCnt_t*)(baseAddr + sizeof(CqTrkCompleteFifoValidCnt_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the Error FIFO Address register per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqErrorFifoAddr_t*      Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqErrorFifoAddr_t* GetRegistersOfCqErrorFifoAddr(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqErrorFifo0BaseAddressLowDsmCqpBaddrErrm0;
    return (volatile DsmCqErrorFifoAddr_t*)(baseAddr + sizeof(DsmCqErrorFifoAddr_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the Error FIFO Size register per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqErrorFifoSize_t*     Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqErrorFifoSize_t* GetRegistersOfCqErrorFifoSize(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqErrorFifo0QueueSizeLowDsmCqpSizeErrm0;
    return (volatile DsmCqErrorFifoSize_t*)(baseAddr + sizeof(DsmCqErrorFifoSize_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Error FIFO read/write pointer address per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqErrorFifoPtr_t*      Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqErrorFifoPtr_t* GetRegistersOfCqErrorFifoPtr(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqErrorFifo0WritePointerDsmCqpWptrErrm0;
    return (volatile DsmCqErrorFifoPtr_t*)(baseAddr + sizeof(DsmCqErrorFifoPtr_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Error FIFO VCNT(entry number) address per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     CompletiQueueErrorFifoValidCnt_t*       Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile CqErrorFifoValidCnt_t* GetRegistersOfCqErrorFifoVcnt(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqErrorFifo0ValidCount[0];
    return (volatile CqErrorFifoValidCnt_t*)(baseAddr + sizeof(CqErrorFifoValidCnt_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the Notification FIFO Address register per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqNoticationFifoAddr_t*       Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqNotificationFifoAddr_t* GetRegistersOfCqNotificationFifoAddr(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqNotifFifo0BaseAddressLowDsmCqpBaddrNoti0;
    return (volatile DsmCqNotificationFifoAddr_t*)(baseAddr + sizeof(DsmCqNotificationFifoAddr_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the Notification FIFO Size register per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqNotificationFifoSize_t*       Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqNotificationFifoSize_t* GetRegistersOfCqNotificationFifoSize(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqNotifFifo0QueueSizeLowDsmCqpSizeNoti0;
    return (volatile DsmCqNotificationFifoSize_t*)(baseAddr + sizeof(DsmCqNotificationFifoSize_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Notification FIFO read/write pointer address per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqNotificationFifoPtr_t*       Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqNotificationFifoPtr_t* GetRegistersOfCqNotificationFifoPtr(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqNotifFifo0WritePointerDsmCqpWptrNoti0;
    return (volatile DsmCqNotificationFifoPtr_t*)(baseAddr + sizeof(DsmCqNotificationFifoPtr_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Notification FIFO VCNT(entry number) address per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     CompletiQueueNotificationFifoValidCnt_t*       Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile CqNotifFifoValidCnt_t* GetRegistersOfCqNotificationFifoVcnt(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqNotifFifo0ValidCount[0];
    return (volatile CqNotifFifoValidCnt_t*)(baseAddr + sizeof(CqNotifFifoValidCnt_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the Admin Data FIFO Address register per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqAdminDataFifoAddr_t* Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqAdminDataFifoAddr_t* GetRegistersOfCqAdminDataFifoAddr(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqAdminDataFifo0BaseAddressLowDsmCqpBaddrAdmd0;
    return (volatile DsmCqAdminDataFifoAddr_t*)(baseAddr + sizeof(DsmCqAdminDataFifoAddr_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the Admin Data FIFO Size register per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqAdminDataFifoSize_t* Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqAdminDataFifoSize_t* GetRegistersOfCqAdminDataFifoSize(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqAdminDataFifo0QueueSizeLowDsmCqpSizeAdmd0;
    return (volatile DsmCqAdminDataFifoSize_t*)(baseAddr + sizeof(DsmCqAdminDataFifoSize_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Admin Data FIFO read/write pointer address per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqAdminDataFifoPtr_t*  Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqAdminDataFifoPtr_t* GetRegistersOfCqAdminDataFifoPtr(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqAdminDataFifo0WritePointerDsmCqpWptrAdmd0;
    return (volatile DsmCqAdminDataFifoPtr_t*)(baseAddr + sizeof(DsmCqAdminDataFifoPtr_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the Aux Extract FIFO Address register per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqAuxExtractFifoAddr_t*Address pointer to the register address
**/
//-------------------------------------------------------------------cqAuxExtractFifo0QueueSizeLowDsmCqpSizeAuxd0----------
ATTR_ALWAYS_INLINE volatile DsmCqAuxExtractFifoAddr_t* GetRegistersOfCqAuxExtractFifoAddr(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqAuxExtractFifo0BaseAddressLowDsmCqpBaddrAuxd0;
    return (volatile DsmCqAuxExtractFifoAddr_t*)(baseAddr + sizeof(DsmCqAuxExtractFifoAddr_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get  the Aux Extract FIFO Size register per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqAuxExtractFifoSize_t*       Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqAuxExtractFifoSize_t* GetRegistersOfCqAuxExtractFifoSize(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqAuxExtractFifo0QueueSizeLowDsmCqpSizeAuxd0;
    return (volatile DsmCqAuxExtractFifoSize_t*)(baseAddr + sizeof(DsmCqAuxExtractFifoSize_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Aux Extract FIFO read/write pointer address per cq pack ID.

    @param[in]  cqPackId                  HW CQ Pack ID (0~11)

    @return     DsmCqAuxExtractFifoPtr_t*       Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmCqAuxExtractFifoPtr_t* GetRegistersOfCqAuxExtractFifoPtr(uint32_t cqPackId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.cqAuxExtractFifo0WritePointerDsmCqpWptrAuxd0;
    return (volatile DsmCqAuxExtractFifoPtr_t*)(baseAddr + sizeof(DsmCqAuxExtractFifoPtr_t) * cqPackId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get abort request queue address per abort request queue ID.

    @param[in]  abortReqQueueId                         Abort request queue ID

    @return     DsmArqFifoAddr_t*                       Queue address to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmArqFifoAddr_t *GetRegistersOfArqFifoAddr(uint32_t abortReqQueueId)
{
    uint32_t baseAddr =(uint32_t)&rDsm.abortRequestQueue0BaseAddressLowDsmArqBaddr0;
    return (volatile DsmArqFifoAddr_t *)(baseAddr + sizeof(DsmArqFifoAddr_t) * abortReqQueueId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get abort request queue size per abort request queue ID.

    @param[in]  abortReqQueueId                         Abort request queue ID

    @return     DsmArqFifoSize_t*                       Queue size to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmArqFifoSize_t *GetRegistersOfArqFifoSize(uint32_t abortReqQueueId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.abortRequestQueue0Size[0];
    return (volatile DsmArqFifoSize_t *)(baseAddr + sizeof(DsmArqFifoSize_t) * abortReqQueueId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get abort request queue pointer per abort request queue ID.

    @param[in]  abortReqQueueId                         Abort request queue ID

    @return     DsmArqFifoPtr_t*                        Queue read/write pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmArqFifoPtr_t *GetRegistersOfArqFifoPtr(uint32_t abortReqQueueId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.abortRequestQueue0WritePointer;
    return (volatile DsmArqFifoPtr_t *)(baseAddr + sizeof(DsmArqFifoPtr_t) * abortReqQueueId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get abort completion queue address per abort completion queue ID.

    @param[in]  abortCmpQueueId                         Abort completion queue ID

    @return     DsmAbortCqFifoAddr_t*                   Queue address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmAbortCqFifoAddr_t *GetRegistersOfAbortCqFifoAddr(uint32_t abortCmpQueueId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.abortCq0BaseAddressLowDsmAcqBaddr0;
    return (volatile DsmAbortCqFifoAddr_t *)(baseAddr + sizeof(DsmAbortCqFifoAddr_t) * abortCmpQueueId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get abort completion queue size per abort completion queue ID.

    @param[in]  abortCmpQueueId                         Abort completion queue ID

    @return     DsmAbortCqFifoSize_t*                   Queue size pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmAbortCqFifoSize_t *GetRegistersOfAbortCqFifoSize(uint32_t abortCmpQueueId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.abortCq0Size[0];
    return (volatile DsmAbortCqFifoSize_t *)(baseAddr + sizeof(DsmAbortCqFifoSize_t) * abortCmpQueueId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get abort completion queue pointer per abort completion queue ID.

    @param[in]  abortCmpQueueId                         Abort completion queue ID

    @return     DsmAbortCqFifoPtr_t*                    Queue read/write pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmAbortCqFifoPtr_t *GetRegistersOfAbortCqFifoPtr(uint32_t abortCmpQueueId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.abortCq0WritePointer;
    return (volatile DsmAbortCqFifoPtr_t *)(baseAddr + sizeof(DsmAbortCqFifoPtr_t) * abortCmpQueueId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get one set abort bitmap address of luns per channel ID.

    @param[in]  ch                                      Channel ID

    @return     DsmAbortBitmapLunProg_t*                Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmAbortBitmapLunProg_t *GetRegistersOfAbmLunRw1SPtr(uint32_t ch)
{
    uint32_t baseAddr = (uint32_t)&rDsm.lunAbortBitmapWriteOneSetCh0310DsmAbtmAbmW1sLabmCh0;
    return (volatile DsmAbortBitmapLunProg_t *)(baseAddr + sizeof(DsmAbortBitmapLunSeclect_t) * ch);
}

//-----------------------------------------------------------------------------
/**
    @brief Get one clear abort bitmap address of program type descriptor per channel ID.

    @param[in]  ch                                      Channel ID

    @return     DsmAbortBitmapLunProg_t*                Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmAbortBitmapLunProg_t *GetRegistersOfAbmLunRw1CPtr(uint32_t ch)
{
    uint32_t baseAddr = (uint32_t)&rDsm.lunAbortBitmapWriteOneClearCh0310DsmAbtmAbmW1cLabmCh0;
    return (volatile DsmAbortBitmapLunProg_t *)(baseAddr + sizeof(DsmAbortBitmapLunSeclect_t) * ch);
}

//-----------------------------------------------------------------------------
/**
    @brief Get one set abort bitmap address of program type descriptor per channel ID.

    @param[in]  ch                                      Channel ID

    @return     DsmAbortBitmapLunProg_t*                Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmAbortBitmapLunProg_t *GetRegistersOfAbmProgRw1SPtr(uint32_t ch)
{
    uint32_t baseAddr = (uint32_t)&rDsm.programAbortBitmapWriteOneSetCh0310DsmAbtmAbmW1sPabmCh0;
    return (volatile DsmAbortBitmapLunProg_t *)(baseAddr + sizeof(DsmAbortBitmapLunSeclect_t) * ch);
}

//-----------------------------------------------------------------------------
/**
    @brief Get tick timer address per timer ID.

    @param[in]  tId                             Tick Timer ID (0~3)

    @return     TickTimer0Thr_t*                Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile DsmAbortBitmapLunProg_t *GetRegistersOfAbmProgRw1CPtr(uint32_t ch)
{
    uint32_t baseAddr = (uint32_t)&rDsm.programAbortBitmapWriteOneClearCh0310DsmAbtmAbmW1cPabmCh0;
    return (volatile DsmAbortBitmapLunProg_t *)(baseAddr + sizeof(DsmAbortBitmapLunSeclect_t) * ch);
}

//-----------------------------------------------------------------------------
/**
    @brief Get tick timer address per timer ID.

    @param[in]  tId                             Tick Timer ID (0~3)

    @return     TickTimer0Thr_t*                Address pointer to the register address
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile TickTimer0Thr_t *GetRegistersOfTickTimerAddr(uint32_t tId)
{
    uint32_t baseAddr = (uint32_t)&rDsm.tickTimer0Thr;
    return (volatile TickTimer0Thr_t *)(baseAddr + sizeof(TickTimer0Thr_t) * tId);
}

//-----------------------------------------------------------------------------
/**
    @brief Set the base address and size of Descriptor Queue in SQ pack

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  pBuffInfo                 The pointer point to the memory(queue information memory + HW queue)
    @param[in]  buffSize                  Buffer Size = (sizeof(HalFwQueueMgr_t) + HW queue size),
                                          buffer unit size is per Byte

    @return                               None
**/
//-----------------------------------------------------------------------------
static void SetDescQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize)
{
    volatile DsmSqDescFifoAddr_t* pDescFifoAddrReg = GetRegistersOfSqDescFifoAddr(packId);
    volatile DsmSqDescFifoSize_t* pDescFifoSizeReg = GetRegistersOfSqDescFifoSize(packId);
    volatile DsmSqDescFifoPtr_t* pDescFifoPtrReg = GetRegistersOfSqDescFifoPtr(packId);
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    uint32_t queueSize;

    pDescFifoPtrReg->DSM_SQ_WPTR = pDescFifoPtrReg->DSM_SQ_RPTR;
    if (rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_SQ_PTRP_EN)
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t) - 4;
        pBuffInfo->sq.enPtrPost = 1;
        pBuffInfo->sq.ptrPost0.rdPtr = pDescFifoPtrReg->DSM_SQ_RPTR;
        pBuffInfo->sq.ptrPost0.wrPtr = pDescFifoPtrReg->DSM_SQ_WPTR;
    }
    else
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t);
        pBuffInfo->sq.enPtrPost = 0;
        pBuffInfo->sq.noPtrPost.pHwRdPtr = (volatile uint32_t*)&(pDescFifoPtrReg->DSM_SQ_RPTR);
    }
    queueSize = (buffSize - sizeof(HalFwQueueMgr_t)) / 4;// ToDo: DW base / 4;
    pBuffInfo->sq.sig = HAL_QUEUE_SIG;
    pBuffInfo->sq.queueSize = queueSize;
    pBuffInfo->sq.skipCnt = 0;
    pBuffInfo->sq.fwWrPtr = pDescFifoPtrReg->DSM_SQ_WPTR;
    pBuffInfo->sq.hwWrPtr = pDescFifoPtrReg->DSM_SQ_WPTR;
    pBuffInfo->sq.pHwWrPtr = (volatile uint32_t*)&(pDescFifoPtrReg->DSM_SQ_WPTR);

    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);

    pDescFifoAddrReg->DSM_SQP_BADDR_FDES = LOW32(queueBaseAxiAddr);
    pDescFifoAddrReg->sqDescFifoBaseAddrHigh.b.DSM_SQP_BADDR_FDES0 = LOW8(HIGH32(queueBaseAxiAddr));
    pDescFifoSizeReg->DSM_SQP_SIZE_FDES = queueSize - 1;
    pDescFifoSizeReg->sqDescFifoQueueSizeHigh.b.DSM_SQP_SIZE_FDES0 = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the base address and size of HLBA Compare Queue in SQ pack

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  pBuffInfo                 The pointer point to the buffer(queue information memory + HW queue)
    @param[in]  buffSize                  Buffer Size = (sizeof(HalFwQueueMgr_t) + HW queue size),
                                          Buffer unit size is per Byte

    @return                               None
**/
//-----------------------------------------------------------------------------
static void SetHlbaQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize)
{
    volatile DsmSqHlbaFifoAddr_t* pHlbaCmpFifoAddrReg = GetRegistersOfSqHlbaFifoAddr(packId);
    volatile DsmSqHlbaFifoSize_t* pHlbaCmpFifoSizeReg = GetRegistersOfSqHlbaFifoSize(packId);
    volatile DsmSqHlbaFifoPtr_t* pHlbaFifoPtrReg = GetRegistersOfSqHlbaFifoPtr(packId);
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    uint32_t queueSize;

    pHlbaFifoPtrReg->DSM_SQ_WPTR = pHlbaFifoPtrReg->DSM_SQ_RPTR;
    if (rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_SQ_PTRP_EN)
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t) - 4;
        pBuffInfo->sq.enPtrPost = 1;
        pBuffInfo->sq.ptrPost0.rdPtr = pHlbaFifoPtrReg->DSM_SQ_RPTR;
        pBuffInfo->sq.ptrPost0.wrPtr = pHlbaFifoPtrReg->DSM_SQ_WPTR;
    }
    else
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t);
        pBuffInfo->sq.enPtrPost = 0;
        pBuffInfo->sq.noPtrPost.pHwRdPtr = (volatile uint32_t*)&(pHlbaFifoPtrReg->DSM_SQ_RPTR);
    }
    queueSize = (buffSize - sizeof(HalFwQueueMgr_t)) / 4;
    pBuffInfo->sq.sig = HAL_QUEUE_SIG;
    pBuffInfo->sq.queueSize = queueSize;
    pBuffInfo->sq.fwWrPtr = pHlbaFifoPtrReg->DSM_SQ_WPTR;
    pBuffInfo->sq.hwWrPtr = pHlbaFifoPtrReg->DSM_SQ_WPTR;
    pBuffInfo->sq.pHwWrPtr = (volatile uint32_t*)&(pHlbaFifoPtrReg->DSM_SQ_WPTR);

    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);

    //configure register
    pHlbaCmpFifoAddrReg->DSM_SQP_BADDR_LBAD = LOW32(queueBaseAxiAddr);
    pHlbaCmpFifoAddrReg->sqHlbaCompareFifoBaseAddr.b.DSM_SQP_BADDR_LBAD0 = LOW8(HIGH32(queueBaseAxiAddr));
    pHlbaCmpFifoSizeReg->DSM_SQP_SIZE_LBAD = queueSize - 1;
    pHlbaCmpFifoSizeReg->sqHlbaCompareFifoQueueSize.b.DSM_SQP_SIZE_LBAD0 = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the base address and size of AUX data Queue in SQ pack

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  pBuffInfo                 The pointer point to the memory(queue information memory + HW queue)
    @param[in]  buffSize                  Buffer Size = (sizeof(HalFwQueueMgr_t) + HW queue size),
                                          Buffer unit size is per Byte

    @return                               None
**/
//-----------------------------------------------------------------------------
static void SetAuxDataQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize)
{
    volatile DsmSqAuxFifoAddr_t* pAuxFifoAddrReg =  GetRegistersOfSqAuxFifoAddr(packId);
    volatile DsmSqAuxFifoSize_t* pAuxFifoSizeReg = GetRegistersOfSqAuxFifoSize(packId);
    volatile DsmSqAuxFifoPtr_t* pAuxFifoPtrReg = GetRegistersOfSqAuxFifoPtr(packId);
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    uint32_t queueSize;

    pAuxFifoPtrReg->DSM_SQ_WPTR = pAuxFifoPtrReg->DSM_SQ_RPTR;
    if (rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_SQ_PTRP_EN)
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t) - 4;
        pBuffInfo->sq.enPtrPost = 1;
        pBuffInfo->sq.ptrPost0.rdPtr = pAuxFifoPtrReg->DSM_SQ_RPTR;
        pBuffInfo->sq.ptrPost0.wrPtr = pAuxFifoPtrReg->DSM_SQ_WPTR;
    }
    else
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t);
        pBuffInfo->sq.enPtrPost = 0;
        pBuffInfo->sq.noPtrPost.pHwRdPtr = (volatile uint32_t*)&(pAuxFifoPtrReg->DSM_SQ_RPTR);
    }
    queueSize = (buffSize - sizeof(HalFwQueueMgr_t)) / 4;
    pBuffInfo->sq.sig = HAL_QUEUE_SIG;
    pBuffInfo->sq.queueSize = queueSize;
    pBuffInfo->sq.fwWrPtr = pAuxFifoPtrReg->DSM_SQ_WPTR;
    pBuffInfo->sq.hwWrPtr = pAuxFifoPtrReg->DSM_SQ_WPTR;
    pBuffInfo->sq.pHwWrPtr = (volatile uint32_t*)&(pAuxFifoPtrReg->DSM_SQ_WPTR);

    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);

    pAuxFifoAddrReg->DSM_SQP_BADDR_AUXD = LOW32(queueBaseAxiAddr);
    pAuxFifoAddrReg->sqAuxFifoBaseAddrHigh.b.DSM_SQP_BADDR_AUXD0 = LOW8(HIGH32(queueBaseAxiAddr));
    pAuxFifoSizeReg->DSM_SQP_SIZE_AUXD = queueSize - 1;
    pAuxFifoSizeReg->sqAuxFifoQueueSizeHigh.b.DSM_SQP_SIZE_AUXD0 = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the base address and size of EC Configure Queue in SQ pack

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  pBuffInfo                 The pointer point to the memory(queue information memory + HW queue)
    @param[in]  buffSize                  Buffer Size = (sizeof(HalFwQueueMgr_t) + HW queue size),
                                          Buffer unit size is per Byte

    @return                               None
**/
//-----------------------------------------------------------------------------
static void SetEcConfigQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize)
{
    volatile DsmSqEcCfgFifoAddr_t* pEcCfgFifoAddrReg = GetRegistersOfSqEcCfgFifoAddr(packId);
    volatile DsmSqEcCfgFifoSize_t* pEcCfgFifoSizeReg = GetRegistersOfSqEcCfgFifoSize(packId);
    volatile DsmSqEcCfgFifoPtr_t* pEcCfgFifoPtrReg = GetRegistersOfSqEcCfgFifoPtr(packId);
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    uint32_t queueSize;

    pEcCfgFifoPtrReg->DSM_SQ_WPTR = pEcCfgFifoPtrReg->DSM_SQ_RPTR;
    if (rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_SQ_PTRP_EN)
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t) - 4;
        pBuffInfo->sq.enPtrPost = 1;
        pBuffInfo->sq.ptrPost0.rdPtr = pEcCfgFifoPtrReg->DSM_SQ_RPTR;
        pBuffInfo->sq.ptrPost0.wrPtr = pEcCfgFifoPtrReg->DSM_SQ_WPTR;
    }
    else
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t);
        pBuffInfo->sq.enPtrPost = 0;
        pBuffInfo->sq.noPtrPost.pHwRdPtr = (volatile uint32_t*)&(pEcCfgFifoPtrReg->DSM_SQ_RPTR);
    }
    queueSize = (buffSize - sizeof(HalFwQueueMgr_t)) / 4;
    pBuffInfo->sq.sig = HAL_QUEUE_SIG;
    pBuffInfo->sq.queueSize = queueSize;
    pBuffInfo->sq.fwWrPtr = pEcCfgFifoPtrReg->DSM_SQ_WPTR;
    pBuffInfo->sq.hwWrPtr = pEcCfgFifoPtrReg->DSM_SQ_WPTR;
    pBuffInfo->sq.pHwWrPtr = (volatile uint32_t*)&(pEcCfgFifoPtrReg->DSM_SQ_WPTR);

    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);

    pEcCfgFifoAddrReg->DSM_SQP_BADDR_ECFG = LOW32(queueBaseAxiAddr);
    pEcCfgFifoAddrReg->sqEcConfigurFifoBaseAddr.b.DSM_SQP_BADDR_ECFG0 = LOW8(HIGH32(queueBaseAxiAddr));
    pEcCfgFifoSizeReg->DSM_SQP_SIZE_ECFG = queueSize - 1;
    pEcCfgFifoSizeReg->sqEcConfigurFifoQueueSize.b.DSM_SQP_SIZE_ECFG0 = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the base address and size of Track Completion Queue in CQ pack.

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  pBuffInfo                 The pointer point to the memory(queue information memory + HW queue)
    @param[in]  buffSize                  Buffer Size = (sizeof(HalFwQueueMgr_t) + HW queue size),
                                          Buffer unit size is per Byte

    @return                               None
**/
//-----------------------------------------------------------------------------
static void SetTrkCmplQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize)
{
    volatile DsmCqTrkCmplFifoAddr_t* pTrkCmplFifoAddrReg = GetRegistersOfCqTrkCmplFifoAddr(packId);
    volatile DsmCqTrkCmplFifoSize_t* pTrkCmplFifoSizeReg = GetRegistersOfCqTrkCmplFifoSize(packId);
    volatile DsmCqTrkCmplFifoPtr_t* pTrkCmplFifoPtrReg = GetRegistersOfCqTrkCmplFifoPtr(packId);
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    uint32_t queueSize;

    pTrkCmplFifoPtrReg->DSM_CQ_RPTR = pTrkCmplFifoPtrReg->DSM_CQ_WPTR;
    if (rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_CQ_PTRP_EN)
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t) - 4;
        pBuffInfo->cq.enPtrPost = 1;
        pBuffInfo->cq.ptrPost0.wrPtr = pTrkCmplFifoPtrReg->DSM_CQ_WPTR;
        pBuffInfo->cq.ptrPost0.rdPtr = pTrkCmplFifoPtrReg->DSM_CQ_RPTR;
    }
    else
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t);
        pBuffInfo->cq.enPtrPost = 0;
        pBuffInfo->cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)&(pTrkCmplFifoPtrReg->DSM_CQ_WPTR);
    }
    queueSize = (buffSize - sizeof(HalFwQueueMgr_t)) / 4;
    pBuffInfo->cq.sig = HAL_QUEUE_SIG;
    pBuffInfo->cq.queueSize = queueSize;
    pBuffInfo->cq.fwRdPtr = pTrkCmplFifoPtrReg->DSM_CQ_RPTR;
    pBuffInfo->cq.hwRdPtr = pTrkCmplFifoPtrReg->DSM_CQ_RPTR;
    pBuffInfo->cq.pHwRdPtr = (volatile uint32_t*)&(pTrkCmplFifoPtrReg->DSM_CQ_RPTR);
    pBuffInfo->cq.fwPhaseTag = 1;

    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);

    pTrkCmplFifoAddrReg->DSM_CQP_BADDR_TRKC = LOW32(queueBaseAxiAddr);
    pTrkCmplFifoAddrReg->cqTrkCompleteFifoBaseAddr.b.DSM_CQP_BADDR_TRKC0 = LOW8(HIGH32(queueBaseAxiAddr));
    pTrkCmplFifoSizeReg->DSM_CQP_SIZE_TRKC = queueSize - 1;
    pTrkCmplFifoSizeReg->cqTrkCompleteFifoQueueSize.b.DSM_CQP_SIZE_TRKC0 = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the base address and size of AUX Extract Queue in CQ pack.

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  pBuffInfo                 The pointer point to the memory(queue information memory + HW queue)
    @param[in]  buffSize                  Buffer Size = (sizeof(HalFwQueueMgr_t) + HW queue size),
                                          Buffer unit size is per Byte

    @return                               None
**/
//-----------------------------------------------------------------------------
static void SetAuxExtractQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize)
{
    volatile DsmCqAuxExtractFifoAddr_t* pAuxExtractFifoAddrReg = GetRegistersOfCqAuxExtractFifoAddr(packId);
    volatile DsmCqAuxExtractFifoSize_t* pAuxExtractFifoSizeReg = GetRegistersOfCqAuxExtractFifoSize(packId);
    volatile DsmCqAuxExtractFifoPtr_t* pAuxExtractFifoPtrReg = GetRegistersOfCqAuxExtractFifoPtr(packId);
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    uint32_t queueSize;

    pAuxExtractFifoPtrReg->DSM_CQ_RPTR = pAuxExtractFifoPtrReg->DSM_CQ_WPTR;
    if (rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_CQ_PTRP_EN)
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t) - 4;
        pBuffInfo->cq.enPtrPost = 1;
        pBuffInfo->cq.ptrPost0.wrPtr = pAuxExtractFifoPtrReg->DSM_CQ_WPTR;
        pBuffInfo->cq.ptrPost0.rdPtr = pAuxExtractFifoPtrReg->DSM_CQ_RPTR;
    }
    else
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t);
        pBuffInfo->cq.enPtrPost = 0;
        pBuffInfo->cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)&(pAuxExtractFifoPtrReg->DSM_CQ_WPTR);
    }
    queueSize = (buffSize - sizeof(HalFwQueueMgr_t)) / 4;
    pBuffInfo->cq.sig = HAL_QUEUE_SIG;
    pBuffInfo->cq.queueSize = queueSize;
    pBuffInfo->cq.fwRdPtr = pAuxExtractFifoPtrReg->DSM_CQ_RPTR;
    pBuffInfo->cq.hwRdPtr = pAuxExtractFifoPtrReg->DSM_CQ_RPTR;
    pBuffInfo->cq.pHwRdPtr = (volatile uint32_t*)&(pAuxExtractFifoPtrReg->DSM_CQ_RPTR);
    pBuffInfo->cq.fwPhaseTag = 1;

    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);

    pAuxExtractFifoAddrReg->DSM_CQP_BADDR_AUXD = LOW32(queueBaseAxiAddr);
    pAuxExtractFifoAddrReg->cqAuxExtractFifoBaseAddr.b.DSM_CQP_BADDR_AUXD0 = LOW8(HIGH32(queueBaseAxiAddr));
    pAuxExtractFifoSizeReg->DSM_CQP_SIZE_AUXD = queueSize - 1;
    pAuxExtractFifoSizeReg->cqAuxExtractFifoQueueSize.b.DSM_CQP_SIZE_AUXD0 = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the base address and size of Admin Data Queue in CQ pack.

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  pBuffInfo                 The pointer point to the memory(queue information memory + HW queue), the address must be 8-byte allign
    @param[in]  buffSize                  Buffer Size = (sizeof(HalFwQueueMgr_t) + HW queue size),
                                          Buffer unit size is per Byte

    @return                               None
**/
//-----------------------------------------------------------------------------
static void SetAdminDataQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize)
{
    volatile DsmCqAdminDataFifoAddr_t* pAdminDataFifoAddrReg = GetRegistersOfCqAdminDataFifoAddr(packId);
    volatile DsmCqAdminDataFifoSize_t* pAdminDataFifoSizeReg = GetRegistersOfCqAdminDataFifoSize(packId);
    volatile DsmCqAdminDataFifoPtr_t* pAdminDataFifoPtrReg = GetRegistersOfCqAdminDataFifoPtr(packId);
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    uint32_t queueSize;

    pAdminDataFifoPtrReg->DSM_CQ_RPTR = pAdminDataFifoPtrReg->DSM_CQ_WPTR;
    if (rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_CQ_PTRP_EN)
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t) - 4;
        pBuffInfo->cq.enPtrPost = 1;
        pBuffInfo->cq.ptrPost0.wrPtr = pAdminDataFifoPtrReg->DSM_CQ_WPTR;;
        pBuffInfo->cq.ptrPost0.rdPtr = pAdminDataFifoPtrReg->DSM_CQ_RPTR;
    }
    else
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t);
        pBuffInfo->cq.enPtrPost = 0;
        pBuffInfo->cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)&(pAdminDataFifoPtrReg->DSM_CQ_WPTR);
    }
    queueSize = (buffSize - sizeof(HalFwQueueMgr_t)) / 4;
    pBuffInfo->cq.sig = HAL_QUEUE_SIG;
    pBuffInfo->cq.queueSize = queueSize;
    pBuffInfo->cq.fwRdPtr = pAdminDataFifoPtrReg->DSM_CQ_RPTR;
    pBuffInfo->cq.hwRdPtr = pAdminDataFifoPtrReg->DSM_CQ_RPTR;
    pBuffInfo->cq.pHwRdPtr = (volatile uint32_t*)&(pAdminDataFifoPtrReg->DSM_CQ_RPTR);
    pBuffInfo->cq.fwPhaseTag = 1;

    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);

    pAdminDataFifoAddrReg->DSM_CQP_BADDR_ADMD = LOW32(queueBaseAxiAddr);
    pAdminDataFifoAddrReg->cqAdminDataFifoBaseAddr.b.DSM_CQP_BADDR_ADMD0 = LOW8(HIGH32(queueBaseAxiAddr));
    pAdminDataFifoSizeReg->DSM_CQP_SIZE_ADMD = queueSize - 1;
    pAdminDataFifoSizeReg->cqAdminDataFifoQueueSize.b.DSM_CQP_SIZE_ADMD0 = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the base address and size of Notification Queue in CQ pack.

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  pBuffInfo                 The pointer point to the memory(queue information memory + HW queue)
    @param[in]  buffSize                  Buffer Size = (sizeof(HalFwQueueMgr_t) + HW queue size),
                                          Buffer unit size is per Byte

    @return                               None
**/
//-----------------------------------------------------------------------------
static void SetNotificationQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize)
{
    volatile DsmCqNotificationFifoAddr_t* pNotificationFifoAddrReg = GetRegistersOfCqNotificationFifoAddr(packId);
    volatile DsmCqNotificationFifoSize_t* pNotificationFifoSizeReg = GetRegistersOfCqNotificationFifoSize(packId);
    volatile DsmCqNotificationFifoPtr_t* pNotificationFifoPtrReg = GetRegistersOfCqNotificationFifoPtr(packId);
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    uint32_t queueSize;

    pNotificationFifoPtrReg->DSM_CQ_RPTR = pNotificationFifoPtrReg->DSM_CQ_WPTR;
    if (rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_CQ_PTRP_EN)
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t) - 4;
        pBuffInfo->cq.enPtrPost = 1;
        pBuffInfo->cq.ptrPost0.wrPtr = pNotificationFifoPtrReg->DSM_CQ_WPTR;
        pBuffInfo->cq.ptrPost0.rdPtr = pNotificationFifoPtrReg->DSM_CQ_RPTR;
    }
    else
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t);
        pBuffInfo->cq.enPtrPost = 0;
        pBuffInfo->cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)&(pNotificationFifoPtrReg->DSM_CQ_WPTR);
    }
    queueSize = (buffSize - sizeof(HalFwQueueMgr_t)) / 4;
    pBuffInfo->cq.sig = HAL_QUEUE_SIG;
    pBuffInfo->cq.queueSize = queueSize;
    pBuffInfo->cq.fwRdPtr = pNotificationFifoPtrReg->DSM_CQ_RPTR;
    pBuffInfo->cq.hwRdPtr = pNotificationFifoPtrReg->DSM_CQ_RPTR;
    pBuffInfo->cq.pHwRdPtr = (volatile uint32_t*)&(pNotificationFifoPtrReg->DSM_CQ_RPTR);
    pBuffInfo->cq.fwPhaseTag = 1;

    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);

    pNotificationFifoAddrReg->DSM_CQP_BADDR_NOTI = LOW32(queueBaseAxiAddr);
    pNotificationFifoAddrReg->cqNotifFifoBaseAddrHigh.b.DSM_CQP_BADDR_NOTI0 = LOW8(HIGH32(queueBaseAxiAddr));
    pNotificationFifoSizeReg->DSM_CQP_SIZE_NOTI = queueSize - 1;
    pNotificationFifoSizeReg->cqNotifFifoQueueSizeHigh.b.DSM_CQP_SIZE_NOTI0 = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the base address and size of Error Queue in CQ pack.

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  pBuffInfo                 The pointer point to the memory(queue information memory + HW queue)
    @param[in]  buffSize                  Buffer Size = (sizeof(HalFwQueueMgr_t) + HW queue size),
                                          Buffer unit size is per DW

    @return                               None
**/
//-----------------------------------------------------------------------------
static void SetErrorQueueAddrAndSize(DsmSqCqPackId_t packId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize)
{
    volatile DsmCqErrorFifoAddr_t* pErrorFifoAddrReg = GetRegistersOfCqErrorFifoAddr(packId);
    volatile DsmCqErrorFifoSize_t* pErrorFifoSizeReg = GetRegistersOfCqErrorFifoSize(packId);
    volatile DsmCqErrorFifoPtr_t* pErrorFifoPtrReg = GetRegistersOfCqErrorFifoPtr(packId);
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    uint32_t queueSize;

    pErrorFifoPtrReg->DSM_CQ_RPTR = pErrorFifoPtrReg->DSM_CQ_WPTR;
    if (rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_CQ_PTRP_EN)
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t) - 4;
        pBuffInfo->cq.enPtrPost = 1;
        pBuffInfo->cq.ptrPost0.wrPtr = pErrorFifoPtrReg->DSM_CQ_WPTR;
        pBuffInfo->cq.ptrPost0.rdPtr = pErrorFifoPtrReg->DSM_CQ_RPTR;
    }
    else
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t);
        pBuffInfo->cq.enPtrPost = 0;
        pBuffInfo->cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)&(pErrorFifoPtrReg->DSM_CQ_WPTR);
    }
    queueSize = (buffSize - sizeof(HalFwQueueMgr_t)) / 4;
    pBuffInfo->cq.sig = HAL_QUEUE_SIG;
    pBuffInfo->cq.queueSize = queueSize;
    pBuffInfo->cq.fwRdPtr = pErrorFifoPtrReg->DSM_CQ_RPTR;
    pBuffInfo->cq.hwRdPtr = pErrorFifoPtrReg->DSM_CQ_RPTR;
    pBuffInfo->cq.pHwRdPtr = (volatile uint32_t*)&(pErrorFifoPtrReg->DSM_CQ_RPTR);

    pBuffInfo->cq.fwPhaseTag = 1;

    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);

    pErrorFifoAddrReg->DSM_CQP_BADDR_ERRM = LOW32(queueBaseAxiAddr);
    pErrorFifoAddrReg->cqErrFifoBaseAddrHigh.b.DSM_CQP_BADDR_ERRM0 = LOW8(HIGH32(queueBaseAxiAddr));
    pErrorFifoSizeReg->DSM_CQP_SIZE_ERRM = queueSize - 1;
    pErrorFifoSizeReg->cqErrFifoQueueSizeHigh.b.DSM_CQP_SIZE_ERRM0 = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the base address and size of Abort Request Queue

    @param[in]  abortId                   Abort Queue ID in the range of 0-3
    @param[in]  pBuffInfo                 The pointer point to the memory(queue information memory + HW queue)
    @param[in]  buffSize                  Buffer Size = (sizeof(HalFwQueueMgr_t) + HW queue size),
                                          Buffer unit size is per Byte

    @return     Error_t                   - cEcInvalidParameter: the parameter type is incorrect
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
static Error_t SetAbortReqQueueAddrAndSize(DsmAbortQueueId_t acqId, HalFwQueueMgr_t *pBuffInfo, uint32_t buffSize)
{
    DSM_ABORTQID_CHECK(acqId);

    volatile DsmArqFifoAddr_t *pArqFifoAddrReg = GetRegistersOfArqFifoAddr(acqId);
    volatile DsmArqFifoSize_t *pArqFifoSizeReg = GetRegistersOfArqFifoSize(acqId);
    volatile DsmArqFifoPtr_t *pArqFifoPtrReg = GetRegistersOfArqFifoPtr(acqId);
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    uint32_t queueSize;

    pArqFifoPtrReg->abortRequestQueue0WritePointer.b.DSM_ARQ_WPTR0 = pArqFifoPtrReg->abortRequestQueue0ReadPointer.b.DSM_ARQ_RPTR0;
    if (rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_SQ_PTRP_EN)
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t) - 4;
        pBuffInfo->sq.enPtrPost = 1;
        pBuffInfo->sq.ptrPost0.rdPtr = pArqFifoPtrReg->abortRequestQueue0ReadPointer.b.DSM_ARQ_RPTR0;
        pBuffInfo->sq.ptrPost0.wrPtr = pArqFifoPtrReg->abortRequestQueue0WritePointer.b.DSM_ARQ_WPTR0;
    }
    else
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t);
        pBuffInfo->sq.enPtrPost = 0;
        pBuffInfo->sq.noPtrPost.pHwRdPtr = (volatile uint32_t *)&(pArqFifoPtrReg->abortRequestQueue0ReadPointer.all);
    }
    queueSize = (buffSize - sizeof(HalFwQueueMgr_t)) / 4;
    pBuffInfo->sq.sig = HAL_QUEUE_SIG;
    pBuffInfo->sq.queueSize = queueSize;
    pBuffInfo->sq.fwWrPtr = pArqFifoPtrReg->abortRequestQueue0WritePointer.b.DSM_ARQ_WPTR0;
    pBuffInfo->sq.hwWrPtr = pArqFifoPtrReg->abortRequestQueue0WritePointer.b.DSM_ARQ_WPTR0;
    pBuffInfo->sq.pHwWrPtr = (volatile uint32_t *)&(pArqFifoPtrReg->abortRequestQueue0WritePointer.all);

    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);

    pArqFifoAddrReg->DSM_ARQ_BADDR0 = LOW32(queueBaseAxiAddr);
    pArqFifoAddrReg->abortRequestQueue0BaseAddressHigh.b.DSM_ARQ_BADDR0 = LOW8(HIGH32(queueBaseAxiAddr));
    pArqFifoSizeReg->b.DSM_ARQ_SIZE0 = queueSize - 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the base address and size of Abort Completion Queue

    @param[in]  abortId                   Abort Queue ID in the range of 0-3
    @param[in]  pBuffInfo                 The pointer point to the memory(queue information memory + HW queue)
    @param[in]  buffSize                  Buffer Size

    @return     Error_t                   - cEcInvalidParameter: the parameter type is incorrect
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
static Error_t SetAbortCmplQueueAddrAndSize(DsmAbortQueueId_t acqId, HalFwQueueMgr_t* pBuffInfo, uint32_t buffSize)
{
    DSM_ABORTQID_CHECK(acqId);

    volatile DsmAbortCqFifoAddr_t* pAbortCqFifoAddrReg = GetRegistersOfAbortCqFifoAddr(acqId);
    volatile DsmAbortCqFifoSize_t* pAbortCqFifoSizeReg = GetRegistersOfAbortCqFifoSize(acqId);
    volatile DsmAbortCqFifoPtr_t* pAbortCqFifoPtrReg = GetRegistersOfAbortCqFifoPtr(acqId);
    uint64_t queueBaseAddr;
    uint64_t queueBaseAxiAddr;
    uint32_t queueSize;

    pAbortCqFifoPtrReg->abortCq0ReadPointer.b.DSM_ACQ_RPTR0 = pAbortCqFifoPtrReg->abortCq0WritePointer.b.DSM_ACQ_WPTR0;
    if (rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_CQ_PTRP_EN)
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t) - 4;
        pBuffInfo->cq.enPtrPost = 1;
        pBuffInfo->cq.ptrPost0.wrPtr = pAbortCqFifoPtrReg->abortCq0WritePointer.b.DSM_ACQ_WPTR0;
        pBuffInfo->cq.ptrPost0.rdPtr = pAbortCqFifoPtrReg->abortCq0ReadPointer.b.DSM_ACQ_RPTR0;
    }
    else
    {
        queueBaseAddr = ((uint64_t)pBuffInfo) + sizeof(HalFwQueueMgr_t);
        pBuffInfo->cq.enPtrPost = 0;
        pBuffInfo->cq.noPtrPost.pHwWrPtr = (volatile uint32_t*)&(pAbortCqFifoPtrReg->abortCq0WritePointer.all);
    }
    queueSize = (buffSize - sizeof(HalFwQueueMgr_t)) / 4;
    pBuffInfo->cq.sig = HAL_QUEUE_SIG;
    pBuffInfo->cq.queueSize = queueSize;
    pBuffInfo->cq.fwRdPtr = pAbortCqFifoPtrReg->abortCq0ReadPointer.b.DSM_ACQ_RPTR0;
    pBuffInfo->cq.hwRdPtr = pAbortCqFifoPtrReg->abortCq0ReadPointer.b.DSM_ACQ_RPTR0;
    pBuffInfo->cq.pHwRdPtr = (volatile uint32_t*)&(pAbortCqFifoPtrReg->abortCq0ReadPointer.all);
    pBuffInfo->cq.fwPhaseTag = 1;

    queueBaseAxiAddr = HalCpu_GetAxiAddr(queueBaseAddr);

    pAbortCqFifoAddrReg->DSM_ACQ_BADDR0 = LOW32(queueBaseAxiAddr);
    pAbortCqFifoAddrReg->abortCq0BaseAddressHigh.b.DSM_ACQ_BADDR0 = LOW8(HIGH32(queueBaseAxiAddr));
    pAbortCqFifoSizeReg->b.DSM_ACQ_SIZE0 = queueSize - 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable the tick timer and resolution timer

    @param[in]  tickSel                   Tick timer selection in the range of 0-16
    @param[in]  isEnable                  Enable the timer
                                          - FALSE: Disable
                                          - TRUE: Enable

    @return     Error_t                   - cEcInvalidParameter: the parameter type is incorrect
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_EnableDsmTickTimer(DsmTickTimerSel_t tickSel, bool isEnable)
{
    DSM_TIMERID_CHECK(tickSel);

    *((volatile uint32_t *)&rDsm.resolutionTickTimerCfg.all) &= (~(BIT(tickSel)));
    *((volatile uint32_t *)&rDsm.resolutionTickTimerCfg.all) |= ((isEnable) ? BIT(tickSel) : 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Reset the tick timer and resolution timer

    @param[in]  tickSel                   Tick timer selection in the range of 0-16

    @return     Error_t                   - cEcInvalidParameter: the parameter type is incorrect
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ResetDsmTickTimer(DsmTickTimerSel_t tickSel)
{
    DSM_TIMERID_CHECK(tickSel);

    *((volatile uint32_t *)&rDsm.resolutionTickTimerControl.all) &= (~(BIT(tickSel)));
    *((volatile uint32_t *)&rDsm.resolutionTickTimerControl.all) |= BIT(tickSel);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set threshold of the tick timer and resolution timer

    @param[in]  tickSel                   Tick timer selection in the range of 0-16
    @param[in]  threshold                 Timer threshold
                                          - Resolution Timer: Unit is clock cycle
                                          - Tick Timer 0~15: Unit is Resolution timer pulse

    @return     Error_t                   - cEcInvalidParameter: the parameter type is incorrect
                                          - cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetDsmTickTimerThreshold(DsmTickTimerSel_t tickSel, uint32_t threshold)
{
    DSM_TIMERID_CHECK(tickSel);

    if (tickSel == cDsmTickTimerResolution)
    {
        rDsm.resolutionTimerThrDsmRsoTimeThr = threshold;
    }
    else
    {
        rDsm.tickTimer0Thr[tickSel].b.DSM_TICK_TIME_THR0 = LOW16(threshold);

    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get/Set ECT CAM data for debugging purpose

    @param[in]  pData                   The data to be set or got
    @param[in]  addr                    ECT CAM Access Address
    @param[in]  isRead                  Read or Write
                                        - FALSE: Write
                                        - TRUE : Read

    @return     Error_t                 cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_AimEctCpuAccess(uint32_t* pData, uint8_t addr, bool isRead)
{
    DSM_POINTER_CHECK_RET_ERR(pData);

    //Step1. Enable CPU access
    rDsm.auInformationMemoryEctLookupTableCpuAccessEnable.b.DSM_AIM_ELT_CPU_ACC_CTRL_EN = TRUE;
    rDsm.auInformationMemoryEctLookupTableCpuAccessAddress.b.DSM_AIM_ELT_CPU_ACC_CTRL_ADDR = addr & 0x7F;

    //Step2. read or write data
    if (isRead)
    {
        *pData = rDsm.auInformationMemoryEctLookupTableCpuAccessDataDsmAimEltCpuAccData;
    }
    else
    {
        rDsm.auInformationMemoryEctLookupTableCpuAccessDataDsmAimEltCpuAccData = *pData;
    }

    //Step3. Disable CPU access
    rDsm.auInformationMemoryEctLookupTableCpuAccessEnable.b.DSM_AIM_ELT_CPU_ACC_CTRL_EN = FALSE;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get/Set Skip FIFO data for debugging purpose

    @param[in]  pData0                  The low data to be set or got
    @param[in]  pData1                  The high data to be set or got
    @param[in]  addr                    Skip FIFO access address
    @param[in]  isRead                  Read or Write
                                        - FALSE: Write
                                        - TRUE : Read

    @return     Error_t                 cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SkipFifoCpuAccess(uint32_t *pData0, uint32_t *pData1, uint8_t addr, bool isRead)
{
    DSM_POINTER_CHECK_RET_ERR(pData0);
    DSM_POINTER_CHECK_RET_ERR(pData1);

    //Step1. Enable CPU access
    rDsm.skipFifoCamCpuAccessEnable.b.DSM_SKIP_FIFO_CAM_CPU_ACC_EN = TRUE;
    rDsm.skipFifoCamAccessAddress.b.DSM_SKIP_FIFO_CAM_ADDR = addr;

    //Step2. read or write data
    if (isRead)
    {
        *pData0 = rDsm.skipFifoCamDataLowDsmSkipFifoCamData0;
        *pData1 = rDsm.skipFifoCamDataHighDsmSkipFifoCamData1;
    }
    else
    {
        rDsm.skipFifoCamDataLowDsmSkipFifoCamData0 = *pData0;
        rDsm.skipFifoCamDataHighDsmSkipFifoCamData1 = *pData1;
    }

    //Step3. Disable CPU access
    rDsm.skipFifoCamCpuAccessEnable.b.DSM_SKIP_FIFO_CAM_CPU_ACC_EN = FALSE;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Dealloate AIM data entry

    @param[in]  dCmdId                  The DCMD ID to be deallocated in AIM
    @param[in]  cqId                    The completion queue pack ID for notification
    @param[in]  isNotification          Notification
                                        - FALSE: don't send notification
                                        - TRUE : send notification

    @return                             None
**/
//-----------------------------------------------------------------------------
MODULE_SECTION_ITCM
void HalDsm_SetAimDeallcData(uint16_t dCmdId, uint8_t cqId, bool isNotification)
{
    rDsm.dsmAimDeallocationData.all = ((isNotification << 31) | (cqId << 24) | dCmdId);
}

//-----------------------------------------------------------------------------
/**
    @brief Get AIM Deallocation FIFO Status

    @param[in]  pAvailCnt               AIM Deallocation FIFO Avail Counter
    @param[in]  pRptr                   AIM Deallocation FIFO READ Pointer
    @param[in]  pWptr                   AIM Deallocation FIFO Write Pointer

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_GetAimDeallcStatus(uint8_t* pAvailCnt, uint8_t* pRptr, uint8_t* pWptr)
{
    uint32_t error = cEcNoError;

    if(pAvailCnt == NULL || pRptr == NULL || pWptr == NULL)
    {
        return cEcInvalidParameter;
    }

    *pAvailCnt = (uint8_t)rDsm.dsmAimDeallocationFifoPointerCounter.b.DSM_AIM_DEA_ACNT;
    *pRptr = (uint8_t)rDsm.dsmAimDeallocationFifoPointerCounter.b.DSM_AIM_DEA_RPTR;
    *pWptr = (uint8_t)rDsm.dsmAimDeallocationFifoPointerCounter.b.DSM_AIM_DEA_WPTR;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Enable or disable FCT release AIM entry when there is AUX Miscompare Error.

    @param[in] enDisable         TRUE: AIM not released for AUX Mis Compare
                                 FALSE: AIM is released for AUX Mis Compare

    @return     None
**/
//-----------------------------------------------------------------------------
void HalDsm_EnDisableRelAimEntryForAuxMisComp(bool enDisable)
{
    rDsm.dsmErrorControlForReadError.b.AIM_NRLS_AUX_MIS_CMP_EN = (enDisable) ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Read/Write AIM LUT for debugging purpose

    @param[in]  pData                   The data to be set or got
    @param[in]  addr                    AIM LUT Access Address
    @param[in]  isRead                  Read or Write
                                        - FALSE: Write
                                        - TRUE : Read

    @return     Error_t                 cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_AimLutCpuAccess(uint32_t* pData, uint32_t addr, bool isRead)
{
    uint8_t waitTimeTick = 10;
    uint32_t tickCount = 0;
    DSM_POINTER_CHECK_RET_ERR(pData);

    //Step1. Enable CPU access
    rDsm.auInformationMemoryLookupTableCpuAccessEnable.b.DSM_AIM_ALT_CPU_ACC_CTRL_EN = TRUE;
    rDsm.auInformationMemoryLookupTableCpuAccessAddress.b.DSM_AIM_ALT_CPU_ACC_CTRL_ADDR = addr & 0xFFF;

    //Step2. optional if latency is more than 10 clock cycles.
    while (tickCount++ <= waitTimeTick); //Do nothing

    //Step3. read or write data
    if (isRead)
    {
        *pData = rDsm.auInformationMemoryLookupTableCpuAccessDataDsmAimAltCpuAccData;
    }
    else
    {
        rDsm.auInformationMemoryLookupTableCpuAccessDataDsmAimAltCpuAccData = *pData;
    }

    //Step4. Disable CPU access
    rDsm.auInformationMemoryLookupTableCpuAccessEnable.b.DSM_AIM_ALT_CPU_ACC_CTRL_EN = FALSE;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable abort queue

    @param[in]  queueType               Abort Request Queue or Abort Completion Queue
    @param[in]  enable                  Disable or Enable the queue
                                        - FALSE: Disable
                                        - TRUE : Enable
    @param[in]  bitMap                  Disable or Enable the queue id bitmap
                                        bit0:Abort Request Queue or Abort Completion Queue 0
                                        bit1:Abort Request Queue or Abort Completion Queue 1
                                        bit2:Abort Request Queue or Abort Completion Queue 2
                                        bit3:Abort Request Queue or Abort Completion Queue 3

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcHalFctDsmInvalidQueueType
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_EnableAbortQueue(DsmQueueType_t queueType, bool enable, uint32_t bitMap)
{
    Error_t error = cEcNoError;

    if(bitMap >= BIT(4))
    {
        return cEcInvalidParameter;
    }

    switch (queueType)
    {
        case cDsmAbortReqQueue:
            if (!enable)
            {
                rDsm.abortRequestQueueConfig.all &= ~bitMap;
            }
            else
            {
                rDsm.abortRequestQueueConfig.all &= ~bitMap;
                rDsm.abortRequestQueueConfig.all |= bitMap;
            }
            break;

        case cDsmAbortCmplQueue:
            if (!enable)
            {
                rDsm.abortCqConfig.all &= ~bitMap;
            }
            else
            {
                rDsm.abortCqConfig.all &= ~bitMap;
                rDsm.abortCqConfig.all |= bitMap;
             }
            break;

        default:
            error = cEcHalFctDsmInvalidQueueType;
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief reset abort queue

    @param[in]  queueType               Abort Request Queue or Abort Completion Queue
    @param[in]  bitMap                  Reset the queue id bitmap
                                        bit0:Abort Request Queue or Abort Completion Queue 0
                                        bit1:Abort Request Queue or Abort Completion Queue 1
                                        bit2:Abort Request Queue or Abort Completion Queue 2
                                        bit3:Abort Request Queue or Abort Completion Queue 3

    @return     Error_t                 The Error code
                                        - cEcHalFctDsmInvalidQueueType:invalid parameter queueType
                                        - cEcInvalidParameter: invalid parameter bitMap
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ResetAbortQueue(DsmQueueType_t queueType, uint32_t bitMap)
{
    Error_t error = cEcNoError;

    if(bitMap >= BIT(4))
    {
        return cEcInvalidParameter;
    }
    switch (queueType)
    {
        case cDsmAbortReqQueue:
            rDsm.abortRequestQueueControl.all |= bitMap;
            break;

        case cDsmAbortCmplQueue:
            rDsm.abortCqControl.all |= bitMap;
            break;

        default:
            error = cEcHalFctDsmInvalidQueueType;
            break;
    }

    return error;
}
//-----------------------------------------------------------------------------
/**
    @brief Get valid counter per abort queue ID

    @param[in]  qId                     Abort Queue ID

    @return                             The number of valid counter
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetAbortCqVcnt(DsmAbortQueueId_t qId)
{
    DSM_ABORTQID_CHECK(qId);

    return GET_BITS(rDsm.abortCqValidCounter.all, (qId * 8) + 7, qId * 8);
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    @brief Get abort request or completion queue interrupt

    @param[in]  queueType               Abort Queue type
                                        - cDsmAbortReqQueue
                                        - cDsmAbortCmplQueue

    @return                             The interrupt data
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetAbortRqCqInt(DsmQueueType_t queueType)
{
    uint32_t interrupt = 0;

    if (queueType == cDsmAbortReqQueue)
    {
        interrupt = rDsm.abortRequestQueueIntr.b.DSM_ARQ_INTR_QERR & (~rDsm.abortRequestQueueIntrMask.b.DSM_ARQ_INTR_MSK);
    }
    else if (queueType == cDsmAbortCmplQueue)
    {
        interrupt = rDsm.abortCqIntr.b.DSM_ACQ_INTR_STT & (~rDsm.abortCqIntrMask.b.DSM_ACQ_INTR_MSK);
    }
    else
    {
        interrupt = 0;
    }

    return interrupt;
}

//-----------------------------------------------------------------------------
/**
    @brief Set DSM abort request time out limit and timer tick select

    @param[in]  tickSel                 Select the tick timer
    @param[in] timeoutThr               The global time limit for abort request queues

    @return     Error_t                 cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_AbortRequestTimeOutSetting(DsmTickTimerSel_t tickSel, uint32_t timeoutThr)
{
    Error_t error = cEcNoError;

    rDsm.abortBitmapConfig.b.DSM_ABTM_ABM_CFG_TICK_TIME_SEL = tickSel;
    rDsm.abortRequestQueueTimeLimit.b.DSM_ABTM_ARQ_TML = timeoutThr;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Skipped FIFO Memory settings

    @param[in]  upperBound              Upper bound of skipped fifo statistic memory
    @param[in]  lowerBound              Lower bound of skipped fifo statistic memory
    @param[in]  isNotify                Disable or Enable the notification
                                        - FALSE: Disable notification
                                        - TRUE : Enable notification

    @return     Error_t                 The Error code
                                        - cEcIllegalRequest
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetSkipFifoNoti(uint8_t upperBound, uint8_t lowerBound, bool isNotify)
{
    uint32_t error = cEcNoError;

    if (upperBound <= lowerBound)
    {
        error = cEcIllegalRequest;
    }
    else
    {
        rDsm.skippedFifoStatisticMemoryNotifBound.b.DSM_SDM_STM_NOTI_UB = upperBound;
        rDsm.skippedFifoStatisticMemoryNotifBound.b.DSM_SDM_STM_NOTI_LB = lowerBound;
        rDsm.skippedFifoStatisticMemoryCfg.b.DSM_SDM_CFG_STM_EN = isNotify;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure available number of active lun job processor by channel

    @param[in]  channel                 Channel number (0 - 15)
    @param[in]  numOfActLunJobProc      Available number of active lun job processor for certain channel

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetNumOfActiveLjp(uint32_t channel, uint32_t numOfActLunJobProc)
{
    DSM_CHANNEL_CHECK(channel);
    uint32_t error = cEcNoError;
    uint32_t chShift = (channel % 8) * 4;
    uint32_t baseAddr = (uint32_t)&rDsm.dsmLunAvailCounterNumberOfActiveLunJobProcessor0[0];
    *((volatile uint32_t *)(baseAddr + (channel / 8) * sizeof(uint32_t))) &= ~(0xF << chShift);
    *((volatile uint32_t *)(baseAddr + (channel / 8) * sizeof(uint32_t))) |= GET_BITS(numOfActLunJobProc, 3, 0) << chShift;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Number of jobs can be stored in job memory per channel, this value must be less than
    or equal to rNfid[channel].nfidJobMemoryEntry.b.NFID_JBM_NUM_ETR.

    @param[in]  channel                 Channel number (0 - 15)
    @param[in]  numOfJobMem             Number of jobs can be stored in job memory for certain channel

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetJobNumInJobMem(uint32_t channel, uint32_t numOfJobMem)
{
    DSM_CHANNEL_CHECK(channel);
    uint32_t error = cEcNoError;
    uint32_t chShift = (channel % 8) * 3;
    uint32_t baseAddr = (uint32_t)&rDsm.lunAvailCounterTotalNumberOfJobMemoryEntry0[0];
    *((volatile uint32_t *)(baseAddr + (channel / 8) * sizeof(uint32_t))) &= ~(0x7 << chShift);
    *((volatile uint32_t *)(baseAddr + (channel / 8) * sizeof(uint32_t))) |= GET_BITS(numOfJobMem, 2, 0) << chShift;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Number of Available Job Slot for each LUN Job Processor.

    @param[in]  numOfJs                 Number of available job slots for each LUN Job Processor
                                        This is a 0's based value. 0h: 1 slot; 1h: 2 slots; ..... 8h: 9 slots. 9h-Fh: Reserved.
                                        The maximum number of Available Job Slot is 8h.

    @return     Error_t                 The Error code
                                        - cEcOutOfRange
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetNumberOfAvailJobSlot(uint32_t numOfJs)
{
    uint32_t error = cEcNoError;

    if (numOfJs > 9)
    {
        error = cEcOutOfRange;
    }
    else
    {
        rDsm.lunAvailCounterNumberOfAvailableJobSlot.b.DSM_LAC_NUM_AJS = GET_BITS(numOfJs, 3, 0);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure STDM settings.

    @param[in]  isLock                  Lock STDM
                                        - FALSE: No lock
                                        - TRUE : lock

    @return                             None
**/
//-----------------------------------------------------------------------------
void HalDsm_SetStdmLock(bool isLock)
{
    rDsm.startDescManagerControl.b.DSM_STDM_CTRL_LOCK = isLock;
}

//-----------------------------------------------------------------------------
/**
    @brief DSM Top Channel Mapping configuration

    @param[in]  channel                 The logical channel
    @param[in]  chMapTable              The mapped physical channel

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetChannelMapTable(uint32_t channel, uint32_t chMapTable)
{
    DSM_CHANNEL_CHECK(channel);
    uint32_t chShift = (channel % 8) * 4;
    uint32_t baseAddr = (uint32_t)&rDsm.dsmTopChannelMappingTableCh07[0];
    *((volatile uint32_t *)(baseAddr + (channel / 8) * sizeof(uint32_t))) &= ~(0xF << chShift);
    *((volatile uint32_t *)(baseAddr + (channel / 8) * sizeof(uint32_t))) |= GET_BITS(chMapTable, 3, 0) << chShift;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief DSM setup host LBA data queue entry size and AUX data queue entry size

    @param[in]  channel                 The logical channel
    @param[in]  chMapTable              The mapped physical channel

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetLbaAndAuxQueueEntrySize(DsmHlbaQueueSize_t hlbaQueueEntrySize, DsmAuxQueueSize_t auxQueueEntrySize)
{
    if (hlbaQueueEntrySize >= cDsmHlbaQueueEntrySizeEnd || auxQueueEntrySize >= cDsmAuxQueueEntrySizeEnd)
    {
        return cEcInvalidParameter;
    }

    rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_AUX_QES = auxQueueEntrySize;
    rDsm.interactionQueueGlobalCfg.b.DSM_QUE_ITA_CFG_LBA_QES = hlbaQueueEntrySize;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Submission Queue pack enable or disable

    @param[in]  sqId                    Submission queue pack id
    @param[in]  isEnable                Enable or Disable the submission queue pack.
                                        - TRUE  : Enable
                                        - FALSE : Disable

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SqPackResume(DsmSqCqPackId_t sqId, bool isEnable)
{
    uint32_t error = cEcNoError;

    *((volatile uint32_t *)&rDsm.sqPackCfg.all) &= ~(1 << sqId);
    *((volatile uint32_t *)&rDsm.sqPackCfg.all) |= ((isEnable) ? 1 : 0) << sqId;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to reset the SQ/CQ Pack read and write pointer to 0. SQ resume is used when DSM hit SQ pack AXI read error.
    After resume,DSM will re-fetch descriptor from SQ pack again. FW can reset the pointer if FW want DSM to read from
    entry 0. Otherwise, FW don't need to.

    @param[in]  queuePack                 0:SQ, 1:CQ, other:invalid
    @param[in]  packId                    SQ/CQ ID:[0-11], ARQ ID:[0-3]
    @param[in]  enDisable                 TRUE: reset read and write pointer associated the packId
                                          FALSE: not reset

    @return     Error_t                   cEcInvalidParameter: invalid packId number
                                          cEcHalFctDsmInvalidPackType: invalid packId type
                                          cEcNoError: Configuration scceed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ResetSqCqRdAndWrPtr(DsmQueueCategory_t queuePack, DsmSqCqPackId_t packId, bool enDisable)
{
    Error_t error = cEcNoError;

    if(cDsmPackTypeSq == queuePack)
    {
        DSM_PACKID_CHECK(packId);
        if (enDisable)
        {
            BIT_SET(rDsm.sqPackControl.all, (1<<packId));
        }
        else
        {
            BIT_CLR(rDsm.sqPackControl.all, (1<<packId));
        }
    }
    else if(cDsmPackTypeCq == queuePack) //completion queue
    {
        DSM_PACKID_CHECK(packId);
        if (enDisable)
        {
            BIT_SET(rDsm.cqPackControl.all, (1<<packId));
        }
        else
        {
            BIT_CLR(rDsm.cqPackControl.all, (1<<packId));
        }
    }
    else
    {
        error = cEcHalFctDsmInvalidPackType;
    }
    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Completion Queue and Error Queue enable or disable

    @param[in]  cqId                    Completion queue pack id
    @param[in]  isEnable                Enable or Disable the submission queue pack.
                                        - TRUE  : Enable
                                        - FALSE : Disable
    @param[in]  isCompQueue             Conduct operation on completion queue or error queue.
                                        - TRUE  : Conduct operation on Error Queue: [11: 0]
                                        - FALSE : Conduct operation on COMP Queue: [27:16]

    @return     Error_t                 The Error code
                                        - cEcInvalidParameter
                                        - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetCqPackErrQueueEnable(DsmSqCqPackId_t cqId, bool isEnable, bool isErrQueue)
{
    uint32_t error = cEcNoError;

    *((volatile uint32_t *)&rDsm.cqPackCfg1.all) &= ~(((isEnable) ? 1 : 0) << ((isErrQueue) ? cqId + 16 : cqId));
    *((volatile uint32_t *)&rDsm.cqPackCfg1.all) |= (((isEnable) ? 1 : 0) << ((isErrQueue) ? cqId + 16 : cqId));

    return error;
}

//----------------------------------------------------------------------------------
/**
    @brief Skip Descriptor Manager Statistic notification associate CQ for channel 0-7,8-15

    @param[in]  cqCh0to7                  The associate CQ for channel 0 - 7.
    @param[in]  cqCh8to15                 The associate CQ for channel 8 - 15.

    @return                               None
**/
//----------------------------------------------------------------------------------
void HalDsm_SetSdmStatNotiAcq(uint32_t cqCh0to7, uint32_t cqCh8to15)
{
    rDsm.dsmSdmStmNotiAcq0[0].all = cqCh0to7;
    rDsm.dsmSdmStmNotiAcq0[1].all = cqCh8to15;
}

//-----------------------------------------------------------------------------
/**
    @brief This register is used to disable LUN Available Counter auto-triggering Skip
    Descriptor Manager to release descriptors.This register is for debugging purpose only.

    @param[in] enDisable                        Enable or Disable LAC flush
                                                true: Disable
                                                false: Enable
    @return None
**/
//-----------------------------------------------------------------------------
void HalDsm_EnDisableLunAvailableCounterFlush(bool enDisable)
{
    rDsm.lunAvailableCounterCfg.b.DSM_LAC_FLUSH_DIS = (enDisable) ? 1 : 0;
}

//-----------------------------------------------------------------------------
/**
    @brief This register is used to enable or disable DSM.CSM abort NFID when ECU detects error for Read for 1333 B0

    @param[in] enDisable                        Enable or Disable DSM.CSM abort NFID when ECU detects error for Read
                                                true: Enable
                                                false: Disable
    @return None
**/
//-----------------------------------------------------------------------------
void HalDsm_EnDisableCsmAbortNfidForReadErrDetected(bool enDisable)
{
    rDsm.dsmErrorControlForReadError.b.DSM_CSM_CFG_ECU_RCOE = (enDisable) ? 0 : 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Get DSM Submission Queue Pack Interrupt status,This register is set when
    a SQ Pack encounters AXI read error.when call API HalDsm_SqPackResume, this
    interrupt status will be cleared. if firmware want to get more information, call
    API HalDsm_GetReadAxiErrorStatus.

    @param[in] None

    @return    uint32_t                         Interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetSqIntStatus(void)
{
    return rDsm.dsmSqpIntrStatus.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Read Axi Error Status

    @param[in] None

    @return    uint32_t        Read Axi Error Status
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetReadAxiErrorStatus(void)
{
    return rDsm.axiReadErrorStatus.all;
}

//-----------------------------------------------------------------------------
/**
    @brief DSM Submission Queue Pack Interrupt mask

    @param[in] sqId                      Pack ID in the range of 0-11
    @param[in] isMask                    Mask the submission queue pack Interrupt.
                                         - TRUE  : mask
                                         - FALSE : not mask

    @return     Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetSqIntMask(DsmSqCqPackId_t sqId, bool isMask)
{
    *((volatile uint32_t *)&rDsm.dsmSqpIntrStatusQueueErrorMask.all) &= ~(1 << sqId);
    *((volatile uint32_t *)&rDsm.dsmSqpIntrStatusQueueErrorMask.all) |= ((isMask) ? 1 : 0) << sqId;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get DSM Completion Queue Pack Interrupt status,This register is set when
    a SQ Pack encounters AXI write error.call API HalDsm_SetCqPackErrQueueEnable to
    clear the interrupt status.If want get more error information, call API HalDsm_GetCqPackError

    @param[in] None

    @return    uint32_t                         Interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetCqIntStatus(void)
{
    return rDsm.dsmCqpIntrStatusQueueError.all;
}

//-----------------------------------------------------------------------------
/**
    @brief DSM Completion Queue Pack Interrupt mask

    @param[in] cqId                      Pack ID in the range of 0-11
    @param[in] isMask                    Mask the Completion queue pack Interrupt.
                                         - TRUE  : mask
                                         - FALSE : not mask

    @return     Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetCqIntMask(DsmSqCqPackId_t cqId, bool isMask)
{
    *((volatile uint32_t *)&rDsm.dsmCqpIntrStatusQueueErrorMask.all) &= ~(1 << cqId);
    *((volatile uint32_t *)&rDsm.dsmCqpIntrStatusQueueErrorMask.all) |= ((isMask) ? 1 : 0) << cqId;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief used to control the AXI burst size that DSM will use to fetch descriptors. It
    need be bigger than or equal to the max descriptor size (in DW)

    @param[in] dwCount                   maximum burst lengh,valid range is 11 DWs ~21 DWs

    @return    Error_t                   The Error code
                                         - cEcInvalidParameter
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetAxiBurstLenDescQueue(uint32_t dwCount)
{
    if((dwCount < 11) || (dwCount > 21))
    {
        return cEcInvalidParameter;
    }
    rDsm.dsmIntfCfg.b.DSM_DES_MAX_BURST_SIZE = dwCount;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get DSM Completion Queue Pack Error.When CQ Pack encounters AXI write error,
    the HW sets the bit when it detect error regarding to the corresponding queue.

    @param[in] None

    @return    uint32_t                         correspond cq
                                                - 1: Track Completion Queue error
                                                - 2: Error Queue error
                                                - 4: Notification Queue error
                                                - 8: AUX Extraction Queue error
                                                - 16: Admin Queue error
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetCqPackError(void)
{
    return rDsm.cqPackQueueErrorVector.b.DSM_CQP_QERR_VEC;
}

//-----------------------------------------------------------------------------
/**
    @brief Get DSM Track Completion Queue data when enable register reproting mode.

    @param[in] None

    @return    DsmTrackCompletionEntry_t        track completion queue data
**/
//-----------------------------------------------------------------------------
DsmTrackCompletionEntry_t HalDsm_GetTrkCmplQueueDataRrm(void)
{
    return (DsmTrackCompletionEntry_t)rDsm.trackCqDataRegisterReportingDsmCqpRrmDataTrkcData;
}

//-----------------------------------------------------------------------------
/**
    @brief Get DSM Error Queue data when enable register reproting mode.

    @param[in] None

    @return    Error_t          cEcNoError: get Error queue data succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_GetErrorQueueDataRrm(DsmErrorEntry_t *pErrQueueData)
{
    pErrQueueData->dw[0] =  rDsm.errorQueueDataRegisterReportingRow0DsmCqpRrmDataErrm0;
    pErrQueueData->dw[1] =  rDsm.errorQueueDataRegisterReportingRow1DsmCqpRrmDataErrm1;
    pErrQueueData->dw[2] =  rDsm.errorQueueDataRegisterReportingRow2DsmCqpRrmDataErrm2;
    pErrQueueData->dw[3] =  rDsm.errorQueueDataRegisterReportingRow3DsmCqpRrmDataErrm3;
    pErrQueueData->dw[4] =  rDsm.errorQueueDataRegisterReportingRow4DsmCqpRrmDataErrm4;
    pErrQueueData->dw[5] =  rDsm.errorQueueDataRegisterReportingRow5DsmCqpRrmDataErrm5;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the skip descriptor memory power Control.This is not used for regular FW sequence, but it contains
    memory shut down mode, sleep mode, etc which are controls to the memory for power down.

    @param[in] isUsePreSetValue          Use pre-defined RTSEL/WTSEL values or not
                                         true:use pre-defined RTSEL/WTSEL values
                                         false:not use pre-defined RTSEL/WTSEL values
    @param[in] rtselValue                RTSEL value
    @param[in] wtselValue                WTSEL value
    @param[in] memoryMode                memory mode select
                                         - cDsmMemorySleepMode:select sleep mode
                                         - cDsmMemoryDeepSleepMode:select deep sleep mode
                                         - cDsmMemoryShutDownMode:select shut down mode
    @param[in] enable1BitErrReport       enable skip memory 1 bit error report
                                         true:enable
                                         false:disable

    @return    Error_t                   cEcInvalidParameter: invalid memory power mode
                                         cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ConfigureSkipDescriptorMemoryPowerCtrl(bool isUsePreSetValue, uint32_t rtselValue, uint32_t wtselValue, DsmMemoryModeSel_t memoryMode, bool enable1BitErrReport)
{
    Error_t error = cEcNoError;

    rDsm.skipDescMemoryPowerControl.b.DSM_MEM_SKIP_MEM_EXT_WRTC_EN = ((isUsePreSetValue == true) ? 1 : 0);
    if(isUsePreSetValue == FALSE)
    {
        rDsm.skipDescMemoryPowerControl.b.DSM_MEM_SKIP_MEM_RTSEL = rtselValue;
        rDsm.skipDescMemoryPowerControl.b.DSM_MEM_SKIP_MEM_WTSEL = wtselValue;
    }
    //clear the current memory mode
    rDsm.skipDescMemoryPowerControl.all &=~(7 << 5);
    //configure the memory mode
    switch(memoryMode)
    {
        case cDsmMemorySleepMode:
            rDsm.skipDescMemoryPowerControl.b.DSM_MEM_SKIP_MEM_SLP = 1;
            break;
        case cDsmMemoryDeepSleepMode:
            rDsm.skipDescMemoryPowerControl.b.DSM_MEM_SKIP_MEM_DSLP = 1;
            break;
        case cDsmMemoryShutDownMode:
            rDsm.skipDescMemoryPowerControl.b.DSM_MEM_SKIP_MEM_SD = 1;
            break;
        default:
            error = cEcInvalidParameter;
            break;
    }
    rDsm.skipDescMemoryPowerControl.b.DSM_MEM_SKIP_MEM_1BEN = ((enable1BitErrReport == true) ? 1 : 0);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the skip descriptor memory access.This access method is designed for debugging
    purpose. The firmware shall not access the Skipped Descriptor Memory when there is on-going traffic.
    After configuration, firmware can call API HalDsm_GetSkipDescriptorMemoryData/HalDsm_WriteSkipDescriptorMemoryData
    to write/read data.

    @param[in] enable                    enable CPU access for Skip Descriptor Memory
                                         true:enable
                                         false:disable
    @param[in] accessDirection           access Direction
                                         0:read
                                         1:write
    @param[in] enAddrAutoIncrement       enable Access Address Automatic Increment
                                         true:enable
                                         false:disable
    @param[in] accessAddr                CPU access address for Skip Descriptor Memory

    @return    Error_t                   cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SkipDescriptorMemoryCpuAccess(bool enable, uint32_t accessDirection, bool enAddrAutoIncrement, uint32_t accessAddr)
{
    Error_t error = cEcNoError;

    rDsm.skipDescMemoryControls.b.DSM_MEM_SKIP_MEM_CPU_ACC_EN = ((enable == true) ? 1 : 0);
    if(enable == true)
    {
        rDsm.skipDescMemoryControls.b.DSM_MEM_SKIP_MEM_CPU_WR1_RD0 = accessDirection;
        rDsm.skipDescMemoryControls.b.DSM_MEM_SKIP_MEM_CPU_ADDR_AUTO_INC = ((enAddrAutoIncrement == true) ? 1 : 0);
        rDsm.skipDescMemoryControls.b.DSM_MEM_SKIP_MEM_CPU_ACC_ADDR = GET_BITS(accessAddr, 11, 0);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief when direction is read. get the Skip Descriptor Memory Data.

    @param[in] none

    @return    uint64_t                  data in Skip Descriptor Memory
**/
//-----------------------------------------------------------------------------
uint64_t HalDsm_GetSkipDescriptorMemoryData(void)
{
    uint64_t data = 0;

    data = MAKE_U64(rDsm.skipDescMemoryDataHigh.b.DSM_MEM_SKIP_MEM_CPU_ACC_DATA_HIGH, rDsm.skipDescMemoryDataLowDsmMemSkipMemCpuAccDataLow);

    return data;
}

//-----------------------------------------------------------------------------
/**
    @brief when direction is write. set the Skip Descriptor Memory Data.

    @param[in] data                     data to write into Skip Descriptor Memory

    @return    Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_WriteSkipDescriptorMemoryData(uint64_t data)
{
    rDsm.skipDescMemoryDataLowDsmMemSkipMemCpuAccDataLow = LOW32(data);
    rDsm.skipDescMemoryDataHigh.b.DSM_MEM_SKIP_MEM_CPU_ACC_DATA_HIGH = LOW8(HIGH32(data));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the RAID buffer memory power Control.This is not used for regular FW sequence, but it contains
    memory shut down mode, sleep mode, etc which are controls to the memory for power down.

    @param[in] isUsePreSetValue          Use pre-defined RTSEL/WTSEL values or not
                                         true:use pre-defined RTSEL/WTSEL values
                                         false:not use pre-defined RTSEL/WTSEL values
    @param[in] rtselValue                RTSEL value
    @param[in] wtselValue                WTSEL value
    @param[in] memoryMode                memory mode select
                                         - cDsmMemorySleepMode:select sleep mode
                                         - cDsmMemoryDeepSleepMode:select deep sleep mode
                                         - cDsmMemoryShutDownMode:select shut down mode

    @return    Error_t                   cEcInvalidParameter: invalid memory power mode
                                         cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ConfigureRaidBufferMemoryPowerCtrl(bool isUsePreSetValue, uint32_t rtselValue, uint32_t wtselValue, DsmMemoryModeSel_t memoryMode)
{
    Error_t error = cEcNoError;

    rDsm.raidBufferIdMemoryControls.b.DSM_MEM_RAID_BUF_ID_MEM_EXT_WRTC_EN = ((isUsePreSetValue == true) ? 1 : 0);
    if(isUsePreSetValue == FALSE)
    {
        rDsm.raidBufferIdMemoryControls.b.DSM_MEM_RAID_BUF_ID_MEM_RTSEL = rtselValue;
        rDsm.raidBufferIdMemoryControls.b.DSM_MEM_RAID_BUF_ID_MEM_WTSEL = wtselValue;
    }
    //clear the current memory mode
    rDsm.raidBufferIdMemoryControls.all &=~(7 << 21);
    //configure the memory mode
    switch(memoryMode)
    {
        case cDsmMemorySleepMode:
            rDsm.raidBufferIdMemoryControls.b.DSM_MEM_RAID_BUF_ID_MEM_SLP = 1;
            break;
        case cDsmMemoryDeepSleepMode:
            rDsm.raidBufferIdMemoryControls.b.DSM_MEM_RAID_BUF_ID_MEM_DSLP = 1;
            break;
        case cDsmMemoryShutDownMode:
            rDsm.raidBufferIdMemoryControls.b.DSM_MEM_RAID_BUF_ID_MEM_SD = 1;
            break;
        default:
            error = cEcInvalidParameter;
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the RAID buffer memory access.This access method is designed for debugging purpose.
    After configuration, firmware can call API HalDsm_GetRaidBufferMemoryData/HalDsm_WriteRaidBufferMemoryData
    to write/read data.

    @param[in] rtselValue                access Direction
                                         0:read
                                         1:write
    @param[in] enLock                    If the firmware uses the lock for the current access, it must initiate
                                         another access without the lock to unlock the RAID buffer Table later.
                                         true:lock
                                         false:disable
    @param[in] enAddrAutoIncrement       enable Access Address Automatic Increment
                                             true:enable
                                             false:disable
    @param[in] accessAddr                CPU access address for RAID buffer Memory(address is same as RAID ID)

    @return    Error_t                   cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_RaidBufferCtrlTableCpuAccess(uint32_t accessDirection, bool enLock, bool enAddrAutoIncrement, uint32_t accessAddr)
{
    Error_t error = cEcNoError;

    RaidFlowCtrlRaidBlockingCtrlCommandRegister_t regValue;
    regValue.all = 0;

    regValue.b.DIR = accessDirection;
    regValue.b.LOCK = ((enLock == true) ? 1 : 0);
    regValue.b.RAID_MEM_CPU_ACC_ADDR_AUTO_INC = ((enAddrAutoIncrement == true) ? 1 : 0);
    regValue.b.ADDR = GET_BITS(accessAddr, 10, 0);
    rDsm.raidFlowCtrlRaidBlockingCtrlCommandRegister.all = regValue.all;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief when direction is read. get the RAID buffer Data.

    @param[in] none

    @return    uint32_t                  data in RAID buffer Memory
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetRaidBufferMemoryData(void)
{
    return rDsm.raidFlowCtrlRaidBlockingCtrlReadDataFromTheTable.b.DOUT;
}

//-----------------------------------------------------------------------------
/**
    @brief when direction is write. set the RAID buffer Data.

    @param[in] data                     data to write into RAID buffer Memory

    @return    Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_WriteRaidBufferMemoryData(uint64_t data)
{
    rDsm.raidFlowCtrlRaidBlockingCtrlWriteDataToTheTable.b.DIN = GET_BITS(data, 13, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get RAID Flow Ctrl RAID Blocking Ctrl Status

    @param[in] none

    @return    bool                  RAID Blocking Ctrl Status
                                     - true:done
                                     - false:not done
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsRaidDoneCpuAccessMode(void)
{
    return ((rDsm.raidFlowCtrlRaidBlockingCtrlStatusRegister.b.DONE == 0) ? false : true);
}

//-----------------------------------------------------------------------------
/**
    @brief Get Write Axi Error Status

    @param[in] None

    @return    uint32_t        Write Axi Error Status
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetWriteAxiErrorStatus(void)
{
    return rDsm.axiWriteErrorStatus.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the skip Statistic memory access.This access method is designed for debugging
    purpose. The firmware shall not access the Skipped Statistic Memory when there is on-going traffic.
    firmware can call API HalDsm_SetSkipFifoNoti to enable Skip Statistic memory and set the bounds

    @param[in] enable                    enable CPU access for Skip Statistic Memory
                                         true:enable
                                         false:disable
    @param[in] accessDirection           access Direction
                                         0:read
                                         1:write
    @param[in] enAddrAutoIncrement       enable Access Address Automatic Increment
                                         true:enable
                                         false:disable
    @param[in] accessAddr                CPU access address for Skip Statistic Memory(the address indicates
                                         the actual MLUN ID in order starting from CH0. Each CH has 64 MLUN ID,
                                         so index0-63 indicates CH0/MLUN ID 0-63)

    @return    Error_t                   cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SkipStatisticMemoryCpuAccess(bool enable, uint32_t accessDirection, bool enAddrAutoIncrement, uint32_t accessAddr)
{
    Error_t error = cEcNoError;

    rDsm.skipStatisticMemoryControls.b.DSM_SDM_STM_MEM_CPU_ACC_EN = ((enable == true) ? 1 : 0);
    if(enable == true)
    {
        rDsm.skipStatisticMemoryControls.b.DSM_SDM_STM_MEM_CPU_WR1_RD0 = accessDirection;
        rDsm.skipStatisticMemoryControls.b.DSM_SDM_STM_MEM_CPU_ADDR_AUTO_INC = ((enAddrAutoIncrement == true) ? 1 : 0);
        rDsm.skipStatisticMemoryControls.b.DSM_SDM_STM_MEM_CPU_ACC_ADDR = GET_BITS(accessAddr, 11, 0);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief when direction is read. get the Skip Statistic Memory Data.

    @param[in] none

    @return    uint32_t                  data in Skip Statistic Memory
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetSkipStatisticMemoryData(void)
{
    return rDsm.skipStatisticMemoryData.b.DSM_SDM_STM_MEM_CPU_ACC_DATA;
}

//-----------------------------------------------------------------------------
/**
    @brief when direction is write. set the Skip Statistic Memory Data.

    @param[in] data                     data to write into Skip Statistic Memory

    @return    Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_WriteSkipStatisticMemoryData(uint32_t data)
{
    rDsm.skipStatisticMemoryData.b.DSM_SDM_STM_MEM_CPU_ACC_DATA = GET_BITS(data, 15, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the Tracki AU Memory access.This access method is designed for debugging
    purpose. The firmware shall not access the Track AU Memory when there is on-going traffic.

    @param[in] enable                    enable CPU access for Track AU Memory
                                         true:enable
                                         false:disable
    @param[in] accessDirection           access Direction
                                         0:read
                                         1:write
    @param[in] enAddrAutoIncrement       enable Access Address Automatic Increment
                                         true:enable
                                         false:disable
    @param[in] accessAddr                CPU access address for Tracking AU Memory,The address  is get from error_queue

    @return    Error_t                   cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_TrackAuMemoryCpuAccess(bool enable, uint32_t accessDirection, bool enAddrAutoIncrement, uint32_t accessAddr)
{
    Error_t error = cEcNoError;

    rDsm.trackAuMemoryControls.b.DSM_TRK_MEM_CPU_ACC_EN = ((enable == true) ? 1 : 0);
    if(enable == true)
    {
        rDsm.trackAuMemoryControls.b.DSM_TRK_MEM_CPU_WR1_RD0 = accessDirection;
        rDsm.trackAuMemoryControls.b.DSM_TRK_MEM_CPU_ADDR_AUTO_INC = ((enAddrAutoIncrement == true) ? 1 : 0);
        rDsm.trackAuMemoryControls.b.DSM_TRK_MEM_CPU_ACC_ADDR = GET_BITS(accessAddr, 11, 0);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief when direction is read. get the Track AU Memory Data.

    @param[in] none

    @return    uint32_t                  data in Track AU Memory
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetTrackAuMemoryData(void)
{
    return rDsm.trackAuMemoryDataLow.b.DSM_TRK_MEM_CPU_ACC_DATA;
}

//-----------------------------------------------------------------------------
/**
    @brief when direction is write. set the Track AU Memory Data.

    @param[in] data                     data to write into Track AU Memory

    @return    Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_WriteTrackAuMemoryData(uint32_t data)
{
    rDsm.trackAuMemoryDataLow.b.DSM_TRK_MEM_CPU_ACC_DATA = GET_BITS(data, 27, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the data in Abort Request Queue Table,FW can check the content of abort request that is currently being executed

    @param[in] tableSel                  table select
                                         -cDsmAbortTABLE0:select table 0
                                         -cDsmAbortTABLE1:select table 1
                                         -cDsmAbortTABLE2:select table 2
                                         -cDsmAbortTABLE3:select table 3
                                         -cDsmAbortTABLE4:select table 4
                                         -cDsmAbortTABLE5:select table 5
                                         -cDsmAbortTABLE6:select table 6
                                         -cDsmAbortTABLE7:select table 7
                                         -cDsmAbortTABLE8:select table 8
                                         -cDsmAbortTABLE9:select table 9
                                         -cDsmAbortTABLE10:select table 10
                                         -cDsmAbortTABLE11:select table 11
                                         -cDsmAbortTABLE12:select table 12
                                         -cDsmAbortTABLE13:select table 13
                                         -cDsmAbortTABLE14:select table 14
                                         -cDsmAbortTABLE15:select table 15

    @return    uint32_t                  abort request queue data.
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetAbortRequestQueueTableData(DsmAbortTableSel_t tableSel)
{
    uint32_t baseAddr = (uint32_t)&rDsm.abortRequestQueueTable0DsmAbtmArqTbl0;
    uint32_t* abortQueueTableReg = (uint32_t*)(baseAddr + tableSel * sizeof(uint32_t));
    return *abortQueueTableReg;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear the AU Format Cache inside DSM. This register is needed when FW chooses to reconfigure the
    AU format contents for a specific AU format ID.

    @param[in]  none

    @return     Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ClearAuFormatCache(void)
{
    rDsm.dsmAuFormatRequestCommand.b.DSM_AFR_CMD_AFC_CLR = 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, The register of AXI Write Error status can be R/W by FW,
    while for Ax,The reg of AXI Write Error status can only be Read by FW.
    This API is used to Clear the AXI Write Error Bits.

    @param[in]  errBits                   Error Bits
                                            cDsmStcStdmAimWrdatErr:AXI Error Status for STDM AIM Write
                                            cDsmStcCsmCqpWrdatErr:AXI Error Status for CSM CQP Write
                                            cDsmStcCsmAuxWrdatErr:AXI Error Status for CSM Aux Write
                                            cDsmStcCsmAdmWrdatErr:AXI Error Status for CSM Admin Write
                                            cDsmStcCsmAimWrdatErr:AXI Error Status for CSM AU Information Memory Write
                                            cDsmStcFlcDecAimWrdatErr:AXI Error Status for FLC Decoder AIM Write
                                            cDsmStcFlcEncAimWrdatErr:AXI Error Status for FLC Encoder AIM Write
                                            cDsmStcDesFlcWrdatErr:AXI Error Status for Descriptor FLC Write
                                            cDsmStcAcqWrdatErr:AXI Error Status for Abort Completion Queue Write
                                            cDsmSqDesPtrpWrdatErr:AXI Error Status for SQ FDES Pointer Posting Write
                                            cDsmSqAuxPtrpWrdatErr:AXI Error Status for SQ AUX Pointer Posting Write
                                            cDsmSqLbaPtrpWrdatErr:AXI Error Status for SQ LBA Pointer Posting Write
                                            cDsmSqEcfPtrpWrdatErr:AXI Error Status for SQ ECF Pointer Posting Write
                                            cDsmCqTrkcPtrpWrdatErr:AXI Error Status for CQ Track Completion Queue Pointer Posting Write
                                            cDsmCqErrmPtrpWrdatErr:AXI Error Status for CQ Error Queue Pointer Posting Write
                                            cDsmCqNotiPtrpWrdatErr:AXI Error Status for CQ Notification Queue Pointer Posting Write
                                            cDsmCqAuxePtrpWrdatErr:AXI Error Status for CQ AUX Extraction Pointer Posting Write
                                            cDsmCqAdmdPtrpWrdatErr:AXI Error Status for CQ Admin Pointer Posting Write
                                            cDsmArqPtrpWrdatErr:AXI Error Status for Abort Request Queue Pointer Posting Write
                                            cDsmAcqPtrpWrdatErr:AXI Error Status for Abort Completion Queue Pointer Posting Write

    @return     Error_t                  The Error code
                                         - cEcNoError
                                         - cEcInvalidParameter
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ClrAxiWriteError(uint32_t errBits)
{
    if(errBits > BIT(DSM_AXI_WRITE_ERROR_BITS))
    {
        return cEcInvalidParameter;
    }

    rDsm.axiWriteErrorStatus.all &= ~errBits;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, The register of AXI Read Error status can be R/W by FW,
    while for Ax,The reg of AXI Read Error status can only be Read by FW.
    This API is used to Clear the AXI Read Error Bits.

    @param[in]  errBits                Error Bit
                                        cDsmStcDesFifoRddatErr:AXI Error Status for SQ Submission Queue FIFO Read
                                        cDsmStcAifRddatErr:AXI Error Status for SQ AUX Insertion FIFO Read
                                        cDsmStcAcfRddatErr:AXI Error Status for SQ AUX Comparison FIFO Read
                                        cDsmStcHcfRddatErr:AXI Error Status for SQ HLBA Comparison FIFO Read
                                        cDsmStcEccfRddatErr:AXI Error Status for SQ EC Configure FIFO Read
                                        cDsmStcDesFlcRddatErr:AXI Error Status for Descriptor FLC Read
                                        cDsmStcCsmAimRddatErr:AXI Error Status for CSM AIM Read
                                        cDsmStcFlcEncAimRddatErr:AXI Error Status for FLC Encoder AIM Read
                                        cDsmStcFlcDecAimRddatErr:AXI Error Status for FLC Decoder AIM Read
                                        cDsmStcFlcEncSsdRddatErr:AXI Error Status for FLC Encoder SSD Read
                                        cDsmStcFlcDecSsdRddatErr:AXI Error Status for FLC Decoder SSD Read
                                        cDsmStcCsmAuxRddatErr:AXI Error Status for CSM AUX Read
                                        cDsmStcAimDeaRddatErr:AXI Error Status for AIM Deallocation Manager Read
                                        cDsmArqRddatErr:AXI Error Status for Abort Request Queue Read

    @return     Error_t                  The Error code
                                         - cEcNoError
                                         - cEcInvalidParameter
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ClrAxiReadError(uint32_t errBits)
{
    if(errBits > BIT(DSM_AXI_READ_ERROR_BITS))
    {
        return cEcInvalidParameter;
    }

    rDsm.axiReadErrorStatus.all &= ~errBits;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to force DSM to abort on-going traffic of AXI write requests

    @param[in]  enable                 abort on-going traffic of AXI write requests
                                       - TRUE: abort
                                       - FALSE: not abort

    @return     Error_t                The Error code
                                       - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ForceAbortOnGoingAxiWriteTraffic(bool enable)
{
    rDsm.axiAbortInterfaceControl.b.DSM_INTF_CTRL_AXI_WR_ABT = ((enable) ? 1 : 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is used to force DSM to abort on-going traffic of AXI read requests

    @param[in]  enable                 abort on-going traffic of AXI read requests
                                       - TRUE: abort
                                       - FALSE: not abort

    @return     Error_t                The Error code
                                       - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_ForceAbortOnGoingAxiReadTraffic(bool enable)
{
    rDsm.axiAbortInterfaceControl.b.DSM_INTF_CTRL_AXI_RD_ABT = ((enable) ? 1 : 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get axi write master port Status

    @param[in] None

    @return    uint32_t             Axi write error master port status
                                    0:not idle
                                    1:idle
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetStatusOfAbortAxiWriteTraffic(void)
{
    return rDsm.axiAbortInterfaceStatus.b.DSM_INTF_STT_AXI_WR_ABT;
}

//-----------------------------------------------------------------------------
/**
    @brief Get axi write master port Status

    @param[in] None

    @return    uint32_t             Axi read error master port status
                                    0:not idle
                                    1:idle
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetStatusOfAbortAxiReadTraffic(void)
{
    return rDsm.axiAbortInterfaceStatus.b.DSM_INTF_STT_AXI_RD_ABT;
}

//-----------------------------------------------------------------------------
/**
    @brief This is used to test the 1 bit or 2 bit error injection for DSM memory. when enable,HW does a write
    operation to the memory. This register will remain 1h until HW does write to the memory(error injected successful).
    When HW does a read operation later on, FW should receive error report indicating
    memory error (MID=0/1, ERCA=4,5,8,C, ERROR code=5h) indicating error injection done and detected.

    @param[in]  memoryType                memory Type
                                          -cDsmTrackAuMemory:Track AU Memory
                                          -cDsmSkipStatisticMemory:Skip Statistic Memory
                                          -cDsmRaidBufferIdMemory:RAID Buffer ID Memory
                                          -cDsmSkipDescriptorMemory:Skip Descriptor Memory
    @param[in]  enable                    enable error injection
                                          true:enable
                                          false:disable

    @param[in]  feNum                     Fe number
                                          -0: Set Fe 1
                                          -1: Set Fe 2

    @return    Error_t                    cEcInvalidParameter: invalid memory type
                                          cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetBitErrInjectionForMemory(DsmErrInjectionMemoryType_t memoryType, bool enable, uint32_t feNum)
{
    Error_t error = cEcNoError;

    if (feNum > 1)
    {
        return cEcInvalidParameter;
    }

    switch(memoryType)
    {
        case cDsmTrackAuMemory:
            rDsm.dsmMemFe1b[feNum].b.DSM_TRK_MEM_F1B_ERR_INJ = ((enable == true) ? 1 : 0);
            break;
        case cDsmSkipStatisticMemory:
            rDsm.dsmMemFe1b[feNum].b.DSM_SDM_STM_F1B_ERR_INJ = ((enable == true) ? 1 : 0);
            break;
        case cDsmRaidBufferIdMemory:
            rDsm.dsmMemFe1b[feNum].b.DSM_MEM_RAID_BUF_ID_MEM_F1B_ERR_INJ = ((enable == true) ? 1 : 0);
            break;
        case cDsmSkipDescriptorMemory:
            rDsm.dsmMemFe1b[feNum].b.DSM_MEM_SKIP_MEM_F1B_ERR_INJ = ((enable == true) ? 1 : 0);
            break;
        default:
            error = cEcInvalidParameter;
            break;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the Skip Descriptor Tracking Table access.This access method is designed for debugging purpose.

    @param[in] rtselValue                access Direction
                                         0:read
                                         1:write
    @param[in] enLock                    If the firmware uses the lock for the current access, it must initiate
                                         another access without the lock to unlock the Skip Descriptor Trackingr Table later.
                                         true:lock
                                         false:disable
    @param[in] accessAddr                CPU access address for Skip Descriptor Tracking Table Memory

    @return    Error_t                   cEcNoError: Configuration succeed
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SkipDescriptorTrackingTableCpuAccess(uint32_t accessDirection, bool enLock, uint32_t accessAddr)
{
    Error_t error = cEcNoError;

    rDsm.skipDescTrackingTableCommandRegister.b.DIR = accessDirection;
    rDsm.skipDescTrackingTableCommandRegister.b.LOCK = ((enLock == true) ? 1 : 0);
    rDsm.skipDescTrackingTableCommandRegister.b.ADDR = GET_BITS(accessAddr, 10, 0);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief when direction is read. get the Skip Descriptor Tracking Table Data.

    @param[in] none

    @return    uint32_t                  data in Skip Descriptor Tracking Table Memory
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetSkipDescriptorTrackingTableData(void)
{
    return rDsm.skipDescTrackingTableReadDataFromTheTableDout;
}

//-----------------------------------------------------------------------------
/**
    @brief when direction is write. set the Skip Descriptor Tracking Table Data.

    @param[in] data                     data to write into Skip Descriptor Tracking Table Memory

    @return    none
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_WriteSkipDescriptorTrackingTableData(uint32_t data)
{
    rDsm.skipDescTrackingTableWriteDataToTheTableDin = data;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Async Error Count. HW will increment this count to reduce the total number of
    Skip FIFO entries since DCMD ID is not available to release internal resources. FW needs
    to wait until all pending descriptors are completed to identify the corrupted descriptor (DCMD ID).
    FW will then release Track Status CAM(for SKip FIFO, call API HalDsm_WriteSkipDescriptorTrackingTableData
    call release the status) and allocated AIM entry. Then, it will write this register (to decrement
    the async error count) for the number of reclaimed skip FF entries.

    @param[in] Count                     Async Error Count

    @return     Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_SetSkipDescFifoAsyncErrorCount(uint32_t count)
{
    rDsm.startDescManagerAsyncErrorCount.b.DSM_STDM_ASYNC_ERR_CNT = count;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Async Error Count. HW will increment this count to reduce the total number of
    Skip FIFO entries since DCMD ID is not available to release internal resources. FW needs
    to wait until all pending descriptors are completed to identify the corrupted descriptor (DCMD ID).
    FW will then release Track Status CAM(for SKip FIFO, call API HalDsm_WriteSkipDescriptorTrackingTableData
    call release the status) and allocated AIM entry. Then, it will write this register (to decrement
    the async error count) for the number of reclaimed skip FF entries.

    @param[in] NONE

    @return    uint32_t             Async Error Count
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetSkipDescFifoAsyncErrorCount(void)
{
    return rDsm.startDescManagerAsyncErrorCount.b.DSM_STDM_ASYNC_ERR_CNT;
}

//-----------------------------------------------------------------------------
/**
    @brief Get RAID Flow Ctrl Skip Descriptor Tracking Table Status

    @param[in] none

    @return    bool                  Skip Descriptor Tracking Table Status
                                     - true:done
                                     - false:not done
**/
//-----------------------------------------------------------------------------
bool HalDsm_IsSkipDescriptorTrackingTableDone(void)
{
    return ((rDsm.skipDescTrackingTableStatusRegister.b.DONE == 0) ? false : true);
}

//-----------------------------------------------------------------------------
/**
    @brief  Trace Port selection.

    @param[in] dwSel                    dword select, there are 4 dws for DSM Monitor and ELA.
                                        -0:dw 0
                                        -1:dw 1
                                        -2:dw 2
                                        -3:dw 3
    @param[in] signalsel                Trace Port signal select,select signals within each DSM submodule

    @param[in] submoduleSel             Trace Port submodule select,select the DSM submodule
                                        -cDsmSequencerAdapter:Sequencer Adapter
                                        -cDsmStartDescriptorManager:Start Descriptor Manager
                                        -cDsmLUNAvailableCounter:LUN Available Counter
                                        -cDsmSkipDescriptorManager:Skip Descriptor Manager
                                        -cDsmCompleteStatusManager:Complete Status Manager
                                        -cDsmAimCam:AIM CAM
                                        -cDsmEcConfigCam:EC Config CAM
                                        -cDsmRaidFlowControl:RAID Flow Control
                                        -cDsmAbortManager:Abort Manager
                                        -cDsmAuFormatRequest:AU Format Request
                                        -cDsmPowerCreditManager:Power Credit Manager
                                        -cDsmAimDeallocationManager:AIM Deallocation Manager
                                        -cDsmDabWrite:DAB Write
                                        -cDsmDabRead:DAB read
                                        -cDsmDrcArbiter:DRC Arbiter
                                        -cDsmFlc:FLC
    @return    Error_t                  The Error code
                                         - cEcNoError
**/
//-----------------------------------------------------------------------------
Error_t HalDsm_TracePortSelect(uint32_t dwSel, uint32_t signalsel, DsmTracePortType_t submoduleSel)
{
    rDsm.dsmTracePortAndElaDw0Select[dwSel].b.DSM_TRP_CFG_SEL_DW0 = (signalsel << 8) || submoduleSel;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Trace Port selection.

    @param[in] dwSel                    dword select, there are 4 dws for DSM Monitor and ELA.
                                        -0:dw 0
                                        -1:dw 1
                                        -2:dw 2
                                        -3:dw 3

    @return    uint32_t                 trace port data
**/
//-----------------------------------------------------------------------------
uint32_t HalDsm_GetTracePortData(uint32_t dwSel)
{
    uint32_t* csmTracePortDataReg = (uint32_t*)((uint32_t)&rDsm.dsmTracePortDataDw0DsmTrpDataDw0 + dwSel * sizeof(uint32_t));
    return *csmTracePortDataReg;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the current queue pointer value.

    @param[in]  packId                    Pack ID in the range of 0-11
    @param[in]  queueType                 Queue Type

    @return    DsmQueuePtrType_t          Queue pointer value
**/
//-----------------------------------------------------------------------------
DsmQueuePtrType_t HalDsm_GetQueuePointer(DsmSqCqPackId_t packId, DsmQueueType_t queueType)
{
    volatile DsmSqDescFifoPtr_t* pDescFifoPtrReg = NULL;
    volatile DsmSqHlbaFifoPtr_t* pHlbaFifoPtrReg = NULL;
    volatile DsmSqAuxFifoPtr_t* pAuxFifoPtrReg = NULL;
    volatile DsmSqEcCfgFifoPtr_t* pEcCfgFifoPtrReg = NULL;
    volatile DsmCqTrkCmplFifoPtr_t* pTrkCmplFifoPtrReg = NULL;
    volatile DsmCqAuxExtractFifoPtr_t* pAuxExtractFifoPtrReg = NULL;
    volatile DsmCqAdminDataFifoPtr_t* pAdminDataFifoPtrReg = NULL;
    volatile DsmCqNotificationFifoPtr_t* pNotificationFifoPtrReg = NULL;
    volatile DsmCqErrorFifoPtr_t* pErrorFifoPtrReg = NULL;
    volatile DsmArqFifoPtr_t *pArqFifoPtrReg = NULL;
    volatile DsmAbortCqFifoPtr_t* pAbortCqFifoPtrReg = NULL;
    DsmQueuePtrType_t queuePointer = {0};

    switch (queueType)
    {
        case cDsmSqDescripterQueue:
            pDescFifoPtrReg = GetRegistersOfSqDescFifoPtr(packId);
            queuePointer.wrPtr = pDescFifoPtrReg->DSM_SQ_WPTR;
            queuePointer.rdPtr = pDescFifoPtrReg->DSM_SQ_RPTR;
            break;

        case cDsmSqHlbaDataQueue:
            pHlbaFifoPtrReg = GetRegistersOfSqHlbaFifoPtr(packId);
            queuePointer.wrPtr = pHlbaFifoPtrReg->DSM_SQ_WPTR;
            queuePointer.rdPtr = pHlbaFifoPtrReg->DSM_SQ_RPTR;
            break;

        case cDsmSqAuxDataQueue:
            pAuxFifoPtrReg = GetRegistersOfSqAuxFifoPtr(packId);
            queuePointer.wrPtr = pAuxFifoPtrReg->DSM_SQ_WPTR;
            queuePointer.rdPtr = pAuxFifoPtrReg->DSM_SQ_RPTR;
            break;

        case cDsmSqEcConfigureQueue:
            pEcCfgFifoPtrReg = GetRegistersOfSqEcCfgFifoPtr(packId);
            queuePointer.wrPtr = pEcCfgFifoPtrReg->DSM_SQ_WPTR;
            queuePointer.rdPtr = pEcCfgFifoPtrReg->DSM_SQ_RPTR;
            break;

        case cDsmCqTrackCompletionQueue:
            pTrkCmplFifoPtrReg = GetRegistersOfCqTrkCmplFifoPtr(packId);
            queuePointer.wrPtr = pTrkCmplFifoPtrReg->DSM_CQ_WPTR;
            queuePointer.rdPtr = pTrkCmplFifoPtrReg->DSM_CQ_RPTR;
            break;

        case cDsmCqAuxDataQueue:
            pAuxExtractFifoPtrReg = GetRegistersOfCqAuxExtractFifoPtr(packId);
            queuePointer.wrPtr = pAuxExtractFifoPtrReg->DSM_CQ_WPTR;
            queuePointer.rdPtr = pAuxExtractFifoPtrReg->DSM_CQ_RPTR;
            break;

        case cDsmCqAdminDataQueue:
            pAdminDataFifoPtrReg = GetRegistersOfCqAdminDataFifoPtr(packId);
            queuePointer.wrPtr = pAdminDataFifoPtrReg->DSM_CQ_WPTR;
            queuePointer.rdPtr = pAdminDataFifoPtrReg->DSM_CQ_RPTR;
            break;

        case cDsmCqNotificationQueue:
            pNotificationFifoPtrReg = GetRegistersOfCqNotificationFifoPtr(packId);
            queuePointer.wrPtr = pNotificationFifoPtrReg->DSM_CQ_WPTR;
            queuePointer.rdPtr = pNotificationFifoPtrReg->DSM_CQ_RPTR;
            break;

        case cDsmCqErrorQueue:
            pErrorFifoPtrReg = GetRegistersOfCqErrorFifoPtr(packId);
            queuePointer.wrPtr = pErrorFifoPtrReg->DSM_CQ_WPTR;
            queuePointer.rdPtr = pErrorFifoPtrReg->DSM_CQ_RPTR;
            break;

        case cDsmAbortReqQueue:
            pArqFifoPtrReg = GetRegistersOfArqFifoPtr((DsmAbortQueueId_t)packId);
            queuePointer.wrPtr = pArqFifoPtrReg->abortRequestQueue0WritePointer.b.DSM_ARQ_WPTR0;
            queuePointer.rdPtr = pArqFifoPtrReg->abortRequestQueue0ReadPointer.b.DSM_ARQ_RPTR0;
            break;

        case cDsmAbortCmplQueue:
            pAbortCqFifoPtrReg = GetRegistersOfAbortCqFifoPtr((DsmAbortQueueId_t)packId);
            queuePointer.wrPtr = pAbortCqFifoPtrReg->abortCq0WritePointer.b.DSM_ACQ_WPTR0;
            queuePointer.rdPtr = pAbortCqFifoPtrReg->abortCq0ReadPointer.b.DSM_ACQ_RPTR0;
            break;

        default:
            break;
    }
    return queuePointer;
}
