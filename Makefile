# Check that this makefile is root
ifneq ($(words $(MAKEFILE_LIST)), 1)
$(error This makefile should be the root makefile)
endif

# Warn about unset variables
MAKEFLAGS += --warn-undefined-variables

OUTDIR = .out
CFLAGS = -I $(CURDIR) \
-std=c11 \
-Wpedantic \
-pedantic-errors \
-Wall \
-Wextra \
-Werror \
-O0 \
-g \
-ggdb \
-fsanitize=undefined \
-fsanitize=shift \
-fsanitize=shift-exponent \
-fsanitize=shift-base \
-fsanitize=integer-divide-by-zero \
-fsanitize=unreachable \
-fsanitize=vla-bound \
-fsanitize=null \
-fsanitize=signed-integer-overflow \
-fsanitize=bounds \
-fsanitize=alignment \
-fsanitize=object-size \
-fsanitize=float-divide-by-zero \
-fsanitize=float-cast-overflow \
-fsanitize=nonnull-attribute \
-fsanitize=returns-nonnull-attribute \
-fsanitize=bool \
-fsanitize=enum \
-fsanitize=vptr \
-fsanitize=pointer-overflow \
-fsanitize=builtin \
-fsanitize=address \
-fsanitize-address-use-after-scope \
-fsanitize=pointer-compare \
-fsanitize=pointer-subtract \
-fsanitize=leak

$(OUTDIR)/%.o : $(CURDIR)/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -fPIC -c -o $@ $<

$(OUTDIR)/% : $(OUTDIR)/%.o
	$(CC) $(CFLAGS) -o $@ $<

day% : $(OUTDIR)/%/main
	$<

# Keep intermediate files
.SECONDARY:

clean:
	rm -rf $(OUTDIR)

.PHONY : clean
