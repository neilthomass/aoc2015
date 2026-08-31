# Advent of Code 2015
#
#   make 01           build and run day 01          <- the daily loop
#   make dbg/01       build with UBSan and debug info, then run
#   make all          wipe everything, rebuild, and run every day
#   make compile      compile every day, run nothing
#   make clean        remove build artifacts
#
# Layout:
#   days/NN.cpp       one file per puzzle, just part1 and part2
#   inputs/NN.txt     puzzle input
#   aoc.h             the include, the helpers, and main()
#   build/NN          compiled binaries
#
# AOC_ROOT is baked in as an absolute path and each binary works out its own
# input from its filename, so the binaries run correctly from any directory and
# every day compiles with identical flags -- which is what keeps the shared
# precompiled header valid.

CXX   := clang++
STD   := c++23
WARN  := -Wall -Wextra -Wno-sign-compare -Wno-unused-parameter
OPT   := -O2
ROOT  := $(abspath .)
BUILD := build
PCH   := aoc.h.gch

# Homebrew keeps openssl keg-only, so its headers and libs need explicit paths.
# Hardcoded rather than `shell brew --prefix` to keep ~200ms off every build.
OPENSSL := /opt/homebrew/opt/openssl@3

CXXFLAGS := -std=$(STD) $(WARN) -I$(ROOT)/compat -I$(ROOT) -I$(OPENSSL)/include -DAOC_ROOT='"$(ROOT)"'
LDLIBS   := -L$(OPENSSL)/lib -lcrypto

DAYS := $(basename $(notdir $(wildcard days/[0-9][0-9].cpp)))

# Note: this target is deliberately not called `build` -- that is the name of
# the output directory, and a phony target sharing it turns the `| $(BUILD)`
# order-only prerequisites into a circular dependency, which make drops, which
# leaves the directory uncreated and the link failing with errno=2.
.PHONY: all compile run clean pch $(DAYS)
.DEFAULT_GOAL := all

# The full sweep: throw away every artifact, rebuild from scratch, run each day
# in order. Recursive so that clean is fully finished before anything is built
# again -- ordinary prerequisites would leave that up to make's scheduling.
all:
	@$(MAKE) --no-print-directory clean
	@$(MAKE) --no-print-directory run

# Compile every day, run nothing.
compile: $(addprefix $(BUILD)/,$(DAYS))
ifeq ($(DAYS),)
	@echo "no days yet -- run ./fetch.sh <day> to scaffold one"
endif

# Run every day that compiled. A failing day is reported and the sweep carries
# on, so one broken puzzle doesn't hide the results of the other twenty-four.
run: compile
	@failed=""; \
	for day in $(DAYS); do \
	    echo "=== day $$day ==="; \
	    $(BUILD)/$$day; rc=$$?; \
	    if [ $$rc -ne 0 ]; then \
	        echo "    day $$day exited $$rc"; \
	        failed="$$failed $$day"; \
	    fi; \
	done; \
	if [ -n "$$failed" ]; then echo; echo "failed:$$failed"; exit 1; fi

$(BUILD):
	@mkdir -p $(BUILD)

# Precompiling the standard library once takes a day's build from ~0.9s to
# ~0.4s. GCC picks aoc.h.gch up automatically for `#include "aoc.h"`, and
# silently falls back to the real header if it is stale or flags don't match.
pch: $(PCH)

$(PCH): aoc.h
	@echo "  pch  aoc.h"
	@$(CXX) $(CXXFLAGS) $(OPT) -x c++-header aoc.h -o $@

$(BUILD)/%: days/%.cpp $(PCH) | $(BUILD)
	@echo "  cc   $< -> $@"
	@$(CXX) $(CXXFLAGS) $(OPT) $< -o $@ $(LDLIBS)

# `make 01` -- the daily loop: build just this day, then run it.
$(DAYS): %: $(BUILD)/%
	@$<

# `make dbg/01` -- unoptimized, with UBSan and debug info. Reach for this when
# an answer is wrong or a run crashes; it catches OOB indexing and overflow.
dbg/%: days/%.cpp | $(BUILD)
	@$(CXX) $(CXXFLAGS) -g -O0 -fsanitize=undefined $< -o $(BUILD)/$*-dbg $(LDLIBS)
	@$(BUILD)/$*-dbg

clean:
	@rm -rf $(BUILD) $(PCH) a.out
