# -----------------------------------------------------------------------------
#
# Copyright (c) 2016-2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------

INCLUDE_DIR  += -IMrvlDefinition/
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode/
INCLUDE_DIR  += -IShare/
INCLUDE_DIR  += -IShare/Inc/
INCLUDE_DIR  += -IShare/Cache/
INCLUDE_DIR  += -IShare/SharedVars/
INCLUDE_DIR  += -IHal/
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHal/MrvlGenLib/
#INCLUDE_DIR  += -IShare/SysInfo
#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
UNC_OBJS =

UNC_OBJS += $(OBJ_DIR)/Share/UncTable/UncTable.o
