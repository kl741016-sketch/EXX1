# -----------------------------------------------------------------------------
#
# Copyright (c) 2016-2018 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode

INCLUDE_DIR  += -IBuild
INCLUDE_DIR  += -IShare/Debug
INCLUDE_DIR  += -IShare/Inc
INCLUDE_DIR  += -IShare/Kernel
INCLUDE_DIR  += -IShare/Lib
INCLUDE_DIR  += -IShare/FirmwareUtilities

INCLUDE_DIR  += -I$(HAL_DIR)/Common
INCLUDE_DIR  += -I$(HAL_DIR)/Common/Include

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
DEBUG_OBJS  =

DEBUG_OBJS += $(OBJ_DIR)/Share/Debug/Debug.o
DEBUG_OBJS += $(OBJ_DIR)/Share/Debug/DebugException.o
