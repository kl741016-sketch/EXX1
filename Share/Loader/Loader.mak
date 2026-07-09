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

INCLUDE_DIR  += -I$(HAL_DIR)/Inc/
# INCLUDE_DIR  += -ISBL/Src/
INCLUDE_DIR  += -IShare/Inc/
INCLUDE_DIR  += -IShare/SysInfo/

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
LOADER_OBJS       =
LOADER_OBJS      += $(OBJ_DIR)/Share/Loader/LoaderFirmwareImage.o

ifneq ($(_LOADER_),)
LOADER_OBJS      += $(OBJ_DIR)/Share/Loader/LoaderMonitor.o
endif
