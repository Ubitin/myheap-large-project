fail=0
for i in 0 1 3 8 9;
do ./build/test_list $i
echo "输入 $i       退出码 = $?"
if [ $? -eq 0 ]; then echo " PASS"; else echo " FAIL"; fail=1; fi
done
if [ $fail -eq 0 ] 
    then echo "======ALL PASS======="
    else echo "======FAILED========="
fi