.PHONY: default all clean run
default: all

SHELL := bash
ROOT  := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))

# Platform-specific
ifeq ($(OS),Windows_NT)
	path = $(ROOT)$1
	dll  = $(1).dll
	exe  = $(1).exe

	CC := clang -g -Og -Wall -Wextra -Iinclude -Ilib -D_CRT_SECURE_NO_WARNINGS
else ifeq ($(shell uname -s),Linux)
	path = $(ROOT)$1
	dll  = $(dir $1)lib$(notdir $1).so
	exe  = $(1)

	CC := clang -g -Og -Wall -Wextra -Iinclude -Ilib -fvisibility=hidden -fPIC -Wl,-R,$(call path,build)
else
	$(error Unknown platform $(OS))
endif

# Gets all filenames from a glob expression without their file extensions
GLOBNAMES = $(sort $(foreach GLOBPATH,$(wildcard $1),$(lastword $(subst /, ,$(basename $(GLOBPATH))))))

# Get day information
$(eval INPUTS=$(call GLOBNAMES,src/??.c src/??-1.c src/??-2.c))
LAST_DLL = $(lastword $(INPUTS))
LAST_DAY = $(patsubst %-1,%,$(patsubst %-2,%,$(LAST_DLL)))

define build_solution
ALL_DLLS   += $(call dll,build/$1)
ALL_INPUTS += input/$1.txt

$(call dll,build/$1): src/$1.c include/*.h $(call dll,build/aoc)
	$$(info Compiling $$@...)
	@$(CC) -shared -DAOC_DAY=$(patsubst 0%,%,$(patsubst %-1,%,$(patsubst %-2,%,$1))) \
		src/$1.c -Lbuild -laoc -o $(call dll,build/$1) > /dev/null

input/$1.txt:
	$$(info Downloading $$@...)
	@python3 $(call path,../get_input.py) -q 2026 $1
endef

$(foreach INPUT,$(INPUTS),$(eval $(call build_solution,$(INPUT))))

$(call dll,build/aoc): include/aoc.h lib/*.h
	$(info Compiling $@...)
	@$(CC) -shared -DAOC_IMPLEMENTATION -xc $< -o $@ >/dev/null

$(call exe,build/main): src/main.c $(call dll,build/aoc)
	$(info Compiling $@...)
	@$(CC) $< -Lbuild -laoc -o $@

$(call exe,build/test): src/test.c include/*.h $(call dll,build/aoc)
	$(info Compiling $@...)
	@$(CC) $< -Lbuild -laoc -o $@

all: $(ALL_INPUTS) $(ALL_DLLS) $(call exe,build/main) $(call exe,build/test)

clean:
	@rm build/*

run: $(call exe,build/main) $(call dll,build/$(LAST_DLL)) input/$(LAST_DAY).txt
	@pushd build >/dev/null && ./$(call exe,main $(LAST_DAY)) && popd >/dev/null
