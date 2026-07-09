# -----------------------------------------------------------------------------
#
# Copyright (c) 2016 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Clock

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HAL_CLOCK_OBJS  =

ifeq ($(_TARGET_SETTINGS_), FPGA_REF)
HAL_CLOCK_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Clock/HalClock_FPGA.o
else
HAL_CLOCK_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Clock/HalClock.o
endif

