# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
HOST_INCLUDE_DIR += -IHost
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/Cmd
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/Cmd/Admin
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/Cmd/Io

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------
ifeq ($(_CLUSTER_), $(CLUSTER_ID_EX))
include Host/Protocol/Nvme/Cmd/Admin/Host_Admin_Cmd.mak    # Build Host Command Admin Command
else
include Host/Protocol/Nvme/Cmd/Io/Host_Io_Cmd.mak       # Build Host Command IO Command
endif

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HOST_NVME_CMD_OBJS      =

HOST_NVME_CMD_OBJS     += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/NvmeCmds.o

ifeq ($(_CLUSTER_), $(CLUSTER_ID_EX))
HOST_NVME_CMD_OBJS     += $(HOST_NVME_ADMIN_OBJS)
HOST_NVME_CMD_OBJS     += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/NvmeAdminCmds.o
HOST_NVME_CMD_OBJS     += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/NvmeAdminDataTransfer.o
else
HOST_NVME_CMD_OBJS     += $(HOST_NVME_IO_OBJS)
HOST_NVME_CMD_OBJS     += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/NvmeIoCmds.o
endif
