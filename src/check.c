#include <stdio.h>
#include <stddef.h>
#include "myheap.h"
#include "block.h"
#include "os_alloc.h"

int heap_check() {
    char* base = arena_begin();char *end = arena_begin() + arena_size();
    block* b = (block*)base;
    for(;(char*)b < end;b = next_block(b)) {
        size_t sz = b->size & SIZE_MASK;
        if(((unsigned long long)b & 15u) != 0) return 2;
        if((char*)b + sz > end) return 3;
        if(sz < MIN_BLOCK || ((sz & 15u) != 0)) return 1;
    }
    if((char*)b != end) return 4;
    return 0;
}