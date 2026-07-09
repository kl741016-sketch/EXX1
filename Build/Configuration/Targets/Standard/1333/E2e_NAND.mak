# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------
# Compiler Settings
_TARGET_SETTINGS_    = EVB_REF

# Register access interface FPP or LLPP
_REGISTER_ACCESS_    = FPP

_HOST_               = HOST_NVME
_DATA_               = DATA_BASIC
_CACHE_              = CACHE_SIMPLE
_FTL_                = FTL_SIMPLE
_BUFF_               = BUFF_MAIN
_MEDIA_              = MEDIA_NAND

_LDPC_GENERATION_    = Gen5
_LDPC_SCHEDULER0_    = Gen5SchedulerG2_b
_LDPC_SCHEDULER1_    = Gen5SchedulerH3_b
_LDPC_SCHEDULER2_    = Gen5SchedulerI4_b
_LDPC_SCHEDULER3_    = Gen5SchedulerO5_b

_PCIE_PORT_NUM_      = 1
_PCIE_MULTI_PF_NUM_  = 0
