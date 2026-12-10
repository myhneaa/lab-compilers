#!/usr/bin/env bash
set -u
cd "$(dirname "$0")/.."
pass=0; fail=0
for in in tests/inputs/*; do
    name=$(basename "$in")
    exp="tests/expected/$name.out"
    got=$(mktemp)
    ./leftrec "$in" "$got"
    if [ ! -f "$exp" ]; then
        cp "$got" "$exp"
        echo "NEW   $name  (created $exp – review it manually)"
    elif diff -u "$exp" "$got" > /dev/null; then
        echo "PASS  $name"; pass=$((pass+1))
    else
        echo "FAIL  $name"; diff -u "$exp" "$got" | head -20; fail=$((fail+1))
    fi
    rm -f "$got"
done
echo "--- $pass passed, $fail failed"
[ "$fail" -eq 0 ]
