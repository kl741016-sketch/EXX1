# -----------------------------------------------------------------------------
#
# Copyright (c) 2016-2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode

INCLUDE_DIR  += -IShare/Inc
INCLUDE_DIR  += -IShare/Lib

INCLUDE_DIR  += -I$(HAL_DIR)/Inc
INCLUDE_DIR  += -I$(HAL_DIR)/MrvlGenLib

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
LIB_OBJS  =

LIB_OBJS += $(OBJ_DIR)/Share/Lib/MemAlloc.o
LIB_OBJS += $(OBJ_DIR)/Share/Lib/MemAllocAo.o
LIB_OBJS += $(OBJ_DIR)/Share/Lib/MemAllocVs.o
LIB_OBJS += $(OBJ_DIR)/Share/Lib/MemIo.o
LIB_OBJS += $(OBJ_DIR)/Share/Lib/CirBuf.o
LIB_OBJS += $(OBJ_DIR)/Share/Lib/BitArray.o
LIB_OBJS += $(OBJ_DIR)/Share/Lib/Mathematics.o
LIB_OBJS += $(OBJ_DIR)/Share/Lib/LinkList.o
LIB_OBJS += $(OBJ_DIR)/Share/Lib/CharIo.o
LIB_OBJS += $(OBJ_DIR)/Share/Lib/DeviceDataFormat.o
LIB_OBJS += $(OBJ_DIR)/Share/Lib/tar.o
