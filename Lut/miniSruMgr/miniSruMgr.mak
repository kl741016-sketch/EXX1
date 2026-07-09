# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------
LUT_INCLUDE_DIR  += -ILut/
LUT_INCLUDE_DIR  += -IBuffer/ruMgr

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
MINISRU_OBJS   =
MINISRU_OBJS  += $(OBJ_DIR)/Lut/miniSruMgr/miniReclainUnitManager.o
# RU_OBJS  += $(OBJ_DIR)/Buffer/ruMgr/reclainUnitManager.o
