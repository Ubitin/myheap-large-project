/* tests/test_check.c —— 故意破坏堆，看 heap_check 报不报对规则号 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "myheap.h"
#include "block.h"

int main(int argc, char **argv)
{
    if (argc < 2) { fprintf(stderr, "用法: %s <case>\n", argv[0]); return 99; }
    int cs = atoi(argv[1]);

    arena_init(1u << 16);              /* 64 KiB 足够 */
    char *p1 = my_malloc(48);
    char *p2 = my_malloc(48);
    char *p3 = my_malloc(48);

    block *b1 = (block *)p1 - 1;
    block *b2 = (block *)p2 - 1;

    switch (cs) {
    case 0:                            /* 对照组：不破坏 */
        break;
    case 1:                            /* 规则①：不是 16 的倍数 */
        b1->size = 60 | IN_USE;
        break;
    case 2:                            /* 规则①：小于 MIN_BLOCK */
        b1->size = 32 | IN_USE;
        break;
    case 3:                            /* 规则③：越出 arena */
        b1->size = (arena_size() + 4096) | IN_USE;
        break;
    case 4:                            /* 规则③：用户越界写，踩坏 b2 的 size */
        memset(p1, 0xAA, 48 + 16);
        break;
    case 5:                            /* 规则①：把某块大小抹成 0 */
        b2->size = 0;
        break;
    }

    int r = heap_check();
    printf("case %d → heap_check() = %d\n", cs, r);
    return r;                          /* 退出码 = 规则号，方便 shell 判断 */
}