#------------------------------------------------------------------------------
# Include path
#------------------------------------------------------------------------------
INCLUDE_DIR  += -IMrvlDefinition/
INCLUDE_DIR  += -IMrvlDefinition/ErrorCode/
INCLUDE_DIR  += -IShare/Inc
INCLUDE_DIR  += -IShare/
INCLUDE_DIR  += -IShare/Tcg/
INCLUDE_DIR  += -IShare/Ftl/
#------------------------------------------------------------------------------
# Object file list
#------------------------------------------------------------------------------
TCG_OBJS  =
ifeq ($(_CPU_FUNC_), EXTRA_MAIN)
	ifeq ($(_TCG_), 1)
		TCG_OBJS  += $(OBJ_DIR)/Share/Tcg/Tcg.o
		TCG_OBJS  += $(OBJ_DIR)/Share/Tcg/TcgTbl.o
	endif
endif

ifneq ($(filter $(_CPU_FUNC_), HOST_MAIN ADMIN_MAIN LUT_MAIN MEDIA_MAIN), )
# TCG_OBJS  += $(OBJ_DIR)/Share/Tcg/EncryptedBootVerify.o
endif
