#include "app_state.h"
#include "myheap.h"
#include <imgui.h>

static ImU32 seg_color(bool used) {
    return used ? IM_COL32(192 , 57 , 39 , 255) : IM_COL32(213 , 216 , 222 , 255);
}

// 绘制堆布局
void ui_draw_heap_bar(void) {
    const float H = 72.0f;
    ImVec2 p0 = ImGui::GetCursorScreenPos();
    float W = ImGui::GetContentRegionAvail().x;
    const char *base = arena_begin();
    ImDrawList *dl = ImGui::GetWindowDrawList();

    // 算堆布局
    float x = p0.x;
    for(size_t i = 0;i < g_nblocks;++ i) {
        float w = W * (float)g_blocks[i].size / (float)g_st.arena_size;
        if(w < 1.0f) w = 1.0f;

        g_seg[i].off = g_blocks[i].offset;
        g_seg[i].size = g_blocks[i].size;
        g_seg[i].used = g_blocks[i].in_use;
        g_seg[i].w = w; g_seg[i].x = x;
        x += w;
    }

    for(size_t i = 0;i < g_seg_n;++ i) {
        ImU32 col = seg_color(g_seg[i].used);
        dl->AddRectFilled(ImVec2(g_seg[i].x , p0.y) , ImVec2(g_seg[i].x + g_seg[i].w , p0.y + H) , col);
    }
    if(g_sel >= 0 && g_sel < (int)g_seg_n) {
        dl->AddRect(ImVec2(g_seg[g_sel].x , p0.y) , ImVec2(g_seg[g_sel].x + g_seg[g_sel].w , p0.y + H) , IM_COL32(241 , 196 , 15 , 255));
    }
    ImGui::Dummy(ImVec2(W , H));

    g_seg_n = g_nblocks;

    // 按照刚才记录的堆的布局画
    ImVec2 m = ImGui::GetIO().MousePos;
    if(ImGui::IsMouseClicked(0) && m.y >= p0.y && m.y <= p0.y + H) {
        g_sel = -1;
        for(size_t i = 0;i < g_seg_n;++ i) {
            if(m.x >= g_seg[i].x && m.x < g_seg[i].x + g_seg[i].w) { g_sel = i; break;}

            // 悬停提示
            ImVec2 lo(g_seg[i].x , p0.y) , hi(g_seg[i].x + g_seg[i].w , p0.y + H);
            if (ImGui::IsMouseHoveringRect(lo, hi)) {
                ImGui::BeginTooltip();
                ImGui::Text("块 #%zu", i);
                ImGui::Separator();
                ImGui::Text("偏移      +%zu", g_seg[i].off);
                ImGui::Text("地址      %p", (void *)(base + g_seg[i].off));
                ImGui::Text("size      %zu B（含 32 字节头）", g_seg[i].size);
                ImGui::Text("payload   %zu B", g_seg[i].size - HEAP_OVERHEAD);
                ImGui::Text("状态      %s", g_seg[i].used ? "已用" : "空闲");
                ImGui::EndTooltip();

                if(ImGui::IsMouseClicked(0)) g_sel = (int)i;
                break;
            }
        }
    }
}