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
* @file HalNfid.c
*
* <Nfid(NAND FLASH INTERFACE DRIVER) control API codes>
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "HalNfid.h"
#include "HalCpu.h"
#include "MemoryMapR8.h"
#include "HalApb.h"
#include "MrvlGen.h"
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
#define MAX_NAND_PHY_PAD                                    0x1F
#define MAX_ZPN_ODT                                         0xF
#define GET_CLOCK_UNIT(freq)                                (10000 / (freq))       /// (1000 * 10) / (clock frequency)
#define NFID_CHANNEL_CHECK(channel)                         do{                                             \
                                                                if ((channel) >= MAX_HW_CHANNEL_NUM)        \
                                                                {                                           \
                                                                    return cEcInvalidParameter;             \
                                                                }                                           \
                                                            }while(0)

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/// @brief Lun Job Processor Manual phase Level structure
typedef struct
{
    uint32_t mpc_Data;                                     ///< Manual phase command fifo data
    uint32_t mps_Data;                                     ///< Manual phase status data
    NfidManualPhaseControlForLjp0_t mpCtrl;                ///< Manual phase control
} NfidManualPhase_t;

/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/
static void NfidDumpRegInfo(FctPrintf_t printf ,uint32_t ch);
static void NfidMonitorBusDump(FctPrintf_t printf);
/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/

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
//-----------------------------------------------------------------------------
/**
    @brief configure the Adjustment Granularities.Since There are 2 Adjustment Granularities (i.e. adjustment time units)
           which are defined in microsecond.One is for Read Type and another is for Non-Read Type.For example, this descriptor
           is a Read Type descriptor and the Adjustment Granularity is configured to 2 microseconds. When Phase Wait Time Adjustment
           Magnitude (PW ADJ) of descriptor is 0h, the Adjustment Value is 2 microseconds. When this field is 2h, the Adjustment Value
           is 6 microseconds.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  rdUnit            adjustment time units for read type, rdUnit value from 0 to 3
                                  'b00 : 1.6 us base (magnitude 4b range: 1~16 cover range:1.6 ~ 25.6 us)
                                  'b01 : 3.2 us base (magnitude 4b range: 1~16 cover range:3.2 ~ 51.2 us)
                                  'b10 : 6.4 us base (magnitude 4b range: 1~16 cover range:6.4 ~ 102.4 us)
                                  'b11 : 12.8 us base (magnitude 4b range: 1~16 cover range:12.8~ 204.8 us)
    @param[in]  nRdUnit           adjustment time units for non read type, nRdUnit value from 0 to 1
                                  'b0 : 51.2 us base (magnitude 4b range: 1~16 cover range:51.8 ~ 819.2 us),
                                  'b1 : 102.4 us base (magnitude 4b range: 1~16 cover range:102.4 ~ 1638.4 us)

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigurePhaseAdjustmentTimeUnits(uint32_t channel,uint32_t rdUnit, uint32_t nRdUnit)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidUseqPhsPwtAdjUnit.b.NFID_USEQ_PHS_PWT_ADJ_R_UNIT = GET_BITS(rdUnit, 1, 0);
    rNfid[channel].nfidUseqPhsPwtAdjUnit.b.NFID_USEQ_PHS_PWT_ADJ_NR_UNIT = GET_BIT(nRdUnit, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Row Address Increment Value for each channel. When Row Address Increment Select (RAIS) field
    is not 0 in the task entry of Micro sequence,the function can further modify (i.e. increase) the targeted
    Row Address before the address is sent to the NAND Interface.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  rail              the starting bit location of the addition in the Row Address.
                                  The valid value of rail is from 0 to 31.
    @param[in]  rair              the number of bits that is involved in the addition and determines
                                  the valid bit length of the selected RAIV.For example, when RAIR is 2,
                                  only the least significant 3-bit of the selected RAIV is valid. This is a 0's based value.
                                  The valid value of rair is from 0 to 31.
    @param[in]  raiv              config the increment value, must be 7 increment values array. The Row
                                  Address Increment Select field not only enables or disables the modification
                                  but also selects the increment value from one of the registers.
                                  The valid value of each raiv is 2-byte.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureRowAddressIncrement(uint32_t channel, uint32_t rail, uint32_t rair, uint16_t const* raiv)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidUseqTskRai0.b.NFID_USEQ_TSK_RAIL = GET_BITS(rail, 4, 0);
    rNfid[channel].nfidUseqTskRai0.b.NFID_USEQ_TSK_RAIR = GET_BITS(rair, 4, 0);
    rNfid[channel].nfidUseqTskRai0.b.NFID_USEQ_TSK_RAIV0 = raiv[0];
    rNfid[channel].nfidUseqTskRai1[0].b.NFID_USEQ_TSK_RAIV1 = raiv[1];
    rNfid[channel].nfidUseqTskRai1[0].b.NFID_USEQ_TSK_RAIV2 = raiv[2];
    rNfid[channel].nfidUseqTskRai1[1].b.NFID_USEQ_TSK_RAIV1 = raiv[3];
    rNfid[channel].nfidUseqTskRai1[1].b.NFID_USEQ_TSK_RAIV2 = raiv[4];
    rNfid[channel].nfidUseqTskRai1[2].b.NFID_USEQ_TSK_RAIV1 = raiv[5];
    rNfid[channel].nfidUseqTskRai1[2].b.NFID_USEQ_TSK_RAIV2 = raiv[6];

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the outstanding Jobs into 2 priority classes (i.e. high and low priority classes)
    according to the priority of the Job (refer to the Priority field of the Descriptor). LUN Job
    Scheduler selects the priority class according to the Weighted Round Robin arbitration scheme
    and then selects an outstanding Job within the selected priority class.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  hpWt              high priority classes weight, the valid value of hpWt is from 0 to 7.
    @param[in]  lpWt              low priority classes weight, the valid value of lpWt is from 0 to 7.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureJobsPriorityWeight(uint32_t channel, uint32_t hpWt, uint32_t lpWt)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidLjsArbitrationWeights.b.NFID_LJS_HLJ_AWT_LOW = GET_BITS(lpWt, 2, 0);
    rNfid[channel].nfidLjsArbitrationWeights.b.NFID_LJS_HLJ_AWT_HI = GET_BITS(hpWt, 2, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the weight of Read and Program Type Jobs.When there are outstanding Read and Program Type Jobs, the LJS selects
    the Job based on the Weighted Round Robin arbitration scheme. The high priority class still selects the Job in the same order
    as received.The arbitration applies to only the low priority classes.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  enDisable         enable or disable corresponding channel's Weighted Round Robin arbitration scheme
                                  TRUE:enable
                                  FALSE:disable
    @param[in]  rdWt              read type weight, the valid value of rdWt is from 0 to 7.
    @param[in]  pgWt              program type weight, the valid value of pgWt is from 0 to 7.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureReadAndProgramWeight(uint32_t channel, bool enDisable, uint32_t rdWt, uint32_t pgWt)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    if (enDisable)
    {
        rNfid[channel].nfidLjsCfg.b.NFID_LJS_CFG = 0;
        rNfid[channel].nfidLjsArbitrationWeights.b.NFID_LJS_RWJ_AWT_RD = GET_BITS(rdWt, 2, 0);
        rNfid[channel].nfidLjsArbitrationWeights.b.NFID_LJS_RWJ_AWT_PG = GET_BITS(pgWt, 2, 0);
    }
    else
    {
        rNfid[channel].nfidLjsCfg.b.NFID_LJS_CFG = 1;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Power Credit wait time to reschedules a retry (i.e. re-submit the request),
    When the Phase Processor can't acquire Power Credit and then rejects the LJP's request and performs the arbitration again.
    If the Phase Process keeps rejecting the LJP's requests and the local timer (which is activated right after the first rejection)
    is larger than or equal to the limitTime, the LJP must send a non-rejectable request to the Phase Processor.Once the non-rejectable
    request has been accepted, the Phase Processor must obtain the specified Power Credit and fulfill the request even if it has to
    wait for the Power Credit to be available.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  waitTime          wait time to re-submit the request, waitTime in us.
    @param[in]  limitTime         time limit to prevent starvation, if reach the limit, the Phase Processor
                                  must accept the non-rejectable request sent by LJP. limitTime in us.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigurePowerCreditWaitTime(uint32_t channel, uint32_t waitTime, uint32_t limitTime)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidLjpPcr.b.NFID_LJP_PCR_RWT = GET_BITS(waitTime, 3, 0);
    rNfid[channel].nfidLjpPcr.b.NFID_LJP_PCR_RTML = GET_BITS(limitTime, 9, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Power Credit wait time to reschedules a retry (i.e. re-submit the request),
    When the Phase Processor can't acquire Power Credit and then rejects the LJP's request and performs the arbitration again.
    If the Phase Process keeps rejecting the LJP's requests and the local timer (which is activated right after the first rejection)
    is larger than or equal to the limitTime, the LJP must send a non-rejectable request to the Phase Processor.Once the non-rejectable
    request has been accepted, the Phase Processor must obtain the specified Power Credit and fulfill the request even if it has to
    wait for the Power Credit to be available.

    @param channel                        channel ID, from 0 to 15.
    @return uint32_t                      wait time
**/
//-----------------------------------------------------------------------------
uint32_t HalNfid_GetConfigurePowerCreditWaitTime(uint32_t channel)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    return rNfid[channel].nfidLjpPcr.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Clock ratio between NFID Channel Engine clock and NAND PHY clock.
    Since the hardware always uses the NFID Channel Engine clock to generate the toggle signal,
    the firmware must provide the clock ratio between NFID Channel Engine clock and NAND PHY clock.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  ratio             clock ratio,the valid value of ratio is from 0 to 1.
                                  0: 1:2
                                  1: 1:4

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetClockRatio(uint32_t channel, uint32_t ratio)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_DSERMODE = GET_BIT(ratio, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Single Data Rate Edge select.Transfer 1-byte data on either the positive or negative edge of the pulse.
    When receiving data from the NAND, must specify the sampling pulse edge for DQS and RE to sample the data and the hardware
    can decide to use either DQS or RE signal (refer to the DQS field of this Bus Control) to sample the data.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  reEdge            specify RE signal pulse edge.
                                  1: enable retainment of data byte on positive edge of RE (LGCY)
                                  0: enable retainment of data byte on negative edge of RE (LGCY)
    @param[in]  dqsEdge           specify Toggle SDR signal pulse edge.
                                  1: enable retainment of data byte on positive edge of DQS (TGL)
                                  0: enable retainment of data byte on negative edge of DQS (TGL)

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetNfidSdrEdgeSel(uint32_t channel, uint32_t reEdge, uint32_t dqsEdge)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidSdrEdgeSel.b.NFID_USEQ_BCT_TGL_SDRD_EDGE_SEL = GET_BIT(dqsEdge, 0);
    rNfid[channel].nfidSdrEdgeSel.b.NFID_USEQ_BCT_LGCY_SDRD_EDGE_SEL = GET_BIT(reEdge, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Burst Limit transfer include transfer size of one transfer round and enable or disable Phase Target Chain
    to chain all the transfer round for per channel. Once the hardware starts the data transfer, it is not able to pause
    the transfer.To support the Exceptional Event that occurs during the data transfer, such as Data-In Suspend Exceptional Event,
    firmware can set the transfer size less than the total transfer size. The transfer size of current transfer round is the
    Burst Length.For example, the total transfer size is 2000 bytes and the Burst Length is 1024 bytes. The hardware first transfers
    1024 bytes and then transfers the remaining 976 bytes. The hardware repeats all the Tasks that are under this Phase are executed
    in each transfer round.However, most of the control fields of this Phase are still executed only once at the first or last transfer
    round.For example, the Row Address Control field is executed before starting the first transfer round and the Phase Jump field is
    executed after last transfer round is completed. The firmware can ask the hardware to chain all the transfer round using Phase Target Chain.
    If the chain is enabled, only the Exceptional Event can break the chain.

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  enDisable         Enable or disable the Phase Target Chain.
                                  TRUE:enable
                                  FALSE: disable
    @param[in]  len               Burst limit length in bytes. Recommended to be a mutiple of 4.
                                  In the current implementation, the Burst Length can only be 2KB or 4KB.
                                  The valid value of len is from 0 to (2^12 - 1).

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetBurstLimitTransfer(uint32_t channel, bool enDisable, uint32_t len)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidBurstLimitCfg.b.NFID_USEQ_PHS_BLM_CFG = (enDisable == TRUE) ? 1 : 0;
    rNfid[channel].nfidBurstLimitCfg.b.NFID_USEQ_PHS_BLM_LEN = GET_BITS(len, 11, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the Job Memory Entry Size and the Entry number per Channel ID

    @param[in]  channel           Channel ID, from 0 to 15.
    @param[in]  entryNum          Number of jobs can be stored in job memory.
                                  - 0h: 16*1 jobs
                                  - 1h: 16*2 jobs
                                  ......
                                  - 7h: 16*8 jobs
    @param[in]  entrySize         Each job memory entry size in DW, this entry size must be larger than or equal to the DSM_NDEV_MAX_MP_NUM register
                                  - Ah: 10 DWs
                                  - Bh: 11 DWs
                                  - Ch: 12 DWs
                                  ......
                                  - 12h: 18 DWs
                                  - Other: Reserved

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureJobMemory(uint32_t channel, uint32_t entryNum, uint32_t entrySize)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidJobMemoryEntry.b.NFID_JBM_ETRY_SIZE = GET_BITS(entrySize, 4, 0);
    rNfid[channel].nfidJobMemoryEntry.b.NFID_JBM_NUM_ETRY = GET_BITS(entryNum, 2, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure LUN Bit Mirroring Bitmap access for each channel.When the bit is set, the hardware places the data on
    the NAND data I/O bus (i.e. DQ) in big endian format (bit level).When the bit is cleared, the hardware places the data
    on the NAND data I/O bus (i.e. DQ) in little endian format (bit level).The LUN Bit Mirroring Bitmap is directly mapped
    to NFID register space. A bitmap entry is 2 Dwords. The total number of bitmap entry is 16. Each bitmap entry corresponds
    to a NAND Channel. The entry index is the Channel ID (CH ID).

    @param[in]  channel           channel ID, from 0 to 15.
    @param[in]  bitmap0To31       LUN Bit mirroring bitmap for mlun_id 0 to 31, 0h: Data xfer within a byte in normal order;
                                                                                1h: Data xfer within a byte in reverse order.
    @param[in]  bitmap32To63      The same as bitmap0To31

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigLunBitMirrorBitmap(uint32_t channel, uint32_t bitmap0To31, uint32_t bitmap32To63)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

     rNfid[channel].nfidNdLbmBm031 = bitmap0To31;
     rNfid[channel].nfidNdLbmBm3263 = bitmap32To63;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure device setting(Number of Host targets in each channel,  Number of NAND target in each Host target,
    Number of LUN in each NAND target )  for each channel during initialization.

    @param[in]  channel           channel ID, from 0 to 15
    @param[in]  devCnt            Number of Host targets in each channel.
                                  0h: 1 Host target per channel. 1h: 2 Host targets per channel. ... Fh: 16 Host targes per channel.
    @param[in]  volCnt            Number of NAND target in each Host target.
                                  0h: 1 NAND target per Host target. 1h: 2 NAND targets per Host target. ... Fh: 16 NAND targets per Host target.
    @param[in]  lunCnt            Number of LUN in each NAND target.
                                  0h: 1 LUN per NAND target. 1h: 2 LUNs per NAND target. ... Fh: 16 LUNs per NAND target.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureDeviceSetting(uint32_t channel, uint32_t devCnt, uint32_t volCnt, uint32_t lunCnt)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidDeviceSettings.b.NFID_ND_NUM_DEV = GET_BITS(devCnt, 3, 0);
    rNfid[channel].nfidDeviceSettings.b.NFID_ND_NUM_VOL = GET_BITS(volCnt, 3, 0);
    rNfid[channel].nfidDeviceSettings.b.NFID_ND_NUM_LUN = GET_BITS(lunCnt, 3, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set NFID Phase Time Out Value.\n

    @param[in]  channel            channel ID, from 0 to 15.
    @param[in]  timeOut            Phase time out value, valid from 0 to 63
                                   In case hardware hang on phase due to invalid micro sequence or NAND issue. Unit is ms.

    @return     Error Code
                                   cEcNoError: No error
                                   cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPhaseTimeOutThr(uint32_t channel, uint32_t timeOut)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidStatusTimeout.b.NFID_ND_RSP_TML = GET_BITS(timeOut, 12, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Conditional Wait Phase Dynamic Wait Time Method. There are two method(Incremental and
    Decremental) to adjust.Incremental:the hardware doubles the polling time whenever the Revise Period
    is reached.Decremental:the hardware reduces the polling time by half whenever the Revise Period
    is reached.Only when Phase type is 1h or 2h and Phase Wait Time Control (PWC) is 1h, HW can use the
    related registers which are set value by this function.

    @param[in]  channel            channel ID, from 0 to 15.
    @param[in]  period             Revise Period for the Dynamic Wait Time Method.The period is in terms
                                   of numebr of execution of the Phase.0's based.The valid value of period is from 0 to 15
    @param[in]  minTime            minimum polling time for the Decremental Dynamic Wait Time Method. Unit is 100ns. 0's based.
                                   The valid value of minTime is from 0 to 15
    @param[in]  method             Adjustment Method selection for the Dynamic Wait Time Method.
                                   0 : Decremental
                                   1 : Incremental

    @return     Error Code
                                   cEcNoError: No error
                                   cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPhaseDynamicWaitTimeMethod(uint32_t channel, uint32_t period, uint32_t minTime, uint32_t method)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidCpwSetting.b.NFID_USEQ_PHS_CPW_CFG_DRP = GET_BITS(period, 3, 0);
    rNfid[channel].nfidCpwSetting.b.NFID_USEQ_PHS_CPW_MIN_POT = GET_BITS(minTime, 3, 0);
    rNfid[channel].nfidCpwSetting.b.NFID_USEQ_PHS_CPW_CFG_DAM = GET_BIT(method,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set wait time for phase wait time pointer.

    @param[in]  channel            channel ID, from 0 to 15.
    @param[in]  pwtPtr             Phase Wait Time Pointer Field of Phase, the valid value of pwtPtr is from 0 to 63
    @param[in]  waitTime           phase wait time (waitTime x 100ns), the valid value of waitTime is from 0 to (2^20 - 1).

    @return     Error Code
                                   cEcNoError: No error
                                   cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPhaseWaitTimePointerWithTime(uint32_t channel, uint32_t pwtPtr, uint32_t waitTime)
{
    volatile NfidPhaseWaitTime0_t *pTime;
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);
    NfidPhaseWaitTime0_t *ptableEntry = (NfidPhaseWaitTime0_t*) &rNfid[channel].nfidPhaseWaitTime0[pwtPtr];
    ptableEntry->b.NFID_USEQ_PHS_PWT0 = GET_BITS(waitTime, 19, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable DQS gating

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  enDisable         TRUE: enable, FALSE: disable

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableDqsGating(uint32_t channel, bool enDisable)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidTaskManagerCfg.b.NFID_TSM_QS_GATE_EN = (enDisable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set DQS gating Window Edge control

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  isPosEdge         TRUE: Enable QS gating window at RE posedge.
                                  FALSE: Enable QS gating window at RE negedge

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqsGatingWindowEdge(uint32_t channel, bool isPosEdge)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidTaskManagerCfg.b.NFID_TSM_QS_GATE_EDGE_CFG = (isPosEdge) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set QS gating window control

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  value             gating window vaule, from 0 to 127

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqsGatingWindow(uint32_t channel, uint32_t value)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidTaskManagerCfg.b.NFID_TSM_QS_GATE_DLY_CFG = GET_BITS(value,6,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This field controls the delay from NFID toggles RE to NDPHY latches DQ.
    This field is valid when the Data Rate (DR) field in Bus Control Table is
    configured to single data rate. 0h: Delay 0 NFID clock cycle, 1h: Delay 1 NFID
    clock cycles, ... 1Fh: Delay 31 NFID clock cycles

    @param[in]  channel           channel ID, from 0 to 15
    @param[in]  value             delay value(num NFID clock cycles), from 0 to 7

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetSdrReToDqsDelay(uint32_t channel, uint32_t value)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidTaskManagerCfg.b.NFID_TSM_SDR_RE_DLY_CFG = GET_BITS(value,2,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This interface controls the delay from RE toggle to NFID advance Data PHY FIFO read pointer.
    0h: Delay 1 NFID clock cycle. 1h: Delay 2 NFID clock cycles. ... 1Fh: Delay 32 NFID clock cycles.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  value             delay value(num NFID clock cycles), from 0 to 31

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetReToggleDelayToDataFifoRptr(uint32_t channel, uint32_t value)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidTaskManagerCfg.b.NFID_TSM_RPTR_DLY_CFG = GET_BITS(value,4,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Column Address When the Column Address Mode field of the associated Job
    Memory Entry is 1h (i.e. Random Column Address Mode).the Column Address comes from the
    registers, the firmware need to configure the Column Address Information field with a pointer
    the associated Job Memory Entry.Each channel can support 8 column address.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  index             index from 0 to 7, means each index points to one column address
    @param[in]  colAddr           column address data array for each channel, support 8 column address data
                                  the valid value of ColAddrData is 2-byte

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureColumnAddress(uint32_t channel, uint32_t index, uint16_t colAddr)
{
    // Error handle for illegal channel
    if ((channel >= MAX_HW_CHANNEL_NUM) || (index > (MAX_COL_ADDR_CNT - 1)))
    {
        return cEcInvalidParameter;
    }
    uint32_t baseAddr = (uint32_t)&rNfid[channel].nfidUseqTskCaddr01[0];
    volatile NfidUseqTskCaddr01_t* pColAddr = (NfidUseqTskCaddr01_t*)(baseAddr + (index / 2)* sizeof(uint32_t));
    if ((index % 2) == 0)
    {
        pColAddr->b.NFID_USEQ_TSK_CADDR_0 = colAddr;
    }
    else
    {
        pColAddr->b.NFID_USEQ_TSK_CADDR_1 = colAddr;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Generic Data Pointer with data. Since the Generic Data Select (GDS) field has
    16 bits and each Generic Data Select is 2 bits and is assigned with a field ID. So each
    Generic Data Select of Descriptor can fill from 0 to 3 and the Generic Data Select pointer
    of Task pointer(from 0 to 7) to data field in the associated register. For example, when
    Generic Data Select pointer is 5,Generic Data Select is 'b1000_0000_0000, and Payload Size
    of Task is 2, so the hardware transfers the data using the data fields from field ID 2 to 3.

    @param[in]  channel           channel ID, from 0 to 15
    @param[in]  gdsPtr            generic data pointer from 0 to 7
    @param[in]  data              generic datas(4-byte) in terms of 4 generic data

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetGenericDataPointerWithData(uint32_t channel, uint32_t gdsPtr, uint32_t data)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);
    volatile NfidGenericDataSelection0_t* pGds;
    uint32_t bassAddr = (uint32_t)&rNfid[channel].nfidGenericDataSelection0[0];
    pGds = (NfidGenericDataSelection0_t*)(bassAddr + gdsPtr * sizeof(uint32_t));
    pGds->all = data;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set nfid clock unit through clock frequency. In the current implementation, the Clock
    Unit is defined in terms of 100 picosecond (i.e. 0.1 nanosecond).When the firmware converts
    the clock frequency to the Clock Unit it must be round-down to nearest integer. For example,
    if the clock frequency is 300MHz, the Clock Unit must be programmed to 33 (3.3 nanosecond)
    instead of 34.

    @param[in]  channel            channel ID, from 0 to 15
    @param[in]  freqMhz            clock frequency in Mhz unit, the valid value of freqMhz is from 0 to (2^11 - 1).

    @return     Error Code
                                   cEcNoError: No error
                                   cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetClockUnitByFreq(uint32_t channel, uint32_t freqMhz)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidClkUnit.b.NFID_USEQ_CLK_UNIT = GET_BITS(GET_CLOCK_UNIT(freqMhz), 10, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Download micro sequence include phase, task and bus control to the operation memory and the bus control memory

    @param[in]  pMsData          Micro Sequence phase and task source data.
    @param[in]  size             current occupy the operation memory size (byte).

    @return     none
**/
//-----------------------------------------------------------------------------
void HalNfid_DownloadMicroSequence(void* pMsData, uint32_t size)
{
    //there need to copy the data to operation memory
}

//-----------------------------------------------------------------------------
/**
    @brief Cofigure micro sequence memory parity error

    @param[in]  channel            Channel index from 0-15.
    @param[in]  opEnDisable        TRUE: Disable NFID Operation Memory Parity Error
                                   FALSE: Enable NFID Operation Memory Parity Error
    @param[in]  bctEnDisable       TRUE: Disable NFID BCT Memory Parity Error Disable
                                   FALSE: Enable NFID BCT Memory Parity Error Disable

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_CofigureMicroSequenceMemCtrl(uint32_t channel, bool opEnDisable, bool bctEnDisable)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidMemoryCtrl.b.NFID_BCT_MEM_CTRL_IERR = (bctEnDisable) ? 1 : 0;
    rNfid[channel].nfidMemoryCtrl.b.NFID_OP_MEM_CTRL_IERR = (opEnDisable) ? 1 : 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief The physical CE pins are counted discontinuously, but in the firmware development
    they are counted continuously. Therefore, firmware need to reconfigure the CE remapping.

    @param[in]  channel          Channel index from 0-15.
    @param[in]  table            Ce mapping table
    @param[in]  devId            Table entry for each Ce Mapping Table from 0-16.
    @param[in]  phyCe            remapping vaule of each Table entry for the specify channel.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureCeRemapping(uint32_t channel, NfidCeMappingTbl_t table, NfidDeviceId_t devId, uint32_t phyCe)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);
    uint32_t tblSel = (cNfidDevIdMax + 4 - 1) / sizeof(uint32_t);     ///< Each ce mapping table occupy DWs.
    uint32_t offset = (table * tblSel * sizeof(uint32_t)) + (devId/4 * sizeof(uint32_t));
    uint32_t baseAddr = (uint32_t)&rNfid[channel].nfidCeMapTbl003[0];
    NfidCeMapTbl003_t* pCeMapTbl = (NfidCeMapTbl003_t*)(baseAddr + offset);
    switch(devId % 4)
    {
        case 0:
            pCeMapTbl->b.NFID_TSM_CE_MAP_TBL0_0 = phyCe;
            break;
        case 1:
            pCeMapTbl->b.NFID_TSM_CE_MAP_TBL0_1 = phyCe;
            break;
        case 2:
            pCeMapTbl->b.NFID_TSM_CE_MAP_TBL0_2 = phyCe;
            break;
        case 3:
            pCeMapTbl->b.NFID_TSM_CE_MAP_TBL0_3 = phyCe;
            break;
        default:
            pCeMapTbl->b.NFID_TSM_CE_MAP_TBL0_0 = phyCe;
            break;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set NFID Pull up and down for DQS_C Pad

    @param[in]  channel          Channel index from 0-15.
    @param[in]  upEndisable      TRUE: Enable pull Up for DQS_C Pad.
                                 FALSE: Disable pull up for DQS_C Pad
    @param[in]  downEndisable    TRUE: Enable pull Down for DQS_C Pad.
                                 FALSE: Dsiable pull Down for DQS_C Pad.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqsPadUpAndDown(uint32_t channel, bool upEndisable, bool downEndisable)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].dqQsPuPdDrvSelDrvSelDeemphasisVrefSel.b.NFID_QS_C_PU = (upEndisable) ? 1 : 0;
    rNfid[channel].dqQsPuPdDrvSelDrvSelDeemphasisVrefSel.b.NFID_QS_C_PD = (downEndisable) ? 0 : 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Different SOC driver strength will influence the signal quality.
    This API is to set the SOC driver strengh for the specified channel

    @param[in]  channel          Channel index from 0-15.
    @param[in]  value            SOC driver strength, BIT[3:0] is valid

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetSocDrvPerCh(uint32_t channel, uint32_t value)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].cmdSubphyControlSetting.b.NFID_C_DRV_SEL = GET_BITS(value, 3, 0);
    rNfid[channel].dqQsPuPdDrvSelDrvSelDeemphasisVrefSel.b.NFID_D_DRV_SEL = GET_BITS(value, 3, 0);
    rNfid[channel].reSubphyControlAndSetting.b.NFID_RE_DRV_SEL = GET_BITS(value, 3, 0);
    rNfid[channel].ndphyWeDrvSel.b.NFID_WE_DRV_SEL = GET_BITS(value, 3, 0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Different SOC driver strength will influence the signal quality.
    This API is to get the SOC driver strengh (NFID_C_DRV_SEL only)for the
    specified channel

    @param[in]  channel          Channel index from 0-15.
    @param[in]  pOdt          pointer to Data odt value, BIT[2:0]

    @return     Error Code
                                cEcNoError: No error
                                cEcInvalidParameter: Invalid Parameter
    @return     NFID_C_DRV_SEL   SOC driver strength, BIT[3:0] is valid
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetSocDrvPerCh(uint32_t channel, uint8_t *pData)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);
    *pData = (uint8_t)(rNfid[channel].cmdSubphyControlSetting.b.NFID_C_DRV_SEL);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the P/N driver per finger drive strength for the specify channel

    @param[in]  channel          Channel index from 0-15.
    @param[in]  znrVal           ZNR value, BIT[4:0] is valid
    @param[in]  zprVal           ZPR value, BIT[4:0] is valid

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetZnrZprPerCh(uint32_t channel, uint32_t znrVal, uint32_t zprVal)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].ndphyZprZnrZpnOdt.b.NFID_NP_ZPR = GET_BITS(zprVal, 4, 0);
    rNfid[channel].ndphyZprZnrZpnOdt.b.NFID_NP_ZNR = GET_BITS(znrVal, 4, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set ODT Driver Per Finger Drive Strength for the specify channel

    @param[in]  channel          Channel index from 0-15.
    @param[in]  zpnOdtVal        zpnOdtVal, BIT[3:0] is valid

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetZpnOdtPerCh(uint32_t channel, uint32_t zpnOdtVal)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].ndphyZprZnrZpnOdt.b.NFID_NP_ZPN_ODT = GET_BITS(zpnOdtVal, 3, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief The different ODT value will influence the signal quality. This API
    mainly setting the ODT for command, RE and data for sepcify channel.

    @param[in]  channel          Channel index from 0-15.
    @param[in]  cOdtVal          Comamnd odt value, BIT[2:0] is valid
    @param[in]  dOdtVal          Data odt value, BIT[2:0] is valid
    @param[in]  reOdtVal         RE odt value, BIT[2:0] is valid

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPhyOdtPerCh(uint32_t channel, uint32_t cOdtVal, uint32_t dOdtVal, uint32_t reOdtVal)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].cmdSubPhyOdtSetting.b.NFID_C_ODT_SEL = GET_BITS(cOdtVal, 2, 0);
    rNfid[channel].dataSubPhyOdtSetting.b.NFID_D_ODT_SEL = GET_BITS(dOdtVal, 2, 0);
    rNfid[channel].reSubphyControlAndSetting.b.NFID_RE_ODT_SEL = GET_BITS(reOdtVal, 2, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief The different ODT value will influence the signal quality. This API
    gets the dOdtVal for command for sepcified channel.

    @param[in]  channel       Channel index from 0-15.
    @param[in]  pOdt          pointer to Data odt value, BIT[2:0]

    @return     Error Code
                                cEcNoError: No error
                                cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetPhyOdtPerCh(uint32_t channel, uint8_t* pOdt)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    *pOdt = (uint8_t)rNfid[channel].dataSubPhyOdtSetting.b.NFID_D_ODT_SEL;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**

    @brief Reset the NAND DLL for the specify channel

    @param[in]  channel          Channel index from 0-15.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ResetNandDllPerCh(uint32_t channel)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].dllControlRegister.b.NFID_DLL_RST = 0;
    rNfid[channel].dllControlRegister.b.NFID_DLL_RST = 1;
    rNfid[channel].dllControlRegister.b.NFID_DLL_RST = 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable Power Down Phy for eache Channel or all chanenls.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  enDisable         TRUE: Power Down, FALSE: Normal

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableNandPhyPwrDownCh(uint32_t channel, bool enDisable)
{
    uint32_t ch = 0;

    if (channel >= MAX_HW_CHANNEL_NUM && channel != 0xFF)
    {
        return cEcInvalidParameter;
    }

    if (channel == 0xFF)
    {
        for(ch = 0; ch < MAX_HW_CHANNEL_NUM; ch++)
        {
            rNfid[ch].ndphyInitializationCtrlAndSetting.b.NFID_NP_PWRDWN = (enDisable) ? 1 : 0;
        }
    }
    else
    {
        if (enDisable)
        {
            rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_PWRDWN = 1;
        }
        else
        {
            rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_PWRDWN = 0;
        }
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief The NAND PHY requires a correct initalization sequece after power-on-reset(POR)
    before it enters operation mode. During the power-up and POR period, all the
    NAND PHY output driver is disabled. After the POR reset, the firmware must follow
    this sequence to enable and reset the NAND PHY before normal operation starts.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_InitNandPhyPerCh(uint32_t channel)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_WRLD_RST_CFG = 1;
    HalCpu_DelayUsec(5);
    rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_SYNC_RST = 1;
    HalCpu_DelayUsec(5);
    rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_SYNC_EN = 1;
    HalCpu_DelayUsec(5);
    rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_SYNC_EN = 0;
    HalCpu_DelayUsec(5);
    rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_ZD_EN = 1;
    HalCpu_DelayUsec(5);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief NDPHY asnyc mode enable.
    Set this bit to 1 to start toggle WR_LD0/WR_LD1. Clock must be stable before setting this bit

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            1:Enable, 0:Disable

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableNandPhyAsyncMode(uint32_t channel, uint32_t enable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_ASYNC_MODE_EN = enable & 0x1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief The NAND PHY Synchronization Reset.
    This signal must be asserted at least once after power-up. This signal should
    be asserted after FCLK and NAND PHY clock are stable, before toggling any output
    on the pads, and after any change to either FCLK or NAND PHY clock

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  value             1:Enable, 0:Disable

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetNandPhySyncResetPerCh(uint32_t channel, uint32_t value)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_SYNC_RST = value & 0x1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Active high synchronization enable
    This signal must be Glitch-free after FC_SYNC_RST is deasserted, assert this
    signal high for a programmable length of at least three FCLK cycles.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  value             1:Enable, 0:Disable

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetNandPhySyncEnablePerCh(uint32_t channel, uint32_t value)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_SYNC_EN = value & 0x1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief NAND PHY PAD Output Driver Enable
    Set 1h to turn on all NAND pad output drivers.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            1:Enable, 0:Disable

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableNandPhyOutputDriver(uint32_t channel, uint32_t enable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_ZD_EN = enable & 0x1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Common Per-Finger Drive Strength

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  value             Drive Strength

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPerFingerDriveStrength(uint32_t channel, uint32_t value)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_ZD = value;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief NFID_NP_WRLD_RST_CFG

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  value             1:Enable, 0:Disable

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_NandPhyWrldRstCfg(uint32_t channel, uint32_t value)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_WRLD_RST_CFG = value & 0x1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief 	Synchronization Reset Phase Select
    The concatenation of {MC_WRST_SEL1, MC_WRST_SEL0} is used to delay the MCK/WCK
    synchronization reset signal. refer to PHY synchronization table: After rising
    edge of FC_SYNC_RST, reset WR_LD0 to 0 and WR_LD1 to 1.
    If DSERMODE=0, set FC_WRST_SEL to 3.
    If DSERMODE=1, set FC_WRST_SEL to 2
    The actual value of this register should be characterized in silicon.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  value

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_NandPhySyncResetPhaseSel(uint32_t channel, uint32_t value)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].ndphyWrstSelForAllChannels.b.NFID_NP_WRST_SEL= value & 0x3;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief NDPHY VDAC control

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  vrefPercentage    the percentage of vddq

    @return                       cEcInvalidParameter: the vrefPercentage is out of range
                                  cEcNoError: no error
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigNandPhyVdac(uint32_t channel, uint32_t vrefPercentage)
{
    NFID_CHANNEL_CHECK(channel);
    if(vrefPercentage == 0 ) // no vref out put from vdac
    {
        // R00000490 NFID NAND PHY VDAC Control
        rNfid[channel].ndphyVdacControl.b.NFID_NP_VDAC_POWERUP = 0;
        rNfid[channel].ndphyVdacControl.b.NFID_NP_VDAC_REFBUFF_BYP = 0;
        rNfid[channel].ndphyVdacControl.b.NFID_NP_VDAC_REFBUFF_TRI = 0;
        return cEcNoError;
    }

    if((vrefPercentage > 80) || (vrefPercentage < 20) )
    {
        return cEcInvalidParameter;
    }

    // R00000490 NFID NAND PHY VDAC Control
    rNfid[channel].ndphyVdacControl.b.NFID_NP_VDAC_POWERUP = 1;
    if(vrefPercentage == 50)
    {
        rNfid[channel].ndphyVdacControl.b.NFID_NP_VDAC_REFBUFF_BYP = 1;
        rNfid[channel].ndphyVdacControl.b.NFID_NP_VDAC_REFBUFF_TRI = 0;
        return cEcNoError;
    }
    else
    {
        rNfid[channel].ndphyVdacControl.b.NFID_NP_VDAC_REFBUFF_BYP = 0;
        rNfid[channel].ndphyVdacControl.b.NFID_NP_VDAC_REFBUFF_TRI = 1;
    }

    rNfid[channel].ndphyVdacControl.b.NFID_NP_VDAC_VREF_CTRL = (vrefPercentage-20) * 16 /10;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief RE Complement (RE_C) Pin Disable.
    Set 0h to enable RE_C. Set 1h to disable RE_C

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  disable           0:enable , 1:disable

    @return                       cEcInvalidParameter: the vrefPercentage is out of range
                                  cEcNoError: no error
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_DisableReComplement(uint32_t channel, uint32_t disable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].dqsCAndReCPinDisable.b.NFID_NO_RE_C = disable & 0x1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable dll bypass for each channel.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  enDisable         TRUE: Apply DLL_DELAY_TEST to all slave DLL.
                                  FALSE: Use delay value from master DLL.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableDllBypassPerCh(uint32_t channel, bool enDisable)
{
    //Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].dllControlRegister.b.NFID_DLL_BYPASS_EN = (enDisable) ? 1 : 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief DLL Test Mode.
    DLL Test Mode 1 = Disable the reference clock to the DLL master. This can save
    power when the DLL master is not needed. 0 = Enable the reference clock to the DLL master.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  enable            TRUE: Apply DLL_DELAY_TEST to all slave DLL.
                                  FALSE: Use delay value from master DLL.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableDllTestModePerCh(uint32_t channel, bool enable)
{
    //Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].dllControlRegister.b.NFID_DLL_TEST_EN = (enable) ? 1 : 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set dll bypass delay for each lun.\n

    @param[in]  channel           channel ID, from 0 to 15
    @param[in]  lun               lun ID, from 0 to 15
    @param[in]  value             delay value,DLL Delay Chain Test for each LUN.
                                  When DLL_BYPASS_EN==1, this field is used to directly control
                                  all slave delay chains. BIT[9:0] is valid.

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDllBypassDelayPerLun(uint32_t channel, uint32_t lun, uint32_t value)
{
    // Error handle for illegal channel
    if ((lun >=MAX_LJP_NUM)||(channel >=MAX_HW_CHANNEL_NUM))
    {
       return cEcInvalidParameter;
    }

    volatile DllBypassDelayForLun01_t* pDllByPass = (DllBypassDelayForLun01_t*)(&rNfid[channel].dllBypassDelayForLun01[0] + (lun / 2));

    if ((lun % 2) == 0)
    {
        pDllByPass->b.NFID_DLL_DELAY_TEST_LUN0 = GET_BITS(value, 9, 0);
    }
    else
    {
        pDllByPass->b.NFID_DLL_DELAY_TEST_LUN1 = GET_BITS(value, 9, 0);
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Set Dll Phase value for each channel.\n

    @param[in]  channel          Channel index from 0-15.
    @param[in]  phsel0           DLL Slave Phase Select 0. Select the phase for slave 0. Slave 0 is used to delay the DQS
                                 falling edge sampling. Intermediate values can be extrapolated. 0x3F = 180 degree 0x1F = 90
                                 degree 0x00 = 0 degree After changing the phase select, wait for at least 34 REFCLK cycles
                                 before updating the slave. BIT[5:0] is valid.
    @param[in]  phsel1           DLL Slave Phase Select 1. Select the phase for slave 1. Slave 1 is used to delay the DQS
                                 rising edge sampling. See DLL_PHSEL0 for more description. BIT[5:0] is valid.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetFlashDllPerCh(uint32_t channel, uint32_t phsel0, uint32_t phsel1)
{
    uint32_t delayCount = 0;
    uint32_t resetCount = 0;
    uint32_t dllClock = 0;
    uint32_t socVersion = HalApb_GetRevision();
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].dllControlRegister.b.NFID_DLL_UPDATE_EN = 0;
    ///< Reset channel phy

    do
    {
        rNfid[channel].dllControlRegister.b.NFID_DLL_RST = 0;
        rNfid[channel].dllControlRegister.b.NFID_DLL_RST = 1;
        rNfid[channel].dllControlRegister.b.NFID_DLL_RST = 0;
        // wait DLL locked, Bravera SC5 dll lock bug, use delay,400* REF_CLK where REF_CLK = Xfer Data Rate/2
        //e.g for 400 MT/S, REF_CLK is 200 MHZ (5 ns) and therefore DLL LOCK Worst Time is 2 us.
        rNfid[channel].dllControlRegister.b.NFID_DLL_FAST_LOCK=1;
        HalCpu_DelayUsec(2);

        while(!(dllClock = rNfid[channel].dllControlRegister.b.NFID_DLL_LOCK))
        {
            delayCount++;
            if (delayCount < 20)         // the loop count comes from IP team suggestion.
            {
                HalCpu_DelayUsec(2);
            }
            else
            {
                break;
            }
        }
        if (dllClock)
        {
            break;
        }
        resetCount++;
    }
    while (resetCount < 3); // the loop count comes from IP team suggestion.

    if (!dllClock)
    {
        return cEcNotReady;
    }

    rNfid[channel].dllControlRegister.b.NFID_DLL_PHSEL0 = GET_BITS(phsel0, 5, 0);
    rNfid[channel].dllControlRegister.b.NFID_DLL_PHSEL1 = GET_BITS(phsel1, 5, 0);

    // update DLL phase
    rNfid[channel].dllControlRegister.b.NFID_DLL_UPDATE_EN = 0;
    HalCpu_DelayUsec(1);
    rNfid[channel].dllControlRegister.b.NFID_DLL_UPDATE_EN = 1;
    HalCpu_DelayUsec(1);
    rNfid[channel].dllControlRegister.b.NFID_DLL_UPDATE_EN = 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Get Dll Phase value for each channel.\n

    @param[in]  channel          Channel index from 0-15.
    @param[in]  pPhsel0          pointer to DLL Slave Phase Select 0 storage.
    @param[in]  pPhsel1          pointer to DLL Slave Phase Select 1 storage.

    @return     Error Code
                                 cEcNoError: No error
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetFlashDllPerCh(uint32_t channel, uint8_t *pPhsel0, uint8_t *pPhsel1)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    *pPhsel0 = (uint8_t)rNfid[channel].dllControlRegister.b.NFID_DLL_PHSEL0;
    *pPhsel1 = (uint8_t)rNfid[channel].dllControlRegister.b.NFID_DLL_PHSEL1;

    return cEcNoError;
}
//-----------------------------------------------------------------------------
/**
    @brief This function mainly using to calibrate the ZPN ODT value.

    @param[in]  channel                 Channel index from 0-15.
    @param[in/out] pZpnCalVal           The pointer point to the finially calibraited value

    @return     Error Code
                                        cEcNoError: No error
                                        cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ZpnOdtCalibration(uint32_t channel, uint32_t *pZpnCalVal)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);
    uint32_t zpnOdt;
    uint32_t findZpnOdt = U16_MAX;

    rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_N_PB = 0;   ///<  P/N select
    rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_EN = 1;         ///<  Enable ZPN ODT calibration
    rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_ODT = 1;

    for (zpnOdt = 0; zpnOdt < MAX_ZPN_ODT; zpnOdt++)
    {
        rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_ZPN_ODT = GET_BITS(zpnOdt, 3, 0);
        //Timer_DelayMsec(10); Wait for delay funciton for HAL

        if (!rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_INC)
        {
            findZpnOdt = zpnOdt;
            break;
        }
    }

    if (zpnOdt == 0 || zpnOdt >= MAX_ZPN_ODT)
    {
        return cEcError;
    }

    *pZpnCalVal = findZpnOdt;
    rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_EN = 0;       /// Disable ZPN ODT calibration

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief The purpose of this calibration is to calibration the PAD driver and
    termination PMOS, NMOS mini drivers to external calibration resistors.

    @param[in]  channel                 Channel index from 0-15.
    @param[in]  mode             PMOS or NMOS select
                                 0: Select PMOS to do the calibration
                                 1: Select NMOS to do the calibration
    @param[in]  zpVal            The value of ZPR, BIT[4:0] is valid
    @param[in/out] pCalVal       The finially calibraiton value pointer

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_NandPhyPadCalibration(uint32_t channel, NfidPhyPadCalMode_t mode, uint32_t zpVal, uint32_t *pCalVal)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);
    //The code is refer to WP, should be confirm in the Bravera SC5 spec.
    uint32_t value;
    uint32_t findVal = U32_MAX;

    rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_N_PB = (mode == cNfidPhyZp) ? 0 : 1;
    rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_ODT = 0;
    //rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_INC = 1;
    rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_EN = 1;

    if (mode == cNfidPhyZn)
    {
        rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_ZP = GET_BITS(zpVal, 4, 0);
    }

    for (value = 0; value <= MAX_NAND_PHY_PAD; value++)
    {
        if (mode == cNfidPhyZp)
        {
            rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_ZP = GET_BITS(value, 4, 0);
        }
        else
        {
            rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_ZN = GET_BITS(value, 4, 0);
        }

        //Timer_DelayUsec(2); Wait for delay funciton for HAL
        if (!rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_INC)
        {
            findVal = value;
            break;
        }
    }

    if ((value == 0) || (value >= MAX_NAND_PHY_PAD))
    {
        return cEcError;
    }

    *pCalVal = findVal;
    rNfid[channel].ndphyCalSubphySetting.b.NFID_CAL_EN = 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set DQ/DQS Receiver Settings.

    @param[in] channel                    Channel index from 0-15.
    @param[in] dqRcvSel                   DQ Receiver Type Select. BIT[0] is valid.
                                          0h: enable Differential receiver.
                                          1h: to enable CMOS receiver.
    @param[in] dqsRcvSel                  DQS Receiver Type Select. BIT[0] is valid.
                                          0h: enable Differential receiver.
                                          1h: to enable CMOS receiver.
    @param[in] dqVrefSel                  DQ Reference Voltage Select
    @param[in] dqsVrefSel                 DQS Reference Voltage Select
                                            0h: Single-ended disable. Fully differential. DQS_RCVTYPE must be set to 0h.
                                            1h: Reserved
                                            2h: Single-ended enable.
                                            3h: Reserved

    @return    Error Code
                                          cEcNoError: No error
                                          cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigDqDqsReceiverSetting(uint32_t channel, uint32_t dqRcvSel, uint32_t dqsRcvSel, uint32_t dqVrefSel, uint32_t dqsVrefSel)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].dataSubPhyReceiveSetting.b.NFID_DQ_RCVTYPE = GET_BIT(dqRcvSel, 0);
    rNfid[channel].dataSubPhyReceiveSetting.b.NFID_QS_RCVTYPE = GET_BIT(dqsRcvSel, 0);
    rNfid[channel].dqQsPuPdDrvSelDrvSelDeemphasisVrefSel.b.NFID_DQ_VREF_SEL = GET_BITS(dqVrefSel, 1, 0);
    rNfid[channel].dqQsPuPdDrvSelDrvSelDeemphasisVrefSel.b.NFID_QS_VREF_SEL = GET_BITS(dqsVrefSel, 1, 0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure WE Receiver settings.

    @param[in] channel                    Channel index from 0-15.
    @param[in] rcvSel                     WE Receiver Type Select. BIT[0] is valid.
                                          0h: enable Differential receiver.
                                          1h: to enable CMOS receiver.
    @param[in] vrefSel                    WE Receiver Type Select. BIT[0] is valid.

    @return    Error Code
                                          cEcNoError: No error
                                          cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigWeReceiverSetting(uint32_t channel, uint32_t rcvSel, uint32_t vrefSel)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].weReceiveSettings.b.NFID_WE_RCVTYPE = GET_BIT(rcvSel, 0);
    rNfid[channel].weReceiveSettings.b.NFID_WE_VREF_SEL = GET_BITS(vrefSel, 1, 0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure RE Receiver settings.

    @param[in] channel                    Channel index from 0-15.
    @param[in] rcvSel                     RE Receiver Type Select. BIT[0] is valid.
                                          0h: enable Differential receiver.
                                          1h: to enable CMOS receiver.
    @param[in] vrefSel                    RE Receiver Type Select. BIT[0] is valid.

    @return    Error Code
                                          cEcNoError: No error
                                          cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigReReceiverSetting(uint32_t channel, uint16_t rcvSel, uint32_t vrefSel)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].reSubphyReceiveSetting.b.NFID_RE_RCVTYPE = GET_BIT(rcvSel, 0);
    rNfid[channel].reSubphyControlAndSetting.b.NFID_RE_VREF_SEL = GET_BITS(vrefSel, 1, 0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Command Receiver settings.

    @param[in] channel                    Channel index from 0-15.
    @param[in] rcvSel                     Command (CLE/ALE/CE) Receiver Type Select
                                          0h: enable Differential receiver.
                                          1h: to enable CMOS receiver.
    @param[in] vrefSel                    Command Receiver Type Select. BIT[0] is valid.

    @return    Error Code
                                          cEcNoError: No error
                                          cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigCmdReceiverSetting(uint32_t channel, uint16_t rcvSel, uint32_t vrefSel)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].cmdSubphyReceiveSetting.b.NFID_C_RCVTYPE = GET_BIT(rcvSel, 0);
    rNfid[channel].cmdSubphyPuPdVRefSel.b.NFID_C_VREF_SEL = GET_BITS(vrefSel, 1, 0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This is using for getting LUN Job Processor Status Table through NFID_LJP_STT_* registers.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpIdx            LUN Job Processor index, from 0 to 15
    @param[in] pSttAddr          LUN Job Processor Status address, when need the detail information, must casts
                                 the pSttAddr to NfidLjpStatusTableEntry_t.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetLunJobProcessorStatus(uint32_t channel, uint32_t ljpIdx, uint32_t* pSttAddr)
{
    NFID_CHANNEL_CHECK(channel);
    // Error handle for illegal lun
    if (ljpIdx >= MAX_LJP_NUM)
    {
        return cEcInvalidParameter;
    }
    uint32_t baseAddr = (uint32_t)&rNfid[channel].nfidLjp0SttDw0;
    *pSttAddr = baseAddr + ljpIdx * sizeof(NfidLjpStatusTableEntry_t);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check current job memory entry for job entry reservation of manual operation whether it is occupied from Job Memory Entry Occupied Bitmap (EOBM).
    The maximum number of reserved Job Memory Entry is equal to (NFID_JBM_NUM_ETRY - DSM_LAC_NUM_TJE).

    @param[in] channel           Channel index from 0-15.
    @param[in] jobIdx            Job Memory Entry index, from 0 to 127
    @param[in] result            the result of the job entry from EOBM:
                                 1: occupied
                                 0: unoccupied

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_CheckJobMemEntryOccupied(uint32_t channel, uint32_t jobIdx, uint32_t* result)
{
    NFID_CHANNEL_CHECK(channel);
    // Error handle for illegal lun
    if (jobIdx >= MAX_SUPPORTED_JOBS_PER_CH)
    {
        return cEcInvalidParameter;
    }

    uint32_t* pJobEntryBitmap = (uint32_t*)((uint32_t)&rNfid[channel].nfidJobMemoryEntryOccupiedBitmap310NfidJbmEobm310 + (jobIdx / 32) * sizeof(uint32_t));
    if(GET_BIT(*pJobEntryBitmap, jobIdx%32))
    {
        *result = 1;
    }
    else
    {
        *result = 0;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set current job memory entry for job entry reservation of manual operation to Job Memory Entry Occupied Bitmap (EOBM). when the bit is set,
    it indicates that the corresponding Job Memory Entry is occupied. The maximum number of reserved Job Memory Entry is equal to (NFID_JBM_NUM_ETRY - DSM_LAC_NUM_TJE).

    @param[in] channel           Channel index from 0-15.
    @param[in] jobIdx            Job Memory Entry index, from 0 to 127

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetJobMemEntryOccupiedBitmap(uint32_t channel, uint32_t jobIdx)
{
    NFID_CHANNEL_CHECK(channel);
    // Error handle for illegal lun
    if (jobIdx >= MAX_SUPPORTED_JOBS_PER_CH)
    {
        return cEcInvalidParameter;
    }

    uint32_t* pJobEntryBitmap = (uint32_t*)((uint32_t)&rNfid[channel].nfidJobMemoryEntryOccupiedBitmapSetForBit310NfidJbmEobmW1s310 + (jobIdx / 32) * sizeof(uint32_t));
    BIT_SET(*pJobEntryBitmap, BIT(jobIdx%32));
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear current job memory entry for job entry reservation of manual operation from Job Memory Entry Occupied Bitmap (EOBM)

    @param[in] channel           Channel index from 0-15.
    @param[in] jobIdx            Job Memory Entry index, from 0 to 127

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ClearJobMemEntryOccupiedBitmap(uint32_t channel, uint32_t jobIdx)
{
    NFID_CHANNEL_CHECK(channel);
    // Error handle for illegal lun
    if (jobIdx >= MAX_SUPPORTED_JOBS_PER_CH)
    {
        return cEcInvalidParameter;
    }

    uint32_t* pJobEntryBitmap = (uint32_t*)((uint32_t)&rNfid[channel].nfidJobMemoryEntryOccupiedBitmapClearForBit310NfidJbmEobmW1c310 + (jobIdx / 32) * sizeof(uint32_t));
    BIT_CLR(*pJobEntryBitmap, BIT(jobIdx%32));
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or Disable Job Memory Entry Dynamic Reservation for manual operation.Before initiating the reservation, the firmware is
    required to reduce the value of DSM_LAC_NUM_TJE register.The reduce amount depends on the total number of Job Memory Entry that is going
    to be reserved. Since there is only one set of register for the reservation, the firmware shall implement inter-lock mechanism when multiple
    CPUs want to perform the Dynamic Reservation on the same NFID Channel Engine simultaneously.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable reservation
                                 FALSE: NO reservation

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableJobMemEntryDynamicReservation(uint32_t channel, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidJobDescManagerCommand.b.NFID_JBM_CMD = (enDisable) ? 1 : 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Job memory entry dynamic reservation status for manual operation, the firmware must poll this function to confirm the completion of the reservation.
    when jobStatus is equal 1, the firmware can obtains the Job Index through HalNfid_GetJobEntryIndex function.

    @param[in] channel           Channel index from 0-15.
    @param[in] jobStatus         job entry status from the register.
                                 0 : reservaton is not completed
                                 1 : reservation is completed

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetJobMemEntryDynamicReservationStatus(uint32_t channel, uint32_t* jobStatus)
{
    NFID_CHANNEL_CHECK(channel);
    *jobStatus = rNfid[channel].nfidJobMemoryReservationInformation.b.NFID_JBM_STT;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Job memory dynamic reservation entry index for manual operation, this field only valid when jobStatus of HalNfid_GetJobEntryStatus function
    is equal 1h after the reservation is triggerred

    @param[in] channel           Channel index from 0-15.
    @param[in] jobIdx            job memory entry index

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetJobEntryDynamicReservationIndex(uint32_t channel, uint32_t* jobIdx)
{
    NFID_CHANNEL_CHECK(channel);

    *jobIdx = rNfid[channel].nfidJobMemoryReservationInformation.b.NFID_JBM_ERSV_JOB_IDX;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief When Lun job proccessor is idle, whether it need to enter Manual Mode. When LJP enter Manual Mode, it reset the LJP.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] enDisable         TRUE: trigger Ljp to Manual Mode.
                                 FALSE: do not enter Manual Mode.

    @return    Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_TriggerLjpToManualMode(uint32_t channel, uint32_t ljpId, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);
    if (ljpId >= MAX_LJP_NUM)
    {
        return cEcInvalidParameter;
    }
    rNfid[channel].nfidRegisterTriggeredManualPhaseModeLjp0[ljpId].b.NFID_LJP_CMD_FMM0 = (enDisable) ? 1 : 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Push manual phase command data to manual phase command fifo that mapped to the NFID register space for manual operation phase level.
    The firmware must ensure there is only one manual phase command. And the entire Manual Phase (2 Dwords) must be written to the
    registers using a burst operation.The firmware can call HalNfid_IsManualPhaseCmdFifoFull function to find out the FIFO status(i.e. full status).
    Every LUN Job Processor has its dedicated MPC and only one fifo.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] phaseData         Manual phase entry data(2DWs)

    @return    Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_PushDataToManualPhaseCmdFifo(uint32_t channel, uint32_t ljpId, NfidManualPhaseCmdFifo_t phaseData)
{
    NFID_CHANNEL_CHECK(channel);
    if (ljpId >= MAX_LJP_NUM)
    {
        return cEcInvalidParameter;
    }

    NfidManualPhase_t* pMpPtr = (NfidManualPhase_t*)(&rNfid[channel].nfidManualPhaseDataLjp0NfidLjpMpcData0 + ljpId * sizeof(NfidManualPhase_t));
    pMpPtr->mpc_Data = phaseData.dw[0];
    pMpPtr->mpc_Data = phaseData.dw[1];
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check Manual phase command fifo whether it is full.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] pMpcFull          Using for recieve the MPC fifo status.
                                 1: MPC FIFO is full
                                 0: MPC FIFO is not full

    @return    Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_IsManualPhaseCmdFifoFull(uint32_t channel, uint32_t ljpId, uint32_t* pMpcFull)
{
     NFID_CHANNEL_CHECK(channel);
    if (ljpId >= MAX_LJP_NUM)
    {
        return cEcInvalidParameter;
    }

    NfidManualPhase_t* pMpPtr = (NfidManualPhase_t*)(&rNfid[channel].nfidManualPhaseDataLjp0NfidLjpMpcData0 + ljpId * sizeof(NfidManualPhase_t));
    *pMpcFull = pMpPtr->mpCtrl.b.NFID_LJP_MPC_STT_FULL_0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Pop manual phase status entry from Manual Phase Status FIFO. Every LUN Job Processor has its dedicated MPS and only one fifo.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] pMpStatus         Manual phase status from the register

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_PopManualPhaseStatusData(uint32_t channel, uint32_t ljpId, NfidManualPhaseStatusFifo_t* pMpStatus)
{
    NFID_CHANNEL_CHECK(channel);
    if (ljpId >= MAX_LJP_NUM)
    {
        return cEcInvalidParameter;
    }

    *pMpStatus = *((NfidManualPhaseStatusFifo_t*)((uint32_t)&rNfid[channel].nfidManualPhaseStatusLjp0NfidLjpMpsData0 + ljpId * sizeof(NfidManualPhase_t)));
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable manual phase status interrupt

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] enDisable         TRUE: enable interrupt
                                 FALSE: disable interrupt

    @return    Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableManualPhaseStatusIntr(uint32_t channel, uint32_t ljpId, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);
    if (ljpId >= MAX_LJP_NUM)
    {
        return cEcInvalidParameter;
    }

    NfidManualPhase_t* pMpPtr = (NfidManualPhase_t*)(&rNfid[channel].nfidManualPhaseDataLjp0NfidLjpMpcData0 + ljpId * sizeof(NfidManualPhase_t));
    pMpPtr->mpCtrl.b.NFID_LJP_MPS_INTR_MSK_0 = (enDisable) ? 0 : 1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get manual phase status interrupt.The interrupt is set when the MPS FIFO is not empty and is cleared when the MPS FIFO is empty.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] pIntr             Manual phase status interrupt from the register
                                 1: MPS fifo is not empty
                                 0: MPS fifo is empty

    @return    Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualPhaseStatusIntr(uint32_t channel, uint32_t ljpId, uint32_t* pIntr)
{
    NFID_CHANNEL_CHECK(channel);
    if (ljpId >= MAX_LJP_NUM)
    {
        return cEcInvalidParameter;
    }

    NfidManualPhase_t* pMpPtr = (NfidManualPhase_t*)(&rNfid[channel].nfidManualPhaseDataLjp0NfidLjpMpcData0 + ljpId * sizeof(NfidManualPhase_t));
    *pIntr = pMpPtr->mpCtrl.b.NFID_LJP_MPS_INTR_0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check Manual phase status fifo whether it is empty.

    @param[in] channel           Channel index from 0-15.
    @param[in] ljpId             Lun job processor ID from 0-15
    @param[in] pMpsEmpty         Using for recieve the MPS fifo status.
                                 1: MPS FIFO is empty
                                 0: MPS FIFO is not empty

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_IsManualPhaseStatusEmpty(uint32_t channel, uint32_t ljpId, uint32_t* pMpsEmpty)
{
     NFID_CHANNEL_CHECK(channel);
    if (ljpId >= MAX_LJP_NUM)
    {
        return cEcInvalidParameter;
    }

    NfidManualPhase_t* pMpPtr = (NfidManualPhase_t*)(&rNfid[channel].nfidManualPhaseDataLjp0NfidLjpMpcData0 + ljpId * sizeof(NfidManualPhase_t));
    *pMpsEmpty = pMpPtr->mpCtrl.b.NFID_LJP_MPS_STT_EMPTY_0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Push manual task command data to manual task command fifo(MTC FIFO) that mapped to the NFID register space for manual operation task level.
    As soon as the MTC FIFO is not empty (i.e. contains at least one Manual Task), the Task Manager switches to Manual Mode after it completes the
    on-going Task.If the MTC FIFO is still not empty, the Task Manager remains in the Manual Mode and continues processing the Manual Task(s). Otherwise,
    the Task Manager exits the Manual Mode. It is not recommended to issue the Manual Task while there are pending/on-going FCT Descriptors in the FCT.

    @param[in] channel           Channel index from 0-15.
    @param[in] taskData          Manual task entry data(4DWs)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_PushDataToManualTaskCmdFifo(uint32_t channel, NfidManualTaskCmdFifo_t taskData)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidManualTaskCommandNfidTsmMtcData = taskData.dw[0];
    rNfid[channel].nfidManualTaskCommandNfidTsmMtcData = taskData.dw[1];
    rNfid[channel].nfidManualTaskCommandNfidTsmMtcData = taskData.dw[2];
    rNfid[channel].nfidManualTaskCommandNfidTsmMtcData = taskData.dw[3];
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Pop manual task status data from Manual Task Status FIFO.

    @param[in] channel           Channel index from 0-15.
    @param[in] pMtData           Using to recieve Manual task status

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_PopManualTaskStatusData(uint32_t channel, NfidManualTaskStatusFifo_t* pMtData)
{
    NFID_CHANNEL_CHECK(channel);

    pMtData->DW[0] = rNfid[channel].nfidManualTaskStatusNfidTsmMtsData;
    pMtData->DW[1] = rNfid[channel].nfidManualTaskStatusNfidTsmMtsData;
    pMtData->DW[2] = rNfid[channel].nfidManualTaskStatusNfidTsmMtsData;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable manual task status interrupt

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: enable interrupt
                                 FALSE: disable interrupt

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableManualTaskStatusIntr(uint32_t channel, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidTsmMtsIntr.b.NFID_TSM_MTS_INTR_MSK = (enDisable) ? 0 : 1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get manual phase status interrupt.The interrupt is set when the MTS FIFO is not empty and is cleared when the MTS FIFO is empty.

    @param[in] channel           Channel index from 0-15.
    @param[in] pIntr             Manual task status interrupt from the register
                                 1: MTS fifo is not empty
                                 0: MTS fifo is empty

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskStatusIntr(uint32_t channel, uint32_t* pIntr)
{
    NFID_CHANNEL_CHECK(channel);

    *pIntr = rNfid[channel].nfidTsmMtsIntr.b.NFID_TSM_MTS_INTR;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get manual task command fifo write pointer

    @param[in] channel           Channel index from 0-15.
    @param[in] pWrPtr            Using to recieve the write pointer

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskCmdWrPtr(uint32_t channel, uint32_t* pWrPtr)
{
    NFID_CHANNEL_CHECK(channel);

    *pWrPtr = rNfid[channel].manualTaskFifoPointerAndAvailibilityCount.b.NFID_TSM_MTC_WPTR;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get manual task command fifo read pointer

    @param[in] channel           Channel index from 0-15.
    @param[in] pRdPtr            Using to recieve the read pointer

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskCmdRdPtr(uint32_t channel, uint32_t* pRdPtr)
{
    NFID_CHANNEL_CHECK(channel);

    *pRdPtr = rNfid[channel].manualTaskFifoPointerAndAvailibilityCount.b.NFID_TSM_MTC_RPTR;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get manual task status fifo write pointer

    @param[in] channel           Channel index from 0-15.
    @param[in] pWrPtr            Using to recieve the write pointer

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskStatusWrPtr(uint32_t channel, uint32_t* pWrPtr)
{
    NFID_CHANNEL_CHECK(channel);

    *pWrPtr = rNfid[channel].manualTaskFifoPointerAndAvailibilityCount.b.NFID_TSM_MTS_WPTR;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get manual task status fifo read pointer

    @param[in] channel           Channel index from 0-15.
    @param[in] pRdPtr            Using to recieve the read pointer

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskStatusRdPtr(uint32_t channel, uint32_t* pRdPtr)
{
    NFID_CHANNEL_CHECK(channel);

    *pRdPtr = rNfid[channel].manualTaskFifoPointerAndAvailibilityCount.b.NFID_TSM_MTS_RPTR;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get manual task command fifo valid entry count

    @param[in] channel           Channel index from 0-15.
    @param[in] pVaildCnt         Using to recieve the MTC vaild entry count

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskCmdValidEntryCnt(uint32_t channel, uint32_t* pVaildCnt)
{
    NFID_CHANNEL_CHECK(channel);

    *pVaildCnt = rNfid[channel].manualTaskFifoPointerAndAvailibilityCount.b.NFID_TSM_MTC_VCNT;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get manual task command fifo avialable entry count

    @param[in] channel           Channel index from 0-15.
    @param[in] pAvailCnt         Using to recieve the MTC avialable entry count

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskCmdAvialEntryCnt(uint32_t channel, uint32_t* pAvailCnt)
{
    NFID_CHANNEL_CHECK(channel);

    *pAvailCnt = rNfid[channel].manualTaskFifoPointerAndAvailibilityCount.b.NFID_TSM_MTC_ACNT;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get manual task status fifo valid entry count

    @param[in] channel           Channel index from 0-15.
    @param[in] pVaildCnt         Using to recieve the MTS vaild entry count

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskStatusValidEntryCnt(uint32_t channel, uint32_t* pVaildCnt)
{
    NFID_CHANNEL_CHECK(channel);

    *pVaildCnt = rNfid[channel].manualTaskFifoPointerAndAvailibilityCount.b.NFID_TSM_MTS_VCNT;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get manual task status fifo avialable entry count

    @param[in] channel           Channel index from 0-15.
    @param[in] pAvailCnt         Using to recieve the MTS available entry count

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetManualTaskStatusAvialEntryCnt(uint32_t channel, uint32_t* pAvailCnt)
{
    NFID_CHANNEL_CHECK(channel);

    *pAvailCnt = rNfid[channel].manualTaskFifoPointerAndAvailibilityCount.b.NFID_TSM_MTS_ACNT;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure manual IO through register which are used to control the NAND interface.
    The field of NfidManualNandIoCtrl_t are directly mapping the the NAND interface signal.

    @param[in] channel           Channel index from 0-15.
    @param[in] mioCtrl           NfidManualNandIoCtrl_t data which fields are directly mapping the the NAND interface signal.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigManualIoCtrl(uint32_t channel, NfidManualNandIoCtrl_t mioCtrl)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].manualIoCtrlRegister.all = mioCtrl.all;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Fill one byte manal IO data to the register. When the ME field of NfidManualNandIoCtrl_t enable, Data
    input to the NAND when DOE field of NfidManualNandIoCtrl_t is 0.

    @param[in] channel           Channel index from 0-15.
    @param[in] data              Manual IO transfer data(1BYTE)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_FillOneByteManualIoData(uint32_t channel, uint32_t data)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].manualIoModeDataRegister.all = data;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get one byte manual IO data from register. When the ME field of NfidManualNandIoCtrl_t enable, Data output
    from the NAND when DOE field of NfidManualNandIoCtrl_t is 1.

    @param[in] channel           Channel index from 0-15.
    @param[in] jobIndex          job entry index from the register

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetOneByteManualIoData(uint32_t channel, uint32_t* OutputData)
{
    NFID_CHANNEL_CHECK(channel);

    *OutputData = rNfid[channel].manualIoModeDataRegister.all;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable Phase Processor Lock. When the Phase Processor is locked, it doesn’t accept any request from the LJPs, and
    the LJP stops its internal timer that is used to trigger the Job time-out event. Therefore, the firmware can take its time to handle the error.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: enable phase processor lock
                                 FALSE: disable phase processor lock

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisablePPLock(uint32_t channel, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidPhaseProcesserLockingControl.b.NFID_PP_CTRL_LOCK = (enDisable) ? 1 : 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check Phase Processor whether it is in idle.

    @param[in] channel           Channel index from 0-15.
    @param[in] pPpStt            Using to recieve phase processor status
                                 0: idle
                                 1: busy

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_CheckPhaseProcesserStatus(uint32_t channel, uint32_t* pPpStt)
{
    NFID_CHANNEL_CHECK(channel);

    *pPpStt = rNfid[channel].nfidPhaseProcesserStatus.b.NFID_PP_STT;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Lun Job Processor error handling configuration

    @param[in] channel           Channel index from 0-15.
    @param[in] lae               LUN Abort Enable when error occurs,Only Valid when mme=0
                                 0h: LJP doesn't set internal LUn Abort Flag
                                 1h: LJP sets internal LUN Abort Flag if Job time out occurs
                                 2h: LJP sets internal LUN Abort Flag if Job time out occurs or OP/BCT Memory Parity Error
                                 3h: LJP sets internal LUN Abort Flag if any error occurs
    @param[in] mme               Manual Mode Enable when error occurs
                                 0h: LJP doesn't enter Manual Mode
                                 1h: LJP enters Manual Mode
    @param[in] pae               Program Abort Enable when program failure occurs
                                 0h: LJP doesn't set internal Program Abort Flag
                                 1h: LJP sets internal Program Abort Flag

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_LjpErrorHandlingConfiguration(uint32_t channel, uint32_t lae, uint32_t mme, uint32_t pae)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidLjpErrorHandling.b.NFID_LJP_CFG_ERH_LAE = GET_BITS(lae, 1, 0);
    rNfid[channel].nfidLjpErrorHandling.b.NFID_LJP_CFG_ERH_MME = GET_BIT(mme, 0);
    rNfid[channel].nfidLjpErrorHandling.b.NFID_LJP_CFG_ERH_PAE = GET_BIT(pae, 0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Exceptional Operation Lookup Table Entry which contains the physical address of the Exceptional Operations'Micro Sequence
    in the Operation Memory.The table has total 8 entries. Each entry is 6 Dwords and each Dword corresponds to an Exceptional Event.

    @param[in] channel           Channel index from 0-15.
    @param[in] lutIdx            Exceptional Operation Lookup Table Index
    @param[in] eceLut            Exceptional Operation Lookup Table entry, each field of NfidEceLut_t is the physical address
                                 of the Exceptional Operations'Micro Sequence

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetEceLookupTable(uint32_t channel, NfidEceLutIdx_t lutIdx, NfidEceLut_t eceLut)
{
    NFID_CHANNEL_CHECK(channel);

    NfidEceLut_t* pEceLutBase = (NfidEceLut_t*)((uint32_t)&rNfid[channel].nfidCrEepTblEntry0.all + lutIdx * sizeof(NfidEceLut_t));

    pEceLutBase->DW[0] = eceLut.DW[0];
    pEceLutBase->DW[1] = eceLut.DW[1];
    pEceLutBase->DW[2] = eceLut.DW[2];
    pEceLutBase->DW[3] = eceLut.DW[5];
    pEceLutBase->DW[4] = eceLut.DW[4];
    pEceLutBase->DW[5] = eceLut.DW[3];

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Suspend Exception switching. when enabled, the LJP can move from current exceptional state to another exceptional state.

    @param[in] channel           Channel index from 0-15.
    @param[in] switchBitmap      Only bit[6:0] is valid, when the bit is set, the current exceptional state to another exceptional state
                                 is enabled.
                                 BIT[0]: Enables entering nested exception from Program Suspend to IPR.
                                 BIT[1]: Enables entering nested exception from Program Suspend to Cache Read.
                                 BIT[2]: Enables entering nested exception from Erase Suspend to IPR.
                                 BIT[3]: Enables entering nested exception from Erase Suspend to Program Suspend.
                                 BIT[4]: Enables entering nested exception from Erase Suspend to Cache Read.
                                 BIT[5]: Enables entering nested exception from Data-in Suspend to CR.
                                 BIT[6]: Enables entering nested exception from Data-in Suspend to IPR.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigSuspendExceptionSwitching(uint32_t channel, uint32_t switchBitmap)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidSuspendExceptionalStateCfg.b.NFID_ECE_OP_CFG_PSUS_IPR = GET_BIT(switchBitmap, 0);
    rNfid[channel].nfidSuspendExceptionalStateCfg.b.NFID_ECE_OP_CFG_PSUS_CR = GET_BIT(switchBitmap, 1);
    rNfid[channel].nfidSuspendExceptionalStateCfg.b.NFID_ECE_OP_CFG_ESUS_IPR = GET_BIT(switchBitmap, 2);
    rNfid[channel].nfidSuspendExceptionalStateCfg.b.NFID_ECE_OP_CFG_ESUS_PS = GET_BIT(switchBitmap, 3);
    rNfid[channel].nfidSuspendExceptionalStateCfg.b.NFID_ECE_OP_CFG_ESUS_CR = GET_BIT(switchBitmap, 4);
    rNfid[channel].nfidDsusExceptionalStateCfg.b.NFID_ECE_OP_CFG_DSUS_CR = GET_BIT(switchBitmap, 5);
    rNfid[channel].nfidDsusExceptionalStateCfg.b.NFID_ECE_OP_CFG_DSUS_IPR = GET_BIT(switchBitmap, 6);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the Suspend Exceptional Event Immune Bit of the suspended Job, include program suspend and erase suspend state.
    when acculumation timer limit reached, the firmware must control the hardware behavior right before the Resume Exceptional
    Operation is executed.The LJP can set the Suspend Exceptional Event Immune Bit of the suspended Job. It basically disables
    the Suspend Exceptional Event from happening again after the suspended Job is resumed. Otherwise, the LJP resets the Suspend
    Time Limit Timer. It basically allows the suspended Job to be suspended again with another Accumulation Time Limit value after
    the Job is resumed.

    @param[in] channel           Channel index from 0-15.
    @param[in] psImmBit          Set Program Suspend Immune bit when acculumation timer limit reached.
    @param[in] esImmBit          Set Erase Suspend Immune bit when acculumation timer limit reached.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigSuspendedJobImmuneBit(uint32_t channel, uint32_t psImmBit, uint32_t esImmBit)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidSuspendExceptionalStateCfg.b.NFID_ECE_OP_TML_CFG_ESUS = GET_BIT(esImmBit, 0);
    rNfid[channel].nfidSuspendExceptionalStateCfg.b.NFID_ECE_OP_TML_CFG_PSUS = GET_BIT(psImmBit, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the number of time that the current Job enter suspend state, include program suspend and erase suspend state.
    The number of time that the current Job has been suspended hasn’t exceeded the times

    @param[in] channel           Channel index from 0-15.
    @param[in] psTimes           The number of program minnimum times that the job enter suspend state
    @param[in] esTimes           The number of erase minnimum times that the job enter suspend state

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetJobEnterSuspendStateTimes(uint32_t channel, uint32_t psTimes, uint32_t esTimes)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidSuspendExceptionalStateCfg.b.NFID_ECE_OP_MNS_ESUS = GET_BITS(esTimes,7,0);
    rNfid[channel].nfidSuspendExceptionalStateCfg.b.NFID_ECE_OP_MNS_PSUS = GET_BITS(psTimes,5,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure NFID Suspend Exceptional State Phase Wait Time Adjustment include program suspend and erase suspend state.
    When exit Suspend state,the LJP adjusts the Phase Wait Time timer of suspended Job by subtracting a adjustment value from
    the current Phase Wait Time timer.The adjustment of the Phase Wait Time is mainly used to cover the suspend and resume
    command latency (i.e. time that is spent during Exception Operations).

    @param[in] channel           Channel index from 0-15.
    @param[in] psWaitTime        Phase Wait Time adjustment for Program Suspend. If 0, ignore the adjustment.
    @param[in] esWaitTime        Phase Wait Time adjustment for Erase Suspend. If 0, ignore the adjustment.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigSuspendPhaseWaitTimeAdjustment(uint32_t channel, uint32_t psWaitTime, uint32_t esWaitTime)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidSuspendExceptionalStatePwtAdjustment.b.NFID_ECE_OP_PWT_ADJ_PSUS = GET_BITS(psWaitTime,11,0);
    rNfid[channel].nfidSuspendExceptionalStatePwtAdjustment.b.NFID_ECE_OP_PWT_ADJ_ESUS = GET_BITS(esWaitTime,15,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set NFID Suspend Exceptional State Accumulation Time include program suspend and erase suspend state.The LUN Job Processor (LJP)
    used Accumulation Time Limit to prevent starvation or hanging issue for the Suspend Exceptional Event.When the Suspend Time Limit Timer
    goes over the Time Limit, the LJP is forced to exit the Suspend Exceptional State by executing the Resume Exceptional Operation after
    it finishes the on-going Job executed during the Suspend Exceptional State.

    @param[in] channel           Channel index from 0-15.
    @param[in] psAccTime         Program suspend accumulation time limit.Setting of 0 means no time limit.
    @param[in] esAccTime         Erase suspend accumulation time limit. Setting of 0 means no time limit

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetSuspendAccumulationTime(uint32_t channel, uint32_t psAccTime, uint32_t esAccTime)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidEraseSuspendExceptionalStateAccumulationTime.b.NFID_ECE_OP_TML_ESUS = GET_BITS(esAccTime,23,0);
    rNfid[channel].nfidProgramSuspendExceptionalStateAccumulationTime.b.NFID_ECE_OP_TML_PSUS = GET_BITS(psAccTime,23,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set NFID Suspend Exceptional State Desired duration Time include program suspend and erase suspend state. When set non-zero,the LJP
    must stay in the Suspend Exceptional State before timer is expired regardless whether the Suspend Exceptional Event has been detected or not.
    When the timer is expired, the LJP is forced to exit the Suspend Exceptional State even if the Suspend Exceptional Event has been detected.
    The LJP doesn’t modify the Suspend Exceptional Event Immune Bit (i.e. set to 1h) of the suspended Job. when set zero, diable the feature.

    @param[in] channel           Channel index from 0-15.
    @param[in] psDurTime         Program Suspend Desired state duration time.Setting of 0 means LJP will exit suspend exceptional state
                                 if next job doesn't meet the criteria once current job is finished
    @param[in] esDurTime         Erase Suspend Desired state duration time. Setting of 0 means LJP will exit suspend exceptional state
                                 if next job doesn't meet the criteria once current job is finished.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetSuspendDesiredDurationTime(uint32_t channel, uint32_t psDurTime, uint32_t esDurTime)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidSuspendExceptionalStateDesiredDurationTime.b.NFID_ECE_OP_DSD_PSUS = GET_BITS(psDurTime,15,0);
    rNfid[channel].nfidSuspendExceptionalStateDesiredDurationTime.b.NFID_ECE_OP_DSD_ESUS = GET_BITS(esDurTime,15,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set NFID Exceptional State Time Limit include Cache read, IPR and Data-in Suspend.When the internal timer goes over the Time Limit,
    the LJP sets the Exceptional Event Immune Bit of the Job that is currently being executed to disable further Exceptional Event checking
    for the Job.This enforces the LJP to exit the Exceptional State after it finishes the on-going Job executed during the Exceptional State.

    @param[in] channel           Channel index from 0-15.
    @param[in] crTime            Time limit for Cache Read exceptional event.Setting of 0 means no time limit.
    @param[in] iprTime           Time limit for IPR exceptional event.Setting of 0 means no time limit.
    @param[in] dsusTime          Time limit for Data-in Suspend exceptional event.Setting of 0 means no time limit.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetExceptionTimeLimt(uint32_t channel, uint32_t crTime, uint32_t iprTime, uint32_t dsusTime)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidCrExceptionalStateCfg.b.NFID_ECE_OP_TML_CRD = GET_BITS(crTime,15,0);
    rNfid[channel].nfidIprExceptionalStateCfg.b.NFID_ECE_OP_TML_IPR = GET_BITS(iprTime,15,0);
    rNfid[channel].nfidDsusExceptionalStateCfg.b.NFID_ECE_OP_TML_DSUS = GET_BITS(dsusTime,15,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set NFID Suspend Exceptional State Min Wait Time include program suspend and erase suspend state.

    @param[in] channel           Channel index from 0-15.
    @param[in] minPsTime         Minimum Wait Time after Program Resume before the next suspend.
    @param[in] minEsTime         Minimum Wait Time after Erase Resume before the next suspend.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetSuspendMinWaitTime(uint32_t channel, uint32_t minPsTime, uint32_t minEsTime)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidSuspendExceptionalStateMinWaitTime.b.NFID_ECE_OP_MWT_ESUS = GET_BITS(minEsTime,14,0);
    rNfid[channel].nfidSuspendExceptionalStateMinWaitTime.b.NFID_ECE_OP_MWT_PSUS = GET_BITS(minPsTime,13,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief For 1333B0 only, FCT will have the option to select one of the two values for the parameter tRSPSPD based on program suspend threshold.
    This API is used to another tRSPSPD value and  program suspend threshold for program suspend state on B0.
    FCT will Select NFID_ECE_OP_MWT_PSUS[13:0] which is set in API HalNfid_SetSuspendMinWaitTime when (suspend count < NFID_ECE_OP_MWT_SEL_PSUS_THR[5:0])
    FCT will Select NFID_ECE_OP_MWT_PSUS_1[13:0] which is set in current API when (suspend count >= NFID_ECE_OP_MWT_SEL_PSUS_THR[5:0])

    @param[in] channel           Channel index from 0-15.
    @param[in] psCntThr          Program suspend threshold.Bits[6:0]
    @param[in] minPsTime1        Minimum Wait Time 1 after Program Resume before the next suspend.Bits[14:0],Unit is 100ns.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetProgSuspendMinWaitTime1(uint32_t channel, uint32_t psCntThr, uint32_t minPsTime1)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidProgramSuspendMinWaitCfg.b.NFID_ECE_OP_MWT_SEL_PSUS_THR = GET_BITS(psCntThr,6,0);
    rNfid[channel].nfidProgramSuspendMinWaitCfg.b.NFID_ECE_OP_MWT_PSUS_1 = GET_BITS(minPsTime1,14,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Set NFID Inquiry limit and Inquiry interval time for a High Priority Program Job or
    a Program Job that is requested out-of-order as part of Erase Suspend for B0

    @param[in] channel           Channel index from 0-15.
    @param[in] inqLimit          Inquiry limit from 0 -511.
    @param[in] inqIntvalTime     Inquiry interval value from 0 -511.(Unit is NFID_CLK_PERIOD)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetInquiryLimitAndIntervalTime(uint32_t channel,uint32_t inqLimit, uint32_t inqIntvalTime)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidBdsRequestInterval.b.NFID_LJS_CFG_PBS_INQ_LMT = GET_BITS(inqLimit,8,0);
    rNfid[channel].nfidBdsRequestInterval.b.NFID_LJS_INQUIRY_INTVAL = GET_BITS(inqIntvalTime,8,0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Enable or disable LJS Inquiry BDS slot for Second CW when Xfer count >=2 AU on B0 (only applicable when Xfer count are more than 1,
    for 1 CW case it is always set to 0 internally)

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: enable LJS Inquiry BDS slot for Second CW
                                 FALSE: disable LJS Inquiry BDS slot for Second CW

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableLjsInquiryBdsSlotForSecondCw(uint32_t channel, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidLjsCfg.b.NFID_LJS_CFG_PBS_INQM = (enDisable) ? 1 : 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the max numebr of IPR jobs that can be execute at the same time for the IPR Exceptional Event

    @param[in] channel           Channel index from 0-15.
    @param[in] jobNum            The max numebr of IPR jobs

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetIprExceptionJobNumber(uint32_t channel, uint32_t jobNum)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidIprExceptionalStateCfg.b.NFID_ECE_OP_NUM_IPR = GET_BITS(jobNum,2,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable IPR Exceptional Operations. Currently all the NAND Venders don’t require any operation for
    entering and exiting the IPR Exceptional State. The Exceptional Operations are mainly designed to handle the future
    NAND which may require those operations.

    @param[in] channel           Channel index from 0-15.
    @param[in] aeopEndisable     TRUE: Enable IPR Activation Operation.
                                 FALSE: Disable IPR Activation Operation.
    @param[in] deopEndisable     TRUE: Enable IPR Deactivation Operation.
                                 FALSE: Disable IPR Deactivation Operation.

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableIprExceptionOp(uint32_t channel, bool aeopEndisable, bool deopEndisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidIprExceptionalStateCfg.b.NFID_ECE_OP_CFG_IPR_AEOP_EN = (aeopEndisable) ? 1 : 0;
    rNfid[channel].nfidIprExceptionalStateCfg.b.NFID_ECE_OP_CFG_IPR_DEOP_EN = (deopEndisable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Enable or disable IPR jobs priority (default 0)

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable IPR jobs priority
                                 FALSE: Disable IPR jobs priority

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableIprJobPriority(uint32_t channel, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidIprExceptionalStateCfg.b.NFID_ECE_OP_CFG_IPR_PRI_DIS = (enDisable == FALSE) ? 1 : 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Set the time to wait for a new IPR after one is finished for the IPR Exceptional Event in units of 100ns

    @param[in] channel           Channel index from 0-15.
    @param[in] waitTime          wait Time(units of 100ns)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetIprExceptionWaitTime(uint32_t channel, NfidIprExceptionWaitTime_t waitTime)
{
    NFID_CHANNEL_CHECK(channel);

    if (waitTime >= cNfidIprExcWaitTimeEnd)
    {
        return cEcInvalidParameter;
    }

    rNfid[channel].nfidIprExceptionalStateCfg.b.NFID_ECE_OP_CFG_IPR_REQ_TML = waitTime;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Only for 1333B0, Select Arbitration option Erase rule under exception event

    @param[in] channel           Channel index from 0-15.
    @param[in] arbOpt            Arbitration Option
                                  cNfidLjsSearchNextJobsWithSameEeBeforeOrAfterEraseJobs:LJS will schedule next Jobs with matching EE criterion, which came before or after erase jobs
                                  cNfidLjsSearchNextJobsWithSameEeOnlyBeforeEraseJobs:LJS will schedule next Jobs with matching EE criterion, which came only before erase jobs (default)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetLjsArbOptForEraseRuleUnderExceEvent(uint32_t channel, NfidLjsArbOptForEraseRule_t arbOpt)
{
    NFID_CHANNEL_CHECK(channel);

    if (arbOpt >= cNfidLjsSearchArbOptForEraseRuleEnd)
    {
        return cEcInvalidParameter;
    }

    rNfid[channel].nfidLjsCfg.b.NFID_LJS_CFG_ARB_OPT = arbOpt;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable Erase Background Read Interleave ID checking. When set, it ensure the current Job and the next scheduled Job
    Interleave ID(s) shall not overlap.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable EBR Interleave ID Check
                                 FALSE: Disable EBR Interleave ID Check

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableEbrInterIdChecking(uint32_t channel, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidBackgroundReadExceptionalStateCfg.b.NFID_ECE_OP_CFG_EBR_ITC_EN = (enDisable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable Interleave ID check with the same ITG/IT_ID for CR(Cache Read) exception. only available for 1333 B0
    CR must involve the same plane from the start of the CR sequence until the end.
    Thus a check needs to be implemented to ensure all CR jobs which are involved
    together affect the same planes.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable CR exception Interleave ID Check
                                 FALSE: Disable CR exception Interleave ID Check

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableCrExcInterIdChecking(uint32_t channel, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidCrExceptionalStateCfg.b.NFID_ECE_OP_CFG_CR_ITC_EN = (enDisable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable Data-In Suspend Interleave ID checking.When set, it ensure the current Job and the next scheduled Job
    Interleave ID(s) shall not overlap.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable Data In Suspend Interleave ID Check
                                 FALSE: Disable Data In Suspend Interleave ID Check

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableDiSusInterIdChecking(uint32_t channel, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidDsusExceptionalStateCfg.b.NFID_ECE_OP_CFG_DSUS_ITC_EN = (enDisable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the Assertion Operations Micro Senquence Pointers when initialization

    @param[in] channel           Channel index from 0-15.
    @param[in] volPtr            Volume select micro sequence pointer
    @param[in] devPtr            Dev Reset micro sequence pointer
    @param[in] lunPtr            Lun Reset  micro sequence pointer

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetAssertOpMsPtr(uint32_t channel, uint32_t volPtr, uint32_t devPtr, uint32_t lunPtr)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidAseVolumeSelectPointer.b.NFID_ASE_OP_PTR_VLS = GET_BITS(volPtr, 12, 0);
    rNfid[channel].nfidAseConfigAndRstPointerSetting.b.NFID_ASE_OP_PTR_LRS = GET_BITS(lunPtr, 12, 0);
    rNfid[channel].nfidAseConfigAndRstPointerSetting.b.NFID_ASE_OP_PTR_DRS = GET_BITS(devPtr, 12, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief The NFID abort request has 2 types, weak and strong abort, if the ECU/
    NFID is reporting error, the strong request is used, otherwise, weak abort is
    used. This API is using to configure the weak abort configuration.

    @param[in] channel                  Channel index from 0-15.
    @param[in] enAbmProgramWeakJob      Enable or Disable abort bitmap support program weak abort
                                        TRUE: Weak LUN abort for program jobs only after current job is finished.
                                        FALSE: Weak LUN abort for program jobs even though current job is executed.
    @param[in] enSelWeakJob             Enable or Disable selective weak abort
                                        TRUE: Selective weak abort only after current job is finished.
                                        FALSE: Selective weak abort only even though current job is executed.
    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_WeakJobAbortConfiguration(uint32_t channel, bool enAbmProgramWeakJob, bool enSelWeakJob)
{
    NFID_CHANNEL_CHECK(channel);
    NfidAbortCfg_t abtCfg;

    abtCfg.all = 0;
    abtCfg.b.NFID_LJP_CFG_ABM_SAO = enSelWeakJob;
    abtCfg.b.NFID_LJP_CFG_ABM_PAO = enAbmProgramWeakJob;

    rNfid[channel].nfidAbortCfg.all = abtCfg.all;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Volume-LUN Select assertion operation, include Setting the type of ID (i.e. Volume ID or LUN ID) that should be monitored and checked,
    and Enable or disable Volume-LUN select assertion detection.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable Volume-LUN Select Assertion Detection
                                 FALSE: Disable Volume-LUN Select Assertion Detection
    @param[in] vlsId             The type of ID (i.e. Volume ID or LUN ID) that should be monitored and checked
                                 1: Volume
                                 0: LUN

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigVolLunSelAssertOp(uint32_t channel, bool enDisable, uint32_t vlsId)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidAseConfigAndRstPointerSetting.b.NFID_ASE_OP_CFG_VLS_EN = (enDisable) ? 1 : 0;
    rNfid[channel].nfidAseConfigAndRstPointerSetting.b.NFID_ASE_OP_CFG_VLS_TYPE = GET_BIT(vlsId, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable LUN Reset Assertion Event. Since not all the NAND supports the LUN Reset, the firmware must enable or
    disable this Assertion Event. If the LUN Reset is available, the LUN Job Processor always choose the LUN Reset over the Device
    Reset unless the Device Reset is necessary. Otherwise, the LUN Job Processor always chooses Device Reset.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable the Lun Reset Assertion Event
                                 FALSE: Disable the Lun Reset Assertion Event

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableLunResetAssertEvent(uint32_t channel, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidAseConfigAndRstPointerSetting.b.NFID_ASE_OP_CFG_LRS = (enDisable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure Bus Anormaly Event, include enable or disable Transfer Pausing Anomaly Operations and Set the Anomaly Operations
    (i.e. the physical location of the Bus Control Sequence in the Bus Control Table) pointers. Each operation can’t consume more
    than 64 bytes of Bus Control Table that is call Anomaly Operation Region.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable the Transfer Pausing Anomaly Operations
                                 FALSE: Disable the Transfer Pausing Anomaly Operations
    @param[in] outPausePtr       Program+pause pointer, from 1 to 16 entry
    @param[in] outResPtr         Program+pause pointer, from 1 to 16 entry
    @param[in] inPausePtr        Read+pause pointer, from 1 to 16 entry
    @param[in] inResPtr          Read+pause pointer, from 1 to 16 entry

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigBusAnormalyEvent(uint32_t channel, bool enDisable, uint32_t outPausePtr, uint32_t outResPtr, uint32_t inPausePtr, uint32_t inResPtr)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].busAnomalyEventBctPointerAndCfg.b.NFID_BAE_OP_CFG = (enDisable) ? 1 : 0;
    rNfid[channel].busAnomalyEventBctPointerAndCfg.b.NFID_BASE_OP_IN_PAUSE_PTR = GET_BITS(inPausePtr, 2, 0);
    rNfid[channel].busAnomalyEventBctPointerAndCfg.b.NFID_BASE_OP_IN_RESUME_PTR = GET_BITS(inResPtr, 2, 0);
    rNfid[channel].busAnomalyEventBctPointerAndCfg.b.NFID_BASE_OP_OUT_RESUME_PTR = GET_BITS(outResPtr, 2, 0);
    rNfid[channel].busAnomalyEventBctPointerAndCfg.b.NFID_BAE_OP_OUT_PAUSE_PTR = GET_BITS(outPausePtr, 2, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set the transfer to paused at a specific transfer granularity, regardless of the transfer direction.
    For example, the pausing can only occur for every 16 bytes transfer. when FW set the granularity, the hardware
    can avoid NAND violation by accumulating enough data before it initiates the data transfer to the destination.

    @param[in] channel           Channel index from 0-15.
    @param[in] bufSize           0: task manager 1 DW in rd/wr fifo buffer in event of pausing during program or read
                                 1: task manager 2 DW in rd/wr fifo buffer in event of pausing during program or read
                                 2: task manager 4 DW in rd/wr fifo buffer in event of pausing during program or read
                                 3: task manager 8 DW in rd/wr fifo buffer in event of pausing during program or read
                                 4: task manager 16 DW in rd/wr fifo buffer in event of pausing during program or read
                                 5: task manager 32 DW in rd/wr fifo buffer in event of pausing during program or read

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetAnormalyTransferPausingSize(uint32_t channel, uint32_t bufSize)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].taskManagerBusAnomalyBufferSize.b.NFID_TM_BAE_BUF_SIZE = GET_BITS(bufSize, 2, 0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief configure the warmup cycle before the data transfer. The warmup cycle is the dummy RE toggles (read direction)
    or DQS toggles (program direction) that should be inserted before the actual data is transferred.

    @param[in] channel           Channel index from 0-15.
    @param[in] rdCycle           Read Warm up cycle number, 0h: 0 warmup cycle; 1h: 1 warmup cycles; 2h: 2 warmup cycles;
                                 3h: 4 warmup cycles; 4h: 8 warmup cycles; 5h: 16 warmup cycles; 6h: 32 warmup cycles; 7h: 64 warmup cycles
    @param[in] wrCycle           Write Warm up cycle number, 0h: 0 warmup cycle; 1h: 1 warmup cycles; 2h: 2 warmup cycles;
                                 3h: 4 warmup cycles; 4h: 8 warmup cycles; 5h: 16 warmup cycles; 6h: 32 warmup cycles; 7h: 64 warmup cycles
    @param[in] enDisable         Enable/Disable warm up cycle DQS(only for B0)
                                 TRUE: enable warm up cycle DQS
                                 FALSE: disable warm up cycle DQS
    @param[in] enDisableInSdr    Enable/Disable warm up cycle in SDR mode(only for B0)
                                 TRUE: enable warm up cycle in SDR mode
                                 FALSE: disable warm up cycle in SDR mode

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigWarmupCycle(uint32_t channel, uint32_t rdCycle, uint32_t wrCycle, bool enDisable, bool enDisableInSdr)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].warmupCycleCfg.b.NFID_TSM_WRM_CYC_R = GET_BITS(rdCycle, 2, 0);
    rNfid[channel].warmupCycleCfg.b.NFID_TSM_WRM_CYC_P = GET_BITS(wrCycle, 2, 0);
    rNfid[channel].warmupCycleCfg.b.NFID_TSM_WRM_CYC_DQS_MSK_DIS = (enDisable) ? 1 : 0;
    rNfid[channel].nfidModuleId.b.NFID_MODULE_ID = (enDisableInSdr) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief NFID Device Chain Configuration, If the CER is adopted, the firmware can choose Target level (i.e. NAND Host Target
    or NAND Target). Otherwise, the chain is always applied on NAND Target level.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: NAND Host Target level
                                 FALSE:  NAND Target level

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigDeviceChain(uint32_t channel, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidDeviceChainCfg.b.NFID_LJP_CFG_TCS = (enDisable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable the static clock gating for the whole channel.
    Set this bit to 1 to enable Static Clk Gating.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable static clock gating for the whole channel
                                  FALSE:Disable static clock gating for the whole channel

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableStaticClkGating(uint32_t channel, uint32_t enable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidMemoryTimingAndClkGatingCtrl.b.NFID_STATIC_CLK_GATING_EN = enable & 0x1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable the dynamic clock gating for the whole channel.
    Set this bit to 1 to enable dynamic Clk Gating.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable static clock gating for the whole channel
                                  FALSE:Disable static clock gating for the whole channel

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableDynamicClkGating(uint32_t channel, uint32_t enable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidMemoryTimingAndClkGatingCtrl.b.NFID_DYNAMIC_CLK_GATING_EN = enable & 0x1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Used to NFID soft Reset to reset the whole NFID for a channel.

    @param[in]  channel           channel ID: 0 - 15
                enable            TRUE: Do reset
                                  FALSE: Clear the reset bit

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SoftReset(uint32_t channel, bool enable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidMemoryTimingAndClkGatingCtrl.b.NFID_TOP_CTRL_RST = ((enable) ? 1 : 0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Used to Force Vol/LUn table inside Phase Processor to Reset.

    @param[in]  channel           channel ID: 0 - 15

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ForceResetLunTableInPhaseProcessor(uint32_t channel)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidAseConfigAndRstPointerSetting.b.NFID_VOL_LUN_TBL_RST = 1;
    rNfid[channel].nfidAseConfigAndRstPointerSetting.b.NFID_VOL_LUN_TBL_RST = 0;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Time interval between the BDS allocate Request originating inside Data Manger if
    the first allocate request is not successful. Data manger send BDS Allocate interval when there
    is pending allocate request. Unit is NFID_CLK_PERIOD.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  value             time interval

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDtmAllocateTimeInterval(uint32_t channel, uint32_t value)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidBdsRequestInterval.b.NFID_DTM_ALLOCATE_INTVAL = GET_BITS(value,7,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Time interval between the BDS Inquiry Request originating inside Lun Job Scheduler if
    the first inquiry request is not successful,LUN Job Scheduler send BDS Inquiry interval when
    inquiry didn't suceed. Unit is NFID_CLK_PERIOD.

    @param[in]  channel           channel ID, from 0 to 15, each channel include 8 column address
    @param[in]  value             time interval

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetLjsInquiryTimeInterval(uint32_t channel, uint32_t value)
{
    // Error handle for illegal channel
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].nfidBdsRequestInterval.b.NFID_LJS_INQUIRY_INTVAL = GET_BITS(value,7,0);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable Phase target chain automatically once LJP enters Cache Read Exceptional state.
    Scenario is when NAND doesn't allow LUN Interleaving, once it enters Cache Read or DIS exceptional state.
    Used for some NAND vendor which don't support LUN interleaving once CR is started.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable Cache Read Interleave
                                  FALSE:Disable Cache Read Interleave

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableCacheReadInterleave(uint32_t channel, uint32_t enable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidCrExceptionalStateCfg.b.NFID_ECE_OP_CFG_CR_LIE = enable & 0x1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable Enable Phase target chain automatically once LJP enters Data-in Suspend Exceptional state.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable Data-in Suspend Interleave
                                  FALSE:Disable Data-in Suspend Interleave

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableDataInSuspendInterleave(uint32_t channel, uint32_t enable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidDsusExceptionalStateCfg.b.NFID_ECE_OP_CFG_DSUS_LIE = enable & 0x1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable Job Memory Error Inject.
    Force memory error for the next read. Once error occurs, self-clear

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable Job Memory Error Inject
                                  FALSE:Disable Job Memory Error Inject

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableJobMemErrInject(uint32_t channel, uint32_t enable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidJobMemoryErrorInjection.b.NFID_JOB_MEM_CTRL_FERR = enable & 0x1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable Operation Memory Error Inject.
    Force memory error for the next read. Once error occurs, self-clear

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable Operation Memory Error Inject
                                  FALSE:Disable Operation Memory Error Inject

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableOperationMemErrInject(uint32_t channel, uint32_t enable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidOperationMemoryErrorInjection.b.NFID_OP_MEM_CTRL_FERR = enable & 0x1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Used to enable or disable BCT Memory Error Inject.
    Force memory error for the next read. Once error occurs, self-clear

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  enable            TRUE:Enable BCT Memory Error Inject
                                  FALSE:Disable BCT Memory Error Inject

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnableBctMemErrInject(uint32_t channel, uint32_t enable)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidBctMemoryErrorInjection.b.NFID_BCT_MEM_CTRL_FERR = enable & 0x1;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the NFID inforamtion.

    @param[in] printf           stand for that the 'printf' function will be input as an input parameter
    @param[in] dumpFlag         the value stands for:
                                BIT(0): Dump REG info
                                BIT(1): Dump Bus monitor info
    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalNfid_DumpInfo(FctPrintf_t printf,uint32_t dumpFlag)
{
    uint32_t ch ;
    if(dumpFlag & cNfidDumpReg)
    {
        for(ch = 0; ch < MAX_HW_CHANNEL_NUM; ch++)
        {
            NfidDumpRegInfo(printf ,ch);
        }
    }
    if(dumpFlag & cNfidDumpBusMonitor)
    {
        NfidMonitorBusDump(printf);
    }
}
//-----------------------------------------------------------------------------
/**
    @brief dump the NFID REG inforamtion.

    @param[in] printf           stand for that the 'printf' function will be input as an input parameter
    @param[in] ch               channel id(0-15)
    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void NfidDumpRegInfo(FctPrintf_t printf ,uint32_t ch)
{
    uint32_t i;
    uint32_t baseAddr = (uint32_t)&rNfid[ch];
    printf("##:: [NFID REG FOR CH: 0x%X] ::##\n", ch);
    printf("Address 0x%X - 0x%X\n", baseAddr, baseAddr + sizeof(Nfid_t));
    HalFct_DumpRegU32(printf, (baseAddr + 0x0),   baseAddr + 0x138);
    HalFct_DumpRegU32(printf, (baseAddr + 0x148), baseAddr + 0x188);
    HalFct_DumpRegU32(printf, (baseAddr + 0x1BC), baseAddr + 0x1D8);
    HalFct_DumpRegU32(printf, (baseAddr + 0x1F0), baseAddr + 0x2C4);
    HalFct_DumpRegU32(printf, (baseAddr + 0x2CC), baseAddr + 0x2EC);
    HalFct_DumpRegU32(printf, (baseAddr + 0x2F8), baseAddr + 0x3D4);
    HalFct_DumpRegU32(printf, (baseAddr + 0x400), baseAddr + 0x44C);
    HalFct_DumpRegU32(printf, (baseAddr + 0x454), baseAddr + 0x45C);
    HalFct_DumpRegU32(printf, (baseAddr + 0x464), baseAddr + 0x470);
    HalFct_DumpRegU32(printf, (baseAddr + 0x478), baseAddr + 0x490);
    HalFct_DumpRegU32(printf, (baseAddr + 0x498), baseAddr + 0x4AC);
    HalFct_DumpRegU32(printf, (baseAddr + 0x4E0), baseAddr + 0x55C);
    HalFct_DumpRegU32(printf, (baseAddr + 0x600), baseAddr + 0x618);
    HalFct_DumpRegU32(printf, (baseAddr + 0x620), baseAddr + 0x62C);
    HalFct_DumpRegU32(printf, (baseAddr + 0x680), baseAddr + 0x680);
    HalFct_DumpRegU32(printf, (baseAddr + 0x69C), baseAddr + 0x6A4);
    HalFct_DumpRegU32(printf, (baseAddr + 0x6B0), baseAddr + 0x6BC);
    HalFct_DumpRegU32(printf, (baseAddr + 0x740), baseAddr + 0x770);
    HalFct_DumpRegU32(printf, (baseAddr + 0x780), baseAddr + 0x7C4);
    HalFct_DumpRegU32(printf, (baseAddr + 0x7CC), baseAddr + 0x7CC);

    for (i = 0; i < MAX_LJP_NUM; i++)
    {
        HalFct_DumpRegU32(printf, baseAddr + 0x800 + i * 0x80, baseAddr + 0x810 + i * 0x80);
        HalFct_DumpRegU32(printf, baseAddr + 0x81C + i * 0x80, baseAddr + 0x81C + i * 0x80);
        HalFct_DumpRegU32(printf, baseAddr + 0x838 + i * 0x80, baseAddr + 0x858 + i * 0x80);
    }

    HalFct_DumpRegU32(printf, (baseAddr + 0x1000), baseAddr + 0x103C);
    HalFct_DumpRegU32(printf, (baseAddr + 0xFFFC), baseAddr + 0xFFFC);
}
//-----------------------------------------------------------------------------
/**
    @brief dump the NFID Monitor Bus inforamtion.

    @param[in] printf           stand for that the 'printf' function will be input as an input parameter
    @param[in] ch               channel id(0-15)
    @return None.
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void NfidMonitorBusDump(FctPrintf_t printf)
{
    uint32_t ch,ljpId,ljsId;
    printf("##:: [PHASE PROCESSOR:DW from NFID_TRP_DW0-3 DUMP] ::##\n");
    for(ch = 0; ch < MAX_HW_CHANNEL_NUM; ch ++)
    {
        uint32_t baseAddr = (uint32_t)&rNfid[ch];
        rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D0SEL = 1;
        rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D1SEL = 1;
        rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D2SEL = 1;
        rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D3SEL = 1;
        printf("CH%d 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",ch,baseAddr + 0x764,
            MV_REG_READ_DWORD(baseAddr, 0x764),
            MV_REG_READ_DWORD(baseAddr, 0x768),
            MV_REG_READ_DWORD(baseAddr, 0x76C),
            MV_REG_READ_DWORD(baseAddr, 0x770));
    }

    printf("##:: [JDM/DM: DW from NFID_TRP_DW0-3 DUMP] ::##\n");
    for(ch = 0; ch < MAX_HW_CHANNEL_NUM; ch ++)
    {
        uint32_t baseAddr = (uint32_t)&rNfid[ch];
        rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D0SEL = 2;
        rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D1SEL = 2;
        rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D2SEL = 2;
        rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D3SEL = 2;
        printf("CH%d 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",ch,baseAddr + 0x764,
            MV_REG_READ_DWORD(baseAddr, 0x764),
            MV_REG_READ_DWORD(baseAddr, 0x768),
            MV_REG_READ_DWORD(baseAddr, 0x76C),
            MV_REG_READ_DWORD(baseAddr, 0x770));
    }

    printf("##:: [TASK MANAGER:DW from NFID_TRP_DW0-3 DUMP] ::##\n");
    for(ch = 0; ch < MAX_HW_CHANNEL_NUM; ch ++)
    {
        uint32_t baseAddr = (uint32_t)&rNfid[ch];
        rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D0SEL = 3;
        rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D1SEL = 3;
        rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D2SEL = 3;
        rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D3SEL = 3;
        printf("CH%d 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",ch,baseAddr + 0x764,
            MV_REG_READ_DWORD(baseAddr, 0x764),
            MV_REG_READ_DWORD(baseAddr, 0x768),
            MV_REG_READ_DWORD(baseAddr, 0x76C),
            MV_REG_READ_DWORD(baseAddr, 0x770));
    }

    printf("##:: [LJP ELA DUMP] ::##\n");
    for(ch = 0; ch < MAX_HW_CHANNEL_NUM; ch ++)
    {
        uint32_t baseAddr = (uint32_t)&rNfid[ch];
        uint32_t baseAddrLjm = (uint32_t)&rNfid[ch].nfidTracePortDwsSelForLjm0And1[0];
        for(ljpId = 0; ljpId < 8; ljpId ++)
        {
            rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D0SEL = 0;
            rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D1SEL = 0;
            rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D2SEL = 0;
            rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D3SEL = 0;
            rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_LJM_SEL = ljpId;
            volatile NfidTracePortDwsSelForLjm0And1_t *dwSel = (volatile NfidTracePortDwsSelForLjm0And1_t*)(baseAddrLjm + ljpId/2 * sizeof(uint32_t));
            if(ljpId % 2 == 0)
            {
                dwSel->all = 0;
                dwSel->b.NFID_TRP_CFG_D2SEL_LJM0 =1;
                dwSel->b.NFID_TRP_CFG_D3SEL_LJM0 =1;
            }
            else
            {
                dwSel->all = 0;
                dwSel->b.NFID_TRP_CFG_D2SEL_LJM1 =1;
                dwSel->b.NFID_TRP_CFG_D3SEL_LJM1 =1;
            }

            printf("------CH: 0x%X , LJP ID: 0x%X------\n", ch, ljpId);
            printf("Program 0x%x: 0x%08x \n",baseAddr + 0x760, MV_REG_READ_DWORD(baseAddr, 0x760));
            printf("Program 0x%x: 0x%08x \n",baseAddr + 0x740 + ljpId/2 * sizeof(uint32_t), MV_REG_READ_DWORD(baseAddr, 0x740 + ljpId/2 * sizeof(uint32_t)));
            printf("Read 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",baseAddr + 0x764,
                                                MV_REG_READ_DWORD(baseAddr, 0x764),
                                                MV_REG_READ_DWORD(baseAddr, 0x768),
                                                MV_REG_READ_DWORD(baseAddr, 0x76C),
                                                MV_REG_READ_DWORD(baseAddr, 0x770));
        }
    }

    printf("##:: [LJS/LJQM ELA  DUMP] ::##\n");
    for(ch = 0; ch < MAX_HW_CHANNEL_NUM; ch ++)
    {
        uint32_t baseAddr = (uint32_t)&rNfid[ch];
        uint32_t baseAddrLjm = (uint32_t)&rNfid[ch].nfidTracePortDwsSelForLjm0And1[0];
        for(ljsId = 0; ljsId < 8; ljsId ++)
        {
            rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D0SEL = 0;
            rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D1SEL = 0;
            rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D2SEL = 0;
            rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_D3SEL = 0;
            rNfid[ch].nfidTracePortCfg.b.NFID_TRP_CFG_LJM_SEL = ljsId;
            volatile NfidTracePortDwsSelForLjm0And1_t *dwSel = (volatile NfidTracePortDwsSelForLjm0And1_t*)(baseAddrLjm + ljsId/2 * sizeof(uint32_t));
            if(ljsId % 2 == 0)
            {
                dwSel->all = 0;
                dwSel->b.NFID_TRP_CFG_D2SEL_LJM0 =0;
                dwSel->b.NFID_TRP_CFG_D3SEL_LJM0 =0;
            }
            else
            {
                dwSel->all = 0;
                dwSel->b.NFID_TRP_CFG_D2SEL_LJM1 =0;
                dwSel->b.NFID_TRP_CFG_D3SEL_LJM1 =0;
            }

            printf("------CH: 0x%X , LJP ID: 0x%X------\n", ch, ljsId);
            printf("Program 0x%x: 0x%08x \n",baseAddr + 0x760, MV_REG_READ_DWORD(baseAddr, 0x760));
            printf("Program 0x%x: 0x%08x \n",baseAddr + 0x740 + ljsId/2 * sizeof(uint32_t), MV_REG_READ_DWORD(baseAddr, 0x740 + ljsId/2 * sizeof(uint32_t)));
            printf("Read 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",baseAddr + 0x764,
                                                MV_REG_READ_DWORD(baseAddr, 0x764),
                                                MV_REG_READ_DWORD(baseAddr, 0x768),
                                                MV_REG_READ_DWORD(baseAddr, 0x76C),
                                                MV_REG_READ_DWORD(baseAddr, 0x770));
        }
    }

    printf("##:: [LJP STATUS DUMP] ::##\n");
    for(ch = 0; ch < MAX_HW_CHANNEL_NUM; ch ++)
    {
        uint32_t baseAddr = (uint32_t)&rNfid[ch];
        for(ljpId = 0; ljpId < MAX_LJP_NUM; ljpId ++)
        {
            printf("------CH: 0x%X , LJP ID: 0x%X------\n", ch, ljpId);
            HalFct_DumpRegU32(printf,(baseAddr + 0x800 + ljpId * 0x80),baseAddr + 0x810 + ljpId * 0x80);
            HalFct_DumpRegU32(printf,(baseAddr + 0x81C + ljpId * 0x80),baseAddr + 0x81C + ljpId * 0x80);
            HalFct_DumpRegU32(printf,(baseAddr + 0x838 + ljpId * 0x80),baseAddr + 0x858 + ljpId * 0x80);
        }
    }

    printf("##:: [JOB MEM DUMP] ::##\n");
    for(ch = 0; ch < MAX_HW_CHANNEL_NUM; ch ++)
    {
        printf("------CH: 0x%X------\n", ch);
        rNfid[ch].nfidMemoryCtrl.b.NFID_JOB_MEM_CTRL_IERR = 1;
        HalFct_DumpMemU32(printf,HW_FCTS_ADDR + ch * 0x10000,0x2400);
        rNfid[ch].nfidMemoryCtrl.b.NFID_JOB_MEM_CTRL_IERR = 0;
    }

    printf("##:: [LUN MAP REGISTER DUMP] ::##\n");
    for(ch = 0; ch < MAX_HW_CHANNEL_NUM; ch ++)
    {
        uint32_t baseAddr = (uint32_t)&rNfid[ch];
        printf("-------Ch: 0x%X ------\n", ch);
        HalFct_DumpRegU32(printf,(baseAddr + 0x780),baseAddr + 0x7BC);
    }

    printf("##:: [PHASE PROCESSOR EXTERNAL REGISTERS] ::##\n");
    for(ch = 0; ch < MAX_HW_CHANNEL_NUM; ch ++)
    {
        uint32_t baseAddr = (uint32_t)&rNfid[ch];
        printf("CH%d Read 0x%x: 0x%08x 0x%08x 0x%08x 0x%08x \n",ch,baseAddr + 0x604,
                                    MV_REG_READ_DWORD(baseAddr, 0x604),
                                    MV_REG_READ_DWORD(baseAddr, 0x608),
                                    MV_REG_READ_DWORD(baseAddr, 0x60C),
                                    MV_REG_READ_DWORD(baseAddr, 0x610));
    }

    printf("##:: [LUN ABORT TABLE] ::##\n");
    for(ch = 0; ch < MAX_HW_CHANNEL_NUM; ch ++)
    {
        uint32_t baseAddr = (uint32_t)&rNfid[ch];
        printf("CH%d Read 0x%x: 0x%08x 0x%08x \n", ch, baseAddr + 0x7C0,
                            MV_REG_READ_DWORD(baseAddr, 0x7C0),
                            MV_REG_READ_DWORD(baseAddr, 0x7C4));
    }

}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable Internal VREF.There is only one VREF bus. If VREF_INT_EN = 1;
    PFVREFWHOA1 will generate 1/2*VDDQ to the VREFD. Please do not apply voltage to PAD's
    node because it might cause conflict with the internal VREF If VREF_INT_EN = 0; VREFD
    will get the VREF level from PAD.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable the Internal VREF
                                 FALSE: Disable the Internal VREF

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableInternalVref(uint32_t channel, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].ndphyInitializationCtrlAndSetting.b.NFID_NP_VREF_INT_EN = (enDisable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Asynchronous/SDR Device RE Delay Chain Control. This field controls the RE
    delay chain at 25 ps (typical) per step

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  delayValue        Delay Value

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDeviceReDelayChain(uint32_t channel, uint32_t delayValue)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].flashInterfaceDataLatchTimingControl.b.NFID_ASYNC_DLY_CTRL = GET_BITS(delayValue,7,0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief RE pin write delay selection.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  isWrite           true:configure the RE write delay
                                  false:configure the RE read delay
    @param[in]  delayValue        RE delay(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureReDelay(uint32_t channel, bool isWrite, uint32_t delayValue)
{
    NFID_CHANNEL_CHECK(channel);

    if(isWrite)
    {
        rNfid[channel].reSubphyControlAndSetting.b.NFID_RE_DLY_SEL = GET_BITS(delayValue,3,0);
    }
    else
    {
        rNfid[channel].reSubphyControlAndSetting.b.NFID_RE_RD_DLY_SEL = GET_BITS(delayValue,3,0);
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or disable DLL Auto Update,When this bit is enabled, the delay information from
    the master DLL will be updated to the slave delay automatically using QSP. The setting of
    UPDATE_EN signal will be ignored when this signal is set.

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Enable the DLL Auto Update
                                 FALSE: Disable the DLL Auto Update

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableDllAutoUpdate(uint32_t channel, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].dllControlRegister.b.NFID_DLL_AUTO_UPDATE_EN = (enDisable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the DLL Gain Control

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  dataRate          NAND data transfer rate

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureDllGainCtrl(uint32_t channel, NandPhyClockFreq_t freqMhz)
{
    NFID_CHANNEL_CHECK(channel);

    //if (dataRate <= cNandDataXferRate400MT)
    if (freqMhz <= cNandPhyClockFreq800Mhz)
    {
        rNfid[channel].dllControlRegister.b.NFID_DLL_GAIN2X = 2;
    }
    //else if (dataRate < cNandDataXferRate1066MT)
    else if (freqMhz < cNandPhyClockFreq2133Mhz)
    {
        rNfid[channel].dllControlRegister.b.NFID_DLL_GAIN2X = 1;
    }
    //else if (dataRate <= cNandDataXferRate1600MT)
    else if (freqMhz <= cNandPhyClockFreq3200Mhz)
    {
        rNfid[channel].dllControlRegister.b.NFID_DLL_GAIN2X = 0;
    }
    else
    {
        return cEcInvalidParameter;
    }
    return cEcNoError;
}


//-----------------------------------------------------------------------------
/**
    @brief Get DLL Lock Status.This signal is clocked by an internally-divided clock.
    Synchronize this signal first before using it functionally. If DLL_AUTO_UPDATE_EN=1(enable in API HalNfid_EnDisableDllAutoUpdate),
    the rising edge of DLL_LOCK will update the slave DLL. No initial dummy read or manual update
    is needed

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  pLockStatus       DLL Lock Status
                                  1:DLL is currently locked
                                  0:DLL is not yet locked.

    @return     Error_t           cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetDllLockStatus(uint32_t channel, uint32_t* pLockStatus)
{
    NFID_CHANNEL_CHECK(channel);

    *pLockStatus = rNfid[channel].dllControlRegister.b.NFID_DLL_LOCK;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get DLL Master Delay Output,Delay information from the master DLL

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  pDelayOutputData  DLL Master Delay Output

    @return     Error_t           cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetDllMasterDelayOutput(uint32_t channel, uint32_t* pDelayOutputData)
{
    NFID_CHANNEL_CHECK(channel);

    *pDelayOutputData = rNfid[channel].dllControlRegister.b.NFID_DLL_DELAY_OUT;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief set DQx pin write delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  dqSel             select DQ(from 0 to 7)
    @param[in]  delayValue        DQ delay(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqWrDelay(uint32_t channel, uint32_t dqSel, uint32_t delayValue)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].dqDlySelBit7To0.all &= ~ (0xF << (dqSel*4));
    rNfid[channel].dqDlySelBit7To0.all |= (delayValue << (dqSel*4));
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set DQS pin write delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  delayValue        DQS delay value(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqsWrDelay(uint32_t channel, uint32_t delayValue)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].dqsOutputPathDelaySelect.b.NFID_QS_DLY_SEL = GET_BITS(delayValue,3,0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set DQx pin read delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  dqSel             select DQ(from 0 to 7)
    @param[in]  delayValue        DQ delay(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqRdDelay(uint32_t channel, uint32_t dqSel, uint32_t delayValue)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].dqRdDlySelBit7To0.all &= ~ (0xF << (dqSel*4));
    rNfid[channel].dqRdDlySelBit7To0.all |= (delayValue << (dqSel*4));
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set DQS pin read delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  delayValue        DQS delay value(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqsRdDelay(uint32_t channel, uint32_t delayValue)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidQsRdDlySel.b.NFID_QS_RD_DLY_SEL = GET_BITS(delayValue,3,0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get DQx pin write delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  pDelay            dqDlySelBit7To0.all

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetDqWrDelay(uint32_t channel,  uint32_t* pDelay)
{
    NFID_CHANNEL_CHECK(channel);
    *pDelay = rNfid[channel].dqDlySelBit7To0.all;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get DQS pin write delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  pDelay            dqsOutputPathDelaySelect.all

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetDqsWrDelay(uint32_t channel,  uint32_t* pDelay)
{
    NFID_CHANNEL_CHECK(channel);
    *pDelay = rNfid[channel].dqsOutputPathDelaySelect.all;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get DQx pin read delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  pDelay            dqDlySelBit7To0.all

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetDqRdDelay(uint32_t channel,  uint32_t* pDelay)
{
    NFID_CHANNEL_CHECK(channel);
    *pDelay = rNfid[channel].dqRdDlySelBit7To0.all;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get DQS pin read delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  pDelay            dqDlySelBit7To0.all

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetDqsRdDelay(uint32_t channel,  uint32_t* pDelay)
{
    NFID_CHANNEL_CHECK(channel);
    *pDelay = rNfid[channel].nfidQsRdDlySel.all;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set data odt delay.The actual ODT value is set using NFID_D_ODT_SEL(set in api HalNfid_SetPhyOdtPerCh).
    The data PHY pull-up and pull-down are disabled one cycle earlier than ODT
    Enable when NFID_DIS_PUPD_ODT1 is set(set in api HalNfid_SetDqDqsPadUpDown).

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  delayValue        data odt delay value(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDataOdtDelay(uint32_t channel, uint32_t delayValue)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].dataSubPhyOdtSetting.b.NFID_ODT_DLY_CTRL = GET_BITS(delayValue,3,0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief enable or disable the DQ/DQS/DQS_C pull-up or pull-down during a program data cycle

    @param[in] channel           Channel index from 0-15.
    @param[in] enDisable         TRUE: Maintain the DQ, DQS, and DQS_C pull-up or pull-down enabled
                                 FALSE: Dynamically disable the DQ, DQS, and DQS_C pull-up or pull-down

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDqDqsPadUpDown(uint32_t channel, bool enDisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].dataSubPhyOdtSetting.b.NFID_DIS_PUPD_ODT1 = (enDisable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set and Get the Receiver Gain

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  padType           0: set/get the data Receiver Gain
                                  1: set/get the command Receiver Gain
                                  2: RE Receiver Gain
    @param[in]  isSet             TRUE: set the Receiver Gain
                                  FALSE: get the Receiver Gain
    @param[in]  *pNPairGainValue  the Gain value for the N Pair to be set or get.
    @param[in]  *pPPairGainValue  the Gain value for the P Pair to be set or get.

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetAndGetReceiverGain(uint32_t channel, uint32_t padType, bool isSet, uint32_t *pNPairGainValue, uint32_t *pPPairGainValue)
{
    NFID_CHANNEL_CHECK(channel);

    switch(padType)
    {
        case 0:
        {
            if(isSet)
            {
                rNfid[channel].dataSubPhyReceiveSetting.b.NFID_D_RCVEN = *pNPairGainValue;
                rNfid[channel].dataSubPhyReceiveSetting.b.NFID_D_RCVEP = *pPPairGainValue;
            }
            else
            {
                *pNPairGainValue = rNfid[channel].dataSubPhyReceiveSetting.b.NFID_D_RCVEN;
                *pPPairGainValue = rNfid[channel].dataSubPhyReceiveSetting.b.NFID_D_RCVEP;
            }
            break;
        }
        case 1:
        {
            if(isSet)
            {
                rNfid[channel].cmdSubphyReceiveSetting.b.NFID_C_RCVEN = *pNPairGainValue;
                rNfid[channel].cmdSubphyReceiveSetting.b.NFID_C_RCVEP = *pPPairGainValue;
            }
            else
            {
                *pNPairGainValue = rNfid[channel].cmdSubphyReceiveSetting.b.NFID_C_RCVEN;
                *pPPairGainValue = rNfid[channel].cmdSubphyReceiveSetting.b.NFID_C_RCVEP;
            }
            break;
        }
        case 2:
        {
            if(isSet)
            {
                rNfid[channel].reSubphyReceiveSetting.b.NFID_RE_RCVEN = *pNPairGainValue;
                rNfid[channel].reSubphyReceiveSetting.b.NFID_RE_RCVEP = *pPPairGainValue;
            }
            else
            {
                *pNPairGainValue = rNfid[channel].reSubphyReceiveSetting.b.NFID_RE_RCVEN;
                *pPPairGainValue = rNfid[channel].reSubphyReceiveSetting.b.NFID_RE_RCVEP;
            }
            break;
        }
        default:
        {
            return cEcInvalidParameter;
            break;
        }
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief enable or disable the DQ/DQS/DQS_C Receiver configuration

    @param[in] channel           Channel index from 0-15.
    @param[in] dqReceiverSet     TRUE: Always enable the receiver of DQ
                                 FALSE: Receiver Enable of DQ is controlled by the state machine
    @param[in] dqsReceiverSet    TRUE: Always enable the receiver of DQS
                                 FALSE: Receiver Enable of DQS is controlled by the state machine
    @param[in] dqsCReceiverSet   TRUE: Always enable the receiver of DQS_C
                                 FALSE: Receiver Enable of RE_C is controlled by the state machine
    @param[in] reCReceiverSet    TRUE: Always enable the receiver of RE_C
                                 FALSE: Receiver Enable of DQS is controlled by the state machine
    @param[in] reTReceiverSet    TRUE: Always enable the receiver of RE_T
                                 FALSE: Receiver Enable of DQS_C is controlled by the state machine

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisableReceiverConfigure(uint32_t channel, bool dqReceiverSet, bool dqsReceiverSet, bool dqsCReceiverSet, bool reCReceiverSet, bool reTReceiverSet)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].dataSubPhyReceiveSetting.b.NFID_DQ_RECEN = (dqReceiverSet) ? 1 : 0;
    rNfid[channel].dataSubPhyReceiveSetting.b.NFID_QS_T_RECEN = (dqsReceiverSet) ? 1 : 0;
    rNfid[channel].dataSubPhyReceiveSetting.b.NFID_QS_C_RECEN = (dqsCReceiverSet) ? 1 : 0;
    rNfid[channel].reSubphyReceiveSetting.b.NFID_RE_C_RECEN = (reCReceiverSet) ? 1 : 0;
    rNfid[channel].reSubphyReceiveSetting.b.NFID_RE_T_RECEN = (reTReceiverSet) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Get read pointer for the read FIFO,There are a total of 16 entries. This
    is used to read out CKP and CKN

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  pRdPtr            read pointer for the read FIFO

    @return     Error Code
                                  cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_GetReadPtrOfReadFifo(uint32_t channel, uint32_t* pRdPtr)
{
    NFID_CHANNEL_CHECK(channel);

    *pRdPtr = rNfid[channel].ckReadFifoReadPointerSelect.b.NFID_C_RCK_SEL;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set command to Pull up or pull down

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  padSel            command pad singal select
                                  - cNfidPadCle:CLE PAD
                                  - cNfidPadAle:ALE PAD
                                  - cNfidPadCE04:CE 0 and CE 4
                                  - cNfidPadCE15:CE 1 and CE 5
                                  - cNfidPadCE26:CE 2 and CE 6
                                  - cNfidPadCE37:CE 3 and CE 7
    @param[in]  upEndisable       TRUE: Enable pull Up for CMD Pad.
                                  FALSE: Disable pull up for CMD Pad
    @param[in]  downEndisable     TRUE: Enable pull Down for CMD Pad.
                                  FALSE: Dsiable pull Down for CMD Pad.

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetCmdPadUpDown(uint32_t channel, NfidCmdPadSel_t padSel, bool upEndisable, bool downEndisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].cmdSubphyPuPdVRefSel.b.NFID_C_PU = ((upEndisable) ? 1 : 0) << padSel;
    rNfid[channel].cmdSubphyPuPdVRefSel.b.NFID_C_PD = ((downEndisable) ? 1 : 0) << padSel;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set WE to Pull up or pull down

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  upEndisable       TRUE: Enable pull Up for WE Pad.
                                  FALSE: Disable pull up for WE Pad
    @param[in]  downEndisable     TRUE: Enable pull Down for WE Pad.
                                  FALSE: Dsiable pull Down for WE Pad.

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetWePadUpDown(uint32_t channel, bool upEndisable, bool downEndisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].ndphyWePuPdDlySel.b.NFID_WE_P_PU = (upEndisable) ? 1 : 0;
    rNfid[channel].ndphyWePuPdDlySel.b.NFID_WE_P_PD = (downEndisable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Differential Clock Pads Datain Mode

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  padSel            command pad singal select
                                  - cNfidPadDqs:dqs PAD
                                  - cNfidPadRe: Re PAD
    @param[in]  mode              When RECEN=0(set in API HalNfid_EnDisableReceiverConfigure), MODE determines the value of the receiver output.
                                  0: 1
                                  1: 0

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPadsDatainMode(uint32_t channel, NfidCmdPadSel_t padSel, uint32_t mode)
{
    NFID_CHANNEL_CHECK(channel);

    if (cNfidPadDqs == padSel)
    {
        rNfid[channel].dataSubPhyReceiveSetting.b.NFID_D_MODE = GET_BIT(mode, 0);
    }
    else if (cNfidPadRe == padSel)
    {
        rNfid[channel].reSubphyReceiveSetting.b.NFID_RE_MODE = GET_BIT(mode, 0);
    }
    else
    {
        return cEcInvalidParameter;
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set RE to Pull up or pull down

    @param[in]  channel              channel ID: 0 - 15
    @param[in]  upEndisableReC       TRUE: Enable pull Up for RE_C Pad.
                                     FALSE: Disable pull up for RE_C Pad
    @param[in]  downEndisableReC     TRUE: Enable pull Down for RE_C Pad.
                                     FALSE: Dsiable pull Down for RE_C Pad.
    @param[in]  upEndisableReT       TRUE: Enable pull Up for RE_T Pad.
                                     FALSE: Disable pull up for RE_T Pad
    @param[in]  downEndisableReT     TRUE: Enable pull Down for RE_T Pad.
                                     FALSE: Dsiable pull Down for RE_T Pad.

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetRePadUpDown(uint32_t channel, bool upEndisableReC, bool downEndisableReC, bool upEndisableReT, bool downEndisableReT)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].reSubphyControlAndSetting.b.NFID_RE_C_PU = (upEndisableReC) ? 1 : 0;
    rNfid[channel].reSubphyControlAndSetting.b.NFID_RE_C_PD = (downEndisableReC) ? 1 : 0;
    rNfid[channel].reSubphyControlAndSetting.b.NFID_RE_T_PU = (upEndisableReT) ? 1 : 0;
    rNfid[channel].reSubphyControlAndSetting.b.NFID_RE_T_PD = (downEndisableReT) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set WP to Pull up or pull down

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  upEndisable       TRUE: Enable pull Up for WP Pad.
                                  FALSE: Disable pull up for WP Pad
    @param[in]  downEndisable     TRUE: Enable pull Down for WP Pad.
                                  FALSE: Dsiable pull Down for WP Pad.

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetWpPadUpDown(uint32_t channel, bool upEndisable, bool downEndisable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].ndphyWePuPdDlySel.b.NFID_WE_N_PU = (upEndisable) ? 1 : 0;
    rNfid[channel].ndphyWePuPdDlySel.b.NFID_WE_N_PD = (downEndisable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief WE pin write delay selection.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  delayValue        WE delay(Delay per step is 12ps)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigureWeDelay(uint32_t channel, uint32_t delayValue)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].ndphyWePuPdDlySel.b.NFID_WE_DLY_SEL = GET_BITS(delayValue,3,0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief disable DQS Complement (DQS_C) Pin

    @param[in] channel           Channel index from 0-15.
    @param[in] disable           TRUE: disable DQS_C
                                 FALSE: enable DQS_C

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_DisableDqsComplementPin(uint32_t channel, bool disable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].dqsCAndReCPinDisable.b.NFID_NO_DQS_C = (disable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Configure PHY QS gating window delay.

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  delayValue        PHY QS gating window delay(at ~20ps per step)

    @return                       cEcNoError: No error
                                  cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetPhyQsGatingWindowDelay(uint32_t channel, uint32_t delayValue)
{
    NFID_CHANNEL_CHECK(channel);
    rNfid[channel].nfidTaskManagerCfg.b.NFID_PHY_QS_GATE_DLY_CTRL = GET_BITS(delayValue,6,0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief set DQ/DQS/Command/RE Deemphasis value, when configure the PHY Drive Strength, By configuring
    registers 'XXX_DRV_SEL' and 'XXX_DRV_SEL_DEEMPHASIS', the Drive Strength can be adjusted.

    @param[in] channel           Channel index from 0-15.
    @param[in] deemphasisValue   deemphasis Value(from 0 to 3)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetDeemphasisValue(uint32_t channel, uint32_t deemphasisValue)
{
    NFID_CHANNEL_CHECK(channel);

    //DQ/DQS
    rNfid[channel].dqQsDcTuneDeemphasisEn.b.NFID_DQ_DEEMPHASIS_EN = 1;
    rNfid[channel].dqQsDcTuneDeemphasisEn.b.NFID_QS_DEEMPHASIS_EN = 1;
    rNfid[channel].dqQsPuPdDrvSelDrvSelDeemphasisVrefSel.b.NFID_D_DRV_SEL_DEEMPHASIS = GET_BITS(deemphasisValue,1,0);

    //Command
    rNfid[channel].cmdSubphyControlSetting.b.NFID_C_DEEMPHASIS_EN = 1;
    rNfid[channel].cmdSubphyControlSetting.b.NFID_C_DRV_SEL_DEEMPHASIS = GET_BITS(deemphasisValue,1,0);

    //RE
    rNfid[channel].reSubphyControlAndSetting.b.NFID_RE_DEEMPHASIS_EN = 1;
    rNfid[channel].reSubphyControlAndSetting.b.NFID_RE_DRV_SEL_DEEMPHASIS = GET_BITS(deemphasisValue,1,0);
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief set AD0 and AD1-AD5(Address Data Out Phase) pin write/read delay,AD0 has separate delay selection for high-speed loopback purpose

    @param[in] channel           Channel index from 0-15.
    @param[in] isSetAd0          select set AD0
                                 TRUE:set AD0
                                 FALSE:set AD1-AD5
    @param[in] isSetWriteDelay   select set write delay
                                 TRUE:set write delay
                                 FALSE:set read delay
    @param[in] delayValue        delay value(Delay per step is 12ps)

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_SetAdDelayValue(uint32_t channel, bool isSetAd0, bool isSetWriteDelay, uint32_t delayValue)
{
    NFID_CHANNEL_CHECK(channel);

    if(TRUE == isSetAd0)
    {
        if(TRUE == isSetWriteDelay)
        {
            rNfid[channel].cmdSubphyControlSetting.b.NFID_AD0_DLY_SEL = GET_BITS(delayValue,3,0);
        }
        else
        {
            rNfid[channel].cmdSubphyControlSetting.b.NFID_AD0_RD_DLY_SEL = GET_BITS(delayValue,3,0);
        }
    }
    else
    {
        if(TRUE == isSetWriteDelay)
        {
            rNfid[channel].cmdSubphyControlSetting.b.NFID_AD_DLY_SEL = GET_BITS(delayValue,3,0);
        }
        else
        {
            rNfid[channel].cmdSubphyControlSetting.b.NFID_AD_RD_DLY_SEL = GET_BITS(delayValue,3,0);
        }
    }
    return cEcNoError;
}
//-----------------------------------------------------------------------------
/**
    @brief calibrate external resistor.The API will Disable another resister first, and enable selector resistor.
    It will not set both REXT120_SEL and REXT150_SEL to 1 at the same time.
    Drive Strength can be calculated by = Calibration resistor / DRV_SEL(set in API HalNfid_SetSocDrvPerCh)

    @param[in] channel           Channel index from 0-15.
    @param[in] resistorSel       resistor Select, select calibrate 120 or 150 Ohm
                                 0: 120 Ohm
                                 1: 150 Ohm
    @param[in] targetResistor    target Resistor value, calibrate resistor to this target value
                                 0: 100 Ohm
                                 1: 120 Ohm

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_NandPhyExternalResistorCalibrate(uint32_t channel, uint32_t resistorSel, uint32_t targetResistor)
{
    NFID_CHANNEL_CHECK(channel);

    if(resistorSel == 0)
    {
        rNfid[channel].ndphyCalSubphySetting.b.NFID_REXT150_SEL =  GET_BIT(0, 0);
        rNfid[channel].ndphyCalSubphySetting.b.NFID_REXT120_SEL =  GET_BIT(targetResistor, 0);
    }
    else
    {
        rNfid[channel].ndphyCalSubphySetting.b.NFID_REXT120_SEL =  GET_BIT(0, 0);
        rNfid[channel].ndphyCalSubphySetting.b.NFID_REXT150_SEL =  GET_BIT(targetResistor, 0);
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief enable or disable the 1.2V VDDQ.control signal to increase the strength of the predriver circuit at 1.2V VDDO

    @param[in] channel           Channel index from 0-15.
    @param[in] enable            TRUE: stronger predriver to support ONFI4.0 NV-DDR3
                                 FALSE: normal predriver to support ONFI4.0 NV-DDR2

    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_EnDisable1p2Vddq(uint32_t channel, bool enable)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].ndphyCalSubphySetting.b.NFID_VDDO12_EN_CORE = (enable) ? 1 : 0;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Select analog voltage to connect to PIN_TST

    @param[in]  channel           channel ID: 0 - 15
    @param[in]  voltageSel        analog voltage to connect to PIN_TST
                                  -0:PIN_TST is tri-state
                                  -1:VREF reference voltage from resistor DAC
                                  -2:VREFD, buffered output of VREF.
                                  -3:NB Nbias voltage from reference buffer (typical 436mV).

    @return                       cEcInvalidParameter: Invalid Parameter
                                  cEcNoError: no error
**/
//-----------------------------------------------------------------------------
Error_t HalNfid_ConfigNandPhyVdacVoltage(uint32_t channel, uint32_t voltageSel)
{
    NFID_CHANNEL_CHECK(channel);

    rNfid[channel].ndphyVdacControl.b.NFID_NP_VDAC_TSPT_SEL = GET_BITS(voltageSel,1,0);

    return cEcNoError;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
