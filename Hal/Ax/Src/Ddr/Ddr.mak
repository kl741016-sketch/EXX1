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

ifeq ($(_GENERATION_), VAIL_E1L)
    HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/E1L_DDR4_2000_x64.o
else
    ifeq ($(_DRAM_TYPE_), DRAM_DDR4)
        ifeq ($(_DRAM_SIZE_), 16384)
            HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/U2_DDR4_3200_16G_x64.o
        else
            #HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/E1L_DDR4_2400_x64.o
            # HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/U2_DDR4_3200_x64.o
            HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/U2_DDR4_3200_16G_x64.o
        endif
    else
    HAL_DDR_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ddr/EVB_LPDDR4x_2400_x64.o
    endif
endif
