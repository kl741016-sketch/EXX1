# -----------------------------------------------------------------------------
#
# Copyright (c) 2016 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IShare/Kernel/

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
KERNEL_OBJS  =

KERNEL_OBJS += $(OBJ_DIR)/Share/Kernel/Kernel.o
KERNEL_OBJS += $(OBJ_DIR)/Share/Kernel/KernelIdleTask.o
KERNEL_OBJS += $(OBJ_DIR)/Share/Kernel/KernelEvent.o
KERNEL_OBJS += $(OBJ_DIR)/Share/Kernel/KernelMutex.o
KERNEL_OBJS += $(OBJ_DIR)/Share/Kernel/KernelSemaphore.o
KERNEL_OBJS += $(OBJ_DIR)/Share/Kernel/KernelDlQueue.o
