# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------
EXTRA_INCLUDE_DIR  += -IShare/Inc
EXTRA_INCLUDE_DIR  += -IShare/InterProcess
EXTRA_INCLUDE_DIR  += -IShare/Tcg

EXTRA_INCLUDE_DIR  += -IHal
EXTRA_INCLUDE_DIR  += -IHal/Inc
EXTRA_INCLUDE_DIR  += -IHal/MrvlGenLib

EXTRA_INCLUDE_DIR  += -IExtra/Ipc
EXTRA_INCLUDE_DIR  += -IExtra/

EXTRA_INCLUDE_DIR  += -IHost/Protocol/Nvme/NvmeMi
EXTRA_INCLUDE_DIR  += -IHost/DataEncryption

EXTRA_INCLUDE_DIR  += -IShare/TraceLog
EXTRA_INCLUDE_DIR  += -IShare/Fde
EXTRA_INCLUDE_DIR  += -IShare/Gpio
#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
include Extra/Ipc/ExtraIpc.mak  # IPC queue allocate and configure interfaces
include Host/Protocol/Nvme/NvmeMi/NvmeMi.mak
include Host/DataEncryption/DataEncryption.mak
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
EXTRA_OBJS    =
EXTRA_OBJS    += $(OBJ_DIR)/Extra/ExtraMain.o
EXTRA_OBJS    += $(OBJ_DIR)/Extra/ExtraMon.o
EXTRA_OBJS    += $(EXTRA_IPC_OBJS)

EXTRA_OBJS    += $(HOST_NVMEMI_OBJS)
EXTRA_OBJS    += $(HOST_MCTP_OBJS)
EXTRA_OBJS    += $(HOST_MCTP_SMBUS_OBJS)
EXTRA_OBJS    += $(HOST_MCTP_PCIE_VDM_OBJS)
EXTRA_OBJS    += $(HOST_DATAENCRYPTION_OBJS)
