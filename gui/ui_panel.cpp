#include "myheap.h"
#include "app_state.h"
#include <imgui.h>
#include <sys/wait.h>
#include <csignal>
#include <string.h>

// 内存分配可视化
static void draw_alloc_row(void) {
    ImGui::InputInt("字节数" , &g_input_n , 8 , 64);
    if(g_input_n < 1) g_input_n = 1;
    if(g_input_n > (1 << 20)) g_input_n = (1 << 20);

    ImGui::SameLine();
    if(ImGui::Button("分配") || ImGui::IsKeyPressed(ImGuiKey_Enter)) app_do_alloc();

    if(g_msg[0]) ImGui::TextColored(ImVec4(0.6f , 0.8f , 1.0f , 1.0f) , "%s" , g_msg);
}

// 块详情 + 内存释放可视化
static void draw_ops_row(void) {
    if(g_sel >= 0 && (size_t)g_sel < g_seg_n) {
        ImGui::Text("已选：偏移 +%zu，大小 %zu B，%s" , g_seg[g_sel].off , g_seg[g_sel].size , g_seg[g_sel].used ? "已用" : "空闲");

        ImGui::BeginDisabled(!g_seg[g_sel].used);
        if(ImGui::Button("释放选中块")) {
            app_do_free_selected();
        }
        ImGui::EndDisabled();
    }
}

// 越界测试按钮
static void draw_msg_row(void) {
    if(ImGui::Button("触发越界（子进程）")) app_do_overflow();

    if(g_last_sig == SIGSEGV) {
        ImGui::TextColored(ImVec4(1 , 0.4f , 0.4f , 1) , "子进程被信号 11 (SIGSEGV) 杀死 —— GUI 存活");
    }
    else if(g_last_sig == 0) {
        ImGui::TextColored(ImVec4(0.6f , 0.8f , 0.6f , 1) , "子进程正常退出（没越界，或越界未被检测）");
    }
    else if(g_last_sig < 0) {
        ImGui::TextColored(ImVec4(1 , 0.6f , 0.3f , 1 ), "fork 失败");
    }
}

void app_reset_heap(void) {
    arena_reset(1u << 20);
    for(int i = 0;i < MAX_SLOT;++ i) {
        g_slot[i] = NULL; g_sz[i] = 0;
    }
    g_sel = -1;
    g_frag_pos = 0;
    memset(g_frag , 0 , sizeof(g_frag));
    g_dirty = 1;
}

void ui_draw_panel(void) {
    draw_alloc_row();
    draw_msg_row();
    draw_ops_row();
}