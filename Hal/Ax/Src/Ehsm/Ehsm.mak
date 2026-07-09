# -----------------------------------------------------------------------------
#
# Copyright (c) 2016 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Inc

INCLUDE_DIR += -IMrvlDefinition
INCLUDE_DIR += -IMrvlDefinition/ErrorCode

INCLUDE_DIR += -IShare/Inc
INCLUDE_DIR += -IHost/Ipc

INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/XllpIromService/Inc
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/XllpMediaCryptoService/Inc
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/BcmPie

#------------------------------------------------------------------------------

# Object file list
#------------------------------------------------------------------------------
# individual features
EHSM_IROM_M7_LIBS = $(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/XllpIromService/XllpIromService_M7.lib
EHSM_IROM_R8_LIBS = $(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/XllpIromService/XllpIromService_R8.lib

EHSM_CRYPTO_M7_LIBS = $(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/XllpMediaCryptoService/XllpMediaCryptoService_M7.lib
EHSM_CRYPTO_R8_LIBS = $(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/XllpMediaCryptoService/XllpMediaCryptoService_R8.lib

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HAL_EHSM_OBJS  =

HAL_EHSM_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/HalEhsmIromWrapper.o
HAL_EHSM_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/HalEhsmMediaWrapper.o
