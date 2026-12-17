#include "myheap.h"
#include <stddef.h>
#include "app_state.h"
#include <cstdio>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/resource.h>

void *g_slot[MAX_SLOT];
size_t g_sz[MAX_SLOT];
int g_input_n = 0;
char g_msg[128];
Seg g_seg[MAX_SEG];
size_t g_seg_n = 0;
int g_sel = -1;
heap_block_view g_blocks[MAX_SEG];
heap_stats_view g_st;
size_t g_nblocks = 0;
float g_frag[RING];
int g_frag_pos = 0;
bool g_dirty = 0;
int g_last_sig = 0;


// 初始化
void app_init(void) {
    for(int i = 0;i < MAX_SLOT;++ i) g_slot[i] = NULL;
    g_sel = -1;
    for(int i = 0;i < RING;++ i) g_frag[i] = 0.0;
    g_dirty = 0;
}

// 分配内存
void app_do_alloc(void) {
    int idx = -1;
    for(int i = 0;i < MAX_SLOT;++ i) if(!g_slot[i]) {idx = i; break;}

    if(idx < 0) {
        snprintf(g_msg , sizeof g_msg , "槽位满了 （%d块），先释放一些" , MAX_SLOT);
        return;
    }

    void *p = my_malloc((size_t)g_input_n);
    if(!p) {
        snprintf(g_msg , sizeof g_msg , "分配失败，my_malloc(%d) 返回 NULL" , g_input_n);
        return;
    }

    g_slot[idx] = p;
    g_sz[idx] = (size_t)g_input_n;
    snprintf(g_msg , sizeof g_msg , "分配%d字节，槽位 #%d" , g_input_n , idx);
    g_dirty = 1;
}

// 释放内存
void app_do_free_selected(void) {
    if(g_sel < 0 || (size_t)g_sel >= g_seg_n) return;
    if(!g_seg[g_sel].used) return;

    void *user = (void*)(arena_begin() + g_seg[g_sel].off + HEAP_OVERHEAD);
    my_free(user);

    for(int i = 0;i < MAX_SLOT;++ i) {
        if(g_slot[i] == user) {g_slot[i] = NULL; g_sz[i] = 0; break;}
    }
    g_sel = -1;
    g_dirty = 1;
}

// 碎片制造测试
void app_do_make_fragments(void) {
    static void *keep[8] = {0};
    static int made = 0;                 //制造碎片的次数

    if(made) return;                     //只制造一次

    for(int i = 0;i < 8;++ i) keep[i] = my_malloc(64);

    for(int i = 0;i < 8;i += 2) {
        my_free(keep[i]);
        keep[i] = NULL;
    }
    made = 1;
    g_dirty = 1;
}

// 合并测试
void app_do_merge_demo(void) {
    void *a = my_malloc(256);
    void *b = my_malloc(256);
    void *c = my_malloc(256);
    (void)c;
    my_free(a);
    my_free(b);                         //若合并正确，则应显示 块大小为 512 + 
    g_dirty = 1;
} 

// 越界测试
void app_do_overflow(void) {
    fflush(stdout);
    fflush(stderr);

    pid_t pid = fork();
    if(pid < 0) {g_last_sig = -1; return;}
    
    // 子进程
    if(pid == 0) {
        struct rlimit rl = {0 , 0};
        setrlimit(RLIMIT_CORE , &rl);

        char *p = (char*)my_malloc(64);
        if(!p) _exit(2);
        p[arena_size()] = 1;                    // 越界写

        _exit(0);
    }

    // 父进程
    int status = 0;
    waitpid(pid , &status , 0);
    g_last_sig = WIFSIGNALED(status) ? WTERMSIG(status) : 0;
    g_dirty = 1;
}