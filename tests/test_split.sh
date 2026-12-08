fail=0
case=0
make build/test_split
read -p "give a case: " case
for i in `seq $case`
do  echo "case $i: " ; ./build/test_split $i;
if [ $? -eq 0 ]
then echo "PASS";
else echo "FAIL"; echo "退出码 = $?"; fail=$?
fi
done
echo "case 1 ~ $case"
if [ $fail -eq 0 ]
then echo "==========ALL PASS============"
else echo "==========FAILED==============";
echo "failed case = $fail"
fi