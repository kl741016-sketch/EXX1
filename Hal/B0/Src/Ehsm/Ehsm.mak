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
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Inc

INCLUDE_DIR += -IMrvlDefinition
INCLUDE_DIR += -IMrvlDefinition/ErrorCode

INCLUDE_DIR += -IShare/Inc
INCLUDE_DIR += -IHost/Ipc

INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/XllpMediaCryptoService/Inc
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/BcmPie

INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/OtpProvision/OtpProvision_Lib/Lib
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/TimLib/ARM
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/TimLib/include
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/TimLib/include/eHSM
INCLUDE_DIR += -I$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/TimLib/include/Misc
#------------------------------------------------------------------------------

# Object file list
#------------------------------------------------------------------------------
# individual features
EHSM_IROM_M7_LIBS = $(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/XllpIromService/IromEhsmHal_M7.lib
EHSM_IROM_R8_LIBS = $(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/XllpIromService/IromEhsmHal_R8.lib

EHSM_CRYPTO_M7_LIBS = $(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/XllpMediaCryptoService/MaesPieEhsmHal_M7.lib
EHSM_CRYPTO_R8_LIBS = $(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/XllpMediaCryptoService/MaesPieEhsmHal_R8.lib

EHSM_OTP_LIBS = $(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/OtpProvision/OtpProvision_Lib/Lib/libOtpProvision.a
EHSM_Tim_M7_LIBS = $(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/TimLib/ARM/libtim4_ARM-Cortex-M7_v1.7.a
EHSM_Tim_R8_LIBS = $(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/TimLib/ARM/libtim4_ARM-Cortex-R8_v1.7.a
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HAL_EHSM_OBJS  =

HAL_EHSM_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/HalEhsmIromWrapper.o
HAL_EHSM_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/HalEhsmMediaWrapper.o
HAL_EHSM_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/HalEhsmOtpWrapper.o
HAL_EHSM_OBJS  += $(HAL_OBJ_DIR)/$(HAL_DIR)/$(SOC_REV_STR)/Src/Ehsm/HalEhsmTimWrapper.o
