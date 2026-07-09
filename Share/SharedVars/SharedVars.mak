# ====================================================================================
#
# == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
#
#   This computer program contains confidential and proprietary information, and may
#   NOT be reproduced or transmitted, in whole or in part, in any form, or by any means
#   electronic, mechanical, photo-optical, or otherwise, and may NOT be translated
#   into another language without the express written permission from Solid State
#   Storage Technology Corporation, SSSTC.
#
# == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
#
#=====================================================================================

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IShare/SharedVars/
INCLUDE_DIR  += -IShare/SharedRegion/
INCLUDE_DIR  += -IShare/InterProcess/
INCLUDE_DIR  += -IMedia/
INCLUDE_DIR  += -IMedia/Nand/Tsb/
INCLUDE_DIR  += -IHost/
INCLUDE_DIR  += -IHost/HostCmd/
INCLUDE_DIR  += -IHost/Protocol/Nvme/Cmd/
INCLUDE_DIR  += -IHost/Common/
INCLUDE_DIR  += -IShare/Multichunk/
INCLUDE_DIR  += -IShare/Mcod/
ifneq ($(_CLUSTER_), $(CLUSTER_ID_EX))
INCLUDE_DIR  += -IHal/Inc/
INCLUDE_DIR  += -IHost/Common/
INCLUDE_DIR  += -IEngi/
endif

INCLUDE_DIR  += -IShare/Cache/
INCLUDE_DIR  += -IShare/Temperature/
INCLUDE_DIR  += -IShare/Plp/
INCLUDE_DIR  += -IShare/DebugDump/
INCLUDE_DIR  += -IShare/BufMgr/
INCLUDE_DIR  += -IShare/Cache/
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
SHARED_VARIABLE_OBJS  =
SHARED_VARIABLE_OBJS += $(OBJ_DIR)/Share/SharedVars/SharedVarsSoc.o
SHARED_VARIABLE_OBJS += $(OBJ_DIR)/Share/SharedVars/SharedVarsApi.o
