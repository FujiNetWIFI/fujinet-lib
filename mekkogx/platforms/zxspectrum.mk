EXEC_SUFFIX = .tap
LIBRARY = $(R2R_PD)/$(PRODUCT_BASE).$(PLATFORM).lib
# 0 for a project that writes its own tape
CREATE_APP_ZXSPECTRUM ?= 1

MWD := $(realpath $(dir $(lastword $(MAKEFILE_LIST)))..)
include $(MWD)/common.mk
include $(MWD)/toolchains/z88dk.mk

# A program is a tape: a BASIC loader and the code at 32768.
ZXSPECTRUM_FLAGS = +zx
CFLAGS += $(ZXSPECTRUM_FLAGS)
LDFLAGS += $(ZXSPECTRUM_FLAGS)
ifeq ($(IS_LIBRARY)$(CREATE_APP_ZXSPECTRUM),01)
  LDFLAGS += -create-app
endif

# appmake writes the .tap beside the binary, so the binary may not be the .tap.
define link-bin
  $(LD) $(LDFLAGS) $2 $(LIBS) -o $(1:.tap=.bin)
endef

r2r:: $(BUILD_EXEC) $(BUILD_LIB) $(R2R_EXTRA_DEPS)
	make -f $(PLATFORM_MK) $(PLATFORM)/r2r-post
