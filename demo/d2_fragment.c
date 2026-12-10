#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include "myheap.h"

int main() {
    arena_init(1u << 20);
    block* slot[4];
    slot[0] = my_malloc(32);
    slot[1] = my_malloc(48);
    slot[2] = my_malloc(64);
    slot[3] = my_malloc(32);
    heap_dump();

    my_free(slot[1]);
    heap_dump();
    my_free(slot[2]);
    heap_dump();

    my_malloc(80);
    heap_dump();

    return 0;
}