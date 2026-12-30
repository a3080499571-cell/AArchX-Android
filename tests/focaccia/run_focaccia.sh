#!/usr/bin/env bash
# Run the Focaccia symbolic validation against AArchX single-step execution.
#
#   tests/focaccia/run_focaccia.sh <obj-dir> [focaccia-src]
#
# <obj-dir> holds the already-built translator objects (*.o) of this tree.
# focaccia-src defaults to $FOCACCIA_SRC or /tmp/focaccia-main.
# Exits 0 iff no CONFIRMED symbolic mismatch and no fxstep error.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
root="$(cd "$here/../.." && pwd)"
obj="${1:?usage: run_focaccia.sh <obj-dir> [focaccia-src]}"
fc="${2:-${FOCACCIA_SRC:-/tmp/focaccia-main}}"

cc="${CLANG:-clang}"
"$cc" -target aarch64-linux-gnu -march=armv8.1-a -O2 -I"$root/include" \
    "$here/fxstep.c" "$obj"/*.o -o "${TMPDIR:-/tmp}/fxstep" -lm -lpthread

out="${TMPDIR:-/tmp}/focaccia"
mkdir -p "$out"
python3 "$here/gen_corpus.py" "$out/corpus.txt"
"${TMPDIR:-/tmp}/fxstep" "$out/corpus.txt" > "$out/cases.jsonl" 2>"$out/fxstep.err"
errors=$(grep -c '"error"' "$out/cases.jsonl" || true)
if [ "$errors" != "0" ]; then
    echo "fxstep reported $errors errors:"
    grep '"error"' "$out/cases.jsonl" | head -5
    exit 1
fi
python3 "$here/focaccia_check.py" "$fc" "$out/cases.jsonl"
echo "FOCACCIA OK"
