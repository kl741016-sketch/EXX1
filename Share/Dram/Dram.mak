# -----------------------------------------------------------------------------
#
# Copyright (c) 2016-2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IShare/Timer/
INCLUDE_DIR  += -IShare/Debug/
INCLUDE_DIR  += -IShare/Dram/Marvell
#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
DRAM_OBJS       =

ifeq ($(_TARGET_SETTINGS_), FPGA_REF)
DRAM_OBJS      += $(OBJ_DIR)/Share/Dram/Dram_FPGA.o
else
DRAM_OBJS      += $(OBJ_DIR)/Share/Dram/Dram.o
DRAM_OBJS      += $(OBJ_DIR)/Share/Dram/DramEccTraining.o
endif
DRAM_OBJS      += $(OBJ_DIR)/Share/Dram/DramTest.o
