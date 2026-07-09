# -----------------------------------------------------------------------------
#
# Copyright (c) 2016-2018 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
MEDIA_INCLUDE_DIR  += -IMedia/
MEDIA_INCLUDE_DIR  += -IMedia/Nand
MEDIA_INCLUDE_DIR  += -IMedia/Nand/Tsb
MEDIA_INCLUDE_DIR  += -IMedia/Nand/Micron
MEDIA_INCLUDE_DIR  += -IMedia/Fcl
MEDIA_INCLUDE_DIR  += -IMedia/Fcl/FclLib
MEDIA_INCLUDE_DIR  += -IHal/Inc/
MEDIA_INCLUDE_DIR  += -IHal/Src/Pmu

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
# Load from sflash
# ifeq ($(_CORE_),0)
# -include Media/Fcl/FclLib/FclLibLdpc/Gen5Scheduler/FclLibLdpcGen5.mak
# endif

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
MEDIA_FCL_OBJS   =

MEDIA_FCL_OBJS  += $(OBJ_DIR)/Media/Fcl/FclMgr.o

ifeq ($(_CORE_), 0)
MEDIA_FCL_OBJS  += $(OBJ_DIR)/Media/Fcl/FclLib/FclLibMs/$(_NAND_VENDOR_)/MS_$(_NAND_).o
MEDIA_FCL_OBJS  += $(OBJ_DIR)/Media/Fcl/FclLib/FclLibFctOneTimeInit.o
# MEDIA_FCL_OBJS  += $(MDL_LDPC_GEN5_OBJS)
endif

MEDIA_FCL_OBJS  += $(OBJ_DIR)/Media/Fcl/FclLib/FclLibFctInit.o
MEDIA_FCL_OBJS  += $(OBJ_DIR)/Media/Fcl/FclLib/FclLibDsm.o
MEDIA_FCL_OBJS  += $(OBJ_DIR)/Media/Fcl/FclLib/FclLibFlc.o
MEDIA_FCL_OBJS  += $(OBJ_DIR)/Media/Fcl/FclLib/FclLibNfid.o

$(MEDIA_FCL_OBJS)   : INCLUDE_DIR += $(MEDIA_INCLUDE_DIR)
