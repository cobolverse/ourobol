# Roadmap

ourobol compiles itself and the programs in `tests/`. It does not yet
compile most programs other people write, or the ones
[crustsmith](https://github.com/iladin/crustsmith) generates to test COBOL
compilers. The milestones below close that gap in the order that pays off
soonest. Anything not done yet is refused with a message that names it.

## Rules for every milestone

- `make`, `make test` and `make ddc` stay green. The fixpoint never breaks,
  not even for one commit.
- A feature lands with tests in `tests/` whose expected output comes from
  GnuCOBOL 3.2 (`make expected`). gcobol 16 must agree, or the
  disagreement is written down as a stage-0 bug, as the `DIVIDE` remainder
  one is.
- **Supporting a feature is not using it.** `src/ourobol.cob` keeps to the
  subset it uses today until every compiler in the bootstrap table can
  build the new form. Otherwise
  [cobol2rust#10](https://github.com/iladin/cobol2rust/issues/10) and
  [ferrobol#6](https://github.com/iladin/ferrobol/issues/6) never finish.
- What is still missing keeps failing loudly. A milestone that adds half
  of a feature refuses the other half by name.

## 1. Refusal tally

Know what real input asks for before building it.

- `tools/demand.sh DIR` compiles every program in `DIR` with `build/ouro`
  and prints how many programs stop on each refusal (message and token),
  most common first. `make demand N=500` fills `DIR` with crustsmith seeds
  1 to 500.
- The first counts go into this file. The tally runs again after every
  milestone, and the order below changes if the numbers say so.
- From reading crustsmith's generator: about 30% of its numeric items get
  a `V` and about 12% are `PACKED-DECIMAL`, and neither can be switched
  off. `STRING`, `UNSTRING`, `INSPECT`, `ORGANIZATION SEQUENTIAL` files,
  `SORT` and `CALL` of a second program in the same file are all in its
  statement mix. So the guess is that almost every seed stops at
  milestone 2 today. The tally checks that guess.

**Done when** `make demand N=500` runs in minutes and its table is in this
file.

## 2. Decimals

- `PIC 9V99`, `S9(n)V9(m)`, `P`, decimal literals, `ROUNDED`.
- Numbers become scaled integers. Intermediates keep the fraction of a
  quotient (in `__int128` where 64 bits is not enough), so the "quotient
  used in more arithmetic" refusal goes away.
- `MOVE` aligns on the decimal point, and `DISPLAY` prints what GnuCOBOL
  prints.

**Done when** `tests/fail/decimal.cob` and `tests/fail/quotient.cob` have
moved to `tests/` and pass, new tests cover `ROUNDED`, negative scaled
values, chains of division and decimal `MOVE` in both directions, and no
refusal is about decimals.

## 3. Packed and binary storage

- `PACKED-DECIMAL`/`COMP-3`, `BINARY`/`COMP`, `COMP-5`,
  `BINARY-CHAR`/`SHORT`/`LONG`/`DOUBLE`, with and without a `V`.
- The bytes must be GnuCOBOL's (big-endian `BINARY`, native `COMP-5`,
  sign nibbles `C`/`D`/`F`), because `REDEFINES` and group moves expose
  them.

**Done when** a test that `REDEFINES` each usage as `PIC X(n)` and prints
its bytes in hex matches GnuCOBOL, and arithmetic on every usage passes.

## 4. Edited pictures

`Z`, `*`, `,`, `.`, `+`, `-`, `CR`, `DB`, `B`, `0`, `/`, floating
insertion, `BLANK WHEN ZERO`. Needs milestone 2.

**Done when** a table of edited pictures, each given a positive, a
negative, a zero and a too-long value, prints what GnuCOBOL prints.

## 5. String statements and intrinsic functions

`STRING` (with `POINTER` and `ON OVERFLOW`), `UNSTRING` (`DELIMITED BY
[ALL]` lists, `COUNT`, `TALLYING`), `INSPECT` (`TALLYING`, `REPLACING`,
`CONVERTING`), then the common functions: `LENGTH`, `UPPER-CASE`,
`LOWER-CASE`, `TRIM`, `REVERSE`, `NUMVAL`, `MOD`, `REM`, `CURRENT-DATE`.

**Done when** each statement's tests match GnuCOBOL, including a `STRING`
that must leave the rest of its receiver alone (a bug crustsmith found in
cobol2rust).

## 6. Syntax gaps

Continuation lines, `COPY` (without `REPLACING` at first), qualification
(`OF`/`IN`), abbreviated combined relations (`A = 1 OR 2`),
`EVALUATE ... ALSO`, `PERFORM VARYING ... AFTER` and `WITH TEST AFTER`,
`ON SIZE ERROR`, `INITIALIZE`, `MOVE`/`ADD CORRESPONDING`,
`GO TO DEPENDING`, `VALUE ... THRU` on level 88. Free format last.

**Done when** each has a test, `tests/fail/abbrev.cob` has moved to
`tests/`, and the only refusals left in this group are free format and
`COPY REPLACING`.

## 7. Programs that call programs

`CALL "literal" USING` (`BY REFERENCE`, `BY CONTENT`), `LINKAGE SECTION`,
`PROCEDURE DIVISION USING`, `EXIT PROGRAM`, `GOBACK`, several programs in
one file (`END PROGRAM`), then nested programs and `IS RECURSIVE`.

This is the one design change on the list. Today a program is one C
`main` with one `PERFORM` stack. Each program becomes a C function with
its own storage and stack, and `main` calls the first one.

**Done when** a test with three programs in one file, passing items both
ways, matches GnuCOBOL, and a `CALL` of a program that is not in the file
is refused by name.

## 8. More files

`ORGANIZATION SEQUENTIAL` (fixed-length records), `WRITE ... ADVANCING`,
`OPEN I-O` with `REWRITE`, `SORT ... USING ... GIVING`, then `RELATIVE`
and `INDEXED` with `INVALID KEY`. The data files only have to work with
ourobol, not open in GnuCOBOL, so `INDEXED` can be a small B-tree in
`rt/ouro.h`.

**Done when** file tests match GnuCOBOL's output for each organization,
and crustsmith seeds with a `SORT` pass.

## 9. Tables

`INDEXED BY`, `SET` on indexes, `SEARCH`, `SEARCH ALL`,
`OCCURS DEPENDING ON`, subscripts inside subscripts.

**Done when** each has a test that matches GnuCOBOL, including
`SEARCH ALL` over a sorted table and an `OCCURS DEPENDING ON` group moved
as a whole.

## 10. Fuzzing ourobol against GnuCOBOL

Once milestones 2 to 5 are in, crustsmith gets an `ourobol` profile that
leaves out what is still refused, and `crustsmith-diff` gets ourobol as a
compiler. From then on every crustsmith seed is a test.

**Done when** 1,000 seeds of the `ourobol` profile give no DIFF and no
CRASH against GnuCOBOL 3.2, and this runs in the cross-tool CI.

## Alongside: more bootstrap compilers

The work is in the other repositories:
[cobol2rust#10](https://github.com/iladin/cobol2rust/issues/10) and
[ferrobol#6](https://github.com/iladin/ferrobol/issues/6). The part in
this repository is small: `stage0-cobol2rust` and `stage0-ferrobol` rules
in the `Makefile`, so `make ddc BOOTS="gcobol cobc cobol2rust"` works the
day cobol2rust can build ourobol.

**Done when** the bootstrap table in the README says yes for both.

## Alongside: capacity

ourobol's tables are fixed: 60,000 tokens, 4,000 data items, 3,000
paragraphs, 50 files and a 900,000-byte text heap. Each limit is refused
by name when it is hit.

**Done when** `make` prints how much of each limit ourobol's own source
uses, and a program twice ourobol's size compiles.
