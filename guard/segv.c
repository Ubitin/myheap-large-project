#include <stddef.h>
#include <unistd.h>
#include <stdint.h>
#include <signal.h>
#include <string.h>
#include "myheap.h"

// 异步输出的工具
static void put_hex(int fd , uintptr_t v) {
    char buf[18];
    buf[0] = '0' , buf[1] = 'x';
    for(int i = 17;i >= 2;-- i) {
        buf[i] = "0123456789abcdef"[v & 15u];
        v >>= 4;
    }
    write(fd , buf , sizeof buf);
}

static void put_str(int fd , const char *s) {
    const char *p = s;
    while(*p) ++p;
    while(s < p) {
        ssize_t n = write(fd , s , p - s);
        if(n <= 0) return;
        s += n;
    }
}

static void put_u64(int fd , unsigned long v) {
    char buf[24];
    int i = 24;
    do{buf[--i] = '0' + v % 10; v /= 10;} while(v);
    write(2 , buf + i , (size_t)(24 - i));
}

// handler
static void on_segv(int signo , siginfo_t *si , void *ctx) {
    (void)signo; (void)ctx;

    uintptr_t fault = (uintptr_t)si->si_addr;
    char *base = arena_begin() , *end = (base ? base + arena_size() : NULL);

    put_str(2 , "\n[myheap] SIGSEGV @ ");
    put_hex(2 , fault);
    put_str(2 , "  si_code=");                    // 错误原因
    put_hex(2 , (uintptr_t)si->si_code);
    put_str(2 , "\n");

    if(!base) {
        put_str(2 , "  -> arena 未初始化\n");
        _exit(139);
    }

    // 1. 守护页：[end , end + 4096)
    if(fault >= (uintptr_t)end && fault < (uintptr_t)end + 4096) {
        put_str(2 , "  -> 越过了堆尾（守护页）\n");
        put_str(2 , "  越过了 payload ");
        put_hex(2 , (unsigned long)(fault - (uintptr_t)end));
        put_str(2 , " B\n");
        _exit(139);
    }

    // 2. 地址在 arena 内：线性扫块，找包含它的块（带保护）
    if(fault >= (uintptr_t)base && fault < (uintptr_t)end) {
        block *b = (block*)base;
        int limit = 1000000;                   // 循环上限兜底
        while((char*)b + sizeof(block) <= end && limit -- > 0) {
            size_t sz = b->size & SIZE_MASK;
            if(sz < MIN_BLOCK || (char*)b + sz > end) break;  // 块结构已损坏

            if(fault >= (uintptr_t)b && fault < (uintptr_t)b + sz) {
                put_str(2 , "  -> 落在块 @");
                put_hex(2 , (uintptr_t)b);
                put_str(2 , "  size=");
                put_hex(2 , (unsigned long)sz);
                put_str(2 , "  块内偏移=");
                put_hex(2 , (unsigned long)(fault - (uintptr_t)b));
                put_str(2 , " B\n");
                _exit(139);
            }
            b = next_block(b);
        }
        put_str(2 , "  -> 在 arena 内但是定位不到块（结构被破坏？）\n");
        _exit(139);
    }

    // 3. 其他：野指针
    put_str(2 , "  -> 野指针（不在 arena 内）\n");
    _exit(139);
}

// 安装
void segv_install(void) {
    struct sigaction sa;
    memset(&sa , 0 , sizeof sa);
    sa.sa_sigaction = on_segv;
    sa.sa_flags = SA_SIGINFO | SA_RESETHAND;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGSEGV , &sa , NULL);
}