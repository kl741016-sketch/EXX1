/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include <string.h>

#include "EVB_REF.h"
#include "BuildCommon.h"

#include "HalSflash.h"
#include "HalTimer.h"
#include "RegSpi.h"
#include "Debug.h"
#include "SysInfoTypes.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "FwConfig.h"
#include "Plp.h"
#include "SharedVarsSoc.h"
#include "DeviceProperty.h"
#include "FclLibNfid.h"
#include "Dram.h"
#include "FirmwareConfig.h"
#include "HalDram.h"
#include "HalNfid.h"
#include "CharIo.h"
/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
DeviceProperty_t* gDeviceproperty;
uint32_t* gDP;
uint32_t  gUpdateDP = FALSE;
#if (LOADER != DISABLE)
MfgInfo_t gMfgInfo = {0};
void devProp_ProductInfoBackUp(void);
void devProp_ProductInfoRestore(void);
void devProp_ChkPDType(SfDeviceIndex_t deviceId, uint32_t dpbuffer, uint32_t size, SfDeviceCmdAndAttrTable_t *pSfDevices);
#endif
extern FclLibNfidNandPhyInfo_t gNfidNandPhyInfo[MAX_HW_CHANNEL_NUM];

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief DeviceProperty one time Init.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
#if (LOADER != DISABLE)
void devProp_OnetimeInit(void)
{
    SfDeviceIndex_t deviceId              = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    gDeviceproperty = (DeviceProperty_t *)(HW_DDR_R8DP_ADDR);
    MEM_CLR(gDeviceproperty, ALIGN_CEIL(HW_DDR_DP_SIZE, 8));
    Debug_Log(cLogDeviceProperty, cLogInfo, ("[DP] gDeviceproperty Addr|%8X\n", ((uint32_t) gDeviceproperty)));

    uint32_t dpbuffer  = (uint32_t)gDeviceproperty;
    uint32_t size      = sizeof(DeviceProperty_t);

    if(devProp_Read(deviceId, dpbuffer, size, pSfDevices) == cEcNoError)
    {
        Debug_Log(cLogDeviceProperty, cLogInfo, ("[DP] Device Property Version|%x SN|%s EUI64|%x.%x\n", gDeviceproperty->signature.devicePropertyVersion, gDeviceproperty->productInfo.serialNumber.serialNumber, U64_TO_U32_H(gDeviceproperty->productInfo.eui64.eui64), U64_TO_U32_L(gDeviceproperty->productInfo.eui64.eui64)));
        if (gDeviceproperty->signature.devicePropertyVersion != DP_VERSION)
        {
            Debug_Log(cLogDeviceProperty, cLogInfo, ("[DP] gDPversion != DP_VERSION\n"));

            devProp_ProductInfoBackUp();
            // gUpdateDP = TRUE;
            
            MEM_CLR(gDeviceproperty, HW_DDR_DP_SIZE);

            gDeviceproperty->signature.devicePropertyVersion = DP_VERSION;

            devProp_InitValue();
            devProp_ProductInfoRestore();

            devProp_Write(deviceId, dpbuffer, size, pSfDevices);

            Debug_Log(cLogDeviceProperty, cLogInfo, ("[DP] Force Update Device Property\n"));
        }
        else Debug_Log(cLogDeviceProperty, cLogInfo, ("[DP] READ DP SUCCESS\n"));
    }
    else
    {
        Debug_Log(cLogDeviceProperty, cLogWarning, ("[DP] First Update!!\n"));

        MEM_CLR(gDeviceproperty, ALIGN_CEIL(HW_DDR_DP_SIZE, 8));

        devProp_InitValue();

        Debug_Log(cLogDeviceProperty, cLogWarning, ("[DP] DP USE INITIAL VALUE\n"));

        devProp_Write(deviceId, dpbuffer, size, pSfDevices);
    }
    Debug_Log(cLogDeviceProperty, cLogInfo, ("[DP] Signature|'%s'\n", gDeviceproperty->signature.dpsignature));
    devProp_ChkPDType(deviceId, dpbuffer, size, pSfDevices);

    {
        extern void HalI2c_SmbusSetUdid(uint32_t udid);
        HalI2c_SmbusSetUdid((uint32_t)gDeviceproperty->productInfo.eui64.eui64);
    }
}
//-----------------------------------------------------------------------------
/**
    @brief DeviceProperty DRAM Parameter Init.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void devProp_DramTimingParameterInit(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    DPDramInfo_t dpdram = {0};
    MEM_CLR(&dpdram, sizeof(DPDramInfo_t));
    HalDram_DPDramInfo(&dpdram);
    gDeviceproperty->dramTimingParameter.freq_mhz             = pFwCfg->ddrInfo.speed;
    gDeviceproperty->dramTimingParameter.ddr_type             = dpdram.ddr_type;
    gDeviceproperty->dramTimingParameter.ddr_size             = pFwCfg->ddrInfo.size;
    gDeviceproperty->dramTimingParameter.burst_rdwr           = dpdram.burst_rdwr;
    gDeviceproperty->dramTimingParameter.active_ranks         = dpdram.active_ranks;
    gDeviceproperty->dramTimingParameter.device_config        = dpdram.device_config;
    gDeviceproperty->dramTimingParameter.selfref_to_x32       = dpdram.selfref_to_x32;
    gDeviceproperty->dramTimingParameter.selfref_en           = dpdram.selfref_en;
    gDeviceproperty->dramTimingParameter.powerDown_en         = dpdram.powerDown_en;
    gDeviceproperty->dramTimingParameter.deepPowerDown_en     = dpdram.deepPowerDown_en;
    gDeviceproperty->dramTimingParameter.mr0_init             = dpdram.mr0_init;
    gDeviceproperty->dramTimingParameter.mr1_init             = dpdram.mr1_init;
    gDeviceproperty->dramTimingParameter.mr2_init             = dpdram.mr2_init;
    gDeviceproperty->dramTimingParameter.mr3_init             = dpdram.mr3_init;
    gDeviceproperty->dramTimingParameter.mr4_init             = dpdram.mr4_init;
    gDeviceproperty->dramTimingParameter.mr5_init             = dpdram.mr5_init;
    gDeviceproperty->dramTimingParameter.mr6_init             = dpdram.mr6_init;
    gDeviceproperty->dramTimingParameter.idle_after_reset_x32 = dpdram.idle_after_reset_x32;
    gDeviceproperty->dramTimingParameter.min_stable_clock_x1  = dpdram.min_stable_clock_x1;
    gDeviceproperty->dramTimingParameter.max_rank_rd          = dpdram.max_rank_rd;
    gDeviceproperty->dramTimingParameter.diff_rank_rd_gap     = dpdram.diff_rank_rd_gap;
    gDeviceproperty->dramTimingParameter.diff_rank_wr_gap     = dpdram.diff_rank_wr_gap;
    gDeviceproperty->dramTimingParameter.max_rank_wr          = dpdram.max_rank_wr;
    gDeviceproperty->dramTimingParameter.ras_min              = dpdram.ras_min;
    gDeviceproperty->dramTimingParameter.ras_max              = dpdram.ras_max;
    gDeviceproperty->dramTimingParameter.faw                  = dpdram.faw;
    gDeviceproperty->dramTimingParameter.wr2pre               = dpdram.wr2pre;
    gDeviceproperty->dramTimingParameter.t_rc                 = dpdram.t_rc;
    gDeviceproperty->dramTimingParameter.rd2pre               = dpdram.rd2pre;
    gDeviceproperty->dramTimingParameter.t_xp                 = dpdram.t_xp;
    gDeviceproperty->dramTimingParameter.wr2rd                = dpdram.wr2rd;
    gDeviceproperty->dramTimingParameter.rd2wr                = dpdram.rd2wr;
    gDeviceproperty->dramTimingParameter.readlatency          = dpdram.readlatency;
    gDeviceproperty->dramTimingParameter.writelatency         = dpdram.writelatency;
    gDeviceproperty->dramTimingParameter.t_mod                = dpdram.t_mod;
    gDeviceproperty->dramTimingParameter.t_mrd                = dpdram.t_mrd;
    gDeviceproperty->dramTimingParameter.t_mrw                = dpdram.t_mrw;
    gDeviceproperty->dramTimingParameter.t_rp                 = dpdram.t_rp;
    gDeviceproperty->dramTimingParameter.t_rrd                = dpdram.t_rrd;
    gDeviceproperty->dramTimingParameter.t_ccd                = dpdram.t_ccd;
    gDeviceproperty->dramTimingParameter.t_cke                = dpdram.t_cke;
    gDeviceproperty->dramTimingParameter.t_rcd                = dpdram.t_rcd;
    gDeviceproperty->dramTimingParameter.t_ckesr              = dpdram.t_ckesr;
    gDeviceproperty->dramTimingParameter.t_cksre              = dpdram.t_cksre;
    gDeviceproperty->dramTimingParameter.t_cksrx              = dpdram.t_cksrx;
    gDeviceproperty->dramTimingParameter.t_ckcsx              = dpdram.t_ckcsx;
    gDeviceproperty->dramTimingParameter.t_ckdpdx             = dpdram.t_ckdpdx;
    gDeviceproperty->dramTimingParameter.t_ckdpde             = dpdram.t_ckdpde;
    gDeviceproperty->dramTimingParameter.t_ckpdx              = dpdram.t_ckpdx;
    gDeviceproperty->dramTimingParameter.t_ckpde              = dpdram.t_ckpde;
    gDeviceproperty->dramTimingParameter.wr2rd_s              = dpdram.wr2rd_s;
    gDeviceproperty->dramTimingParameter.t_rrd_s              = dpdram.t_rrd_s;
    gDeviceproperty->dramTimingParameter.t_ccd_s              = dpdram.t_ccd_s;
    gDeviceproperty->dramTimingParameter.tgear_hold           = dpdram.tgear_hold;
    gDeviceproperty->dramTimingParameter.tgear_setup          = dpdram.tgear_setup;
    gDeviceproperty->dramTimingParameter.tcmd_gear            = dpdram.tcmd_gear;
    gDeviceproperty->dramTimingParameter.tsync_gear           = dpdram.tsync_gear;
    gDeviceproperty->dramTimingParameter.t_ckmpe              = dpdram.t_ckmpe;
    gDeviceproperty->dramTimingParameter.t_mpx_s              = dpdram.t_mpx_s;
    gDeviceproperty->dramTimingParameter.t_mpx_lh             = dpdram.t_mpx_lh;
    gDeviceproperty->dramTimingParameter.t_mrd_pda            = dpdram.t_mrd_pda;
    gDeviceproperty->dramTimingParameter.t_cmdcke             = dpdram.t_cmdcke;
    gDeviceproperty->dramTimingParameter.t_wr_mpr             = dpdram.t_wr_mpr;
    gDeviceproperty->dramTimingParameter.t_ppd                = dpdram.t_ppd;
    gDeviceproperty->dramTimingParameter.t_ccd_mw             = dpdram.t_ccd_mw;
    gDeviceproperty->dramTimingParameter.dfi_tphy_wrlat       = dpdram.dfi_tphy_wrlat;
    gDeviceproperty->dramTimingParameter.addrmap_cs_bit0      = dpdram.addrmap_cs_bit0;
    gDeviceproperty->dramTimingParameter.addrmap_cs_bit1      = dpdram.addrmap_cs_bit1;
    gDeviceproperty->dramTimingParameter.addrmap_bank_b0      = dpdram.addrmap_bank_b0;
    gDeviceproperty->dramTimingParameter.addrmap_bank_b1      = dpdram.addrmap_bank_b1;
    gDeviceproperty->dramTimingParameter.addrmap_bank_b2      = dpdram.addrmap_bank_b2;
    gDeviceproperty->dramTimingParameter.addrmap_col_b2       = dpdram.addrmap_col_b2;
    gDeviceproperty->dramTimingParameter.addrmap_col_b3       = dpdram.addrmap_col_b3;
    gDeviceproperty->dramTimingParameter.addrmap_col_b4       = dpdram.addrmap_col_b4;
    gDeviceproperty->dramTimingParameter.addrmap_col_b5       = dpdram.addrmap_col_b5;
    gDeviceproperty->dramTimingParameter.addrmap_col_b6       = dpdram.addrmap_col_b6;
    gDeviceproperty->dramTimingParameter.addrmap_col_b7       = dpdram.addrmap_col_b7;
    gDeviceproperty->dramTimingParameter.addrmap_col_b8       = dpdram.addrmap_col_b8;
    gDeviceproperty->dramTimingParameter.addrmap_col_b9       = dpdram.addrmap_col_b9;
    gDeviceproperty->dramTimingParameter.addrmap_col_b10      = dpdram.addrmap_col_b10;
    gDeviceproperty->dramTimingParameter.addrmap_col_b11      = dpdram.addrmap_col_b11;
    gDeviceproperty->dramTimingParameter.addrmap_row_b0       = dpdram.addrmap_row_b0;
    gDeviceproperty->dramTimingParameter.addrmap_row_b1       = dpdram.addrmap_row_b1;
    gDeviceproperty->dramTimingParameter.addrmap_row_b2_10    = dpdram.addrmap_row_b2_10;
    gDeviceproperty->dramTimingParameter.addrmap_row_b11      = dpdram.addrmap_row_b11;
    gDeviceproperty->dramTimingParameter.addrmap_row_b12      = dpdram.addrmap_row_b12;
    gDeviceproperty->dramTimingParameter.addrmap_row_b13      = dpdram.addrmap_row_b13;
    gDeviceproperty->dramTimingParameter.addrmap_row_b14      = dpdram.addrmap_row_b14;
    gDeviceproperty->dramTimingParameter.addrmap_row_b15      = dpdram.addrmap_row_b15;
    gDeviceproperty->dramTimingParameter.addrmap_row_b16      = dpdram.addrmap_row_b16;
    gDeviceproperty->dramTimingParameter.addrmap_row_b17      = dpdram.addrmap_row_b17;
    gDeviceproperty->dramTimingParameter.addrmap_bg_b0        = dpdram.addrmap_bg_b0;
    gDeviceproperty->dramTimingParameter.addrmap_bg_b1        = dpdram.addrmap_bg_b1;
    gDeviceproperty->dramTimingParameter.addrmap_row_b10      = dpdram.addrmap_row_b10;
    gDeviceproperty->dramTimingParameter.rd_odt_delay         = dpdram.rd_odt_delay;
    gDeviceproperty->dramTimingParameter.rd_odt_hold          = dpdram.rd_odt_hold;
    gDeviceproperty->dramTimingParameter.wr_odt_delay         = dpdram.wr_odt_delay;
    gDeviceproperty->dramTimingParameter.wr_odt_hold          = dpdram.wr_odt_hold;
    gDeviceproperty->dramTimingParameter.rank0_wr_odt         = dpdram.rank0_wr_odt;
    gDeviceproperty->dramTimingParameter.rank0_rd_odt         = dpdram.rank0_rd_odt;
    gDeviceproperty->dramTimingParameter.rank1_wr_odt         = dpdram.rank1_wr_odt;
    gDeviceproperty->dramTimingParameter.rank1_rd_odt         = dpdram.rank1_rd_odt;
    gDeviceproperty->dramTimingParameter.rank2_wr_odt         = dpdram.rank2_wr_odt;
    gDeviceproperty->dramTimingParameter.rank2_rd_odt         = dpdram.rank2_rd_odt;
    gDeviceproperty->dramTimingParameter.rank3_wr_odt         = dpdram.rank3_wr_odt;
    gDeviceproperty->dramTimingParameter.rank3_rd_odt         = dpdram.rank3_rd_odt;
    gDeviceproperty->dramTimingParameter.vdac_vref_rnge       = dpdram.vdac_vref_rnge;
    gDeviceproperty->dramTimingParameter.vdac_vref_ctrl       = dpdram.vdac_vref_ctrl;
    gDeviceproperty->dramTimingParameter.dq_zptrm             = dpdram.dq_zptrm;
    gDeviceproperty->dramTimingParameter.dq_zntrm             = dpdram.dq_zntrm;
    gDeviceproperty->dramTimingParameter.dq_zpdrv             = dpdram.dq_zpdrv;
    gDeviceproperty->dramTimingParameter.dq_zndrv             = dpdram.dq_zndrv;
    gDeviceproperty->dramTimingParameter.ck_zpdrv             = dpdram.ck_zpdrv;
    gDeviceproperty->dramTimingParameter.ck_zndrv             = dpdram.ck_zndrv;
    gDeviceproperty->dramTimingParameter.adcm_zptrm           = dpdram.adcm_zptrm;
    gDeviceproperty->dramTimingParameter.adcm_zntrm           = dpdram.adcm_zntrm;
    gDeviceproperty->dramTimingParameter.adcm_zpdrv           = dpdram.adcm_zpdrv;
    gDeviceproperty->dramTimingParameter.adcm_zndrv           = dpdram.adcm_zndrv;
    gDeviceproperty->dramTimingParameter.plla_kvco              = Dram_GetPLLAKVCO();
    gDeviceproperty->dramTimingParameter.plla_clkout_se_div_sel = Dram_GetPLLAClkDivSel();
}
//-----------------------------------------------------------------------------
/**
    @brief DeviceProperty Init default value.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void devProp_InitValue(void)
{
    gDeviceproperty->signature.devicePropertyVersion = DP_VERSION;
    uint8_t signature[36] = "STARTING POINT OF DEVICEPROPERTY";
    memcpy((uint8_t*)gDeviceproperty->signature.dpsignature, signature, sizeof(gDeviceproperty->signature.dpsignature));
    //--------------------------DramTimingParameter_t-------------------------------
    devProp_DramTimingParameterInit();
    //-----------------------------------------------------------------------------

    //--------------------------NandId_t-------------------------------------------
    gDeviceproperty->nandId.nandID[0] = gNfInfo.id[0];
    gDeviceproperty->nandId.nandID[1] = gNfInfo.id[1];
    gDeviceproperty->nandId.nandID[2] = gNfInfo.id[2];
    gDeviceproperty->nandId.nandID[3] = gNfInfo.id[3];
    gDeviceproperty->nandId.nandID[4] = gNfInfo.id[4];
    gDeviceproperty->nandId.nandID[5] = gNfInfo.id[5];
    //-----------------------------------------------------------------------------

    //-------------------NandPublicConfigInDP_t------------------------------------
    gDeviceproperty->nandPublicConfigInDP.channelNum        = (uint32_t)gNfInfo.numCh;
    gDeviceproperty->nandPublicConfigInDP.bankNum           = gNfInfo.numBank;
    gDeviceproperty->nandPublicConfigInDP.blockNum          = gNfInfo.numBlockPhysical;
    gDeviceproperty->nandPublicConfigInDP.pageNum           = gNfInfo.numPage;
    gDeviceproperty->nandPublicConfigInDP.lunsPerTarget     = gNfInfo.numLun;
    gDeviceproperty->nandPublicConfigInDP.nandODT           = NANDODT;
    gDeviceproperty->nandPublicConfigInDP.nandDriveStrength = NANDDRIVESTRENGTH;
    gDeviceproperty->nandPublicConfigInDP.devODT            = DEVODT;
    gDeviceproperty->nandPublicConfigInDP.devDriveStrength  = DEVDRIVESTRENGTH;
    gDeviceproperty->nandPublicConfigInDP.chipDensity       = CHIPDENSITY;
    gDeviceproperty->nandPublicConfigInDP.planeNum          = gNfInfo.numPlane;
    //-----------------------------------------------------------------------------

    //-------------------FilChannelContext_t---------------------------------------
    gDeviceproperty->filChannelContext.tPROG_TLC_Program  = NAND_TPROG_TLC_PROGRAM;
    gDeviceproperty->filChannelContext.tPROG_pSLC_Program = NAND_TPROG_PSLC_PROGRAM;
    gDeviceproperty->filChannelContext.tREAD_TLC_page     = NAND_TREAD_TLC_PAGE;
    gDeviceproperty->filChannelContext.tREAD_pSLC_page    = NAND_TREAD_PSLC_PAGE;
    gDeviceproperty->filChannelContext.tREAD_fast_page    = NAND_TREAD_FAST_PAGE;
    gDeviceproperty->filChannelContext.tErase_Interval    = NAND_TERASE_INTERVAL;
    gDeviceproperty->filChannelContext.tPROG_Interval     = NAND_TPROG_INTERVAL;
    gDeviceproperty->filChannelContext.tREAD_Interval     = NAND_TREAD_INTERVAL;
    gDeviceproperty->filChannelContext.tRESET_Interval    = NAND_TRESET_INTERVAL;
    gDeviceproperty->filChannelContext.tERASE             = NAND_TERASE;
    gDeviceproperty->filChannelContext.tRST               = NAND_TRESET;
    gDeviceproperty->filChannelContext.tEraseReset        = NAND_TERASE_RESET;
    gDeviceproperty->filChannelContext.tProgramReset      = NAND_TPROG_RESET;
    gDeviceproperty->filChannelContext.tEraseMaxSuspend   = NAND_TERASEMAXSUSPEND;
    gDeviceproperty->filChannelContext.tProgramMaxSuspend = NAND_TPROGMAXSUSPEND;
    #if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
    gDeviceproperty->filChannelContext.tDCBSYW2           = NAND_TDCBSYW2;
    gDeviceproperty->filChannelContext.tDCBSYW3           = NAND_TDCBSYW3;
    #endif
    //-----------------------------------------------------------------------------

    //-------------------DPFclLibNfidNandPhyInfo_t---------------------------------
    gDeviceproperty->fclLibNfidNandPhyInfo.nandPhy_clk_freq = 2400;
    gDeviceproperty->fclLibNfidNandPhyInfo.nandPhy_socDrv   = gNfidNandPhyInfo[0].socDrv;
    gDeviceproperty->fclLibNfidNandPhyInfo.nandPhy_cmdOdt   = gNfidNandPhyInfo[0].cmdOdt;
    gDeviceproperty->fclLibNfidNandPhyInfo.nandPhy_reOdt    = gNfidNandPhyInfo[0].reOdt;
    gDeviceproperty->fclLibNfidNandPhyInfo.nandPhy_weOdt    = 0;
    gDeviceproperty->fclLibNfidNandPhyInfo.nandPhy_dataOdt  = gNfidNandPhyInfo[0].dataOdt;
    gDeviceproperty->fclLibNfidNandPhyInfo.nandPhy_phsel0   = gNfidNandPhyInfo[0].phsel0;
    gDeviceproperty->fclLibNfidNandPhyInfo.nandPhy_phsel1   = gNfidNandPhyInfo[0].phsel1;
    gDeviceproperty->fclLibNfidNandPhyInfo.nandPhy_zp       = gNfidNandPhyInfo[0].zp;
    gDeviceproperty->fclLibNfidNandPhyInfo.nandPhy_zn       = gNfidNandPhyInfo[0].zn;
    gDeviceproperty->fclLibNfidNandPhyInfo.nandPhy_zpnOdt   = gNfidNandPhyInfo[0].zpnOdt;
    //-----------------------------------------------------------------------------

    //-------------------CapacityInfo_t--------------------------------------------
    uint16_t nandcap = 0;
    uint64_t nvmcap  = 0;

    #if _NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G
        if     (gNfInfo.numDie == 32)  nandcap = NANDCAP_4TB;
        else if(gNfInfo.numDie == 64)  nandcap = NANDCAP_8TB;
        else if(gNfInfo.numDie == 128) nandcap = NANDCAP_16TB;
    #elif _NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G
        if     (gNfInfo.numDie == 64)  nandcap = NANDCAP_4TB;
        else if(gNfInfo.numDie == 128) nandcap = NANDCAP_8TB;
        else if(gNfInfo.numDie == 256) nandcap = NANDCAP_16TB;
    #endif

    gDeviceproperty->capacityInfo.nandCapacity     = nandcap;

    #if (_DWPD_ == DWPD1)
    if     (gDeviceproperty->capacityInfo.nandCapacity == NANDCAP_4TB)  nvmcap = 3840755982336;
    else if(gDeviceproperty->capacityInfo.nandCapacity == NANDCAP_8TB)  nvmcap = 7681501126656;
    else if(gDeviceproperty->capacityInfo.nandCapacity == NANDCAP_16TB) nvmcap = 15360950534144;
    #else // (_DWPD_ == DWPD3)
    if     (gDeviceproperty->capacityInfo.nandCapacity == NANDCAP_4TB)  nvmcap = 3200631791616;
    else if(gDeviceproperty->capacityInfo.nandCapacity == NANDCAP_8TB)  nvmcap = 6401252745216;
    else if(gDeviceproperty->capacityInfo.nandCapacity == NANDCAP_16TB) nvmcap = 12800076283904;
    #endif

    gDeviceproperty->capacityInfo.dramCapacity     = (uint16_t)(Dram_GetSize() / MBYTE);
    gDeviceproperty->capacityInfo.totalNVMCapacity = nvmcap;
    //-----------------------------------------------------------------------------

    //-------------------NANDReliabiltyInfo_t--------------------------------------
    gDeviceproperty->nandReliabiltyInfo.maxCount        = NAND_LIMIT_WE_TLC_BLOCK_COUNT;
    gDeviceproperty->nandReliabiltyInfo.maxCountpSLC[0] = NAND_LIMIT_WE_PSLC_BLOCK_COUNT;
    //-----------------------------------------------------------------------------

    //-------------------FunctionalityOption_t-------------------------------------
    gDeviceproperty->functionalityOption.hostIFSpeed  = cPcieGen5;
    gDeviceproperty->functionalityOption.pcieLanesNum = cPcieLaneX4;
    //-----------------------------------------------------------------------------

    devProp_ProductInfoInit();

    //-------------------thermalManager--------------------------------------------
    gDeviceproperty->thermalManager.socTempThresholdCritical              = 0;
    gDeviceproperty->thermalManager.nandTempThresholdCritical             = 0;
    gDeviceproperty->thermalManager.dramTempThresholdCritical             = 0;
    gDeviceproperty->thermalManager.thermalThrottlingThreshold            = 0;
    gDeviceproperty->thermalManager.entryThermalThrottling                = 0;
    gDeviceproperty->thermalManager.exitThermalThrottling                 = 0;
    gDeviceproperty->thermalManager.compositeTempCalibration              = 2;
    gDeviceproperty->thermalManager.warningCompositeTemperatureThreshold  = 80;
    gDeviceproperty->thermalManager.criticalCompositeTemperatureThreshold = 83;
    //-----------------------------------------------------------------------------

    //-------------------NVMePowerManagement_t-------------------------------------
    gDeviceproperty->nVMePowerManagement.powerState0MaxPower  = 2500;
    gDeviceproperty->nVMePowerManagement.powerState0IdlePower = 500;
    //-----------------------------------------------------------------------------

    //-------------------PmicParameter_t-------------------------------------------
    gDeviceproperty->pmicParameter.minimumCapacitanceuF   = PLP_DISC_LOW_BDY_CAP;
    gDeviceproperty->pmicParameter.mfgScreenCapacitanceuF = (PLP_DISC_HIGH_BDY_CAP * 0.8);

    //-----------------------------------------------------------------------------
}
//-----------------------------------------------------------------------------
/**
    @brief DeviceProperty ProductInfo Init.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void devProp_ProductInfoInit(void)
{
    uint16_t pci_SSID = 0;

    if (gUpdateDP == FALSE)
    {
        //manufacturerName
        uint8_t manufacturerName[8] = "SSSTC";
        memcpy((uint8_t*)gDeviceproperty->productInfo.manufacturerName.manufacturerName, manufacturerName, sizeof(manufacturerName));

        //ProductName
        uint8_t productName4T[24]  = "EJ5-2W3840P";
        uint8_t productName8T[24]  = "EJ5-2W7680P";
        uint8_t productName16T[24] = "EJ5-2W15360P"; 
        uint8_t controlModelNumber4T[40]  = "SSSTC EJ5-2W3840P";
        uint8_t controlModelNumber8T[40]  = "SSSTC EJ5-2W7680P";
        uint8_t controlModelNumber16T[40] = "SSSTC EJ5-2W15360P";
        if (gDeviceproperty->capacityInfo.nandCapacity == NANDCAP_4TB)
        {
            memcpy((uint8_t*)gDeviceproperty->productInfo.productName.productName, productName4T, sizeof(productName4T));
            memcpy((uint8_t*)gDeviceproperty->productInfo.controlModelNumber.controlModelNumber, controlModelNumber4T, sizeof(controlModelNumber4T));
        }
        else if(gDeviceproperty->capacityInfo.nandCapacity == NANDCAP_8TB)
        {
            memcpy((uint8_t*)gDeviceproperty->productInfo.productName.productName, productName8T, sizeof(productName8T));
            memcpy((uint8_t*)gDeviceproperty->productInfo.controlModelNumber.controlModelNumber, controlModelNumber8T, sizeof(controlModelNumber8T));
        }
        else if(gDeviceproperty->capacityInfo.nandCapacity == NANDCAP_16TB)
        {
            memcpy((uint8_t*)gDeviceproperty->productInfo.productName.productName, productName16T, sizeof(productName16T));
            memcpy((uint8_t*)gDeviceproperty->productInfo.controlModelNumber.controlModelNumber, controlModelNumber16T, sizeof(controlModelNumber16T));
        }

        uint8_t pcbsn[32] = "SSSTC34567123456789";
        memcpy((uint8_t*)gDeviceproperty->productInfo.pcbSN.pcbSerialNumber, pcbsn, sizeof(pcbsn));

        uint8_t sn[20] = "SSSTC3456789";
        memcpy((uint8_t*)gDeviceproperty->productInfo.serialNumber.serialNumber, sn, sizeof(sn));
    }
    else
    {
        memcpy((uint8_t *)gDeviceproperty->productInfo.manufacturerName.manufacturerName, (uint8_t *)gMfgInfo.mfgName,      sizeof(gMfgInfo.mfgName)     );
        memcpy((uint8_t *)gDeviceproperty->productInfo.pcbSN.pcbSerialNumber,             (uint8_t *)gMfgInfo.pcbSerialNum, sizeof(gMfgInfo.pcbSerialNum));
        memcpy((uint8_t *)gDeviceproperty->productInfo.serialNumber.serialNumber,         (uint8_t *)gMfgInfo.serialNum,    sizeof(gMfgInfo.serialNum)   );
        memcpy((uint8_t *)gDeviceproperty->productInfo.eui64.eui64,                       (uint8_t *)gMfgInfo.eui64,        sizeof(gMfgInfo.eui64)       );
    }

    //ProductVersion
    gDeviceproperty->productInfo.productVersion.productVersion[0] = 0x31;
    gDeviceproperty->productInfo.productVersion.productVersion[1] = 0x00;

    //MassStoragePcie
    gDeviceproperty->productInfo.massStoragePcieVendorID.pcieVendorID                   = (uint16_t)PCI_VENDOR_ID;        // 0x1E95
    gDeviceproperty->productInfo.massStoragePcieDeviceID.pcieDeviceID                   = (uint16_t)PCI_DEVICE_ID;        // 0x100F
    gDeviceproperty->productInfo.massStoragePcieSubsystemVendorID.pcieSubsystemVendorID = (uint16_t)PCI_SUBSYS_VENDOR_ID; // 0x1E95
    gDeviceproperty->productInfo.massStoragePcieSubsystemID.pcieSubsystemID             = (uint16_t)PCI_DEVICE_ID;        // 0x100F

    //SimpleCtrlrPcie
    gDeviceproperty->productInfo.simpleCtrlrPcieVendorID.pcieVendorID                   = (uint16_t)PCI_VENDOR_ID;        // 0x1E95
    gDeviceproperty->productInfo.simpleCtrlrPcieDeviceID.pcieDeviceID                   = (uint16_t)PCI_DEVICE_ID;        // 0x100F
    gDeviceproperty->productInfo.simpleCtrlrPcieSubsystemVendorID.pcieSubsystemVendorID = (uint16_t)PCI_SUBSYS_VENDOR_ID; // 0x1E95
    gDeviceproperty->productInfo.simpleCtrlrPcieSubsystemID.pcieSubsystemID             = (uint16_t)PCI_DEVICE_ID;        // 0x100F

    gDeviceproperty->productInfo.coreVoltage       = 800;
    gDeviceproperty->productInfo.coreVoltageForOTP = 1800;
}

//-----------------------------------------------------------------------------
/**
    @brief DeviceProperty ProductInfo restore.

    @param[in] none

    @return   none
**/
//-----------------------------------------------------------------------------
void devProp_ProductInfoBackUp(void)
{
    memcpy((uint8_t *)gMfgInfo.mfgName,      (uint8_t *)gDeviceproperty->productInfo.manufacturerName.manufacturerName,  sizeof(uint8_t) * MFG_NAME_NUM   );
    memcpy((uint8_t *)gMfgInfo.pcbSerialNum, (uint8_t *)gDeviceproperty->productInfo.pcbSN.pcbSerialNumber,              sizeof(uint8_t) * PCB_SERIAL_NUM );
    memcpy((uint8_t *)gMfgInfo.serialNum,    (uint8_t *)gDeviceproperty->productInfo.serialNumber.serialNumber,          sizeof(uint8_t) * SERIAL_NUM     );
    memcpy((uint8_t *)gMfgInfo.eui64,        (uint8_t *)&gDeviceproperty->productInfo.eui64.eui64,                       sizeof(uint8_t) * EUI_NUM        );
}

void devProp_ProductInfoRestore(void)
{
    memcpy((uint8_t *)gDeviceproperty->productInfo.manufacturerName.manufacturerName, (uint8_t *)gMfgInfo.mfgName,      sizeof(uint8_t) * MFG_NAME_NUM   );
    memcpy((uint8_t *)gDeviceproperty->productInfo.pcbSN.pcbSerialNumber,             (uint8_t *)gMfgInfo.pcbSerialNum, sizeof(uint8_t) * PCB_SERIAL_NUM );
    memcpy((uint8_t *)gDeviceproperty->productInfo.serialNumber.serialNumber,         (uint8_t *)gMfgInfo.serialNum,    sizeof(uint8_t) * SERIAL_NUM     );
    memcpy((uint8_t *)&gDeviceproperty->productInfo.eui64.eui64,                      (uint8_t *)gMfgInfo.eui64,        sizeof(uint8_t) * EUI_NUM        );
}

void devProp_ChkPDType(SfDeviceIndex_t deviceId, uint32_t dpbuffer, uint32_t size, SfDeviceCmdAndAttrTable_t *pSfDevices)
{
    #if (_DWPD_ == DWPD1)
        #if (_MODEL_TYPE_ == TYPE_U2)
        uint8_t productName4T[24]  = "EJ5-2W3840P";
        uint8_t productName8T[24]  = "EJ5-2W7680P";
        uint8_t productName16T[24] = "EJ5-2W15360P"; 
        uint8_t controlModelNumber4T[40]  = "SSSTC EJ5-2W3840P";
        uint8_t controlModelNumber8T[40]  = "SSSTC EJ5-2W7680P";
        uint8_t controlModelNumber16T[40] = "SSSTC EJ5-2W15360P";
        #else //(_MODEL_TYPE_ == TYPE_E3S)
        uint8_t productName4T[24]  = "EJ5-WW3840P";
        uint8_t productName8T[24]  = "EJ5-WW7680P";
        uint8_t productName16T[24] = "EJ5-WW15360P"; 
        uint8_t controlModelNumber4T[40]  = "SSSTC EJ5-WW3840P";
        uint8_t controlModelNumber8T[40]  = "SSSTC EJ5-WW7680P";
        uint8_t controlModelNumber16T[40] = "SSSTC EJ5-WW15360P";
        #endif
    #else // (_DWPD_ == DWPD3)
        #if (_MODEL_TYPE_ == TYPE_U2)
        uint8_t productName4T[24]  = "EJ5-2W3200P";
        uint8_t productName8T[24]  = "EJ5-2W6400P";
        uint8_t productName16T[24] = "EJ5-2W12800P"; 
        uint8_t controlModelNumber4T[40]  = "SSSTC EJ5-2W3200P";
        uint8_t controlModelNumber8T[40]  = "SSSTC EJ5-2W6400P";
        uint8_t controlModelNumber16T[40] = "SSSTC EJ5-2W12800P";
        #else //(_MODEL_TYPE_ == TYPE_E3S)
        uint8_t productName4T[24]  = "EJ5-WW3200P";
        uint8_t productName8T[24]  = "EJ5-WW6400P";
        uint8_t productName16T[24] = "EJ5-WW12800P"; 
        uint8_t controlModelNumber4T[40]  = "SSSTC EJ5-WW3200P";
        uint8_t controlModelNumber8T[40]  = "SSSTC EJ5-WW6400P";
        uint8_t controlModelNumber16T[40] = "SSSTC EJ5-WW12800P";
        #endif
    #endif
    if (gDeviceproperty->capacityInfo.nandCapacity == NANDCAP_4TB)
    {
        memcpy((uint8_t*)gDeviceproperty->productInfo.productName.productName, productName4T, sizeof(productName4T));
        memcpy((uint8_t*)gDeviceproperty->productInfo.controlModelNumber.controlModelNumber, controlModelNumber4T, sizeof(controlModelNumber4T));
    }
    else if(gDeviceproperty->capacityInfo.nandCapacity == NANDCAP_8TB)
    {
        memcpy((uint8_t*)gDeviceproperty->productInfo.productName.productName, productName8T, sizeof(productName8T));
        memcpy((uint8_t*)gDeviceproperty->productInfo.controlModelNumber.controlModelNumber, controlModelNumber8T, sizeof(controlModelNumber8T));
    }
    else if(gDeviceproperty->capacityInfo.nandCapacity == NANDCAP_16TB)
    {
        memcpy((uint8_t*)gDeviceproperty->productInfo.productName.productName, productName16T, sizeof(productName16T));
        memcpy((uint8_t*)gDeviceproperty->productInfo.controlModelNumber.controlModelNumber, controlModelNumber16T, sizeof(controlModelNumber16T));
    }

    for (uint8_t PMOffset = 0; PMOffset < sizeof(gDeviceproperty->productInfo.productName); PMOffset++)
    {
        if (gDeviceproperty->productInfo.productName.productName[PMOffset] == 0)  gDeviceproperty->productInfo.productName.productName[PMOffset] = ' ';
    }
    
    for (uint8_t MNOffset = 0; MNOffset < sizeof(gDeviceproperty->productInfo.controlModelNumber); MNOffset++)
    {
        if (gDeviceproperty->productInfo.controlModelNumber.controlModelNumber[MNOffset] == 0)  gDeviceproperty->productInfo.controlModelNumber.controlModelNumber[MNOffset] = ' ';
    }

    if (gDeviceproperty->productInfo.serialNumber.serialNumber[0])
    { 
        for (uint8_t offset = 0; offset < 20; offset++)
        {
            if (gDeviceproperty->productInfo.serialNumber.serialNumber[offset] == 0)  gDeviceproperty->productInfo.serialNumber.serialNumber[offset] = ' ';
        }
    }

    if (gDeviceproperty->dpCRC != CalcCrc32((PVOID)gDeviceproperty, (size - sizeof(gDeviceproperty->dpCRC))))
    {
        D_PRINTF("[DP] Properties have changed\n");
        devProp_Write(deviceId, dpbuffer, size, pSfDevices);
    }
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief DeviceProperty Check Valid.

    @param[in] none

    @return   TRUE/FALSE
**/
//-----------------------------------------------------------------------------
uint32_t devProp_CheckValid(void)
{
    uint8_t i;
    uint8_t a = 0;
    uint8_t valid = FALSE;

    a = CountNumberOfOnesInArray((uint32_t*)gDeviceproperty->productInfo.serialNumber.serialNumber, 5);

    if(a == 0) return valid;
    else valid = TRUE;
    return valid;
}
//-----------------------------------------------------------------------------
/**
    @brief DeviceProperty Read from NOR.

    @param[in] deviceId   The index of devices
    @param[in] dpbuffer   Deviceproperty DRAM address
    @param[in] size       size of deviceproperty
    @param[in] pSfDevices Command table for serial flash

    @return   Error_t
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t devProp_Read(SfDeviceIndex_t deviceId, uint32_t dpbuffer, uint32_t size, SfDeviceCmdAndAttrTable_t *pSfDevices)
{
    DeviceProperty_t* mainDeviceproperty;
    DeviceProperty_t* backupDeviceproperty;
    uint32_t MainCRC, BackupCRC;
    Error_t  error         = cEcNoError;
    bool readmainsuccess   = FALSE;
    bool readbackupsuccess = FALSE;
    uint16_t retry         = 3;
    uint32_t addr;

    if(HalCpu_GetClusterId() == cCluster2)
    {
        mainDeviceproperty    = (DeviceProperty_t*) (HW_DDR_M7MDP_ADDR);
        backupDeviceproperty  = (DeviceProperty_t*) (HW_DDR_M7BDP_ADDR);
    }
    else
    {
        mainDeviceproperty    = (DeviceProperty_t*) (HW_DDR_R8MDP_ADDR);
        backupDeviceproperty  = (DeviceProperty_t*) (HW_DDR_R8BDP_ADDR);
    }
    MEM_CLR(mainDeviceproperty, sizeof(DeviceProperty_t));
    MEM_CLR(backupDeviceproperty, sizeof(DeviceProperty_t));

    uint32_t mainbuffer   = (uint32_t) mainDeviceproperty;
    uint32_t backupbuffer = (uint32_t) backupDeviceproperty;

    if (HalSflash_Read(deviceId, (void*)mainbuffer, SFH_DEVICEPROPERTY_BYTE, size, pSfDevices) == cEcNoError)
    {
        MainCRC = CalcCrc32((PVOID)mainbuffer, (size - sizeof(mainDeviceproperty->dpCRC)));
        if(mainDeviceproperty->dpCRC == MainCRC)
        {
            readmainsuccess = TRUE;
        }
    }

    if (HalSflash_Read(deviceId, (void*)backupbuffer, SFH_DEVICEPROPERTYBACKUP_BYTE, size, pSfDevices) == cEcNoError)
    {
        BackupCRC = CalcCrc32((PVOID)backupbuffer, (size - sizeof(backupDeviceproperty->dpCRC)));
        if(backupDeviceproperty->dpCRC == BackupCRC)
        {
            readbackupsuccess = TRUE;
        }
    }

    uint32_t buffer;
    if(readmainsuccess == TRUE && readbackupsuccess == TRUE)
    {
        // Choose the newest version then copy from DTCM to DRAM
        buffer = mainDeviceproperty->signature.devicePropertyVersion >= backupDeviceproperty->signature.devicePropertyVersion ? mainbuffer : backupbuffer;
    }
    else if(readmainsuccess == TRUE && readbackupsuccess == FALSE)
    {
        buffer = mainbuffer;
    }
    else if(readmainsuccess == FALSE && readbackupsuccess == TRUE)
    {
        buffer = backupbuffer;
    }
    else return cEcError;

    MEM_COPY((uint32_t*)dpbuffer, (uint32_t*)buffer, size); // copy DP from DTCM to DRAM

    // When read success and if main and backup version are not the same, sync to another area.
    if(mainDeviceproperty->signature.devicePropertyVersion != backupDeviceproperty->signature.devicePropertyVersion)
    {
        Debug_Log(cLogDeviceProperty, cLogInfo, ("[DP] Version not the same, need to sync.\n"));
        if(buffer == mainbuffer) addr = SFH_DEVICEPROPERTYBACKUP_BYTE;
        else if(buffer == backupbuffer) addr = SFH_DEVICEPROPERTY_BYTE;

        while(retry--)
        {
            if(HalSflash_EraseSector(deviceId, addr, SFH_DEVICEPROPERTY_COUNT, retry, pSfDevices) == cEcNoError)
            {
                if(HalSflash_Program(deviceId, (void*)dpbuffer, addr, size, pSfDevices) == cEcNoError)
                {
                    if(HalSflash_Compare(deviceId, (void*)dpbuffer, addr, size, pSfDevices) == cEcNoError)
                    {
                        Debug_Log(cLogDeviceProperty, cLogInfo, ("[DP] Sync back to addr|%x success\n", addr));
                        error = cEcNoError;
                        break;
                    }
                }
            }
        }
    }
    return error;
}
//-----------------------------------------------------------------------------
/**
    @brief DeviceProperty Read from NOR.

    @param[in] deviceId   The index of devices
    @param[in] dpbuffer   Deviceproperty DRAM address
    @param[in] size       size of deviceproperty
    @param[in] pSfDevices Command table for serial flash

    @return   Error_t
**/
//-----------------------------------------------------------------------------

DRAM_CODE Error_t devProp_Write(SfDeviceIndex_t deviceId, uint32_t dpbuffer, uint32_t size, SfDeviceCmdAndAttrTable_t *pSfDevices)
{
    Error_t  error;
    uint32_t dpCRC;
    uint32_t addr        = SFH_DEVICEPROPERTY_BYTE;
    uint16_t retry       = 3;

    uint32_t i;
    uint32_t* checkNull  = (uint32_t*) gDeviceproperty;
    uint8_t  empty = TRUE;
    for(i = 0; i < ((sizeof(DeviceProperty_t) >> 2) - 1); i++)
    {
        if(checkNull[i] != NULL)
        {
            error = cEcNoError;
            empty = FALSE;
            break;
        }
    }
    if(empty == FALSE)
    {
        // gDeviceproperty->signature.devicePropertyVersion = gDeviceproperty->signature.devicePropertyVersion + 1;
        dpCRC = CalcCrc32((PVOID)dpbuffer, (size - sizeof(gDeviceproperty->dpCRC)));
        gDeviceproperty->dpCRC = dpCRC;

        while (retry--)
        {
            if(HalSflash_EraseSector(deviceId, addr, SFH_DEVICEPROPERTY_COUNT, retry, pSfDevices) == cEcNoError)
            {
                if(HalSflash_Program(deviceId, (void*)dpbuffer, addr, size, pSfDevices) == cEcNoError)
                {
                    if(HalSflash_Compare(deviceId, (void*)dpbuffer, addr, size, pSfDevices) == cEcNoError)
                    {
                        if(addr == SFH_DEVICEPROPERTYBACKUP_BYTE)
                        {
                            D_PRINTF("Write Backup success\n");
                            error = cEcNoError;
                            break;
                        }
                        else
                        {
                            Debug_Log(cLogDeviceProperty, cLogInfo, ("[DP] Write Main success, "));
                            addr  = SFH_DEVICEPROPERTYBACKUP_BYTE;
                            retry = 3;
                        }
                    }
                }
            }
            if(retry == 0 && addr == SFH_DEVICEPROPERTY_BYTE)
            {
                addr  = SFH_DEVICEPROPERTYBACKUP_BYTE;
                retry = 3;
            }
            else if(retry == 0 && addr == SFH_DEVICEPROPERTYBACKUP_BYTE)
            {
                error = cEcError;
                break;
            }
        }
    }
    else
    {
        Debug_Log(cLogDeviceProperty, cLogWarning, ("[DP] gDeviceProperty IS EMPTY!!!!!!!\n"));
        error = cEcError;
    }

    return error;
}

DRAM_CODE void devProp_UpdateRandSN(void)
{
    SfDeviceIndex_t deviceId              = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    gDeviceproperty = (DeviceProperty_t *)(HW_DDR_R8DP_ADDR);
    MEM_CLR(gDeviceproperty->productInfo.serialNumber.serialNumber, ALIGN_CEIL(sizeof(gDeviceproperty->productInfo.serialNumber.serialNumber), 8));
    gDeviceproperty->signature.devicePropertyVersion = DP_VERSION;
    SRAND(HalTimer_ReadGlobalTimerTick());
    for(uint8_t i = 0; i < 12; i++)
    {
        gDeviceproperty->productInfo.serialNumber.serialNumber[i] = NumToAsc(RAND());
    }
}