# -----------------------------------------------------------------------------
#
# Copyright (c) 2016-2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
HOST_INCLUDE_DIR += -IMrvlDefinition
HOST_INCLUDE_DIR += -IMrvlDefinition/ErrorCode

HOST_INCLUDE_DIR += -IShare/Inc
HOST_INCLUDE_DIR += -IHost/Protocol/Pcie
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme
HOST_INCLUDE_DIR += -IHost/Lib

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
include Host/Protocol/Nvme/Host_Nvme.mak     # Build NVMe

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HOST_DC_L1_OBJS =

HOST_DC_L1_OBJS += $(OBJ_DIR)/Host/Protocol/HostSubmitCmd.o

HOST_DC_L1_OBJS += $(OBJ_DIR)/Host/Protocol/HostProtocol.o
ifeq ($(_CPU_FUNC_), DATA_MAIN)
$(info $(HOST_DC_L1_OBJS))
endif
