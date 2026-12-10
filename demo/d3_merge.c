#include <stdio.h>
#include "myheap.h"

int main() {
    arena_init(1u << 20);
    block* slot[3];
    slot[0] = my_malloc(32);
    slot[1] = my_malloc(64);
    slot[2] = my_malloc(80);
    heap_dump();

    my_free(slot[1]);
    heap_dump();

    my_free(slot[0]);
    heap_dump();

    return 0;
}