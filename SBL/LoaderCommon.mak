# -----------------------------------------------------------------------------
#
# Copyright (c) 2000-2018 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------
# Compiler Settings
_BCM_TYPE_     = NONE
_SECURITY_TYPE = NONE
_FTL_          = FTL_NONE
_HOST_         = HOST_NONE

ifneq ($(_BE_CORES_), 0)
_MEDIA_        = MEDIA_NAND
else
_MEDIA_        = MEDIA_NONE
endif
