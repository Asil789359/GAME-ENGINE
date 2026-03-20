#include "Engine/Core/Application.h"
#include "Engine/Core/Log.h"
#include "EditorLayer.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

int main(int argc, char** argv) {
    Engine::Log::Init();
    ENGINE_CORE_INFO("Starting Antigravity Editor...");

    Engine::Application app("Antigravity Editor");
    Engine::EditorLayer editorLayer;

    editorLayer.OnAttach();

    while (true) {
        float time = (float)glfwGetTime();
        // Skip timestep for now, keep it simple
        
        // Update
        editorLayer.OnUpdate();

        // Render ImGui
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        
        editorLayer.OnImGuiRender();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // Viewports (for docking to pop-out windows)
        ImGuiIO& io = ImGui::GetIO();
        if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
            GLFWwindow* backup_current_context = glfwGetCurrentContext();
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
            glfwMakeContextCurrent(backup_current_context);
        }

        app.GetWindow().OnUpdate();

        if (glfwWindowShouldClose(app.GetWindow().GetNativeWindow())) {
            break;
        }
    }

    editorLayer.OnDetach();

    return 0;
}
