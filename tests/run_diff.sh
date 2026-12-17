#!/usr/bin/env bash
set -u
LIB=./build/libmyheap.so
pass=0; fail=0

for prog in build/diff/*; do
    [ -x "$prog" ] || continue
    "$prog" > /tmp/a.txt 2>&1; ra=$?
    LD_PRELOAD=$LIB "$prog" > /tmp/b.txt 2>&1; rb=$?
    if [ $ra -eq $rb ] && diff -q /tmp/a.txt /tmp/b.txt > /dev/null; then
        pass=$((pass+1)); echo "OK     $prog"
    else
        fail=$((fail+1)); echo "DIFF   $prog(exit $ra vs $rb)"
        diff /tmp/a.txt /tmp/b.txt | head -20
    fi
done
echo "一致 $pass / 不一致 $fail"
[ $fail -eq 0 ]