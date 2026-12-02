#include <stddef.h>
#include <stdint.h>
#include "myheap.h"
#include "os_alloc.h"
#include "block.h"

static char* bump;                                                /*下一块能用的*/
static size_t last_need = 0;                                      /*上一块的大小，首块为0*/

void* my_malloc(size_t n) {
    if(arena_begin() == NULL || arena_size() == 0) return NULL;   /*检测是否已初始化*/
    if(n == 0) n = 1;                                             /*n = 0 时按照 1 处理*/
    if(n > __SIZE_MAX__ - 15) return NULL;                        /*溢出检测*/
    if(bump == NULL) bump = arena_begin();                        /*若 bump 为空，则初始化*/
    size_t need = ALIGN_UP(n) + OVERHEAD;                         /*需要的大小为申请的 n 对齐后加上块头的大小*/
    if(bump + need > arena_begin() + arena_size()) return NULL;   /*溢出检测*/
    char* p = bump + OVERHEAD;
    block* b = (block*)bump;                                      /*取块头，是 bump - sizeof(block)*/
    b->size = need | IN_USE;                                      /*置块头*/
    b->prev_size = (b == (block*)arena_begin() ? 0 : last_need);
    b->next = b->pre = NULL;  
    last_need = need;
    bump += need;                                                 /*更新 bump*/
    return p;                                                     /*返回首址（不含块头）*/
}

void my_free(void* p) {(void)p;}
char* arena_bump() {return bump;}