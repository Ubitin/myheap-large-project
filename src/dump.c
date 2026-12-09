#include <stddef.h>
#include <stdio.h>
#include "myheap.h"
#include "block.h"

void heap_dump() {
    //打印说明
    printf("help: [ size U | F] , U = used , F = free\n");
    heap_stats_view view;
    char *end = arena_begin() + arena_size();
    view.g_merge_cnt = heap_merge_count();
    view.g_merge3_cnt = heap_merge3_count();
    view.g_split_cnt = heap_split_count();
    //先线性统计，打印情况
    char flag[2] = {'F' , 'U'};
    size_t sz = 0;
    int all_cnt = 0 , free_cnt = 0 , used_cnt = 0;
    size_t all_sum = 0 , free_sum = 0 , used_sum = 0 ,  maxfree = 0;
    double split = 0.0;
    for(block *b = (block*)arena_begin(); (char*)b < end; b = next_block(b)) {
        sz = b->size & SIZE_MASK;
        all_cnt++; all_sum += sz;
        char c = flag[(b->size & IN_USE)];
        if(!(b->size & IN_USE)) {
            free_cnt++; free_sum += sz;
            if(sz > maxfree) maxfree = sz;
        }
        printf("[ %zu%c]" , sz , c);
    }
    printf("\n");
    used_cnt = all_cnt - free_cnt;
    used_sum = all_sum - free_sum;
    split = (free_sum ? 100.0 * (1.0 - (double)((double)maxfree / free_sum)) : 0.0);
    printf("总 %zu B | 已用 %d 块 %zu B | 空闲 %d 块 %zu B | 碎片率 %.2lf %% | 分裂 %zu 合并 %zu 三块合并 %zu\n" ,
    all_sum , used_cnt , used_sum , free_cnt , free_sum , split , view.g_split_cnt , view.g_merge_cnt , view.g_merge3_cnt);    
}