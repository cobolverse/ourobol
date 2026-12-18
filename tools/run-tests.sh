#!/bin/sh
# tools/run-tests.sh [COMPILER] - compile every tests/*.cob with an ourobol
# compiler binary (default build/ouro), run it, and compare its stdout and
# exit status with tests/NAME.out and tests/NAME.rc (made by GnuCOBOL; see
# tools/make-expected.sh). Each test runs in its own empty directory.
ROOT=$(cd "$(dirname "$0")/.." && pwd)
OURO=${1:-$ROOT/build/ouro}
case $OURO in /*) ;; *) OURO=$(pwd)/$OURO ;; esac
CC=${CC:-cc}
pass=0; fail=0
for src in "$ROOT"/tests/*.cob; do
    name=$(basename "$src" .cob)
    dir="$ROOT/build/tests/$name"
    rm -rf "$dir"; mkdir -p "$dir"
    cp "$src" "$dir/ouro-in.cob"
    if ! (cd "$dir" && "$OURO" > compile.log 2>&1); then
        echo "FAIL $name (ourobol)"; sed 's/^/    /' "$dir/compile.log"
        fail=$((fail + 1)); continue
    fi
    if ! $CC -O1 -w -I "$ROOT/rt" -o "$dir/prog" "$dir/ouro-out.c" \
            > "$dir/cc.log" 2>&1; then
        echo "FAIL $name (cc)"; head -20 "$dir/cc.log" | sed 's/^/    /'
        fail=$((fail + 1)); continue
    fi
    rm -f "$dir/ouro-in.cob" "$dir/ouro-out.c"
    (cd "$dir" && timeout 10 ./prog > stdout 2>stderr; echo $? > rc)
    want_rc=0
    [ -f "$ROOT/tests/$name.rc" ] && want_rc=$(cat "$ROOT/tests/$name.rc")
    if cmp -s "$dir/stdout" "$ROOT/tests/$name.out" &&
       [ "$(cat "$dir/rc")" = "$want_rc" ]; then
        pass=$((pass + 1))
    else
        echo "FAIL $name (output)"
        diff "$ROOT/tests/$name.out" "$dir/stdout" | head -20 | sed 's/^/    /'
        echo "    exit status $(cat "$dir/rc"), want $want_rc"
        fail=$((fail + 1))
    fi
done
# tests/fail: each must be refused, with the message in NAME.err
for src in "$ROOT"/tests/fail/*.cob; do
    name=fail/$(basename "$src" .cob)
    dir="$ROOT/build/tests/$name"
    rm -rf "$dir"; mkdir -p "$dir"
    cp "$src" "$dir/ouro-in.cob"
    if (cd "$dir" && "$OURO" > compile.log 2>&1); then
        echo "FAIL $name (accepted)"; fail=$((fail + 1))
    elif grep -qF "$(cat "${src%.cob}.err")" "$dir/compile.log"; then
        pass=$((pass + 1))
    else
        echo "FAIL $name (wrong message)"; sed 's/^/    /' "$dir/compile.log"
        fail=$((fail + 1))
    fi
done
echo "$pass passed, $fail failed"
[ $fail -eq 0 ]
