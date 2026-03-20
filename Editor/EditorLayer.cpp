#include "EditorLayer.h"
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include "Engine/Core/Application.h"
#include "Engine/Graphics/Renderer.h"
#include <GLFW/glfw3.h>

namespace Engine {

    EditorLayer::EditorLayer() {
    }

    EditorLayer::~EditorLayer() {
    }

    void EditorLayer::OnAttach() {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
        io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

        ImGui::StyleColorsDark();

        GLFWwindow* window = Application::Get().GetWindow().GetNativeWindow();
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init("#version 410");

        FramebufferSpecification spec;
        spec.Width = 1280;
        spec.Height = 720;
        m_Framebuffer = std::make_shared<Framebuffer>(spec);

        m_ActiveScene = std::make_shared<Scene>();
        m_HierarchyPanel.SetContext(m_ActiveScene);

        // Add some entities for demonstration
        auto square = m_ActiveScene->CreateEntity("Green Square");
        square.AddComponent<SpriteRendererComponent>(glm::vec4{ 0.0f, 1.0f, 0.0f, 1.0f });

        auto redSquare = m_ActiveScene->CreateEntity("Red Square");
        redSquare.AddComponent<SpriteRendererComponent>(glm::vec4{ 1.0f, 0.0f, 0.0f, 1.0f });
        redSquare.GetComponent<TransformComponent>().Translation = { 1.0f, 0.0f, 0.0f };
        redSquare.AddComponent<Rigidbody2DComponent>().Type = Rigidbody2DComponent::BodyType::Dynamic;
        redSquare.AddComponent<BoxCollider2DComponent>();

        auto ground = m_ActiveScene->CreateEntity("Ground");
        ground.GetComponent<TransformComponent>().Translation = { 0.0f, -2.0f, 0.0f };
        ground.GetComponent<TransformComponent>().Scale = { 10.0f, 1.0f, 1.0f };
        ground.AddComponent<Rigidbody2DComponent>().Type = Rigidbody2DComponent::BodyType::Static;
        ground.AddComponent<BoxCollider2DComponent>();

        // PBR Demonstration
        auto sphere = m_ActiveScene->CreateEntity("PBR Sphere");
        sphere.AddComponent<MeshComponent>("Sphere");
        auto& mat = sphere.AddComponent<MaterialComponent>();
        mat.Albedo = { 1.0f, 0.5f, 0.0f, 1.0f }; // Orange
        mat.Metallic = 1.0f;
        mat.Roughness = 0.2f;
        sphere.GetComponent<TransformComponent>().Translation = { 2.0f, 0.0f, 0.0f };

        auto light = m_ActiveScene->CreateEntity("Main Light");
        light.AddComponent<PointLightComponent>().Color = { 1.0f, 1.0f, 1.0f };
        light.GetComponent<PointLightComponent>().Intensity = 50.0f;
        light.GetComponent<TransformComponent>().Translation = { 2.0f, 2.0f, 2.0f };

        auto camera = m_ActiveScene->CreateEntity("Main Camera");
        camera.AddComponent<CameraComponent>();
        camera.GetComponent<TransformComponent>().Translation = { 0.0f, 0.0f, 5.0f };

        m_EditorScene = m_ActiveScene;
    }

    void EditorLayer::OnScenePlay() {
        m_SceneState = SceneState::Play;
        m_ActiveScene = Scene::Copy(m_EditorScene);
        m_ActiveScene->OnRuntimeStart();
        m_HierarchyPanel.SetContext(m_ActiveScene);
    }

    void EditorLayer::OnSceneStop() {
        m_SceneState = SceneState::Edit;
        m_ActiveScene->OnRuntimeStop();
        m_ActiveScene = m_EditorScene;
        m_HierarchyPanel.SetContext(m_ActiveScene);
    }

    void EditorLayer::OnUpdate() {
        if (m_ViewportWidth > 0.0f && m_ViewportHeight > 0.0f && (m_Framebuffer->GetSpecification().Width != m_ViewportWidth || m_Framebuffer->GetSpecification().Height != m_ViewportHeight)) {
            m_Framebuffer->Resize((uint32_t)m_ViewportWidth, (uint32_t)m_ViewportHeight);
            m_ActiveScene->OnViewportResize(m_ViewportWidth, m_ViewportHeight);
        }

        m_Framebuffer->Bind();
        Renderer::SetClearColor({ 0.1f, 0.1f, 0.1f, 1.0f });
        Renderer::Clear();
        
        // Use a fixed timestep for simulation
        float dt = 1.0f / 60.0f; 
        if (m_SceneState == SceneState::Edit)
            m_ActiveScene->OnUpdateEditor(dt);
        else
            m_ActiveScene->OnUpdateRuntime(dt);
        
        m_Framebuffer->Unbind();
    }

    void EditorLayer::OnImGuiRender() {
        // ... (Dockspace logic remains)
        static bool dockspaceOpen = true;
        ImGuiDockNodeFlags dockspace_flags = ImGuiDockNodeFlags_None;
        ImGuiWindowFlags window_flags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking;

        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGui::SetNextWindowViewport(viewport->ID);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
        window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;

        ImGui::Begin("DockSpace Demo", &dockspaceOpen, window_flags);
        ImGui::PopStyleVar(2);

        ImGuiIO& io = ImGui::GetIO();
        if (io.ConfigFlags & ImGuiConfigFlags_DockingEnable) {
            ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
            ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), dockspace_flags);
        }

        // Toolbar
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 2));
        ImGui::Begin("##toolbar", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        float size = ImGui::GetWindowHeight() - 4.0f;
        ImGui::SetCursorPosX((ImGui::GetWindowContentRegionMax().x * 0.5f) - (size * 0.5f));
        
        bool isPlay = m_SceneState == SceneState::Play;
        if (ImGui::Button(isPlay ? "Stop" : "Play", ImVec2(size, size))) {
            if (isPlay) OnSceneStop();
            else OnScenePlay();
        }

        ImGui::End();
        ImGui::PopStyleVar();

        m_HierarchyPanel.OnImGuiRender();

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{ 0, 0 });
        ImGui::Begin("Viewport");
        
        m_ViewportFocused = ImGui::IsWindowFocused();
        m_ViewportHovered = ImGui::IsWindowHovered();

        ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
        m_ViewportWidth = viewportPanelSize.x;
        m_ViewportHeight = viewportPanelSize.y;

        uint32_t textureID = m_Framebuffer->GetColorAttachmentRendererID();
        ImGui::Image((void*)(uintptr_t)textureID, ImVec2{ (float)m_ViewportWidth, (float)m_ViewportHeight }, ImVec2{ 0, 1 }, ImVec2{ 1, 0 });

        ImGui::End();
        ImGui::PopStyleVar();

        ImGui::End(); 
    }

}
