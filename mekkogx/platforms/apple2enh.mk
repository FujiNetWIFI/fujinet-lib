# Same as apple2, but named apple2enh so that cc65 gets that target.
# override keeps common.mk from taking the platform name from apple2.mk.
override PLATFORM_MK := $(lastword $(MAKEFILE_LIST))
include $(dir $(PLATFORM_MK))apple2.mk
