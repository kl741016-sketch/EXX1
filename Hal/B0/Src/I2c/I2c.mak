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
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/I2c

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HAL_I2C_OBJS  =

HAL_I2C_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/I2c/HalI2c.o
HAL_I2C_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/I2c/HalTMP112.o
