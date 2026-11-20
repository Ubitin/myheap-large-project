#include<stdio.h>
#include<unistd.h>

int main(void) {
    void *a = sbrk(0);
    void *b = sbrk(16);

    printf("a = %p\nb = %p\n新堆顶 = %p\n" , a , b , sbrk(0));
    return 0;
}