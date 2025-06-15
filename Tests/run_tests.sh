#!/bin/bash

cd ..
make clean && make all
cd Tests

rm -rf failed_outputs
mkdir failed_outputs

for input in testcase_*.input; do
    testname="${input%.input}"
    ../build/mazeRunner -testmode < "$input" > "$testname.out" &
    pid=$!
    
    sleep 10
    
    kill $pid 2>/dev/null
    wait $pid 2>/dev/null
    
    if diff -w -u "$testname.expout" "$testname.out" >/dev/null; then
        echo "$testname: PASS"
        rm "$testname.out"
    else
        echo "$testname: FAIL"
        diff -w -u "$testname.expout" "$testname.out" > "failed_outputs/$testname.diff"
        rm "$testname.out"
    fi
done