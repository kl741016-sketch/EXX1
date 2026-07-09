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

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HOST_ADMIN_OBJS =

HOST_ADMIN_OBJS += $(OBJ_DIR)/Host/Admin/HostAdminVar.o
HOST_ADMIN_OBJS += $(OBJ_DIR)/Host/Admin/AdminMon.o
HOST_ADMIN_OBJS += $(OBJ_DIR)/Host/Admin/AdminReq.o