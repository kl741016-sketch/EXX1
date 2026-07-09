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
HOST_INCLUDE_DIR += -IShare/Cache

HOST_INCLUDE_DIR += -IHost/Protocol/Nvme
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/Cmd
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme/Cmd/Admin

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HOST_NVME_ADMIN_OBJS   =

HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeAbort.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeAsynchronousEventRequest.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeCreateIoCompletionQueue.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeCreateIoSubmissionQueue.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeDeleteIoCompletionQueue.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeDeleteIoSubmissionQueue.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeDeviceSelfTest.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeDirective.o

HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeFirmware.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeFormat.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeGetFeatures.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeGetLogPage.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeGetLbaStatus.o

HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeIdentify.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeNamespaceManagement.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeNamespaceAttachment.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeSanitize.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeSecurity.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeSetFeatures.o

HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmePmCommands.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeVendorUnique.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeVirtualization.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NamingRule.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeMiSend.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeMiReceive.o
#HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeHmb.o
#HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/VscNandCharAdmin.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeSRSVendorCmd.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeSrsHostIF.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/Telemetry.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeRecovery.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmeLatencyMon.o
HOST_NVME_ADMIN_OBJS += $(OBJ_DIR)/Host/Protocol/Nvme/Cmd/Admin/NvmePcieEye.o

