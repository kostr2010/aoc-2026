# Check that this makefile is root
ifneq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should be the root makefile)
endif

# Warn about unset variables
MAKEFLAGS += --warn-undefined-variables

OUTDIR = .out
CFLAGS = -I $(CURDIR) -std=c11 -Wpedantic -pedantic-errors -Wall -Wextra -Werror

$(OUTDIR)/%.o : $(CURDIR)/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -fPIC -c -o $@ $<

$(OUTDIR)/% : $(OUTDIR)/%.o
	$(CC) $(CFLAGS) -o $@ $<

day1: $(OUTDIR)/1/main
	$<

day2: $(OUTDIR)/2/main
	$<

# Keep intermediate files
.SECONDARY:

clean:
	rm -rf $(OUTDIR)

.PHONY : clean
