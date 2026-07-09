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
HOST_INCLUDE_DIR += -IHost/Common
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/Cmd
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/Cmd/Admin
HOST_INCLUDE_DIR += -IShare/Cache

HOST_INCLUDE_DIR += -IHal/
HOST_INCLUDE_DIR += -IHal/Inc/
HOST_INCLUDE_DIR += -IHal/MrvlGenLib/
#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
ifneq ($(_HOST_), HOST_NONE)
include $(HAL_DIR)/Hal_R8.mak   # Build Host hardware abstraction layer component
endif
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HOST_COMMON_OBJS =

HOST_COMMON_OBJS += $(OBJ_DIR)/Host/Common/NvmeIrq.o

#ifneq (,$(filter $(_CORE_),0))
HOST_COMMON_OBJS += $(OBJ_DIR)/Host/Common/NvmeFetchCmd.o
#endif

HOST_COMMON_OBJS += $(OBJ_DIR)/Host/Common/NvmeFwia.o

ifneq ($(_HOST_CORES_), 1)
ifneq (,$(filter $(_CORE_),0 1))
HOST_COMMON_OBJS += $(OBJ_DIR)/Host/Common/NvmeMrq.o
endif
else
HOST_COMMON_OBJS += $(OBJ_DIR)/Host/Common/NvmeMrq.o
endif
