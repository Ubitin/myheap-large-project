#include "block.h"
#include "os_alloc.h"
#include "myheap.h"

static char* arena_base;                           /*首址*/
static size_t arena_total;                         /*块的总大小*/
static block* arena_head;                          /*块头*/
static int inited;                                 /*置位*/

void arena_init(size_t bytes) {
    if(inited) return;
    inited = 1;                                    /*置位，防止重入*/

    bytes = ALIGN_UP(bytes);
    void* p = os_alloc(bytes);
    arena_base = p; arena_total = bytes;
    arena_head = (block*)p;
    arena_head->size = arena_total;                /*无标记*/
    arena_head->prev_size = 0;
    arena_head->pre = NULL , arena_head->next = NULL;
    flist_insert(arena_head);                      /*将整块申请的内存插入空闲链表*/
}

char* arena_begin() {return (char*)arena_head;}           /*提供的外部接口，用于返回首址*/
size_t arena_size() {return arena_total;}          /*同上，用于返回申请的块的大小*/