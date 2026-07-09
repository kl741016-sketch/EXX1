# -----------------------------------------------------------------------------
#
# Copyright (c) 2016 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HAL_DDR_OBJS  =

HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/HalDram.o
HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/HalPae.o
#HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/HalDdrDll.o
#HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/HalSdp.o

HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/HalDramCaTraining.o
HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/HalDramWriteLeveling.o
HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/HalDramDqcSweep.o
HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/HalDramVrefDllSweep.o
HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/HalDramVrefDqcSweep.o
HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/HalDramTrainTest.o

ifeq ($(_BOARD_TYPE_), PS1)
    HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/U2_T_DDR4_3200_PS1_x64.o
else ifeq ($(_BOARD_TYPE_), PS2)
    HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/U2_T_DDR4_3200_PS2_x64.o
else ifeq ($(_BOARD_TYPE_), PD1)
    HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/U2_T_DDR4_3200_PD1_x64.o
else
    HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/U2_T_DDR4_3200_PD2_x64.o
endif    