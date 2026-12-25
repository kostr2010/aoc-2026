# Check that this makefile is root
ifneq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should be the root makefile)
endif

# Warn about unset variables
MAKEFLAGS += --warn-undefined-variables

# Configure cbuild
OUTDIR=.out
CC=cc
C_STANDARD=c11
BUILD_TYPE=DEBUG
C_SAFEGUARDS=ON
C_SANITIZERS=ASAN

include $(CURDIR)/cbuild/build.mk

CFLAGS += -I $(CURDIR)

########
# 2026 #
########

$(OUTDIR)/2026/%/main: $(OUTDIR)/2026/%/main.o
	$(CC) $(CFLAGS) -o $@ $<

SOLUTIONS_2026=$(wildcard $(CURDIR)/2026/*)
TARGETS_SOLUTIONS_2026=$(SOLUTIONS_2026:$(CURDIR)/2026/%=aoc/2026/%)

aoc/2026/%: $(OUTDIR)/2026/%/main
	$(info Testing solution for 2026 day $*)
	$<

aoc/2026: $(TARGETS_SOLUTIONS_2026)
	$(info All solutions for 2026 pass!)

# Keep intermediate files
.SECONDARY:

clean:
	rm -rf $(OUTDIR)

.PHONY : clean
