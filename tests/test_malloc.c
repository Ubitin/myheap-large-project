#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "myheap.h"
#include "block.h"
#include "check.h"

int main(void)
{
    arena_init(1u << 20);

    void *p[3];
    for (int i = 0; i < 3; ++i) {
        p[i] = my_malloc(48);
        CHECK(p[i] != NULL);
        printf("p[%d] = %p\n", i, p[i]);
    }

    /* ① 差值 = 80 */
    for (int i = 1; i < 3; ++i) {
        CHECK_EQ((char *)p[i] - (char *)p[i - 1], 80);
    }
    puts("① 差值 80         OK");

    /* ② 16 对齐 */
    for (int i = 0; i < 3; ++i) CHECK(((uintptr_t)p[i] & 15u) == 0);
    puts("② 16 对齐          OK");

    /* ③ 块头真的对：size 抹掉标记 = 80，且标记位 = 1 */
    for (int i = 0; i < 3; ++i) {
        block *b = (block *)p[i] - 1;
        printf("   块%d: size=0x%zx  →  大小 %zu，标记 %d\n",
               i, b->size, b->size & SIZE_MASK, (int)(b->size & IN_USE));
        CHECK_EQ(b->size & SIZE_MASK, 80);
        CHECK((b->size & IN_USE) != 0);
    }
    puts("③ 块头 size/mark  OK");

    /* ④ 那 48 字节真的能写（会触发缺页、真给物理页） */
    for (int i = 0; i < 3; ++i) memset(p[i], 0xAB, 48);
    puts("④ 每块写 48 字节    OK");

    /* ⑤ 块与块首尾相接：prev + prev->size == cur */
    for (int i = 1; i < 3; ++i) {
        block *prev = (block *)p[i - 1] - 1;
        block *cur  = (block *)p[i]     - 1;
        CHECK_EQ((char *)prev + (prev->size & SIZE_MASK), (char *)cur);
    }
    puts("⑤ 首尾相接          OK");

    puts("\n=== M1+ 全部通过 ===");
    return 0;
}