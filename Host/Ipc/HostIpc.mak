# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
HOST_INCLUDE_DIR += -IHost/Ipc/
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HOST_IPC_OBJS   =

ifneq (,$(filter $(_CLUSTER_), $(CLUSTER_ID_EX)))       # Admin Command processor
    HOST_IPC_OBJS += $(OBJ_DIR)/Host/Ipc/AdminProcessorIpc.o
endif

ifneq (,$(filter $(_CLUSTER_), $(CLUSTER_ID_HOST)))     # Main FE processors
    HOST_IPC_OBJS  += $(OBJ_DIR)/Host/Ipc/HostIpc.o
ifneq (,$(filter $(_CORE_),0 1))
    HOST_IPC_OBJS  += $(OBJ_DIR)/Host/Ipc/ProtocolProcessorIpc.o
endif
endif
