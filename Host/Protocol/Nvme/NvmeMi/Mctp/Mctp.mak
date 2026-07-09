# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/NvmeMi/Mctp
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/NvmeMi/Mctp/Driver
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/NvmeMi/Mctp/Driver/Smbus
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/NvmeMi/Mctp/Driver/PcieVdm

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------
include Host/Protocol/Nvme/NvmeMi/Mctp/Driver/Smbus/Smbus.mak

ifeq ($(_CLUSTER_), $(CLUSTER_ID_EX))
include Host/Protocol/Nvme/NvmeMi/Mctp/Driver/PcieVdm/PcieVdm.mak
endif

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HOST_MCTP_OBJS =

HOST_MCTP_OBJS     += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeMi/Mctp/Mctp.o
HOST_MCTP_OBJS     += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeMi/Mctp/MctpCmdList.o
HOST_MCTP_OBJS     += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeMi/Mctp/MctpPktList.o
