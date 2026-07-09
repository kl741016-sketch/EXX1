# -----------------------------------------------------------------------------
#
# Copyright (c) 2022 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IHal/
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHal/MrvlGenLib/
INCLUDE_DIR  += -IHost/Protocol/Nvme/NvmeMi/Mctp
INCLUDE_DIR  += -IHost/Protocol/Nvme/NvmeMi/Mctp/Driver
INCLUDE_DIR  += -IHost/Protocol/Nvme/NvmeMi/Mctp/Driver/PcieVdm

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
HOST_MCTP_PCIE_VDM_OBJS  =

HOST_MCTP_PCIE_VDM_OBJS  += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeMi/Mctp/Driver/PcieVdm/PcieVdm.o
HOST_MCTP_PCIE_VDM_OBJS  += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeMi/Mctp/Driver/PcieVdm/PcieVdmIrq.o
HOST_MCTP_PCIE_VDM_OBJS  += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeMi/Mctp/Driver/PcieVdm/PcieVdmError.o
HOST_MCTP_PCIE_VDM_OBJS  += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeMi/Mctp/Driver/PcieVdm/MctpPcieVdm.o
HOST_MCTP_PCIE_VDM_OBJS  += $(OBJ_DIR)/Host/Protocol/Nvme/NvmeMi/Mctp/Driver/PcieVdm/MctpPcieVdmError.o
