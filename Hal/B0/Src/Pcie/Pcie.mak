#-----------------------------------------------------------------------------
#
# Copyright (c) 2020-2022 Marvell. All rights reserved.
# The following file is subject to the limited use license agreement by and
# between Marvell and you, your employer or other entity on behalf of whom
# you act. In the absence of such license agreement the following file is
# subject to Marvell's standard Limited Use License Agreement.
#
#-----------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Pcie

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HAL_PCIE_OBJS  =

HAL_PCIE_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Pcie/HalPcieIrq.o

ifeq ($(_TARGET_SETTINGS_), FPGA_REF)
HAL_PCIE_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Pcie/HalPciePhy_FPGA.o
ifneq ($(filter 0x00A1 0x00B0, $(_SOC_REV_)),)
HAL_PCIE_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Pcie/HalPcieLink.o
else ifeq ($(_SOC_REV_),0x00A0)
HAL_PCIE_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Pcie/HalPcieLink_FPGA.o
endif
else
HAL_PCIE_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Pcie/HalPciePhy.o
HAL_PCIE_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Pcie/HalPcieLink.o
endif

HAL_PCIE_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Pcie/HalPcieDump.o
