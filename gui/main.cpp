#include "myheap.h"
#include <cstdio>
#include "app_state.h"
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_glfw.h>
#include <GLFW/glfw3.h>

static GLFWwindow *g_win;

static void frame(void) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ui_draw_panel();

    g_nblocks = heap_snapshot(g_blocks , MAX_SEG , &g_st);
    if(g_dirty) {
        g_frag[g_frag_pos] = (float)(g_st.free_bytes ? 100.0 * (1.0 - (double)g_st.max_free / g_st.free_bytes) : 0.0);
        g_frag_pos = (g_frag_pos + 1) % RING;
        g_dirty = false; 
    }

    ui_draw_heap_bar();
    ui_draw_table();
    ui_draw_table();

    ImGui::Render();
    int w , h; glfwGetFramebufferSize(g_win , &w , &h);
    glViewport(0 , 0 , w , h );
    glClearColor(0.08f , 0.10f , 0.12f , 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(g_win);
}

int main() {
    return 0;
}