#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include "myheap.h"
#include "block.h"

void heap_dump() {
    //打印说明
    printf("flag: [ size U | F] , U = used , F = free\n");
    heap_stats_view st;
    static heap_block_view buf[8192];

    //先线性统计，打印情况
    size_t sz = 0;
    double split = 0.0;
    size_t n = heap_snapshot(buf , 8192 , &st);

    for(size_t i = 0;i < n;++ i) {
        sz = buf[i].size;
        if(sz) {printf("[ %zu%c]" , sz , (buf[i].in_use ? 'U' : 'F'));}        
    }

    printf("\n");

    split = (st.free_bytes ? 100.0 * (1.0 - (double)((double)st.max_free / st.free_bytes)) : 0.0);
    printf("总 %zu B | 已用 %zu 块 %zu B | 空闲 %zu 块 %zu B | 碎片率 %.2lf %% | 分裂 %zu 合并 %zu 三块合并 %zu\n" ,
    st.arena_size , st.used_cnt , st.used_bytes , st.free_block_cnt , st.free_bytes , split , st.split_cnt , st.merge_cnt , st.merge3_cnt);    
}

//提供给 GUI 的快照
size_t heap_snapshot(heap_block_view *buf , size_t cap , heap_stats_view *st) {
    char *base = arena_begin(); char *end = base + arena_size();
    
    size_t sz = 0;
    size_t all_cnt = 0 , n = 0;
    size_t free_cnt = 0 , used_cnt = 0;
    size_t all_sum = 0 , free_sum = 0 , used_sum = 0 ,  maxfree = 0;
    uint32_t in_use = 0;
    for(block *b = (block*)arena_begin(); (char*)b < end; b = next_block(b)) {
        sz = b->size & SIZE_MASK;
        all_sum += sz; all_cnt ++;
        in_use = b->size & IN_USE;
        if(buf && n < cap) {
            buf[n].offset = (size_t)((char*)b - base);
            buf[n].size = sz;
            buf[n].reserved = 0;
            buf[n].in_use = in_use;
            n++;
        }
        
        if(!in_use) {
            free_cnt++; free_sum += sz;
            if(sz > maxfree) maxfree = sz;
        }
    }

    used_cnt = all_cnt - free_cnt; used_sum = all_sum - free_sum;
    if(st) {
        st->arena_size = arena_size();
        st->block_cnt = all_cnt;
        st->used_cnt = used_cnt;
        st->free_block_cnt = free_cnt;
        st->used_bytes = used_sum;
        st->free_bytes = free_sum;
        st->max_free = maxfree;
        st->split_cnt = heap_split_count();
        st->merge_cnt = heap_merge_count();
        st->merge3_cnt = heap_merge3_count();
    }

    return n;
}