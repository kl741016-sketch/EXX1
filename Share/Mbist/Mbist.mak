# -----------------------------------------------------------------------------
#
# Copyright (c) 2016-2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
MBIST_OBJS       =
MBIST_OBJS      += $(OBJ_DIR)/Share/Mbist/MbistUnitOp2Ddr.o
MBIST_OBJS      += $(OBJ_DIR)/Share/Mbist/MbistNvme.o
MBIST_OBJS      += $(OBJ_DIR)/Share/Mbist/MbistMaes.o
MBIST_OBJS      += $(OBJ_DIR)/Share/Mbist/MbistUnitOp1.o
MBIST_OBJS      += $(OBJ_DIR)/Share/Mbist/MbistCluster0.o
MBIST_OBJS      += $(OBJ_DIR)/Share/Mbist/MbistCluster1.o
MBIST_OBJS      += $(OBJ_DIR)/Share/Mbist/MbistEcu.o
MBIST_OBJS      += $(OBJ_DIR)/Share/Mbist/MbistFct.o
MBIST_OBJS      += $(OBJ_DIR)/Share/Mbist/MbistNfid0To7.o
MBIST_OBJS      += $(OBJ_DIR)/Share/Mbist/MbistNfid8To15.o
MBIST_OBJS      += $(OBJ_DIR)/Share/Mbist/MbistPciex2.o
MBIST_OBJS      += $(OBJ_DIR)/Share/Mbist/MbistPciex4.o
MBIST_OBJS      += $(OBJ_DIR)/Share/Mbist/Mbist.o

