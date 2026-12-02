for i in 0 1 2 3 4 5;
do ./build/test_check $i 
echo "           返回结果：$?"
done