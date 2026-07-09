# -----------------------------------------------------------------------------
#
# Copyright (c) 2016 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Fct

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HAL_FCT_OBJS  =

HAL_FCT_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Fct/HalBds.o
HAL_FCT_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Fct/HalDsm.o
HAL_FCT_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Fct/HalEcu.o
HAL_FCT_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Fct/HalFlc.o
HAL_FCT_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Fct/HalNfid.o
HAL_FCT_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Fct/HalFct.o
HAL_FCT_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Fct/HalFctDump.o
