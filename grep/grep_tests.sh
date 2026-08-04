#!/bin/sh

set -u
cd "$(dirname "$0")"

BIN=./s21_grep


PASS=0
FAIL=0

run_test() {
    desc="$1"
    shift

    grep -E "$@" > /tmp/_real_out 2>/tmp/_real_err
    real_rc=$?

    "$BIN" "$@" > /tmp/_mine_out 2>/tmp/_mine_err
    mine_rc=$?

    if diff /tmp/_real_out /tmp/_mine_out > /tmp/_diff 2>&1 && [ "$real_rc" = "$mine_rc" ]; then
        PASS=$((PASS + 1))
        echo "PASS: $desc"
    else
        FAIL=$((FAIL + 1))
        echo "FAIL: $desc (exit code: real grep=$real_rc, s21_grep=$mine_rc)"
        echo "--- diff: '<' lines are from real grep, '>' lines are from s21_grep ---"
        cat /tmp/_diff
    fi
}

echo "=== Block 1: pattern 'cat' with no flags and each flag separately ==="

run_test "no flags, test1.txt"              "cat" test1.txt
run_test "no flags, test2.txt"              "cat" test2.txt
run_test "-i (ignore case), test1.txt"      -i "cat" test1.txt
run_test "-v (invert match), test1.txt"     -v "cat" test1.txt
run_test "-c (count only), test1.txt"       -c "cat" test1.txt
run_test "-l (filename only), test1.txt"    -l "cat" test1.txt
run_test "-n (line numbers), test1.txt"     -n "cat" test1.txt

echo "=== Block 2: -e flag and multiple -e (OR) ==="

run_test "-e cat (instead of positional pattern)"    -e "cat" test1.txt
run_test "-e cat -e dog (should match both lines)"   -e "cat" -e "dog" test1.txt
run_test "-e cat -e dog -i (case insensitive)"     -i -e "cat" -e "dog" test1.txt

echo "=== Block 3: exit codes 0 / 1 / 2 ==="

"$BIN" -e "cat" test1.txt > /dev/null 2>/dev/null
rc=$?
if [ "$rc" = "0" ]; then
    PASS=$((PASS + 1)); echo "PASS: match found -> exit code 0"
else
    FAIL=$((FAIL + 1)); echo "FAIL: match found -> exit code $rc (expected 0)"
fi

"$BIN" -e "pattern_that_definitely_does_not_exist" test1.txt > /dev/null 2>/dev/null
rc=$?
if [ "$rc" = "1" ]; then
    PASS=$((PASS + 1)); echo "PASS: no matches -> exit code 1"
else
    FAIL=$((FAIL + 1)); echo "FAIL: no matches -> exit code $rc (expected 1)"
fi

"$BIN" -e "cat" /tmp/file_that_definitely_does_not_exist > /dev/null 2>/dev/null
rc=$?
if [ "$rc" = "2" ]; then
    PASS=$((PASS + 1)); echo "PASS: missing file -> exit code 2"
else
    FAIL=$((FAIL + 1)); echo "FAIL: missing file -> exit code $rc (expected 2)"
fi

echo "============================================"
echo "Passed: $PASS   Failed: $FAIL   Total: $((PASS + FAIL))"
[ "$FAIL" -eq 0 ] && exit 0 || exit 1