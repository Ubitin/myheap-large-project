#include <stddef.h>
#include "myheap.h"
#include "block.h"

static block* free_head = NULL;

void flist_insert(block* b) {                    //插入新空闲块 b
    b->pre = NULL;
    b->next = free_head;
    if(free_head) free_head->pre = b;
    free_head = b;
}

void flist_erase(block* b) {                     //删除空闲块 b
    if(b == NULL) return;
    if(b->pre) b->pre->next = b->next;
    else free_head = b->next;
    if(b->next) b->next->pre = b->pre;
    b->pre = b->next = NULL;
}

block* flist_find_fit(size_t need) {             //遍历空闲链表找到第一个匹配的块，若无则返回空指针
    for(block* b = free_head;b;b = b->next) {
        if((b->size & SIZE_MASK) >= need) return b;
    }
    return NULL;
}

block *flist_head() {return free_head;}
void flist_reset() {free_head = NULL;}