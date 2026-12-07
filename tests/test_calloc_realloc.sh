fail=0
case=0
cnt=0
read -p "give case: " case
make build/test_calloc_realloc
for i in `seq $case`
do ./build/test_calloc_realloc $i
if [ $? -eq 0 ]; then echo "PASS";let cnt++;
else fail=$?; echo "FAIL"; echo "退出码 = $?"
fi
done

if [ $fail -eq 0 ]
then echo "============PASS============="
else echo "============FAIL============="; echo "fail case = $fail"
fi
echo "case num = 1 ~ $case"
echo "passed num = $cnt"