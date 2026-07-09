# -----------------------------------------------------------------------------
#
# Copyright (c) 2021 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IHal/
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHal/MrvlGenLib/
INCLUDE_DIR  += -IHost/Protocol/Nvme/NvmeMi/Mctp/Driver
INCLUDE_DIR  += -IHost/Protocol/Nvme/NvmeMi/Mctp/Driver/Smbus

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
HOST_MCTP_SMBUS_OBJS  =

HOST_MCTP_SMBUS_OBJS  += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeMi/Mctp/Driver/Smbus/Smbus.o
HOST_MCTP_SMBUS_OBJS  += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeMi/Mctp/Driver/Smbus/MctpSmbus.o

