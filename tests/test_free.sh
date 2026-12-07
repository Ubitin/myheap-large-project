fail=0
make build/test_free
for i in 1 2 3 4;
do ./build/test_free $i
if [ $? -eq 0 ]; then echo "PASS"
else fail=$?; echo "FAIL"
fi
done

if [ $fail -eq 0 ] 
then echo "=========ALL PASS=========="
else echo "=========FAIL=============="; echo "fail = $fail"
fi