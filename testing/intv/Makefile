# Build the Intellivision test cart. IntyBASIC and as1600 are not part of
# the fujinet-lib platform build, but both are in defoogi:
#
#   defoogi make -C testing/intv
#
# Needs IntyBASIC 1.5.2 or later (OPTION MAP) and as1600. defoogi has it
# as intybasic-1.5; its plain intybasic is 1.4.2. LIBDIR holds
# intybasic_prologue.asm / intybasic_epilogue.asm for that version and
# defaults to defoogi's copy. Outside defoogi, point both at an IntyBASIC
# checkout:
#   make INTYBASIC=/path/to/intybasic LIBDIR=$HOME/Workspace/IntyBASIC/
#
#   make                 menu cart       -> $(BUILD_DIR)/intv/fnlib-test.bin + .cfg
#   make PROG=appkey     auto-run cart   -> $(BUILD_DIR)/intv/fnlib-test-appkey.bin + .cfg
# BUILD_DIR defaults to testing/build, where testing/Makefile builds.
#
BUILD_DIR ?= ../build
BUILD     := $(BUILD_DIR)/intv
INTYBASIC ?= intybasic-1.5
AS1600    ?= as1600
LIBDIR    ?= /usr/local/share/intybasic-1.5/

# Order is the menu's: key 1..9, 0, then page 2.
PROGRAMS = fujidev appkey clock devlist disk netfile net5plus network parserr qrcode html clipbord netproto wifi

TESTS = $(wildcard tests/*.t.bas)

ifdef PROG
IDX  = $(shell echo $(PROGRAMS) | tr ' ' '\n' | grep -n -x $(PROG) | cut -d: -f1)
NAME = fnlib-test-$(PROG)
AUTORUN = $(IDX)
else
NAME = fnlib-test
AUTORUN = 0
endif

.DELETE_ON_ERROR:
.PHONY: all clean

all: $(BUILD)/$(NAME).bin

$(BUILD)/config.bas: FORCE
	@mkdir -p $(BUILD)
	@echo "    CONST AUTORUN = $(AUTORUN)" > $@.new
	@cmp -s $@.new $@ && rm $@.new || mv $@.new $@

$(BUILD)/names.bas: $(TESTS) tools/genchecks.py
	@mkdir -p $(BUILD)
	python3 tools/genchecks.py $(BUILD) $(TESTS)

# IntyBASIC has no include path, but INCLUDE falls back to the library path:
# use the build dir as that, so main.bas finds the generated files there.
# 1.4.2 has no banking and too few 16-bit variables, and says only the latter.
$(BUILD)/$(NAME).asm: main.bas harness.bas fnlib.bas fnnet.bas $(BUILD)/names.bas $(BUILD)/config.bas
	@v=$$($(INTYBASIC) 2>&1 | sed -n 's/.*compiler v\([0-9.]*\).*/\1/p'); \
	printf '1.5.2\n%s\n' "$$v" | sort -V -C || \
	{ echo "Needs IntyBASIC 1.5.2 or later; $(INTYBASIC) is $${v:-not found}" >&2; exit 1; }
	cp $(LIBDIR)/intybasic_prologue.asm $(LIBDIR)/intybasic_epilogue.asm $(BUILD)/
	$(INTYBASIC) main.bas $@ $(BUILD)/

$(BUILD)/$(NAME).bin: $(BUILD)/$(NAME).asm
	$(AS1600) -o $@ -l $(BUILD)/$(NAME).lst -s $(BUILD)/$(NAME).sym $<

FORCE:

clean:
	rm -rf $(BUILD)
