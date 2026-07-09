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
INCLUDE_DIR  += -IShare/State/

INCLUDE_DIR  += -IHal/
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHal/MrvlGenLib/

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
STATE_OBJS      =

STATE_OBJS      += $(OBJ_DIR)/Share/State/State.o
