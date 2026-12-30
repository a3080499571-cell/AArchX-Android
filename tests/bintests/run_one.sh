#!/usr/bin/env bash
# Decode-differential one PE from the bintests manifest.
#   run_one.sh <rel-path>   with OUT and BASE exported
# Prints "<rel>: <TOTAL line>" and any FAILOP lines.  On any failure prints
# "<rel>: FAILED at <stage> (rc=N)" and exits non-zero so xargs reports it.
set -u
rel="${1:?usage: run_one.sh <rel-path>}"
OUT="${OUT:?OUT must be set}"
BASE="${BASE:?BASE must be set}"
name=$(echo "$rel" | tr '/' '_')
pe="$OUT/pe/$name"
txt="$OUT/$name.txt"

if ! curl -fsSL --retry 5 --max-time 900 -o "$pe" "$BASE/$rel"; then
    echo "$rel: FAILED at curl (size=$(stat -c%s "$pe" 2>/dev/null || echo 0))"
    exit 1
fi
if ! python3 tests/bintests/bt_insnlist.py "$pe" "$txt" >/dev/null; then
    echo "$rel: FAILED at bt_insnlist (pe=$(stat -c%s "$pe" 2>/dev/null || echo 0))"
    exit 1
fi
out=$("$OUT/bt_diff" "$txt" 2>/dev/null) || true
r=$(echo "$out" | tail -1)
echo "$rel: $r"
echo "$out" | grep "^FAILOP" || true
rm -f "$txt" "$pe"
if echo "$r" | grep -q "FAIL 0 "; then
    exit 0
fi
echo "$rel: FAILFILE"
exit 1
