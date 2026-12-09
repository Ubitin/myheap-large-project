#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include "myheap.h"
#include "block.h"
#include "os_alloc.h"

/*0 = 全部通过
1 = 块大小非法（< MIN_BLOCK 或非 16 倍数）
2 = 块头未 16 对齐
3 = 块越出 arena
4 = 遍历没停在末尾
5 = 块大小总和不等于 arena_size（守恒被破坏）
6 = 空闲链表不一致（越界/已用块/双向不符/有环/遗漏/重复）
*/


int heap_check() {
    int block_cnt = 0;                                         //物理总块数
    size_t phys_free = 0;                                      //物理空闲块数
    size_t sum = 0;                                            //所有块占用内存空间大小之和

    char* base = arena_begin();
    if(base == NULL || arena_size() == 0) return 0;
    char *end = base + arena_size();
    block* b = (block*)base;
    for(;(char*)b < end;b = next_block(b)) {
        size_t sz = b->size & SIZE_MASK;
        sum += sz; ++ block_cnt;
        if(!(b->size & IN_USE)) phys_free++;

        if(((uintptr_t)b & 15u) != 0) return 2;                //规则2：对齐判断
        if((char*)b + sz > end) return 3;                      //规则3：越界判断
        if(sz < MIN_BLOCK || ((sz & 15u) != 0)) return 1;      //规则1：块头大小必须 >= MIN_BLOCK，且16 字节对齐
    }
    if((char*)b != end) return 4;                              //规则4：空闲链表要能到达链尾

    if(sum != arena_size()) return 5;                          //规则5：大小守恒

    block* h = flist_head();
    if(h != NULL && h->pre != NULL) return 6;                  //规则6：若空闲链表不为空，则表头的前驱必须是NULL

    size_t listed = 0;
    for(block *q = h;q != NULL; q = q -> next) {
        if(++listed > (size_t)block_cnt) {
            printf("block_cnt = %d , phys_free = %zu , sum = %zu , listed = %zu\n" , block_cnt , phys_free , sum , listed); 
            return 6;                                          //若空闲链表的块数大于总块数，则说明有环
        }
        if((char*)q < base || (char*)q >= end) {
            printf("block_cnt = %d , phys_free = %zu , sum = %zu , listed = %zu\n" , block_cnt , phys_free , sum , listed);
            return 6;                                          //指针越界
        }
        if(q->size & IN_USE) {
            printf("block_cnt = %d , phys_free = %zu , sum = %zu , listed = %zu\n" , block_cnt , phys_free , sum , listed);
            return 6;                                          //该块是已用块
        }
        if(q->pre && q->pre->next != q) {
            printf("block_cnt = %d , phys_free = %zu , sum = %zu , listed = %zu\n" , block_cnt , phys_free , sum , listed);
            return 6;                                          //检查链表的双向一致性
        }
        if(q->next && q->next->pre != q) {
            printf("block_cnt = %d , phys_free = %zu , sum = %zu , listed = %zu\n" , block_cnt , phys_free , sum , listed);
            return 6;
        }
    }
    if(listed != phys_free) {
        printf("block_cnt = %d , phys_free = %zu , sum = %zu , listed = %zu\n" , block_cnt , phys_free , sum , listed);
        return 6;                                              //链表块数不一致
    }

    return 0;
}