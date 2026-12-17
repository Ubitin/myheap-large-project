#include <stddef.h>
#include <stdint.h>
#include "myheap.h"
#include "os_alloc.h"
#include "block.h"

static size_t g_split_cnt = 0;

void* my_malloc(size_t n) {
    if(arena_begin() == NULL || arena_size() == 0) return NULL;   /*检测是否已初始化*/
    if(n == 0) n = 1;                                             /*n = 0 时按照 1 处理*/
    if(n > __SIZE_MAX__ - 15) return NULL;                        /*溢出检测*/
    size_t need = ALIGN_UP(n) + OVERHEAD;                         /*需要的大小为申请的 n 对齐后加上块头的大小*/
    block *b = flist_find_fit(need);                              /*找到第一块适配的块，返回首址，不破坏堆*/
    if(!b) return NULL;
    size_t old = b->size & SIZE_MASK;
    flist_erase(b);
    

    /*==========================分裂===================================*/
    size_t rest = (b->size & SIZE_MASK) - need;
    if(rest >= MIN_BLOCK) {
        block *p = (block*)((char*)b + need);
        p->size = rest | 0;
        p->prev_size = need;
        p->next = p->pre = NULL;
        flist_insert(p);
        b->size = need | IN_USE;
        g_split_cnt++;

        /*p 的后邻(位于b + old处)的 prev_size 必须为 rest*/
        block *after = (block*)((char*)b + old);
        if((char*)after < arena_begin() + arena_size()) after->prev_size = rest;
    }
    else {b->size = old | IN_USE;}
    return (char*)b + OVERHEAD;                                   /*返回首址（不包含块头）*/
}

size_t my_usable_size(void *p) {
    block *b = (block*)p;
    size_t sz = b->size & SIZE_MASK;
    return sz - OVERHEAD;
}

size_t heap_split_count(void) {return g_split_cnt;}
void split_cnt_reset(void) {g_split_cnt = 0;}