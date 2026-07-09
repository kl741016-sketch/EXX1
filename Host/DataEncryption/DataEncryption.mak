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
HOST_INCLUDE_DIR += -IMrvlDefinition
HOST_INCLUDE_DIR += -IMrvlDefinition/ErrorCode

HOST_INCLUDE_DIR += -IShare/Inc
HOST_INCLUDE_DIR += -IHost/Ipc

HOST_INCLUDE_DIR += -IHost/ssdfwsecurity/Platform/Vega/EhsmService/BcmPie
HOST_INCLUDE_DIR += -IHost/ssdfwsecurity/Platform/Vega/EhsmService/XllpMediaCryptoService/Inc

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
HOST_DATAENCRYPTION_OBJS =
HOST_DATAENCRYPTION_OBJS += $(OBJ_DIR)/Host/DataEncryption/DataEncryption.o

SECURITY_VEGA_IROM_LIBS = Host/ssdfwsecurity/Platform/Vega/EhsmService/XllpIromService/IromEhsmHal_M7.lib
SECURITY_VEGA_CRYPTO_LIBS = Host/ssdfwsecurity/Platform/Vega/EhsmService/XllpMediaCryptoService/MaesPieEhsmHal_M7.lib