# -----------------------------------------------------------------------------
#
# Copyright (c) 2019-2020 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Include component makefile
#------------------------------------------------------------------------------
include Share/Share.mak                         # Build Share

# ifneq (,$(filter $(_CLUSTER_), $(CLUSTER_ID_HOST)))
# include Host/Host.mak                   # Build Host
# endif

# ifneq (,$(filter $(_CLUSTER_), $(CLUSTER_ID_MEDIA)))
include Media/Media.mak                 # Build Media
# endif

# ifeq  ($(_UNIT_TEST_),ENABLE)
# include Test/Test.mak                   # Unit Test
# endif

#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
BUILD_OBJS += $(SHARE_OBJS)

# ifneq (,$(filter $(_CLUSTER_), $(CLUSTER_ID_HOST)))
# BUILD_OBJS += $(HOST_OBJS)
# endif

# ifneq (,$(filter $(_CLUSTER_), $(CLUSTER_ID_MEDIA)))
BUILD_OBJS += $(MEDIA_OBJS)
# endif

# ifeq  ($(_UNIT_TEST_),ENABLE)
# BUILD_OBJS += $(TEST_OBJS)
# endif
