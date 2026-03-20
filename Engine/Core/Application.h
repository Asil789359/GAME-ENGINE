#ifndef ENGINE_APPLICATION_H
#define ENGINE_APPLICATION_H

#include "Window.h"
#include <memory>
#include <vector>

namespace Engine {

    class Application {
    public:
        Application(const std::string& name = "Antigravity App");
        virtual ~Application();

        void Run();
        void Close();

        static Application& Get() { return *s_Instance; }

        Window& GetWindow() { return *m_Window; }

        // Layer management placeholders for now
        void PushLayer(void* layer); // Simplified for this implementation
    private:
        std::unique_ptr<Window> m_Window;
        bool m_Running = true;
        bool m_Minimized = false;
        float m_LastFrameTime = 0.0f;

    private:
        static Application* s_Instance;
    };

}

#endif // ENGINE_APPLICATION_H
