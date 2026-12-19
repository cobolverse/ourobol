#!/bin/sh
# tools/demand.sh [-o OURO] DIR - the refusal tally (docs/ROADMAP.md,
# milestone 1). Compiles every *.cob, *.cbl and *.CBL in DIR with an
# ourobol compiler binary (default build/ouro) and prints how many
# programs stop on each refusal, most common first, with the tokens it
# stopped at most often. Programs it accepts are built with cc too, so a
# compiler bug in the C shows up as "cc failed", not as accepted.
ROOT=$(cd "$(dirname "$0")/.." && pwd)
OURO=$ROOT/build/ouro
if [ "$1" = "-o" ]; then OURO=$2; shift 2; fi
case $OURO in /*) ;; *) OURO=$(pwd)/$OURO ;; esac
DIR=${1:?usage: tools/demand.sh [-o OURO] DIR}
CC=${CC:-cc}
WORK=$ROOT/build/demand-work
rm -rf "$WORK"; mkdir -p "$WORK"
LOG=$WORK/results.tsv
: > "$LOG"
total=0
for src in "$DIR"/*.cob "$DIR"/*.cbl "$DIR"/*.CBL; do
    [ -f "$src" ] || continue
    total=$((total + 1))
    d=$WORK/p
    rm -rf "$d"; mkdir -p "$d"
    cp "$src" "$d/ouro-in.cob"
    if (cd "$d" && timeout 30 "$OURO" > out.log 2>&1); then
        if $CC -O0 -w -I "$ROOT/rt" -o "$d/prog" "$d/ouro-out.c" \
                > /dev/null 2>&1; then
            printf 'accepted\t-\n' >> "$LOG"
        else
            printf 'cc failed on the generated C\t-\n' >> "$LOG"
        fi
        continue
    fi
    line=$(grep -m1 '^ourobol:' "$d/out.log")
    [ -n "$line" ] || line="ourobol: no message (exit or crash)"
    # "ourobol: line 12: MESSAGE (at TOKEN)" -> MESSAGE<TAB>TOKEN
    printf '%s\n' "$line" | sed -e 's/^ourobol: line [0-9]*: //' \
        -e 's/ (at \(.*\))$/\t\1/' -e '/\t/!s/$/\t-/' >> "$LOG"
done
echo "$total programs"
# Messages, most common first, each with its three most common tokens.
cut -f1 "$LOG" | sort | uniq -c | sort -k1,1nr -k2 | while read -r n msg; do
    toks=$(awk -F '\t' -v m="$msg" '$1 == m && $2 != "-" { print $2 }' "$LOG" |
        sort | uniq -c | sort -k1,1nr -k2 | head -3 |
        awk '{ printf "%s%s (%d)", (NR > 1 ? ", " : ""), $2, $1 }')
    if [ -n "$toks" ]; then
        printf '%6d  %s  [at %s]\n' "$n" "$msg" "$toks"
    else
        printf '%6d  %s\n' "$n" "$msg"
    fi
done
