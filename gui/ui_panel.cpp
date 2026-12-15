#include "myheap.h"
#include "app_state.h"
#include <imgui.h>

// 内存分配可视化
static void draw_alloc_row(void) {
    ImGui::InputInt("字节数" , &g_input_n , 8 , 64);
    if(g_input_n < 1) g_input_n = 1;
    if(g_input_n > (1u << 20)) g_input_n = (1u << 20);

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
    
}