PRODUCT = fujinet.lib
PLATFORMS += adam
PLATFORMS += apple2
PLATFORMS += atari
PLATFORMS += atari5200
PLATFORMS += c64
PLATFORMS += coco
PLATFORMS += coleco
PLATFORMS += h89-cpm
PLATFORMS += h89-hdos
PLATFORMS += lynx
PLATFORMS += model2
PLATFORMS += msdos
PLATFORMS += msx
PLATFORMS += nes
PLATFORMS += pmd85
PLATFORMS += s100-cpm
PLATFORMS += trs80m1
PLATFORMS += zxspectrum

# You can run 'make <platform>' to build for a specific platform,
# or 'make <platform>/<target>' for a platform-specific target.
# Example shortcuts:
#   make coco        → build for coco
#   make apple2/disk → build the 'disk' target for apple2

# SRC_DIRS may use the literal %PLATFORM% token.
# It expands to the chosen PLATFORM plus any of its combos.
SRC_DIRS = common bus/%PLATFORM% bus/%PLATFORM%/unapi
INCLUDE_DIRS = include bus/%PLATFORM%
RELEASE_INCLUDES = $(wildcard include/*.h include/*.inc)
CFLAGS = -DBUILD_$(PLATFORM_UC)

# Define extra dirs ("combos") that expand with a platform.
# Format: platform+=combo1,combo2
PLATFORM_COMBOS = \
  atari5200+=fujiversal \
  coleco+=fujiversal,fujimail \
  h89-cpm+=h89 \
  h89-hdos+=h89 \
  h89+=fujiversal,portslip \
  model2+=fujiversal \
  msdos+=fujiversal \
  msx+=fujiversal \
  nes+=fujiversal \
  s100-cpm+=s100,fujiversal,portslip \
  trs80m1+=fujiversal,portslip \
  zxspectrum+=fujiversal,fujimail

include makefiles/toplevel-rules.mk

# If you need to add extra platform-specific steps, do it below:
#   coco/r2r:: coco/custom-step1
#   coco/r2r:: coco/custom-step2
# or
#   apple2/disk: apple2/custom-step1 apple2/custom-step2

RELEASE_VERSION ?= $(shell awk '/FNLIB_VERSION_FULL/{ gsub(/"/, "", $$3); print $$3 }' include/fujinet-version.h)

.PHONY: testing tests ifdef-check

# The tests link the library from r2r/, so build it first.
testing tests: all
	$(MAKE) -C testing clean all

testing/%: %
	$(MAKE) -C testing $*/clean $*

ifdef-check:
	python3 testing/check_no_build_ifdefs.py include common
