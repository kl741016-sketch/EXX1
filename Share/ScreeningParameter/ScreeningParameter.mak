# -----------------------------------------------------------------------------
#
# Copyright (c) 2016-2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IShare/ScreeningParameter/

DATA_INCLUDE_DIR  += -IShare/DeviceProperty/
DATA_INCLUDE_DIR  += -IShare/Mst/

ifeq ($(_CPU_FUNC_), LUT_MAIN)
    ifeq ($(_FW_TYPE_), FW_AGING)
    DATA_INCLUDE_DIR  += -ILut/Aging
    endif
endif
#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
SP_OBJS       =

SP_OBJS      += $(OBJ_DIR)/Share/DeviceProperty/DeviceProperty.o
SP_OBJS      += $(OBJ_DIR)/Share/ScreeningParameter/ScreeningParameter.o
SP_OBJS      += $(OBJ_DIR)/Share/Mst/MstTool.o
ifeq ($(_CPU_FUNC_), LUT_MAIN)
    ifeq ($(_FW_TYPE_), FW_AGING)
    SP_OBJS   += $(LUT_AGING_OBJS)
    endif
endif
