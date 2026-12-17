#include "myheap.h"
#include <cstdio>
#include "app_state.h"
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_glfw.h>
#include <GLFW/glfw3.h>

static GLFWwindow *g_win;

static void glfw_error_cb(int code, const char *desc) {
    fprintf(stderr, "GLFW error %d: %s\n", code, desc);
}


static void frame(void) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ui_draw_panel();

    g_nblocks = heap_snapshot(g_blocks , MAX_SEG , &g_st);
    if(g_dirty) {
        double frag = g_st.free_bytes ? 1.0 - (double)((double)g_st.max_free / (double)g_st.free_bytes) : 0.0;
        g_frag[g_frag_pos] = (float)(frag * 100.0);
        g_frag_pos = (g_frag_pos + 1) % RING;
        g_dirty = false; 
    }

    ui_draw_heap_bar();
    ui_draw_table();
    ui_draw_curve();

    ImGui::Render();
    int w , h; glfwGetFramebufferSize(g_win , &w , &h);
    glViewport(0 , 0 , w , h );
    glClearColor(0.08f , 0.10f , 0.12f , 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(g_win);
}

int main(void)
{
    glfwSetErrorCallback(glfw_error_cb);
    if (!glfwInit()) return 1;

    #if defined(GLFW_VERSION_MAJOR) && \
    (GLFW_VERSION_MAJOR > 3 || (GLFW_VERSION_MAJOR == 3 && GLFW_VERSION_MINOR >= 4))
    glfwInitHint(GLFW_PLATFORM , GLFW_PLATFORM_X11);
    #endif

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    const char *glsl_version = "#version 130";

    g_win = glfwCreateWindow(1280, 720, "myheap 观察器", NULL, NULL);
    if (!g_win) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(g_win);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.IniFilename = NULL;

    const char *font = "/usr/share/fonts/truetype/wqy/wqy-microhei.ttc";
    FILE *fp = fopen(font, "rb");
    if (fp) {
        fclose(fp);
        io.Fonts->AddFontFromFileTTF(font, 16.0f, NULL,
                                     io.Fonts->GetGlyphRangesChineseFull());
    } else {
        fprintf(stderr, "⚠️ 没有中文字体 %s —— 中文可能显示为 ???\n", font);
    }

    ImGui_ImplGlfw_InitForOpenGL(g_win, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    arena_init(1u << 20);        /* ★ 先建堆 */
    app_init();                  /* ★ 再初始化 UI 状态 */

    while (!glfwWindowShouldClose(g_win)) {
        glfwPollEvents();
        frame();
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(g_win);
    glfwTerminate();
    return 0;
}