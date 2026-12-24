#!/bin/sh
# tools/make-expected.sh [COBC] - regenerate tests/NAME.out and NAME.rc by
# running each test under GnuCOBOL (the reference), then check that
# gcobol agrees when it is installed (with the flags in tests/NAME.gcobol,
# if there is one). Run it in the Docker image of
# tools/Dockerfile: `make expected`.
ROOT=$(cd "$(dirname "$0")/.." && pwd)
COBC=${1:-cobc}
GCOBOL=${GCOBOL:-gcobol-16}
for src in "$ROOT"/tests/*.cob; do
    name=$(basename "$src" .cob)
    dir="$ROOT/build/expect/$name"
    rm -rf "$dir"; mkdir -p "$dir"
    # tests/NAME.cobc: extra cobc flags (-fstatic-call for C calls)
    cflags=
    [ -f "${src%.cob}.cobc" ] && cflags=$(cat "${src%.cob}.cobc")
    $COBC -x $cflags -o "$dir/prog" "$src" 2>&1 | grep -v -e FORTIFY -e 'previous def'
    (cd "$dir" && timeout 10 ./prog > "$ROOT/tests/$name.out"; echo $? > rc)
    if [ "$(cat "$dir/rc")" = 0 ]; then
        rm -f "$ROOT/tests/$name.rc"
    else
        cp "$dir/rc" "$ROOT/tests/$name.rc"
    fi
    if command -v "$GCOBOL" > /dev/null; then
        mkdir -p "$dir/g"
        # tests/NAME.gcobol: extra gcobol flags (-dialect gnu for level 78)
        gflags=
        [ -f "${src%.cob}.gcobol" ] && gflags=$(cat "${src%.cob}.gcobol")
        $GCOBOL $gflags -o "$dir/g/prog" "$src"
        (cd "$dir/g" && timeout 10 ./prog > out; echo $? > rc)
        if ! cmp -s "$dir/g/out" "$ROOT/tests/$name.out" ||
           ! cmp -s "$dir/g/rc" "$dir/rc"; then
            echo "NOTE $name: gcobol and GnuCOBOL disagree"
            diff "$ROOT/tests/$name.out" "$dir/g/out" | head | sed 's/^/    /'
        fi
    fi
done
