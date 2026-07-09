# -----------------------------------------------------------------------------
#
# Copyright (c) 2016 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IShare/Lib/
INCLUDE_DIR  += -IShare/Uart/
INCLUDE_DIR  += -IShare/Debug/
INCLUDE_DIR  += -IShare/Cpu/

INCLUDE_DIR  += -IShare/Inc/
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHost/Ipc/
INCLUDE_DIR  += -IHost/Protocol/
INCLUDE_DIR  += -IHal/MrvlGenLib/
INCLUDE_DIR  += -IMedia/Ipc/
INCLUDE_DIR  += -IEngine/Fio/
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
DEBUG_OBJS  =

DEBUG_OBJS += $(OBJ_DIR)/Share/Debug/Debug.o
DEBUG_OBJS += $(OBJ_DIR)/Share/Debug/DebugException.o
ifeq ($(_CLUSTER_), $(CLUSTER_ID_EX))
DEBUG_OBJS += $(OBJ_DIR)/Share/Debug/DebugExceptionM7.o
endif
