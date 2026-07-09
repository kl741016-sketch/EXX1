//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//
// Generated with Dullahan v1.4.2.8828bfa
//
//! file
//! @brief 0 register declaration
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------

#include <stdint.h>

#include "RegPcie.h"
#include "RegPcieVfX4.h"
#include "RegPciePfMaskX4.h"
#include "RegPcieIatuX4.h"
#include "RegPcieX4Assist.h"
#include "RegPciePhyTop.h"
#include "RegPhyWrapper.h"
#include "RegI2cPort0Interface.h"
#include "RegI2cPort1Interface.h"
#include "RegI2c1SaAck.h"
#include "RegIds.h"
#include "RegEfuse.h"
#include "RegClockPll.h"
#include "RegPmu.h"
#include "RegApb.h"
#include "RegAdaptiveVoltage.h"
#include "RegWdTimer.h"
#include "RegWdtX32.h"
#include "RegWdtX8Idw13.h"
#include "RegWdtX8.h"
#include "RegNvmeHwll.h"
#include "RegMbist.h"
#include "RegDfi.h"
#include "RegUmctl2.h"
#include "RegUmctl2Mp.h"
#include "RegDdr.h"
#include "RegDte.h"
#include "RegUart.h"
#include "RegCounterTimer.h"
#include "RegPciePfX2.h"
#include "RegPciePfMaskX2.h"
#include "RegPcieIatuX2.h"
#include "RegPcieX2Assist.h"
#include "RegPae.h"
#include "RegXor.h"
#include "RegCpuIntf.h"
#include "RegMcif.h"
#include "RegCpuRomIntf.h"
#include "RegPadCtrl.h"
#include "RegNvmeCreg.h"
#include "RegNvmeCmdf.h"
#include "RegNvmeDatm.h"
#include "RegNvmePktm.h"
#include "RegNvmeQarb.h"
#include "RegNvmeStsm.h"
#include "RegNvmeBsrm.h"
#include "RegNvmeCsrm.h"
#include "RegNvmeCent.h"
#include "RegNvmeMi.h"
#include "RegNvmeFwscqe.h"
#include "RegAxiMon.h"
#include "RegFct.h"
#include "RegDsm.h"
#include "RegFlc.h"
#include "RegBds.h"
#include "RegEcu.h"
#include "RegNfid.h"
#include "RegCse600Vail.h"
#include "RegSetm3.h"
#include "RegSetmPhyExt.h"
#include "RegSetmPhy.h"
#include "RegWtmBiu.h"
#include "RegSpi.h"
#include "RegMcod.h"
#include "RegIpcc.h"
#include "RegTaa.h"
#include "RegArmR8Cluster0.h"
#include "RegArmR8Local.h"
#include "NvmeSramData.h"

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Register declaration: Private or Public
//-----------------------------------------------------------------------------

/// @brief SoC register declaration

volatile PciePfX4_t                              rPciePfX4                               ATTR_AT(0x10000000);
volatile PcieVfX4_t                              rPcieVfX4                               ATTR_AT(0x10002000);
volatile PciePfMaskX4_t                          rPciePfMaskX4                           ATTR_AT(0x10004000);
volatile PcieIatuX4_t                            rPcieIatuX4                             ATTR_AT(0x1000C000);
volatile PcieIatuX4_t                            rUPcieIatuX41                           ATTR_AT(0x1000C200);
volatile PcieIatuX4_t                            rUPcieIatuX42                           ATTR_AT(0x1000C400);
volatile PcieIatuX4_t                            rUPcieIatuX43                           ATTR_AT(0x1000C600);
volatile PcieIatuX4_t                            rUPcieIatuX44                           ATTR_AT(0x1000C800);
volatile PcieIatuX4_t                            rUPcieIatuX45                           ATTR_AT(0x1000CA00);
volatile PcieIatuX4_t                            rUPcieIatuX46                           ATTR_AT(0x1000CC00);
volatile PcieIatuX4_t                            rUPcieIatuX47                           ATTR_AT(0x1000CE00);
volatile PcieIatuX4_t                            rUPcieIatuX48                           ATTR_AT(0x1000D000);
volatile PcieIatuX4_t                            rUPcieIatuX49                           ATTR_AT(0x1000D200);
volatile PcieIatuX4_t                            rUPcieIatuX410                          ATTR_AT(0x1000D400);
volatile PcieIatuX4_t                            rUPcieIatuX411                          ATTR_AT(0x1000D600);
volatile PcieIatuX4_t                            rUPcieIatuX412                          ATTR_AT(0x1000D800);
volatile PcieIatuX4_t                            rUPcieIatuX413                          ATTR_AT(0x1000DA00);
volatile PcieIatuX4_t                            rUPcieIatuX414                          ATTR_AT(0x1000DC00);
volatile PcieIatuX4_t                            rUPcieIatuX415                          ATTR_AT(0x1000DE00);
volatile PcieX4Assist_t                          rPcieAssistX4                           ATTR_AT(0x10080000);
volatile Comphy32gPipe5X21p2v12ffcR2p0Regmidas_t rPciePhyTop[2]                          ATTR_AT(0x100C0000);
volatile PhyWrapper_t                            rPhyWrapper                             ATTR_AT(0x10100000);
volatile I2cPort0Interface_t                     rI2cPort0Interface                      ATTR_AT(0x10108000);
volatile I2cPort1Interface_t                     rI2cPort1Interface                      ATTR_AT(0x10109000);
volatile I2c1SaAck_t                             rI2c1SaAck                              ATTR_AT(0x10109400);
volatile Ids_t                                   rIds                                    ATTR_AT(0x1010A000);
volatile IdEfuse_t                               rIdEfuse                                ATTR_AT(0x10110000);
volatile ClockAndPll_t                           rClockAndPll                            ATTR_AT(0x10112000);
volatile Pmu_t                                   rPmu                                    ATTR_AT(0x10113000);
volatile Apb_t                                   rApb                                    ATTR_AT(0x10115000);
volatile AdaptiveVoltageScalingAvs_t             rAvs                                    ATTR_AT(0x10115800);
volatile SocWatchdogTimer_t                      rSocWatchdogTimer                       ATTR_AT(0x10116000);
volatile WdtX32_t                                rUAxiWdtC0M0                            ATTR_AT(0x10117000);
volatile WdtX32_t                                rUAxiWdtC1M0                            ATTR_AT(0x10117800);
volatile WdtX8Idw13_t                            rUAxiWdtPcieApbBdg                      ATTR_AT(0x10117300);
volatile WdtX8_t                                 rUAxiWdtC0Fpp0                          ATTR_AT(0x10117400);
volatile WdtX8_t                                 rUAxiWdtC0Fpp1                          ATTR_AT(0x10117500);
volatile WdtX8_t                                 rUAxiWdtC0Fpp2                          ATTR_AT(0x10117600);
volatile WdtX8_t                                 rUAxiWdtC0Fpp3                          ATTR_AT(0x10117700);
volatile WdtX8_t                                 rUAxiWdtC1Fpp0                          ATTR_AT(0x10117C00);
volatile WdtX8_t                                 rUAxiWdtC1Fpp1                          ATTR_AT(0x10117D00);
volatile WdtX8_t                                 rUAxiWdtC1Fpp2                          ATTR_AT(0x10117E00);
volatile WdtX8_t                                 rUAxiWdtC1Fpp3                          ATTR_AT(0x10117F00);
volatile NvmeHwll_t                              rNvmeHwll                               ATTR_AT(0x10119000);
volatile MbistControl_t                          rMbistControl                           ATTR_AT(0x1011A000);
volatile Dfi_t                                   rDfi                                    ATTR_AT(0x10128000);
volatile Umctl2_t                                rUmctl2                                 ATTR_AT(0x11000000);
volatile Umctl2Mp_t                              rUmctl2Mp                               ATTR_AT(0x110003FC);
volatile DdrController_t                         rDdrController                          ATTR_AT(0x11004800);
volatile DteVail1Ebla_t                          rDte                                    ATTR_AT(0x11005000);
volatile Uart_t                                  rUart                                   ATTR_AT(0x11010000);
volatile CounterTimers_t                         rCounterTimer                           ATTR_AT(0x11020000);
volatile PciePfX2_t                              rPciePfX2                               ATTR_AT(0x12000000);
volatile PciePfMaskX2_t                          rPciePfMaskX2                           ATTR_AT(0x12004000);
volatile PcieIatuX2_t                            rPcieIatuX2                             ATTR_AT(0x1200C000);
volatile PcieIatuX2_t                            rUPcieIatuX21                           ATTR_AT(0x1200C200);
volatile PcieIatuX2_t                            rUPcieIatuX22                           ATTR_AT(0x1200C400);
volatile PcieIatuX2_t                            rUPcieIatuX23                           ATTR_AT(0x1200C600);
volatile PcieIatuX2_t                            rUPcieIatuX24                           ATTR_AT(0x1200C800);
volatile PcieIatuX2_t                            rUPcieIatuX25                           ATTR_AT(0x1200CA00);
volatile PcieIatuX2_t                            rUPcieIatuX26                           ATTR_AT(0x1200CC00);
volatile PcieIatuX2_t                            rUPcieIatuX27                           ATTR_AT(0x1200CE00);
volatile PcieIatuX2_t                            rUPcieIatuX28                           ATTR_AT(0x1200D000);
volatile PcieIatuX2_t                            rUPcieIatuX29                           ATTR_AT(0x1200D200);
volatile PcieIatuX2_t                            rUPcieIatuX210                          ATTR_AT(0x1200D400);
volatile PcieIatuX2_t                            rUPcieIatuX211                          ATTR_AT(0x1200D600);
volatile PcieIatuX2_t                            rUPcieIatuX212                          ATTR_AT(0x1200D800);
volatile PcieIatuX2_t                            rUPcieIatuX213                          ATTR_AT(0x1200DA00);
volatile PcieIatuX2_t                            rUPcieIatuX214                          ATTR_AT(0x1200DC00);
volatile PcieIatuX2_t                            rUPcieIatuX215                          ATTR_AT(0x1200DE00);
volatile PcieX2Assist_t                          rPcieAssistX2                           ATTR_AT(0x12080000);
volatile PhysicalAddressExtension_t              rPae[2]                                 ATTR_AT(0x12100000);
volatile ArmR8Cluster0_t                         rArmR8Cluster0                          ATTR_AT(0x14200000);
volatile ArmR8Local_t                            rArmR8Local                             ATTR_AT(0x18000000);
volatile Cse600Vail_t                            rCse600Vail                             ATTR_AT(0x181A0000);
volatile Setm3_t                                 rSetm3                                  ATTR_AT(0x181B0000);
volatile Setm12g2txPhy12ffcR1p0Regmidas_t        rSetmPhy                                ATTR_AT(0x181C0000);
volatile SetmPhyWrapper_t                        rSetmPhyWrapper                         ATTR_AT(0x181C0D00);
volatile WtmBiu_t                                rBiu                                    ATTR_AT(0x19000000);
volatile Spi_t                                   rSpi                                    ATTR_AT(0x1BFFF000);
volatile Mcod_t                                  rMcod                                   ATTR_AT(0xF3100000);
volatile Ipcc_t                                  rIpcc                                   ATTR_AT(0xF3500000);
volatile Taa_t                                   rTaa                                    ATTR_AT(0xF3530000);
volatile NvmeHwllSram_t                          rNvmeHwllSram                           ATTR_AT(0x1843C000);
volatile AxiMon_t                                rAxiMon                                 ATTR_AT(0x15020000);

#if (REGISTER_ACCESS_FPP == DISABLE)  ///< Access through AXI LLPP
volatile Xor64_t                                 rXor64                                  ATTR_AT(0x1410B000);
volatile Cpuif_t                                 rCpuif[2]                               ATTR_AT(0x14140000);
volatile Mcif_t                                  rMcif                                   ATTR_AT(0x14140200);
volatile CpuRomif_t                              rCpuRomif                               ATTR_AT(0x14140500);
volatile PadControls_t                           rPadControls                            ATTR_AT(0x14140900);
volatile NvmeCreg_t                              rNvmeCreg                               ATTR_AT(0x15000000);
volatile NvmeCmdf_t                              rNvmeCmdf                               ATTR_AT(0x15010000);
volatile NvmeDatm_t                              rNvmeDatm                               ATTR_AT(0x15011000);
volatile NvmePktm_t                              rNvmePktm                               ATTR_AT(0x15013000);
volatile NvmeQarb_t                              rNvmeQarb                               ATTR_AT(0x15014000);
volatile NvmeStsm_t                              rNvmeStsm                               ATTR_AT(0x15015000);
volatile NvmeBsrm_t                              rNvmeBsrm                               ATTR_AT(0x15016000);
volatile NvmeCsrm_t                              rNvmeCsrm                               ATTR_AT(0x15017000);
volatile NvmeCent_t                              rNvmeCent                               ATTR_AT(0x15018000);
volatile NvmeMi_t                                rNvmeMi                                 ATTR_AT(0x1501A000);
volatile NvmeFwscqe_t                            rNvmeFwscqe                             ATTR_AT(0x1501B000);
volatile Fct_t                                   rFct                                    ATTR_AT(0x17000000);
volatile Dsm_t                                   rDsm                                    ATTR_AT(0x17100000);
volatile Flc_t                                   rFlc                                    ATTR_AT(0x17180000);
volatile Bds_t                                   rBds                                    ATTR_AT(0x17200000);
volatile Ecu_t                                   rEcu                                    ATTR_AT(0x17300000);
volatile Nfid_t                                  rNfid[16]                               ATTR_AT(0x17400000);

/// NVMe SRAM Access through AXI
volatile uint32_t                                rNvmeFwIoCmd[NVME_FW_CMD_FIFO_SIZE]     ATTR_AT(0x15400000); ///< 32bit accessible only
volatile uint32_t                                rNvmeFwAdmCmd[NVME_FW_CMD_FIFO_SIZE]    ATTR_AT(0x15400800); ///< 32bit accessible only
volatile uint32_t                                rNvmeMrFifo0[4]                         ATTR_AT(0x15400F00); ///< 32bit accessible only
volatile uint32_t                                rNvmeMrFifo1[4]                         ATTR_AT(0x15400F80); ///< 32bit accessible only
volatile NvmeHwIoCmd_t                           rNvmeHwIoCmd[NUMBER_OF_HW_IO_CMD]       ATTR_AT(0x15401000); ///< 32bit accessible only
volatile NvmeHwAdmCmd_t                          rNvmeHwAdmCmd[NUMBER_OF_HW_ADMIN_CMD]   ATTR_AT(0x15409000); ///< 32bit accessible only
volatile NvmeHwHmbCmd_t                          rNvmeHwHmbmCmd[4]                       ATTR_AT(0x1540A000); ///< 32bit accessible only
volatile NvmeHwIoSupp_t                          rNvmeHwIoSupp[NUMBER_OF_HW_IO_CMD]      ATTR_AT(0x1540B000); ///< 32bit accessible only
volatile NvmeBitmapSramData_t                    rNvmeBitmap                             ATTR_AT(0x1543E000); ///< 32bit accessible only
volatile NvmeBitmapSramData_t                    rNvmeBitmapW1s                          ATTR_AT(0x1543E800); ///< 32bit accessible only, write 1 set
volatile NvmeBitmapSramData_t                    rNvmeBitmapW1c                          ATTR_AT(0x1543F000); ///< 32bit accessible only, write 1 clear
volatile NvmeControllerSram_t                    rNvmeController                         ATTR_AT(0x15500000); ///< 32bit accessible only
#endif

#if (REGISTER_ACCESS_FPP == ENABLE) ///< Access through FPP
volatile Xor64_t                                 rXor64                                  ATTR_AT(0xF410B000);
volatile Cpuif_t                                 rCpuif[2]                               ATTR_AT(0xF4140000);
volatile Mcif_t                                  rMcif                                   ATTR_AT(0xF4140200);
volatile CpuRomif_t                              rCpuRomif                               ATTR_AT(0xF4140500);
volatile PadControls_t                           rPadControls                            ATTR_AT(0xF4140900);
volatile NvmeCreg_t                              rNvmeCreg                               ATTR_AT(0xF5000000);
volatile NvmeCmdf_t                              rNvmeCmdf                               ATTR_AT(0xF5010000);
volatile NvmeDatm_t                              rNvmeDatm                               ATTR_AT(0xF5011000);
volatile NvmePktm_t                              rNvmePktm                               ATTR_AT(0xF5013000);
volatile NvmeQarb_t                              rNvmeQarb                               ATTR_AT(0xF5014000);
volatile NvmeStsm_t                              rNvmeStsm                               ATTR_AT(0xF5015000);
volatile NvmeBsrm_t                              rNvmeBsrm                               ATTR_AT(0xF5016000);
volatile NvmeCsrm_t                              rNvmeCsrm                               ATTR_AT(0xF5017000);
volatile NvmeCent_t                              rNvmeCent                               ATTR_AT(0xF5018000);
volatile NvmeMi_t                                rNvmeMi                                 ATTR_AT(0xF501A000);
volatile NvmeFwscqe_t                            rNvmeFwscqe                             ATTR_AT(0xF501B000);
volatile Fct_t                                   rFct                                    ATTR_AT(0xF7000000);
volatile Dsm_t                                   rDsm                                    ATTR_AT(0xF7100000);
volatile Flc_t                                   rFlc                                    ATTR_AT(0xF7180000);
volatile Bds_t                                   rBds                                    ATTR_AT(0xF7200000);
volatile Ecu_t                                   rEcu                                    ATTR_AT(0xF7300000);
volatile Nfid_t                                  rNfid[16]                               ATTR_AT(0xF7400000);

/// NVME SRAM Access through FPP port
volatile uint32_t                                rNvmeFwIoCmd[NVME_FW_CMD_FIFO_SIZE]     ATTR_AT(0xF5400000); ///< 32bit accessible only
volatile uint32_t                                rNvmeFwAdmCmd[NVME_FW_CMD_FIFO_SIZE]    ATTR_AT(0xF5400800); ///< 32bit accessible only
volatile uint32_t                                rNvmeMrFifo0[4]                         ATTR_AT(0xF5400F00); ///< 32bit accessible only
volatile uint32_t                                rNvmeMrFifo1[4]                         ATTR_AT(0xF5400F80); ///< 32bit accessible only
volatile NvmeHwIoCmd_t                           rNvmeHwIoCmd[NUMBER_OF_HW_IO_CMD]       ATTR_AT(0xF5401000); ///< 32bit accessible only
volatile NvmeHwAdmCmd_t                          rNvmeHwAdmCmd[NUMBER_OF_HW_ADMIN_CMD]   ATTR_AT(0xF5409000); ///< 32bit accessible only
volatile NvmeHwHmbCmd_t                          rNvmeHwHmbmCmd[4]                       ATTR_AT(0xF540A000); ///< 32bit accessible only
volatile NvmeHwIoSupp_t                          rNvmeHwIoSupp[NUMBER_OF_HW_IO_CMD]      ATTR_AT(0xF540B000); ///< 32bit accessible only
volatile NvmeBitmapSramData_t                    rNvmeBitmap                             ATTR_AT(0xF543E000); ///< 32bit accessible only
volatile NvmeBitmapSramData_t                    rNvmeBitmapW1s                          ATTR_AT(0xF543E800); ///< 32bit accessible only, write 1 set
volatile NvmeBitmapSramData_t                    rNvmeBitmapW1c                          ATTR_AT(0xF543F000); ///< 32bit accessible only, write 1 clear
volatile NvmeControllerSram_t                    rNvmeController                         ATTR_AT(0xF5500000); ///< 32bit accessible only

#endif

