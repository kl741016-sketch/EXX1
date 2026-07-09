# -----------------------------------------------------------------------------
#
# Copyright (c) 2016 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Spi

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HAL_SPI_OBJS  =

ifeq ($(CPU_TYPE), M7)
HAL_CPU_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Spi/HalSflashM7.o
else
HAL_CPU_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Spi/HalSflashR8.o
endif
