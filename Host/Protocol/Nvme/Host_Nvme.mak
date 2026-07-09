# -----------------------------------------------------------------------------
#
# Copyright (c) 2016 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
HOST_INCLUDE_DIR += -IHost
HOST_INCLUDE_DIR += -IHost/Protocol/Pcie
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/Cmd
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/NvmeMi

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------
include Host/Protocol/Nvme/Cmd/Nvme_Cmd.mak         # Build Host Commands

ifeq ($(_CLUSTER_), $(CLUSTER_ID_EX))
include Host/Protocol/Nvme/NvmeMi/NvmeMi.mak    # Build Host Commands
endif

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HOST_NVME_OBJS      =

HOST_NVME_OBJS     += $(HOST_NVME_CMD_OBJS)

ifeq ($(_CLUSTER_), $(CLUSTER_ID_EX))
HOST_NVME_OBJS     += $(HOST_NVMEMI_OBJS)
endif

ifneq (,$(filter $(_CLUSTER_), $(CLUSTER_ID_EX)))
HOST_NVME_OBJS     += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeError.o
HOST_NVME_OBJS     += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeReset.o
HOST_NVME_OBJS     += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeSubsystem.o
endif
