# -----------------------------------------------------------------------------
#
# Copyright (c) 2020 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

#------------------------------------------------------------------------------
# BUILD output files
#------------------------------------------------------------------------------
ifeq ($(_LOADER_),)
    SF_PATH = Build/Scatters/$(CLUSTER_ID)
else ifeq ($(_LOADER_), SBL)
    SF_PATH = SBL
else
    SF_PATH = Loader
endif

#------------------------------------------------------------------------------
# Preprocess scatter files
#------------------------------------------------------------------------------
# When aborting a Build, the compiler sometimes creates unfinished .o and .d files with a correct timestamp. Therefore .tmp versions of both files are created as Intermediate step.
$(SF_FILE) : $(subst $(INTERMEDIATE_DIR),$(SF_PATH),$(SF_FILE))
	@echo Preprocessing : $<
#	@echo $(C_DEFINES) $(SECTION_ADDRESS) > $@.via
#	@armcc --depend=$(subst .sf,.d.tmp,$@) --depend_target=$@ --via $@.via --depend_format=unix --no_depend_system_headers -E $(C_DEFINES) -I$(INTERMEDIATE_DIR) $< -o $@
	@$(COMPILE) --target=arm-arm-none-eabi -mcpu=cortex-r8 -MMD -xc -E $(C_DEFINES) $(INCLUDE_DIR) $< -o $@
#	@python $(BUILD_DIR)/MvCopy.py "$(subst .sf,.d.tmp,$@)" "$(subst .sf,.d,$@)"
#	@python $(BUILD_DIR)/DelTool.py "$(subst .sf,.d.tmp,$@)"

-include ${SF_FILE:.sf=.d}
