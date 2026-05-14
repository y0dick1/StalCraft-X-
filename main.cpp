#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <windows.h>
#include "Memory.h"

// Исправляем константу, если она не определена в системе
#ifndef GWL_EXSTYLE
#define GWL_EXSTYLE -20
#endif

// Та самая "правильная" темная тема с синими акцентами
void SetupCustomStyle() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 8.0f;
    style.ChildRounding = 6.0f;
    style.FrameRounding = 4.0f;
    style.WindowPadding = ImVec2(15, 15);
    
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_WindowBg] = ImVec4(0.06f, 0.06f, 0.08f, 0.94f); // Глубокий темный
    colors[ImGuiCol_Header] = ImVec4(0.20f, 0.25f, 0.30f, 1.00f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.26f, 0.35f, 0.45f, 1.00f);
    colors[ImGuiCol_Button] = ImVec4(0.15f, 0.15f, 0.18f, 1.00f);   // Синеватые кнопки
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.25f, 0.25f, 0.28f, 1.00f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.12f, 0.12f, 0.15f, 1.00f);
    colors[ImGuiCol_CheckMark] = ImVec4(0.30f, 0.80f, 0.30f, 1.00f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.08f, 0.08f, 0.10f, 1.00f);
}

int main() {
    if (!glfwInit()) return 1;

    // Настройка прозрачного полноэкранного оверлея
    glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, GLFW_TRUE); 
    glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);             
    glfwWindowHint(GLFW_FLOATING, GLFW_TRUE);               
    glfwWindowHint(GLFW_MAXIMIZED, GLFW_TRUE); 

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "Overlay", NULL, NULL);
    
    if (window == NULL) return 1;

    HWND hwnd = glfwGetWin32Window(window);
    // Включаем слоистое окно для прозрачности и кликов
    SetWindowLongPtr(hwnd, GWL_EXSTYLE, GetWindowLongPtr(hwnd, GWL_EXSTYLE) | WS_EX_LAYERED);

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); 

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    SetupCustomStyle();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    // Состояние меню
    static int current_tab = 0;
    static bool esp_players = false;
    static bool esp_mobs = false;
    static bool esp_artifacts = false;
    static float esp_dist = 200.0f;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // Если мышка над меню — взаимодействуем, если нет — кликаем сквозь оверлей
        if (io.WantCaptureMouse) {
            SetWindowLongPtr(hwnd, GWL_EXSTYLE, GetWindowLongPtr(hwnd, GWL_EXSTYLE) & ~WS_EX_TRANSPARENT);
        } else {
            SetWindowLongPtr(hwnd, GWL_EXSTYLE, GetWindowLongPtr(hwnd, GWL_EXSTYLE) | WS_EX_TRANSPARENT);
        }

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // --- ГЛАВНОЕ ОКНО ---
        ImGui::SetNextWindowSize(ImVec2(500, 350), ImGuiCond_FirstUseEver);
        if (ImGui::Begin("STAL-PROJECT | EXTERNAL", nullptr, ImGuiWindowFlags_NoCollapse)) {
            
            // Левая панель навигации
            ImGui::BeginChild("Navigation", ImVec2(130, 0), true);
            if (ImGui::Selectable("Visuals (ESP)", current_tab == 0)) current_tab = 0;
            if (ImGui::Selectable("Settings", current_tab == 1)) current_tab = 1;
            ImGui::EndChild();

            ImGui::SameLine();

            // Правая панель с контентом
            ImGui::BeginChild("Content", ImVec2(0, 0), false);
            
            if (current_tab == 0) { // Вкладка Visuals
                ImGui::TextColored(ImVec4(0.4f, 0.7f, 1.0f, 1.0f), "ESP CONFIGURATION");
                ImGui::Separator();
                
                ImGui::Checkbox("Players ESP", &esp_players);
                ImGui::Checkbox("Mutants ESP", &esp_mobs);
                ImGui::Checkbox("Artifacts ESP", &esp_artifacts);
                
                ImGui::Spacing();
                ImGui::SliderFloat("Max Distance", &esp_dist, 10.0f, 1000.0f, "%.0f m");
            } 
            else if (current_tab == 1) { // Вкладка Settings
                ImGui::Text("System Information");
                ImGui::Separator();
                
                // Проверка процесса игры
                if (AttachToProcess("STALCRAFT")) {
                    ImGui::TextColored(ImVec4(0, 1, 0, 1), "STATUS: CONNECTED (PID: %d)", processID);
                    
                    // Проверка базового адреса модуля (важно для оффсетов)
                    uintptr_t baseAddr = GetModuleBaseAddress("jvm.dll");
                    if (baseAddr) {
                        ImGui::Text("Base (jvm.dll): 0x%llX", baseAddr);
                    } else {
                        ImGui::TextColored(ImVec4(1, 1, 0, 1), "Module jvm.dll not found.");
                    }
                } else {
                    ImGui::TextColored(ImVec4(1, 0, 0, 1), "STATUS: SEARCHING FOR GAME...");
                }

                ImGui::Spacing();
                if (ImGui::Button("Close Menu", ImVec2(-1, 35))) {
                    glfwSetWindowShouldClose(window, true);
                }
            }
            ImGui::EndChild();
        }
        ImGui::End();

        // Рендеринг кадра
        ImGui::Render();
        glViewport(0, 0, mode->width, mode->height);
        glClearColor(0, 0, 0, 0); // Полная прозрачность фона
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    // Очистка ресурсов
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}