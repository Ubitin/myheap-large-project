#include <stddef.h>
#include <string.h>
#include "block.h"
#include "myheap.h"

void *my_calloc(size_t n,size_t sz) {
    /*防止溢出*/
    if(sz != 0 && n > __SIZE_MAX__ / sz) return NULL;

    size_t total = n * sz;

    /*分配*/
    void *p = my_malloc(total);
    if(p == NULL) return NULL;

    /*初始化为 0 */
    memset(p , 0 , total);

    return p;
}

void *my_realloc(void*p , size_t n) {
    /*p == NULL -> my_malloc(n)*/
    if(p == NULL) {
        void *b = my_malloc(n);
        return b;
    }
    /*n == 0 -> my_free(p)*/
    if(n == 0) {
        my_free(p);
        return NULL;
    }

    block *b = (block*)p - 1;
    size_t old_usage = (b->size & SIZE_MASK) - OVERHEAD;

    if(old_usage >= n) return p;       /*原负载 >= n ,原地不动*/

    void *q = my_malloc(n);
    if(q == NULL) return NULL;         /*新分配失败 -> 返回 NULL*/
    memcpy(q , p , old_usage);
    my_free(p);
    return q;
}