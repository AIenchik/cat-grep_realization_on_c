#!/bin/sh

S21=./s21_cat
CAT=cat

FILES="
test1.txt
test2.txt
test3.txt
test4.txt
test5.txt
"

FLAGS="
-n
-b
-s
-e
-t
-v
-nb
-sn
-snb
-vt
-ve
-vte
-svte
-svten
-svteb
-svtenb
--number
--number-nonblank
--squeeze-blank
"

PASS=0
FAIL=0

run_test() {
    flags="$1"
    shift

    $S21 $flags "$@" > s21_out.txt 2> s21_err.txt
    s21_status=$?

    $CAT $flags "$@" > cat_out.txt 2> cat_err.txt
    cat_status=$?

    if diff s21_out.txt cat_out.txt >/dev/null &&
       diff s21_err.txt cat_err.txt >/dev/null &&
       [ "$s21_status" -eq "$cat_status" ]
    then
        echo "+ PASS | s21cat($s21_status) cat($cat_status) | flags: [$flags] | files: $*"
        PASS=$((PASS + 1))
    else
        echo "- FAIL | s21cat($s21_status) cat($cat_status) | flags: [$flags] | files: $*"
        FAIL=$((FAIL + 1))
    fi
}


for file in $FILES
do
    for flag in $FLAGS
    do
        run_test "$flag" "$file"
    done
done


for flag in $FLAGS
do
    for file1 in $FILES
    do
        for file2 in $FILES
        do
            run_test "$flag" "$file1" "$file2"
        done
    done
done


for file in $FILES
do
    run_test "" "$file"
done

for file1 in $FILES
do
    for file2 in $FILES
    do
        run_test "" "$file1" "$file2"
    done
done


echo
echo "============================="
echo "Пройдено: $PASS"
echo "Провалено: $FAIL"
echo "============================="

rm -f s21_out.txt s21_err.txt cat_out.txt cat_err.txt