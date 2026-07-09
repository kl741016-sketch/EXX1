# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/NvmeMi
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/NvmeMi/Mctp
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/NvmeMi/Mctp/Driver
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/Cmd/Admin
HOST_INCLUDE_DIR += -IHost
HOST_INCLUDE_DIR += -IShare/IdlePowerDown
HOST_INCLUDE_DIR += -IShare/Svc

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------
include Host/Protocol/Nvme/NvmeMi/Mctp/Mctp.mak
include Share/IdlePowerDown/IdlePowerDown.mak

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HOST_NVMEMI_OBJS      =

HOST_NVMEMI_OBJS     += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeMi/NvmeMi.o
ifeq ($(_CPU_FUNC_), EXTRA_MAIN)
HOST_NVMEMI_OBJS     += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeMi/NvmeMiError.o
HOST_NVMEMI_OBJS     += $(OBJ_DIR)/Host/Common/NvmeIrq.o
# HOST_NVMEMI_OBJS     += &(OBJ_DIR)/Share/IdlePowerDown/IdlePowerDown.o
endif
