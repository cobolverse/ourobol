# Roadmap

Each item is refused today with a message that names it.

1. **Decimals**: `PIC 9V99`, `P`, decimal literals, `ROUNDED`, and
   quotients inside expressions (fixed-point intermediates).
2. **Binary and packed usages**: `COMP`, `COMP-3`, `COMP-5`, `BINARY`.
3. **Edited pictures**: `Z`, `*`, `,`, `.`, `+`, `-`, `CR`, `DB`, `B`, `0`, `/`.
4. **String handling**: `STRING`, `UNSTRING`, `INSPECT`, intrinsic functions.
5. **`CALL`** and `LINKAGE SECTION`, `EXIT PROGRAM`, nested programs.
6. **More files**: `ORGANIZATION SEQUENTIAL`, `RELATIVE`, `INDEXED`, `I-O`,
   `WRITE ... ADVANCING`.
7. **Tables**: `INDEXED BY`, `SET` on indexes, `SEARCH`, `OCCURS DEPENDING ON`.
8. **Syntax**: free format, continuation lines, `COPY`, qualification
   (`OF`/`IN`), abbreviated combined relations (`A = 1 OR 2`), `EVALUATE
   ... ALSO`, `PERFORM VARYING ... AFTER`, `ON SIZE ERROR`, `INITIALIZE`.
9. **Bootstraps**: cobol2rust (iladin/cobol2rust#10) and ferrobol
   (iladin/ferrobol#6).
