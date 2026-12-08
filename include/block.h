#ifndef BLOCK_H
#define BLOCK_H
#include<stddef.h>
#include<assert.h>

#define OVERHEAD ((size_t)32)                           /*头的大小*/
#define MIN_BLOCK ((size_t)48)                          /*最小块的大小*/
#define ALIGN_UP(n) (((n) + (15u)) & (~(size_t)(0xf)))  /*向上对齐至对齐边界长度 16 的倍数*/
#define SIZE_MASK (~(size_t)0x7)                        /*取真实大小（低 3 位无意义）*/
#define IN_USE ((size_t)1)                              /*是否被分配的标记，1 表示已分配，0 表示未分配*/

typedef struct block block;

struct block {                                          /*结构体 块头 大小：8 + 8 + 32 + 32 = 80*/
    size_t size;                                        /*分配块的大小*/
    size_t prev_size;                                   /*前一个空闲块的大小   用于合并（类似CSAPP中的脚部）*/
    block *pre;                                         /*空闲链表后继，类似显式空闲链表*/
    block *next;                                        /*空闲链表前驱，类似显示空闲链表*/
};

static_assert(sizeof(block) == 32, "块头必须是32字节(16的倍数)");    /*检查块头是否为 32 bits*/

/*虚拟内存上的邻居（区别于flist_next , flist_prev）*/
static inline block* next_block(block* b) {return (block*)((char*)b + (b->size & SIZE_MASK));}
static inline block* prev_block(block* b) {return (block*)((char*)b - (b->size & SIZE_MASK));}

#endif