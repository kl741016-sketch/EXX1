# -----------------------------------------------------------------------------
#
# Copyright (c) 2016 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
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
