#include <stddef.h>
#include <stdio.h>
#include "check.h"
#include "block.h"
#include "block.h"          /* ← 故意 include 两次，验证头文件保护 */

int main(void)
{
    /* ① 尺寸 */
    printf("sizeof(block) = %zu  是32?%s  是16倍数?%s\n",
           sizeof(block),
           sizeof(block) == (size_t)32 ? "OK" : "FAIL",
           sizeof(block) % 16 == 0 ? "OK" : "FAIL");

    /* ② 偏移（顺序错了这里立刻对不上） */
    printf("offset: size=%zu prev_size=%zu next=%zu pre=%zu\n",
           offsetof(block, size), offsetof(block, prev_size),
           offsetof(block, next), offsetof(block, pre));

    /* ③ 常量自洽 */
    CHECK(OVERHEAD == sizeof(block));
    CHECK(MIN_BLOCK == OVERHEAD + 16);        /* 48，不是 8 / 32 */

    /* ④ ALIGN_UP 表 */
    struct { size_t in, out; } t[] = {
        {0,0},{1,16},{15,16},{16,16},{17,32},{31,32},{32,32},{33,48},
        {4096,4096},{4097,4112}
    };
    for (size_t i = 0; i < sizeof t / sizeof t[0]; ++i) {
        size_t got = ALIGN_UP(t[i].in);
        printf("ALIGN_UP(%4zu) = %4zu  %s\n",
               t[i].in, got, got == t[i].out ? "OK" : "FAIL");
        assert(got == t[i].out);
    }

    /* ⑤ 标记位编码/解码往返：28 组 */
    for (size_t sz = 48; sz <= 480; sz += 16) {
        size_t enc = sz | IN_USE;              /* 已用 */
        assert((enc & SIZE_MASK) == sz);       /* 能取回大小 */
        assert((enc & IN_USE) != 0);           /* 标记还在 */
        assert((sz & SIZE_MASK) == sz);        /* 空闲块也能取回 */
        assert((sz & IN_USE) == 0);
    }
    printf("SIZE_MASK / IN_USE 往返 OK\n");

    puts("\n=== block.h 自检全部通过 ===");
    return 0;
}