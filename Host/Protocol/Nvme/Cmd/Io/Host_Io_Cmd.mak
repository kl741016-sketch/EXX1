# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/Cmd
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/Cmd/Io

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HOST_NVME_IO_OBJS = 

#HOST_NVME_IO_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Io/NvmeCompare.o
HOST_NVME_IO_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Io/NvmeDatasetManagement.o
HOST_NVME_IO_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Io/NvmeFlush.o
HOST_NVME_IO_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Io/NvmeRead.o
#HOST_NVME_IO_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Io/NvmeReservation.o
HOST_NVME_IO_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Io/NvmeWrite.o
HOST_NVME_IO_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Io/NvmeWriteUncorrectable.o
HOST_NVME_IO_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Io/NvmeWriteZeroes.o
HOST_NVME_IO_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Io/NvmeVerify.o
