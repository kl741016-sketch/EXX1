#-----------------------------------------------------------------------------
#
# Copyright (c) 2020-2022 Marvell. All rights reserved.
# The following file is subject to the limited use license agreement by and
# between Marvell and you, your employer or other entity on behalf of whom
# you act. In the absence of such license agreement the following file is
# subject to Marvell's standard Limited Use License Agreement.
#
#-----------------------------------------------------------------------------
# SoC version definition
#------------------------------------------------------------------------------
ifeq ($(_SOC_REV_), 0x00A0)
SOC_REV_STR = Ax
endif

ifeq ($(_SOC_REV_), 0x00A1)
SOC_REV_STR = Ax
endif

ifeq ($(_SOC_REV_), 0x00B0)
SOC_REV_STR = B0
endif

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR += -I$(MRVL_DEF_DIR)/
INCLUDE_DIR += -I$(MRVL_DEF_DIR)/ErrorCode/

#INCLUDE_DIR += -I$(HAL_DIR)/Src/Registers/
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Registers/
INCLUDE_DIR += -I$(HAL_DIR)/MrvlGenLib/
INCLUDE_DIR += -I$(HAL_DIR)/Inc/
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Inc$(SOC_REV_STR)/
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
include $(HAL_DIR)/MrvlGenLib/MrvlGenLib.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Registers/Registers.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Irq/IrqR8.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Clock/Clock.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Cpu/Cpu.mak
ifneq ($(filter $(_CPU_FUNC_), HOST_MAIN EXTRA_MAIN), )
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/Ddr.mak
endif
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Dmac/Dmac.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Fct/Fct.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/I2c/I2c.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Ipcc/Ipcc.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Nvme/Nvme.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Pcie/Pcie.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Spi/Spi.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Taa/Taa.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Timer/Timer.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Mbist/Mbist.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Uart/Uart.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Avs/Avs.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Tsensor/Tsensor.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Pmu/Pmu.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Setm/Setm.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Ela/Ela.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Mcod/Mcod.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Wdt/Wdt.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Apb/Apb.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/AxiMonitor/AxiMonitor.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/PadCtrl/PadCtrl.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Ids/Ids.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/Ehsm.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Sys/Sys.mak
include $(HAL_DIR)/$(SOC_REV_STR)/Src/Efuse/Efuse.mak

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HAL_R8_OBJS     =

HAL_R8_OBJS    += $(HAL_MRVL_LIB_OBJS)
HAL_R8_OBJS    += $(HAL_REG_OBJS)
HAL_R8_OBJS    += $(HAL_IRQ_R8_OBJS)
HAL_R8_OBJS    += $(HAL_CLOCK_OBJS)
HAL_R8_OBJS    += $(HAL_CPU_OBJS)
ifneq ($(filter $(_CPU_FUNC_), HOST_MAIN EXTRA_MAIN), )
HAL_R8_OBJS    += $(HAL_DDR_OBJS)
endif
HAL_R8_OBJS    += $(HAL_DMAC_OBJS)
HAL_R8_OBJS    += $(HAL_FCT_OBJS)
HAL_R8_OBJS    += $(HAL_I2C_OBJS)
HAL_R8_OBJS    += $(HAL_IPCC_OBJS)
HAL_R8_OBJS    += $(HAL_NVME_OBJS)
HAL_R8_OBJS    += $(HAL_PCIE_OBJS)
HAL_R8_OBJS    += $(HAL_SPI_OBJS)
HAL_R8_OBJS    += $(HAL_TAA_OBJS)
HAL_R8_OBJS    += $(HAL_TIMER_OBJS)
HAL_R8_OBJS    += $(HAL_MBIST_OBJS)
HAL_R8_OBJS    += $(HAL_UART_OBJS)
HAL_R8_OBJS    += $(HAL_AVS_OBJS)
#HAL_R8_OBJS   += $(HAL_GPIO_OBJS)
HAL_R8_OBJS    += $(HAL_TSENSOR_OBJS)
HAL_R8_OBJS    += $(HAL_PMU_OBJS)
HAL_R8_OBJS    += $(HAL_SETM_OBJS)
HAL_R8_OBJS    += $(HAL_ELA_OBJS)
HAL_R8_OBJS    += $(HAL_MCOD_OBJS)
HAL_R8_OBJS    += $(HAL_WDT_OBJS)
HAL_R8_OBJS    += $(HAL_APB_OBJS)
HAL_R8_OBJS    += $(HAL_AxiMonitor_OBJS)
HAL_R8_OBJS    += $(HAL_PADCTRL_OBJS)
HAL_R8_OBJS    += $(HAL_CPUIFR8_OBJS)
HAL_R8_OBJS    += $(HAL_IDS_OBJS)
HAL_R8_OBJS    += $(HAL_EHSM_OBJS)
HAL_R8_OBJS    += $(HAL_SYS_OBJS)
HAL_R8_OBJS    += $(HAL_EFUSE_OBJS)
HAL_R8_OBJS    += $(HAL_OBJ_DIR)/$(HAL_DIR)/HalWeak.o
