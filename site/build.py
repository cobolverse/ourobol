#!/usr/bin/env python3
"""Build the GitHub Pages site: python3 site/build.py [--out _site]

Needs a bootstrapped ourobol (`make` or `make BOOT=cobc` leaves build/stage2.c) and
Emscripten: the page runs ourobol, compiled by ourobol, as WebAssembly. The programs on
the page are tests, and their output is the output the tests expect.
"""
import argparse
import json
import pathlib
import shutil
import subprocess

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parent
PAGE = ["index.html", "kit.css", "theme.css", "kit.js", "app.js", "worker.js", "fonts"]
EXAMPLES = [
    ("06_control", "PERFORM, EVALUATE and GO TO"),
    ("05_tables", "Tables"),
    ("13_decimals", "Decimal arithmetic"),
    ("18_strings", "STRING, UNSTRING, INSPECT"),
    ("17_usage_bytes", "How each USAGE is stored"),
    ("fail/decimal", "Something it refuses"),
]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default="_site")
    out = pathlib.Path(ap.parse_args().out)
    shutil.rmtree(out, ignore_errors=True)
    (out / "data").mkdir(parents=True)
    for name in PAGE:
        (shutil.copytree if (HERE / name).is_dir() else shutil.copy)(HERE / name, out / name)

    # The generated main() is one huge function of computed gotos. Plain -O0 gives it a
    # WebAssembly local per temporary, past the 50,000 Chrome allows, and the full
    # optimizer spends minutes on it. -O1 code generation without the LLVM passes
    # shares locals and is quick. Linking at -O0 skips wasm-opt, which is slow here too.
    obj = out / "ouro.o"
    subprocess.run(["emcc", "-O1", "-Xclang", "-disable-llvm-passes", "-w", "-I", ROOT / "rt",
                    "-c", ROOT / "build/stage2.c", "-o", obj], check=True)
    subprocess.run(["emcc", "-O0", obj, "-o", out / "ouro.mjs",
                    "-sMODULARIZE", "-sEXPORT_ES6", "-sINVOKE_RUN=0", "-sALLOW_MEMORY_GROWTH", "-sENVIRONMENT=worker",
                    "-sEXPORTED_RUNTIME_METHODS=FS,callMain"], check=True)
    obj.unlink()

    source = ROOT / "src/ourobol.cob"
    shutil.copy(source, out / "data/ourobol.cob")
    shutil.copy(ROOT / "build/stage2.c", out / "data/stage2.c")
    examples = []
    for name, title in EXAMPLES:
        path = ROOT / "tests" / (name + ".cob")
        expected = path.with_suffix(".out")
        examples.append({"title": title, "source": path.read_text(),
                         "output": expected.read_text() if expected.exists() else "Nothing: ourobol doesn't compile it.\n"})
    commit = subprocess.run(["git", "rev-parse", "HEAD"], cwd=ROOT, capture_output=True, text=True).stdout.strip()
    (out / "data/site.json").write_text(json.dumps(
        {"commit": commit, "lines": len(source.read_text().splitlines()), "examples": examples}))
    print(f"built {out}")


if __name__ == "__main__":
    main()
