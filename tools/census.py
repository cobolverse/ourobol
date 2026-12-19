#!/usr/bin/env python3
"""tools/census.py DIR [MILESTONE ...] - which programs in DIR use what.

The refusal tally (tools/demand.sh) only sees the first thing ourobol
refuses in each program, and the DATA DIVISION comes first, so it hides
everything after. This counts, with regular expressions over the source,
how many programs use each feature on the roadmap at all. It is a
census, not a parser: a count can be off by a program or two.

With MILESTONE arguments (each a list of feature keys joined by "|", in
the order they would be built), it also prints how many programs would
need nothing that is not built yet after each one.

    tools/census.py build/demand decimals strings 'packed|binary'
"""
import glob
import re
import sys

FEATURES = {
    'seqfiles': ('files without ORGANIZATION LINE SEQUENTIAL',
                 r'\bSELECT\b(?![^.]*LINE\s+SEQUENTIAL)'),
    'sort': ('SORT', r'\bSORT\b'),
    'decimals': ('a V in a PICTURE', r'\bPIC(?:TURE)?\s+(?:IS\s+)?S?[9()0-9]*V'),
    'packed': ('PACKED-DECIMAL or COMP-3', r'PACKED-DECIMAL|\bCOMP-3\b'),
    'binary': ('BINARY, COMP, COMP-5, BINARY-CHAR and the like',
               r'\bBINARY\b|BINARY-(?:CHAR|SHORT|LONG|DOUBLE)|\bCOMP-5\b|\bCOMP\b'),
    'thru88': ('level 88 VALUE ... THRU', r'\b88\b[^.]*\bTHRU\b'),
    'strings': ('STRING, UNSTRING or INSPECT',
                r'(?<![-A-Z])(?:STRING|UNSTRING|INSPECT)\b'),
    'calls': ('CALL or several programs', r'\bCALL\b|\bEND\s+PROGRAM\b'),
    'classes': ('SPECIAL-NAMES CLASS', r'\bCLASS\b'),
    'edited': ('edited PICTUREs', None),
    'rounded': ('ROUNDED', r'\bROUNDED\b'),
    'sizeerr': ('ON SIZE ERROR', r'\bSIZE\s+ERROR\b'),
    'search': ('SEARCH, INDEXED BY, OCCURS DEPENDING ON',
               r'\bSEARCH\b|\bINDEXED\s+BY\b|\bDEPENDING\s+ON\b'),
    'functions': ('intrinsic FUNCTIONs', r'\bFUNCTION\b'),
    'continued': ('continuation lines', None),
}


def uses(path):
    text = open(path, errors='replace').read().upper()
    lines = [l for l in text.splitlines() if len(l) < 7 or l[6] not in '*/']
    found = set()
    if any(len(l) > 6 and l[6] == '-' for l in lines):
        found.add('continued')
    code = re.sub(r'"[^"\n]*"|\'[^\'\n]*\'', '""', '\n'.join(lines))
    for key, (_, rx) in FEATURES.items():
        if rx and re.search(rx, code):
            found.add(key)
    for pic in re.findall(r'\bPIC(?:TURE)?\s+(?:IS\s+)?(\S+?)\.?(?=\s|$)', code):
        if re.search(r'[Z*+\-$,B/]|CR|DB|(?<![0-9(])\.', pic):
            found.add('edited')
    return found


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    paths = sorted(p for ext in ('cob', 'cbl', 'CBL')
                   for p in glob.glob(f'{sys.argv[1]}/*.{ext}'))
    if not paths:
        sys.exit(f'no programs in {sys.argv[1]}')
    used = [uses(p) for p in paths]
    n = len(used)
    print(f'{n} programs')
    for key, (name, _) in FEATURES.items():
        c = sum(key in u for u in used)
        print(f'{c:6d} {100 * c / n:5.1f}%  {key:9s} {name}')
    built = set()
    for step in sys.argv[2:]:
        keys = step.split('|')
        bad = [k for k in keys if k not in FEATURES]
        if bad:
            sys.exit(f'unknown feature: {", ".join(bad)}')
        built |= set(keys)
        c = sum(u <= built for u in used)
        print(f'after {step:20s} {c:6d} {100 * c / n:5.1f}% need nothing more')


main()
