# -----------------------------------------------------------------------------
#
# Copyright (c) 2020-2022 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Registers/

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HAL_REG_OBJS  =

ifeq ($(CPU_TYPE), M7)
HAL_REG_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Registers/RegistersM7.o
else
HAL_REG_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Registers/RegistersR8.o
endif
