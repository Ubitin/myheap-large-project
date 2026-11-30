#include<stdio.h>
#include<stddef.h>
#include "os_alloc.h"

int main() {
    void* p = os_alloc(4096);
    printf("%p\n" , p);
    int pro = os_protect(p , 4096);
    printf("%d\n" , pro);

    return 0;
}