#include<stdio.h>
#include<unistd.h>

int main(void) {
    sbrk(1);
    void *p = sbrk(0);
    printf("第二次返回 = %p , 末四位 = %zu\n" , p , (size_t)p & 15u);
    return 0;
}