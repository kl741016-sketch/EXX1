#============================================================================
#
#      Copyright (c) Marvell Corporation 2000-2019  -  All rights reserved
#
#   This computer program contains confidential and proprietary information,
#   and  may NOT  be reproduced or transmitted, in whole or in part,  in any
#   form,  or by any means electronic, mechanical, photo-optical, or  other-
#   wise, and  may NOT  be translated  into  another  language  without  the
#   express written permission from Marvell Corporation.
#
#============================================================================
#=      C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L       =
#============================================================================
#------------------------------------------------------------------------------
# Shell
#------------------------------------------------------------------------------
SHELL = sh

#------------------------------------------------------------------------------
# Folders
#------------------------------------------------------------------------------
HAL_DIR                  = Hal
BUILD_DIR                = Build
ifeq ($(_LOADER_), SBL)
LOADER_DIR               = SBL
else
LOADER_DIR               = Loader
endif
MRVL_DEF_DIR             = MrvlDefinition
TARGETS_PATH             = $(BUILD_DIR)/Configuration/Targets

TARGET_MAKEFILE          = $(TARGETS_PATH)/$(_CUSTOMER_)/$(SOC)/$(_TARGET_).mak
MAKEFILE                 = $(BUILD_DIR)/Makefile.mak
COMPILERVERSION_MAKEFILE = $(BUILD_DIR)/Compilerversion.mak
LOADER_COMMON_MAKEFILE   = $(LOADER_DIR)/LoaderCommon.mak
#------------------------------------------------------------------------------
# Include the Gnu Makefile Standard Library + add some functions
#------------------------------------------------------------------------------
include $(BUILD_DIR)/gmsl
UcFirst = $(call uc,$(call substr,$1,1,1))$(call lc,$(call substr,$1,2,$(call strlen,$1)))

# Recursive wildcard.
rwildcard=$(wildcard $1$2) $(foreach d,$(wildcard $1*),$(call rwildcard,$d/,$2))

#------------------------------------------------------------------------------
# Sub makefiles
#------------------------------------------------------------------------------
ifeq ($(wildcard $(TARGET_MAKEFILE)),)
    $(error Unknown Target, Customer or SOC: $(_CUSTOMER_)/$(SOC)/$(_TARGET_))
else
include $(PLATFORM_MAKEFILE)

include $(TARGET_MAKEFILE)
    ifneq ($(_LOADER_),)
include $(LOADER_COMMON_MAKEFILE)
    endif
endif

#------------------------------------------------------------------------------
# Define CLUSTER ID
#------------------------------------------------------------------------------
CLUSTER_ID_HOST             = 0
CLUSTER_ID_DATA             = 0
CLUSTER_ID_MEDIA            = 1
CLUSTER_ID_EX               = 2

#------------------------------------------------------------------------------
#  BUILD TOOLs Path (3rd party tools)
#------------------------------------------------------------------------------
COMPILE                     = armclang
ASSEMBLE                    = armasm
LINK                        = armlink
ARCHIVE                     = armar
FROMELF                     = fromelf

#------------------------------------------------------------------------------
# BUILD parameter
#------------------------------------------------------------------------------
CLUSTER                     = Cluster
CLUSTER_ID                  = $(CLUSTER)$(_CLUSTER_)

CORE                        = Core
CORE_ID                     = $(CORE)$(_CORE_)

CPU_TYPE                    = $(_CPU_TYPE_)

#------------------------------------------------------------------------------
# Output directory
#------------------------------------------------------------------------------
OUT                         = $(_OUT_BASE_)
#BIN_DIR                     = $(OUT)/bin
BIN_DIR                     = $(_BIN_BASE_)

ifeq ($(_LOADER_),)
    OUT_DIR                 = $(OUT)
    OBJ_DIR                 = $(OUT_DIR)/$(CLUSTER_ID)/Obj_$(CORE_ID)
    INTERMEDIATE_DIR        = $(OUT_DIR)/$(CLUSTER_ID)/bin
    INTERMEDIATE_OBJ_DIR    = $(INTERMEDIATE_DIR)/Obj_$(CORE_ID)
else
    OUT_DIR                 = $(OUT)/Loader
    OBJ_DIR                 = $(OUT_DIR)/$(_LOADER_)_Obj
    INTERMEDIATE_DIR        = $(OUT_DIR)/bin
endif

HAL_LIB_DIR                 = $(OUT)/Hal_Lib

ifeq ($(CPU_TYPE), M7)
    HAL_OBJ_DIR             = $(HAL_LIB_DIR)/Hal_$(CPU_TYPE)_Obj
    EHSM_IROM_LIB_M7_LINK   = $(EHSM_IROM_M7_LIBS)
    EHSM_CRYPTO_LIB_M7_LINK = $(EHSM_CRYPTO_M7_LIBS)
else
    HAL_OBJ_DIR             = $(HAL_LIB_DIR)/Hal_$(CPU_TYPE)_$(REGISTER_ACCESS_TYPE)_Obj
    EHSM_IROM_LIB_R8_LINK   = $(EHSM_IROM_R8_LIBS)
    EHSM_CRYPTO_LIB_R8_LINK = $(EHSM_CRYPTO_R8_LIBS)
endif

#------------------------------------------------------------------------------
# BUILD input files
#------------------------------------------------------------------------------
HAL_MAKE_FILE               = $(BUILD_DIR)/Makefiles/Hal_Lib/Hal_Lib_$(CPU_TYPE).mak

ifeq ($(_LOADER_),)
    MAKE_FILE               = $(BUILD_DIR)/Makefiles/$(CLUSTER_ID)/$(CORE_ID)Make.mak
    SF_FILE                 = $(INTERMEDIATE_DIR)/$(CORE_ID)Link.sf
else
    MAKE_FILE               = $(LOADER_DIR)/$(_LOADER_)Make.mak
    SF_FILE                 = $(INTERMEDIATE_DIR)/$(_LOADER_)Link.sf
endif

FIRMWARE_INFORMATION        = $(filter %FirmwareInformation.o, $(BUILD_OBJS))

#------------------------------------------------------------------------------
# Output files
#------------------------------------------------------------------------------
ifeq ($(_LOADER_),)
    INTERMEDIATE_BASE       = $(INTERMEDIATE_DIR)/$(CLUSTER_ID)_$(CORE_ID)
    SHARED_SYM              = $(INTERMEDIATE_DIR)/Core_Shared.symdefs
    FW_INFO_HEX             = $(OUT_DIR)/bin/Cluster0_Core0/FW_INFO_DATA
    _CODE_TYPE_             = "CODE_MAIN"
else
    LOADER_OUT_NAME         = $(_LOADER_)
    INTERMEDIATE_BASE       = $(INTERMEDIATE_DIR)/$(LOADER_OUT_NAME)
    LOADER_OUT_DFW          = $(BIN_DIR)/$(LOADER_OUT_NAME).dfw
    PRE_SFLOADER_DFW_NAME   = PreSfLoader.dfw
    FW_INFO_HEX             = $(INTERMEDIATE_DIR)/$(_LOADER_)/FW_INFO_DATA
    _CODE_TYPE_             = "CODE_BOOT"
endif

OUT_AXF                     = $(INTERMEDIATE_BASE).axf
OUT_LIB                     = $(INTERMEDIATE_BASE).a
OUT_SYM                     = $(INTERMEDIATE_BASE).symdefs
OUT_LST                     = $(INTERMEDIATE_BASE).lst
OUT_HEX                     = $(INTERMEDIATE_BASE).hex
OUT_TXT                     = $(INTERMEDIATE_BASE).txt
OUT_ORG                     = $(INTERMEDIATE_BASE).org
OUT_FEEDBACK                = $(INTERMEDIATE_BASE)_Feedback.txt

ifeq ($(CPU_TYPE), M7)
    HAL_LIB_FILE            = $(HAL_LIB_DIR)/Hal_Lib_$(CPU_TYPE).a
    HAL_LIB_LINK            = $(HAL_LIB_FILE)
else
    HAL_LIB_FILE            = $(HAL_LIB_DIR)/Hal_Lib_$(CPU_TYPE)_$(REGISTER_ACCESS_TYPE).a
    HAL_LIB_LINK            = $(HAL_LIB_DIR)/Hal_Lib_$(CPU_TYPE)_$(_REGISTER_ACCESS_).a
endif

#------------------------------------------------------------------------------
# Intermediate output files
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Build Targets
#------------------------------------------------------------------------------
include $(COMPILERVERSION_MAKEFILE)
include $(BUILD_DIR)/Config.mak

.PHONY: BuildHal
BuildHal:
	@echo [BUILD]   - $(SOC)-[SOC=$(_SOC_) REV=$(_SOC_REV_)]
	@echo [BUILD]   - TARGET_SETTINGS=$(_TARGET_SETTINGS_) SHARE=$(_SHARE_) HOST=$(_HOST_) MEDIA=$(_MEDIA_)
	@echo [BUILD]   - HAL LIB - Cortex-$(CPU_TYPE)  $(REGISTER_ACCESS_TYPE)
#@$(MAKE) --no-print-directory _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) hal_lib        -f $(MAKEFILE)

.PHONY: BuildLoader
BuildLoader:
	@echo [BUILD]   - $(SOC)-[SOC=$(_SOC_) REV=$(_SOC_REV_)]
#@$(MAKE) _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) build_loader   -f $(MAKEFILE)

.PHONY: Build1CPU
Build1CPU:
	@echo [BUILD]   - $(SOC)-[SOC=$(_SOC_) REV=$(_SOC_REV_)]
	@echo [BUILD]   - TARGET_SETTINGS=$(_TARGET_SETTINGS_) SHARE=$(_SHARE_) HOST=$(_HOST_) MEDIA=$(_MEDIA_)
#@$(MAKE) -j16 _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) build_one_Cpu  -f $(MAKEFILE)

.PHONY: Link1CPU
Link1CPU:
	@echo [LINK]    - $(SOC)-[SOC=$(_SOC_) REV=$(_SOC_REV_)]
	@echo [LINK]    - TARGET_SETTINGS=$(_TARGET_SETTINGS_) SHARE=$(_SHARE_) HOST=$(_HOST_) MEDIA=$(_MEDIA_)
#@$(MAKE) -j16 _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) link_one_Cpu   -f $(MAKEFILE)

.PHONY: BuildFclLib
BuildFclLib:
	@echo [BUILD]   - $(SOC)-[SOC=$(_SOC_) REV=$(_SOC_REV_)]

#------------------------------------------------------------------------------
# Build Hal libraries
#------------------------------------------------------------------------------
.PHONY: hal_lib
hal_lib:
	@$(MAKE) --no-print-directory _HAL_LIB_=ENABLE  _CORE_=0 _CLUSTER_=$(CLUSTER_ID_HOST) REGISTER_ACCESS_TYPE=FPP  CPU_TYPE=R8 hal_lib_ar -f $(MAKEFILE)
	@$(MAKE) --no-print-directory _HAL_LIB_=ENABLE  _CORE_=0 _CLUSTER_=$(CLUSTER_ID_EX)                             CPU_TYPE=M7 hal_lib_ar -f $(MAKEFILE)
#@$(MAKE) --no-print-directory _CLUSTER_=$(CLUSTER_ID_HOST) REGISTER_ACCESS_TYPE=LLPP CPU_TYPE=R8 hal_lib_ar -f $(MAKEFILE)

.PHONY: hal_lib_ar
hal_lib_ar: hal_lib_obj
	@$(ARCHIVE) --create -u $(HAL_LIB_FILE) $(HAL_LIB_OBJS)

.PHONY: hal_lib_obj
hal_lib_obj: compile_hal_lib | BuildHal
#@$(MAKE)  _HAL_LIB_=ENABLE  _CORE_=0 compile_hal_lib -f $(MAKEFILE)

#------------------------------------------------------------------------------
# Build FCl libraries
#------------------------------------------------------------------------------
LDPC_DIR = $(HAL_DIR)/MrvlGenLib/Ldpc/Gen5Itr
.PHONY: build_FclLib
build_FclLib: BuildFclLib
ifneq ($(_LDPC_GENERATION_), NONE)
	@echo "[BUILD] - Cortex-Build Fcl Library"
	@$(foreach var,0 1 2 3,\
        if [ $(_LDPC_SCHEDULER$(var)_) != 'NONE' ]; then\
        echo "Gen _LDPC_SCHEDULER"$(var)"_ : "$(_LDPC_SCHEDULER$(var)_)" Bin"; \
        python $(BUILD_DIR)/GenFclBin.py -tLDPC -i$(var) -d$(LDPC_DIR) -s$(_LDPC_SCHEDULER$(var)_) -g$(_LDPC_GENERATION_) -a16 -o$(OUT)/FclLib/; \
        fi;)

	@python $(BUILD_DIR)/GenFclBin.py -tFclBin -a16 -o$(OUT)/FclLib/
	@cp $(OUT)/FclLib/FclBin $(BIN_DIR)/FclBin
endif

#------------------------------------------------------------------------------
# Build Loader FW
#------------------------------------------------------------------------------
.PHONY: build_loader
build_loader: SBL IceLoader MbistLoader | BuildLoader
	@echo "[BUILD] - Cortex-Build Loader"
	@$(MAKE) --no-print-directory _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) _CLUSTER_=$(_ID2CLUSTER_) _CPUID_=$(_CPUID_) _CORE_=$(_ID2CORE_) _CPU_TYPE_=$(_CPU_TYPE_) _CPU_FUNC_=$(_CPU_FUNC_) image2 -f $(MAKEFILE)

.PHONY: PreSfLoader
PreSfLoader:
	@$(MAKE) --no-print-directory _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) _CLUSTER_=0 _CORE_=0 _LOADER_=PreSfLoader loader2 -f $(MAKEFILE)

.PHONY: IceLoader
IceLoader:
	@$(MAKE) --no-print-directory _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) _CLUSTER_=0 _CORE_=0 _LOADER_=IceLoader   loader2 -f $(MAKEFILE)

.PHONY: MbistLoader
MbistLoader:
	@$(MAKE) --no-print-directory _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) _CLUSTER_=0 _CORE_=0 _LOADER_=MbistLoader loader2 -f $(MAKEFILE)

.PHONY: SBL
SBL:
	@$(MAKE) --no-print-directory _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) _CLUSTER_=0 _CORE_=0 _LOADER_=SBL loader2 -f $(MAKEFILE)

.PHONY: SfLoader
SfLoader: PreSfLoader
	@$(MAKE) --no-print-directory _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) _CLUSTER_=0 _CORE_=0 _LOADER_=SfLoader    loader2 -f $(MAKEFILE)

#------------------------------------------------------------------------------
# Build CPU Code FW
#------------------------------------------------------------------------------
.PHONY: build_one_Cpu
build_one_Cpu: Build1CPU
	@$(MAKE) --no-print-directory _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) _CLUSTER_=$(_ID2CLUSTER_) _CPUID_=$(_CPUID_) _CORE_=$(_ID2CORE_) _CPU_TYPE_=$(_CPU_TYPE_) _CPU_FUNC_=$(_CPU_FUNC_) image2 -f $(MAKEFILE)

#------------------------------------------------------------------------------
# Link Targets for R8 & M7
#------------------------------------------------------------------------------
.PHONY: link_one_Cpu
link_one_Cpu: Link1CPU
	@echo [Link] - Cortex-$(CPU_TYPE)
	@$(MAKE) --no-print-directory _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) _CLUSTER_=$(_ID2CLUSTER_) _CPUID_=$(_CPUID_) _CORE_=$(_ID2CORE_) _CPU_TYPE_=$(_CPU_TYPE_) _CPU_FUNC_=$(_CPU_FUNC_) link_and_hex -f $(MAKEFILE)

.PHONY: image2
image2: banner compile
#@$(MAKE) --no-print-directory _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) _CLUSTER_=$(_CLUSTER_) _CORE_=$(_CORE_) compile -f $(MAKEFILE)

.PHONY: link_and_hex
link_and_hex: link_banner $(OUT_HEX) $(OUT_TXT)

.PHONY: loader2
loader2: banner compile link_loader $(OUT_TXT)
#@$(MAKE) --no-print-directory _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) _CLUSTER_=$(_CLUSTER_) compile -f $(MAKEFILE)
#@$(MAKE) --no-print-directory _CUSTOMER_=$(_CUSTOMER_) _TARGET_=$(_TARGET_) SOC=$(SOC) _SOC_NAME_=$(_SOC_NAME_) _CLUSTER_=$(_CLUSTER_) link_loader -f $(MAKEFILE)

.PHONY: link_loader
link_loader: $(LOADER_OUT_DFW)

#------------------------------------------------------------------------------
# Build Banner
#------------------------------------------------------------------------------
.PHONY: banner
banner:
ifneq ($(_LOADER_),)
	$(info [BUILD] - $(_LOADER_))
else
	$(info [BUILD] - CLUSTER=$(_CLUSTER_) - CORE=$(_CORE_))
endif

#------------------------------------------------------------------------------
# Link Banner
#------------------------------------------------------------------------------
.PHONY: link_banner
link_banner:
ifneq ($(_LOADER_),)
	$(info [LINK] - $(_LOADER_))
else
ifeq ($(_CLUSTER_), $(CLUSTER_ID_EX))
	$(info [LINK] - CLUSTER=$(_CLUSTER_) - CORE=$(_CORE_))
else
	$(info [LINK] - CLUSTER=$(_CLUSTER_) - CORE=$(_CORE_) - REGISTER_ACCESS=$(_REGISTER_ACCESS_) - FUNC=$(_CPU_FUNC_))
endif
endif

#------------------------------------------------------------------------------
# Clean
#------------------------------------------------------------------------------
.PHONY: clean
clean :
	@python $(BUILD_DIR)/RmDirTool.py $(OUT)
	@python $(BUILD_DIR)/RmDirTool.py $(COMPILER_VERSION_DIR)
	@echo "--- Clean ($(_SOC_NAME_) - $(_CUSTOMER_) - $(_TARGET_)) Finished"

#------------------------------------------------------------------------------
# Create folder when needed
#------------------------------------------------------------------------------
$(BIN_DIR)               \
$(INTERMEDIATE_DIR)      \
$(INTERMEDIATE_OBJ_DIR)  \
$(OBJ_DIR)               \
$(HAL_OBJ_DIR):
	@python $(BUILD_DIR)/MkDirTool.py $@

#------------------------------------------------------------------------------
# Include path for C Compiler
#------------------------------------------------------------------------------
INCLUDE_DIR   = -I./ -I$(BUILD_DIR)/ -I$(INTERMEDIATE_DIR)
ifneq ($(_LOADER_),)
	ifeq ($(_LOADER_), SBL)
INCLUDE_DIR   += -I./SBL/Src/Inc/ -I./SBL/ -I./SBL/Src/
	else
INCLUDE_DIR   += -I./Loader/Src/Inc/ -I./Loader/ -I./Loader/Src/
	endif
endif

#------------------------------------------------------------------------------
# Build objects
#------------------------------------------------------------------------------
BUILD_OBJS =

#------------------------------------------------------------------------------
# Include component make file
#------------------------------------------------------------------------------
DATA_OBJS   =
HOST_OBJS   =
MEDIA_OBJS  =
EXTRA_OBJS  =
BUFF_OBJS   =
LUT_OBJS    =
SHARE_OBJS  =
TEST_OBJS   =

-include $(HAL_MAKE_FILE)
-include $(MAKE_FILE)

#Filter all makefile files that included
MAKEFILELIST = $(filter %.mak,$(MAKEFILE_LIST))

#------------------------------------------------------------------------------
# Dependency list
#------------------------------------------------------------------------------
-include ${BUILD_OBJS:.o=.d}
-include ${HAL_LIB_OBJS:.o=.d}

#------------------------------------------------------------------------------
# source search path for MAKE tool
#------------------------------------------------------------------------------
#set OVERALL_INCLUDE_DIR to contain all source directory
OVERALL_INCLUDE_DIR = $(INCLUDE_DIR)                  \
                      $(HOST_INCLUDE_DIR)             \
                      $(DATA_INCLUDE_DIR)             \
                      $(MEDIA_INCLUDE_DIR)            \
                      $(LUT_INCLUDE_DIR)              \
					  $(EXTRA_INCLUDE_DIR)            \
					  $(BUFF_INCLUDE_DIR)

#------------------------------------------------------------------------------
# C Compiler option flags
#------------------------------------------------------------------------------
ifeq ($(_LOADER_),)
    GENERIC_C_DEFINES   = -DLOADER=DISABLE                 \
                          -D_SHARED_ARCH_=$(_SHARED_ARCH_)\
						  -D_LOADER_NAME_=LOADER_None
    C_FLAGS             =
else
    GENERIC_C_DEFINES   = -DLOADER=ENABLE                  \
                          -D_LOADER_NAME_=LOADER_$(_LOADER_)
    C_FLAGS             =
endif

ifeq ($(_LOADER_), SfLoader)
    GENERIC_C_DEFINES  += -DAUTO_LOAD_FIRMWARE=ENABLE
else ifeq ($(_LOADER_), SBL)
    GENERIC_C_DEFINES  += -DAUTO_LOAD_FIRMWARE=DISABLE
else ifeq ($(_LOADER_), IceLoader)
    GENERIC_C_DEFINES  += -DAUTO_LOAD_FIRMWARE=DISABLE
else ifeq ($(_LOADER_), MbistLoader)
    GENERIC_C_DEFINES  += -DMBIST_TEST=ENABLE
endif

ifeq ("$(_CORES_)", "1")
    GENERIC_C_DEFINES  += -D_MCORE_=0
else
    GENERIC_C_DEFINES  += -D_MCORE_=1
endif

ifeq ($(REGISTER_ACCESS_TYPE), FPP)
    GENERIC_C_DEFINES  += -DREGISTER_ACCESS_FPP=1
else
    GENERIC_C_DEFINES  += -DREGISTER_ACCESS_FPP=0
endif

ifeq ($(_LOADER_),)
    # DRAM_CODE_BASE = previous CORE's DRAM_DATA_END
    ifeq ($(_MEDIA_), MEDIA_NONE)
        SECTION_ADDRESS += -DDRAM_CODE_BASE=$(shell python $(BUILD_DIR)/GetSectionEndAddress.py $(INTERMEDIATE_DIR)/Core_Shared.lst SHARED_DRAM_LOAD)
    else ifeq ($(call inc,$(_CORE_)), $(_CORES_))
        SECTION_ADDRESS += -DDRAM_CODE_BASE=$(shell python $(BUILD_DIR)/GetSectionEndAddress.py $(INTERMEDIATE_DIR)/Core_Shared.lst SHARED_DRAM_LOAD)
    else
        SECTION_ADDRESS += -DDRAM_CODE_BASE=$(shell python $(BUILD_DIR)/GetSectionEndAddress.py $(INTERMEDIATE_DIR)/ore$(call inc,$(_CORE_)).lst IDS_DATA_LOAD)
    endif
endif

#------------------------------------------------------------------------------
# FW Compiler Option Basic Info
#------------------------------------------------------------------------------
GENERIC_C_DEFINES += -DENABLE=1                                                                       \
                     -DDISABLE=0                                                                      \
                     -DCOMPILER_MAJOR=$(COMPILER_MAJOR)                                               \
                     -D_SRC_REV_="\"$(_SRC_REV_)"\"                                                   \

#------------------------------------------------------------------------------
# SoC Build Target Info
#------------------------------------------------------------------------------
GENERIC_C_DEFINES += -D_SOC_=$(_SOC_)                                                                 \
                     -D_SOC_REV_=$(_SOC_REV_)                                                         \
                     -D_CLUSTER_=$(_CLUSTER_)                                                         \
                     -D_GENERATION_=GENERATION_$(_GENERATION_)                                        \
                     -D_CORE_=$(_CORE_)                                                               \
                     -D_CPU_FUNC_=CPU_FUNC_$(_CPU_FUNC_)                                              \
                     -D_CPU_TYPE_=CPU_TYPE_CORTEX_$(_CPU_TYPE_)                                       \
                     -D_FE_CLUSTER_=$(CLUSTER_ID_HOST)                                                \
                     -D_BE_CLUSTER_=$(CLUSTER_ID_MEDIA)                                               \
                     -D_EX_CLUSTER_=$(CLUSTER_ID_EX)                                                  \
                     -D_FE_CORES_=$(_FE_CORES_)                                                       \
                     -D_BE_CORES_=$(_BE_CORES_)                                                       \
                     -D_EX_CORES_=$(_EX_CORES_)                                                       \
                     -D_R8_CORES_=$(_R8_CORES_)                                                       \
                     -D_M7_CORES_=$(_M7_CORES_)                                                       \
                     -D_HOST_CORES_=$(_HOST_CORES_)                                                   \
                     -D_DATA_CORES_=$(_DATA_CORES_)                                                   \
                     -D_MEDI_CORES_=$(_MEDI_CORES_)                                                   \
                     -D_ADMI_CORES_=$(_ADMI_CORES_)                                                   \
                     -D_EXTR_CORES_=$(_EXTR_CORES_)                                                   \
                     -D_CPU_ENABLE_MASK_=$(_CPU_ENABLE_MASK_)                                         \
                     -D_CODE_TYPE_=$(_CODE_TYPE_)                                                     \
              	     -D_PLP_=PLP_$(_PLP_)                                                             \
                     -D_TCG_=$(_TCG_)                                                             \
                     -D_DWPD_=$(_DWPD_)                                                               \
                     -D_MODEL_TYPE_=$(_MODEL_TYPE_)                                                    \
                     -D_DAT_=$(_DAT_)                                                                 \
                     -D_FW_REV_="\"$(_FW_REV_)"\"\
                     -D_MODEL_NAME_="\"$(_MODEL_NAME_)"\"\
                     -D_STRUCT_INFO_="\"$(_STRUCT_INFO_)"\"\
                     -D_COSTOMIZE_="\"$(_COSTOMIZE_)"\"\
                     -D_HARDWARE_="\"$(_HARDWARE_)"\"\
                     -D_MAJOR_VERSION_="\"$(_MAJOR_VERSION_)"\"\
                     -D_MINOR_VERSION_="\"$(_MINOR_VERSION_)"\"\
                     -D_INTER_FW_REV_="\"$(_INTER_FW_REV_)"\"\
                     -D_DEFAULT_=$(_DEFAULT_)

#------------------------------------------------------------------------------
# FW Build Target Info
#------------------------------------------------------------------------------
GENERIC_C_DEFINES += -D_BLD_STR_=\"$(_SHARE_).$(_HOST_).$(_FTL_).$(_CACHE_).$(_MEDIA_)\"              \
                     -D_TARGET_STR_=\"$(_TARGET_)\"                                                   \
                     -D_TARGET_REF_=\"$(_TARGET_SETTINGS_).h\"                                        \
                     -D_CUSTOMER_STR_=\"$(_CUSTOMER_)\"                                               \
                     -D_FWSIGN_=FWSIGN_$(_FW_SIGN_)

#------------------------------------------------------------------------------
# FW Internal Setting
#------------------------------------------------------------------------------
GENERIC_C_DEFINES += -D_SHARE_=SHARE_$(_SHARE_)                                                       \
                     -D_HOST_=$(_HOST_)                                                               \
                     -D_CACHE_=$(_CACHE_)                                                             \
                     -D_FTL_=$(_FTL_)                                                                 \
                     -D_MEDIA_=$(_MEDIA_)                                                             \
                     -D_FW_TYPE_=$(_FW_TYPE_)                                                         \

#------------------------------------------------------------------------------
# Frontend Protocal Setting
#------------------------------------------------------------------------------
GENERIC_C_DEFINES += -D_PCIE_PORT_NUM_=$(_PCIE_PORT_NUM_)                                             \
                     -D_PCIE_MULTI_PF_NUM_=$(_PCIE_MULTI_PF_NUM_)                                     \

 #------------------------------------------------------------------------------
 # DRAM-Vendor & Feature Setting
 #------------------------------------------------------------------------------
GENERIC_C_DEFINES += -D_DRAM_TYPE_=$(_DRAM_TYPE_)                                                     \
                     -D_DRAM_SIZE_=$(_DRAM_SIZE_)                                                     \
                     -D_BOARD_TYPE_=$(_BOARD_TYPE_)                                                   \
                     -D_RAW_SIZE_13_OP_=$(_RAW_SIZE_13_OP_)                                          \
#------------------------------------------------------------------------------
# NAND-Related Feature Setting
#------------------------------------------------------------------------------
GENERIC_C_DEFINES += -D_NAND_VENDOR_=VENDOR_$(_NAND_VENDOR_)                                          \
                     -D_NAND_CHMAP_=$(_NAND_CHMAP_)                                                   \
                     -D_NAND_CEMAP_=$(_NAND_CEMAP_)                                                   \
                     -D_NAND_=$(_NAND_)                                                               \
                     -D_NAND_MODEL_=NAND_$(_NAND_)                                                    \
                     -D_NAND_TYPE_=$(_NAND_TYPE_)                                                     \
                    #  -D_NAND_CAP_=$(_NAND_CAP_)                                                       \

GENERIC_C_DEFINES += -D_NAND_PKG_=\"$(_NAND_HEADER_).h\"

#------------------------------------------------------------------------------
# Security Feature Setting
#------------------------------------------------------------------------------
GENERIC_C_DEFINES += -D_SECURITY_=SECURITY_$(_SECURITY_)                                              \
                     -D_BCM_TYPE_=BCM_TYPE_$(_BCM_TYPE_)                                              \

#------------------------------------------------------------------------------
# Workaround Setting
#------------------------------------------------------------------------------
GENERIC_C_DEFINES += -D_PLATFORM_ID_=$(_PLATFORM_ID_)                                                 \
                     -D_Shared=16                                                                     \

C_DEFINES = $(GENERIC_C_DEFINES) -DPREPROCESS_SCATTER_FILE=0

%.sf : C_DEFINES = $(GENERIC_C_DEFINES) -DPREPROCESS_SCATTER_FILE=1

C_INCLUDE   = $(INCLUDE_DIR)

ifeq ($(_CLUSTER_), $(CLUSTER_ID_EX))
    C_CORE  = -mcpu=cortex-m7 -mthumb
else
    C_CORE  = -mcpu=cortex-r8 -marm
endif

ifneq ($(_LOADER_),)
C_OPTIMIZE  = --target=arm-arm-none-eabi -mfloat-abi=soft -mfpu=none -masm=auto \
            -std=c99 -c -O1 -xc
else
ifeq ($(_CLUSTER_), $(CLUSTER_ID_EX))
C_OPTIMIZE  = --target=arm-arm-none-eabi -mfloat-abi=soft -mfpu=none -masm=auto \
              -std=c99 -c -O1 -xc
else
C_OPTIMIZE  = --target=arm-arm-none-eabi -mfloat-abi=soft -mfpu=none -masm=auto \
              -march=armv7-a -std=c99 -c -O3 -xc
endif
endif

C_DEBUG     = -g

C_WARNING   = -fdiagnostics-format=msvc -Wundef -Werror -Wno-inline-asm

C_ALIGN     =

C_FLAGS     += $(C_CORE) $(C_OPTIMIZE) $(C_DEBUG) $(C_WARNING) $(C_ALIGN)

#------------------------------------------------------------------------------
# Linker Option flags
#------------------------------------------------------------------------------
ifeq ($(_LOADER_),)

#LINK_SYM    = $(SHARED_SYM)
ifeq ($(_CLUSTER_), $(CLUSTER_ID_EX))
    LINK_INFO   = --entry Reset_Handler --no_startup
else
    LINK_INFO   = --entry PowerOnResetEntry$(_CORE_) --no_startup --keep "FirmwareInformation.o(fw_info_data)"
endif

else

ifeq ($(_LOADER_), IceLoader)
LINK_INFO   = --entry=PowerOnResetEntry \
              --remove --callgraph
else
LINK_INFO   = --entry=PowerOnResetEntry \
              --remove --callgraph
endif
LINK_SYM    =

endif

LINK_INFO  += --map --inline_type=all --lto_level=O1 --symbols --xref --datacompressor=off      \
              --strict_symbols --strict_preserve8_require8 --info=sizes,totals,unused,libraries

LINK_DIAG   = --callgraph --diag_suppress L6314W,L6329W,L6305W   \

LINK_LST    = --list $(OUT_LST)

LINK_CDF    = --predefine=-D_BUILD_=BUILD_$(_BUILD_)                         \
              --predefine=-D_SRC_REV_="\"$(_SRC_REV_)"\"                     \
              --predefine=-D_CPU_FUNC_=CPU_FUNC_$(_CPU_FUNC_)                \
              --predefine=-D_CPU_TYPE_=CPU_TYPE_CORTEX_$(_CPU_TYPE_)         \

LINK_FLAGS  = $(LINK_INFO) $(LINK_DIAG) $(LINK_SYM) $(LINK_LST) $(LINK_CDF)
#$(info _RAW_SIZE_13_OP_ $(_RAW_SIZE_13_OP_))
#------------------------------------------------------------------------------
# Compile main c source
#------------------------------------------------------------------------------
ifneq (,$(_HAL_LIB_))
    $(HAL_OBJ_DIR)/%.o : %.c $(MAKEFILELIST) | $(HAL_OBJ_DIR)
else
    $(OBJ_DIR)/%.o : %.c $(MAKEFILELIST) | $(OBJ_DIR)
endif
	@python $(BUILD_DIR)/MkDirTool.py $(@D)
	@echo $(patsubst %, '%', $(C_DEFINES)) > $@.via
	@echo $(C_INCLUDE) >> $@.via

ifeq ($(_MUTE_), DISABLE)
	@echo "Compiling - $<"
endif
	@$(COMPILE) $(C_FLAGS) $(C_DEFINES) $(OVERALL_INCLUDE_DIR) -MD -MP -c -o $@ $<

#	@python $(BUILD_DIR)/MvCopy.py "$(subst .o,.d.tmp,$@)" "$(subst .o,.d,$@)"
#	@python $(BUILD_DIR)/DelTool.py "$(subst .o,.d.tmp,$@)"
#	@python $(BUILD_DIR)/MvCopy.py "$@.tmp" "$@"
#	@python $(BUILD_DIR)/DelTool.py "$@.tmp"

#------------------------------------------------------------------------------
# Extract main binary code image from axf
#------------------------------------------------------------------------------
$(OUT_HEX) : $(OUT_AXF)
	@$(FROMELF) --i32combined $(OUT_AXF) --output $@

# extract FW_INFO_DATA from axf
ifneq ($(_LOADER_),)
	@$(FROMELF) --i32 $(OUT_AXF) --output $(INTERMEDIATE_DIR)/$(_LOADER_)/
else
	@$(FROMELF) --i32 $(OUT_AXF) --output $(INTERMEDIATE_DIR)/$(CLUSTER_ID)_$(CORE_ID)
endif

$(OUT_TXT) : $(OUT_AXF)
	@$(FROMELF) -c -s $(OUT_AXF) --output $@
#   @$(FROMELF) -c $(OUT_AXF) --output $@

#------------------------------------------------------------------------------
# Link main object file and make target axf
#------------------------------------------------------------------------------
$(OUT_AXF) : $(SF_FILE) $(HAL_LIB_LINK) $(BUILD_OBJS) | silent
	@echo Linking objects and create $(OUT_AXF)

ifeq ($(_LOADER_), IceLoader)
	@$(LINK) $(BUILD_OBJS) $(HAL_LIB_LINK) $(EHSM_IROM_LIB_R8_LINK)  $(RELEASE_OBJS) $(BLD_LIBS) $(LINK_FLAGS) --scatter $(SF_FILE) -o $(OUT_AXF)
endif

ifeq ($(_CLUSTER_), $(CLUSTER_ID_EX))
	@$(LINK) $(BUILD_OBJS) $(HAL_LIB_LINK) $(EHSM_IROM_LIB_M7_LINK)  $(EHSM_CRYPTO_LIB_M7_LINK) $(RELEASE_OBJS) $(BLD_LIBS) $(LINK_FLAGS) --scatter $(SF_FILE) -o $(OUT_AXF)
else
	@$(LINK) $(BUILD_OBJS) $(HAL_LIB_LINK) $(EHSM_IROM_LIB_R8_LINK)  $(EHSM_CRYPTO_LIB_R8_LINK) $(RELEASE_OBJS) $(BLD_LIBS) $(LINK_FLAGS) --scatter $(SF_FILE) -o $(OUT_AXF)
endif
	@python $(BUILD_DIR)/SearchTool.py "Execution Region ITCM_CODE "      $(OUT_LST)
	@python $(BUILD_DIR)/SearchTool.py "Execution Region ITCM_DATA "      $(OUT_LST)
	@python $(BUILD_DIR)/SearchTool.py "Execution Region DTCM_CODE "      $(OUT_LST)
	@python $(BUILD_DIR)/SearchTool.py "Execution Region DTCM_DATA "      $(OUT_LST)
	@python $(BUILD_DIR)/SearchTool.py "Execution Region IDS_CODE "      $(OUT_LST)
	@python $(BUILD_DIR)/SearchTool.py "Execution Region IDS_DATA "      $(OUT_LST)
	@python $(BUILD_DIR)/SearchTool.py "Execution Region DRAM_CODE "      $(OUT_LST)
	@python $(BUILD_DIR)/SearchTool.py "Execution Region DRAM_DATA "      $(OUT_LST)

#------------------------------------------------------------------------------
# compile main object file
#------------------------------------------------------------------------------
compile : $(sort $(BUILD_OBJS)) $(MAKEFILELIST) $(BLD_LIBS) | $(BIN_DIR) $(INTERMEDIATE_DIR)

compile_hal_lib : $(sort $(HAL_LIB_OBJS))

#------------------------------------------------------------------------------
# loader Convert from .hex to .dfw
#------------------------------------------------------------------------------
$(LOADER_OUT_DFW) : $(OUT_HEX)
	@python $(BUILD_DIR)/UtimTool.py $@ $(OUT_HEX) $(_FW_TYPE_) $(_DRV_Capacity_)
#   @python $(BUILD_DIR)/UtimTool.py $@ $(OUT_HEX)
ifeq ($(_LOADER_), SfLoader)
ifneq ($(wildcard $(BIN_DIR)/$(PRE_SFLOADER_DFW_NAME)),)
	@python $(BUILD_DIR)/MvCopy.py  $(LOADER_OUT_DFW) $(OUT_ORG)
	@python $(BUILD_DIR)/DelTool.py $(LOADER_OUT_DFW)
	@python $(BUILD_DIR)/MvCopy.py  $(BIN_DIR)/$(PRE_SFLOADER_DFW_NAME) $(OUT_ORG) $@
	@python $(BUILD_DIR)/MvCopy.py  $(BIN_DIR)/$(PRE_SFLOADER_DFW_NAME) $(INTERMEDIATE_DIR)/$(PRE_SFLOADER_DFW_NAME)
	@python $(BUILD_DIR)/DelTool.py $(BIN_DIR)/$(PRE_SFLOADER_DFW_NAME)
endif
endif

silent:
	@:

#------------------------------------------------------------------------------
# No dependencies for Makefiles
# This makes the (recursive) make much faster
#------------------------------------------------------------------------------
%.mak: ;
%.mk: ;

#------------------------------------------------------------------------------
# When a source/header file is removed and is already specified in a dependency file (with a catchup for example), the makefile gives an error that it can't find it.
# This is a fix for that. The .h depends on nothing, but has a build rule. This will do nothing, but the build will continue and refresh the dependency file(s).
#------------------------------------------------------------------------------
%.h:
	@
