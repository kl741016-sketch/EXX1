# -----------------------------------------------------------------------------
#
# Copyright (c) 20120 Marvell International Ltd. and its affiliates.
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

INCLUDE_DIR  += -IHal/
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHal/MrvlGenLib/

INCLUDE_DIR  += -IShare/WarmBoot/
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
WARMBOOT_OBJS  =

WARMBOOT_OBJS  += $(OBJ_DIR)/Share/WarmBoot/WarmBootStatistics.o
