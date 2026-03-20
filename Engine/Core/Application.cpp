#include "Application.h"
#include "Log.h"
#include <GLFW/glfw3.h> // for glfwGetTime

namespace Engine {

    Application* Application::s_Instance = nullptr;

    Application::Application(const std::string& name) {
        if (s_Instance) {
            ENGINE_CORE_ERROR("Application already exists!");
        }
        s_Instance = this;

        Log::Init();
        ENGINE_CORE_INFO("Initializing Antigravity Engine...");

        m_Window = std::make_unique<Window>(WindowProps(name));
    }

    Application::~Application() {
    }

    void Application::Run() {
        while (m_Running) {
            float time = (float)glfwGetTime();
            float timestep = time - m_LastFrameTime;
            m_LastFrameTime = time;

            if (!m_Minimized) {
                // Should clear screen here
                m_Window->OnUpdate();
            }

            if (glfwWindowShouldClose(m_Window->GetNativeWindow())) {
                m_Running = false;
            }
        }
    }

    void Application::Close() {
        m_Running = false;
    }

}
