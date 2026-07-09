# -----------------------------------------------------------------------------
#
# Copyright (c) 2019 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------
REFERENCE_COMPILER_MAJOR = 6
REFERENCE_COMPILER_MINOR = 12
REFERENCE_COMPILER_BUILD = 0001

COMPILER_VERSION_DIR=$(_OUT_BASE_)/CompilerVersion

# Create COMPILER_VERSION_DIR folder if it doesn't exist yet
ifeq ($(wildcard $(COMPILER_VERSION_DIR)/.*),)
    $(shell python $(BUILD_DIR)/MkDirTool.py $(COMPILER_VERSION_DIR))
endif

# Determine Compiler Version
ifneq ($(wildcard $(COMPILER_VERSION_DIR)/compiler_$(REFERENCE_COMPILER_MAJOR)$(REFERENCE_COMPILER_MINOR)$(REFERENCE_COMPILER_BUILD).txt),)
    COMPILER_MAJOR = $(REFERENCE_COMPILER_MAJOR)
    COMPILER_MINOR = $(REFERENCE_COMPILER_MINOR)
    COMPILER_BUILD = $(REFERENCE_COMPILER_BUILD)
else ifeq ($(wildcard $(COMPILER_VERSION_DIR)/compiler_*.txt),)
    COMPILER       = $(shell armclang --version_number)
    COMPILER_MAJOR = $(shell python $(BUILD_DIR)/SubStringTool.py $(COMPILER) 0 1)
    COMPILER_MINOR = $(shell python $(BUILD_DIR)/SubStringTool.py $(COMPILER) 1 2)
    COMPILER_BUILD = $(shell python $(BUILD_DIR)/SubStringTool.py $(COMPILER) 3 4)
    $(info Compiler version found: $(COMPILER_MAJOR).$(COMPILER_MINOR) Build $(COMPILER_BUILD))
    $(shell python $(BUILD_DIR)/TouchTool.py "$(COMPILER_VERSION_DIR)/compiler_$(COMPILER).txt")
    $(shell > $(COMPILER_VERSION_DIR)/compiler_major.txt echo $(COMPILER_MAJOR)) # Switch order of echo and '>' to prevent space at then end of the text
    $(shell > $(COMPILER_VERSION_DIR)/compiler_minor.txt echo $(COMPILER_MINOR)) # Switch order of echo and '>' to prevent space at then end of the text
    $(shell > $(COMPILER_VERSION_DIR)/compiler_build.txt echo $(COMPILER_BUILD)) # Switch order of echo and '>' to prevent space at then end of the text
else 
    COMPILER_MAJOR = $(shell python $(BUILD_DIR)/CatTool.py $(COMPILER_VERSION_DIR)/compiler_major.txt)
    COMPILER_MINOR = $(shell python $(BUILD_DIR)/CatTool.py $(COMPILER_VERSION_DIR)/compiler_minor.txt)
    COMPILER_BUILD = $(shell python $(BUILD_DIR)/CatTool.py $(COMPILER_VERSION_DIR)/compiler_build.txt)
endif

.PHONY: compiler_version_check
compiler_version_check: silent
ifneq ($(COMPILER_MAJOR),$(REFERENCE_COMPILER_MAJOR))
	$(info !!! You are not using the reference compiler version !!!)
	$(info Reference compiler version is $(REFERENCE_COMPILER_MAJOR).$(REFERENCE_COMPILER_MINOR) Build $(REFERENCE_COMPILER_BUILD), but you have version $(COMPILER_MAJOR).$(COMPILER_MINOR) Build $(COMPILER_BUILD))
else ifneq ($(COMPILER_MINOR),$(REFERENCE_COMPILER_MINOR))
	$(info !!! You are not using the reference compiler version !!!)
	$(info Reference compiler version is $(REFERENCE_COMPILER_MAJOR).$(REFERENCE_COMPILER_MINOR) Build $(REFERENCE_COMPILER_BUILD), but you have version $(COMPILER_MAJOR).$(COMPILER_MINOR) Build $(COMPILER_BUILD))
else ifneq ($(COMPILER_BUILD),$(REFERENCE_COMPILER_BUILD))
	$(info !!! You are not using the reference compiler version !!!)
	$(info Reference compiler version is $(REFERENCE_COMPILER_MAJOR).$(REFERENCE_COMPILER_MINOR) Build $(REFERENCE_COMPILER_BUILD), but you have version $(COMPILER_MAJOR).$(COMPILER_MINOR) Build $(COMPILER_BUILD))
endif

