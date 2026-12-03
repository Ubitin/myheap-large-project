#include <stddef.h>
#include <stdint.h>
#include "myheap.h"
#include "os_alloc.h"
#include "block.h"

void* my_malloc(size_t n) {
    if(arena_begin() == NULL || arena_size() == 0) return NULL;   /*检测是否已初始化*/
    if(n == 0) n = 1;                                             /*n = 0 时按照 1 处理*/
    if(n > __SIZE_MAX__ - 15) return NULL;                        /*溢出检测*/
    size_t need = ALIGN_UP(n) + OVERHEAD;                         /*需要的大小为申请的 n 对齐后加上块头的大小*/
    block *b = flist_find_fit(need);                              /*找到第一块适配的块，返回首址，不破坏堆*/
    if(!b) return NULL;
    flist_erase(b);

    /*==========================分裂===================================*/
    size_t rest = (b->size & SIZE_MASK) - need;
    if(rest > MIN_BLOCK) {
        block *p = (block*)((char*)b + need);
        p->size = rest | 0;
        p->prev_size = need;
        flist_insert(p);
        b->size = need | IN_USE;
        if(b->next) b->next->prev_size = rest;
    }
    else b->size = (b->size & SIZE_MASK) | IN_USE;
    return (char*)b + OVERHEAD;                                   /*返回首址（不包含块头）*/
}

void my_free(void* p) {(void)p;}