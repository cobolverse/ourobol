# ourobol: a COBOL compiler written in COBOL.
#
#   make            bootstrap with gcobol 16, then self-host to a fixpoint
#   make test       run tests/ through the self-built compiler
#   make expected   regenerate tests/*.out with GnuCOBOL (checks gcobol too)
#   make ddc        bootstrap with every compiler in BOOTS; all must agree
#   make demand     what stops N crustsmith programs (docs/ROADMAP.md)
#
# BOOT picks the stage-0 compiler: gcobol (default), cobc, or cobasm with
# COBASM=path/to/cobasm.py.

CC      ?= cc
CFLAGS  ?= -O2 -w
GCOBOL  ?= gcobol-16
COBC    ?= cobc
COBASM  ?= ../cobasm/cobasm.py
BOOT    ?= gcobol
BOOTS   ?= gcobol cobc
SRC     := src/ourobol.cob
B       := build

all: $(B)/ouro

# Stage 0: a COBOL compiler someone else wrote builds ourobol.
$(B)/stage0-gcobol: $(SRC)
	@mkdir -p $(B)
	$(GCOBOL) -o $@ $(SRC)

$(B)/stage0-cobc: $(SRC)
	@mkdir -p $(B)
	$(COBC) -x -o $@ $(SRC) 2>&1 | grep -v -e FORTIFY -e 'previous def' || true
	@test -x $@

$(B)/stage0-cobasm: $(SRC)
	@mkdir -p $(B)
	python3 $(COBASM) -o $@ $(SRC)

# Stage 1: stage 0 translates ourobol to C, and cc builds that.
$(B)/stage1.c: $(B)/stage0-$(BOOT) $(SRC)
	bin/ourobol-c $(B)/stage0-$(BOOT) $(SRC) $@

$(B)/stage1: $(B)/stage1.c rt/ouro.h
	$(CC) $(CFLAGS) -I rt -o $@ $(B)/stage1.c

# Stage 2: ourobol translates itself. It must say exactly what stage 0
# said, or one of the two compilers is wrong.
$(B)/stage2.c: $(B)/stage1 $(SRC)
	bin/ourobol-c $(B)/stage1 $(SRC) $@
	cmp $(B)/stage1.c $@
	@echo "fixpoint: stage 1 and stage 2 C are identical"

$(B)/ouro: $(B)/stage2.c rt/ouro.h
	$(CC) $(CFLAGS) -I rt -o $@ $(B)/stage2.c

test: $(B)/ouro
	tools/run-tests.sh $(B)/ouro

expected:
	tools/make-expected.sh $(COBC)

# Diverse double-compiling: every bootstrap compiler must lead to the
# same stage-1 C.
ddc: $(B)/ouro
	@for b in $(BOOTS); do \
	    $(MAKE) --no-print-directory $(B)/stage0-$$b || exit 1; \
	    bin/ourobol-c $(B)/stage0-$$b $(SRC) $(B)/ddc-$$b.c || exit 1; \
	    cmp $(B)/stage2.c $(B)/ddc-$$b.c || exit 1; \
	    echo "$$b: same C as the self-built compiler"; \
	done

# The refusal tally and census over crustsmith seeds 1..N. NARROW is
# crustsmith with every switch off that it has; DEMAND_FLAGS= for its
# full mix.
CRUSTSMITH   ?= crustsmith
N            ?= 500
NARROW       := --no-files --no-sort --no-binary --no-conditions \
                --no-calls --no-class-names
DEMAND_FLAGS ?= $(NARROW)
demand: $(B)/ouro
	rm -rf $(B)/demand && mkdir -p $(B)/demand
	$(CRUSTSMITH) --seed 1 --programs $(N) --outdir $(B)/demand \
	    $(DEMAND_FLAGS) > /dev/null
	tools/demand.sh $(B)/demand
	python3 tools/census.py $(B)/demand strings decimals 'packed|binary|thru88'

clean:
	rm -rf $(B)

.PHONY: all test expected ddc demand clean
