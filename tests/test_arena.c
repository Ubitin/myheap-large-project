#include <stddef.h>
#include <stdio.h>
#include "block.h"
#include "os_alloc.h"
#include "myheap.h"

int main() {
    arena_init(64 << 20);
    char* _begin;
    size_t _size;
    _begin = arena_begin();
    _size = arena_size();

    printf("the head of the block is %p , and the total size of it is %zu\n" , _begin , _size);
    return 0;
}