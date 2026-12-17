#ifndef MYHEAP_H
#define MYHEAP_H
#include<stddef.h>
#include "block.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_HEAP_BLOCK 8192

/*在 arena.c 中*/
void arena_init(size_t bytes);
char* arena_begin(void);
size_t arena_size(void);
void arena_reset(size_t bytes);

/*在 malloc.c 中*/
void* my_malloc(size_t n);
void my_free(void* p);
size_t heap_split_count(void);
size_t heap_merge_count(void);
size_t heap_merge3_count(void);
void split_cnt_reset(void);

/*在 calloc_realloc.c 中*/
void* my_calloc(size_t n,size_t sz);
void* my_realloc(void* p,size_t n);

/*在 check.c 中*/
int heap_check(void);
void heap_dump(void);

/*在 list.c 中*/
void flist_insert(block* b);
void flist_erase(block* b);
block* flist_find_fit(size_t need);
block *flist_head(void);
void flist_reset(void);

//快照接口
typedef struct {
    size_t offset;              //块起始指针（含块头）
    size_t size;                //块总大小(含块头)
    uint32_t reserved;          //显式填充，充满 8 bytes
    uint32_t in_use;            //1 = 已分配
}heap_block_view;

typedef struct {
    size_t arena_size;          //总大小
    size_t block_cnt;           //块总数
    size_t used_cnt;            //已用块总数
    size_t free_block_cnt;      //空闲块总数
    size_t used_bytes;          //已用块大小
    size_t free_bytes;          //空闲块大小
    size_t max_free;            //最大空闲块大小

    size_t split_cnt;           //总计分裂次数
    size_t merge_cnt;           //总计合并次数
    size_t merge3_cnt;          //总计三合一次数
}heap_stats_view;

size_t heap_snapshot(heap_block_view *buf , size_t cap , heap_stats_view *st);

size_t my_usable_size(void *p);  //返回该块载荷大小（size - OVERHEAD）

#ifdef __cplusplus
}
#endif

#endif