#!/bin/bash

cd ..
make clean && make all
cd Tests

rm -rf failed_outputs
mkdir failed_outputs

for input in testcase_*.input; do
    testname="${input%.input}"
    ../build/mazeRunner -testmode < "$input" > "$testname.out" &
    sleep 10
    kill %1 2>/dev/null
    wait 2>/dev/null
    
    if diff -w "$testname.expout" "$testname.out" >/dev/null; then
        echo "$testname: PASS"
        rm "$testname.out"
    else
        echo "$testname: FAIL"
        mv "$testname.out" failed_outputs/
        diff -w "$testname.expout" failed_outputs/"$testname.out" > failed_outputs/"$testname.diff"
    fi
done