# -----------------------------------------------------------------------------
#
# Copyright (c) 2016-2018 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR += -I$(HAL_DIR)/MrvlGenLib/Ldpc/Gen5Itr

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
MDL_LDPC_GEN5_OBJS   =

ifneq ($(_LDPC_SCHEDULER0_),)
ifneq ($(_LDPC_SCHEDULER0_), NONE)
MDL_LDPC_GEN5_OBJS  += $(OBJ_DIR)/Media/Fcl/FclLib/FclLibLdpc/Gen5Scheduler/$(_LDPC_SCHEDULER0_).o
endif
endif
ifneq ($(_LDPC_SCHEDULER1_),)
ifneq ($(_LDPC_SCHEDULER1_), NONE)
MDL_LDPC_GEN5_OBJS  += $(OBJ_DIR)/Media/Fcl/FclLib/FclLibLdpc/Gen5Scheduler/$(_LDPC_SCHEDULER1_).o
endif
endif
ifneq ($(_LDPC_SCHEDULER2_),)
ifneq ($(_LDPC_SCHEDULER2_), NONE)
MDL_LDPC_GEN5_OBJS  += $(OBJ_DIR)/Media/Fcl/FclLib/FclLibLdpc/Gen5Scheduler/$(_LDPC_SCHEDULER2_).o
endif
endif
ifneq ($(_LDPC_SCHEDULER3_),)
ifneq ($(_LDPC_SCHEDULER3_), NONE)
MDL_LDPC_GEN5_OBJS  += $(OBJ_DIR)/Media/Fcl/FclLib/FclLibLdpc/Gen5Scheduler/$(_LDPC_SCHEDULER3_).o
endif
endif
