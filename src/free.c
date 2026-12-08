#include <stddef.h>
#include "myheap.h"
#include "block.h"

void my_free(void *p) {
    if(p == NULL) return;
    block *b = (block*)p - 1;

    if((char*)b < arena_begin() || (char*)b > arena_begin() + arena_size()) return; /*是否在 arena 内*/
    if(!(b->size & 1)) return;                                        /*标记是否是 IN_USE*/

    b->size &= (~1);
    flist_insert(b);
}