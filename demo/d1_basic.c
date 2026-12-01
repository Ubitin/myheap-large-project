#include <stdio.h>
#include "myheap.h"

int main() {
    arena_init(1u << 20);
    for(int i = 0;i < 3; ++ i) {
        void* p = my_malloc(48);
        printf("第 %d 次：%p 低4位：%zu\n" , i + 1 , p , (size_t)p & (15u));
    }
    return 0;
}