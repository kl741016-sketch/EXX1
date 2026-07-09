# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
HOST_INCLUDE_DIR  = -IMrvlDefinition
HOST_INCLUDE_DIR += -IMrvlDefinition/ErrorCode

HOST_INCLUDE_DIR += -IShare/Inc
HOST_INCLUDE_DIR += -IShare/InterProcess
HOST_INCLUDE_DIR += -IShare/Firmware
HOST_INCLUDE_DIR += -IShare/SysInfo
HOST_INCLUDE_DIR += -IShare/Ecc
HOST_INCLUDE_DIR += -IShare/Loader  # reboot

HOST_INCLUDE_DIR += -IHost
HOST_INCLUDE_DIR += -IHost/Protocol
HOST_INCLUDE_DIR += -IHost/Protocol/Pcie
HOST_INCLUDE_DIR += -IHost/Protocol/Nvme
HOST_INCLUDE_DIR += -IHost/Dc
HOST_INCLUDE_DIR += -IHost/Lib
HOST_INCLUDE_DIR += -IHost/Common
HOST_INCLUDE_DIR += -IHost/Admin
HOST_INCLUDE_DIR += -ITest/Nvme
HOST_INCLUDE_DIR += -IHal
HOST_INCLUDE_DIR += -IHal/Inc
HOST_INCLUDE_DIR += -IHal/MrvlGenLib

HOST_INCLUDE_DIR += -IShare/TraceLog
#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
ifneq ($(_HOST_), HOST_NONE)
include $(HAL_DIR)/Hal_R8.mak                               # Build Host hardware abstraction layer component
endif

include Host/Common/Host_Common.mak                         # Build upper layer common interfaces
include Host/Ipc/HostIpc.mak                                # IPC queue allocate and configure interfaces
include Host/HostCmd/HostCmd.mak

ifneq (,$(filter $(_CLUSTER_), $(CLUSTER_ID_EX)))           # Build Host Admin Commands Processor
    include Host/Protocol/Pcie/Host_Pcie.mak                # Build PCIe
    include Host/Protocol/Nvme/Host_Nvme.mak
    include Host/Admin/Host_Admin_Var.mak
else ifneq (,$(filter $(_CLUSTER_), $(CLUSTER_ID_HOST)))    # Build Host IO Commands Processors
    include Share/Loader/Loader.mak  # reboot

    ifneq ($(_HOST_CORES_), 1)
        ifneq (,$(filter $(_CORE_),0))
            include Host/Protocol/Pcie/Host_Pcie.mak
            include Host/Protocol/Nvme/Host_Nvme.mak    # Build Host Commands
            include Host/Protocol/Host_DC_L1.mak        # Build Host Despatch Core L1
            include Share/Cache/Cache.mak               # Build Cache

        endif

        ifeq ($(_CORE_), 1)
            include Host/Protocol/Host_DC_L1.mak        # Build Host Despatch Core L1
        endif
    else
        include Host/Protocol/Pcie/Host_Pcie.mak
        include Host/Protocol/Nvme/Host_Nvme.mak    # Build Host Commands
        include Host/Protocol/Host_DC_L1.mak        # Build Host Despatch Core L1
        include Share/Cache/Cache.mak               # Build Cache
    endif
endif

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HOST_OBJS   =

HOST_OBJS  += $(HOST_NVME_OBJS)
HOST_OBJS  += $(HOST_COMMON_OBJS)
HOST_OBJS  += $(HOST_IPC_OBJS)

ifneq (,$(filter $(_CLUSTER_), $(CLUSTER_ID_EX)))         # Admin Command processor
    HOST_OBJS += $(OBJ_DIR)/Host/AdminMain.o
    HOST_OBJS += $(HOST_PCIE_OBJS)
    HOST_OBJS += $(HOST_ADMIN_OBJS)
    HOST_OBJS += $(OBJ_DIR)/Test/Nvme/TestNvme.o
endif

ifneq (,$(filter $(_CLUSTER_), $(CLUSTER_ID_HOST)))       # Main FE processors
    ifeq ($(_CPU_FUNC_), HOST_MAIN)
    HOST_OBJS  += $(OBJ_DIR)/Host/HostMain.o
    else
    HOST_OBJS  += $(OBJ_DIR)/Host/DataMain.o
    HOST_OBJS  += $(OBJ_DIR)/Host/DataMon.o
    endif
    HOST_OBJS  += $(HOST_CMD_OBJS)
    HOST_OBJS  += $(HOST_PCIE_OBJS)
    HOST_OBJS  += $(HOST_MDL_OBJS)
    HOST_OBJS  += $(LOADER_OBJS)    # reboot

    ifneq ($(_HOST_CORES_),1)
        ifneq (,$(filter $(_CORE_),0))
            HOST_OBJS  += $(HOST_DC_L1_OBJS)
            HOST_OBJS  += $(CACHE_OBJS)
        endif
        ifneq (,$(filter $(_CORE_),1))
            HOST_OBJS  += $(HOST_DC_L1_OBJS)
        endif
        ifneq (,$(filter $(_CORE_),3))
            HOST_OBJS  += $(HOST_CC_OBJS)
        endif
    else

        HOST_OBJS  += $(HOST_DC_L1_OBJS)
        HOST_OBJS  += $(CACHE_OBJS)

        # HOST_OBJS  += $(HOST_DC_L2_OBJS)
        # HOST_OBJS  += $(HOST_CC_OBJS)
    endif
endif


HOST_OBJS += $(OBJ_DIR)/Host/FeWeak.o
