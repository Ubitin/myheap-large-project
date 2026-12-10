#include "myheap.h"
#include "block.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "check.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>

static inline size_t max(size_t x , size_t y) {
    return (x > y ? x : y);
}

int main() {

    int seed = 20260103;
    srand(20260103);
    arena_init(1u << 20);
    void *slot[256] = {0}; size_t sizes[256];
    int ok_cnt = 0 , free_cnt = 0 , fail_cnt = 0;
    int all_cnt = 0 , free_cnt_ = 0;
    size_t all_sum = 0 , free_sum = 0 , maxfree = 0;
    for (int step = 0; step < 10000; ++step) {
        int i = rand() % 256;
        if (slot[i]) {
            for(size_t k = 0;k < sizes[i];++ k) {
                CHECK(((unsigned char*)slot[i])[k] == (i & 0xff));
            }
            my_free(slot[i]); slot[i] = NULL; free_cnt++;
        }
        else {
            size_t n = (size_t)(rand() % 512 + 1);
            void *p = my_malloc(n);
            if(p) {slot[i] = p; ok_cnt ++;} else fail_cnt++ ;
            if (slot[i]) {memset(slot[i], i & 0xff, n); sizes[i] = n;}      /* 写一遍，容易抓到重叠 */
        }
        int r = heap_check();
        if (r) { printf("step %d: 违规规则 %d\n", step, r); return 1; }
        if(step == 12) heap_dump();
        if(step == 1) heap_dump();
    }

    int alive = ok_cnt - free_cnt;
    printf("drain 之前还有 %d 块未释放\n" , alive);
    for(int i = 0;i < 256; ++ i) {
        if(slot[i]) {
            my_free(slot[i]); slot[i] = NULL; free_cnt ++;
        }
    }

    char *base = arena_begin(); char *end = base + arena_size();

    for(block* b = (block*)base;(char*)b < end;b = next_block(b)) {
        size_t sz = b->size & SIZE_MASK;
        all_cnt ++; all_sum += sz;
        if(!(b->size & IN_USE)) {
            free_sum += sz; free_cnt_ ++;
            if(sz > maxfree) maxfree = sz;
        }
    }
    printf("arena_size = %zu\n" , arena_size());
    printf("10000 步全过\n");
    printf("seed = %d ,成功分配：%d，分配失败：%d，释放次数：%d\n" ,seed , ok_cnt , fail_cnt , free_cnt);
    printf("drain 后释放次数：%d\n" , free_cnt);
    printf("块总数：%d , 空闲块总数：%d , 总空间大小：%zu , 总空闲空间大小：%zu , 最大空闲空间大小：%zu\n" , all_cnt , free_cnt_ , all_sum , free_sum , maxfree);
    heap_dump();
    return 0;
}