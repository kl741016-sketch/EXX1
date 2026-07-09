# -----------------------------------------------------------------------------
#
# Copyright (c) 2020 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode

INCLUDE_DIR  += -IShare
INCLUDE_DIR  += -IShare/Inc

INCLUDE_DIR  += -IHal
INCLUDE_DIR  += -IHal/Inc
INCLUDE_DIR  += -IHal/MrvlGenLib

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
CLOCK_OBJS      =

CLOCK_OBJS      += $(OBJ_DIR)/Share/Clock/Clock.o

