#include<stdio.h>
#include<sys/mman.h>

int main(void) {
    unsigned char *p = mmap(0 , 4096 , PROT_READ | PROT_WRITE,
                            MAP_PRIVATE | MAP_ANONYMOUS , -1 , 0);
    if(p == MAP_FAILED) { perror("mmap"); return 1;}
    printf("首字节 = %d \n" , p[0]);
    return 0;
}