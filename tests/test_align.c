#include "myheap.h"
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include "block.h"
#include "check.h"

int main() {
    arena_init(1u << 20);

    for(size_t i = 0;i < 1000;++ i) {
        void *p = my_malloc(32);
        CHECK(p != NULL);
        CHECK(((uintptr_t)p & 15u) == 0);
    }
    printf("test_align：1 ~ 1000 全部对齐 16\n");
    return 0;
}