# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------
BUFF_INCLUDE_DIR  += -IBuffer/
BUFF_INCLUDE_DIR  += -IBuffer/ruMgr/
BUFF_INCLUDE_DIR  += -IBuffer/Ipc/
BUFF_INCLUDE_DIR  += -IBuffer/BufferMsg/
BUFF_INCLUDE_DIR  += -IShare/Ftl/Ftl.h
BUFF_INCLUDE_DIR  += -IBuffer/RMWrite
#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
PLMT_OBJS   =
PLMT_OBJS  += $(OBJ_DIR)/Buffer/PlmtCtrl/PlacementCtrl.o
