#include <stddef.h>
#include <stdio.h>
#include "myheap.h"
#include "block.h"

/*尚未完成测试*/
int main() {
    arena_init(1u << 20);
    block* pn[20];
    for(int i = 0;i < 20;++ i) {
        block* p = my_malloc(48);
        pn[i] = p;
    }
    for(int i = 0;i < 20;++ i) {
        
    }
    return 0;
}