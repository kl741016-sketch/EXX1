#-----------------------------------------------------------------------------
#
# Copyright (c) 2020-2022 Marvell. All rights reserved.
# The following file is subject to the limited use license agreement by and
# between Marvell and you, your employer or other entity on behalf of whom
# you act. In the absence of such license agreement the following file is
# subject to Marvell's standard Limited Use License Agreement.
#
#-----------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------

ifeq ($(_LOADER_), SBL)
INCLUDE_DIR += -IMrvlDefinition
INCLUDE_DIR += -IMrvlDefinition/ErrorCode

INCLUDE_DIR += -IShare/Inc
INCLUDE_DIR += -IHost/Protocol/Pcie
# INCLUDE_DIR += -IHost/
else
HOST_INCLUDE_DIR += -IMrvlDefinition
HOST_INCLUDE_DIR += -IMrvlDefinition/ErrorCode

HOST_INCLUDE_DIR += -IShare/Inc
HOST_INCLUDE_DIR += -IHost/Protocol/Pcie
HOST_INCLUDE_DIR += -IHost/
endif
#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HOST_PCIE_OBJS =

ifeq ($(_CLUSTER_), $(CLUSTER_ID_EX))
HOST_PCIE_OBJS += $(OBJ_DIR)/Host/Protocol/Pcie/Pcie.o
HOST_PCIE_OBJS += $(OBJ_DIR)/Host/Protocol/Pcie/PcieIrq.o
HOST_PCIE_OBJS += $(OBJ_DIR)/Host/Protocol/Pcie/PciePhyImage/PciePhyImage$(_SOC_REV_STR_).o
else ifeq ($(_CLUSTER_), $(CLUSTER_ID_HOST))
HOST_PCIE_OBJS += $(OBJ_DIR)/Host/Protocol/Pcie/PciePhy.o
HOST_PCIE_OBJS += $(OBJ_DIR)/Host/Protocol/Pcie/PciePhyImage/PciePhyImage$(_SOC_REV_STR_).o
else ifeq ($(_LOADER_), SBL)
HOST_PCIE_OBJS += $(OBJ_DIR)/Host/Protocol/Pcie/PciePhy.o
HOST_PCIE_OBJS += $(OBJ_DIR)/Host/Protocol/Pcie/PciePhyImage/PciePhyImage$(_SOC_REV_STR_).o
endif
