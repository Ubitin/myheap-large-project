fail=0
make ./build/test_pre4malloc
for i in 1 2 3;
do ./build/test_pre4malloc $i
if [ $? -eq 0 ]
    then echo " PASS"
    else echo " FAIL 退出码：$?"; fail=1;
fi
done
if [ $fail -eq 0 ]
    then echo "=======ALL PASS======="
    else echo "=======FAILED========="
fi