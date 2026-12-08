#include "myheap.h"
#include "block.h"
#include <stdio.h>
#include <stdlib.h>
#include "check.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>

int main() {

    int seed = 20260103;
    srand(20260103);
    arena_init(1u << 20);
    void *slot[256] = {0}; size_t sizes[256];
    int ok_cnt = 0 , free_cnt = 0 , fail_cnt = 0;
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
    }
    printf("10000 步全过\n");
    printf("seed = %d ,成功分配：%d，分配失败：%d，释放次数：%d\n" ,seed , ok_cnt , fail_cnt , free_cnt);
    return 0;
}