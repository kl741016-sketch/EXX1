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

