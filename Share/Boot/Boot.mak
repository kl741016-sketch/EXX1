# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode

INCLUDE_DIR += -IShare/Boot
INCLUDE_DIR += -IShare/Inc

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------
ifneq (,$(filter $(_CLUSTER_),0))
    -include Share/Boot/Cluster0/Cluster0.mak
endif
ifneq (,$(filter $(_CLUSTER_),1))
    -include Share/Boot/Cluster1/Cluster1.mak
endif
ifneq (,$(filter $(_CLUSTER_),2))
    -include Share/Boot/Cluster2/Cluster2.mak
endif

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
BOOT_OBJS    =

BOOT_OBJS   += $(OBJ_DIR)/Share/Boot/Retarget.o
ifneq (,$(filter $(_CLUSTER_), 2))
     BOOT_OBJS   += $(CLUSTER2_OBJS)
else
    ifneq (,$(filter $(_CLUSTER_), 0))
        BOOT_OBJS   += $(CLUSTER0_OBJS)
    endif
    ifneq (,$(filter $(_CLUSTER_), 1))
        BOOT_OBJS   += $(CLUSTER1_OBJS)
    endif
endif
