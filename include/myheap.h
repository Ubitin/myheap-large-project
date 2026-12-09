#include<stddef.h>
#include "block.h"
#ifndef MYHEAP_H
#define MYHEAP_H

/*在 arena.c 中*/
void arena_init(size_t bytes);
char* arena_begin();
size_t arena_size();

/*在 malloc.c 中*/
char* arena_bump();
void* my_malloc(size_t n);
void my_free(void* p);
size_t heap_split_count(void);
size_t heap_merge_count(void);
size_t heap_merge3_count(void);

/*在 calloc_realloc.c 中*/
void* my_calloc(size_t n,size_t sz);
void* my_realloc(void* p,size_t n);

/*在 check.c 中*/
int heap_check();
void heap_dump();

/*在 list.c 中*/
void flist_insert(block* b);
void flist_erase(block* b);
block* flist_find_fit(size_t need);
block *flist_head();

typedef struct {
    size_t g_split_cnt;
    size_t g_merge_cnt;
    size_t g_merge3_cnt;
}heap_stats_view;

#endif