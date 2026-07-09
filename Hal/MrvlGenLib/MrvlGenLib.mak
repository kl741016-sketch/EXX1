# -----------------------------------------------------------------------------
#
# Copyright (c) 2016-2020 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR += -I$(MRVL_DEF_DIR)/
INCLUDE_DIR += -I$(MRVL_DEF_DIR)/ErrorCode/

INCLUDE_DIR += -I$(HAL_DIR)/MrvlGenLib/

INCLUDE_DIR += -I$(HAL_DIR)/Inc/
INCLUDE_DIR += -I$(HAL_DIR)/Src/
INCLUDE_DIR += -I$(HAL_DIR)/Src/Registers/

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HAL_MRVL_LIB_OBJS     =

HAL_MRVL_LIB_OBJS    += $(HAL_OBJ_DIR)/$(HAL_DIR)/MrvlGenLib/MrvlGen.o

