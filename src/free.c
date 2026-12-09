#include <stddef.h>
#include "myheap.h"
#include "block.h"

static size_t g_merge_cnt = 0;
static size_t g_merge3_cnt = 0;

void my_free(void *p) {
    if(p == NULL) return;
    block *b = (block*)p - 1;
    size_t flag = 0;
    char *end = arena_begin() + arena_size();

    if((char*)b < arena_begin() || (char*)b > arena_begin() + arena_size()) return; /*是否在 arena 内*/
    if(!(b->size & 1)) return;                                                      /*标记是否是 IN_USE*/

    b->size &= (~1);
    flist_insert(b);

    //后一个块是否空闲，合并否？
    block *next = next_block(b);
    if(((char*)next < end) && !(next->size & IN_USE)) {
        b->size = (b->size & SIZE_MASK) + (next->size & SIZE_MASK);
        b->size &= (~1);
        flist_erase(next);
        g_merge_cnt ++;
        flag ++;
    }
    //前一块是否空闲，合并否？
    block *prev = prev_block(b);
    if((prev != NULL) && !(prev->size & IN_USE)) {
        prev->size = (b->size & SIZE_MASK) + (prev->size & SIZE_MASK);
        prev->size &= (~1);
        flist_erase(b);
        b = prev;
        g_merge_cnt++;
        flag++;
    }
    block *after = next_block(b);
    if(after != NULL && (char*)after < end) after->prev_size = b->size & SIZE_MASK;
    if(flag == 2) g_merge3_cnt++;
}

size_t heap_merge_count() {return g_merge_cnt;}
size_t heap_merge3_count() {return g_merge3_cnt;}