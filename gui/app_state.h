#ifndef APP_STATE_H
#define APP_STATE_H

#include <stddef.h>
#include "myheap.h"

/* 与 block.h 的 OVERHEAD 保持一致：gui 不会 include block.h */
#define HEAP_OVERHEAD 32

#define MAX_SLOT 512
#define MAX_SEG MAX_HEAP_BLOCK
#define RING 240

// 槽位表：谁还活着
extern void *g_slot[MAX_SLOT];
extern size_t g_sz[MAX_SLOT];

// 输入框与提示
extern int g_input_n;
extern char g_msg[128];

// 堆图布局与选中
struct Seg {size_t off , size; bool used; float x , w;};
extern struct Seg g_seg[MAX_SEG];
extern size_t g_seg_n;
extern int g_sel;

// 快照缓存
extern heap_block_view g_blocks[MAX_SEG];
extern heap_stats_view g_st;
extern size_t g_nblocks;                 // 实际记录了多少块

// 曲线与脏标记
extern float g_frag[RING];
extern int g_frag_pos;
extern bool g_dirty;

// 越界演示结果
extern int g_last_sig;

// 合并演示
void app_do_merge_demo(void);

// 操作/交互
void app_init(void);
void app_do_alloc(void);
void app_do_free_selected(void);
void app_do_make_fragments(void);
void app_do_overflow(void);
void app_reset_heap(void);

// 界面 read only
void ui_draw_panel(void);
void ui_draw_heap_bar(void);
void ui_draw_table(void);
void ui_draw_curve(void);

#endif