#include "myheap.h"
#include "app_state.h"
#include <imgui.h>

// 自己写一份排序函数，并保存排序后的下标数组
static size_t g_order[MAX_SEG];
static int g_sort_key = 0;          //0 = offset , 1 = size , 2 = condition

static bool less(size_t a , size_t b) {        // 升序排列
    if(g_sort_key == 0) return g_blocks[a].offset < g_blocks[b].offset;
    if(g_sort_key == 1) return g_blocks[a].size < g_blocks[b].size;
    return g_blocks[a].in_use < g_blocks[b].in_use;
}

static void sort_order(void) {
    for(size_t i = 0;i < g_nblocks;++ i) g_order[i] = i;    // 下标数组
    for(size_t i = 0;i < g_nblocks;++ i) {                  // 插入排序
        size_t key = g_order[i] , j = i;
        while(j > 0 && less(key , g_order[j - 1])) { g_order[j] = g_order[j - 1]; --j;}
        g_order[j] = key;
    }   // 得到排序后的下标数组
}

void ui_draw_table(void) {
    sort_order();
    if(ImGui::BeginTable("blocks" , 5 , ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY , ImVec2(0.0f , 220.0f))) {
        ImGui::TableSetupColumn("偏移" , ImGuiTableColumnFlags_WidthFixed , 90);
        ImGui::TableSetupColumn("大小" , ImGuiTableColumnFlags_WidthFixed , 90);
        ImGui::TableSetupColumn("状态" , ImGuiTableColumnFlags_WidthFixed , 60);
        ImGui::TableSetupColumn("prev" , ImGuiTableColumnFlags_WidthFixed , 90);
        ImGui::TableSetupColumn("地址" , ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();

        ImGuiListClipper clip;
        clip.Begin((int)g_nblocks);
        while(clip.Step()) {
            for(int r = clip.DisplayStart; r < clip.DisplayEnd; ++ r) {
                size_t k = g_order[r];
                ImGui::TableNextRow();
                ImGui::TableNextColumn(); ImGui::Text("+%zu" , g_blocks[k].offset);
                ImGui::TableNextColumn(); ImGui::Text("%zu" , g_blocks[k].size);
                ImGui::TableNextColumn(); ImGui::Text("%s" , g_blocks[k].in_use ? "U" : "F");
                ImGui::TableNextColumn(); ImGui::Text("-");
                ImGui::TableNextColumn(); ImGui::Text("%p" , (void*)(arena_begin() + g_blocks[k].offset));
            }
        }
        ImGui::EndTable();
    }
}

void ui_draw_curve(void) {
    ImGui::Text("碎片率 %%");
    ImGui::PlotLines("##frag", g_frag, RING, g_frag_pos , nullptr, 0.0f, 100.0f, ImVec2(-1, 90));
}